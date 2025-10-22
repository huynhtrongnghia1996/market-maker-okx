#pragma once
#include <functional>
#include <string>
#include <chrono>

struct BestBidAsk {
    double bid_price;
    double ask_price;
    std::chrono::steady_clock::time_point ts;
};

struct Order {
    std::string order_id;
    bool is_buy;
    double price;
    double amount;
};

class ExchangeConnector {
public:
    using BestHandler = std::function<void(const BestBidAsk&)>;

    virtual ~ExchangeConnector() = default;
    virtual void start_market_stream(const std::string& symbol, BestHandler cb) = 0;
    virtual void stop_market_stream() = 0;

    // REST / trading
    virtual std::string place_limit_order(const std::string& symbol, bool is_buy, double price, double amount) = 0;
    virtual bool cancel_order(const std::string& symbol, const std::string& order_id) = 0;

    virtual void shutdown() = 0;
};
