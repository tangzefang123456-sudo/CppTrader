#include <iostream>
#include "trader/matching/order_book.h"
#include "trader/matching/order.h"
#include "trader/matching/symbol.h"
#include "trader/matching/market_manager.h"
#include "trader/matching/market_handler.h"

using namespace CppTrader::Matching;

// 极简的MarketHandler实现，仅记录关键事件
class MinimalMarketHandler : public MarketHandler
{
public:
    void onOrderAdded(const Order& order) override 
    {
        std::cout << (order.Side == OrderSide::BUY ? "买入" : "卖出") << "订单添加: ID=" << order.Id 
                  << ", 价格=" << order.Price << ", 数量=" << order.Quantity << std::endl;
    }
    void onOrderExecuted(const Order& order, uint64_t price, uint64_t quantity) override 
    {
        std::cout << "订单执行: ID=" << order.Id << ", 价格=" << price << ", 数量=" << quantity << std::endl;
    }
    void onOrderFilled(const Order& order) override 
    {
        std::cout << "订单完全填充: ID=" << order.Id << std::endl;
    }
    void onOrderRejected(const Order& order, ErrorCode error) override 
    {
        std::cout << "订单拒绝: ID=" << order.Id << ", 错误=" << static_cast<int>(error) << std::endl;
    }
    // 其他事件处理方法留空
    void onOrderReduce(const Order&, uint64_t) override {} 
    void onOrderDeleted(const Order&) override {} 
    void onOrderPartiallyFilled(const Order&, uint64_t, uint64_t) override {} 
    void onOrderStopped(const Order&) override {} 
    void onOrderUpdated(const Order&) override {} 
    void onOrderCanceled(const Order&) override {} 
    void onOrderExpired(const Order&) override {} 
    void onOrderTriggered(const Order&) override {} 
    void onOrderActivated(const Order&) override {} 
    void onOrderSuspended(const Order&) override {} 
    void onOrderResumed(const Order&) override {} 
    void onOrderReset(const Order&) override {} 
    void onOrderClosed(const Order&) override {} 
    void onOrderModified(const Order&) override {} 
    void onOrderReplaced(const Order&) override {} 
    void onOrderResubmitted(const Order&) override {} 
    void onOrderRouted(const Order&) override {} 
    void onOrderAccepted(const Order&) override {} 
    void onOrderConfirmed(const Order&) override {} 
};

int main()
{
    std::cout << "OrderBook极简测试程序\n";
    std::cout << "============================\n";

    try
    {
        MinimalMarketHandler handler;
        MarketManager manager(handler);

        // 创建并添加Symbol
        Symbol symbol(1, "TEST");
        manager.AddSymbol(symbol);
        manager.AddOrderBook(symbol);
        manager.EnableMatching();

        std::cout << "\n添加测试订单:\n";
        std::cout << "----------------------------\n";

        // 添加卖单（价格100，数量10）
        Order sell_order = Order::SellLimit(1, 1, 100, 10);
        manager.AddOrder(sell_order);

        // 添加买单（价格100，数量5）
        Order buy_order = Order::BuyLimit(2, 1, 100, 5);
        manager.AddOrder(buy_order);

        // 显示OrderBook状态
        const OrderBook* order_book = manager.GetOrderBook(1);
        if (order_book)
        {
            std::cout << "\nOrderBook状态:\n";
            std::cout << "----------------------------\n";
            std::cout << "订单总数: " << order_book->size() << std::endl;
            
            auto best_bid = order_book->best_bid();
            auto best_ask = order_book->best_ask();
            
            std::cout << "最佳买价: " << (best_bid ? std::to_string(best_bid->Price) : "无") 
                      << " (数量: " << (best_bid ? std::to_string(best_bid->TotalQuantity) : "0") << ")" << std::endl;
            std::cout << "最佳卖价: " << (best_ask ? std::to_string(best_ask->Price) : "无") 
                      << " (数量: " << (best_ask ? std::to_string(best_ask->TotalQuantity) : "0") << ")" << std::endl;
        }

        std::cout << "\n============================\n";
        std::cout << "测试完成！\n";
        return 0;
    }
    catch (const std::exception& e)
    {
        std::cerr << "异常: " << e.what() << std::endl;
        return 1;
    }
}
