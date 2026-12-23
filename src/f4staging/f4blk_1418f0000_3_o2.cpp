// src/f4staging/f4blk_1418f0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1418f3330
namespace f4m_1418f3330 {
typedef void (*Callback6V)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
typedef void (*Callback9V)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_1418f3330(int64_t argument1,int64_t argument2,uint64_t *argument3,uint64_t *argument4, int64_t argument5,int argument6,uint64_t argument7,uint64_t argument8)
{
  int64_t *value1;
  int64_t value2;
  int64_t value3;

  value1 = *(int64_t **)(*(int64_t *)(argument1 + 0x30) + 0x568);
  ((Callback6V)(*(uint64_t *)(*value1 + 0x58)))((uint64_t)(value1), (uint64_t)(argument8), (uint64_t)(argument3[2]), (uint64_t)(*argument3), (uint64_t)(argument4[2]), (uint64_t)(*argument4));
  value3 = 0;
  do {
    value2 = *value1;
    argument4[4] = *(uint64_t *)(argument5 + 0x98);
    ((Callback9V)(*(uint64_t *)(value2 + 0x68)))((uint64_t)(value1), (uint64_t)(argument8), (uint64_t)(0), (uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 0x18)), (uint64_t)(argument7), (uint64_t)(argument5), (uint64_t)(argument3), (uint64_t)(argument4));
    value3 = value3 + 1;
    argument5 = argument5 + 0x100;
  } while (value3 < argument6);
  return;
}
}   // namespace f4m_1418f3330

// @f4 0x1418f3480
namespace f4m_1418f3480 {
struct PointerHolder_1418f3480 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* pointer;
};

void FUN_14175e950(PointerHolder_1418f3480* holder);

void FUN_1418f3480(PointerHolder_1418f3480* holder)
{
    if (holder->pointer != 0) {
        FUN_14175e950(holder);
        holder->pointer = 0;
    } else {
        holder->pointer = 0;
    }
}
}   // namespace f4m_1418f3480

// @f4 0x1418f34c0
namespace f4m_1418f34c0 {
struct PointerHolder_1418f3480;

struct PointerHolder_1418f34c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* pointer;
};
void FUN_14175e950(PointerHolder_1418f3480*);

void FUN_1418f34c0(PointerHolder_1418f34c0* holder)
{
    if (holder->pointer != 0) {
        FUN_14175e950((PointerHolder_1418f3480*)holder);
        holder->pointer = 0;
    } else {
        holder->pointer = 0;
    }
}
}   // namespace f4m_1418f34c0

// @f4 0x1418f3d10
namespace f4m_1418f3d10 {
// src: PC_PDB_2019 0x1418f3d10 (declaration types; members are read and written at byte offsets)

uint8_t* FUN_14175e7b0(uint8_t*);

void FUN_1418f3d10(uint64_t a0, uint64_t a1, uint8_t* a2)
{
    uint8_t* v0;
    uint8_t t0;
    uint8_t t1;
    uint8_t* r2;
    uint32_t t3;
    t0 = *(uint8_t*)((uint8_t*)(uint8_t*)a0 + 0x3e);
    t1 = *(uint8_t*)((uint8_t*)(uint8_t*)a1 + 0x3e);
    if (((int32_t)((uint32_t)*(int32_t*)(a2 + 0x10) + 0xc) <= 0xfe0)) {
        v0 = (uint8_t*)((*(uint64_t*)(a2 + 0x8) + (uint64_t)0x20) + (uint64_t)(int64_t)*(int32_t*)(a2 + 0x10));
    } else {
        r2 = FUN_14175e7b0(a2);
        v0 = r2;
    }
    t3 = *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x2c);
    *(uint32_t*)(a2 + 0x10) = (*(uint32_t*)(a2 + 0x10) + 0xc);
    *(uint32_t*)(a2 + 0x14) = (*(uint32_t*)(a2 + 0x14) + 1);
    *(uint8_t*)(v0 + 0x8) = (uint8_t)t0;
    *(uint8_t*)(v0 + 0x9) = (uint8_t)t1;
    ((uint32_t*)(v0))[0] = t3;
    *(uint32_t*)(v0 + 0x4) = *(uint32_t*)((uint8_t*)(uint8_t*)a1 + 0x2c);
}
}   // namespace f4m_1418f3d10
