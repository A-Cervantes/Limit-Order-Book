#pragma once

// Libraries for data types
#include <cstdint>

namespace ord
{

    // Basic Properties of an Order
    using Price = std::int64_t;
    using Identifier = std::uint64_t;
    using Quantity = std::uint64_t;

    // Order Side
    enum class Side
    {
        SELL,
        BUY
    };

    // Order Representation
    struct Order
    {
        Side side;
        Identifier id;
        Price price;

        Quantity initialQuantity;
        Quantity remainingQuantity;
    };
};  // namespace ord
