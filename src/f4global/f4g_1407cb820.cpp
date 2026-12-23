#include "f4_common.h"

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, uint32_t);
void* FUN_141b0efd0(void*, size_t, uint32_t, uint32_t);

inline void* operator new[](size_t n)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, n, 0, 0);
}

void FUN_1407cb820(void** a1, unsigned int count)
{
    void* old = *a1;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, old, 0);
    *a1 = 0;
    *a1 = new int[count];
}
