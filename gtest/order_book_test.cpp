#include <gtest/gtest.h>
#include <trader/matching/market_manager.h>
#include <trader/matching/order_book.h>

using namespace CppTrader::Matching;

class OrderBookTest : public ::testing::Test {
protected:
    MarketManager market_manager;
    Symbol symbol;

    void SetUp() override {
        // 设置测试用的Symbol
        symbol.Id = 1;
        symbol.Name = "TEST";
        symbol.PricePrecision = 2;
        symbol.PriceScale = 100;
        symbol.AmountPrecision = 8;
        symbol.AmountScale = 100000000;
        symbol.MinPrice = 0;
        symbol.MaxPrice = 1000000;
        symbol.MinAmount = 1;
        symbol.MaxAmount = 1000000;
        symbol.MinVolume = 1;
        symbol.MaxVolume = 100000000;

        // 添加Symbol和OrderBook
        market_manager.AddSymbol(symbol);
        market_manager.AddOrderBook(symbol);
    }

    void TearDown() override {
        // 清理资源
        market_manager.DeleteOrderBook(symbol.Id);
        market_manager.DeleteSymbol(symbol.Id);
    }
};

// 测试添加和删除订单
TEST_F(OrderBookTest, AddAndDeleteOrder) {
    // 创建买单
    Order buy_order;
    buy_order.Id = 1;
    buy_order.SymbolId = symbol.Id;
    buy_order.Side = OrderSide::BUY;
    buy_order.Type = OrderType::LIMIT;
    buy_order.Price = 10000;  // 100.00
    buy_order.Quantity = 100;
    buy_order.LeavesQuantity = 100;

    // 添加订单
    EXPECT_EQ(market_manager.AddOrder(buy_order), ErrorCode::OK);

    // 验证订单是否存在
    const Order* order = market_manager.GetOrder(1);
    EXPECT_NE(order, nullptr);
    EXPECT_EQ(order->Id, 1);
    EXPECT_EQ(order->Price, 10000);
    EXPECT_EQ(order->Quantity, 100);

    // 删除订单
    EXPECT_EQ(market_manager.DeleteOrder(1), ErrorCode::OK);

    // 验证订单是否已删除
    order = market_manager.GetOrder(1);
    EXPECT_EQ(order, nullptr);
}

// 测试订单匹配
TEST_F(OrderBookTest, OrderMatching) {
    // 启用自动匹配
    market_manager.EnableMatching();

    // 创建卖单
    Order sell_order;
    sell_order.Id = 1;
    sell_order.SymbolId = symbol.Id;
    sell_order.Side = OrderSide::SELL;
    sell_order.Type = OrderType::LIMIT;
    sell_order.Price = 10000;  // 100.00
    sell_order.Quantity = 100;
    sell_order.LeavesQuantity = 100;
    EXPECT_EQ(market_manager.AddOrder(sell_order), ErrorCode::OK);

    // 创建买单，价格更高，应该立即匹配
    Order buy_order;
    buy_order.Id = 2;
    buy_order.SymbolId = symbol.Id;
    buy_order.Side = OrderSide::BUY;
    buy_order.Type = OrderType::LIMIT;
    buy_order.Price = 10100;  // 101.00
    buy_order.Quantity = 100;
    buy_order.LeavesQuantity = 100;
    EXPECT_EQ(market_manager.AddOrder(buy_order), ErrorCode::OK);

    // 验证订单是否已执行
    const Order* order1 = market_manager.GetOrder(1);
    const Order* order2 = market_manager.GetOrder(2);
    EXPECT_EQ(order1->LeavesQuantity, 0);
    EXPECT_EQ(order2->LeavesQuantity, 0);
}

