// src/f4staging/f4blk_141c50000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x141c53260
namespace f4m_141c53260 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void FUN_141b0f450(void* mm, uint32_t* flag);
}

struct Elem_141c53260 {
    void* operator new[](size_t bytes)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return ((MemoryManager*)DAT_1438cc980)->Allocate(bytes, 0, false);
    }

    void operator delete[](void*) {}

    uint32_t value;
    uint32_t pad[18];

    Elem_141c53260() : value(0xbf800000U) {}
    ~Elem_141c53260() {}
};

// Allocates an array of 76-byte elements initialized to -1.0f using MemoryManager.
// src: reasoned name
Elem_141c53260* AllocFloatElemArray_141c53260(uint32_t count)
{
    return new Elem_141c53260[count];
}
}   // namespace f4m_141c53260
