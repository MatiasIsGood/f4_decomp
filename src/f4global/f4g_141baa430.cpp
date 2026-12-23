#include "f4_common.h"

extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern char DAT_145c0a080;

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* operator new[](size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

class PositionDataBase_FUN_141b96610
{
public:
    PositionDataBase_FUN_141b96610(void* arg) throw();
    virtual void v0();
    char pad[0x10];
};

// src: RTTI (class name)
class BSPositionData : public PositionDataBase_FUN_141b96610
{
public:
    BSPositionData(uint32_t countA, uint32_t countB);
    virtual void v0();

    uint16_t* dataA;        // 0x18
    uint16_t* dataB;        // 0x20
    uint32_t countA;        // 0x28
    uint32_t countB;        // 0x2c
    uint32_t flags;         // 0x30
};

BSPositionData::BSPositionData(uint32_t a, uint32_t b)
    : PositionDataBase_FUN_141b96610(&DAT_145c0a080)
{
    countA = a;
    countB = b;
    flags = 1;
    dataA = a ? new uint16_t[a] : 0;
    dataB = b ? new uint16_t[b] : 0;
}
