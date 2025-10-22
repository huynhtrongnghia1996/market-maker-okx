#pragma once
#include "exchange_connector.h"
#include <atomic>
#include <thread>
#include <mutex>

// OKXConnector: hiện là skeleton/simulation.
// TODO: implement real WS/REST integration (use Boost.Beast/websocketpp + libcurl).
class OKXConnector : public ExchangeConnector {
public:
    OKXConnector(const std::string& api_key = "", const std::string& api_secret = "", const std::string& passphrase = "");
    ~OKXConnector() override;

    void start_market_stream(const std::string& symbol, BestHandler cb) override;
    void stop_market_stream() override;

    std::string place_limit_order(const std::string& symbol, bool is_buy, double price, double amount) override;
    bool cancel_order(const std::string& symbol, const std::string& order_id) override;

    void shutdown() override;

private:
    std::string api_key_;
    std::string api_secret_;
    std::string passphrase_;
    std::atomic<bool> running_;
    std::thread ws_thread_;
    std::mutex mtx_;

    // TODO:
    // - WebSocket: connect to OKX public WS v5: wss://ws.okx.com:8443/ws/v5/public (see docs)
    // - REST: POST /api/v5/trade/order  and POST /api/v5/trade/cancel-order
    // - Signing: HMAC SHA256 then Base64 encode; headers OK-ACCESS-KEY, OK-ACCESS-SIGN, OK-ACCESS-TIMESTAMP, OK-ACCESS-PASSPHRASE
