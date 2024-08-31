template<typename T>
inline bool IsBigEndian(T& value)
{
     return false;
}

inline bool Endian::IsLittleEndian()
{
    return true;
}

template <typename T>
typename std::enable_if<std::is_same_v<T, int8_t> || std::is_same_v<T, uint8_t>, size_t>::type
inline ReadBigEndian(const void* buffer, T& value)
{
    // Handle 8-bit integers
    //((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[0];
    std::memcpy(&value, buffer, sizeof(value));
    return 1;
}

template <typename T>
typename std::enable_if<std::is_same_v<T, int16_t> || std::is_same_v<T, uint16_t>, size_t>::type
inline ReadBigEndian(const void* buffer, T& value)
{
    // Handle 16-bit integers
    // if (IsBigEndian(value)) {
    //     ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[0];
    //     ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[1];
    // } else {
    //     ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[1];
    //     ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[0];
    // }

    const uint8_t* byteBuffer = static_cast<const uint8_t*>(buffer);

    if (IsBigEndian(value))
    {
        // Directly assign if the system is big-endian
        std::memcpy(&value, buffer, sizeof(value));
    }
    else
    {
        // Reverse the byte order for little-endian systems
        value = (static_cast<uint16_t>(byteBuffer[1]) << 8) |
                static_cast<uint16_t>(byteBuffer[0]);
    }

    return 2;
}

template <typename T>
typename std::enable_if<std::is_same_v<T, int32_t> || std::is_same_v<T, uint32_t>, size_t>::type
inline ReadBigEndian(const void* buffer, T& value)
{
    // Handle 32-bit integers
    // if (IsBigEndian(value)) {
    //     ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[0];
    //     ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[1];
    //     ((uint8_t*)&value)[2] = ((const uint8_t*)buffer)[2];
    //     ((uint8_t*)&value)[3] = ((const uint8_t*)buffer)[3];
    // } else {
    //     ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[3];
    //     ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[2];
    //     ((uint8_t*)&value)[2] = ((const uint8_t*)buffer)[1];
    //     ((uint8_t*)&value)[3] = ((const uint8_t*)buffer)[0];
    // }
    // static_assert(sizeof(T) == 4, "This function only supports 64-bit types.");

    // const uint8_t* byteBuffer = static_cast<const uint8_t*>(buffer);

    // if (IsBigEndian(value))
    // {
    //     // Directly combine bytes if the system is big-endian
    //     std::memcpy(&value, buffer, sizeof(value));
    // }
    // else
    // {
    //     // Reverse byte order for little-endian systems
    //     value = (static_cast<uint32_t>(byteBuffer[3]) << 24) |
    //             (static_cast<uint32_t>(byteBuffer[2]) << 16) |
    //             (static_cast<uint32_t>(byteBuffer[1]) << 8)  |
    //             (static_cast<uint32_t>(byteBuffer[0]));
    // }

    // return 4; 
    if (IsBigEndian(value))
    {
        ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[0];
        ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[1];
        ((uint8_t*)&value)[2] = ((const uint8_t*)buffer)[2];
        ((uint8_t*)&value)[3] = ((const uint8_t*)buffer)[3];
    }
    else
    {
        ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[3];
        ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[2];
        ((uint8_t*)&value)[2] = ((const uint8_t*)buffer)[1];
        ((uint8_t*)&value)[3] = ((const uint8_t*)buffer)[0];
    }

    return 4;
}

