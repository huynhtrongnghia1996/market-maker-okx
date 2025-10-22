#include "okx_connector.h"
#include "order_manager.h"
#include <iostream>
#include <csignal>
#include <atomic>

std::atomic<bool> g_run{true};
void sigint_handler(int) { g_run = false; }

int main(int argc, char** argv) {
    std::string symbol = "BTC-USDT";
    double qty = 0.001;

    std::string api_key = ""; // read from env in real app
    std::string api_secret = "";
    std::string passphrase = "";

    OKXConnector exch(api_key, api_secret, passphrase);
    OrderManager om(&exch, symbol, qty);

    exch.start_market_stream(symbol, [&](const BestBidAsk& bba){
        om.on_best_update(bba);
    });

    std::signal(SIGINT, sigint_handler);
    while (g_run) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        std::cout << "EWMA latency ms: " << om.avg_latency_ms() << std::endl;
    }

    exch.shutdown();
    return 0;
}
