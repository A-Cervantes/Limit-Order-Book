#pragma once

// Libraries for data structures
#include <functional>
#include <list>
#include <map>
#include <optional>
#include <unordered_map>

// Custom headers
#include "Order.hpp"

// Represents all orders at a particular price
class PriceLevel
{
   private:
    std::list<ord::Order> orders;

   public:
    bool empty() const;

    // Access the orders at this price level
    std::list<ord::Order>& getOrders();

    // Remove an order using its iterator
    bool cancelOrder(std::list<ord::Order>::iterator it);
};

// Representation of Order Book
class OrderBook
{
   private:
    // Price levels organized by price
    std::map<ord::Price, PriceLevel, std::greater<ord::Price>> bids;
    std::map<ord::Price, PriceLevel> asks;

    // Information needed to locate an order efficiently
    struct OrderLocation
    {
        PriceLevel* priceLevel;
        std::list<ord::Order>::iterator orderIterator;
        ord::Side side;
        ord::Price price;
    };

    // Maps order ID to its location in the book
    std::unordered_map<ord::Identifier, OrderLocation> orderLookupTable;

   public:
    // Best prices
    std::optional<ord::Price> getBestAsk() const;
    std::optional<ord::Price> getBestBid() const;

    // Order management
    bool cancelOrder(ord::Identifier id);
    bool addOrder(const ord::Order& order);
};
