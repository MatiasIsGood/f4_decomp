// src/f4staging/f4blk_142090000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142097490
namespace f4m_142097490 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
    uint8_t pad50[0x328];
    int m378; // +0x378
};

struct Object2
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

void FUN_142093ff0(void*, int);

void FUN_142097490(Object* apArg1)
{
    if (apArg1->m378 != 0)
    {
        FUN_142093ff0(apArg1->m48, apArg1->m378);
        if (apArg1->m48->ma8 != 0)
        {
            apArg1->m48->ma8 = 0;
        }
        apArg1->m378 = 0;
    }
}
}   // namespace f4m_142097490

// @f4 0x142097560
namespace f4m_142097560 {
// Empty stub: returns immediately without touching any state.
void FUN_142097560() {
}
}   // namespace f4m_142097560

// @f4 0x142097570
namespace f4m_142097570 {
// Empty stub: returns immediately without touching any state.
void FUN_142097570() {
}
}   // namespace f4m_142097570

// @f4 0x142097580
namespace f4m_142097580 {
// Empty stub: returns immediately without touching any state.
void FUN_142097580() {
}
}   // namespace f4m_142097580

// @f4 0x142097ab0
namespace f4m_142097ab0 {
// Empty stub: returns immediately without touching any state.
void FUN_142097ab0() {
}
}   // namespace f4m_142097ab0

// @f4 0x142097ac0
namespace f4m_142097ac0 {
extern void FUN_142203f40(uint64_t);
extern uint64_t FUN_142204880(uint64_t);

void FUN_142097ac0(int64_t argument1)
{
  uint16_t *value1;
  char value2;

  *(uint8_t *)(argument1 + 0x68) = *(uint8_t *)(argument1 + 0x68) | 2;
  value2 = (char)FUN_142204880((uint64_t)(*(uint64_t *)(argument1 + 0x18)));
  if (value2 != '\0') {
    FUN_142203f40((uint64_t)(*(uint64_t *)(argument1 + 0x18)));
  }
  value1 = (uint16_t *)(*(int64_t *)(argument1 + 0x18) + 0x6a);
  *value1 = *value1 & 0xffdf;
  return;
}
}   // namespace f4m_142097ac0

// @f4 0x142097b10
namespace f4m_142097b10 {
// Empty stub: returns immediately without touching any state.
void FUN_142097b10() {
}
}   // namespace f4m_142097b10

// @f4 0x142097ed0
namespace f4m_142097ed0 {
// Empty stub: returns immediately without touching any state.
void FUN_142097ed0() {
}
}   // namespace f4m_142097ed0

// @f4 0x142097ee0
namespace f4m_142097ee0 {
// Empty stub: returns immediately without touching any state.
void FUN_142097ee0() {
}
}   // namespace f4m_142097ee0

// @f4 0x142097fe0
namespace f4m_142097fe0 {
struct Handler_142097fe0
{
    virtual void unk00();
    virtual void unk08();
    virtual void *unk10();
};

struct Result_142097fe0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8(int value);
};

struct Object_142097fe0
{
    uint8_t unk00[0x6d];
    uint8_t handlerIndex;
};

void FUN_142097fe0(Object_142097fe0 *object, int value)
{
    uint8_t index = object->handlerIndex;
    if (index)
    {
        Handler_142097fe0 *handler = (Handler_142097fe0 *)((uint32_t *)object + (uint32_t)index);
        Result_142097fe0 *result = (Result_142097fe0 *)handler->unk10();
        result->unkd8(value);
    }
}
}   // namespace f4m_142097fe0
