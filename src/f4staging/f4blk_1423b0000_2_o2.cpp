// src/f4staging/f4blk_1423b0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423b2030
namespace f4m_1423b2030 {
void FUN_1420c6790(void);

uint64_t* FUN_1423b2030(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_1423b2030

// @f4 0x1423b20c0
namespace f4m_1423b20c0 {
struct Object;

struct Object
{
	char pad00[0x22];
	unsigned short u22;
};

unsigned __int64 FUN_14226ed80();

void FUN_1423b20c0(Object* apThis)
{
	unsigned __int64 r0 = FUN_14226ed80();
	unsigned __int64 v0 = r0;
	apThis->u22 = apThis->u22 | 0x40;
}
}   // namespace f4m_1423b20c0
