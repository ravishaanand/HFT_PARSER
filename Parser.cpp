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





Parser::~Parser(){
    if (file.is_open())
     {
         file.flush();
         file.close();
        //  std::cout << "File " << fileName << " has been closed." << std::endl;
    }
}