// src/f4staging/f4blk_1402f0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1402ffcc0
namespace f4m_1402ffcc0 {
// src: PC_PDB_2019 0x1402ffcc0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142c4a948[];
uint32_t FUN_141b10d80(uint8_t*, uint8_t*, uint32_t, uint32_t);
void FUN_141d80640(uint64_t, uint8_t*);

uint32_t FUN_1402ffcc0(uint64_t a0, uint64_t a1)
{
    uint64_t l18[2];
    uint32_t h10;
    uint64_t t0;
    uint32_t t1;
    uint32_t r2;
    if ((a1 != (uint64_t)0)) {
        FUN_141d80640(a1, (uint8_t*)&h10);
        if (((h10 & 0x7f) == *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0)))) {
            t0 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x8);
            t1 = *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x8);
            *(uint64_t*)((uint8_t*)l18) = (uint64_t)DAT_142c4a948;
            *(uint64_t*)((uint8_t*)l18 + 0x8) = t0;
            r2 = FUN_141b10d80((uint8_t*)(t0 + (uint64_t)0x10), ((uint8_t*)l18), t1, 8);
            if ((r2 != 0xffffffffu)) {
                if (((*(uint64_t*)((uint8_t*)(uint8_t*)t0) + ((uint64_t)r2 * (uint64_t)8)) != (uint64_t)0)) {
                    *(uint64_t*)((uint8_t*)(uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)t0) + ((uint64_t)r2 * (uint64_t)8))) = a1;
                    return 1;
                } else {
                    return 1;
                }
            } else {
                return 1;
            }
        } else {
            return 1;
        }
    } else {
        return 1;
    }
}
}   // namespace f4m_1402ffcc0
