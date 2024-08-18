//#include "Message.h"
#include <cassert>
#include <boost/intrusive_ptr.hpp>
template <size_t N>
inline size_t ReadString(const void* buffer,char (&str)[N])
{
    std::memcpy(str, buffer, N-1);
    str[N-1]=0;
    return N-1;
}
inline std::string AddMessage::processMessage(void* buffer,uint32_t size)
{
    // assert((size == 40) && "Invalid size of the message type 'A'");
     

    // if (size != 40)
    // return false;

    uint8_t* data = (uint8_t*)buffer;
    // uint8_t* data = static_cast<uint8_t*>(buffer);
    this->msgtype_ = *data++;
    data+=4; //avoid padding 
    data += ReadBigEndian(data,this->timestamp_);
    data+=4;
    data += ReadBigEndian(data,this->orderrefno_);
    data += ReadString(data,side_);
    data += ReadBigEndian(data,this->size_);
    data += ReadString(data,stockticker_);
    //data+=8;
    uint32_t _price;
    data += ReadBigEndian(data,_price);
    this->price_ = _price/10000;
    map1.emplace(this->getOrderefNumber(), this);   
    std::stringstream string_builder;
    string_builder << out_msgtype << out_msgsize << stockticker_ << timestamp_ << orderrefno_ << side_ << std::setw(3) << size_ << price_;
    return string_builder.str();
}

inline std::string AddMessage::onMessage(){
    std::string out_msgtype = "\001";
    std::stringstream string_builder;
    std::cout<<out_msgtype << out_msgsize << stockticker_ << timestamp_ << orderrefno_ << size_ << price_<<std::endl;
    // string_builder << out_msgtype << out_msgsize << stockticker_ << timestamp_ << orderrefno_ << side_ << std::setw(3) << size_ << price_;
    string_builder << std::endl;
    return string_builder.str(); 
}

inline char* AddMessage::getStockticker() {
    return stockticker_;
}
inline double AddMessage::getPrice() {
    return price_;
}
inline uint32_t AddMessage::getOrderefNumber() {return orderrefno_;}
inline uint32_t AddMessage::getSize() {return size_;}
inline void AddMessage::setNewSize(uint32_t newsize) {size_=newsize;}

inline std::string ExecMessage::processMessage(void* buffer,uint32_t size)
{
    // assert((size == 27) && "Invalid size of the message type 'E'");

    // if (size != 27)
    // return false;

    uint8_t* data = (uint8_t*)buffer;
    this->msgtype_ = *data++;
    data+=4; //avoid padding 
    data += ReadBigEndian(data,this->timestamp_);
    data += ReadBigEndian(data,this->orderrefno_);
    data += ReadBigEndian(data,this->size_);
    std::stringstream string_builder;
    string_builder << out_msgtype << out_msgsize << stockticker_ << timestamp_ << orderrefno_ << size_ << price_;
    if(map1.find(this->getOrderefNumber())==map1.end()){return "Order already exist";}
    this->setStockticker(map1[this->getOrderefNumber()]->getStockticker());
    this->setPrice(map1[this->getOrderefNumber()]->getPrice());
    return string_builder.str();
}
inline void ExecMessage::setStockticker(char* stockticker)
{
   std::memcpy(stockticker_, stockticker, std::strlen(stockticker) + 1);
}
inline void ExecMessage::setPrice(double price)
{
    price_=price;
}
inline std::string ExecMessage::onMessage(){
    std::stringstream string_builder;
    std::cout<<out_msgtype << out_msgsize << stockticker_ << timestamp_ << orderrefno_ << size_ << price_;
    string_builder << out_msgtype << out_msgsize << stockticker_ << timestamp_ << orderrefno_ << size_ << price_;
    string_builder << std::endl;
    return string_builder.str(); 
}
inline std::string ReduceMessage::processMessage(void* buffer,uint32_t size)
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
    std::stringstream string_builder;
    string_builder << out_msgtype << out_msgsize << stockticker_ << timestamp_ << orderrefno_ << newsize_ << price_;
     if(map1.find(this->getOrderefNumber())==map1.end()){return "Order ALready exist";}
    uint32_t new_size = map1[this->getOrderefNumber()]->getSize() - this->getSize();
    this->setNewSize(new_size);
    this->setStockticker(map1[this->getOrderefNumber()]->getStockticker());
    return string_builder.str();
}


inline void ReduceMessage::setStockticker(char* stockticker){
    strcpy(stockticker_,stockticker); 
}


inline void ReduceMessage::setNewsize(uint32_t newsize) {newsize_=newsize;}
inline uint32_t ReduceMessage::getSize() {return size_;}
inline std::string ReduceMessage::onMessage(){
    std::stringstream string_builder;
    string_builder << out_msgtype << out_msgsize << stockticker_ << timestamp_ << orderrefno_ << newsize_ << price_;
    string_builder << std::endl;
    return string_builder.str(); 
}


inline std::string ReplaceMessage::processMessage(void* buffer,uint32_t size)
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
    std::stringstream string_builder;
    string_builder << out_msgtype << out_msgsize << stockticker_ << timestamp_ << old_orderrefno_ << new_orderrefno_ << size_ << price_;
    if(map1.find(this->getOrderefNumber())==map1.end()){return "Order Already Exists";}

    this->setStockticker(map1[this->getOrderefNumber()]->getStockticker());

    uint32_t newsize=0;
    map1[this->getOrderefNumber()]->setNewSize(newsize);
    return string_builder.str();
}

inline void ReplaceMessage::setStockticker(char* stockticker){
    strcpy(stockticker_,stockticker);
}


inline std::string ReplaceMessage::onMessage()
{
    std::stringstream string_builder;
    string_builder << out_msgtype << out_msgsize << stockticker_ << timestamp_ << old_orderrefno_ << new_orderrefno_ << size_ << price_;
    string_builder << std::endl;
    return string_builder.str(); 
}
