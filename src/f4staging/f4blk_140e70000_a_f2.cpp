// src/f4staging/f4blk_140e70000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140e7a670
namespace f4m_140e7a670 {
// src: PC_PDB_2019 0x140e7a670 (declaration types; members are read and written at byte offsets)

void FUN_140e4ba80(uint8_t*, float);
void FUN_140e79ca0(uint8_t*, bool, uint8_t*);
void FUN_140e7d050(uint8_t*, uint8_t*, float);

void FUN_140e7a670(uint8_t* self, uint8_t* a1, float a2)
{
    float v0;
    uint64_t v1;
    float v2;
    uint64_t v3;
    uint64_t t0;
    float t1;
    uint64_t t2;
    uint64_t t3;
    float t4;
    uint64_t t5;
    if ((*(uint64_t*)(self + 0x8) != (uint64_t)0)) {
        if ((*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x8) + 0x488) > 0)) {
            if (((*(uint32_t*)(a1 + 0x130) & 0x1c000) == 0)) {
                if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x8) + 0x4b5) == (uint8_t)0x0)) {
                    *(float*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x8) + 0x454) = (*(float*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x8) + 0x454) - a2);
                    if (!(0.0f < *(float*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x8) + 0x454))) {
                        *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x8) + 0x454) = 0;
                        FUN_140e79ca0(self, false, a1);
                    }
                }
            }
        }
    }
    t0 = *(uint64_t*)(self + 0x8);
    if ((t0 != (uint64_t)0)) {
        t1 = *(float*)((uint8_t*)(uint8_t*)t0 + 0x458);
        if (!(t1 <= 0.0f)) {
            *(float*)((uint8_t*)(uint8_t*)t0 + 0x458) = (t1 - a2);
            t2 = *(uint64_t*)(self + 0x8);
            if (!(0.0f < *(float*)((uint8_t*)(uint8_t*)t2 + 0x458))) {
                *(uint32_t*)((uint8_t*)(uint8_t*)t2 + 0x458) = 0;
                *(uint32_t*)(a1 + 0x43c) = (*(uint32_t*)(a1 + 0x43c) & 0xffffbfffu);
            }
            v0 = (t1 - a2);
        } else {
            v0 = t1;
        }
        v1 = t2;
    } else {
        v1 = (uint64_t)0;
    }
    t3 = *(uint64_t*)(self + 0x8);
    if ((t3 != (uint64_t)0)) {
        t4 = *(float*)((uint8_t*)(uint8_t*)t3 + 0x45c);
        if (!(t4 <= 0.0f)) {
            *(float*)((uint8_t*)(uint8_t*)t3 + 0x45c) = (t4 - a2);
            t5 = *(uint64_t*)(self + 0x8);
            if (!(0.0f < *(float*)((uint8_t*)(uint8_t*)t5 + 0x45c))) {
                *(uint32_t*)((uint8_t*)(uint8_t*)t5 + 0x45c) = 0;
                *(uint32_t*)(a1 + 0x134) = (*(uint32_t*)(a1 + 0x134) & 0xfffffdffu);
            }
            v2 = (t4 - a2);
        } else {
            v2 = t4;
        }
        v3 = t5;
    } else {
        v3 = (uint64_t)0;
    }
    FUN_140e7d050(self, a1, a2);
    FUN_140e4ba80(self, a2);
}
}   // namespace f4m_140e7a670
