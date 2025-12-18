// OrderBook类的单元测试
// 使用Catch2测试框架

#include "test.h"
#include "trader/matching/order_book.h"
#include "trader/matching/order.h"
#include "trader/matching/symbol.h"
#include "trader/matching/market_manager.h"
#include "trader/matching/market_handler.h"

using namespace CppTrader::Matching;

// 测试MarketHandler实现
class TestMarketHandler : public MarketHandler
{
public:
    // 订单已添加事件
    void onOrderAdded(const Order& order) override { }
    // 订单已减少事件
    void onOrderReduce(const Order& order, uint64_t quantity) override { }
    // 订单已删除事件
    void onOrderDeleted(const Order& order) override { }
    // 订单已执行事件
    void onOrderExecuted(const Order& order, uint64_t price, uint64_t quantity) override { }
    // 订单已部分填充事件
    void onOrderPartiallyFilled(const Order& order, uint64_t price, uint64_t quantity) override { }
    // 订单已完全填充事件
    void onOrderFilled(const Order& order) override { }
    // 订单已拒绝事件
    void onOrderRejected(const Order& order, ErrorCode error) override { }
    // 订单已停止事件
    void onOrderStopped(const Order& order) override { }
    // 订单已更新事件
    void onOrderUpdated(const Order& order) override { }
    // 订单已取消事件
    void onOrderCanceled(const Order& order) override { }
    // 订单已过期事件
    void onOrderExpired(const Order& order) override { }
    // 订单已触发事件
    void onOrderTriggered(const Order& order) override { }
    // 订单已激活事件
    void onOrderActivated(const Order& order) override { }
    // 订单已暂停事件
    void onOrderSuspended(const Order& order) override { }
    // 订单已恢复事件
    void onOrderResumed(const Order& order) override { }
    // 订单已重置事件
    void onOrderReset(const Order& order) override { }
    // 订单已关闭事件
    void onOrderClosed(const Order& order) override { }
    // 订单已修改事件
    void onOrderModified(const Order& order) override { }
    // 订单已替换事件
    void onOrderReplaced(const Order& order) override { }
    // 订单已重新提交事件
    void onOrderResubmitted(const Order& order) override { }
    // 订单已路由事件
    void onOrderRouted(const Order& order) override { }
    // 订单已接受事件
    void onOrderAccepted(const Order& order) override { }
    // 订单已确认事件
    void onOrderConfirmed(const Order& order) override { }
};

// 测试OrderBook类的基本功能
class OrderBookTestFixture
{
protected:
    OrderBookTestFixture()
    {
        // 创建市场管理器
        handler = std::make_unique<TestMarketHandler>();
        manager = std::make_unique<MarketManager>(*handler);
        
        // 创建测试用的Symbol
        char symbol_name[] = "TEST";
        symbol = Symbol(1, symbol_name);
        
        // 添加Symbol到市场管理器
        manager->AddSymbol(symbol);
        
        // 获取OrderBook
        order_book = const_cast<OrderBook*>(manager->GetOrderBook(1));
    }

    ~OrderBookTestFixture()
    {
        // 清理资源
        order_book = nullptr;
        manager.reset();
        handler.reset();
    }

    std::unique_ptr<TestMarketHandler> handler;
    std::unique_ptr<MarketManager> manager;
    Symbol symbol;
    OrderBook* order_book;
};

TEST_CASE_METHOD(OrderBookTestFixture, "AddOrder", "测试添加订单功能")
{
    // 创建买单
    Order buy_order = Order::BuyLimit(1, 1, 100, 10);
    
    // 添加订单
    ErrorCode result = order_book->AddOrder(buy_order);
    
    // 验证订单添加成功
    REQUIRE(result == ErrorCode::OK);
    REQUIRE(order_book->bids().size() == 1);
    REQUIRE(order_book->total_bid_quantity() == 10);
    
    // 创建卖单
    Order sell_order = Order::SellLimit(2, 1, 105, 15);
    
    // 添加订单
    result = order_book->AddOrder(sell_order);
    
    // 验证订单添加成功
    REQUIRE(result == ErrorCode::OK);
    REQUIRE(order_book->asks().size() == 1);
    REQUIRE(order_book->total_ask_quantity() == 15);
}

TEST_CASE_METHOD(OrderBookTestFixture, "ReduceOrder", "测试减少订单数量功能")
{
    // 创建并添加订单
    Order order = Order::BuyLimit(1, 1, 100, 10);
    order_book->AddOrder(order);
    
    // 减少订单数量
    ErrorCode result = order_book->ReduceOrder(1, 5);
    
    // 验证订单减少成功
    REQUIRE(result == ErrorCode::OK);
    REQUIRE(order_book->total_bid_quantity() == 5);
}

TEST_CASE_METHOD(OrderBookTestFixture, "DeleteOrder", "测试删除订单功能")
{
    // 创建并添加订单
    Order order = Order::BuyLimit(1, 1, 100, 10);
    order_book->AddOrder(order);
    
    // 删除订单
    ErrorCode result = order_book->DeleteOrder(1);
    
    // 验证订单删除成功
    REQUIRE(result == ErrorCode::OK);
    REQUIRE(order_book->bids().size() == 0);
    REQUIRE(order_book->total_bid_quantity() == 0);
}

