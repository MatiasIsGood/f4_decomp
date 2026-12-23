// src/f4staging/f4blk_142140000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14214e690
namespace f4m_14214e690 {
struct RefCounted_14214e690 {
    virtual void unk00();
    virtual void unk08(int mode);
    virtual void unk10() = 0;
};

struct Child_14214e690 {
    uint8_t unk00[0x20];
    RefCounted_14214e690* first;   
    RefCounted_14214e690* second;  
};

struct Holder_14214e690 {
    uint8_t unk00[0x20];
    Child_14214e690* child;        
};

struct Object_14214e690 {
    uint8_t unk00[0x10];
    uint32_t flags;                
    uint8_t unk14[0x04];
    RefCounted_14214e690* listHead; 
    uint8_t unk20[0x258];
    Holder_14214e690** holders;    
    uint64_t holderCount;          
};

void FUN_14214e690(Object_14214e690* object)
{
    if (object->flags & 0x2000)
        return;

    if (object->holderCount > 0) {
        Holder_14214e690* holder = object->holders[0];
        if (holder != 0) {
            Child_14214e690* child = holder->child;
            if (child != 0) {
                if (child->first != 0) {
                    child->first->unk10();
                    child->first = 0;
                }
                if (child->second != 0) {
                    child->second->unk10();
                    child->second = 0;
                }
            }
        }
    }

    RefCounted_14214e690* node = *(RefCounted_14214e690**)((uint8_t*)object + 0x20);
    RefCounted_14214e690** self = &object->listHead;
    while (node != (self ? (RefCounted_14214e690*)((uint8_t*)self - 8) : 0)) {
        RefCounted_14214e690* next = *(RefCounted_14214e690**)((uint8_t*)node + 0x10);
        node->unk08(2);
        node = next;
    }

    object->flags |= 0x2000;
}
}   // namespace f4m_14214e690

// @f4 0x14214e750
namespace f4m_14214e750 {
extern void FUN_142146240(uint64_t, uint64_t);
extern void FUN_14214f600(uint64_t, uint64_t, uint64_t);

void FUN_14214e750(int64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  FUN_14214f600((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + -0x20 + argument1[1] * 0x20;
  if (value1 != 0) {
    FUN_142146240((uint64_t)(value1), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_14214e750

// @f4 0x14214e7a0
namespace f4m_14214e7a0 {
extern void FUN_142147000(uint64_t, uint64_t);
extern void FUN_14214f6e0(uint64_t, uint64_t, uint64_t);

void FUN_14214e7a0(int64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  FUN_14214f6e0((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + -0x310 + argument1[1] * 0x310;
  if (value1 != 0) {
    FUN_142147000((uint64_t)(value1), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_14214e7a0

// @f4 0x14214e7f0
namespace f4m_14214e7f0 {
extern void FUN_142146240(uint64_t, uint64_t);
extern void FUN_14214f600(uint64_t, uint64_t, uint64_t);

void FUN_14214e7f0(int64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  FUN_14214f600((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + -0x20 + argument1[1] * 0x20;
  if (value1 != 0) {
    FUN_142146240((uint64_t)(value1), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_14214e7f0

// @f4 0x14214e840
namespace f4m_14214e840 {
extern void FUN_142147000(uint64_t, uint64_t);
extern void FUN_14214f6e0(uint64_t, uint64_t, uint64_t);

void FUN_14214e840(int64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  FUN_14214f6e0((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + -0x310 + argument1[1] * 0x310;
  if (value1 != 0) {
    FUN_142147000((uint64_t)(value1), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_14214e840
