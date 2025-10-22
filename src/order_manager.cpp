#include "order_manager.h"
#include <iostream>
#include <cmath>

OrderManager::OrderManager(ExchangeConnector* exch, const std::string& symbol, double qty)
: exch_(exch), symbol_(symbol), qty_(qty), ewma_latency_ms_(0.0), have_latency_(false) {}

OrderManager::~OrderManager() {}

void OrderManager::on_best_update(const BestBidAsk& bba) {
    double mid = (bba.bid_price + bba.ask_price) / 2.0;
    std::lock_guard<std::mutex> lk(mtx_);
    last_mid_change_ts_ = bba.ts;
    replace_orders(mid, bba.ts);
}

void OrderManager::replace_orders(double mid, const std::chrono::steady_clock::time_point& ts) {
    using namespace std::chrono;
    if (!current_bid_id_.empty()) {
        exch_->cancel_order(symbol_, current_bid_id_);
        current_bid_id_.clear();
    }
    if (!current_ask_id_.empty()) {
        exch_->cancel_order(symbol_, current_ask_id_);
        current_ask_id_.clear();
    }

    double bid_p = mid * (1.0 - 0.02);
    double ask_p = mid * (1.0 + 0.02);

    auto t0 = steady_clock::now();
    current_bid_id_ = exch_->place_limit_order(symbol_, true, bid_p, qty_);
    current_ask_id_ = exch_->place_limit_order(symbol_, false, ask_p, qty_);
    auto t1 = steady_clock::now();

    double latency_ms = duration_cast<microseconds>(t1 - ts).count() / 1000.0;
    if (!have_latency_) {
        ewma_latency_ms_ = latency_ms;
        have_latency_ = true;
    } else {
        ewma_latency_ms_ = EWMA_ALPHA * latency_ms + (1-EWMA_ALPHA) * ewma_latency_ms_;
    }

    std::cout << "[" << duration_cast<milliseconds>(t1.time_since_epoch()).count()
              << "] replaced orders. mid=" << mid
              << " bid=" << bid_p << " ask=" << ask_p
              << " latency_ms=" << latency_ms << " ewma_ms=" << ewma_latency_ms_
              << std::endl;
}

double OrderManager::avg_latency_ms() const {
    return ewma_latency_ms_;
}
