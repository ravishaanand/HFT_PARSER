// #ifndef CRTP_H
// #define CRTP_H
// #include <memory>
// // #include "Message.h"
// #include "CRTPMESSAGE.h"
// #include <unordered_map>
// #include "CRTP.h"
// #include <cstdio>


// template <typename MessageType, typename Derived>
// class Order {
// protected:
//     boost::intrusive_ptr<Message<MessageType>> message;
//     std::unordered_map<uint32_t,Message<MessageType>*> map1;
//     std::ofstream file;
// public:
//     Order(){message = new Message<MessageType>();}

//     inline std::string process(void* buffer, uint32_t size) {
//         return static_cast<Derived*>(this)->process(buffer, size);
//     }

//     inline std::string getWriteString() {
//         return static_cast<Derived*>(this)->getWriteString();
//     }
//     virtual ~Order(){};

// };


// class AddOrder : public Order<AddMessage, AddOrder>
// {
//     public:
//     AddOrder()=default;
//     std::string process(void* buffer,uint32_t size);
//     std::string getWriteString();
//     virtual ~AddOrder(){};
// };
// class ExecOrder : public Order<ExecMessage, ExecOrder>
// {
//     public:
//     ExecOrder()=default;
//     bool process(void* buffer,uint32_t size);
//     std::string getWriteString();
//     virtual ~ExecOrder(){};
// };
// class ReduceOrder : public Order<ReduceMessage, ReduceOrder>
// {
//     public:
//     ReduceOrder()=default;
//     bool process(void* buffer,uint32_t size);
//     std::string getWriteString();
//     virtual ~ReduceOrder(){};
// };
// class ReplaceOrder : public Order<ReplaceMessage, ReplaceOrder>
// {
//     public:
//     ReplaceOrder()=default;
//     bool process(void* buffer,uint32_t size);
//     std::string getWriteString();
//     virtual ~ReplaceOrder(){};
// };
// #include "Order.inl"
// #endif