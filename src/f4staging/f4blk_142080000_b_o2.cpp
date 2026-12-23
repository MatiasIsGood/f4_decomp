// src/f4staging/f4blk_142080000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14208b010
namespace f4m_14208b010 {
extern uint64_t FUN_1421abf60(uint64_t, uint64_t);

int64_t * FUN_14208b010(int64_t argument1,int64_t *argument2,uint64_t argument3)
{
  int64_t value1;

  value1 = FUN_1421abf60((uint64_t)(*(uint64_t *)(argument1 + 0x208)), (uint64_t)(argument3));
  *argument2 = value1;
  *(int *)(value1 + 0x18) = *(int *)(value1 + 0x18) + 1;
  return argument2;
}
}   // namespace f4m_14208b010

// @f4 0x14208b040
namespace f4m_14208b040 {
extern uint64_t FUN_1421ac390(uint64_t, uint64_t, uint64_t);

int64_t * FUN_14208b040(int64_t argument1,int64_t *argument2,uint64_t argument3,uint64_t argument4)
{
  int64_t value1;

  value1 = FUN_1421ac390((uint64_t)(*(uint64_t *)(argument1 + 0x208)), (uint64_t)(argument3), (uint64_t)(argument4));
  *argument2 = value1;
  *(int *)(value1 + 0x18) = *(int *)(value1 + 0x18) + 1;
  return argument2;
}
}   // namespace f4m_14208b040

// @f4 0x14208b070
namespace f4m_14208b070 {
extern uint64_t FUN_1421ac4c0(uint64_t, uint64_t, uint64_t);

int64_t * FUN_14208b070(int64_t argument1,int64_t *argument2,uint64_t argument3,uint64_t argument4)
{
  int64_t value1;

  value1 = FUN_1421ac4c0((uint64_t)(*(uint64_t *)(argument1 + 0x208)), (uint64_t)(argument3), (uint64_t)(argument4));
  *argument2 = value1;
  *(int *)(value1 + 0x18) = *(int *)(value1 + 0x18) + 1;
  return argument2;
}
}   // namespace f4m_14208b070

// @f4 0x14208b0a0
namespace f4m_14208b0a0 {
extern uint64_t FUN_1421ac390(uint64_t, uint64_t, uint64_t);

int64_t * FUN_14208b0a0(uint64_t argument1,int64_t *argument2,uint64_t *argument3)
{
  int64_t value1;

  value1 = FUN_1421ac390((uint64_t)(argument1), (uint64_t)((int64_t)(*argument3 & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*argument3 & 0xfffffffffffffffc) & 0x7fffffffffffffff));
  *argument2 = value1;
  *(int *)(value1 + 0x18) = *(int *)(value1 + 0x18) + 1;
  return argument2;
}
}   // namespace f4m_14208b0a0

// @f4 0x14208b0e0
namespace f4m_14208b0e0 {
extern uint64_t FUN_1421abf60(uint64_t, uint64_t);

int64_t * FUN_14208b0e0(uint64_t argument1,int64_t *argument2,uint64_t argument3)
{
  int64_t value1;

  value1 = FUN_1421abf60((uint64_t)(argument1), (uint64_t)(argument3));
  *argument2 = value1;
  *(int *)(value1 + 0x18) = *(int *)(value1 + 0x18) + 1;
  return argument2;
}
}   // namespace f4m_14208b0e0

// @f4 0x14208b100
namespace f4m_14208b100 {
extern uint64_t FUN_1421ac390(uint64_t, uint64_t, uint64_t);

int64_t * FUN_14208b100(uint64_t argument1,int64_t *argument2,uint64_t argument3,uint64_t argument4)
{
  int64_t value1;

  value1 = FUN_1421ac390((uint64_t)(argument1), (uint64_t)(argument3), (uint64_t)(argument4));
  *argument2 = value1;
  *(int *)(value1 + 0x18) = *(int *)(value1 + 0x18) + 1;
  return argument2;
}
}   // namespace f4m_14208b100

