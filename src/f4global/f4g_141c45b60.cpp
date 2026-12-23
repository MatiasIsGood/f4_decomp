#include "f4_common.h"

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* allocator, int* state);
void* FUN_141b0efd0(void* allocator, size_t size, uint32_t alignment, bool flag);

inline void* operator new[](size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

inline void operator delete[](void*)
{
}

struct Slot
{
    uint64_t value;
    Slot() : value(0) {}
    ~Slot() {}
};

// Allocates and zero-initialises an array of slots.
Slot* FUN_141c45b60(uint32_t count)
{
    return new Slot[count];
}
