//#include "Message.h"
#include <cassert>
#include <boost/intrusive_ptr.hpp>
#include <x86intrin.h> // For __rdtsc on GCC/Clang/ICC
#include <fmt/core.h>
#include <fmt/format.h>
#include "utility.h"
#include "symbol.h"
#include "order_book.h"

 extern "C" int execute_momentum_strategy(
    double* bids, int bid_size, double* asks, int ask_size,
    double* bid_volumes, int bid_vol_size, double* ask_volumes, int ask_vol_size,
    double last_order_price, double threshold,
    double* price, double* volume
);

inline void build_string(const std::string_view out_msgtype, const uint16_t out_msgsize, 
                         const std::string_view stockticker_, const uint32_t timestamp_, 
                         const uint32_t orderrefno_, const std::string& side_, 
                         const uint32_t size_, const double price_, std::ofstream& outputFile) {
                            size_t offset = 0;
    char bufferToWrite[44] = {0};
    // Copy the message type (out_msgtype)
    std::memcpy(bufferToWrite + offset, out_msgtype.data(), out_msgtype.size());
    offset += out_msgtype.size();

    std::memcpy(bufferToWrite + offset, &out_msgsize, sizeof(out_msgsize));
    offset += sizeof(out_msgsize);

    std::memcpy(bufferToWrite + offset, &stockticker_, sizeof(stockticker_) - 1);
    offset += sizeof(stockticker_) - 1;

    // Copy the timestamp
    std::memcpy(bufferToWrite + offset, &timestamp_, sizeof(timestamp_));
    offset += sizeof(timestamp_);

    // Copy the order reference number
    std::memcpy(bufferToWrite + offset, &orderrefno_, sizeof(orderrefno_));
    offset += sizeof(orderrefno_);

    // Copy the side
    std::memcpy(bufferToWrite + offset, &side_, sizeof(side_) - 1);
    offset += sizeof(side_) - 1;

    // Copy the size
    std::memcpy(bufferToWrite + offset, &size_, sizeof(size_));
    offset += sizeof(size_);
 
    // Convert the price to the appropriate format and copy it
    double formattedPrice = price_;
    std::memcpy(bufferToWrite + offset, &formattedPrice, sizeof(formattedPrice));
    offset += sizeof(formattedPrice);

    // Now write the entire buffer to the file
    outputFile.write(bufferToWrite, sizeof(bufferToWrite));
   
}


template <size_t N>
inline size_t ReadString(const void* buffer,char (&str)[N])
{
    std::memcpy(str, buffer, N-1);
    str[N-1]=0;
    return N-1;
}
typedef std::vector<Symbol*> Symbols;
Symbols _symbols;
typedef std::vector<OrderBook*> OrderBooks;
    

void AddOrderBook(const Symbol& symbol)
{
    assert(((symbol.Id < _symbols.size()) && (_symbols[symbol.Id] != nullptr)) && "Symbol not found!");
    if ((_symbols.size() <= symbol.Id) || (_symbols[symbol.Id] == nullptr))
        //return ErrorCode::SYMBOL_NOT_FOUND;
        return;

    // Get the symbol by Id
    Symbol* symbol_ptr = _symbols[symbol.Id];

    // Resize the order book container
    if (_order_books.size() <= symbol.Id)
        _order_books.resize(symbol.Id + 1, nullptr);

    // Create a new order book
    OrderBook* order_book_ptr = _order_book_pool.Create(*this, *symbol_ptr);

    // Insert the order book
    assert((_order_books[symbol.Id] == nullptr) && "Duplicate order book detected!");
    if (_order_books[symbol.Id] != nullptr)
    {
        // Release the order book
        _order_book_pool.Release(order_book_ptr);
        return ErrorCode::ORDER_BOOK_DUPLICATE;
    }
    _order_books[symbol.Id] = order_book_ptr;

    // Call the corresponding handler
    _market_handler.onAddOrderBook(*order_book_ptr);

    return ErrorCode::OK;
}

