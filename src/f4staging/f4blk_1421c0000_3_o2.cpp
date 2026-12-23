// src/f4staging/f4blk_1421c0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421c3020
namespace f4m_1421c3020 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec8ce0[];
void FUN_142166e80(void*);

void* FUN_1421c3020(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ec8ce0;
    return apArg1;
}
}   // namespace f4m_1421c3020

// @f4 0x1421c3050
namespace f4m_1421c3050 {
extern uint8_t DAT_142d1a378[];
extern uint8_t DAT_142ec8d40[];
extern void FUN_14205f840(void);

uint64_t * FUN_1421c3050(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec8d40);
  argument1[10] = (uint64_t)"binary";
  argument1[0xb] = reinterpret_cast<uint64_t>(DAT_142d1a378);
  argument1[0xc] = (uint64_t)"variables";
  return argument1;
}
}   // namespace f4m_1421c3050

// @f4 0x1421c30a0
namespace f4m_1421c30a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec74c0[];
void FUN_142166e80(void*);

void* FUN_1421c30a0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ec74c0;
    return apArg1;
}
}   // namespace f4m_1421c30a0

// @f4 0x1421c30d0
namespace f4m_1421c30d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec7440[];
void FUN_142166ee0(void*);

void* FUN_1421c30d0(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142ec7440;
    return apArg1;
}
}   // namespace f4m_1421c30d0

// @f4 0x1421c3100
namespace f4m_1421c3100 {
extern unsigned char DAT_142ec6b8c[];
extern unsigned char DAT_142ec73a0[];
__int64 FUN_1420b6ec0(__int64, __int64);
void FUN_142166f40();
__int64 FUN_1421abf60(__int64, __int64);

__int64 FUN_1421c3100(__int64 obj)
{
    __int64 value3;
    FUN_142166f40();
    *(__int64*)obj = (__int64)DAT_142ec73a0;
    __int64 ptr = *(__int64*)((char*)*(__int64*)((char*)*(__int64*)((char*)*(__int64*)((char*)obj + 0x28) + 0x80) + 0x10) + 0x208) + 64;
    *(__int64*)((char*)obj + 0x40) = ptr;
    *(int*)((char*)ptr + 0x18) += 1;
    *(int*)((char*)obj + 0x48) = 0;
    *(__int64*)((char*)obj + 0x50) = 0;
    __int64 value = *(__int64*)((char*)*(__int64*)((char*)*(__int64*)((char*)*(__int64*)((char*)obj + 0x28) + 0x80) + 0x10) + 0x208);
    __int64 ptr2 = FUN_1421abf60(value, (__int64)DAT_142ec6b8c);
    __int64 value2 = (__int64)&value3;
    *(__int64*)((char*)obj + 0x68) = ptr2;
    *(int*)((char*)ptr2 + 0x18) += 1;
    __int64 ptr3 = *(__int64*)((char*)*(__int64*)((char*)*(__int64*)((char*)*(__int64*)((char*)obj + 0x28) + 0x80) + 0x10) + 0x208) + 64;
    *(__int64*)((char*)obj + 0x70) = ptr3;
    *(int*)((char*)ptr3 + 0x18) += 1;
    __int64 value4 = *(__int64*)((char*)*(__int64*)((char*)obj + 0x28) + 0x80);
    *(__int64*)((char*)obj + 0x78) = *(__int64*)FUN_1420b6ec0(value4, value2);
    return obj;
}
}   // namespace f4m_1421c3100

// @f4 0x1421c31c0
namespace f4m_1421c31c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec92c0[];
void FUN_142166e80(void*);

void* FUN_1421c31c0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ec92c0;
    return apArg1;
}
}   // namespace f4m_1421c31c0

// @f4 0x1421c31f0
namespace f4m_1421c31f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec9240[];
void FUN_142166ee0(void*);

void* FUN_1421c31f0(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142ec9240;
    return apArg1;
}
}   // namespace f4m_1421c31f0

