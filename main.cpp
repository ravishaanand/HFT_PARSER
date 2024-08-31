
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


template<typename T, std::size_t N>
class RingBuffer {
public:
    RingBuffer() : head_(0), tail_(0), size_(0) {}

    bool push(const T& item) {
        std::size_t current_head = head_.load(std::memory_order_relaxed);
        std::size_t next_head = (current_head + 1) % N;

        if (next_head == tail_.load(std::memory_order_acquire)) {
            // Buffer is full
            return false;
        }

        buffer_[current_head] = item;
        head_.store(next_head, std::memory_order_release);
        ++size_;
        return true;
    }

    bool pop(T& item) {
        std::size_t current_tail = tail_.load(std::memory_order_relaxed);

        if (current_tail == head_.load(std::memory_order_acquire)) {
            // Buffer is empty
            return false;
        }

        item = buffer_[current_tail];
        tail_.store((current_tail + 1) % N, std::memory_order_release);
        --size_;
        return true;
    }

    std::size_t size() const {
        return size_.load(std::memory_order_acquire);
    }

    bool empty() const {
        return size_.load(std::memory_order_acquire) == 0;
    }

    bool full() const {
        return (head_.load(std::memory_order_acquire) + 1) % N == tail_.load(std::memory_order_acquire);
    }
private:
    std::array<T, N> buffer_;
    std::atomic<std::size_t> head_;
    std::atomic<std::size_t> tail_;
    std::atomic<std::size_t> size_;
};

// Define ring buffer with fixed size
constexpr std::size_t bufferSize = 5000;
using RingBufferType = RingBuffer<std::array<char, 44>, bufferSize>;

int main() {
    //std::deque<std::array<char, 44>> packetQueue;
    auto start = __rdtsc();
                
    RingBufferType packetQueue;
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
           // cout<<packetSize<<' '<<data<<'\n';

            // Sequence number check for packet loss detection
            if (prevSeqNum != 0 && currSeqNum != prevSeqNum + 1) {
                noPacketLoss.store(false, std::memory_order_release);
            } else {
                noPacketLoss.store(true, std::memory_order_release);
            }

            // while (packetQueue.size() >= 5000) { // Prevent buffer overflow
            //     std::this_thread::yield();
            // }

            // packetQueue.push_front(localbuf);
            // prevSeqNum = currSeqNum;
            while (!packetQueue.push(localbuf)) {
                std::this_thread::yield(); // Wait until space becomes available
            }

            prevSeqNum = currSeqNum;
        }

        doneReading.store(true, std::memory_order_release);
        // packetQueue.set_done();
        // close(fd);
    });

    // Consumer thread
    std::thread consumer([&]() {
        while (!doneReading.load(std::memory_order_acquire) || !packetQueue.empty()) {
            std::array<char, 44> packet;
            if (packetQueue.pop(packet)) {
                uint32_t seq = myParser.onUDPPacket(packet.data(), 40);
                prevSeq.store(seq, std::memory_order_release);
            } else {
                std::this_thread::yield();
            }
        }
    });
    
    producer.join();
    consumer.join();
    auto end = __rdtsc();
                 double seconds = (static_cast<double>(end - start) / 3.5e9) * 1e9;
                cout << seconds / 1000 << '\n';
                
    return 0;
}
