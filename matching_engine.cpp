// #include <stdio.h>
// #include <strings.h>
// #include <stdlib.h>

// // Configuration
// #define UNROLL_STRCPY
// #define MAX_NUM_ORDERS 1010000
// #define MAX_PRICE 1000000
// #define MIN_PRICE 1

// #ifdef DEBUG
// #define ASSERT(c) do {                                                  \
//   if (!(c)) { fprintf(stderr, "ASSERT failure at line %d\n", __LINE__); \
//     exit(1); }} while(0)
// #else
// #define ASSERT(c)
// #endif

// #ifdef UNROLL_STRCPY
// #define COPY_STRING(dst, src) do {		         \
//   dst[0] = src[0]; dst[1] = src[1]; dst[2] = src[2];     \
//   dst[3] = src[3]; /* dst[4] = src[4]; */		 \
// } while(0)
// #else
// #include <string.h>
// #define COPY_STRING(dst, src) strcpy(dst, src)
// #endif

// // Type Definitions
// typedef unsigned int t_size;
// typedef unsigned int t_price;
// typedef unsigned int t_orderid;

// typedef struct orderBookEntry {
//   t_size size;                     /* Order size                        */
//   struct orderBookEntry *next;     /* Next entry in the pricePoint list */
//   char trader[4];
// } orderBookEntry_t;

// typedef struct pricePoint {
//   orderBookEntry_t *listHead;
//   orderBookEntry_t *listTail;
// } pricePoint_t;

// typedef struct {
//   char symbol[5];
//   t_price price;
//   t_size size;
//   int side;        // 0 = buy, 1 = sell
//   char trader[4];
// } t_order;

// typedef struct {
//   char symbol[5];
//   t_price price;
//   t_size size;
//   int side;        // 0 = buy, 1 = sell
//   char trader[5];
// } t_execution;

// // Global Variables
// static pricePoint_t pricePoints[MAX_PRICE + 1];
// static t_orderid curOrderID;
// static unsigned int askMin;
// static unsigned int bidMax;
// static orderBookEntry_t arenaBookEntries[MAX_NUM_ORDERS];
// static orderBookEntry_t *arenaPtr;

// // Function Declarations
// void init();
// void destroy();
// t_orderid limit(t_order order);
// void cancel(t_orderid id);
// void EXECUTE_TRADE(const char *symbol, const char *buyTrader,
//                    const char *sellTrader, t_price tradePrice, 
//                    t_size tradeSize);
// void execution(t_execution exec);
// void ppInsertOrder(pricePoint_t *ppEntry, orderBookEntry_t *entry);

// // Function Definitions
// void init() {
//   bzero(pricePoints, (MAX_PRICE + 1) * sizeof(pricePoint_t));  
//   bzero(arenaBookEntries, MAX_NUM_ORDERS * sizeof(orderBookEntry_t));
//   arenaPtr = arenaBookEntries;
//   curOrderID = 0;
//   askMin = MAX_PRICE + 1;
//   bidMax = MIN_PRICE - 1;
// }

// void destroy() {
//   // Nothing to clean up in this simple implementation
// }

// void ppInsertOrder(pricePoint_t *ppEntry, orderBookEntry_t *entry) {
//   if (ppEntry->listHead != NULL)
//     ppEntry->listTail->next = entry;
//   else
//     ppEntry->listHead = entry;
//   ppEntry->listTail = entry;
// }

// void EXECUTE_TRADE(const char *symbol, const char *buyTrader,
//                    const char *sellTrader, t_price tradePrice, 
//                    t_size tradeSize) {
//   t_execution exec;
//   if (tradeSize == 0)    /* Skip orders that have been cancelled */
//     return;
//   COPY_STRING(exec.symbol, symbol);
//   exec.price = tradePrice;
//   exec.size = tradeSize;
//   exec.side = 0;
//   COPY_STRING(exec.trader, buyTrader);
//   exec.trader[4] = '\0';
//   execution(exec);                  /* Report the buy-side trade */
//   exec.side = 1;
//   COPY_STRING(exec.trader, sellTrader);
//   exec.trader[4] = '\0';
//   execution(exec);                  /* Report the sell-side trade */
// }

// void execution(t_execution exec) {
//   printf("Trade executed: %s - Price: %u, Size: %u, Trader: %s, Side: %s\n",
//          exec.symbol, exec.price, exec.size, exec.trader,
//          exec.side == 0 ? "Buy" : "Sell");
// }

