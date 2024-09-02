#ifndef CRTPMESSAGE_H
#define CRTPMESSAGE_H
#include <string_view>
#include <string>
#include <unordered_map>
#include <vector>
#include <cstring>
#include <cstdint>
#include <memory>
#include <iostream>
#include <iomanip>
#include <istream>
#include <inttypes.h>
#include <ostream>
#include <sstream>
#include <fstream>
#include <istream>
#include <filesystem>

#include <fcntl.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/uio.h>
#include "endian.h"
#include <atomic>
#include <boost/intrusive_ptr.hpp>
#include <arpa/inet.h>
#include <boost/interprocess/containers/stable_vector.hpp>
#include <boost/interprocess/managed_shared_memory.hpp>
#include <boost/interprocess/allocators/allocator.hpp>
#include <arpa/inet.h>

// inline uint64_t htonll(uint64_t value) {
// #if __BYTE_ORDER == __LITTLE_ENDIAN
//     return (((uint64_t)htonl(value & 0xFFFFFFFFULL)) << 32) | htonl(value >> 32);
// #elif __BYTE_ORDER == __BIG_ENDIAN
//     return value;
// #endif
// }

class IntrusiveRefCounted {
private:
    mutable std::atomic<int> ref_count{0};

protected:
    virtual ~IntrusiveRefCounted() = default;

public:
    void add_ref() const {
        ref_count.fetch_add(1, std::memory_order_relaxed);
    }

    void release() const {
        if (ref_count.fetch_sub(1, std::memory_order_acq_rel) == 1) {
            delete this;
        }
    }
};

// // Intrusive pointer implementation
// template<typename T>
// class IntrusivePtr {
// private:
//     T* ptr;

// public:
//     IntrusivePtr(T* p = nullptr) : ptr(p) {
//         if (ptr) {
//             ptr->add_ref();
//         }
//     }

//     IntrusivePtr(const IntrusivePtr& other) : ptr(other.ptr) {
//         if (ptr) {
//             ptr->add_ref();
//         }
//     }

//     IntrusivePtr& operator=(const IntrusivePtr& other) {
//         if (this != &other) {
//             if (ptr) {
//                 ptr->release();
//             }
//             ptr = other.ptr;
//             if (ptr) {
//                 ptr->add_ref();
//             }
//         }
//         return *this;
//     }

//     ~IntrusivePtr() {
//         if (ptr) {
//             ptr->release();
//         }
//     }

//     T* operator->() const { return ptr; }
//     T& operator*() const { return *ptr; }
//     T* get() const { return ptr; }
// };
namespace bip = boost::interprocess;


template <typename Derived>
class Message : public IntrusiveRefCounted {
protected:
    uint16_t packetsize_;
    uint32_t seqnumber_;
    char msgtype_;
    uint32_t timestamp_;
    uint32_t orderrefno_;
    char side_[2];
    uint32_t size_;
    uint32_t newsize_;
    char stockticker_[9];
    double price_;
    // std::unordered_map<uint32_t,Message<Derived>*> map1;
    typedef bip::allocator<Message<Derived>*, bip::managed_shared_memory::segment_manager> ShmemAllocator;
    // Define stable_vector using the shared memory allocator
    typedef bip::stable_vector<Message<Derived>*, ShmemAllocator> StableVector;
    StableVector* map1;

public:
    Message(bip::managed_shared_memory& segment) 
        : map1(segment.find_or_construct<StableVector>("Map1")(segment.get_segment_manager())) {
    }

    // Implement these in the derived class
    inline std::string processMessage(void* buffer, uint32_t size) {
        return static_cast<Derived*>(this)->processMessage(buffer, size);
    }

    inline char* getStockticker() {
        return static_cast<Derived*>(this)->getStockticker();
    }

    inline double getPrice() {
        return static_cast<Derived*>(this)->getPrice();
    }

    inline uint32_t getSize() {
        return static_cast<Derived*>(this)->getSize();
    }

    inline void setStockticker(char* ticker) {
        static_cast<Derived*>(this)->setStockticker(ticker);
    }

