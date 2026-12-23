// src/f4staging/f4blk_142190000_4_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421944d0
namespace f4m_1421944d0 {
// src: PC_PDB_2019 0x1421944d0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142eaf310[];
extern uint8_t DAT_142ec3a60[];
uint8_t* FUN_1421abe60(uint8_t*, uint8_t*, uint64_t, uint32_t);
void FUN_1421abbe0(uint8_t*, uint8_t*, uint64_t);
void FUN_1421b5960(uint8_t*, uint32_t);
void FUN_1421b6120(uint8_t*);

uint8_t* FUN_1421944d0(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t l78[96];
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint8_t* r3;
    FUN_1421b5960(((uint8_t*)l78), *(uint32_t*)(a2 + 0x10));
    t0 = *(uint64_t*)(self + 0x80);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x10);
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x208);
    r3 = FUN_1421abe60((uint8_t*)t2, DAT_142ec3a60, (uint64_t)9, 0);
    *(uint64_t*)(a1) = (uint64_t)r3;
    *(uint32_t*)(r3 + 0x18) = (*(uint32_t*)(r3 + 0x18) + 1);
    *(uint32_t*)((uint8_t*)l78 + 0x30) = ((*(uint32_t*)((uint8_t*)l78 + 0x30) & 0xfffffff0u) | 0x10);
    ((void (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)l78) + 0x18))(((uint8_t*)l78));
    v0 = 0xffffffffffffffffull;
    do {
        v0 = (v0 + (uint64_t)1);
    } while ((*(uint8_t*)(((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)l78 + 0x28) + v0)) != (uint8_t)0x0));
    FUN_1421abbe0(a1, (uint8_t*)*(uint64_t*)((uint8_t*)l78 + 0x28), v0);
    *(uint64_t*)((uint8_t*)l78 + 0x18) = (uint64_t)DAT_142eaf310;
    FUN_1421b6120(((uint8_t*)l78));
    return a1;
}
}   // namespace f4m_1421944d0

// @f4 0x1421945a0
namespace f4m_1421945a0 {
// src: PC_PDB_2019 0x1421945a0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142eaf310[];
extern uint8_t DAT_142ec3a60[];
uint8_t* FUN_1421abe60(uint8_t*, uint8_t*, uint64_t, uint32_t);
void FUN_1421abbe0(uint8_t*, uint8_t*, uint64_t);
void FUN_1421b5960(uint8_t*, uint32_t);
void FUN_1421b6120(uint8_t*);

uint8_t* FUN_1421945a0(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t l78[96];
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint8_t* r3;
    FUN_1421b5960(((uint8_t*)l78), *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a2 + 0x10) + 0x48));
    t0 = *(uint64_t*)(self + 0x80);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x10);
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x208);
    r3 = FUN_1421abe60((uint8_t*)t2, DAT_142ec3a60, (uint64_t)9, 0);
    *(uint64_t*)(a1) = (uint64_t)r3;
    *(uint32_t*)(r3 + 0x18) = (*(uint32_t*)(r3 + 0x18) + 1);
    *(uint32_t*)((uint8_t*)l78 + 0x30) = ((*(uint32_t*)((uint8_t*)l78 + 0x30) & 0xfffffff0u) | 0x10);
    ((void (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)l78) + 0x18))(((uint8_t*)l78));
    v0 = 0xffffffffffffffffull;
    do {
        v0 = (v0 + (uint64_t)1);
    } while ((*(uint8_t*)(((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)l78 + 0x28) + v0)) != (uint8_t)0x0));
    FUN_1421abbe0(a1, (uint8_t*)*(uint64_t*)((uint8_t*)l78 + 0x28), v0);
    *(uint64_t*)((uint8_t*)l78 + 0x18) = (uint64_t)DAT_142eaf310;
    FUN_1421b6120(((uint8_t*)l78));
    return a1;
}
}   // namespace f4m_1421945a0
