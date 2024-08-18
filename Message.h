// #ifndef MESSAGE_H
// #define MESSAGE_H

// #include <string>
// #include <unordered_map>
// #include <vector>
// #include <cstring>
// #include <cstdint>
// #include <memory>
// #include <iostream>
// #include <iomanip>
// #include <istream>
// #include <inttypes.h>
// #include <ostream>
// #include <sstream>
// #include <fstream>
// #include <filesystem>

// #include <fcntl.h>
// #include <unistd.h>
// #include <arpa/inet.h>
// #include <sys/stat.h>
// #include <sys/types.h>
// #include <sys/uio.h>
// #include "endian.h"

// class Message
// {
//     protected:
//     uint16_t packetsize_;
//     uint32_t seqnumber_;
//     char msgtype_;
//     uint32_t timestamp_;
//     uint32_t orderrefno_;
//     char side_[2];
//     uint32_t size_;
//     uint32_t newsize_;
//     char stockticker_[9];
//     double price_;

//     public:
//     Message()=default;
//     virtual bool processMessage(void* buffer,uint32_t size){};
//     virtual char* getStockticker(){};
//     virtual double getPrice(){};
//     virtual uint32_t getSize(){};
//     virtual void setStockticker(char*){};
//     virtual void setPrice(double){};
//     virtual void setNewSize(uint32_t){};
//     virtual uint32_t getOrderefNumber(){};
//     virtual std::string onMessage(){};
//     virtual ~Message(){};
// };
// class AddMessage : public Message
// {
//     private:
//     std::string out_msgtype = "\001";
//     uint16_t out_msgsize = 44;
//     public:
//     AddMessage()=default;
//     bool processMessage(void* buffer,uint32_t size);
//     std::string onMessage();
//     char* getStockticker();
//     double getPrice();
//     uint32_t getSize();
//     uint32_t getOrderefNumber();
//     void setNewSize(uint32_t);
//     template <size_t N>
//     friend size_t ReadString(const void* buffer,char (&str)[N]);
//     virtual ~AddMessage(){};
// };
// class ExecMessage : public Message
// {
//     private:
//     std::string out_msgtype = "\002";
//     uint16_t out_msgsize = 40;
//     public:
//     ExecMessage()=default;
//     bool processMessage(void* buffer,uint32_t size);
//     void setStockticker(char*);
//     void setPrice(double);
//     std::string onMessage();
//     virtual ~ExecMessage(){};
// };
// class ReduceMessage : public Message
// {
//     private:
//     std::string out_msgtype = "\003";
//     uint16_t out_msgsize = 32;
//     public:
//     ReduceMessage()=default;
//     bool processMessage(void* buffer,uint32_t size);
//     void setStockticker(char*);
//     void setNewsize(uint32_t);
//     uint32_t getSize();
//     std::string onMessage();
//     virtual ~ReduceMessage(){};
// };
// class ReplaceMessage : public Message
// {
//     private:
//     std::string out_msgtype = "\004";
//     uint16_t out_msgsize = 48;
//     uint32_t old_orderrefno_;
//     uint32_t new_orderrefno_;
//     public:
//     ReplaceMessage()=default;
//     bool processMessage(void* buffer,uint32_t size);
//     void setStockticker(char*);
//     std::string onMessage();
//     template <size_t N>
//     friend size_t ReadString(const void* buffer,char (&str)[N]);
//     virtual ~ReplaceMessage(){};
// };
// #include "Message.inl"
// #endif