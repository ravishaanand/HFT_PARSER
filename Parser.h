#pragma once

#include <string>
#include "CRTPMESSAGE.h"



class Parser {
  std::string fileName;
  std::ofstream file;
  public:
    // date - the day on which the data being parsed was generated.
    // It is specified as an integer in the form yyyymmdd.
    // For instance, 18 Oct 2023 would be specified as 20230618.
    //
    // outputFilename - name of the file output events should be written to.
    Parser(int date, const std::string &outputFilename);

    // buf - points to a char buffer containing bytes from a single UDP packet.
    // len - length of the packet.
    
    inline uint32_t onUDPPacket(const void* buf, size_t len){
    size_t index = 0;
    uint8_t* data = (uint8_t*)buf;
    uint16_t packetsize_;
    uint32_t seqnumber_;
    index += ReadBigEndian(&data[index],packetsize_);
    index += ReadBigEndian(&data[index],seqnumber_);
    // Create or open the shared memory segment
    boost::interprocess::managed_shared_memory segment(boost::interprocess::open_or_create, "MySharedMemory", 65536);
     // Create an AddMessage object
    boost::intrusive_ptr<AddMessage> message(new AddMessage(segment));
    //  boost::intrusive_ptr<AddMessage> message(new AddMessage());
    // std::string result = order.process(&data[index],len);
    message->processMessage(&data[index], len, file);
    return seqnumber_;
    }
    virtual ~Parser();
};