// @f4 0x1421c3220
namespace f4m_1421c3220 {
struct RefCounted_1421c3220
{
    uint8_t unk00[0x18];
    int refCount;                 
};

struct Inner_1421c3220
{
    uint8_t unk00[0x10];
    uint8_t* unk10;               
};

struct Mid_1421c3220
{
    uint8_t unk00[0x10];
    Inner_1421c3220* unk10;       
};

struct Outer_1421c3220
{
    uint8_t unk00[0x80];
    Mid_1421c3220* unk80;         
};

struct Holder_1421c3220
{
    uint8_t unk00[0x208];
    uint8_t* unk208;              
};

struct Object_1421c3220
{
    void* vtable;                 
    uint8_t unk08[0x20];
    void* unk28;                  
    uint8_t unk30[0x10];
    RefCounted_1421c3220* unk40;  
    RefCounted_1421c3220* unk48;  
};

extern char DAT_142ec91a0;

void FUN_142166f40(Object_1421c3220* self);

Object_1421c3220* FUN_1421c3220(Object_1421c3220* self)
{
    FUN_142166f40(self);
    self->vtable = &DAT_142ec91a0;

    Outer_1421c3220* outer = (Outer_1421c3220*)self->unk28;
    Holder_1421c3220* holder = (Holder_1421c3220*)outer->unk80->unk10;
    RefCounted_1421c3220* first = (RefCounted_1421c3220*)(holder->unk208 + 0x40);
    self->unk40 = first;
    ++first->refCount;

    Outer_1421c3220* outer2 = (Outer_1421c3220*)self->unk28;
    Holder_1421c3220* holder2 = (Holder_1421c3220*)outer2->unk80->unk10;
    RefCounted_1421c3220* second = (RefCounted_1421c3220*)(holder2->unk208 + 0x40);
    self->unk48 = second;
    ++second->refCount;

    return self;
}
}   // namespace f4m_1421c3220

// @f4 0x1421c3290
namespace f4m_1421c3290 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec9320[];
void FUN_142166e80(void*);

void* FUN_1421c3290(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ec9320;
    return apArg1;
}
}   // namespace f4m_1421c3290

// @f4 0x1421c32c0
namespace f4m_1421c32c0 {
extern uint8_t DAT_142e3eb88[];
extern uint8_t DAT_142ec6b8c[];
extern uint8_t DAT_142ec6b90[];
extern uint8_t DAT_142ec7250[];
extern uint8_t DAT_142ec9380[];
extern void FUN_14205f840(void);

uint64_t * FUN_1421c32c0(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec9380);
  argument1[10] = (uint64_t)"DELETE";
  argument1[0xb] = reinterpret_cast<uint64_t>(DAT_142ec6b8c);
  argument1[0xc] = reinterpret_cast<uint64_t>(DAT_142e3eb88);
  argument1[0xd] = (uint64_t)"OPTIONS";
  argument1[0xe] = reinterpret_cast<uint64_t>(DAT_142ec6b90);
  argument1[0xf] = reinterpret_cast<uint64_t>(DAT_142ec7250);
  return argument1;
}
}   // namespace f4m_1421c32c0

// @f4 0x1421c3330
namespace f4m_1421c3330 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec9450[];
void FUN_142216d90(void*);

void* FUN_1421c3330(Object* apArg1)
{
    FUN_142216d90(apArg1);
    apArg1->m0 = DAT_142ec9450;
    return apArg1;
}
}   // namespace f4m_1421c3330

// @f4 0x1421c3360
namespace f4m_1421c3360 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec8c20[];
void FUN_142166e80(void*);

void* FUN_1421c3360(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ec8c20;
    return apArg1;
}
}   // namespace f4m_1421c3360

// @f4 0x1421c3390
namespace f4m_1421c3390 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec8ba0[];
void FUN_142166ee0(void*);

void* FUN_1421c3390(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142ec8ba0;
    return apArg1;
}
}   // namespace f4m_1421c3390

// @f4 0x1421c33c0
namespace f4m_1421c33c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec8b00[];
void FUN_142166f40(void*);

void* FUN_1421c33c0(Object* apArg1)
{
    FUN_142166f40(apArg1);
    apArg1->m0 = DAT_142ec8b00;
    return apArg1;
}
}   // namespace f4m_1421c33c0

// @f4 0x1421c33f0
namespace f4m_1421c33f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec94b0[];
void FUN_142216d90(void*);

void* FUN_1421c33f0(Object* apArg1)
{
    FUN_142216d90(apArg1);
    apArg1->m0 = DAT_142ec94b0;
    return apArg1;
}
}   // namespace f4m_1421c33f0

// @f4 0x1421c34f0
namespace f4m_1421c34f0 {
struct FlagObject_1421c3580;
struct RefCounted_1421cb470;

struct Target_1421c34f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;              
};

