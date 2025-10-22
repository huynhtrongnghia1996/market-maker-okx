cmake_minimum_required(VERSION 3.10)
project(market_maker_okx VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(market_maker_okx
  src/main.cpp
  src/order_manager.cpp
  src/okx_connector.cpp
)

target_include_directories(market_maker_okx PRIVATE src)
