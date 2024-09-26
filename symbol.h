#ifndef CPPTRADER_MATCHING_SYMBOL_H
#define CPPTRADER_MATCHING_SYMBOL_H

//#include "utility/iostream.h"

#include <cstdint>
#include <cstring>

//! Symbol
struct Symbol
{
    //! Symbol Id
    uint32_t Id;
    //! Symbol name
    char Name[8];

    Symbol() noexcept = default;
    Symbol(uint32_t id, const char name[8]) noexcept;
    Symbol(const Symbol&) noexcept = default;
    Symbol(Symbol&&) noexcept = default;
    ~Symbol() noexcept = default;

    Symbol& operator=(const Symbol&) noexcept = default;
    Symbol& operator=(Symbol&&) noexcept = default;

    template <class TOutputStream>
    friend TOutputStream& operator<<(TOutputStream& stream, const Symbol& symbol);
};


#include "symbol.inl"

#endif // CPPTRADER_MATCHING_SYMBOL_H
