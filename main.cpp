#include "Parser.h"
#include <vector>
#include <array>
#include <atomic>
#include <deque>
#include <iostream>
#include <thread>
#include <functional>
#include <chrono>
#include <x86intrin.h> // For __rdtsc on GCC/Clang/ICC
#include <boost/asio.hpp> // Boost.Asio header
#include <boost/asio/post.hpp>


// Global variables for strategy execution
std::atomic<bool> strategyDataReady{false};
std::atomic<bool> dataUpdated{false};
std::atomic<double> lastOrderPrice{0.0};
std::vector<double> bids, asks, bidVolumes, askVolumes;
std::atomic<size_t> bidSize{0}, askSize{0}, bidVolSize{0}, askVolSize{0};

// Strategy function signature
using StrategyFunction = std::function<void(
    const std::vector<double>& bids, size_t bidSize,
    const std::vector<double>& asks, size_t askSize,
    const std::vector<double>& bidVolumes, size_t bidVolSize,
    const std::vector<double>& askVolumes, size_t askVolSize,
    double lastOrderPrice, double threshold,
    double& strategyPrice, double& strategyVolume)>;

// Example strategy functions
extern "C" int execute_momentum_strategy(
    double* bids, int bid_size, double* asks, int ask_size,
    double* bid_volumes, int bid_vol_size, double* ask_volumes, int ask_vol_size,
    double last_order_price, double threshold,
    double* price, double* volume);

void runStrategyCython(double* bids, int bid_size, double* asks, int ask_size,
                       double* bid_volumes, int bid_vol_size, double* ask_volumes, int ask_vol_size,
                       double last_order_price, double threshold,
                       double& strategyPrice, double& strategyVolume) {
    // Invoke the Cython strategy here
    execute_momentum_strategy(
        bids, bid_size, asks, ask_size,
        bid_volumes, bid_vol_size, ask_volumes, ask_vol_size,
        last_order_price, threshold, &strategyPrice, &strategyVolume
    );
}

// Wrapper function for posting strategy execution
void runStrategy(const StrategyFunction& strategyFunc, int strategyId) {
    double strategyPrice = 0.0;
    double strategyVolume = 0.0;
    double threshold = 0.0; // Example threshold for each strategy

    if (strategyDataReady.load(std::memory_order_acquire)) {
        if (dataUpdated.load(std::memory_order_acquire)) {
            // Call the strategy function with the prepared data
            strategyFunc(
                bids, bidSize.load(std::memory_order_acquire),
                asks, askSize.load(std::memory_order_acquire),
                bidVolumes, bidVolSize.load(std::memory_order_acquire),
                askVolumes, askVolSize.load(std::memory_order_acquire),
                lastOrderPrice.load(std::memory_order_acquire), threshold,
                strategyPrice, strategyVolume
            );

            // Process the results of the strategy function
            std::cout << "Strategy " << strategyId << " - Price: " << strategyPrice << ", Volume: " << strategyVolume << std::endl;

            // Reset the flag
            strategyDataReady.store(false, std::memory_order_release);
            dataUpdated.store(false, std::memory_order_release);
        }
    }
}

int main() {
    std::deque<std::array<char, 44>> packetQueue;
    std::atomic<bool> doneReading{false};
    std::atomic<bool> noPacketLoss{true};
    constexpr int currentDate = 20180612;
    Parser myParser(currentDate, "myTestFile");
    auto start = __rdtsc();

    // Create an io_context (the thread pool)
    boost::asio::io_context ioContext;

    // Create a thread pool with threads equal to no of strategies to be invoked
    std::vector<std::thread> threadPool;
    for (int i = 0; i < 1; ++i) {
        threadPool.emplace_back([&]() {
            ioContext.run(); // Each thread will execute tasks from the io_context
        });
    }

    // Define the strategies to be run
   // Correct definition of the strategies to be run
    std::vector<StrategyFunction> strategies = {
    [](const std::vector<double>& bids, size_t bidSize,
       const std::vector<double>& asks, size_t askSize,
       const std::vector<double>& bidVolumes, size_t bidVolSize,
       const std::vector<double>& askVolumes, size_t askVolSize,
       double lastOrderPrice, double threshold,
       double& strategyPrice, double& strategyVolume) {
        // Call the Cython strategy function within the lambda
        runStrategyCython(
            const_cast<double*>(bids.data()), bidSize,
            const_cast<double*>(asks.data()), askSize,
            const_cast<double*>(bidVolumes.data()), bidVolSize,
            const_cast<double*>(askVolumes.data()), askVolSize,
            lastOrderPrice, threshold,
            strategyPrice, strategyVolume
        );
    }
};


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
            uint16_t packetSize = ntohs(*reinterpret_cast<const uint16_t*>(localbuf.data()));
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
                uint32_t seq = myParser.onUDPPacket(packet.data(), packet.size());

                // Update data and signal strategy threads
                strategyDataReady.store(true, std::memory_order_release);
                dataUpdated.store(true, std::memory_order_release);

                // Simulate data preparation
                bidSize.store(bids.size(), std::memory_order_release);
                askSize.store(asks.size(), std::memory_order_release);
                bidVolSize.store(bidVolumes.size(), std::memory_order_release);
                askVolSize.store(askVolumes.size(), std::memory_order_release);

                // Post strategy tasks for all strategies
                for (int i = 0; i < strategies.size(); ++i) {
                    boost::asio::post(ioContext, std::bind(runStrategy, strategies[i], i + 1));
                }

            } else {
                std::this_thread::yield();
            }
        }
    });

    producer.join();
    consumer.join();

    // Stop the io_context to signal threads to finish their tasks
    ioContext.stop();

    // Join all threads in the thread pool
    for (auto& thread : threadPool) {
        thread.join();
    }

    auto end = __rdtsc();
    double seconds = (static_cast<double>(end - start) / 3.5e9) * 1e6;
    std::cout << seconds;

    return 0;
}