struct Item_1421c34f0
{
    Target_1421c34f0* target;      
    uint32_t flags;                
};
void FUN_1420c6b30(FlagObject_1421c3580*);
void FUN_1420c6890(FlagObject_1421c3580*);
void FUN_1421aca00(RefCounted_1421cb470*);

void FUN_1421c34f0(Item_1421c34f0* item)
{
    uint32_t flags = item->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        uint8_t flagByte = static_cast<uint8_t>(flags >> 9);
        if ((flagByte & 1) != 0)
            FUN_1420c6b30((FlagObject_1421c3580*)&item->flags);
        else
            FUN_1420c6890((FlagObject_1421c3580*)&item->flags);
    }
    Target_1421c34f0* target = item->target;
    if (--target->refCount == 0)
        FUN_1421aca00((RefCounted_1421cb470*)target);
}
}   // namespace f4m_1421c34f0

// @f4 0x1421c3580
namespace f4m_1421c3580 {
struct RefCounted_1421cb470;

struct RefCounted_1421c3580
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint32_t refCount;               
};

struct FlagObject_1421c3580
{
    uint32_t flags;                  
};

struct Holder_1421c3580
{
    RefCounted_1421c3580* first;     
    RefCounted_1421c3580* second;    
    FlagObject_1421c3580 flags;      
};

void FUN_1420c6b30(FlagObject_1421c3580* flags);
void FUN_1420c6890(FlagObject_1421c3580* flags);
void FUN_1421aca00(RefCounted_1421cb470*);

void FUN_1421c3580(Holder_1421c3580* holder)
{
    FlagObject_1421c3580* flagObject = &holder->flags;
    int32_t value = (int32_t)flagObject->flags;

    if ((value & 0x1F) > 9)
    {
        if ((uint8_t)((uint32_t)value >> 9) & 1)
            FUN_1420c6b30(flagObject);
        else
            FUN_1420c6890(flagObject);
    }

    RefCounted_1421c3580* second = holder->second;
    if (--second->refCount == 0)
        FUN_1421aca00((RefCounted_1421cb470*)second);

    RefCounted_1421c3580* first = holder->first;
    if (--first->refCount == 0)
        FUN_1421aca00((RefCounted_1421cb470*)first);
}
}   // namespace f4m_1421c3580

// @f4 0x1421c3610
namespace f4m_1421c3610 {
struct FlagObject_1421c3580;
struct RefCounted_1421cb470;

struct Target_1421c3610
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;              
};

struct Item_1421c3610
{
    Target_1421c3610* target;      
    uint32_t flags;                
};
void FUN_1420c6b30(FlagObject_1421c3580*);
void FUN_1420c6890(FlagObject_1421c3580*);
void FUN_1421aca00(RefCounted_1421cb470*);

void FUN_1421c3610(Item_1421c3610* item)
{
    uint32_t flags = item->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        uint8_t flagByte = static_cast<uint8_t>(flags >> 9);
        if ((flagByte & 1) != 0)
            FUN_1420c6b30((FlagObject_1421c3580*)&item->flags);
        else
            FUN_1420c6890((FlagObject_1421c3580*)&item->flags);
    }
    Target_1421c3610* target = item->target;
    if (--target->refCount == 0)
        FUN_1421aca00((RefCounted_1421cb470*)target);
}
}   // namespace f4m_1421c3610

// @f4 0x1421c36b0
namespace f4m_1421c36b0 {
struct FlagObject_1421c3580;
struct RefCounted_1421cb470;

struct RefCounted_1421c36b0
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint32_t refCount;               
};

struct FlagObject_1421c36b0
{
    uint32_t flags;                  
};

struct Holder_1421c36b0
{
    RefCounted_1421c36b0* first;     
    RefCounted_1421c36b0* second;    
    FlagObject_1421c36b0 flags;      
};
void FUN_1420c6b30(FlagObject_1421c3580*);
void FUN_1420c6890(FlagObject_1421c3580*);
void FUN_1421aca00(RefCounted_1421cb470*);