// t_orderid limit(t_order order) {
//   orderBookEntry_t *bookEntry;
//   orderBookEntry_t *entry;
//   pricePoint_t *ppEntry;
//   t_price price = order.price;
//   t_size orderSize = order.size;

//   if (order.side == 0) {          /* Buy order */
//     if (price >= askMin) {
//       ppEntry = pricePoints + askMin;
//       do {
//         bookEntry = ppEntry->listHead;
//         while(bookEntry != NULL) {
//           if (bookEntry->size < orderSize) {
//             EXECUTE_TRADE(order.symbol, order.trader, 
//                           bookEntry->trader, price, bookEntry->size);
//             orderSize -= bookEntry->size;
//             bookEntry = bookEntry->next;

//           } else {
//             EXECUTE_TRADE(order.symbol, order.trader, 
//                           bookEntry->trader, price, orderSize);
//             if (bookEntry->size > orderSize)
//               bookEntry->size -= orderSize;
//             else
//               bookEntry = bookEntry->next;

//             ppEntry->listHead = bookEntry;
//             return ++curOrderID;
//           }
//         }
//         ppEntry->listHead = NULL;
//         ppEntry++;
//         askMin++;
//       } while(price >= askMin);
//     }
//     entry =  arenaBookEntries + (++curOrderID);
//     entry->size = orderSize;
//     COPY_STRING(entry->trader, order.trader); 
//     ppInsertOrder(&pricePoints[price], entry);
//     if (bidMax < price)
//       bidMax = price;
//     return curOrderID;
//   } else { /* Sell order */
//     if (price <= bidMax) {
//       ppEntry = pricePoints + bidMax;
//       do {
//         bookEntry = ppEntry->listHead;
//         while(bookEntry != NULL) {
//           if (bookEntry->size < orderSize) {
//             EXECUTE_TRADE(order.symbol, bookEntry->trader, 
//                           order.trader, price, bookEntry->size);
//             orderSize -= bookEntry->size;
//             bookEntry = bookEntry->next;
//           } else {
//             EXECUTE_TRADE(order.symbol, bookEntry->trader, 
//                           order.trader, price, orderSize);
//             if (bookEntry->size > orderSize)
//               bookEntry->size -= orderSize;
//             else
//               bookEntry = bookEntry->next;

//             ppEntry->listHead = bookEntry;
//             return ++curOrderID;
//           }
//         }
//         ppEntry->listHead = NULL;
//         ppEntry--;
//         bidMax--;
//       } while(price <= bidMax);
//     }
//     entry =  arenaBookEntries + (++curOrderID);
//     entry->size = orderSize;
//     COPY_STRING(entry->trader, order.trader); 
//     ppInsertOrder(&pricePoints[price], entry);
//     if (askMin > price)
//       askMin = price;
//     return curOrderID;
//   }
// }

// void cancel(t_orderid id) {
//   arenaBookEntries[id].size = 0;
// }

// // Example usage
// int main() {
//   init();

//   t_order order1 = {"AAPL", 150000, 100, 0, "TR1"}; // Buy order
//   t_order order2 = {"AAPL", 150000, 100, 1, "TR2"}; // Sell order

//   limit(order1); // Place buy order
//   limit(order2); // Place sell order, should execute the trade

//   destroy();
//   return 0;
// }


#include <iostream>
#include <unordered_map>
#include <list>
#include <cstring>

// Constants
constexpr int MAX_PRICE = 100000; // Assuming a maximum price value
constexpr int STRINGLEN = 5;      // Length of string fields "symbol" and "trader"

// Order Cancellation Policies
enum CancellationPolicy {
    GTC, // Good Till Cancel
    IOC, // Immediate or Cancel
    FOK  // Fill or Kill
};

// Order Book Entry Structure
struct orderBookEntry_t {
    int size;                   // Quantity of the order
    char symbol[STRINGLEN];     // Symbol of the asset
    char trader[STRINGLEN];     // Trader identifier
    bool isBuy;                 // True for Buy, False for Sell
    CancellationPolicy policy;  // Cancellation policy
    orderBookEntry_t *next;     // Pointer to the next order in the list
};

// Price Point Structure
struct pricePoint_t {
    orderBookEntry_t *orders; // Pointer to the first order at this price point
};

// Order Book for a Single Symbol
struct orderBook_t {
    pricePoint_t pricePoints[MAX_PRICE + 1]; // Array of price points
    int askMin = MAX_PRICE + 1;              // Lowest sell order price
    int bidMax = 0;                          // Highest buy order price
};

