#include "../include/OrderBook.h"
#include <chrono>
#include <algorithm>


void OrderBook::processOrder(const Order& order){
    if(order.orderAction==Action::CANCEL){
        cancelOrder(order);
        return;
    }
    // Action::ADD
    if(order.orderSide== Side::BUY){
        buyOrders[order.Price].push_back(order);
    }
    else{
        sellOrders[order.Price].push_back(order);
    }
    // match every time a new order arrives.
    matchOrders();
}

void OrderBook::cancelOrder(const Order& order){
    // Generic lambda to handle both types of map
    auto cancelOrder = [&](auto & side){

        if(side.find(order.Price)==side.end())return;
        auto & orderList = side[order.Price];
   
        for(auto it=orderList.begin(); it!=orderList.end(); ++it){
            if(it->OrderID==order.OrderID){
                orderList.erase(it);
                break;
            }
        }
        if(orderList.empty()){
            //map.erase(key)
            side.erase(order.Price);
        }
    };
    if(order.orderSide==Side::BUY){
        cancelOrder(buyOrders);
    } else {
        cancelOrder(sellOrders);
    }
}

void OrderBook::matchOrders(){
    
    while(!buyOrders.empty() && !sellOrders.empty()){

        // Iterators to BEST buyOrders and sellOrders respectively
        auto buyIt = buyOrders.begin();
        auto sellIt = sellOrders.begin();

        // trade can happen only when the buyer's price match or exceed the seller's price
        if(buyIt->first >= sellIt->first){

            // buyIt->second is a vector of orders
            Order& currentBuy = buyIt->second.front(); 
            Order& currentSell = sellIt->second.front();

            // determining trade quantity
            int tradeQty = std::min(currentBuy.Quantity , currentSell.Quantity);

            // trade happened
            currentBuy.Quantity-=tradeQty;
            currentSell.Quantity-=tradeQty;

            // create a trade receipt
            Trade newTrade;
            newTrade.tradeID = nextTradeID++;
            newTrade.buyerOrderID = currentBuy.OrderID;
            newTrade.sellerOrderID = currentSell.OrderID;
            newTrade.price = sellIt->first; //sellers get their asking price
            newTrade.quantity = tradeQty;
            newTrade.timestamp = std::chrono::duration_cast<std::chrono::nanoseconds>(
                std::chrono::system_clock::now().time_since_epoch()).count();

            tradeHistory.push_back(newTrade);

            /*std::cout << "[EXECUTION] Trade " << newTrade.tradeID 
                      << ": Order " << newTrade.buyerOrderID 
                      << " bought " << tradeQty 
                      << " from Order " << newTrade.sellerOrderID 
                      << " at $" << newTrade.price << "\n";
                */
            // clean up
            if(currentBuy.Quantity==0){
                // vectorname.erase(vectorname.begin())
                buyIt->second.erase(buyIt->second.begin());
            }
            if(currentSell.Quantity==0){
                sellIt->second.erase(sellIt->second.begin());
            }
            if(buyIt->second.empty()){
                // mapname.erase(iterator)
                buyOrders.erase(buyIt);
            }
            if(sellIt->second.empty()){
                sellOrders.erase(sellIt);
            }

        }
        else{
            break;
        }

    }

}

std::vector<Trade> OrderBook::getTrades() const{
    return tradeHistory;
}