// 测试获取买卖盘
TEST_F(OrderBookTest, GetBidAndAsk) {
    // 添加多个买单
    for (int i = 0; i < 5; ++i) {
        Order order;
        order.Id = i + 1;
        order.SymbolId = symbol.Id;
        order.Side = OrderSide::BUY;
        order.Type = OrderType::LIMIT;
        order.Price = 10000 + i * 100;  // 100.00, 101.00, 102.00, 103.00, 104.00
        order.Quantity = 100;
        order.LeavesQuantity = 100;
        EXPECT_EQ(market_manager.AddOrder(order), ErrorCode::OK);
    }

    // 添加多个卖单
    for (int i = 0; i < 5; ++i) {
        Order order;
        order.Id = i + 6;
        order.SymbolId = symbol.Id;
        order.Side = OrderSide::SELL;
        order.Type = OrderType::LIMIT;
        order.Price = 11000 + i * 100;  // 110.00, 111.00, 112.00, 113.00, 114.00
        order.Quantity = 100;
        order.LeavesQuantity = 100;
        EXPECT_EQ(market_manager.AddOrder(order), ErrorCode::OK);
    }

    // 获取订单簿
    const OrderBook* order_book = market_manager.GetOrderBook(symbol.Id);
    EXPECT_NE(order_book, nullptr);

    // 验证最佳买卖价
    const LevelNode* best_bid = order_book->GetBestBid();
    const LevelNode* best_ask = order_book->GetBestAsk();
    EXPECT_NE(best_bid, nullptr);
    EXPECT_NE(best_ask, nullptr);
    EXPECT_EQ(best_bid->Price, 10400);  // 最高买价
    EXPECT_EQ(best_ask->Price, 11000);  // 最低卖价
}

// 测试减少订单数量
TEST_F(OrderBookTest, ReduceOrderQuantity) {
    // 创建订单
    Order order;
    order.Id = 1;
    order.SymbolId = symbol.Id;
    order.Side = OrderSide::BUY;
    order.Type = OrderType::LIMIT;
    order.Price = 10000;
    order.Quantity = 100;
    order.LeavesQuantity = 100;
    EXPECT_EQ(market_manager.AddOrder(order), ErrorCode::OK);

    // 减少订单数量
    EXPECT_EQ(market_manager.ReduceOrder(1, 50), ErrorCode::OK);

    // 验证订单数量已减少
    const Order* updated_order = market_manager.GetOrder(1);
    EXPECT_NE(updated_order, nullptr);
    EXPECT_EQ(updated_order->LeavesQuantity, 50);
}

// 测试修改订单
TEST_F(OrderBookTest, ModifyOrder) {
    // 创建订单
    Order order;
    order.Id = 1;
    order.SymbolId = symbol.Id;
    order.Side = OrderSide::BUY;
    order.Type = OrderType::LIMIT;
    order.Price = 10000;
    order.Quantity = 100;
    order.LeavesQuantity = 100;
    EXPECT_EQ(market_manager.AddOrder(order), ErrorCode::OK);

    // 修改订单价格和数量
    EXPECT_EQ(market_manager.ModifyOrder(1, 10500, 150), ErrorCode::OK);

    // 验证订单已修改
    const Order* updated_order = market_manager.GetOrder(1);
    EXPECT_NE(updated_order, nullptr);
    EXPECT_EQ(updated_order->Price, 10500);
    EXPECT_EQ(updated_order->Quantity, 150);
    EXPECT_EQ(updated_order->LeavesQuantity, 150);
}

// 测试市价订单
TEST_F(OrderBookTest, MarketOrder) {
    // 启用自动匹配
    market_manager.EnableMatching();

    // 添加多个卖单
    for (int i = 0; i < 3; ++i) {
        Order order;
        order.Id = i + 1;
        order.SymbolId = symbol.Id;
        order.Side = OrderSide::SELL;
        order.Type = OrderType::LIMIT;
        order.Price = 10000 + i * 100;
        order.Quantity = 50;
        order.LeavesQuantity = 50;
        EXPECT_EQ(market_manager.AddOrder(order), ErrorCode::OK);
    }

    // 创建市价买单
    Order market_order;
    market_order.Id = 4;
    market_order.SymbolId = symbol.Id;
    market_order.Side = OrderSide::BUY;
    market_order.Type = OrderType::MARKET;
    market_order.Quantity = 120;
    market_order.LeavesQuantity = 120;
    EXPECT_EQ(market_manager.AddOrder(market_order), ErrorCode::OK);

    // 验证订单执行情况
    const Order* order1 = market_manager.GetOrder(1);
    const Order* order2 = market_manager.GetOrder(2);
    const Order* order3 = market_manager.GetOrder(3);
    const Order* order4 = market_manager.GetOrder(4);

    EXPECT_EQ(order1->LeavesQuantity, 0);    // 全部成交
    EXPECT_EQ(order2->LeavesQuantity, 0);    // 全部成交
    EXPECT_EQ(order3->LeavesQuantity, 30);   // 剩余30
    EXPECT_EQ(order4->LeavesQuantity, 0);    // 全部成交
}

