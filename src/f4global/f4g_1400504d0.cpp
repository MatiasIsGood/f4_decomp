#include "f4_common.h"

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate_1400504d0(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

void* operator new[](size_t size)
{
    return Allocate_1400504d0(size);
}

struct PointerArray_1400504d0
{
    char pad00[0x18];
    void** data;        // 0x18
    char pad20[8];
    uint8_t count;      // 0x28

    void FUN_1400504d0();
};

// Reallocates the pointer array and copies the old contents into it.
void PointerArray_1400504d0::FUN_1400504d0()
{
    if (count)
    {
        void** old = data;
        data = new void*[count];
        for (uint32_t i = 0; i < count; ++i)
            data[i] = old[i];
    }
}
