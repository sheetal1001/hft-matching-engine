#pragma once
#include <cstdint>

struct Trade {
uint64_t tradeID;
uint64_t buyerOrderID;
uint64_t sellerOrderID;
uint64_t price;
uint64_t quantity;
uint64_t timestamp;

};