#pragma once
#include "Order.h"
#include "Trade.h"
#include <map>
#include <vector>
#include <functional>

class OrderBook{
    private:
    std::map<uint64_t, std::vector<Order>, std::greater<uint64_t>> buyOrders; // highest price first
    std::map<uint64_t, std::vector<Order>> sellOrders;  // lowest price first (default behavior)
    std::vector<Trade> tradeHistory;
    uint64_t nextTradeID =1;
    
    void matchOrders();
    void cancelOrder(const Order& order);

    public:
    void processOrder(const Order& order);
    std::vector<Trade> getTrades() const;


};