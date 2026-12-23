// src/f4staging/f4blk_142070000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14207b140
namespace f4m_14207b140 {
extern void FUN_1420c6790(uint64_t);
extern void FUN_1420cbb20(uint64_t, uint64_t, uint64_t);

void FUN_14207b140(int64_t argument1,uint64_t argument2)
{
  uint64_t *value1;

  if (argument2 != 0) {
    *(uint32_t *)(argument2 + 0x20) = *(int *)(argument2 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_1420cbb20((uint64_t)(argument1 + 0x40), (uint64_t)(argument1 + 0x40), (uint64_t)(*(int64_t *)(argument1 + 0x48) + 1));
  value1 = (uint64_t *)(*(int64_t *)(argument1 + 0x40) + (*(int64_t *)(argument1 + 0x48) + -1) * 8);
  if (value1 != (uint64_t *)0x0) {
    *value1 = argument2;
    if (argument2 == 0) goto finish;
    *(uint32_t *)(argument2 + 0x20) = *(int *)(argument2 + 0x20) + 1U & 0x8fbfffff;
  }
  if (((argument2 != 0) && ((argument2 & 1) == 0)) && ((*(uint32_t *)(argument2 + 0x20) & 0x3fffff) != 0)) {
    *(uint32_t *)(argument2 + 0x20) = *(uint32_t *)(argument2 + 0x20) - 1;
    FUN_1420c6790((uint64_t)(argument2));
  }
finish:
  *(int64_t *)(argument2 + 0x28) = argument1;
  return;
}
}   // namespace f4m_14207b140

// @f4 0x14207b360
namespace f4m_14207b360 {
void FUN_14207a0f0(void* pThis, const void* pName, const void* pNamespace, void** pValue);

void FUN_14207b360(void* pThis, const void* pName, const void* pNamespace, void* pValue)
{
    FUN_14207a0f0((char*)pThis + 0x30, pName, pNamespace, &pValue);
}
}   // namespace f4m_14207b360

// @f4 0x14207b380
namespace f4m_14207b380 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_14207a0f0(void*, void*, void*, void*);

void FUN_14207b380(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    void* tmp;
    Object2* value = apArg1->m30;
    tmp = apArg4;
    FUN_14207a0f0(&value->m30, apArg2, apArg3, &tmp);
}
}   // namespace f4m_14207b380
