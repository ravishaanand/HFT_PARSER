
#ifndef CPPTRADER_MATCHING_LEVEL_H
#define CPPTRADER_MATCHING_LEVEL_H

#include "order_new.h"
#include<list.h>
#include "bintree_avl.h"


//! Price level type
enum class LevelType : uint8_t
{
    BID,
    ASK
};

//! Price level
struct Level
{
    //! Level type
    LevelType Type;
    //! Level price
    uint64_t Price;
    //! Level volume
    uint64_t TotalVolume;
    //! Level orders
    size_t Orders;

    Level(LevelType type, uint64_t price) noexcept;
    Level(const Level&) noexcept = default;
    Level(Level&&) noexcept = default;
    ~Level() noexcept = default;

    Level& operator=(const Level&) noexcept = default;
    Level& operator=(Level&&) noexcept = default;

    // Price level comparison
    friend bool operator==(const Level& level1, const Level& level2) noexcept
    { return level1.Price == level2.Price; }
    friend bool operator!=(const Level& level1, const Level& level2) noexcept
    { return level1.Price != level2.Price; }
    friend bool operator<(const Level& level1, const Level& level2) noexcept
    { return level1.Price < level2.Price; }
    friend bool operator>(const Level& level1, const Level& level2) noexcept
    { return level1.Price > level2.Price; }
    friend bool operator<=(const Level& level1, const Level& level2) noexcept
    { return level1.Price <= level2.Price; }
    friend bool operator>=(const Level& level1, const Level& level2) noexcept
    { return level1.Price >= level2.Price; }

    template <class TOutputStream>
    friend TOutputStream& operator<<(TOutputStream& stream, const Level& level);

    //! Is the bid price level?
    bool IsBid() const noexcept { return Type == LevelType::BID; }
    //! Is the ask price level?
    bool IsAsk() const noexcept { return Type == LevelType::ASK; }
};

//! Price level node
struct LevelNode : public Level, public AVLTree
{
    //! Price level orders
    List<OrderNode> OrderList;

    LevelNode(LevelType type, uint64_t price) noexcept;
    LevelNode(const Level& level) noexcept;
    LevelNode(const LevelNode&) noexcept = default;
    LevelNode(LevelNode&&) noexcept = default;
    ~LevelNode() noexcept = default;

    LevelNode& operator=(const Level& level) noexcept;
    LevelNode& operator=(const LevelNode&) noexcept = default;
    LevelNode& operator=(LevelNode&&) noexcept = default;

    // Price level comparison
    friend bool operator==(const LevelNode& level1, const LevelNode& level2) noexcept
    { return level1.Price == level2.Price; }
    friend bool operator!=(const LevelNode& level1, const LevelNode& level2) noexcept
    { return level1.Price != level2.Price; }
    friend bool operator<(const LevelNode& level1, const LevelNode& level2) noexcept
    { return level1.Price < level2.Price; }
    friend bool operator>(const LevelNode& level1, const LevelNode& level2) noexcept
    { return level1.Price > level2.Price; }
    friend bool operator<=(const LevelNode& level1, const LevelNode& level2) noexcept
    { return level1.Price <= level2.Price; }
    friend bool operator>=(const LevelNode& level1, const LevelNode& level2) noexcept
    { return level1.Price >= level2.Price; }
};


#endif // CPPTRADER_MATCHING_LEVEL_H