void AddSymbol(const Symbol& symbol)
{
    // Resize the symbol container
    if (_symbols.size() <= symbol.Id)
        _symbols.resize(symbol.Id + 1, nullptr);

    // Create a new symbol
    Symbol* symbol_ptr = _symbol_pool.Create(symbol);

    // Insert the symbol
    assert((_symbols[symbol.Id] == nullptr) && "Duplicate symbol detected!");
    if (_symbols[symbol.Id] != nullptr)
    {
        // Release the symbol
        _symbol_pool.Release(symbol_ptr);
        //return ErrorCode::SYMBOL_DUPLICATE;
        return;
    }
    _symbols[symbol.Id] = symbol_ptr;

    // Call the corresponding handler
   // _market_handler.onAddSymbol(*symbol_ptr);
     return;
    //return ErrorCode::OK;
}


OrderBook* GetOrderBook(uint32_t id) const noexcept
{
    return ((id < _order_books.size()) ? _order_books[id] : nullptr);
}

void AddOrder(OrderNode* order_ptr)
{
    // Find the price level for the order
    LevelNode* level_ptr = order_ptr->IsBuy() ? (LevelNode*)GetBid(order_ptr->Price) : (LevelNode*)GetAsk(order_ptr->Price);

    // Create a new price level if no one found
    UpdateType update = UpdateType::UPDATE;
    if (level_ptr == nullptr)
    {
        level_ptr = AddLevel(order_ptr);
        //update = UpdateType::ADD;
    }

    // Link the new order to the orders list of the price level
    level_ptr->OrderList.push_back(*order_ptr);
    ++level_ptr->Orders;

    // Cache the price level in the given order
    order_ptr->Level = level_ptr;

    // Price level was changed. Return top of the book modification flag.
    //return LevelUpdate(update, *order_ptr->Level, (order_ptr->Level == (order_ptr->IsBuy() ? _best_bid : _best_ask)));
}

inline void AddMessage::processMessage(void* buffer,uint32_t size, std::ofstream& outputFile)
{
    // assert((size == 40) && "Invalid size of the message type 'A'");
     

    // if (size != 40)
    // return false;

    const uint8_t* data =  static_cast<uint8_t*>(buffer);
    this->msgtype_ = *data++;      
    data+=4; //avoid padding 
    data += ReadBigEndian(data,this->timestamp_);
    data+=4;
    data += ReadBigEndian(data,this->orderrefno_); //16777216
    data += ReadString(data,side_);// B
    data += ReadBigEndian(data,this->size_);       // 16777216
    data += ReadString(data,stockticker_);                         //SPY
    data+=8;
    uint32_t _price;
    data += ReadBigEndian(data,_price);
    this->price_ = _price/10000;
    // map1.emplace(this->orderrefno_, this);

   // const char name[8] = "test";
    Symbol symbol = { id, name };
    if(_symbols[symbol.id]==nulptr)
    { AddSymbol(symbol);
    AddOrderBook(symbol);
    }

    OrderBook* order_book_ptr = (OrderBook*)GetOrderBook(order.SymbolId);
    if (order_book_ptr == nullptr)
        return ErrorCode::ORDER_BOOK_NOT_FOUND;

    Order new_order(order);
    OrderNode* order_ptr = _order_pool.Create(new_order);
    _orders.insert(std::make_pair(order_ptr->Id, order_ptr))


    // Call the corresponding handler
    //_market_handler.onAddOrder(new_order);
     
     
      
    this->map1->push_back(this);

   
  build_string(out_msgtype, out_msgsize, stockticker_, timestamp_ ,orderrefno_, side_, size_, price_, outputFile);
    
}




