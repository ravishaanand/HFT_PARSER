#include "Parser.h"
#include <cstdio>

#include <cstdint>

#include <fcntl.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/uio.h>
#include <ctime>
#include <stdint.h> // For uint64_t
#include <x86intrin.h> // For __rdtsc on GCC/Clang/ICC


constexpr char *inputFile = "test.in";




int main(int argc, char **argv) {
    constexpr int currentDate = 20180612;
    Parser myParser(currentDate, "myTestFile");
    int fd = open(inputFile, O_RDONLY);
    if (fd == -1) {
        fprintf(stderr, "Couldn't open %s\n", inputFile);
        return 1;
    }
    char bigbuf[5000];
    // timespec start, end;
    // std::ofstream file;
    // Record start time
    // clock_gettime(CLOCK_MONOTONIC, &start);
    // Some operations
    // auto start = std::chrono::high_resolution_clock::now();
    // circular_ring_buff bigbuff[5000];
    // prdoucer asynchronous operations  
    // bool empty = false;  
    // previous_seq = 0;
    // bool no_packet_lost = true
    while (read(fd, bigbuf, 2) != 0 && tail != bigbuf.end()) { //read(span<char> bigbuf)
        const uint16_t packetSize = htons(*(uint16_t *)bigbuf);
        read(fd, bigbuf + 2, packetSize - 2);
        uint8_t curr_seq_= ReadBigEndian(&data[index],seqnumber_);
        if(curr_seq_ - prev_seq != 1){
          no_packet_loss = false
        }
        // size_t index = 0;
        // const uint8_t* data = (uint8_t*)bigbuf;
    // uint16_t packetsize_;
    // // uint32_t seqnumber_;
    // index += ReadBigEndian(&data[index],packetsize_);
    // index += ReadBigEndian(&data[index],seqnumber_);
    // char type=data[index];
    //   boost::intrusive_ptr<AddMessage> message(new AddMessage());
        // std::string result = order.process(&data[index],len);
        // message.proce<AddMessage>(message, len, &data[index], index, file);  
    // std::string result = order.process(&data[index],len);
        // file << message->processMessage(data1,index);
    }
    // consumer 
    if(head - 1 == tail){
      t2.sleep();
      empty = true;
    }
    char* buff[44];
     if (!no_packet_lost){
        //t2.sleep()
        // put that packet in front of bigbuff
        // t2.start()
    }
    while(!empty){
        buff = bigbuf.pop_back();
        myParser.onUDPPacket(buff, packetSize);
    }
    int64_t latency = end1 - start1;
    constexpr  double cycles_per_second = 3.5e9; // For a 3.5 GHz CPU
    const double time_in_seconds = static_cast<double>(latency) / cycles_per_second;
    const double time_in_nanoseconds = time_in_seconds * 1e9;
    std::cout<< "TIme taken: "<< time_in_nanoseconds/1000<<'\n';
    //  clock_gettime(CLOCK_MONOTONIC, &end);

    // // Calculate the difference in nanoseconds
    // long seconds = end.tv_sec - start.tv_sec;
    // long nanoseconds = end.tv_nsec - start.tv_nsec;
    // long elapsed = seconds * 1e9 + nanoseconds;

    // uint64_t end = __rdtsc();
    // uint64_t latency = end - start;
    // constexpr  double cycles_per_second = 3.5e9; // For a 3.5 GHz CPU
    // const double time_in_seconds = static_cast<double>(latency) / cycles_per_second;
    // const double time_in_nanoseconds = time_in_seconds * 1e9;

    // // std::cout<< "TIme taken: "<< time_in_nanoseconds/1000<<'\n';
    // // Open the file in append mode
    // std::ofstream latencyFile("output.txt", std::ios::app);

    // if (latencyFile.is_open()) {
    //     // Write the latency to the file
    //     latencyFile << "Latency: " << time_in_nanoseconds/1000 << " microseconds" << '\n';
    //     // Close the file
    //     latencyFile.close();
    // }
    // auto end = std::chrono::high_resolution_clock::now();
    // auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    // std::cout << "Time taken: " << duration.count() << " microseconds" << std::endl;
   // close(fd);

    return 0;
}
