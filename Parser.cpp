#include "Parser.h"

#include <string>
#include <cstdio>



Parser::Parser(int date, const std::string &outputFilename) : fileName(outputFilename)
{
    file.open(fileName);
    if(!file.is_open()){
        std::cerr << "The output file: " << fileName << " cannot be open! " << std::endl;
      }
 //   else {
    //   std::cout << "Opened " << fileName << " for writing." << std::endl;
  //}
}


// template<typename E, typename T>
template<typename T>
constexpr inline void processOrder(boost::intrusive_ptr<T>& message,size_t len, uint8_t* data, size_t index, std::ofstream& file){
    // uint8_t* data1 = (uint8_t*)data;    
    // std::string result = order.process(&data[index],len);
    // std::future<void> result = std::async(std::launch::async, writeToFile,  message->processMessage(data,len));
    // result.get();
    file << message->processMessage(data,len);
    // else
    // std::cout<<order.getWriteString()<<'\n';   
}


//  inline void Parser::onUDPPacket(const void* buffer, const size_t len)
// {
//    size_t index = 0;
//    uint8_t* data = (uint8_t*)buffer;

//     uint16_t packetsize_;
//     uint32_t seqnumber_;
//     index += ReadBigEndian(&data[index],packetsize_);
//     index += ReadBigEndian(&data[index],seqnumber_);
//     // char type=data[index];
//     // bool run = true;
//     // if (type == 'E')
//     // {
//     //     // ExecOrder order;
//     //     std::cout<< "this is line no 47";
//     //     boost::intrusive_ptr<ExecMessage> message(new ExecMessage());
//     //     processOrder<ExecMessage>(message, len, &data[index], index, file);
//     //     // processOrder<ExecMessage, ExecOrder>(order, len, data, index);

//     // } else if(type == 'A')
//      //{
//         // AddOrder order;
//         // std::cout<< "this is line no 55";
//         boost::intrusive_ptr<AddMessage> message(new AddMessage());
//         // std::string result = order.process(&data[index],len);
//          message->processMessage(&data[index], len, file);
//         //processOrder<AddMessage>(message, len, &data[index], index, file);    
//         // processOrder<AddMessage, AddOrder>(order, len, data, index, file);
//    // }
//     //   else if(type == 'X')
//     //  {
//     //     //  ReduceOrder order;
//     //     std::cout<< "this is line no 63";
//     //     boost::intrusive_ptr<ReduceMessage> message(new ReduceMessage());
//     //     processOrder<ReduceMessage>(message, len, &data[index], index, file);
//     //     //  processOrder<ReduceMessage, ReduceOrder>(order, len, data, index);
//     //  } else if(type == 'R')
//     //  {
//     //     //  ReplaceOrder order;
//     //     std::cout<< "this is line no 70";
//     //     boost::intrusive_ptr<ReplaceMessage> message(new ReplaceMessage());
//     //     processOrder<ReplaceMessage>(message, len, &data[index], index, file);
//     //     //  processOrder<ReplaceMessage, ReplaceOrder>(order, len, data, index);
//     //  }    
//     //  } else {
//     //      run = false;
//     //  }
// }


Parser::~Parser(){
    if (file.is_open())
     {
         file.flush();
         file.close();
        //  std::cout << "File " << fileName << " has been closed." << std::endl;
    }
}