void FUN_1421c36b0(Holder_1421c36b0* holder)
{
    FlagObject_1421c36b0* flagObject = &holder->flags;
    int32_t value = (int32_t)flagObject->flags;

    if ((value & 0x1F) > 9)
    {
        if ((uint8_t)((uint32_t)value >> 9) & 1)
            FUN_1420c6b30((FlagObject_1421c3580*)flagObject);
        else
            FUN_1420c6890((FlagObject_1421c3580*)flagObject);
    }

    RefCounted_1421c36b0* second = holder->second;
    if (--second->refCount == 0)
        FUN_1421aca00((RefCounted_1421cb470*)second);

    RefCounted_1421c36b0* first = holder->first;
    if (--first->refCount == 0)
        FUN_1421aca00((RefCounted_1421cb470*)first);
}
}   // namespace f4m_1421c36b0

// @f4 0x1421c3710
namespace f4m_1421c3710 {
struct FlagObject_1421c3580;
struct RefCounted_1421cb470;

struct Target_1421c3710
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;              
};

struct Item_1421c3710
{
    Target_1421c3710* target;      
    uint32_t flags;                
};
void FUN_1420c6b30(FlagObject_1421c3580*);
void FUN_1420c6890(FlagObject_1421c3580*);
void FUN_1421aca00(RefCounted_1421cb470*);

void FUN_1421c3710(Item_1421c3710* item)
{
    uint32_t flags = item->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        uint8_t flagByte = static_cast<uint8_t>(flags >> 9);
        if ((flagByte & 1) != 0)
            FUN_1420c6b30((FlagObject_1421c3580*)&item->flags);
        else
            FUN_1420c6890((FlagObject_1421c3580*)&item->flags);
    }
    Target_1421c3710* target = item->target;
    if (--target->refCount == 0)
        FUN_1421aca00((RefCounted_1421cb470*)target);
}
}   // namespace f4m_1421c3710

// @f4 0x1421c3760
namespace f4m_1421c3760 {
struct FlagObject_1421c3580;
struct RefCounted_1421cb470;

struct Target_1421c3760
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;              
};

struct Item_1421c3760
{
    Target_1421c3760* target;      
    uint32_t flags;                
};
void FUN_1420c6b30(FlagObject_1421c3580*);
void FUN_1420c6890(FlagObject_1421c3580*);
void FUN_1421aca00(RefCounted_1421cb470*);

void FUN_1421c3760(Item_1421c3760* item)
{
    uint32_t flags = item->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        uint8_t flagByte = static_cast<uint8_t>(flags >> 9);
        if ((flagByte & 1) != 0)
            FUN_1420c6b30((FlagObject_1421c3580*)&item->flags);
        else
            FUN_1420c6890((FlagObject_1421c3580*)&item->flags);
    }
    Target_1421c3760* target = item->target;
    if (--target->refCount == 0)
        FUN_1421aca00((RefCounted_1421cb470*)target);
}
}   // namespace f4m_1421c3760