// @f4 0x14208b130
namespace f4m_14208b130 {
extern uint64_t FUN_1421ac4c0(uint64_t, uint64_t, uint64_t);

int64_t * FUN_14208b130(uint64_t argument1,int64_t *argument2,uint64_t argument3,uint64_t argument4)
{
  int64_t value1;

  value1 = FUN_1421ac4c0((uint64_t)(argument1), (uint64_t)(argument3), (uint64_t)(argument4));
  *argument2 = value1;
  *(int *)(value1 + 0x18) = *(int *)(value1 + 0x18) + 1;
  return argument2;
}
}   // namespace f4m_14208b130

// @f4 0x14208b320
namespace f4m_14208b320 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
};


void FUN_14208b320(Object* apArg1)
{
    apArg1->m28->vf11();
}
}   // namespace f4m_14208b320

// @f4 0x14208b500
namespace f4m_14208b500 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_14208b500()
{
    return false;
}
}   // namespace f4m_14208b500

// @f4 0x14208b510
namespace f4m_14208b510 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_14208b510()
{
    return false;
}
}   // namespace f4m_14208b510

// @f4 0x14208b520
namespace f4m_14208b520 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
};


void FUN_14208b520(Object* apArg1)
{
    apArg1->m28->vf8();
}
}   // namespace f4m_14208b520

// @f4 0x14208b530
namespace f4m_14208b530 {
// src: PC_PDB_2019 0x14208b530
//
// Drops one reference and returns the remaining count.

struct RefCountBaseGC {
    unsigned char pad_0000[0x20];
    volatile unsigned int m_uiRefCount;   // +0x20
};

unsigned int FUN_14208b530(RefCountBaseGC* apThis)
{
    --apThis->m_uiRefCount;
    return apThis->m_uiRefCount & 0x3FFFFF;
}
}   // namespace f4m_14208b530

// @f4 0x14208b540
namespace f4m_14208b540 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 {

struct AvmInteractiveObj
{
    uint8_t unknown000[0x40];
    uint8_t mouseOverCnt;
};

}}}

unsigned int FUN_14208b540(Scaleform::GFx::AS3::AvmInteractiveObj* object)
{
    uint8_t count = object->mouseOverCnt;
    if (count != 0)
    {
        unsigned int next = --count;
        object->mouseOverCnt = next;
        return next;
    }
    return 0xffffffff;
}
}   // namespace f4m_14208b540

// @f4 0x14208b560
namespace f4m_14208b560 {
namespace Scaleform
{
namespace GFx
{

class InteractiveObject
{
public:
    unsigned int DecrementRollOverCnt();
};

// src: PC_PDB_2019 0x14208b560
unsigned int InteractiveObject::DecrementRollOverCnt()
{
    unsigned char& count = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 0xc0);
    if (count)
    {
        --count;
        return count;
    }
    return 0xFFFFFFFFu;
}

}
}
}   // namespace f4m_14208b560

// @f4 0x14208b990
namespace f4m_14208b990 {
struct SubObject_14208b990
{
    char unk00[0x70];               
    uint8_t flags;                  
};

struct Object_14208b990
{
    void* unk00;                    
    void* unk08;                    
    void* unk10;                    
    void* unk18;                    
    void* unk20;                    
    SubObject_14208b990* subObject; 
};

void FUN_14208b580(Object_14208b990* object, uint8_t* out, void* context, uint8_t flag);

uint8_t* FUN_14208b990(Object_14208b990* object, uint8_t* out, void* context)
{
    SubObject_14208b990* sub = object->subObject;
    uint8_t flag = (uint8_t)(sub->flags >> 1);
    if (flag & 1)
        FUN_14208b580(object, out, context, flag);
    else
        *out = 0;
    return out;
}
}   // namespace f4m_14208b990