// 测试止损订单
TEST_F(OrderBookTest, StopOrder) {
    // 启用自动匹配
    market_manager.EnableMatching();

    // 创建止损买单
    Order stop_order;
    stop_order.Id = 1;
    stop_order.SymbolId = symbol.Id;
    stop_order.Side = OrderSide::BUY;
    stop_order.Type = OrderType::STOP;
    stop_order.Price = 11000;
    stop_order.StopPrice = 11000;
    stop_order.Quantity = 100;
    stop_order.LeavesQuantity = 100;
    EXPECT_EQ(market_manager.AddOrder(stop_order), ErrorCode::OK);

    // 添加卖单，价格低于止损价，不会触发
    Order sell_order1;
    sell_order1.Id = 2;
    sell_order1.SymbolId = symbol.Id;
    sell_order1.Side = OrderSide::SELL;
    sell_order1.Type = OrderType::LIMIT;
    sell_order1.Price = 10500;
    sell_order1.Quantity = 100;
    sell_order1.LeavesQuantity = 100;
    EXPECT_EQ(market_manager.AddOrder(sell_order1), ErrorCode::OK);

    // 验证止损订单尚未触发
    const Order* order1 = market_manager.GetOrder(1);
    EXPECT_EQ(order1->LeavesQuantity, 100);

    // 添加卖单，价格等于止损价，触发止损
    Order sell_order2;
    sell_order2.Id = 3;
    sell_order2.SymbolId = symbol.Id;
    sell_order2.Side = OrderSide::SELL;
    sell_order2.Type = OrderType::LIMIT;
    sell_order2.Price = 11000;
    sell_order2.Quantity = 100;
    sell_order2.LeavesQuantity = 100;
    EXPECT_EQ(market_manager.AddOrder(sell_order2), ErrorCode::OK);

    // 验证止损订单已触发并成交
    order1 = market_manager.GetOrder(1);
    const Order* order3 = market_manager.GetOrder(3);
    EXPECT_EQ(order1->LeavesQuantity, 0);
    EXPECT_EQ(order3->LeavesQuantity, 0);
}

// 测试订单簿层级
TEST_F(OrderBookTest, OrderBookLevels) {
    // 添加不同价格的买单
    for (int i = 0; i < 5; ++i) {
        Order order;
        order.Id = i + 1;
        order.SymbolId = symbol.Id;
        order.Side = OrderSide::BUY;
        order.Type = OrderType::LIMIT;
        order.Price = 10000 + i * 100;
        order.Quantity = 100 + i * 20;
        order.LeavesQuantity = 100 + i * 20;
        EXPECT_EQ(market_manager.AddOrder(order), ErrorCode::OK);
    }

    // 获取订单簿
    const OrderBook* order_book = market_manager.GetOrderBook(symbol.Id);
    EXPECT_NE(order_book, nullptr);

    // 验证买单层级
    const LevelNode* bid_level = order_book->GetBestBid();
    int levels_count = 0;
    uint64_t total_volume = 0;

    while (bid_level != nullptr) {
        levels_count++;
        total_volume += bid_level->TotalVolume;
        bid_level = order_book->GetNextBidLevel(bid_level);
    }

    EXPECT_EQ(levels_count, 5);
    EXPECT_EQ(total_volume, 100 + 120 + 140 + 160 + 180);  // 700
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
