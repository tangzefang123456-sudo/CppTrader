#include <iostream>
#include <memory>
#include "trader/matching/order_book.h"
#include "trader/matching/order.h"
#include "trader/matching/symbol.h"
#include "trader/matching/market_manager.h"
#include "trader/matching/market_handler.h"

using namespace CppTrader::Matching;

// 简单的MarketHandler实现，用于记录事件
class SimpleMarketHandler : public MarketHandler
{
public:
    void onOrderAdded(const Order& order) override 
    {
        std::cout << "订单已添加: ID=" << order.Id << ", 价格=" << order.Price << ", 数量=" << order.Quantity << std::endl;
    }
    void onOrderExecuted(const Order& order, uint64_t price, uint64_t quantity) override 
    {
        std::cout << "订单已执行: ID=" << order.Id << ", 价格=" << price << ", 数量=" << quantity << std::endl;
    }
    void onOrderFilled(const Order& order) override 
    {
        std::cout << "订单已完全填充: ID=" << order.Id << std::endl;
    }
    void onOrderRejected(const Order& order, ErrorCode error) override 
    {
        std::cout << "订单已拒绝: ID=" << order.Id << ", 错误代码=" << static_cast<int>(error) << std::endl;
    }
    // 其他事件处理方法（空实现）
    void onOrderReduce(const Order& order, uint64_t quantity) override {}
    void onOrderDeleted(const Order& order) override {}
    void onOrderPartiallyFilled(const Order& order, uint64_t price, uint64_t quantity) override {}
    void onOrderStopped(const Order& order) override {}
    void onOrderUpdated(const Order& order) override {}
    void onOrderCanceled(const Order& order) override {}
    void onOrderExpired(const Order& order) override {}
    void onOrderTriggered(const Order& order) override {}
    void onOrderActivated(const Order& order) override {}
    void onOrderSuspended(const Order& order) override {}
    void onOrderResumed(const Order& order) override {}
    void onOrderReset(const Order& order) override {}
    void onOrderClosed(const Order& order) override {}
    void onOrderModified(const Order& order) override {}
    void onOrderReplaced(const Order& order) override {}
    void onOrderResubmitted(const Order& order) override {}
    void onOrderRouted(const Order& order) override {}
    void onOrderAccepted(const Order& order) override {}
    void onOrderConfirmed(const Order& order) override {}
};

int main()
{
    std::cout << "OrderBook类测试程序开始..." << std::endl;
    std::cout << "==========================================" << std::endl;

    try
    {
        // 创建市场处理器和市场管理器
        SimpleMarketHandler handler;
        MarketManager manager(handler);

        // 创建并添加Symbol
        char symbol_name[] = "TEST";
        Symbol symbol(1, symbol_name);
        ErrorCode symbol_error = manager.AddSymbol(symbol);
        std::cout << "添加Symbol结果: 错误代码=" << static_cast<int>(symbol_error) << std::endl;

        // 添加OrderBook
        ErrorCode book_error = manager.AddOrderBook(symbol);
        std::cout << "添加OrderBook结果: 错误代码=" << static_cast<int>(book_error) << std::endl;

        // 启用自动匹配
        manager.EnableMatching();
        std::cout << "自动匹配已启用" << std::endl;

        std::cout << "\n==========================================" << std::endl;
        std::cout << "测试添加订单..." << std::endl;
        std::cout << "==========================================" << std::endl;

        // 添加卖单（价格100，数量10）
        Order sell_order = Order::SellLimit(1, 1, 100, 10);
        ErrorCode sell_error = manager.AddOrder(sell_order);
        std::cout << "添加卖单结果: 错误代码=" << static_cast<int>(sell_error) << std::endl;

        // 添加买单（价格100，数量5）
        Order buy_order = Order::BuyLimit(2, 1, 100, 5);
        ErrorCode buy_error = manager.AddOrder(buy_order);
        std::cout << "添加买单结果: 错误代码=" << static_cast<int>(buy_error) << std::endl;

        // 获取OrderBook并显示状态
        const OrderBook* order_book = manager.GetOrderBook(1);
        if (order_book)
        {
            std::cout << "\n==========================================" << std::endl;
            std::cout << "OrderBook状态:" << std::endl;
            std::cout << "==========================================" << std::endl;
            std::cout << "订单总数: " << order_book->size() << std::endl;
            
            if (order_book->best_bid())
                std::cout << "最佳买价: " << order_book->best_bid()->Price << ", 数量: " << order_book->best_bid()->TotalQuantity << std::endl;
            else
                std::cout << "无买价" << std::endl;
            
            if (order_book->best_ask())
                std::cout << "最佳卖价: " << order_book->best_ask()->Price << ", 数量: " << order_book->best_ask()->TotalQuantity << std::endl;
            else
                std::cout << "无卖价" << std::endl;
        }

        std::cout << "\n==========================================" << std::endl;
        std::cout << "测试完成！" << std::endl;
        std::cout << "==========================================" << std::endl;

        return 0;
    }
    catch (const std::exception& e)
    {
        std::cerr << "发生异常: " << e.what() << std::endl;
        return 1;
    }
    catch (...)
    {
        std::cerr << "发生未知异常" << std::endl;
        return 2;
    }
}
