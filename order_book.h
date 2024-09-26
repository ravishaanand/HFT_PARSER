
#ifndef CPPTRADER_MATCHING_ORDER_BOOK_H
#define CPPTRADER_MATCHING_ORDER_BOOK_H

#include "level.h"
#include "symbol.h"
#include "bintree_avl.h"


//! Order book
/*!
    Order book is used to keep buy and sell orders in a price level order.

    Not thread-safe.
*/
class OrderBook
{
public:
    //! Price level container
    typedef AVLTree Levels;

    OrderBook(const OrderBook&) = delete;
    OrderBook(OrderBook&&) = delete;
    ~OrderBook();

    OrderBook& operator=(const OrderBook&) = delete;
    OrderBook& operator=(OrderBook&&) = delete;

    //! Check if the order book is not empty
    //explicit operator bool() const noexcept { return !empty(); }

    //! Is the order book empty?
    //bool empty() const noexcept { return size() == 0; }

    //! Get the order book size
    //size_t size() const noexcept { return _bids.size() + _asks.size(); }

    //! Get the order book symbol
    const Symbol& symbol() const noexcept { return _symbol; }

    //! Get the order book best bid price level
    const LevelNode* best_bid() const noexcept { return _best_bid; }
    //! Get the order book best ask price level
    const LevelNode* best_ask() const noexcept { return _best_ask; }

    //! Get the order book bids container
    const Levels& bids() const noexcept { return _bids; }
    //! Get the order book asks container
    const Levels& asks() const noexcept { return _asks; }

   
    //! Get the order book bid price level with the given price
    /*!
        \param price - Price
        \return Pointer to the order book bid price level with the given price or nullptr
    */
    const LevelNode* GetBid(uint64_t price) const noexcept;
    //! Get the order book ask price level with the given price
    /*!
        \param price - Price
        \return Pointer to the order book ask price level with the given price or nullptr
    */
    const LevelNode* GetAsk(uint64_t price) const noexcept;

    //! Get the order book buy stop level with the given price
    /*!
        \param price - Price
        \return Pointer to the order book buy stop level with the given price or nullptr
    */


private:
    // Market manager
   
    // Order book symbol
    Symbol _symbol;

    // Bid/Ask price levels
    LevelNode* _best_bid;
    LevelNode* _best_ask;
    Levels _bids;
    Levels _asks;

    // Price level management
    LevelNode* GetNextLevel(LevelNode* level) noexcept;
    LevelNode* AddLevel(OrderNode* order_ptr);
    LevelNode* DeleteLevel(OrderNode* order_ptr);

    // Orders management
    LevelUpdate AddOrder(OrderNode* order_ptr);
    LevelUpdate ReduceOrder(OrderNode* order_ptr, uint64_t quantity, uint64_t hidden, uint64_t visible);
    LevelUpdate DeleteOrder(OrderNode* order_ptr);

    // Buy/Sell stop orders levels
    LevelNode* _best_buy_stop;
    LevelNode* _best_sell_stop;
    Levels _buy_stop;
    Levels _sell_stop;

   
    
};


#include "order_book.inl"

#endif // CPPTRADER_MATCHING_ORDER_BOOK_H
