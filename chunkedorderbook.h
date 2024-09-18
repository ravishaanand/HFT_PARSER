#include <boost/interprocess/containers/stable_vector.hpp>
#include <boost/interprocess/managed_shared_memory.hpp>
#include <boost/interprocess/allocators/allocator.hpp>
#include <bitset>
#include <unordered_map>
#include <cstring>

namespace bip = boost::interprocess;

const int CHUNK_SIZE = 4;  // Define chunk size
const int TOTAL_PRICE_LEVELS = 128; // Total price levels

// Define the shared memory allocator
template <typename T>
using ShmemAllocator = bip::allocator<T, bip::managed_shared_memory::segment_manager>;

// Updated Order structure
struct Order {
    uint16_t packetsize_;
    uint32_t seqnumber_;
    char msgtype_;
    uint32_t timestamp_;
    uint32_t orderrefno_;
    char side_[2];
    uint32_t size_;
    uint32_t newsize_;
    char stockticker_[9];
    double price_;

    // Constructor to initialize all fields
    Order(uint16_t packetsize, uint32_t seqnumber, char msgtype, uint32_t timestamp, uint32_t orderrefno,
          const char* side, uint32_t size, uint32_t newsize, const char* stockticker, double price)
        : packetsize_(packetsize), seqnumber_(seqnumber), msgtype_(msgtype), timestamp_(timestamp),
          orderrefno_(orderrefno), size_(size), newsize_(newsize), price_(price) {
        strncpy(side_, side, 2);
        strncpy(stockticker_, stockticker, 9);
    }
};

// Chunked order book class
class ChunkedOrderBook {
private:
    using BitsetVector = std::vector<std::bitset<CHUNK_SIZE>, ShmemAllocator<std::bitset<CHUNK_SIZE>>>;
    using OrderMap = std::unordered_map<double, Order, std::hash<double>, std::equal_to<double>, ShmemAllocator<std::pair<const double, Order>>>;

    BitsetVector bidChunks;
    BitsetVector askChunks;

    OrderMap bidOrders;
    OrderMap askOrders;

public:
    // Constructor
    ChunkedOrderBook(bip::managed_shared_memory& segment)
        : bidChunks(segment.get_segment_manager()), askChunks(segment.get_segment_manager()),
          bidOrders(segment.get_segment_manager()), askOrders(segment.get_segment_manager()) {
        int totalChunks = (TOTAL_PRICE_LEVELS + CHUNK_SIZE - 1) / CHUNK_SIZE;
        bidChunks.resize(totalChunks);
        askChunks.resize(totalChunks);
    }

    // Add a new order to the order book
    void addOrder(uint16_t packetsize, uint32_t seqnumber, char msgtype, uint32_t timestamp, uint32_t orderrefno,
                  const char* side, uint32_t size, uint32_t newsize, const char* stockticker, double price) {
        int chunkIndex = getChunkIndex(price);
        int bitPosition = getBitPositionInChunk(price);

        Order newOrder(packetsize, seqnumber, msgtype, timestamp, orderrefno, side, size, newsize, stockticker, price);

        if (strcmp(side, "B") == 0) { // Bid
            bidChunks[chunkIndex].set(bitPosition);
            bidOrders[price] = newOrder;
        } else { // Ask
            askChunks[chunkIndex].set(bitPosition);
            askOrders[price] = newOrder;
        }
    }

    // Remove an order from the order book
    void removeOrder(uint32_t orderrefno, double price, const char* side) {
        int chunkIndex = getChunkIndex(price);
        int bitPosition = getBitPositionInChunk(price);

        if (strcmp(side, "B") == 0) { // Bid
            bidChunks[chunkIndex].reset(bitPosition);
            bidOrders.erase(price);
        } else { // Ask
            askChunks[chunkIndex].reset(bitPosition);
            askOrders.erase(price);
        }
    }

    // Modify an existing order's size
    void modifyOrder(uint32_t orderrefno, double price, uint32_t newSize, const char* side) {
        if (strcmp(side, "B") == 0) {
            bidOrders[price].newsize_ = newSize;
        } else {
            askOrders[price].newsize_ = newSize;
        }
    }

    // Find the next valid price level after an invalidation
    double findNextValidPrice(double currentPrice, const char* side) {
        BitsetVector& chunks = (strcmp(side, "B") == 0) ? bidChunks : askChunks;
        OrderMap& orders = (strcmp(side, "B") == 0) ? bidOrders : askOrders;

        int chunkIndex = getChunkIndex(currentPrice);
        int bitPosition = getBitPositionInChunk(currentPrice);

        // Linear search through chunks
        for (int i = chunkIndex; i < chunks.size(); ++i) {
            if (chunks[i].any()) {  // If there's at least one valid entry in the chunk
                // Binary search within the chunk
                for (int j = (i == chunkIndex ? bitPosition : 0); j < CHUNK_SIZE; ++j) {
                    if (chunks[i].test(j)) {
                        double nextValidPrice = i * CHUNK_SIZE + j;
                        if (orders.find(nextValidPrice) != orders.end()) {
                            return nextValidPrice;
                        }
                    }
                }
            }
        }
        return -1; // No valid price found
    }

private:
    int getChunkIndex(double priceLevel) {
        return static_cast<int>(priceLevel) / CHUNK_SIZE;
    }

    int getBitPositionInChunk(double priceLevel) {
        return static_cast<int>(priceLevel) % CHUNK_SIZE;
    }
};
