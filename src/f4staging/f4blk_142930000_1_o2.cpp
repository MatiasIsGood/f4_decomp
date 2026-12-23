// src/f4staging/f4blk_142930000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdexcept>

// @f4 0x142931af0
namespace f4m_142931af0 {
struct String_142931af0 {
    char buffer[16];
    uint64_t size;
    uint64_t capacity;
};

void FUN_1402627d0(String_142931af0* str, const char* text, uint32_t length);
void FUN_14292da50(int code, String_142931af0* str);

bool FUN_142931af0(char* dest, uint32_t width, uint32_t height, uint64_t* source, uint32_t available)
{
    uint32_t remaining = available - (uint32_t)*source;
    uint32_t needed = width * height;

    if (remaining < needed)
    {
        String_142931af0 message;
        message.capacity = 0xf;
        message.size = 0;
        message.buffer[0] = 0;
        FUN_1402627d0(&message, "string buffer", 0xd);
        FUN_14292da50(1, &message);
        return false;
    }

    for (uint32_t row = 0; row < height; row++)
    {
        for (uint32_t col = 0; col < width; col++)
        {
            char* src = (char*)*source;
            *dest++ = *src;
            ++*source;
        }
    }

    return true;
}
}   // namespace f4m_142931af0

// @f4 0x142931fc0
namespace f4m_142931fc0 {
struct ByteVector;
void FUN_14066aea0(ByteVector* bytes, size_t newCapacity);

struct ByteVector
{
    unsigned char* first;
    unsigned char* last;
    unsigned char* limit;

    __forceinline void ReserveForAppend()
    {
        if (static_cast<size_t>(limit - last) < 1)
        {
            const size_t maxSize = static_cast<size_t>(-1);
            if (maxSize - static_cast<size_t>(last - first) < 1)
                std::_Xlength_error("vector<T> too long");
            const size_t required = static_cast<size_t>(last - first) + 1;
            const size_t capacity = static_cast<size_t>(limit - first);
            const size_t growth = capacity / 2;
            const size_t expanded = maxSize - growth < capacity ? 0 : capacity + growth;
            FUN_14066aea0(this, expanded < required ? required : expanded);
        }
    }

    __forceinline void Append(const unsigned char& value)
    {
        if (&value < last && first <= &value)
        {
            const size_t index = static_cast<size_t>(&value - first);
            if (last == limit)
                ReserveForAppend();
            new (last) unsigned char(first[index]);
            ++last;
        }
        else
        {
            if (last == limit)
                ReserveForAppend();
            new (last) unsigned char(value);
            ++last;
        }
    }
};

void FUN_142931fc0(ByteVector* destination, const unsigned char* data,
                   uint32_t bytesPerGroup, uint32_t groupCount)
{
    for (uint32_t group = 0; group < groupCount; ++group)
    {
        for (uint32_t index = 0; index < bytesPerGroup; ++index)
            destination->Append(data[index]);
        data += bytesPerGroup;
    }
}
}   // namespace f4m_142931fc0
