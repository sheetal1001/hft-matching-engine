#include <gtest/gtest.h>
#include "../include/OrderBook.h"

// Test 1: The perfect match
TEST(OrderBookTest, HandlesExactmatch){
    OrderBook book;
    Order buyOrder = {1, 1500000, 100, Side::BUY, Action::ADD}; 
    Order sellOrder = {2, 1500000, 100, Side::SELL, Action::ADD};

    book.processOrder(buyOrder);
    book.processOrder(sellOrder);
    // Expect trade =1
    EXPECT_EQ(book.getTrades().size(),1);
    // Expect traded quantity =100
    EXPECT_EQ(book.getTrades()[0].quantity , 100);
}

// Test 2: The Cancellation
TEST(OrderBookTest, HandlesCancellation) {
    OrderBook book;
    
    Order sellOrder = {1, 1500000, 100, Side::SELL, Action::ADD};
    Order cancelOrder = {1, 1500000, 100, Side::SELL, Action::CANCEL};
    
    book.processOrder(sellOrder);
    book.processOrder(cancelOrder); 
    
    Order buyOrder = {2, 1500000, 100, Side::BUY, Action::ADD};
    book.processOrder(buyOrder);
    
    // expect 0 trades
    EXPECT_EQ(book.getTrades().size(), 0);
}
// Test 3: A big buyer
TEST(OrderBookTest, HandlesSweepingTheBook) {
    OrderBook book;
    
    // Two sellers at different prices
    Order sell1 = {1, 1500000, 100, Side::SELL, Action::ADD}; // $150.00
    Order sell2 = {2, 1500100, 100, Side::SELL, Action::ADD}; // $150.01
    
    Order Buy = {3, 1500500, 150, Side::BUY, Action::ADD};
    
    book.processOrder(sell1);
    book.processOrder(sell2);
    book.processOrder(Buy);
    
    auto trades = book.getTrades();
    
    // Expecting exactly 2 trades to fill the 150 shares
    EXPECT_EQ(trades.size(), 2);
    
    // Trade 1: 100 shares at $150.00
    EXPECT_EQ(trades[0].quantity, 100);
    EXPECT_EQ(trades[0].price, 1500000);
    
    // Trade 2: 50 shares at $150.01
    EXPECT_EQ(trades[1].quantity, 50);
    EXPECT_EQ(trades[1].price, 1500100);

}
// test 4: First in , first out 
TEST(OrderBookTest, HandlesPriceTimePriority) {
    OrderBook book;
    
    // Two sellers at the EXACT same price
    Order earlySeller = {1, 1500000, 100, Side::SELL, Action::ADD};
    Order lateSeller  = {2, 1500000, 100, Side::SELL, Action::ADD};
    
    // Buyer only wants 100 shares
    Order buyer = {3, 1500000, 100, Side::BUY, Action::ADD};
    
    book.processOrder(earlySeller);
    book.processOrder(lateSeller);
    book.processOrder(buyer);
    
    auto trades = book.getTrades();
    
    EXPECT_EQ(trades.size(), 1);
    
    // The trade MUST be awarded to Order ID 1, not Order ID 2
    EXPECT_EQ(trades[0].sellerOrderID, 1);
}