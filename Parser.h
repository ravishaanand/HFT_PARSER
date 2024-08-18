#pragma once

#include <string>
#include "CRTP.h"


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
    
    void onUDPPacket(void* buf, size_t len);
    void writeOrder(const std::string &);
    virtual ~Parser();
};