template <typename T>
typename std::enable_if<std::is_same_v<T, int64_t> || std::is_same_v<T, uint64_t>, size_t>::type
inline ReadBigEndian(const void* buffer, T& value)
{
    // Handle 64-bit integers
    // if (IsBigEndian(value)) {
    //     ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[0];
    //     ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[1];
    //     ((uint8_t*)&value)[2] = ((const uint8_t*)buffer)[2];
    //     ((uint8_t*)&value)[3] = ((const uint8_t*)buffer)[3];
    //     ((uint8_t*)&value)[4] = ((const uint8_t*)buffer)[4];
    //     ((uint8_t*)&value)[5] = ((const uint8_t*)buffer)[5];
    //     ((uint8_t*)&value)[6] = ((const uint8_t*)buffer)[6];
    //     ((uint8_t*)&value)[7] = ((const uint8_t*)buffer)[7];
    // } else {
    //     ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[7];
    //     ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[6];
    //     ((uint8_t*)&value)[2] = ((const uint8_t*)buffer)[5];
    //     ((uint8_t*)&value)[3] = ((const uint8_t*)buffer)[4];
    //     ((uint8_t*)&value)[4] = ((const uint8_t*)buffer)[3];
    //     ((uint8_t*)&value)[5] = ((const uint8_t*)buffer)[2];
    //     ((uint8_t*)&value)[6] = ((const uint8_t*)buffer)[1];
    //     ((uint8_t*)&value)[7] = ((const uint8_t*)buffer)[0];
    // }
    static_assert(sizeof(T) == 8, "This function only supports 64-bit types.");

    const uint8_t* byteBuffer = static_cast<const uint8_t*>(buffer);

    if (IsBigEndian(value))
    {
        // Directly combine bytes if the system is big-endian
        std::memcpy(&value, buffer, sizeof(value));
    }
    else
    {
        // Reverse byte order for little-endian systems
        value = (static_cast<uint64_t>(byteBuffer[7]) << 56) |
                (static_cast<uint64_t>(byteBuffer[6]) << 48) |
                (static_cast<uint64_t>(byteBuffer[5]) << 40) |
                (static_cast<uint64_t>(byteBuffer[4]) << 32) |
                (static_cast<uint64_t>(byteBuffer[3]) << 24) |
                (static_cast<uint64_t>(byteBuffer[2]) << 16) |
                (static_cast<uint64_t>(byteBuffer[1]) << 8)  |
                (static_cast<uint64_t>(byteBuffer[0]));
    }
    return 8;
}




// template <typename T>
// typename std::enable_if<std::is_integral_v<T>, size_t>::type
// inline ReadBigEndian(const void* buffer, T& value)
// {
//     if constexpr (std::is_same_v<T, int8_t> || std::is_same_v<T, uint8_t>) {
//         // Handle 8-bit integers
//         ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[0];
//         return 1;
//     } else if constexpr (std::is_same_v<T, int16_t> || std::is_same_v<T, uint16_t>) {
//         // Handle 16-bit integers
//         if (IsBigEndian(value)) {
//             ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[0];
//             ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[1];
//         } else {
//             ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[1];
//             ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[0];
//         }
//         return 2;
//     } else if constexpr (std::is_same_v<T, int32_t> || std::is_same_v<T, uint32_t>) {
//         // Handle 32-bit integers
//         if (IsBigEndian(value)) {
//             ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[0];
//             ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[1];
//             ((uint8_t*)&value)[2] = ((const uint8_t*)buffer)[2];
//             ((uint8_t*)&value)[3] = ((const uint8_t*)buffer)[3];
//         } else {
//             ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[3];
//             ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[2];
//             ((uint8_t*)&value)[2] = ((const uint8_t*)buffer)[1];
//             ((uint8_t*)&value)[3] = ((const uint8_t*)buffer)[0];
//         }
//         return 4;

