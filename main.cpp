
#include "Parser.h"
#include <cstdio>
#include <cstdint>
#include <fcntl.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <deque>
#include <vector>
#include <thread>
#include <atomic>
#include <iostream>
#include <chrono>

#include <x86intrin.h> // For __rdtsc on GCC/Clang/ICC

using namespace std;

int main() {
    std::deque<std::array<char, 44>> packetQueue;
    std::atomic<bool> doneReading{false};
    std::atomic<bool> noPacketLoss{true};
    std::atomic<int> prevSeq{0};
    constexpr int currentDate = 20180612;
    Parser myParser(currentDate, "myTestFile");

    // Producer thread
    std::thread producer([&]() {
        const char *inputFile = "test.in";
        int fd = open(inputFile, O_RDONLY); // Open your input file
        if (fd == -1) {
            std::cerr << "Failed to open input file\n";
            return;
        }

        std::array<char, 44> localbuf;
        uint16_t prevSeqNum = 0;

        while (read(fd, localbuf.data(), 2) != 0) {
            //uint16_t packetSize = ntohs((uint16_t)localbuf.data());
            uint16_t packetSize = ntohs(*reinterpret_cast<uint16_t*>(localbuf.data()));

            read(fd, localbuf.data() + 2, packetSize - 2);

            uint32_t currSeqNum;
            uint8_t* data = (uint8_t*)localbuf.data();
            ReadBigEndian(&data[2], currSeqNum);

            // Sequence number check for packet loss detection
            if (prevSeqNum != 0 && currSeqNum != prevSeqNum + 1) {
                noPacketLoss.store(false, std::memory_order_release);
            } else {
                noPacketLoss.store(true, std::memory_order_release);
            }

            while (packetQueue.size() >= 5000) { // Prevent buffer overflow
                std::this_thread::yield();
            }

            packetQueue.push_front(localbuf);
            prevSeqNum = currSeqNum;
        }

        doneReading.store(true, std::memory_order_release);
    });

    // Consumer thread
    std::thread consumer([&]() {
        while (!doneReading.load(std::memory_order_acquire) || !packetQueue.empty()) {
            if (!packetQueue.empty()) {
                auto& packet = packetQueue.back();
                packetQueue.pop_back();
                auto start = __rdtsc();
                uint32_t seq = myParser.onUDPPacket(packet.data(), packet.size());
                auto end = __rdtsc();
                 double seconds = (static_cast<double>(end - start) / 3.5e9) * 1e9;
                cout << seconds / 1000 << '\n';
                prevSeq.store(seq, std::memory_order_release);
            } else {
                std::this_thread::yield();
            }
        }
    });

    producer.join();
    consumer.join();
    return 0;
}