inline std::string ExecMessage::processMessage(void* buffer,uint32_t size, std::ofstream& outputFile)
{
    // assert((size == 27) && "Invalid size of the message type 'E'");

    // if (size != 27)
    // return false;
    const uint8_t* data =  static_cast<uint8_t*>(buffer);
    this->msgtype_ = *data++;      
    data+=4; //avoid padding 
    data += ReadBigEndian(data,this->timestamp_);
    data += ReadBigEndian(data,this->orderrefno_); //16777216
    data += ReadBigEndian(data,this->size_);       // 16777216
    
    uint32_t _price;
    data += ReadBigEndian(data,_price);
    this->price_ = _price/10000;
    // map1.emplace(this->orderrefno_, this);
    this->map1->push_back(this);


    data += ReadBigEndian(data,this->timestamp_);
    data += ReadBigEndian(data,this->orderrefno_);
    data += ReadBigEndian(data,this->size_);
    if(this->map1.find(this->getOrderefNumber())==this->map1.end()){return "Order already exist";}
    this->setStockticker(map1[this->getOrderefNumber()]->getStockticker());
    this->setPrice(map1[this->getOrderefNumber()]->getPrice());
    build_string(out_msgtype, out_msgsize, stockticker_, timestamp_ ,orderrefno_, side_, size_, price_, outputFile);
}
// inline void ExecMessage::setStockticker(char* stockticker)
// {
//    std::memcpy(stockticker_, stockticker, std::strlen(stockticker) + 1);
// }
// inline void ExecMessage::setPrice(double price)
// {
//     price_=price;
// }


inline std::string ReduceMessage::processMessage(void* buffer,uint32_t size,std::ofstream& outputFile)
{
    // assert((size == 27) && "Invalid size of the message type 'X'");

    // if (size != 27)
    // return false;

    uint8_t* data = (uint8_t*)buffer;
    this->msgtype_ = *data++;
    data+=4; //avoid padding 
    data += ReadBigEndian(data,this->timestamp_);
    data += ReadBigEndian(data,this->orderrefno_);
    data += ReadBigEndian(data,this->size_);
     if(map1.find(this->getOrderefNumber())==map1.end()){return "Order ALready exist";}
    uint32_t new_size = map1[this->getOrderefNumber()]->getSize() - this->getSize();
    this->setNewSize(new_size);
    this->setStockticker(map1[this->getOrderefNumber()]->getStockticker());
    return build_string(out_msgtype, out_msgsize, stockticker_, timestamp_ ,orderrefno_, side_, size_, price_);
}


// inline void ReduceMessage::setStockticker(char* stockticker){
//     strcpy(stockticker_,stockticker); 
// }


// inline void ReduceMessage::setNewsize(uint32_t newsize) {newsize_=newsize;}
// inline uint32_t ReduceMessage::getSize() {return size_;}
// inline std::string ReduceMessage::onMessage(){
//     return build_string(out_msgtype, out_msgsize, stockticker_, timestamp_ ,orderrefno_, side_, size_, price_);
// }


inline std::string ReplaceMessage::processMessage(void* buffer,uint32_t size, std::ofstream& outputFile)
{
    // assert((size == 39) && "Invalid size of the message type 'A'");

    // if (size != 39)
    // return false;

    uint8_t* data = (uint8_t*)buffer;
    this->msgtype_ = *data++;
    data+=4; //avoid padding 
    data += ReadBigEndian(data,this->timestamp_);
    data += ReadBigEndian(data,this->old_orderrefno_);
    data += ReadBigEndian(data,this->new_orderrefno_);
    data += ReadBigEndian(data,this->size_);
    uint32_t _price;
    data += ReadBigEndian(data,_price);
    this->price_ = _price/10000;
    if(map1.find(this->getOrderefNumber())==map1.end()){return "Order Already Exists";}

    this->setStockticker(map1[this->getOrderefNumber()]->getStockticker());

    uint32_t newsize=0;
    map1[this->getOrderefNumber()]->setNewSize(newsize);
    return build_string(out_msgtype, out_msgsize, stockticker_, timestamp_ ,orderrefno_, side_, size_, price_);
}

// inline void ReplaceMessage::setStockticker(char* stockticker){
//     strcpy(stockticker_,stockticker);
// }
