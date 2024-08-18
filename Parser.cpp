#include "Parser.h"

#include <string>
#include <cstdio>

Parser::Parser(int date, const std::string &outputFilename) : fileName(outputFilename)
{
    file.open(fileName);
    if(!file.is_open()){
        std::cerr << "The output file: " << fileName << " cannot be open! " << std::endl;
      }
    else {
      std::cout << "Opened " << fileName << " for writing." << std::endl;
  }
}
void Parser::writeOrder(const std::string &stringToWrite)
{
    std::cout << stringToWrite << '\n';
    file << stringToWrite;
}

// template<typename E, typename T>
template<typename T>
void processOrder(boost::intrusive_ptr<T>& message,size_t len, uint8_t* data, size_t index, std::ofstream& file){
    uint8_t* data1 = (uint8_t*)data;    
    // std::string result = order.process(&data[index],len);
    file << message->processMessage(data1,len);
    // else
    // std::cout<<order.getWriteString()<<'\n';   
}


void Parser::onUDPPacket(void* buffer, size_t len)
{
   constexpr size_t index = 0;
   uint8_t* data = (uint8_t*)buffer;

    // uint16_t packetsize_;
    // uint32_t seqnumber_;
    // index += Endian::ReadBigEndian(&data[index],packetsize_);
    // index += Endian::ReadBigEndian(&data[index],seqnumber_);
    // char type=data[index];
    // bool run = true;
    // if (type == 'E')
    // {
    //     ExecOrder order;
    //     processOrder<ExecMessage, ExecOrder>(order, len, data, index);

    // } else if(type == 'A')
    // {
        // AddOrder order;
        boost::intrusive_ptr<AddMessage> message(new AddMessage());
    // std::string result = order.process(&data[index],len);
        processOrder<AddMessage>(message, len, data, index, file);        
        // processOrder<AddMessage, AddOrder>(order, len, data, index, file);
// )
    // } else if(type == 'X')
    // {
    //     ReduceOrder order;
    //     processOrder<ReduceMessage, ReduceOrder>(order, len, data, index);
    // } else if(type == 'R')
    // {
    //     ReplaceOrder order;
    //     processOrder<ReplaceMessage, ReplaceOrder>(order, len, data, index);
    // } else {
    //     run = false;
    // }
}


Parser::~Parser(){
    // if (file.is_open())
    //  {
    //      file.flush();
    //      file.close();
    //      std::cout << "File " << fileName << " has been closed." << std::endl;
    // }
}