    inline void setPrice(double price) {
        static_cast<Derived*>(this)->setPrice(price);
    }

    inline void setNewSize(uint32_t size) {
        static_cast<Derived*>(this)->setNewSize(size);
    }

    inline uint32_t getOrderefNumber() {
        return static_cast<Derived*>(this)->getOrderefNumber();
    }

    inline std::string onMessage() {
        return static_cast<Derived*>(this)->onMessage();
    }

    virtual ~Message(){};
};



// struct PackedMessage {
//     uint16_t msgType;
//     uint16_t msgSize;
//     char stockTicker[9];
//     uint64_t timestamp;
//     uint64_t orderRefNo;
//     char side[2];
//     uint32_t size;
//     uint64_t price; // Price stored as an integer, divide by 10000 later if needed
// } __attribute__((packed)); // Ensure no padding within the struct

// template <typename Derived>
// class Message : public IntrusiveRefCounted {
// protected:
//     PackedMessage packedMsg;
//     uint32_t seqnumber_;
//     uint16_t packetsize_;
//     std::unordered_map<uint32_t, Message<Derived>*> map1;

// public:
//     Message() =  default;

//     std::string processMessage(void* buffer, uint32_t size) {
//         return static_cast<Derived*>(this)->processMessage(buffer, size);
//     }


//     uint32_t getOrderefNumber() const {
//         return packedMsg.orderRefNo;
//     }

//     virtual ~Message() = default;
// };

// Derived Classes
class AddMessage : public Message<AddMessage> {
private:
    static constexpr std::string_view out_msgtype = "001";
    uint16_t out_msgsize = 44;

public:
    // Forward the segment to the base class constructor
    AddMessage(bip::managed_shared_memory& segment) : Message<AddMessage>(segment) {}

     void processMessage(void* buffer, uint32_t size, std::ofstream& outputFile);
    //std::string processMessage(void* buffer, uint32_t size);
    // double getPrice();    
    // char* getStockticker();

    // uint32_t getSize();
    uint32_t getOrderefNumber();
    // void setNewSize(uint32_t);
    // std::string onMessage();

    template <size_t N>
    friend size_t ReadString(const void* buffer, char (&str)[N]);

    virtual ~AddMessage(){};
};

// class ExecMessage : public Message<ExecMessage> {
// private:
//     static constexpr std::string_view out_msgtype = "\002";
//     uint16_t out_msgsize = 40;

// public:
//     ExecMessage() = default;

//     std::string processMessage(void* buffer, uint32_t size);
//     void setStockticker(char* ticker);
//     void setPrice(double price);
//     std::string onMessage();

//     virtual ~ExecMessage(){};
// };

// class ReduceMessage : public Message<ReduceMessage> {
// private:
//     static constexpr std::string_view out_msgtype = "\003";
//     uint16_t out_msgsize = 32;

// public:
//     ReduceMessage() = default;

//     std::string processMessage(void* buffer, uint32_t size);
//     void setStockticker(char* ticker);
//     void setNewsize(uint32_t size);
//     uint32_t getSize();
//     std::string onMessage();

//     virtual ~ReduceMessage(){};
// };

// class ReplaceMessage : public Message<ReplaceMessage> {
// private:
//     static constexpr std::string_view out_msgtype = "\004";
//     uint16_t out_msgsize = 48;
//     uint32_t old_orderrefno_;
//     uint32_t new_orderrefno_;

// public:
//     ReplaceMessage() = default;

//     std::string processMessage(void* buffer, uint32_t size);
//     void setStockticker(char* ticker);
//     std::string onMessage();

//     template <size_t N>
//     friend size_t ReadString(const void* buffer, char (&str)[N]);

//     virtual ~ReplaceMessage(){};
// };

inline void intrusive_ptr_add_ref(const IntrusiveRefCounted* p) {
    p->add_ref();
}

inline void intrusive_ptr_release(const IntrusiveRefCounted* p) {
    p->release();
}
#include "Message.inl"
#endif // MESSAGE_H