//     } else if constexpr (std::is_same_v<T, int64_t> || std::is_same_v<T, uint64_t>) {
//         // Handle 64-bit integers
//         if (IsBigEndian(value)) {
//             ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[0];
//             ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[1];
//             ((uint8_t*)&value)[2] = ((const uint8_t*)buffer)[2];
//             ((uint8_t*)&value)[3] = ((const uint8_t*)buffer)[3];
//             ((uint8_t*)&value)[4] = ((const uint8_t*)buffer)[4];
//             ((uint8_t*)&value)[5] = ((const uint8_t*)buffer)[5];
//             ((uint8_t*)&value)[6] = ((const uint8_t*)buffer)[6];
//             ((uint8_t*)&value)[7] = ((const uint8_t*)buffer)[7];
//         } else {
//             ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[7];
//             ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[6];
//             ((uint8_t*)&value)[2] = ((const uint8_t*)buffer)[5];
//             ((uint8_t*)&value)[3] = ((const uint8_t*)buffer)[4];
//             ((uint8_t*)&value)[4] = ((const uint8_t*)buffer)[3];
//             ((uint8_t*)&value)[5] = ((const uint8_t*)buffer)[2];
//             ((uint8_t*)&value)[6] = ((const uint8_t*)buffer)[1];
//             ((uint8_t*)&value)[7] = ((const uint8_t*)buffer)[0];
//         }
//         return 8;

//     }
// }

// inline size_t Endian::ReadBigEndian(const void* buffer, int16_t& value)
// {
//     if (IsBigEndian(value))
//     {
//         ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[0];
//         ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[1];
//     }
//     else
//     {
//         ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[1];
//         ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[0];
//     }

//     return 2;
// }

// inline size_t Endian::ReadBigEndian(const void* buffer, uint16_t& value)
// {
//     if (IsBigEndian(value))
//     {
//         ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[0];
//         ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[1];
//     }
//     else
//     {
//         ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[1];
//         ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[0];
//     }

//     return 2;
// }

// inline size_t Endian::ReadBigEndian(const void* buffer, int32_t& value)
// {
//     if (IsBigEndian(value))
//     {
//         ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[0];
//         ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[1];
//         ((uint8_t*)&value)[2] = ((const uint8_t*)buffer)[2];
//         ((uint8_t*)&value)[3] = ((const uint8_t*)buffer)[3];
//     }
//     else
//     {
//         ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[3];
//         ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[2];
//         ((uint8_t*)&value)[2] = ((const uint8_t*)buffer)[1];
//         ((uint8_t*)&value)[3] = ((const uint8_t*)buffer)[0];
//     }

//     return 4;
// }

// inline size_t Endian::ReadBigEndian(const void* buffer, uint32_t& value)
// {
//     if (IsBigEndian(value))
//     {
//         ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[0];
//         ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[1];
//         ((uint8_t*)&value)[2] = ((const uint8_t*)buffer)[2];
//         ((uint8_t*)&value)[3] = ((const uint8_t*)buffer)[3];
//     }
//     else
//     {
//         ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[3];
//         ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[2];
//         ((uint8_t*)&value)[2] = ((const uint8_t*)buffer)[1];
//         ((uint8_t*)&value)[3] = ((const uint8_t*)buffer)[0];
//     }

//     return 4;
// }

// inline size_t Endian::ReadBigEndian(const void* buffer, int64_t& value)
// {
//     if (IsBigEndian(value))
//     {
//         ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[0];
//         ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[1];
//         ((uint8_t*)&value)[2] = ((const uint8_t*)buffer)[2];
//         ((uint8_t*)&value)[3] = ((const uint8_t*)buffer)[3];
//         ((uint8_t*)&value)[4] = ((const uint8_t*)buffer)[4];
//         ((uint8_t*)&value)[5] = ((const uint8_t*)buffer)[5];
//         ((uint8_t*)&value)[6] = ((const uint8_t*)buffer)[6];
//         ((uint8_t*)&value)[7] = ((const uint8_t*)buffer)[7];
//     }
//     else
//     {
//         ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[7];
//         ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[6];
//         ((uint8_t*)&value)[2] = ((const uint8_t*)buffer)[5];
//         ((uint8_t*)&value)[3] = ((const uint8_t*)buffer)[4];
//         ((uint8_t*)&value)[4] = ((const uint8_t*)buffer)[3];
//         ((uint8_t*)&value)[5] = ((const uint8_t*)buffer)[2];
//         ((uint8_t*)&value)[6] = ((const uint8_t*)buffer)[1];
//         ((uint8_t*)&value)[7] = ((const uint8_t*)buffer)[0];
//     }

