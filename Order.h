#ifndef ORDER_H
#define ORDER_H

#include "Message.h"
#include <unordered_map>


class Order{
    protected:
    Message* message;
    std::unordered_map<uint32_t,Message*> map1;
    public:
    Order()=default;
    virtual bool process(void* buffer,uint32_t size){};
    virtual std::string getWriteString(){};
    virtual ~Order(){};
};
class AddOrder : public Order
{
    public:
    AddOrder()=default;
    bool process(void* buffer,uint32_t size);
    std::string getWriteString();
    virtual ~AddOrder(){};
};
class ExecOrder : public Order
{
    public:
    ExecOrder()=default;
    bool process(void* buffer,uint32_t size);
    std::string getWriteString();
    virtual ~ExecOrder(){};
};
class ReduceOrder : public Order
{
    public:
    ReduceOrder()=default;
    bool process(void* buffer,uint32_t size);
    std::string getWriteString();
    virtual ~ReduceOrder(){};
};
class ReplaceOrder : public Order
{
    public:
    ReplaceOrder()=default;
    bool process(void* buffer,uint32_t size);
    std::string getWriteString();
    virtual ~ReplaceOrder(){};
};
#include "Order.inl"
#endif
