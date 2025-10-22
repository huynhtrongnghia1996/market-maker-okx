#include "okx_connector.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <cstdlib>

OKXConnector::OKXConnector(const std::string& api_key, const std::string& api_secret, const std::string& passphrase)
: api_key_(api_key), api_secret_(api_secret), passphrase_(passphrase), running_(false) {}

OKXConnector::~OKXConnector() {
    shutdown();
}

void OKXConnector::start_market_stream(const std::string& symbol, BestHandler cb) {
    running_ = true;
    ws_thread_ = std::thread([this, symbol, cb]() {
        using namespace std::chrono_literals;
        double bid = 100.0;
        double ask = 100.5;
        while (running_) {
            bid += ((rand()%200)-100) * 0.0001;
            ask = bid + 0.5;
            BestBidAsk b{bid, ask, std::chrono::steady_clock::now()};
            cb(b);
            std::this_thread::sleep_for(200ms);
        }
    });
}

void OKXConnector::stop_market_stream() {
    running_ = false;
    if (ws_thread_.joinable()) ws_thread_.join();
}

std::string OKXConnector::place_limit_order(const std::string& symbol, bool is_buy, double price, double amount) {
    static int id = 1;
    std::string oid = "sim-okx-" + std::to_string(id++);
    std::cout << "[SIM] OKX place_limit_order " << (is_buy ? "BUY" : "SELL") << " " << price << " x " << amount << " -> " << oid << std::endl;
    return oid;
}

bool OKXConnector::cancel_order(const std::string& symbol, const std::string& order_id) {
    std::cout << "[SIM] OKX cancel_order " << order_id << std::endl;
    return true;
}

void OKXConnector::shutdown() {
    stop_market_stream();
}
