// src/f4staging/f4blk_142130000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142132e80
namespace f4m_142132e80 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_142136430(void*, const char*);

void FUN_142132e80(Object* apArg1)
{
    FUN_142136430(&apArg1->m20, "Deprecated tag 1004 - DefineGradientMapLoader encountered, ignored");
}
}   // namespace f4m_142132e80