//     return 8;
// }

// inline size_t Endian::ReadBigEndian(const void* buffer, uint64_t& value)
// {
//     if (IsBigEndian(value))
//     {
//         ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[0];
//         ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[1];
//         ((uint8_t*)&value)[2] = ((const uint8_t*)buffer)[2];
//         ((uint8_t*)&value)[3] = ((const uint8_t*)buffer)[3];
//         ((uint8_t*)&value)[4] = ((const uint8_t*)buffer)[4];
//         ((uint8_t*)&value)[5] = ((const uint8_t*)buffer)[5];
//         ((uint8_t*)&value)[6] = ((const uint8_t*)buffer)[6];
//         ((uint8_t*)&value)[7] = ((const uint8_t*)buffer)[7];
//     }
//     else
//     {
//         ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[7];
//         ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[6];
//         ((uint8_t*)&value)[2] = ((const uint8_t*)buffer)[5];
//         ((uint8_t*)&value)[3] = ((const uint8_t*)buffer)[4];
//         ((uint8_t*)&value)[4] = ((const uint8_t*)buffer)[3];
//         ((uint8_t*)&value)[5] = ((const uint8_t*)buffer)[2];
//         ((uint8_t*)&value)[6] = ((const uint8_t*)buffer)[1];
//         ((uint8_t*)&value)[7] = ((const uint8_t*)buffer)[0];
//     }

//     return 8;
// }

template<typename T>
typename std::enable_if<std::is_same_v<T, int16_t> || std::is_same_v<T, uint16_t>, size_t>::type
inline ReadLittleEndian(const void* buffer, T& value)
{
    if (IsBigEndian(value))
    {
        ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[1];
        ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[0];
    }
    else
    {
        ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[0];
        ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[1];
    }

    return 2;
}

// template<typename T>
// typename std::enable_if<std::is_same_v<T, int16_t> || std::is_same_v<T, uint16_t>, size_t>::type
// inline ReadLittleEndian(const void* buffer, T& value)
// {
//     if (IsBigEndian(value))
//     {
//         ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[1];
//         ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[0];
//     }
//     else
//     {
//         ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[0];
//         ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[1];
//     }

//     return 2;
// }


template<typename T>
typename std::enable_if<std::is_same_v<T, int32_t>, size_t>::type
inline ReadLittleEndian(const void* buffer, T& value)
{
    if (IsBigEndian(value))
    {
        ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[3];
        ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[2];
        ((uint8_t*)&value)[2] = ((const uint8_t*)buffer)[1];
        ((uint8_t*)&value)[3] = ((const uint8_t*)buffer)[0];
    }
    else
    {
        ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[0];
        ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[1];
        ((uint8_t*)&value)[2] = ((const uint8_t*)buffer)[2];
        ((uint8_t*)&value)[3] = ((const uint8_t*)buffer)[3];
    }

    return 4;
}

template<typename T>
typename std::enable_if<std::is_same_v<T, uint32_t>, size_t>::type
inline ReadLittleEndian(const void* buffer, T& value)
{
    if (IsBigEndian(value))
    {
        ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[3];
        ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[2];
        ((uint8_t*)&value)[2] = ((const uint8_t*)buffer)[1];
        ((uint8_t*)&value)[3] = ((const uint8_t*)buffer)[0];
    }
    else
    {
        ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[0];
        ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[1];
        ((uint8_t*)&value)[2] = ((const uint8_t*)buffer)[2];
        ((uint8_t*)&value)[3] = ((const uint8_t*)buffer)[3];
    }

    return 4;
}