// Order Book for All Symbols
std::unordered_map<std::string, orderBook_t> globalOrderBook;

// Static Memory Arena for Orders
constexpr int MAX_ORDERS = 1000000;       // Maximum number of orders
orderBookEntry_t arenaBookEntries[MAX_ORDERS]; // Statically allocated memory for orders
int curOrderID = 0;                       // Current order ID for allocation

// Custom Copy String Function
#define COPY_STRING(dest, src) \
    std::memcpy(dest, src, STRINGLEN)

// Function to add an order to the order book
void addOrder(const char *symbol, const char *trader, bool isBuy, int price, int size, CancellationPolicy policy) {
    orderBook_t &book = globalOrderBook[symbol];
    orderBookEntry_t *entry = &arenaBookEntries[curOrderID++];
    entry->size = size;
    entry->isBuy = isBuy;
    entry->policy = policy;
    COPY_STRING(entry->symbol, symbol);
    COPY_STRING(entry->trader, trader);
    entry->next = nullptr;

    if (isBuy) {
        if (price > book.bidMax) {
            book.bidMax = price;
        }
    } else {
        if (price < book.askMin) {
            book.askMin = price;
        }
    }

    orderBookEntry_t **ppEntry = &book.pricePoints[price].orders;
    while (*ppEntry != nullptr) {
        ppEntry = &(*ppEntry)->next;
    }
    *ppEntry = entry;
}

// Function to match an incoming order with existing orders
void matchOrder(const char *symbol, bool isBuy, int price, int &size) {
    orderBook_t &book = globalOrderBook[symbol];
    if (isBuy) {
        while (size > 0 && book.askMin <= price) {
            orderBookEntry_t *entry = book.pricePoints[book.askMin].orders;
            while (entry != nullptr && size > 0) {
                if (entry->size > 0) {
                    int tradeSize = std::min(size, entry->size);
                    size -= tradeSize;
                    entry->size -= tradeSize;

                    // If partial fill, adjust priority (e.g., move to the end of the list)
                    if (entry->size > 0 && entry->policy == GTC) {
                        // Move partially filled order to the end
                        orderBookEntry_t *tmp = entry->next;
                        *entry = *entry->next;
                        entry->next = tmp;
                    }

                    if (entry->policy == IOC) {
                        entry->size = 0; // Cancel the rest of the order
                    }
                }
                entry = entry->next;
            }
            if (book.pricePoints[book.askMin].orders == nullptr) {
                book.askMin++;
            }
        }
    } else {
        while (size > 0 && book.bidMax >= price) {
            orderBookEntry_t *entry = book.pricePoints[book.bidMax].orders;
            while (entry != nullptr && size > 0) {
                if (entry->size > 0) {
                    int tradeSize = std::min(size, entry->size);
                    size -= tradeSize;
                    entry->size -= tradeSize;

                    // If partial fill, adjust priority (e.g., move to the end of the list)
                    if (entry->size > 0 && entry->policy == GTC) {
                        // Move partially filled order to the end
                        orderBookEntry_t *tmp = entry->next;
                        *entry = *entry->next;
                        entry->next = tmp;
                    }

                    if (entry->policy == IOC) {
                        entry->size = 0; // Cancel the rest of the order
                    }
                }
                entry = entry->next;
            }
            if (book.pricePoints[book.bidMax].orders == nullptr) {
                book.bidMax--;
            }
        }
    }
}

// Function to cancel an order
void cancelOrder(const char *symbol, const char *trader, bool isBuy, int price) {
    orderBook_t &book = globalOrderBook[symbol];
    orderBookEntry_t *entry = book.pricePoints[price].orders;
    while (entry != nullptr) {
        if (std::strncmp(entry->trader, trader, STRINGLEN) == 0 && entry->isBuy == isBuy) {
            entry->size = 0; // Cancel the order by setting size to zero
            break;
        }
        entry = entry->next;
    }
}

// Example usage
int main() {
    // Add orders
    addOrder("AAPL", "TRDR1", true, 100, 10, GTC);
    addOrder("AAPL", "TRDR2", false, 101, 15, IOC);

    // Match orders
    int size = 10;
    matchOrder("AAPL", true, 101, size);

    // Cancel an order
    cancelOrder("AAPL", "TRDR1", true, 100);

    return 0;
}

