# Market Maker (OKX) - Minimal C++ Skeleton

Đây là một skeleton (mẫu khung) của dự án **Market Maker** viết bằng C++ dành cho sàn **OKX**.
Mục tiêu: cung cấp 1 codebase sẵn để bạn hoàn thiện nhanh: stream order-book qua WebSocket,
tính mid-price và tự động cancel/place 1 bid + 1 ask ở ±2% so với mid.

## Nội dung repo
- `src/okx_connector.*`  : Interface kết nối OKX (WebSocket public stream + REST trading). Hiện là stub/simulation; có TODO để cài thật.
- `src/order_manager.*` : Logic quản lý 1 bid + 1 ask, thay đổi khi mid thay đổi, đo latency.
- `src/main.cpp`        : Vòng lặp chính chạy bot (mode simulation).
- `CMakeLists.txt`      : Build file.

## Build
```
mkdir build && cd build
cmake ..
cmake --build .
```

## Run (simulation)
```
./market_maker_okx
```
Chương trình chạy chế độ **mô phỏng**: connector giả lập book updates mỗi 200ms.
Khi triển khai thật:
- Cập nhật `okx_connector.cpp` để dùng websocket (wss://ws.okx.com:8443/ws/v5/public) hoặc URL docs cung cấp.
- Cập nhật REST calls: POST /api/v5/trade/order và POST /api/v5/trade/cancel-order (v5 endpoints).

## Hướng dẫn triển khai Live (tóm tắt)
1. Đọc tài liệu API v5 OKX: WebSocket public stream, REST trade endpoints. (Docs chính thức: OKX API v5). cite{okx_docs}
2. Implement WebSocket client (Boost.Beast / websocketpp). Subscribe `spot/ticker: <instId>` hoặc `books` channel to nhận best bid/ask.
3. Implement REST client (libcurl / Boost.Beast) với signing: `OK-ACCESS-SIGN` HMAC_SHA256 + Base64; header gồm `OK-ACCESS-KEY`, `OK-ACCESS-PASSPHRASE`, `OK-ACCESS-TIMESTAMP`. cite{okx_docs,okx_signing}
4. Test trên sandbox/testnet nếu có; chạy live với API key nhỏ (50 USDT test fund).

## Log
Program in ra log dạng text (stdout). Khi hoàn thiện, dùng `spdlog` để ghi file `logs/live.log`.

## File cần thêm khi hoàn thiện
- config (không commit api keys): `.env` hoặc file config
- thực thi WebSocket + REST
- backtest replayer (đọc CSV bookTicker)

## Tài liệu tham khảo
- OKX API docs (v5) — authentication & signing, websocket endpoints, trade endpoints. See docs: `https://www.okx.com/docs-v5/en/`. cite{okx_docs}