template<typename T>
typename std::enable_if<std::is_same_v<T, int64_t>, size_t>::type
inline ReadLittleEndian(const void* buffer, T& value)
{
    if (IsBigEndian(value))
    {
        ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[7];
        ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[6];
        ((uint8_t*)&value)[2] = ((const uint8_t*)buffer)[5];
        ((uint8_t*)&value)[3] = ((const uint8_t*)buffer)[4];
        ((uint8_t*)&value)[4] = ((const uint8_t*)buffer)[3];
        ((uint8_t*)&value)[5] = ((const uint8_t*)buffer)[2];
        ((uint8_t*)&value)[6] = ((const uint8_t*)buffer)[1];
        ((uint8_t*)&value)[7] = ((const uint8_t*)buffer)[0];
    }
    else
    {
        ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[0];
        ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[1];
        ((uint8_t*)&value)[2] = ((const uint8_t*)buffer)[2];
        ((uint8_t*)&value)[3] = ((const uint8_t*)buffer)[3];
        ((uint8_t*)&value)[4] = ((const uint8_t*)buffer)[4];
        ((uint8_t*)&value)[5] = ((const uint8_t*)buffer)[5];
        ((uint8_t*)&value)[6] = ((const uint8_t*)buffer)[6];
        ((uint8_t*)&value)[7] = ((const uint8_t*)buffer)[7];
    }

    return 8;
}

template<typename T>
typename std::enable_if<std::is_same_v<T, uint64_t>, size_t>::type
inline ReadLittleEndian(const void* buffer, T& value)
{
    if (IsBigEndian(value))
    {
        ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[7];
        ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[6];
        ((uint8_t*)&value)[2] = ((const uint8_t*)buffer)[5];
        ((uint8_t*)&value)[3] = ((const uint8_t*)buffer)[4];
        ((uint8_t*)&value)[4] = ((const uint8_t*)buffer)[3];
        ((uint8_t*)&value)[5] = ((const uint8_t*)buffer)[2];
        ((uint8_t*)&value)[6] = ((const uint8_t*)buffer)[1];
        ((uint8_t*)&value)[7] = ((const uint8_t*)buffer)[0];
    }
    else
    {
        ((uint8_t*)&value)[0] = ((const uint8_t*)buffer)[0];
        ((uint8_t*)&value)[1] = ((const uint8_t*)buffer)[1];
        ((uint8_t*)&value)[2] = ((const uint8_t*)buffer)[2];
        ((uint8_t*)&value)[3] = ((const uint8_t*)buffer)[3];
        ((uint8_t*)&value)[4] = ((const uint8_t*)buffer)[4];
        ((uint8_t*)&value)[5] = ((const uint8_t*)buffer)[5];
        ((uint8_t*)&value)[6] = ((const uint8_t*)buffer)[6];
        ((uint8_t*)&value)[7] = ((const uint8_t*)buffer)[7];
    }

    return 8;
}

template<typename T>
typename std::enable_if<std::is_same_v<T, int16_t>, size_t>::type
inline WriteBigEndian(void* buffer, T value)
{
    if (IsBigEndian(value))
    {
        ((uint8_t*)buffer)[0] = ((const uint8_t*)&value)[0];
        ((uint8_t*)buffer)[1] = ((const uint8_t*)&value)[1];
    }
    else
    {
        ((uint8_t*)buffer)[0] = ((const uint8_t*)&value)[1];
        ((uint8_t*)buffer)[1] = ((const uint8_t*)&value)[0];
    }

    return 2;
}

template<typename T>
typename std::enable_if<std::is_same_v<T, uint16_t>, size_t>::type
inline WriteBigEndian(void* buffer, T value)
{
    if (IsBigEndian(value))
    {
        ((uint8_t*)buffer)[0] = ((const uint8_t*)&value)[0];
        ((uint8_t*)buffer)[1] = ((const uint8_t*)&value)[1];
    }
    else
    {
        ((uint8_t*)buffer)[0] = ((const uint8_t*)&value)[1];
        ((uint8_t*)buffer)[1] = ((const uint8_t*)&value)[0];
    }

    return 2;
}

