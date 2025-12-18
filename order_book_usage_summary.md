# OrderBook类功能总结

## 项目概述

这是一个高性能的C++订单簿（OrderBook）实现，属于CppTrader库的一部分。项目位于 `d:\pwork\buzzer\b1` 目录下，包含完整的订单匹配引擎实现。

## OrderBook类核心功能

### 基本属性和状态检查

- **`size()`**: 获取订单簿中订单的总数
- **`empty()`**: 检查订单簿是否为空
- **`bids()`**: 获取所有买单的价格水平容器
- **`asks()`**: 获取所有卖单的价格水平容器
- **`total_bid_quantity()`**: 获取总买单数量
- **`total_ask_quantity()`**: 获取总卖单数量

### 价格水平管理

- **`best_bid()`**: 获取最佳买价（最高的买价）
- **`best_bid_price()`**: 获取最佳买价价格
- **`best_ask()`**: 获取最佳卖价（最低的卖价）
- **`best_ask_price()`**: 获取最佳卖价价格
- **`GetBidLevel(price)`**: 获取指定价格的买价水平
- **`GetAskLevel(price)`**: 获取指定价格的卖价水平

### 订单管理

- **`AddOrder(order)`**: 添加新订单到订单簿
- **`ReduceOrder(order_id, quantity)`**: 减少订单数量
- **`DeleteOrder(order_id)`**: 删除订单
- **`ModifyOrder(order_id, new_price, new_quantity)`**: 修改订单价格和数量
- **`ReplaceOrder(old_order_id, new_order)`**: 替换订单

### 订单匹配

- **`Match()`**: 执行订单匹配，撮合买卖订单
- **`IsMatchingEnabled()`**: 检查是否启用自动匹配
- **`EnableMatching()`**: 启用自动匹配
- **`DisableMatching()`**: 禁用自动匹配

### 止损订单功能

- **`best_stop_bid()`**: 获取最佳止损买单价格
- **`best_stop_bid_price()`**: 获取最佳止损买单价格
- **`best_stop_ask()`**: 获取最佳止损卖单价格
- **`best_stop_ask_price()`**: 获取最佳止损卖单价格
- **`stop_bids()`**: 获取所有止损买单
- **`stop_asks()`**: 获取所有止损卖单
- **`trailing_stop_bids()`**: 获取所有追踪止损买单
- **`trailing_stop_asks()`**: 获取所有追踪止损卖单
- **`CalculateTrailingStopPrice(side, price, distance, step, market_price)`**: 计算追踪止损价格

## Order类结构

### 订单属性

- **Id**: 订单唯一标识符
- **SymbolId**: 交易品种标识符
- **Type**: 订单类型（MARKET、LIMIT、STOP等）
- **Side**: 订单方向（BUY、SELL）
- **Price**: 订单价格
- **StopPrice**: 止损价格
- **Quantity**: 订单总数量
- **ExecutedQuantity**: 已执行数量
- **VisibleQuantity**: 可见数量（用于冰山订单）
- **TimeInForce**: 订单有效期（GTC、IOC、FOK、AON）
- **Timestamp**: 订单时间戳

### 订单工厂方法

- **`Order::Market(id, symbol_id, side, quantity)`**: 创建市价订单
- **`Order::BuyLimit(id, symbol_id, price, quantity)`**: 创建买入限价订单
- **`Order::SellLimit(id, symbol_id, price, quantity)`**: 创建卖出限价订单
- **`Order::BuyStop(id, symbol_id, price, quantity)`**: 创建买入止损订单
- **`Order::SellStop(id, symbol_id, price, quantity)`**: 创建卖出止损订单
- **`Order::BuyStopLimit(id, symbol_id, stop_price, price, quantity)`**: 创建买入止损限价订单
- **`Order::SellStopLimit(id, symbol_id, stop_price, price, quantity)`**: 创建卖出止损限价订单

## 使用示例

```cpp
#include "trader/matching/order_book.h"
#include "trader/matching/order.h"
#include "trader/matching/symbol.h"
#include "trader/matching/market_manager.h"
#include "trader/matching/market_handler.h"

using namespace CppTrader::Matching;

// 创建市场处理器
class SimpleMarketHandler : public MarketHandler
{
    // 实现事件处理方法...
};

int main()
{
    SimpleMarketHandler handler;
    MarketManager manager(handler);
    
    // 创建并添加Symbol
    char symbol_name[] = "TEST";
    Symbol symbol(1, symbol_name);
    manager.AddSymbol(symbol);
    manager.AddOrderBook(symbol);
    
    // 启用自动匹配
    manager.EnableMatching();
    
    // 添加订单
    Order buy_order = Order::BuyLimit(1, 1, 100, 10);
    manager.AddOrder(buy_order);
    
    Order sell_order = Order::SellLimit(2, 1, 105, 15);
    manager.AddOrder(sell_order);
    
    // 获取OrderBook并检查状态
    const OrderBook* order_book = manager.GetOrderBook(1);
    if (order_book)
    {
        std::cout << "订单总数: " << order_book->size() << std::endl;
        std::cout << "最佳买价: " << order_book->best_bid_price() << std::endl;
        std::cout << "最佳卖价: " << order_book->best_ask_price() << std::endl;
    }
    
    return 0;
}
```

## 项目结构

```
d:\pwork\buzzer\b1\
├── include\trader\matching\       # 头文件
│   ├── order_book.h/inl
│   ├── order.h/inl
│   ├── symbol.h/inl
│   ├── market_manager.h/inl
│   ├── market_handler.h
│   ├── level.h/inl
│   └── errors.h/inl
├── source\trader\matching\       # 源文件
│   ├── order_book.cpp
│   ├── order.cpp
│   ├── symbol.cpp
│   ├── market_manager.cpp
│   └── level.cpp
├── tests\                          # 测试文件
│   ├── test_order_book.cpp
│   └── test_market_manager.cpp
└── examples\                       # 示例程序
    └── matching_engine.cpp
```

## 测试覆盖

项目包含完整的单元测试，使用Catch2测试框架，测试内容包括：

- 订单添加、删除、修改功能
- 订单匹配和执行
- 价格水平管理
- 止损订单功能
- 追踪止损价格计算
- 订单簿状态查询

## 性能特点

- 高性能设计，适合高频交易系统
- 内存高效的订单存储结构
- 快速的订单匹配算法
- 支持多种订单类型和时间有效期
- 完整的事件通知机制

## 依赖关系

项目依赖于以下子模块（通过.gitlinks管理）：

- **Catch2**: 测试框架
- **CppBenchmark**: 性能基准测试
- **CppCommon**: 通用C++库
- **cpp-optparse**: 命令行参数解析

这些子模块需要通过Git子模块初始化和更新来获取。
