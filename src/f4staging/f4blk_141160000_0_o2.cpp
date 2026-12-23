// src/f4staging/f4blk_141160000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141160050
namespace f4m_141160050 {
// Growable byte buffer that values are appended to.
struct WriteBuffer
{
    void* owner;        // 0x00
    uint8_t* data;      // 0x08
    uint32_t capacity;  // 0x10
    uint32_t size;      // 0x14

    void Write(uint8_t value);
};

void FUN_140d0a110(WriteBuffer* buffer, uint32_t newCapacity);

inline void WriteBuffer::Write(uint8_t value)
{
    uint32_t newSize = size + 1;
    if (newSize > capacity)
        FUN_140d0a110(this, newSize);
    data[size] = value;
    size = newSize;
}

struct SavedRecord
{
    void* vtable;    // 0x00
    uint8_t value;   // 0x08

    void FUN_141160050(WriteBuffer* buffer);
};

void FUN_140e8f060(SavedRecord* record, WriteBuffer* buffer);

// Writes the base record, then appends the one-byte value.
void SavedRecord::FUN_141160050(WriteBuffer* buffer)
{
    FUN_140e8f060(this, buffer);
    buffer->Write(value);
}
}   // namespace f4m_141160050

// @f4 0x1411600b0
namespace f4m_1411600b0 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
};

void FUN_140e8f110();
void FUN_140d06e20(unsigned __int64, void*, unsigned int, unsigned int);

void FUN_1411600b0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140e8f110();
	FUN_140d06e20(auiArg1, &apThis->k8, 1, 1);
}
}   // namespace f4m_1411600b0
