//#include "Message.h"
#include <cassert>
#include <boost/intrusive_ptr.hpp>
//#include <x86intrin.h> // For __rdtsc on GCC/Clang/ICC
#include <fmt/core.h>
#include <fmt/format.h>
#include "utility.h"


inline std::string build_string(const std::string_view out_msgtype, const uint16_t out_msgsize, 
                         const std::string_view& stockticker_, const uint32_t timestamp_, 
                         const uint32_t orderrefno_, const std::string& side_, 
                         const uint32_t size_, const double price_) {
    return  fmt::format("{}{}{}{}{}{}{:>3}{:.2f}",
                       out_msgtype, 
                       out_msgsize, 
                       stockticker_, 
                       timestamp_, 
                       orderrefno_, 
                       side_, 
                       size_, 
                       price_);
}


template <size_t N>
inline size_t ReadString(const void* buffer,char (&str)[N])
{
    std::memcpy(str, buffer, N-1);
    str[N-1]=0;
    return N-1;
}

// inline void AddMessage::processMessage(void* buffer, uint32_t size, std::ofstream& outputFile) {
//     uint8_t* data = static_cast<uint8_t*>(buffer);

//     // Initialize the PackedMessage struct
//     PackedMessage packedMsg = {};
//     packedMsg.msgType = static_cast<uint16_t>(out_msgtype[0]); // Convert out_msgtype to uint16_t
//     packedMsg.msgSize = out_msgsize;  // Set the msgSize field from the class member
//     // Parse the input buffer and set the remaining fields of packedMsg
//     data += 4; // Skip 4 bytes of padding
//     uint64_t timestamp;
//     data += ReadBigEndian(data, timestamp);
//     packedMsg.timestamp = timestamp;

//     data += 4; // Skip additional padding (if any)
//     uint64_t orderno;
//     data += ReadBigEndian(data, orderno);
//     packedMsg.orderRefNo = orderno;

//     packedMsg.side[0] = *data++; // Read single character for side

//     uint32_t sizelocal;
//     data += ReadBigEndian(data, sizelocal);
//     packedMsg.size = sizelocal;

//     data += ReadString(data, packedMsg.stockTicker); // Read the stock ticker
//     data += 8; // Skip 8 bytes of padding (if any)

//     uint32_t _price;
//     data += ReadBigEndian(data, _price);
//     packedMsg.price = _price / 1000; // Divide price by 10000

//     // Add to the map
//     uint64_t orderRefNo = packedMsg.orderRefNo;
//     map1.emplace(orderRefNo, this);
//     std::cout<<packedMsg.msgSize<<" "<<packedMsg.msgType<<" "<<packedMsg.stockTicker<< " "<<packedMsg.price<<" "<<packedMsg.timestamp<<std::endl;
//     // Allocate buffer for serialized data
//     size_t bufferSize = sizeof(packedMsg);
//     char* bufferToWrite = new char[bufferSize];
//     // Copy PackedMessage to buffer
//     std::memcpy(bufferToWrite, &packedMsg, bufferSize);

//     // Write the buffer to the file
//     outputFile.write(bufferToWrite, bufferSize);

//     // Manually write the required fields to the file
//     // outputFile.write(static_cast<const char*>(static_cast<const void*>(&packedMsg.msgType)), sizeof(packedMsg.msgType));
//     // outputFile.write(static_cast<const char*>(static_cast<const void*>(&packedMsg.msgSize)), sizeof(packedMsg.msgSize));
//     // outputFile.write(static_cast<const char*>(static_cast<const void*>(packedMsg.stockTicker)), sizeof(packedMsg.stockTicker));
//     // outputFile.write(static_cast<const char*>(static_cast<const void*>(&packedMsg.timestamp)), sizeof(packedMsg.timestamp));
//     // outputFile.write(static_cast<const char*>(static_cast<const void*>(&packedMsg.orderRefNo)), sizeof(packedMsg.orderRefNo));
//     // outputFile.write(static_cast<const char*>(static_cast<const void*>(packedMsg.side)), sizeof(packedMsg.side));
//     // outputFile.write(static_cast<const char*>(static_cast<const void*>(&packedMsg.size)), sizeof(packedMsg.size));
//     // outputFile.write(static_cast<const char*>(static_cast<const void*>(&packedMsg.price)), sizeof(packedMsg.price));
// }


//  inline uint32_t AddMessage::getOrderefNumber() {
//         return orderrefno_;
//     }

