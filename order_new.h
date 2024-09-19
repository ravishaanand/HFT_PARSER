#ifndef CPPTRADER_MATCHING_ORDER_H
#define CPPTRADER_MATCHING_ORDER_H

#include <algorithm>
#include <cstdint>
#include <limits>
#include<list.h>


enum class OrderSide : uint8_t
{
    BUY,
    SELL
};



struct Order
{
    //! Order Id
    uint64_t Id;
    //! Symbol Id
    uint32_t SymbolId;
    //! Order side
    OrderSide Side;
    //! Order price
    uint64_t Price;
    
    //! Order quantity
    uint64_t Quantity;


    Order() noexcept = default;
    Order(uint64_t id, uint32_t symbol, OrderSide side, uint64_t price, uint64_t quantity) noexcept: Id(id),
      SymbolId(symbol),
      Side(side),
      Price(price),
      Quantity(quantity){}
    Order(const Order&) noexcept = default;
    Order(Order&&) noexcept = default;
    ~Order() noexcept = default;

    Order& operator=(const Order&) noexcept = default;
    Order& operator=(Order&&) noexcept = default;

   
    //! Is the order with buy side?
    bool IsBuy() const noexcept { return Side == OrderSide::BUY; }
    //! Is the order with sell side?
    bool IsSell() const noexcept { return Side == OrderSide::SELL; }


};

struct LevelNode;

//! Order node
struct OrderNode : public Order, public List<OrderNode>::Node
{
    LevelNode* Level;

    OrderNode(const Order& order) noexcept;
    OrderNode(const OrderNode&) noexcept = default;
    OrderNode(OrderNode&&) noexcept = default;
    ~OrderNode() noexcept = default;

    OrderNode& operator=(const Order& order) noexcept;
    OrderNode& operator=(const OrderNode&) noexcept = default;
    OrderNode& operator=(OrderNode&&) noexcept = default;
};

#include "order.inl"

#endif // CPPTRADER_MATCHING_ORDER_H
