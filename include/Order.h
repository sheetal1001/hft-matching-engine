#pragma once // Prevents the file from included more than once
#include <cstdint>

enum class Side {
    BUY,
    SELL
};

enum class Action{
    ADD,
    CANCEL
};

struct Order{
    uint64_t OrderID;
    uint64_t Price;
    uint64_t Quantity;
    Side orderSide;
    Action orderAction;
};