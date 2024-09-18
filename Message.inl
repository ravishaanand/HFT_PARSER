//#include "Message.h"
#include <cassert>
#include <boost/intrusive_ptr.hpp>
#include <x86intrin.h> // For __rdtsc on GCC/Clang/ICC
#include <fmt/core.h>
#include <fmt/format.h>
#include "utility.h"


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


void AddMessage::processMessage(void* buffer, uint32_t size, std::ofstream& outputFile) {
    const uint8_t* data = static_cast<uint8_t*>(buffer);
    this->msgtype_ = *data++;
    data += 4; // Skip padding
    data += ReadBigEndian(data, this->timestamp_);
    data += 4;
    data += ReadBigEndian(data, this->orderrefno_);
    data += ReadString(data, side_);
    data += ReadBigEndian(data, this->size_);
    data += ReadString(data, stockticker_);
    data += 8;
    uint32_t _price;
    data += ReadBigEndian(data, _price);
    this->price_ = _price / 10000;

    // Add the order to the shared memory order book
    orderBook->addOrder(this->packetsize_, this->seqnumber_, this->msgtype_, this->timestamp_, this->orderrefno_, this->side_, this->size_, this->newsize_, this->stockticker_, this->price_);
    build_string(out_msgtype, out_msgsize, stockticker_, timestamp_, orderrefno_, side_, size_, price_, outputFile);
}





inline std::string ExecMessage::processMessage(void* buffer, uint32_t size, std::ofstream& outputFile) {
        const uint8_t* data = static_cast<uint8_t*>(buffer);
        this->msgtype_ = *data++;
        data += 4; // Skip padding
        data += ReadBigEndian(data, this->timestamp_);
        data += ReadBigEndian(data, this->orderrefno_);
        data += ReadBigEndian(data, this->size_);
        uint32_t _price;
        data += ReadBigEndian(data, _price);
        this->price_ = _price / 10000;

        // Remove the order from the shared memory order book
        orderBook->removeOrder(this->orderrefno_, this->price_, this->side_);
        build_string(out_msgtype, out_msgsize, stockticker_, timestamp_, orderrefno_, side_, size_, price_, outputFile);
        return "Execution complete";
    }
// inline void ExecMessage::setStockticker(char* stockticker)
// {
//    std::memcpy(stockticker_, stockticker, std::strlen(stockticker) + 1);
// }
// inline void ExecMessage::setPrice(double price)
// {
//     price_=price;
// }


inline std::string ReduceMessage::processMessage(void* buffer, uint32_t size, std::ofstream& outputFile) {
        const uint8_t* data = static_cast<uint8_t*>(buffer);
        this->msgtype_ = *data++;
        data += 4; // Skip padding
        data += ReadBigEndian(data, this->timestamp_);
        data += ReadBigEndian(data, this->orderrefno_);
        data += ReadBigEndian(data, this->size_);

        // Modify the order in the shared memory order book
        uint32_t newSize = this->size_; // Example size reduction logic
        orderBook->modifyOrder(this->orderrefno_, this->price_, newSize, this->side_);
        build_string(out_msgtype, out_msgsize, stockticker_, timestamp_, orderrefno_, side_, size_, price_, outputFile);
        return "Order reduced";
    }


// inline void ReduceMessage::setStockticker(char* stockticker){
//     strcpy(stockticker_,stockticker); 
// }


// inline void ReduceMessage::setNewsize(uint32_t newsize) {newsize_=newsize;}
// inline uint32_t ReduceMessage::getSize() {return size_;}
// inline std::string ReduceMessage::onMessage(){
//     return build_string(out_msgtype, out_msgsize, stockticker_, timestamp_ ,orderrefno_, side_, size_, price_);
// }


inline std::string ReplaceMessage::processMessage(void* buffer, uint32_t size, std::ofstream& outputFile) {
        const uint8_t* data = static_cast<uint8_t*>(buffer);
        this->msgtype_ = *data++;
        data += 4; // Skip padding
        data += ReadBigEndian(data, this->timestamp_);
        data += ReadBigEndian(data, this->old_orderrefno_);
        data += ReadBigEndian(data, this->new_orderrefno_);
        data += ReadBigEndian(data, this->size_);
        uint32_t _price;
        data += ReadBigEndian(data, _price);
        this->price_ = _price / 10000;

        // Replace logic: remove the old order and add the new order
        orderBook->removeOrder(this->old_orderrefno_, this->price_, this->side_);
        orderBook->addOrder(this->packetsize_, this->seqnumber_, this->msgtype_, this->timestamp_, this->orderrefno_, this->side_, this->size_, this->newsize_, this->stockticker_, this->price_);
        build_string(out_msgtype, out_msgsize, stockticker_, timestamp_, orderrefno_, side_, size_, price_, outputFile);
        return "Order replaced";
    }

// inline void ReplaceMessage::setStockticker(char* stockticker){
//     strcpy(stockticker_,stockticker);
// }