TEST_CASE_METHOD(OrderBookTestFixture, "BestPrices", "测试最佳买卖价格功能")
{
    // 添加多个买单
    order_book->AddOrder(Order::BuyLimit(1, 1, 100, 10));
    order_book->AddOrder(Order::BuyLimit(2, 1, 105, 15));
    order_book->AddOrder(Order::BuyLimit(3, 1, 102, 20));
    
    // 添加多个卖单
    order_book->AddOrder(Order::SellLimit(4, 1, 110, 25));
    order_book->AddOrder(Order::SellLimit(5, 1, 108, 30));
    order_book->AddOrder(Order::SellLimit(6, 1, 112, 35));
    
    // 验证最佳买卖价格
    REQUIRE(order_book->best_bid_price() == 105);
    REQUIRE(order_book->best_ask_price() == 108);
}

TEST_CASE_METHOD(OrderBookTestFixture, "PriceLevels", "测试价格水平功能")
{
    // 添加多个价格水平的订单
    order_book->AddOrder(Order::BuyLimit(1, 1, 100, 10));
    order_book->AddOrder(Order::BuyLimit(2, 1, 100, 15)); // 同一价格水平
    order_book->AddOrder(Order::BuyLimit(3, 1, 105, 20)); // 不同价格水平
    
    // 验证价格水平数量
    REQUIRE(order_book->bids().size() == 2);
}

TEST_CASE_METHOD(OrderBookTestFixture, "CalculateTrailingStopPrice", "测试计算尾随止损价格功能")
{
    // 测试买入订单的尾随止损价格计算
    uint64_t buy_stop_price = order_book->CalculateTrailingStopPrice(OrderSide::BUY, 100, 5, 2, 110);
    REQUIRE(buy_stop_price == 105); // 100 + 5 = 105, 110 - 5 = 105 (更好的价格), 110 - 105 = 5 >= 2, 返回105
    
    // 测试卖出订单的尾随止损价格计算
    uint64_t sell_stop_price = order_book->CalculateTrailingStopPrice(OrderSide::SELL, 100, 5, 2, 90);
    REQUIRE(sell_stop_price == 95); // 100 - 5 = 95, 90 + 5 = 95 (更好的价格), 95 - 90 = 5 >= 2, 返回95
}

TEST_CASE_METHOD(OrderBookTestFixture, "OrderMatching", "测试订单匹配功能")
{
    // 添加卖单
    order_book->AddOrder(Order::SellLimit(1, 1, 105, 15));
    
    // 添加买单，应该与卖单匹配
    Order buy_order = Order::BuyLimit(2, 1, 105, 10);
    ErrorCode result = order_book->AddOrder(buy_order);
    
    // 验证匹配成功
    REQUIRE(result == ErrorCode::OK);
}

TEST_CASE_METHOD(OrderBookTestFixture, "MarketOrder", "测试市场订单功能")
{
    // 添加卖单
    order_book->AddOrder(Order::SellLimit(1, 1, 105, 15));
    order_book->AddOrder(Order::SellLimit(2, 1, 110, 20));
    
    // 添加市场买单
    Order market_order = Order::BuyMarket(3, 1, 30);
    ErrorCode result = order_book->AddOrder(market_order);
    
    // 验证市场订单执行成功
    REQUIRE(result == ErrorCode::OK);
}

TEST_CASE_METHOD(OrderBookTestFixture, "StopOrder", "测试止损订单功能")
{
    // 添加止损买单
    Order stop_order = Order::BuyStop(1, 1, 110, 10);
    ErrorCode result = order_book->AddOrder(stop_order);
    
    // 验证止损订单添加成功
    REQUIRE(result == ErrorCode::OK);
}

TEST_CASE_METHOD(OrderBookTestFixture, "TrailingStopOrder", "测试尾随止损订单功能")
{
    // 添加尾随止损卖单
    Order trailing_order = Order::TrailingSellStop(1, 1, 100, 10, 5, 2);
    ErrorCode result = order_book->AddOrder(trailing_order);
    
    // 验证尾随止损订单添加成功
    REQUIRE(result == ErrorCode::OK);
}

TEST_CASE_METHOD(OrderBookTestFixture, "OrderValidation", "测试订单验证功能")
{
    // 创建有效订单
    Order valid_order = Order::BuyLimit(1, 1, 100, 10);
    REQUIRE(valid_order.Validate() == ErrorCode::OK);
}

TEST_CASE_METHOD(OrderBookTestFixture, "ClearOrderBook", "测试清空订单簿功能")
{
    // 添加多个订单
    order_book->AddOrder(Order::BuyLimit(1, 1, 100, 10));
    order_book->AddOrder(Order::SellLimit(2, 1, 105, 15));
    order_book->AddOrder(Order::BuyStop(3, 1, 110, 20));
    
    // 清空订单簿
    order_book->Clear();
    
    // 验证订单簿已清空
    REQUIRE(order_book->bids().size() == 0);
    REQUIRE(order_book->asks().size() == 0);
    REQUIRE(order_book->total_bid_quantity() == 0);
    REQUIRE(order_book->total_ask_quantity() == 0);
}

TEST_CASE_METHOD(OrderBookTestFixture, "OrderBookStatistics", "测试订单簿统计信息功能")
{
    // 添加多个订单
    order_book->AddOrder(Order::BuyLimit(1, 1, 100, 10));
    order_book->AddOrder(Order::BuyLimit(2, 1, 105, 15));
    order_book->AddOrder(Order::SellLimit(3, 1, 110, 20));
    order_book->AddOrder(Order::SellLimit(4, 1, 115, 25));
    
    // 验证统计信息
    REQUIRE(order_book->total_bid_quantity() == 25);
    REQUIRE(order_book->total_ask_quantity() == 45);
    REQUIRE(order_book->bids().size() == 2);
    REQUIRE(order_book->asks().size() == 2);
}