template<typename T>
typename std::enable_if<std::is_same_v<T, int32_t>, size_t>::type
inline WriteBigEndian(void* buffer, T value)
{
    if (IsBigEndian(value))
    {
        ((uint8_t*)buffer)[0] = ((const uint8_t*)&value)[0];
        ((uint8_t*)buffer)[1] = ((const uint8_t*)&value)[1];
        ((uint8_t*)buffer)[2] = ((const uint8_t*)&value)[2];
        ((uint8_t*)buffer)[3] = ((const uint8_t*)&value)[3];
    }
    else
    {
        ((uint8_t*)buffer)[0] = ((const uint8_t*)&value)[3];
        ((uint8_t*)buffer)[1] = ((const uint8_t*)&value)[2];
        ((uint8_t*)buffer)[2] = ((const uint8_t*)&value)[1];
        ((uint8_t*)buffer)[3] = ((const uint8_t*)&value)[0];
    }

    return 4;
}

template<typename T>
typename std::enable_if<std::is_same_v<T, uint32_t>, size_t>::type
inline WriteBigEndian(void* buffer, T value)
{
    if (IsBigEndian(value))
    {
        ((uint8_t*)buffer)[0] = ((const uint8_t*)&value)[0];
        ((uint8_t*)buffer)[1] = ((const uint8_t*)&value)[1];
        ((uint8_t*)buffer)[2] = ((const uint8_t*)&value)[2];
        ((uint8_t*)buffer)[3] = ((const uint8_t*)&value)[3];
    }
    else
    {
        ((uint8_t*)buffer)[0] = ((const uint8_t*)&value)[3];
        ((uint8_t*)buffer)[1] = ((const uint8_t*)&value)[2];
        ((uint8_t*)buffer)[2] = ((const uint8_t*)&value)[1];
        ((uint8_t*)buffer)[3] = ((const uint8_t*)&value)[0];
    }

    return 4;
}

template<typename T>
typename std::enable_if<std::is_same_v<T, int64_t>, size_t>::type
inline WriteBigEndian(void* buffer, T value)
{
    if (IsBigEndian(value))
    {
        ((uint8_t*)buffer)[0] = ((const uint8_t*)&value)[0];
        ((uint8_t*)buffer)[1] = ((const uint8_t*)&value)[1];
        ((uint8_t*)buffer)[2] = ((const uint8_t*)&value)[2];
        ((uint8_t*)buffer)[3] = ((const uint8_t*)&value)[3];
        ((uint8_t*)buffer)[4] = ((const uint8_t*)&value)[4];
        ((uint8_t*)buffer)[5] = ((const uint8_t*)&value)[5];
        ((uint8_t*)buffer)[6] = ((const uint8_t*)&value)[6];
        ((uint8_t*)buffer)[7] = ((const uint8_t*)&value)[7];
    }
    else
    {
        ((uint8_t*)buffer)[0] = ((const uint8_t*)&value)[7];
        ((uint8_t*)buffer)[1] = ((const uint8_t*)&value)[6];
        ((uint8_t*)buffer)[2] = ((const uint8_t*)&value)[5];
        ((uint8_t*)buffer)[3] = ((const uint8_t*)&value)[4];
        ((uint8_t*)buffer)[4] = ((const uint8_t*)&value)[3];
        ((uint8_t*)buffer)[5] = ((const uint8_t*)&value)[2];
        ((uint8_t*)buffer)[6] = ((const uint8_t*)&value)[1];
        ((uint8_t*)buffer)[7] = ((const uint8_t*)&value)[0];
    }

    return 8;
}