inline void AddMessage::processMessage(void* buffer,uint32_t size, std::ofstream& outputFile)
{
    // assert((size == 40) && "Invalid size of the message type 'A'");
     

    // if (size != 40)
    // return false;

    //const uint8_t* data = (uint8_t*)buffer;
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

    map1.emplace(this->orderrefno_, this);
    // uint64_t latency = end1 - start1;
    // constexpr  double cycles_per_second = 3.5e9; // For a 3.5 GHz CPU
    // const double time_in_seconds = static_cast<double>(latency) / cycles_per_second;
    // const double time_in_nanoseconds = time_in_seconds * 1e9;
    // std::cout<< "TIme taken: "<< time_in_nanoseconds/1000<<'\n';
    // Copy each field into the buffer in sequence
    size_t offset = 0;
    char bufferToWrite[44] = {0};
    // Copy the message type (out_msgtype)
    std::memcpy(bufferToWrite + offset, out_msgtype.data(), out_msgtype.size());
    offset += out_msgtype.size();

    // Copy the message size (out_msgsize)
    // std::cout<<&out_msgsize<<'\n';
    std::memcpy(bufferToWrite + offset, &out_msgsize, sizeof(out_msgsize));
    offset += sizeof(out_msgsize);

    std::memcpy(bufferToWrite + offset, stockticker_, sizeof(stockticker_) - 1);
    offset += sizeof(stockticker_) - 1;

    // Copy the timestamp
    std::memcpy(bufferToWrite + offset, &timestamp_, sizeof(timestamp_));
    offset += sizeof(timestamp_);

    // Copy the order reference number
    std::memcpy(bufferToWrite + offset, &orderrefno_, sizeof(orderrefno_));
    offset += sizeof(orderrefno_);

    // Copy the side
    std::memcpy(bufferToWrite + offset, side_, sizeof(side_) - 1);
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

// inline std::string AddMessage::onMessage(){
//     std::string out_msgtype = "\001";
//     return build_string(out_msgtype, out_msgsize, stockticker_, timestamp_ ,orderrefno_, side_, size_, price_);
// }

// inline char* AddMessage::getStockticker() {
//     return stockticker_;
// }
// inline double AddMessage::getPrice() {
//     return price_;
// }
// inline void AddMessage::setNewSize(uint32_t newsize) {size_=newsize;}

// inline std::string ExecMessage::processMessage(void* buffer,uint32_t size)
// {
//     // assert((size == 27) && "Invalid size of the message type 'E'");

//     // if (size != 27)
//     // return false;

//     uint8_t* data = (uint8_t*)buffer;
//     this->msgtype_ = *data++;
//     data+=4; //avoid padding 
//     data += ReadBigEndian(data,this->timestamp_);
//     data += ReadBigEndian(data,this->orderrefno_);
//     data += ReadBigEndian(data,this->size_);
//     if(map1.find(this->getOrderefNumber())==map1.end()){return "Order already exist";}
//     this->setStockticker(map1[this->getOrderefNumber()]->getStockticker());
//     this->setPrice(map1[this->getOrderefNumber()]->getPrice());
//     return build_string(out_msgtype, out_msgsize, stockticker_, timestamp_ ,orderrefno_, side_, size_, price_);
// }
// inline void ExecMessage::setStockticker(char* stockticker)
// {
//    std::memcpy(stockticker_, stockticker, std::strlen(stockticker) + 1);
// }
// inline void ExecMessage::setPrice(double price)
// {
//     price_=price;
// }
// inline std::string ExecMessage::onMessage(){
//     return build_string(out_msgtype, out_msgsize, stockticker_, timestamp_ ,orderrefno_, side_, size_, price_);
// }
// inline std::string ReduceMessage::processMessage(void* buffer,uint32_t size)
// {
//     // assert((size == 27) && "Invalid size of the message type 'X'");

//     // if (size != 27)
//     // return false;

//     uint8_t* data = (uint8_t*)buffer;
//     this->msgtype_ = *data++;
//     data+=4; //avoid padding 
//     data += ReadBigEndian(data,this->timestamp_);
//     data += ReadBigEndian(data,this->orderrefno_);
//     data += ReadBigEndian(data,this->size_);
//      if(map1.find(this->getOrderefNumber())==map1.end()){return "Order ALready exist";}
//     uint32_t new_size = map1[this->getOrderefNumber()]->getSize() - this->getSize();
//     this->setNewSize(new_size);
//     this->setStockticker(map1[this->getOrderefNumber()]->getStockticker());
//     return build_string(out_msgtype, out_msgsize, stockticker_, timestamp_ ,orderrefno_, side_, size_, price_);
// }


// inline void ReduceMessage::setStockticker(char* stockticker){
//     strcpy(stockticker_,stockticker); 
// }


// inline void ReduceMessage::setNewsize(uint32_t newsize) {newsize_=newsize;}
// inline uint32_t ReduceMessage::getSize() {return size_;}
// inline std::string ReduceMessage::onMessage(){
//     return build_string(out_msgtype, out_msgsize, stockticker_, timestamp_ ,orderrefno_, side_, size_, price_);
// }


// inline std::string ReplaceMessage::processMessage(void* buffer,uint32_t size)
// {
//     // assert((size == 39) && "Invalid size of the message type 'A'");

//     // if (size != 39)
//     // return false;

//     uint8_t* data = (uint8_t*)buffer;
//     this->msgtype_ = *data++;
//     data+=4; //avoid padding 
//     data += ReadBigEndian(data,this->timestamp_);
//     data += ReadBigEndian(data,this->old_orderrefno_);
//     data += ReadBigEndian(data,this->new_orderrefno_);
//     data += ReadBigEndian(data,this->size_);
//     uint32_t _price;
//     data += ReadBigEndian(data,_price);
//     this->price_ = _price/10000;
//     if(map1.find(this->getOrderefNumber())==map1.end()){return "Order Already Exists";}

//     this->setStockticker(map1[this->getOrderefNumber()]->getStockticker());

//     uint32_t newsize=0;
//     map1[this->getOrderefNumber()]->setNewSize(newsize);
//     return build_string(out_msgtype, out_msgsize, stockticker_, timestamp_ ,orderrefno_, side_, size_, price_);
// }

// inline void ReplaceMessage::setStockticker(char* stockticker){
//     strcpy(stockticker_,stockticker);
// }


// inline std::string ReplaceMessage::onMessage()
// {
//     return build_string(out_msgtype, out_msgsize, stockticker_, timestamp_ ,orderrefno_, side_, size_, price_);
// }
