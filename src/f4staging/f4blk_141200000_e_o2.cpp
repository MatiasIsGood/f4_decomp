// src/f4staging/f4blk_141200000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14120e0d0
namespace f4m_14120e0d0 {
extern "C" void FUN_141208600(void* dest, void* src);

extern "C" void* FUN_14120e0d0(void* dest, void* src)
{
    uint64_t* d = reinterpret_cast<uint64_t*>(dest);
    uint64_t* s = reinterpret_cast<uint64_t*>(src);
    d[0] = s[0];
    uint64_t ref = s[0];
    if (ref != 0) {
        _InterlockedIncrement(reinterpret_cast<long*>(ref + 8));
    }
    FUN_141208600(reinterpret_cast<uint8_t*>(dest) + 8, reinterpret_cast<uint8_t*>(src) + 8);
    return dest;
}
}   // namespace f4m_14120e0d0

// @f4 0x14120e110
namespace f4m_14120e110 {
void FUN_1412086f0(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_14120e110(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>(arg0) = value1;
    char* value2 = *reinterpret_cast<char**>((arg1 + 0x8));
    *reinterpret_cast<char**>(((arg0 + 0x38) - 0x30)) = value2;
    uint16_t value3 = *reinterpret_cast<uint16_t*>((arg1 + 0x10));
    *reinterpret_cast<uint16_t*>(((arg0 + 0x38) - 0x28)) = value3;
    uint32_t value4 = *reinterpret_cast<uint32_t*>(((arg1 + 0x38) - 0x20));
    *reinterpret_cast<uint32_t*>(((arg0 + 0x38) - 0x20)) = value4;
    uint32_t value5 = *reinterpret_cast<uint32_t*>(((arg1 + 0x38) - 0x1C));
    *reinterpret_cast<uint32_t*>(((arg0 + 0x38) - 0x1C)) = value5;
    uint32_t value6 = *reinterpret_cast<uint32_t*>(((arg1 + 0x38) - 0x18));
    *reinterpret_cast<uint32_t*>(((arg0 + 0x38) - 0x18)) = value6;
    uint32_t value7 = *reinterpret_cast<uint32_t*>(((arg1 + 0x38) - 0x10));
    *reinterpret_cast<uint32_t*>(((arg0 + 0x38) - 0x10)) = value7;
    uint32_t value8 = *reinterpret_cast<uint32_t*>(((arg1 + 0x38) - 0xC));
    *reinterpret_cast<uint32_t*>(((arg0 + 0x38) - 0xC)) = value8;
    uint32_t value9 = *reinterpret_cast<uint32_t*>(((arg1 + 0x38) - 0x8));
    *reinterpret_cast<uint32_t*>(((arg0 + 0x38) - 0x8)) = value9;
    uint32_t value10 = *reinterpret_cast<uint32_t*>(((arg1 + 0x38) - 0x4));
    *reinterpret_cast<uint32_t*>(((arg0 + 0x38) - 0x4)) = value10;
    FUN_1412086f0((arg0 + 0x38), (arg1 + 0x38));
    uint32_t value12 = *reinterpret_cast<uint32_t*>((arg1 + 0x50));
    *reinterpret_cast<uint32_t*>((arg0 + 0x50)) = value12;
    uint32_t value13 = *reinterpret_cast<uint32_t*>((arg1 + 0x54));
    *reinterpret_cast<uint32_t*>((arg0 + 0x54)) = value13;
    char* value14 = *reinterpret_cast<char**>((arg1 + 0x58));
    *reinterpret_cast<char**>((arg0 + 0x58)) = value14;
    char* value15 = *reinterpret_cast<char**>((arg1 + 0x58));
    if (value15 != 0) {
        long value16 = _InterlockedIncrement(reinterpret_cast<long*>(value15));
    }
    uint32_t value17 = *reinterpret_cast<uint32_t*>((arg1 + 0x60));
    *reinterpret_cast<uint32_t*>((arg0 + 0x60)) = value17;
    return arg0;
}
}   // namespace f4m_14120e110

// @f4 0x14120e1b0
namespace f4m_14120e1b0 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_14120e1b0 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_14120e1b0() throw() {}
};

struct Handle_14120e1b0 { int64_t value; Handle_14120e1b0() : value(-1) {} };
class Record_14120e1b0
{
public:
    Record_14120e1b0();

    void* first;                    // 0x00
    char pad08[0x28 - 0x08];
    void* second;                   // 0x28
    void* third;                    // 0x30
    BSTArray_14120e1b0<void*> items; // 0x38
    Handle_14120e1b0 cursor;        // 0x50
    void* tail;                     // 0x58
    uint32_t count;                 // 0x60
};

Record_14120e1b0::Record_14120e1b0()
    : first(0), second(0), third(0), tail(0), count(0)
{
}
}   // namespace f4m_14120e1b0
