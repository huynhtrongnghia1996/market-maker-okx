#pragma once
#include "exchange_connector.h"
#include <atomic>
#include <mutex>
#include <chrono>

class OrderManager {
public:
    OrderManager(ExchangeConnector* exch, const std::string& symbol, double qty);
    ~OrderManager();

    void on_best_update(const BestBidAsk& bba);

    double avg_latency_ms() const;

private:
    ExchangeConnector* exch_;
    std::string symbol_;
    double qty_;
    std::mutex mtx_;
    std::string current_bid_id_;
    std::string current_ask_id_;
    std::chrono::steady_clock::time_point last_mid_change_ts_;

    double ewma_latency_ms_;
    bool have_latency_;
    static constexpr double EWMA_ALPHA = 0.2;

    void replace_orders(double mid, const std::chrono::steady_clock::time_point& ts);
};
