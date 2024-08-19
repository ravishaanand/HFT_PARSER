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

template<typename T>
void processOrder(T& message,size_t len, uint8_t* data, size_t index, std::ofstream& file){
    uint8_t* data1 = (uint8_t*)data;    
    file << message.processMessage(data1,len); 
}


void Parser::onUDPPacket(void* buffer, size_t len)
{
   size_t index = 0;
   uint8_t* data = (uint8_t*)buffer;

    uint16_t packetsize_;
    uint32_t seqnumber_;
    index += ReadBigEndian(&data[index],packetsize_);
    index += ReadBigEndian(&data[index],seqnumber_);
    char type=data[index];
    bool run = true;
    if (type == 'E')
    {
        ExecMessage message;
        processOrder<ExecMessage>(message, len, &data[index], index, file);
    }
      else if(type == 'A')
     {
        AddMessage message;
        processOrder<AddMessage>(message, len, &data[index], index, file);        
    }
      else if(type == 'X')
     {
        ReduceMessage message;
        processOrder<ReduceMessage>(message, len, &data[index], index, file);
     } else if(type == 'R')
     {
        ReplaceMessage message;
        processOrder<ReplaceMessage>(message, len, &data[index], index, file);
     }    
}


Parser::~Parser(){
    if (file.is_open())
     {
         file.flush();
         file.close();
         std::cout << "File " << fileName << " has been closed." << std::endl;
    }
}