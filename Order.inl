// //#include "Order.h"

// #include <cassert>

// inline std::string AddOrder::process(void* buffer,uint32_t size)
// {
//     if(size==0)
//     return "";

//     uint8_t* data = (uint8_t*)buffer;
    
//     boost::intrusive_ptr<AddMessage> message(new AddMessage());
    
//     std::string result = message->processMessage(data,size);
//     map1.emplace(message->getOrderefNumber(), message.get());
//     // message.reset();
//     // map1.insert(std::pair<uint32_t,Message*>(message->getOrderefNumber(),message));

//     return result;
// }
// inline std::string AddOrder::getWriteString(){
//    return message->onMessage();
// }
// inline bool ExecOrder::process(void* buffer,uint32_t size){
//     // if [[unlikely]] (size==0)
//     // return false;

//     uint8_t* data = (uint8_t*)buffer;
   
//     boost::intrusive_ptr<ExecMessage> message(new ExecMessage());

//     if (!message->processMessage(data,size))
//         return false;

//     //assert(map1.find(message->getOrderefNumber())!=map1.end() && "Order to be Executed doesn't exist.");

//     if(map1.find(message->getOrderefNumber())==map1.end()){return false;}

//     message->setStockticker(map1[message->getOrderefNumber()]->getStockticker());
//     message->setPrice(map1[message->getOrderefNumber()]->getPrice());

//     return true;
// }
// inline std::string ExecOrder::getWriteString(){
//    return message->onMessage();
// }
// inline bool ReduceOrder::process(void* buffer,uint32_t size){
//     if(size==0)
//     return false;

//     uint8_t* data = (uint8_t*)buffer;
//     boost::intrusive_ptr<ReduceMessage>message(new ReduceMessage());

//     if(!message->processMessage(data,size))
//     return false;

//     // assert(map1.find(message->getOrderefNumber())!=map1.end() && "Order to be reduced doesn't exist.");

//     if(map1.find(message->getOrderefNumber())==map1.end())
//     return false;

   

//     uint32_t new_size = map1[message->getOrderefNumber()]->getSize() - message->getSize();
//     message->setNewSize(new_size);

//     message->setStockticker(map1[message->getOrderefNumber()]->getStockticker());

//     return true;
// }
// inline std::string ReduceOrder::getWriteString(){
//    return message->onMessage();
// }
// inline bool ReplaceOrder::process(void* buffer,uint32_t size)
// {
//     if(size==0)
//     return false;

//     uint8_t* data = (uint8_t*)buffer;
   
//     boost::intrusive_ptr<ReplaceMessage> message(new ReplaceMessage());

//     if(!message->processMessage(data,size))
//     return false;

//     // assert(map1.find(message->getOrderefNumber())!=map1.end() && "Order to be replaced doesn't exist.");

//     if(map1.find(message->getOrderefNumber())==map1.end())
//     return false;

//     message->setStockticker(map1[message->getOrderefNumber()]->getStockticker());

//     uint32_t newsize=0;
//     map1[message->getOrderefNumber()]->setNewSize(newsize);

//     return true;
// }
// inline std::string ReplaceOrder::getWriteString(){
//    return message->onMessage();
// }