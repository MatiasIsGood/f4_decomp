// src/f4staging/f4blk_141970000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141970d20
namespace f4m_141970d20 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    int m14; // +0x14
};

void FUN_141970e20(void*, void*, int, int, unsigned char, void*, unsigned char);
void FUN_141973130(void*, void*, int, int);

void* FUN_141970d20(void* apArg1, void* apArg2, Object* apArg3, unsigned char apArg4)
{
    unsigned char tmp[32];
    int value2 = apArg3->m10;
    int value = apArg3->m14;
    FUN_141973130(apArg1, tmp, apArg3->m10, apArg3->m14);
    FUN_141970e20(apArg1, apArg2, value2, value, apArg4, tmp, 0);
    return apArg2;
}
}   // namespace f4m_141970d20

// @f4 0x141970da0
namespace f4m_141970da0 {
// The scratch block the first helper fills.  src: reasoned name
struct TempBlock
{
    uint8_t m_auField[0x20];
};

extern "C" void FUN_141973130(void* self, TempBlock* pTemp);
extern "C" void FUN_141970e20(void* self, void* pArg2, uint32_t uiArg3, uint32_t uiArg4,
                              uint8_t ucArg5, TempBlock* pTemp, uint8_t ucArg7);

// Prepares the scratch block and forwards the request.  src: reasoned name
void* FUN_141970da0(void* self, void* pArg2, uint32_t uiArg3, uint32_t uiArg4, uint8_t ucArg5)
{
    TempBlock temp;
    FUN_141973130(self, &temp);
    FUN_141970e20(self, pArg2, uiArg3, uiArg4, ucArg5, &temp, 0);

    return pArg2;
}
}   // namespace f4m_141970da0
