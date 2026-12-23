// src/f4staging/f4blk_140be0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140be17c0
namespace f4m_140be17c0 {
struct Element_140be17c0
{
    uint8_t data[0x38];
};

struct Iterator_140be17c0
{
    Iterator_140be17c0(Element_140be17c0* p) : ptr(p) {}
    ~Iterator_140be17c0() {}
    bool operator!=(const Iterator_140be17c0& other) const { return ptr != other.ptr; }

    Element_140be17c0* ptr;
};

extern void* DAT_1458e2a30;
void FUN_140fe3f00(void* object) throw();

// Small array with inline storage (flag bit 31 of the first word), 0x38-byte elements.
struct ElementArray_140be17c0
{
    Element_140be17c0* data()
    {
        if (capacityAndFlags & 0x80000000)
            return storage.local;
        return storage.heap;
    }
    Iterator_140be17c0 begin() { return Iterator_140be17c0(size == 0 ? 0 : data()); }
    Iterator_140be17c0 end() { return Iterator_140be17c0(size == 0 ? 0 : data() + size); }

    int FUN_140be17c0();

    uint32_t capacityAndFlags;
    uint32_t pad04;
    union
    {
        Element_140be17c0* heap;
        Element_140be17c0 local[3];
    } storage;                          // 0x08
    uint32_t size;                      // 0xB0
};

int ElementArray_140be17c0::FUN_140be17c0()
{
    Iterator_140be17c0 it = begin();
    Iterator_140be17c0 last = end();
    for (; it != last; ++it.ptr)
        FUN_140fe3f00(DAT_1458e2a30);
    return 1;
}
}   // namespace f4m_140be17c0
