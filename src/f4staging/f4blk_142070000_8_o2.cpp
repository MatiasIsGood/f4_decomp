// src/f4staging/f4blk_142070000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142078020
namespace f4m_142078020 {
struct Manager_14207ff40;

extern uint8_t DAT_142eb0e00;
extern Manager_14207ff40* DAT_146577eb0;

void FUN_1421aca00(void* object);
void FUN_14210ead0(void* object);

struct Object_142078020
{
    void* vtable;        
    char pad08[0x08];
    void* unk10;         
};

struct Inner_142078020
{
    char pad00[0x18];
    int refCount;        
};

struct Manager_142078020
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
    virtual void unk60(void* object);
};

Object_142078020* FUN_142078020(Object_142078020* object, int flags)
{
    object->vtable = &DAT_142eb0e00;

    Inner_142078020* inner = (Inner_142078020*)object->unk10;
    if (--inner->refCount == 0)
        FUN_1421aca00(inner);

    FUN_14210ead0(object);

    if (flags & 1)
    {
        Manager_142078020* manager = (Manager_142078020*)DAT_146577eb0;
        manager->unk60(object);
    }

    return object;
}
}   // namespace f4m_142078020

// @f4 0x142078080
namespace f4m_142078080 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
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
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142eafa90[];
void FUN_14206bfe0(Object*, int);

void* FUN_142078080(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eafa90;
    FUN_14206bfe0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142078080

// @f4 0x1420780d0
namespace f4m_1420780d0 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206f1c0(void*, int);

void* FUN_1420780d0(void* apArg1, int apArg2)
{
    FUN_14206f1c0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1420780d0

// @f4 0x142078110
namespace f4m_142078110 {
// Empty stub: returns immediately without touching any state.
void FUN_142078110() {
}
}   // namespace f4m_142078110

// @f4 0x142078120
namespace f4m_142078120 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

void FUN_142078120(uint64_t argument1,uint64_t argument2,int64_t argument3,uint32_t argument4, uint64_t argument5)
{
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(argument3 + 0x10) + 0x58)))((uint64_t)(*(int64_t **)(argument3 + 0x10)), (uint64_t)(argument4), (uint64_t)(argument5));
  return;
}
}   // namespace f4m_142078120

// @f4 0x142078140
namespace f4m_142078140 {
void* FUN_142078140(void* obj)
{
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x60);
}
}   // namespace f4m_142078140

// @f4 0x142078150
namespace f4m_142078150 {
struct Inner_142078150 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint32_t refCount;           
    uint8_t unk1c[0x1ec];        
    void* unk208;                
};

struct Mid_142078150 {
    uint64_t unk00;              
    uint64_t unk08;              
    Inner_142078150* unk10;      
};

struct Outer_142078150 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    uint64_t unk20;              
    uint64_t unk28;              
    uint64_t unk30;              
    uint64_t unk38;              
    uint64_t unk40;              
    uint64_t unk48;              
    uint64_t unk50;              
    uint64_t unk58;              
    uint64_t unk60;              
    uint64_t unk68;              
    uint64_t unk70;              
    uint64_t unk78;              
    Mid_142078150* unk80;        
};

struct Holder_142078150 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    uint64_t unk20;              
    Outer_142078150* unk28;      
};

struct Result_142078150 {
    Inner_142078150* ptr;        
};

void FUN_14217eef0(Holder_142078150* self, Result_142078150* result);

Result_142078150* FUN_142078150(Holder_142078150* self, Result_142078150* result)
{
    Outer_142078150* outer = self->unk28;
    Mid_142078150* mid = outer->unk80;
    Inner_142078150* inner = mid->unk10;
    Inner_142078150* target = (Inner_142078150*)((uint8_t*)inner->unk208 + 0x40);
    result->ptr = target;
    ++target->refCount;
    FUN_14217eef0(self, result);
    return result;
}
}   // namespace f4m_142078150