// @f4 0x1421c37b0
namespace f4m_1421c37b0 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[0x10];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_1421c37b0(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            DAT_146577eb0->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1421c37b0

// @f4 0x1421c3820
namespace f4m_1421c3820 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[0x10];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_1421c3820(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            DAT_146577eb0->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1421c3820

// @f4 0x1421c3890
namespace f4m_1421c3890 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

void FUN_1420c6790(void*);
void FUN_1421aca00(void*);

void FUN_1421c3890(Object* apArg1)
{
    if (apArg1->m8 != 0)
    {
        if ((((unsigned __int64)apArg1->m8) & 1) != 0)
        {
            apArg1->m8 = (Object2*)((uint8_t*)apArg1->m8 - 1);
        }
        else
        {
            if ((apArg1->m8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m8;
                apArg1->m8->m20 = apArg1->m8->m20 - 1;
                FUN_1420c6790(value2);
            }
        }
    }
    void* value4 = apArg1->m0;
    if (--apArg1->m0->m18 == 0)
    {
        FUN_1421aca00(value4);
        return;
    }
}
}   // namespace f4m_1421c3890

// @f4 0x1421c38e0
namespace f4m_1421c38e0 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[0x10];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_1421c38e0(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            DAT_146577eb0->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1421c38e0

// @f4 0x1421c3950
namespace f4m_1421c3950 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[0x10];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_1421c3950(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            DAT_146577eb0->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1421c3950

// @f4 0x1421c3a70
namespace f4m_1421c3a70 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[0x10];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_1421c3a70(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            DAT_146577eb0->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1421c3a70

// @f4 0x1421c3c00
namespace f4m_1421c3c00 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void FUN_142081560(void* dest, RCntPtr* p);
extern "C" void FUN_1420c6790(RCntPtr* p);

// src: PC_PDB_2019 0x1421c3c00
void target_1421c3c00(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        FUN_142081560(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            FUN_1420c6790(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            FUN_1420c6790(q);
        }
    }
}
}   // namespace f4m_1421c3c00

// @f4 0x1421c3d80
namespace f4m_1421c3d80 {
struct Source
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Counter
{
    uint8_t unknown000[0x18];
    uint32_t unknown018;
};

struct Object
{
    Source* unknown000;
    void* unknown008;
    Counter* unknown010;
};

void FUN_142081480(void* object, Counter** counter);
void FUN_1421aca00(Counter* counter);

void FUN_1421c3d80(Object* object)
{
    if (object->unknown000->unknown0a8 == 0)
    {
        FUN_142081480(object->unknown008, &object->unknown010);
    }
    Counter* counter = object->unknown010;
    if (--counter->unknown018 == 0)
    {
        FUN_1421aca00(counter);
    }
}
}   // namespace f4m_1421c3d80

// @f4 0x1421c3e70
namespace f4m_1421c3e70 {
struct RefCounted_1421cb470;

struct RefCountedItem_1421c3e70
{
    uint8_t unk00[0x18];
    int32_t refCount;
};

struct OwnerObject_1421c3e70
{
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct TaskObject_1421c3e70
{
    RefCountedItem_1421c3e70* firstAt00;
    void* contextAt08;
    RefCountedItem_1421c3e70* secondAt10;
    uint8_t unk18[8];
    RefCountedItem_1421c3e70* itemAt20;
};
void FUN_1421aca00(RefCounted_1421cb470*);
void FUN_142081480(void* context, void* data);

void FUN_1421c3e70(TaskObject_1421c3e70* task)
{
    RefCountedItem_1421c3e70* first = task->itemAt20;
    if (--first->refCount == 0)
        FUN_1421aca00((RefCounted_1421cb470*)first);

    OwnerObject_1421c3e70* owner = (OwnerObject_1421c3e70*)task->firstAt00;
    if (owner->flagA8 == 0)
        FUN_142081480(task->contextAt08, &task->secondAt10);

    RefCountedItem_1421c3e70* second = task->secondAt10;
    if (--second->refCount == 0)
        FUN_1421aca00((RefCounted_1421cb470*)second);
}
}   // namespace f4m_1421c3e70

// @f4 0x1421c3f20
namespace f4m_1421c3f20 {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    unsigned char m_head[0x18];

    int m_refCount;   // +0x18

    void ReleaseNode();

    void Release()
    {
        if (--m_refCount == 0)
            ReleaseNode();
    }
};

class ASString {
public:
    ~ASString() { m_pNode->Release(); }

    ASStringNode* m_pNode;   // +0x00
};

namespace AS3 {

template <class T>
class SPtr {
public:
    T* pObject;   // +0x00
};

namespace Instances {
namespace fl_net {
class SharedObject;
}
} // namespace Instances

template <class T, class A>
class UnboxArgV1 {
public:
    ~UnboxArgV1();

private:
    unsigned char m_state[0x20];
};

template <class T, class A, class B>
class UnboxArgV2 : public UnboxArgV1<T, A> {
public:
    ~UnboxArgV2();

    ASString m_value;   // +0x20
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

typedef Scaleform::GFx::AS3::UnboxArgV2<
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,
    const Scaleform::GFx::ASString&,
    const Scaleform::GFx::ASString&>
    UnboxArgV2Shape;

typedef Scaleform::GFx::AS3::UnboxArgV1<
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,
    const Scaleform::GFx::ASString&>
    UnboxArgV1Base;

// src: PC_PDB_2019 0x1421c3f20
extern "C" void FUN_1421c3f20(UnboxArgV2Shape* self)
{
    self->m_value.~ASString();
    static_cast<UnboxArgV1Base*>(self)->~UnboxArgV1();
}
}   // namespace f4m_1421c3f20

// @f4 0x1421c3fa0
namespace f4m_1421c3fa0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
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
void FUN_14210eae0(Object*);

void FUN_1421c3fa0(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        DAT_146577eb0->vf12(apArg1->m20);
    }
    FUN_14210eae0(apArg1);
}
}   // namespace f4m_1421c3fa0

// @f4 0x1421c3fd0
namespace f4m_1421c3fd0 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[0x10];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_1421c3fd0(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            DAT_146577eb0->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1421c3fd0
