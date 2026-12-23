// src/f4staging/f4blk_142150000_b_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14215b210
namespace f4m_14215b210 {
// src: PC_PDB_2019 0x14215b210 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d38004[];
extern uint8_t DAT_142eaf310[];
extern uint8_t DAT_142eafbf0[];
extern uint8_t DAT_142ec3a48[];
uint8_t* FUN_1421abe60(uint8_t*, uint8_t*, uint64_t, uint32_t);
uint8_t* FUN_1421b5960(uint8_t*, uint32_t);
void FUN_1420810c0(uint8_t*, uint8_t*);
void FUN_1421abbe0(uint8_t*, uint8_t*, uint64_t);
void FUN_1421aca00(uint8_t*);
void FUN_1421b6120(uint8_t*);

void FUN_14215b210(uint8_t* a0, uint8_t* a1, uint8_t* a2, uint8_t* a3, uint32_t a4, uint8_t* a5)
{
    uint64_t l88;
    uint8_t l78[96];
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    uint8_t* r2;
    uint32_t t3;
    uint64_t t4;
    uint64_t t5;
    uint64_t t6;
    uint8_t* r7;
    uint32_t t8;
    uint64_t t9;
    uint64_t t10;
    uint64_t t11;
    uint8_t* r12;
    uint32_t t13;
    uint64_t t14;
    if (((*(uint32_t*)(a2) & 0x1f) != 0xe)) {
        if (((*(uint32_t*)(a2) & 0x1f) == 5)) {
            FUN_1421b5960(((uint8_t*)l78), *(uint32_t*)(a2 + 0x10));
            t0 = *(uint64_t*)(a1 + 0x10);
            t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x208);
            r2 = FUN_1421abe60((uint8_t*)t1, DAT_142ec3a48, (uint64_t)0x11, 0);
            l88 = (uint64_t)r2;
            *(uint32_t*)(r2 + 0x18) = (*(uint32_t*)(r2 + 0x18) + 1);
            *(uint32_t*)((uint8_t*)l78 + 0x30) = ((*(uint32_t*)((uint8_t*)l78 + 0x30) & 0xfffffff0u) | 0x10);
            ((void (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)l78) + 0x18))(((uint8_t*)l78));
            v0 = 0xffffffffffffffffull;
            do {
                v0 = (v0 + (uint64_t)1);
            } while ((*(uint8_t*)(((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)l78 + 0x28) + v0)) != (uint8_t)0x0));
            FUN_1421abbe0((uint8_t*)&l88, (uint8_t*)*(uint64_t*)((uint8_t*)l78 + 0x28), v0);
            FUN_1421abbe0((uint8_t*)&l88, DAT_142d38004, (uint64_t)1);
            FUN_1420810c0(a3, (uint8_t*)&l88);
            t3 = *(uint32_t*)((uint8_t*)(uint8_t*)l88 + 0x18);
            t4 = l88;
            *(uint32_t*)((uint8_t*)(uint8_t*)t4 + 0x18) = (t3 - 1);
            if (((t3 - 1) == 0)) {
                FUN_1421aca00((uint8_t*)t4);
            }
            *(uint64_t*)((uint8_t*)l78 + 0x18) = (uint64_t)DAT_142eaf310;
            FUN_1421b6120(((uint8_t*)l78));
        } else {
            t5 = *(uint64_t*)(a1 + 0x10);
            t6 = *(uint64_t*)((uint8_t*)(uint8_t*)t5 + 0x208);
            r7 = FUN_1421abe60((uint8_t*)t6, DAT_142eafbf0, (uint64_t)0x16, 0);
            l88 = (uint64_t)r7;
            *(uint32_t*)(r7 + 0x18) = (*(uint32_t*)(r7 + 0x18) + 1);
            FUN_1420810c0(a3, (uint8_t*)&l88);
            t8 = *(uint32_t*)((uint8_t*)(uint8_t*)l88 + 0x18);
            t9 = l88;
            *(uint32_t*)((uint8_t*)(uint8_t*)t9 + 0x18) = (t8 - 1);
            if (((t8 - 1) == 0)) {
                FUN_1421aca00((uint8_t*)t9);
            }
        }
    } else {
        t10 = *(uint64_t*)(a1 + 0x10);
        t11 = *(uint64_t*)((uint8_t*)(uint8_t*)t10 + 0x208);
        r12 = FUN_1421abe60((uint8_t*)t11, DAT_142eafbf0, (uint64_t)0x16, 0);
        l88 = (uint64_t)r12;
        *(uint32_t*)(r12 + 0x18) = (*(uint32_t*)(r12 + 0x18) + 1);
        FUN_1420810c0(a3, (uint8_t*)&l88);
        t13 = *(uint32_t*)((uint8_t*)(uint8_t*)l88 + 0x18);
        t14 = l88;
        *(uint32_t*)((uint8_t*)(uint8_t*)t14 + 0x18) = (t13 - 1);
        if (((t13 - 1) == 0)) {
            FUN_1421aca00((uint8_t*)t14);
        }
    }
}
}   // namespace f4m_14215b210