template<typename T>
typename std::enable_if<std::is_same_v<T, uint64_t>, size_t>::type
inline WriteBigEndian(void* buffer, T value)
{
    if (IsBigEndian(value))
    {
        ((uint8_t*)buffer)[0] = ((const uint8_t*)&value)[0];
        ((uint8_t*)buffer)[1] = ((const uint8_t*)&value)[1];
        ((uint8_t*)buffer)[2] = ((const uint8_t*)&value)[2];
        ((uint8_t*)buffer)[3] = ((const uint8_t*)&value)[3];
        ((uint8_t*)buffer)[4] = ((const uint8_t*)&value)[4];
        ((uint8_t*)buffer)[5] = ((const uint8_t*)&value)[5];
        ((uint8_t*)buffer)[6] = ((const uint8_t*)&value)[6];
        ((uint8_t*)buffer)[7] = ((const uint8_t*)&value)[7];
    }
    else
    {
        ((uint8_t*)buffer)[0] = ((const uint8_t*)&value)[7];
        ((uint8_t*)buffer)[1] = ((const uint8_t*)&value)[6];
        ((uint8_t*)buffer)[2] = ((const uint8_t*)&value)[5];
        ((uint8_t*)buffer)[3] = ((const uint8_t*)&value)[4];
        ((uint8_t*)buffer)[4] = ((const uint8_t*)&value)[3];
        ((uint8_t*)buffer)[5] = ((const uint8_t*)&value)[2];
        ((uint8_t*)buffer)[6] = ((const uint8_t*)&value)[1];
        ((uint8_t*)buffer)[7] = ((const uint8_t*)&value)[0];
    }

    return 8;
}

template<typename T>
typename std::enable_if<std::is_same_v<T, int16_t>, size_t>::type
inline WriteLittleEndian(void* buffer, T value)
{
    if (IsBigEndian(value))
    {
        ((uint8_t*)buffer)[0] = ((const uint8_t*)&value)[1];
        ((uint8_t*)buffer)[1] = ((const uint8_t*)&value)[0];
    }
    else
    {
        ((uint8_t*)buffer)[0] = ((const uint8_t*)&value)[0];
        ((uint8_t*)buffer)[1] = ((const uint8_t*)&value)[1];
    }

    return 2;
}

template<typename T>
typename std::enable_if<std::is_same_v<T, uint16_t>, size_t>::type
inline WriteLittleEndian(void* buffer, T value)
{
    if (IsBigEndian(value))
    {
        ((uint8_t*)buffer)[0] = ((const uint8_t*)&value)[1];
        ((uint8_t*)buffer)[1] = ((const uint8_t*)&value)[0];
    }
    else
    {
        ((uint8_t*)buffer)[0] = ((const uint8_t*)&value)[0];
        ((uint8_t*)buffer)[1] = ((const uint8_t*)&value)[1];
    }

    return 2;
}

template<typename T>
typename std::enable_if<std::is_same_v<T, int32_t>, size_t>::type
inline WriteLittleEndian(void* buffer, T value)
{
    if (IsBigEndian(value))
    {
        ((uint8_t*)buffer)[0] = ((const uint8_t*)&value)[3];
        ((uint8_t*)buffer)[1] = ((const uint8_t*)&value)[2];
        ((uint8_t*)buffer)[2] = ((const uint8_t*)&value)[1];
        ((uint8_t*)buffer)[3] = ((const uint8_t*)&value)[0];
    }
    else
    {
        ((uint8_t*)buffer)[0] = ((const uint8_t*)&value)[0];
        ((uint8_t*)buffer)[1] = ((const uint8_t*)&value)[1];
        ((uint8_t*)buffer)[2] = ((const uint8_t*)&value)[2];
        ((uint8_t*)buffer)[3] = ((const uint8_t*)&value)[3];
    }

    return 4;
}

