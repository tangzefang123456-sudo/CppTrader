cmake_minimum_required(VERSION 3.15)
project(SimpleOrderBookTest)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 添加源文件
add_executable(simple_order_book_test
    ../simple_order_book_test.cpp
    ../source/trader/matching/order_book.cpp
    ../source/trader/matching/limit_order_book.cpp
    ../source/trader/matching/price_level.cpp
    ../source/trader/matching/order.cpp
    ../source/trader/matching/symbol.cpp
    ../source/trader/matching/market_manager.cpp
)

# 添加头文件路径
target_include_directories(simple_order_book_test PRIVATE
    ../include
    ../source
)

# 设置编译选项
if(MSVC)
    target_compile_options(simple_order_book_test PRIVATE /EHsc)
else()
    target_compile_options(simple_order_book_test PRIVATE -Wall -Wextra -pedantic)
endif()