template<typename T>
typename std::enable_if<std::is_same_v<T, uint32_t>, size_t>::type
inline WriteLittleEndian(void* buffer, T value)
{
    if (IsBigEndian(value))
    {
        ((uint8_t*)buffer)[0] = ((const uint8_t*)&value)[3];
        ((uint8_t*)buffer)[1] = ((const uint8_t*)&value)[2];
        ((uint8_t*)buffer)[2] = ((const uint8_t*)&value)[1];
        ((uint8_t*)buffer)[3] = ((const uint8_t*)&value)[0];
    }
    else
    {
        ((uint8_t*)buffer)[0] = ((const uint8_t*)&value)[0];
        ((uint8_t*)buffer)[1] = ((const uint8_t*)&value)[1];
        ((uint8_t*)buffer)[2] = ((const uint8_t*)&value)[2];
        ((uint8_t*)buffer)[3] = ((const uint8_t*)&value)[3];
    }

    return 4;
}

template<typename T>
typename std::enable_if<std::is_same_v<T, int64_t>, size_t>::type
inline WriteLittleEndian(void* buffer, T value)
{
    if (IsBigEndian(value))
    {
        ((uint8_t*)buffer)[0] = ((const uint8_t*)&value)[7];
        ((uint8_t*)buffer)[1] = ((const uint8_t*)&value)[6];
        ((uint8_t*)buffer)[2] = ((const uint8_t*)&value)[5];
        ((uint8_t*)buffer)[3] = ((const uint8_t*)&value)[4];
        ((uint8_t*)buffer)[4] = ((const uint8_t*)&value)[3];
        ((uint8_t*)buffer)[5] = ((const uint8_t*)&value)[2];
        ((uint8_t*)buffer)[6] = ((const uint8_t*)&value)[1];
        ((uint8_t*)buffer)[7] = ((const uint8_t*)&value)[0];
    }
    else
    {
        ((uint8_t*)buffer)[0] = ((const uint8_t*)&value)[0];
        ((uint8_t*)buffer)[1] = ((const uint8_t*)&value)[1];
        ((uint8_t*)buffer)[2] = ((const uint8_t*)&value)[2];
        ((uint8_t*)buffer)[3] = ((const uint8_t*)&value)[3];
        ((uint8_t*)buffer)[4] = ((const uint8_t*)&value)[4];
        ((uint8_t*)buffer)[5] = ((const uint8_t*)&value)[5];
        ((uint8_t*)buffer)[6] = ((const uint8_t*)&value)[6];
        ((uint8_t*)buffer)[7] = ((const uint8_t*)&value)[7];
    }

    return 8;
}

template<typename T>
typename std::enable_if<std::is_same_v<T, uint64_t>, size_t>::type
inline WriteLittleEndian(void* buffer, T value)
{
    if (IsBigEndian(value))
    {
        ((uint8_t*)buffer)[0] = ((const uint8_t*)&value)[7];
        ((uint8_t*)buffer)[1] = ((const uint8_t*)&value)[6];
        ((uint8_t*)buffer)[2] = ((const uint8_t*)&value)[5];
        ((uint8_t*)buffer)[3] = ((const uint8_t*)&value)[4];
        ((uint8_t*)buffer)[4] = ((const uint8_t*)&value)[3];
        ((uint8_t*)buffer)[5] = ((const uint8_t*)&value)[2];
        ((uint8_t*)buffer)[6] = ((const uint8_t*)&value)[1];
        ((uint8_t*)buffer)[7] = ((const uint8_t*)&value)[0];
    }
    else
    {
        ((uint8_t*)buffer)[0] = ((const uint8_t*)&value)[0];
        ((uint8_t*)buffer)[1] = ((const uint8_t*)&value)[1];
        ((uint8_t*)buffer)[2] = ((const uint8_t*)&value)[2];
        ((uint8_t*)buffer)[3] = ((const uint8_t*)&value)[3];
        ((uint8_t*)buffer)[4] = ((const uint8_t*)&value)[4];
        ((uint8_t*)buffer)[5] = ((const uint8_t*)&value)[5];
        ((uint8_t*)buffer)[6] = ((const uint8_t*)&value)[6];
        ((uint8_t*)buffer)[7] = ((const uint8_t*)&value)[7];
    }

    return 8;
}