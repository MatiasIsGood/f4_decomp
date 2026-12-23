// src/f4staging/f4blk_142160000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142168010
namespace f4m_142168010 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int m50; // +0x50
    int m54; // +0x54
};

extern unsigned char DAT_142ec1bf0[];
void FUN_14205f840(void*);

void* FUN_142168010(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142ec1bf0;
    apArg1->m50 = 0x1010101;
    apArg1->m54 = 2;
    return apArg1;
}
}   // namespace f4m_142168010

// @f4 0x142168040
namespace f4m_142168040 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142ec1b10[];
void FUN_14205ef80(void*);

void* FUN_142168040(Object* apArg1)
{
    FUN_14205ef80(apArg1);
    apArg1->m0 = DAT_142ec1b10;
    apArg1->m78 = 0xd;
    return apArg1;
}
}   // namespace f4m_142168040

// @f4 0x142168070
namespace f4m_142168070 {
struct SourceContext_142168070
{
    uint8_t unk00[0x80];
    void* holder;
};

struct Holder_142168070
{
    uint8_t unk00[0x10];
    void* table;
};

struct Table_142168070
{
    uint8_t unk00[0x208];
    void* data;
};

struct Data_142168070
{
    uint8_t unk00[0x18];
    long refCount;
};

struct Result_142168070
{
    void* vtable;
    uint8_t unk08[0x38];
    Data_142168070* data;
    void* unk48;
};

extern "C" char DAT_142ec1950;

extern "C" void FUN_142060270(Result_142168070* self);

Result_142168070* FUN_142168070(Result_142168070* self, SourceContext_142168070* source)
{
    FUN_142060270(self);
    self->vtable = &DAT_142ec1950;

    Holder_142168070* holder = (Holder_142168070*)source->holder;
    Table_142168070* table = (Table_142168070*)holder->table;
    Data_142168070* data = (Data_142168070*)((char*)table->data + 0x40);

    self->data = data;
    ++data->refCount;
    self->unk48 = 0;
    return self;
}
}   // namespace f4m_142168070

// @f4 0x1421680d0
namespace f4m_1421680d0 {
extern uint8_t DAT_142ec1950[];
extern void FUN_142060270(void);

uint64_t * FUN_1421680d0(uint64_t *argument1,uint64_t argument2,int64_t *argument3,int64_t argument4)
{
  int *value1;
  int64_t value2;

  FUN_142060270();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec1950);
  value2 = *argument3;
  argument1[8] = value2;
  value1 = (int *)(value2 + 0x18);
  *value1 = *value1 + 1;
  argument1[9] = argument4;
  if (argument4 != 0) {
    *(uint32_t *)(argument4 + 0x20) = *(int *)(argument4 + 0x20) + 1U & 0x8fbfffff;
  }
  return argument1;
}
}   // namespace f4m_1421680d0

// @f4 0x142168130
namespace f4m_142168130 {
extern uint64_t DAT_142ec1950;
extern uint64_t DAT_142ec1cc0;

struct RefObj_142168130
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount18;
    uint32_t unk1c;
    uint32_t flags20;
    uint64_t unk28;
};

struct Source_142168130
{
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
};

struct Holder_142168130
{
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
    void* callback80;
};

struct Object_142168130
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Holder_142168130* holder;
    uint64_t unk30;
    uint64_t unk38;
    RefObj_142168130* field40;
    RefObj_142168130* field48;
    RefObj_142168130* field50;
    RefObj_142168130* field58;
};

void FUN_142060270(void*, void*, void*, void*);
RefObj_142168130** FUN_1420b77d0(void*, RefObj_142168130**, int, uint64_t*, uint64_t*);
void FUN_1420c6790(RefObj_142168130*);

Object_142168130* FUN_142168130(Object_142168130* object, void* arg2, Source_142168130* arg3, RefObj_142168130** arg4, RefObj_142168130** arg5, RefObj_142168130* arg6)
{
    Source_142168130* src = arg3;
    RefObj_142168130** ref4 = arg4;

    FUN_142060270(object, arg2, src, ref4);

    RefObj_142168130* sixth = arg6;
    object->vtable = &DAT_142ec1950;
    RefObj_142168130* held = *ref4;
    object->field40 = held;
    ++held->refCount18;
    object->field48 = sixth;
    if (sixth != 0)
        sixth->flags20 = (sixth->flags20 + 1) & 0x8fbfffff;

    (&object->vtable)[0] = &DAT_142ec1cc0;

    RefObj_142168130** ref5 = arg5;
    object->field50 = 0;
    RefObj_142168130* other = *ref5;
    object->field58 = other;
    ++other->refCount18;

    Holder_142168130* holder = object->holder;
    void* callback = holder->callback80;
    uint64_t* lastArg = &src->unk48;
    RefObj_142168130** result = FUN_1420b77d0(callback, &arg6, 0, &src->unk38, lastArg);
    RefObj_142168130* previous = object->field50;
    RefObj_142168130* next = *result;
    if (next != previous)
    {
        if (previous != 0)
        {
            if (((uintptr_t)previous & 1) != 0)
                object->field50 = (RefObj_142168130*)((char*)previous - 1);
            else if ((previous->flags20 & 0x3fffff) != 0)
            {
                --previous->flags20;
                FUN_1420c6790(previous);
            }
        }
        object->field50 = next;
    }
    return object;
}
}   // namespace f4m_142168130

// @f4 0x142168210
namespace f4m_142168210 {
extern uint8_t DAT_142ec1950[];
extern uint8_t DAT_142ec23d0[];
extern void FUN_142060270(void);

uint64_t * FUN_142168210(uint64_t *argument1,uint64_t argument2,int64_t *argument3,int64_t argument4)
{
  int *value1;
  int64_t value2;

  FUN_142060270();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec1950);
  value2 = *argument3;
  argument1[8] = value2;
  value1 = (int *)(value2 + 0x18);
  *value1 = *value1 + 1;
  argument1[9] = argument4;
  if (argument4 != 0) {
    *(uint32_t *)(argument4 + 0x20) = *(int *)(argument4 + 0x20) + 1U & 0x8fbfffff;
  }
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec23d0);
  return argument1;
}
}   // namespace f4m_142168210

// @f4 0x142168280
namespace f4m_142168280 {
extern "C" void FUN_142060270(void* self, void* t, void* ns, const void* n);
extern "C" void* FUN_1420b77d0(void* self, void* ret, int kind, const void* uri, const void* prefix);
extern "C" void FUN_1420c6790(void* self);
extern "C" void* DAT_142ec1950;
extern "C" void* DAT_142ec1e90;

namespace Scaleform {
namespace GFx {

struct ASString {
    void* p;
};

namespace AS3 {
namespace InstanceTraits {
struct Traits {};
}

namespace Instances {
namespace fl {

struct Namespace {
    void* vptr;
    char gap08[0x30];
    ASString Uri;
    void* pFactory;
    void* Prefix;
};

struct XML {
    void* vptr;
    char gap08[0x38];
    void* Text;
    void* Parent;
};

struct Array3 {
    void* p0;
    void* p1;
    void* p2;
};

struct XMLElement : XML {
    void* Ns;
    Array3 Namespaces;
    Array3 Attrs;
    Array3 Children;

    XMLElement(InstanceTraits::Traits& t, Namespace& ns, ASString const& n, XML* p);
};

// src: PC_PDB_2019 0x142168280
XMLElement::XMLElement(InstanceTraits::Traits& t, Namespace& ns, ASString const& n, XML* p)
{
    FUN_142060270(this, &t, &ns, &n);

    void* parentPtr = p;
    vptr = &DAT_142ec1950;
    void* namePtr = n.p;
    Text = namePtr;
    ++*(uint32_t*)((char*)namePtr + 0x18);
    Parent = parentPtr;
    if (parentPtr) {
        uint32_t count = *(uint32_t*)((char*)parentPtr + 0x20);
        ++count;
        count &= 0x8fbfffff;
        *(uint32_t*)((char*)parentPtr + 0x20) = count;
    }

    const void* uri = &ns.Uri;
    void* retbuf = (void*)&p;
    int kind = 0;
    vptr = &DAT_142ec1e90;
    Ns = 0;
    Namespaces.p0 = 0;
    Namespaces.p1 = 0;
    Namespaces.p2 = 0;
    Attrs.p0 = 0;
    Attrs.p1 = 0;
    Attrs.p2 = 0;
    Children.p0 = 0;
    Children.p1 = 0;
    Children.p2 = 0;

    void* holder = *(void**)((char*)this + 0x28);
    void* vm = *(void**)((char*)holder + 0x80);
    void* retptr = FUN_1420b77d0(vm, retbuf, kind, uri, &ns.Prefix);

    void* old = Ns;
    void* fresh = *(void**)retptr;
    if (fresh != old) {
        if (old) {
            if ((uintptr_t)old & 1) {
                Ns = (void*)((char*)old - 1);
            } else {
                uint32_t count = *(uint32_t*)((char*)old + 0x20);
                if (count & 0x3fffff) {
                    --count;
                    *(uint32_t*)((char*)old + 0x20) = count;
                    FUN_1420c6790(old);
                }
            }
        }
        Ns = fresh;
    }
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142168280

// @f4 0x142168380
namespace f4m_142168380 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142ec26c0[];
void FUN_142064560(void*);

void* FUN_142168380(Object* apArg1)
{
    FUN_142064560(apArg1);
    apArg1->m0 = DAT_142ec26c0;
    apArg1->m78 = 0xe;
    return apArg1;
}
}   // namespace f4m_142168380

// @f4 0x1421683b0
namespace f4m_1421683b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec2720[];
void FUN_14205f840(void*);

void* FUN_1421683b0(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142ec2720;
    return apArg1;
}
}   // namespace f4m_1421683b0

// @f4 0x1421683e0
namespace f4m_1421683e0 {
extern uint8_t DAT_142ec2640[];
extern void FUN_14205ef80(void);

uint64_t * FUN_1421683e0(uint64_t *argument1)
{
  FUN_14205ef80();
  argument1[0xe] = argument1[0xe] | 1;
  *(uint32_t *)(argument1 + 0xf) = 0xe;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec2640);
  return argument1;
}
}   // namespace f4m_1421683e0

// @f4 0x142168410
namespace f4m_142168410 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
};

extern unsigned char DAT_142ec25a0[];
void FUN_142060270(void*);

void* FUN_142168410(Object* apArg1)
{
    FUN_142060270(apArg1);
    apArg1->m0 = DAT_142ec25a0;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    return apArg1;
}
}   // namespace f4m_142168410

// @f4 0x142168450
namespace f4m_142168450 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    unsigned char m0;
    uint8_t pad1[0x3];
    int m4;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80;
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10;
    uint8_t pad18[0x18];
    void* m30;
};

struct Object4
{
    uint8_t pad0[0x208];
    Object5* m208;
};

struct Object5
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

struct Object6
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object7
{
    uint8_t pad0[0x50];
    unsigned char m50;
    unsigned char m51;
};

extern char DAT_1421846c0[];
extern char DAT_142184e00[];
extern char DAT_1421855f0[];

void FUN_142181bc0(void*, const char*);
void FUN_142182590(void*, const char*);
void FUN_142185600(void*, const char*);
void FUN_14219a5a0(void*, const char*, const char*);
void FUN_1421a0880(void*, const char*, const char*, const char*, int);
void FUN_1421a08f0(void*, const char*, const char**);
Object7* FUN_1420a3b70(void*);
void* FUN_142355b70(void*, void*);
void* FUN_142355bc0(void*, void*, void*);
void* FUN_142355bf0(void*, void*);
void* FUN_142355c00(void*, void*);
void* FUN_142355c10(void*, void*);
void* FUN_142355c50(void*, void*);
void* FUN_142355c70(void*, void*, void*);
void* FUN_142355d80(void*, void*);
void* FUN_14235e760(int, void*);

Object* FUN_142168450(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0x3a;
    apArg1->m8 = apArg2;
    apArg1->m4 = 0;
    void* result = FUN_14235e760(0, apArg2);
    void* self = apArg1;
    apArg1->m10 = result;
    (&apArg1->m18)[0] = 0;
    void* value3 = apArg2->m80->m30;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    (&apArg1->m38)[0] = value3;
    Object5* ref = (Object5*)(&apArg2->m80->m10->m208->m40);
    apArg1->m40 = ref;
    ++((Object6*)ref)->m18;
    void* value4 = apArg2->m80->m30;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    (&apArg1->m60)[0] = value4;
    FUN_142355b70(apArg1->m10, self);
    FUN_142355bc0(apArg1->m10, FUN_1421a08f0, FUN_142185600);
    FUN_142355bf0(apArg1->m10, FUN_142181bc0);
    FUN_142355d80(apArg1->m10, DAT_1421846c0);
    FUN_142355c70(apArg1->m10, FUN_1421a0880, DAT_1421855f0);
    FUN_142355c50(apArg1->m10, DAT_142184e00);
    Object7* result8 = FUN_1420a3b70(apArg1->m8);
    if (result8->m50 == 0)
    {
        FUN_142355c10(apArg1->m10, FUN_142182590);
    }
    if (result8->m51 == 0)
    {
        FUN_142355c00(apArg1->m10, FUN_14219a5a0);
    }
    return apArg1;
}
}   // namespace f4m_142168450

// @f4 0x142168590
namespace f4m_142168590 {
extern uint8_t DAT_142ec1950[];
extern uint8_t DAT_142ec2210[];
extern void FUN_142060270(void);

uint64_t * FUN_142168590(uint64_t *argument1,uint64_t argument2,int64_t *argument3,int64_t *argument4, int64_t argument5)
{
  int *value1;
  int64_t value2;

  FUN_142060270();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec1950);
  value2 = *argument3;
  argument1[8] = value2;
  value1 = (int *)(value2 + 0x18);
  *value1 = *value1 + 1;
  argument1[9] = argument5;
  if (argument5 != 0) {
    *(uint32_t *)(argument5 + 0x20) = *(int *)(argument5 + 0x20) + 1U & 0x8fbfffff;
  }
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec2210);
  value2 = *argument4;
  argument1[10] = value2;
  value1 = (int *)(value2 + 0x18);
  *value1 = *value1 + 1;
  return argument1;
}
}   // namespace f4m_142168590

// @f4 0x142168610
namespace f4m_142168610 {
extern uint8_t DAT_142ec1950[];
extern uint8_t DAT_142ec2050[];
extern void FUN_142060270(void);

uint64_t * FUN_142168610(uint64_t *argument1,uint64_t argument2,int64_t *argument3,int64_t argument4)
{
  int *value1;
  int64_t value2;

  FUN_142060270();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec1950);
  value2 = *argument3;
  argument1[8] = value2;
  value1 = (int *)(value2 + 0x18);
  *value1 = *value1 + 1;
  argument1[9] = argument4;
  if (argument4 != 0) {
    *(uint32_t *)(argument4 + 0x20) = *(int *)(argument4 + 0x20) + 1U & 0x8fbfffff;
  }
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec2050);
  return argument1;
}
}   // namespace f4m_142168610

// @f4 0x142168680
namespace f4m_142168680 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142ec0220[];
void FUN_142064560(void*);

void* FUN_142168680(Object* apArg1)
{
    FUN_142064560(apArg1);
    apArg1->m0 = DAT_142ec0220;
    apArg1->m78 = 2;
    return apArg1;
}
}   // namespace f4m_142168680

// @f4 0x1421686b0
namespace f4m_1421686b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned int m50; // +0x50
    int m54; // +0x54
};

extern unsigned char DAT_142ec0280[];
void FUN_14205f840(void*);

void* FUN_1421686b0(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142ec0280;
    apArg1->m50 = 0x80000000;
    apArg1->m54 = 0x7fffffff;
    return apArg1;
}
}   // namespace f4m_1421686b0

// @f4 0x1421686e0
namespace f4m_1421686e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142ec01a0[];
void FUN_14205ef80(void*);

void* FUN_1421686e0(Object* apArg1)
{
    FUN_14205ef80(apArg1);
    apArg1->m0 = DAT_142ec01a0;
    apArg1->m78 = 2;
    return apArg1;
}
}   // namespace f4m_1421686e0

// @f4 0x142168710
namespace f4m_142168710 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142ec03d0[];
void FUN_142064560(void*);

void* FUN_142168710(Object* apArg1)
{
    FUN_142064560(apArg1);
    apArg1->m0 = DAT_142ec03d0;
    apArg1->m78 = 3;
    return apArg1;
}
}   // namespace f4m_142168710

// @f4 0x142168740
namespace f4m_142168740 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int m50; // +0x50
    unsigned int m54; // +0x54
};

extern unsigned char DAT_142ec0430[];
void FUN_14205f840(void*);

void* FUN_142168740(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142ec0430;
    apArg1->m50 = 0;
    apArg1->m54 = 0xffffffff;
    return apArg1;
}
}   // namespace f4m_142168740

// @f4 0x142168770
namespace f4m_142168770 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142ec0350[];
void FUN_14205ef80(void*);

void* FUN_142168770(Object* apArg1)
{
    FUN_14205ef80(apArg1);
    apArg1->m0 = DAT_142ec0350;
    apArg1->m78 = 3;
    return apArg1;
}
}   // namespace f4m_142168770

// @f4 0x142168a20
namespace f4m_142168a20 {
struct Manager_14216b560;
struct RefCountedItem_14216a0c0;

struct ScrapItemRefCounted_142168a20
{
    uint8_t unk00[0x18];
    int32_t refCount;
};

struct ScrapItemManager_142168a20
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
    virtual void unk60(void* owner);
};

struct ScrapEntry_142168a20
{
    ScrapItemRefCounted_142168a20* item;
    uint64_t unk08;
    uint64_t unk10;
};

struct ScrapListOwner_142168a20
{
    ScrapEntry_142168a20* data;
    uint64_t count;
};
extern "C" void FUN_1421aca00(RefCountedItem_14216a0c0*);

extern Manager_14216b560* DAT_146577eb0;

void FUN_142168a20(ScrapListOwner_142168a20* owner)
{
    uint64_t remaining = owner->count;
    ScrapEntry_142168a20* cursor = owner->data + remaining - 1;
    while (remaining != 0)
    {
        ScrapItemRefCounted_142168a20* item = cursor->item;
        if (--item->refCount == 0)
            FUN_1421aca00(reinterpret_cast<RefCountedItem_14216a0c0*>(item));
        --cursor;
        --remaining;
    }
    (*reinterpret_cast<ScrapItemManager_142168a20**>(&DAT_146577eb0))->unk60(owner->data);
}
}   // namespace f4m_142168a20

// @f4 0x142168a90
namespace f4m_142168a90 {
// src: PC_PDB_2019 0x142168a90
class MemMgr_142168a90
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Free(void* p);
};

extern MemMgr_142168a90* DAT_146577eb0;

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			template <class T>
			class SPtr_142168a90
			{
			public:
				T* pObject;

				~SPtr_142168a90()
				{
					if (pObject != 0)
					{
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
			};

			class Array_142168a90
			{
			public:
				SPtr_142168a90<RefCountBaseGC<328> >* m_pData;
				unsigned __int64 m_uiSize;

				~Array_142168a90();
			};

			// src: PC_PDB_2019 0x142168a90
			Array_142168a90::~Array_142168a90()
			{
				SPtr_142168a90<RefCountBaseGC<328> >* pData = m_pData;
				unsigned __int64 uiCount = m_uiSize;
				SPtr_142168a90<RefCountBaseGC<328> >* p = &pData[uiCount - 1];
				if (uiCount != 0)
				{
					do
					{
						p->~SPtr_142168a90<RefCountBaseGC<328> >();
						--p;
					} while (--uiCount != 0);
				}

				MemMgr_142168a90& mgr = *DAT_146577eb0;
				mgr.Free(m_pData);
			}
		}
	}
}
}   // namespace f4m_142168a90

// @f4 0x142168b10
namespace f4m_142168b10 {
// src: PC_PDB_2019 0x142168b10
class MemMgr_142168b10
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Free(void* p);
};

extern MemMgr_142168b10* DAT_146577eb0;

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			template <class T>
			class SPtr_142168b10
			{
			public:
				T* pObject;

				~SPtr_142168b10()
				{
					if (pObject != 0)
					{
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
			};

			class Array_142168b10
			{
			public:
				SPtr_142168b10<RefCountBaseGC<328> >* m_pData;
				unsigned __int64 m_uiSize;

				~Array_142168b10();
			};

			// src: PC_PDB_2019 0x142168b10
			Array_142168b10::~Array_142168b10()
			{
				SPtr_142168b10<RefCountBaseGC<328> >* pData = m_pData;
				unsigned __int64 uiCount = m_uiSize;
				SPtr_142168b10<RefCountBaseGC<328> >* p = &pData[uiCount - 1];
				if (uiCount != 0)
				{
					do
					{
						p->~SPtr_142168b10<RefCountBaseGC<328> >();
						--p;
					} while (--uiCount != 0);
				}

				MemMgr_142168b10& mgr = *DAT_146577eb0;
				mgr.Free(m_pData);
			}
		}
	}
}
}   // namespace f4m_142168b10

// @f4 0x142168b90
namespace f4m_142168b90 {
// src: PC_PDB_2019 0x142168b90
class MemMgr_142168b90
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Free(void* p);
};

extern MemMgr_142168b90* DAT_146577eb0;

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			template <class T>
			class SPtr_142168b90
			{
			public:
				T* pObject;

				~SPtr_142168b90()
				{
					if (pObject != 0)
					{
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
			};

			class Array_142168b90
			{
			public:
				SPtr_142168b90<RefCountBaseGC<328> >* m_pData;
				unsigned __int64 m_uiSize;

				~Array_142168b90();
			};

			// src: PC_PDB_2019 0x142168b90
			Array_142168b90::~Array_142168b90()
			{
				SPtr_142168b90<RefCountBaseGC<328> >* pData = m_pData;
				unsigned __int64 uiCount = m_uiSize;
				SPtr_142168b90<RefCountBaseGC<328> >* p = &pData[uiCount - 1];
				if (uiCount != 0)
				{
					do
					{
						p->~SPtr_142168b90<RefCountBaseGC<328> >();
						--p;
					} while (--uiCount != 0);
				}

				MemMgr_142168b90& mgr = *DAT_146577eb0;
				mgr.Free(m_pData);
			}
		}
	}
}
}   // namespace f4m_142168b90

// @f4 0x142168c10
namespace f4m_142168c10 {
// src: PC_PDB_2019 0x142168c10
class MemMgr_142168c10
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Free(void* p);
};

extern MemMgr_142168c10* DAT_146577eb0;

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			template <class T>
			class SPtr_142168c10
			{
			public:
				T* pObject;

				~SPtr_142168c10()
				{
					if (pObject != 0)
					{
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
			};

			class Array_142168c10
			{
			public:
				SPtr_142168c10<RefCountBaseGC<328> >* m_pData;
				unsigned __int64 m_uiSize;

				~Array_142168c10();
			};

			// src: PC_PDB_2019 0x142168c10
			Array_142168c10::~Array_142168c10()
			{
				SPtr_142168c10<RefCountBaseGC<328> >* pData = m_pData;
				unsigned __int64 uiCount = m_uiSize;
				SPtr_142168c10<RefCountBaseGC<328> >* p = &pData[uiCount - 1];
				if (uiCount != 0)
				{
					do
					{
						p->~SPtr_142168c10<RefCountBaseGC<328> >();
						--p;
					} while (--uiCount != 0);
				}

				MemMgr_142168c10& mgr = *DAT_146577eb0;
				mgr.Free(m_pData);
			}
		}
	}
}
}   // namespace f4m_142168c10

// @f4 0x142168c90
namespace f4m_142168c90 {
// src: PC_PDB_2019 0x142168c90
//
// Scaleform::ArrayDataBase::~ArrayDataBase drops a block of ActionScript
// references: it releases the elements from the last one back to the first and
// then hands the block back to the process-wide heap.

typedef unsigned __int64 UPInt;

namespace Scaleform
{
    // The interface of the process-wide heap the engine's containers hand their
    // blocks back to. Its twelfth entry is Free.
    struct HeapInterface
    {
        void* (*Entries[12])(void);
        void  (*Free)(void* self, void* p);   // +0x60
    };

    class Heap
    {
    public:
        HeapInterface* pVtbl;   // +0x00

        void Free(void* p)
        {
            pVtbl->Free(this, p);
        }
    };

    extern Heap* DAT_146577eb0;

    inline void MemFree(void* p)
    {
        DAT_146577eb0->Free(p);
    }

    // How an array grows: the block size it last reserved.
    struct ArrayDefaultPolicy
    {
        UPInt Capacity;   // +0x00
    };

    // The allocator an ActionScript array uses: the memory context the elements
    // of the container are handed out of.
    template <class T, int SID = 2>
    struct AllocatorLH
    {
    };

    // A dynamic array: its block, its element count and its growth policy.
    template <class T, class Allocator, class P = ArrayDefaultPolicy>
    class ArrayDataBase
    {
    public:
        T*    Data;    // +0x00
        UPInt Size;    // +0x08
        P     Policy;  // +0x10

        ~ArrayDataBase()
        {
            UPInt count = Size;
            T*    p     = Data;
            p += count - 1;
            while (count)
            {
                p->~T();
                --p;
                --count;
            }
            MemFree(Data);
        }
    };
}

namespace Scaleform { namespace GFx { namespace AS3 {

    template <unsigned Stat>
    class RefCountBaseGC
    {
    public:
        const void* vfptr;    // +0x00
        void*       unk08;    // +0x08
        void*       unk10;    // +0x10
        void*       unk18;    // +0x18
        unsigned    RefCount; // +0x20
        unsigned    unk24;    // +0x24

    private:
        void ReleaseInternal() const;
        template <class T> friend class SPtr;
    };

    namespace Instances { namespace fl
    {
        class XMLAttr : public RefCountBaseGC<328>
        {
        };
    }}

    // A counted reference to a garbage-collected object. A tagged pointer (low
    // bit set) names a static object and is only untagged; other objects lose a
    // reference and release themselves when they held the last one.
    template <class T>
    class SPtr
    {
    public:
        T* pObject;   // +0x00

        ~SPtr()
        {
            T* p = pObject;
            if (p)
            {
                if ((uintptr_t)p & 1)
                    pObject = (T*)((uintptr_t)p - 1);
                else if (p->RefCount & 0x3fffff)
                {
                    p->RefCount = p->RefCount - 1;
                    p->ReleaseInternal();
                }
            }
        }
    };

}}}

namespace Scaleform
{
    template class ArrayDataBase<GFx::AS3::SPtr<GFx::AS3::Instances::fl::XMLAttr>,
                                 AllocatorLH<GFx::AS3::SPtr<GFx::AS3::Instances::fl::XMLAttr>, 2>,
                                 ArrayDefaultPolicy>;
}
}   // namespace f4m_142168c90

// @f4 0x142168e30
namespace f4m_142168e30 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* DAT_146577eb0;

template <class T, int Stat>
struct AllocatorGH
{
    static void Free(void* address)
    {
        if (address)
            DAT_146577eb0->Free(address);
    }
};

struct ConstStringKey
{
    unsigned char m_pad[8];
};

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF;
    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetCachedEntry
{
public:
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

private:
    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
namespace Instances
{
namespace fl
{
typedef const ClassInfo* ClassInfoPtr;
typedef HashNode<ConstStringKey, ClassInfoPtr, int> ConstStringNode;
typedef HashsetCachedEntry<ConstStringNode, ConstStringNode::NodeHashF> ConstStringEntry;

template <class T>
class ConstStringHash
{
public:
    ~ConstStringHash();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        ConstStringEntry* Entries() { return reinterpret_cast<ConstStringEntry*>(this + 1); }
    };

    TableType* pTable;
};

// src: PC_PDB_2019 0x142168e30
template <>
ConstStringHash<ClassInfoPtr>::~ConstStringHash()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorGH<ClassInfoPtr, 2>::Free(pTable);
        pTable = 0;
    }
}
}
}
}
}
}
}   // namespace f4m_142168e30

// @f4 0x142168ed0
namespace f4m_142168ed0 {
struct Node_142168ed0
{
    uint32_t flags;              
    uint8_t unk04[28];           
};

struct Holder_142168ed0
{
    Node_142168ed0 first;        
    Node_142168ed0 second;       
};
void FUN_1420c6b30(uint32_t*);
void FUN_1420c6890(uint32_t*);

static inline void processNode_142168ed0(Node_142168ed0* node)
{
    uint32_t flags = node->flags;
    if ((int32_t)(flags & 0x1F) > 9)
    {
        if ((uint8_t)(flags >> 9) & 1)
            FUN_1420c6b30((uint32_t*)node);
        else
            FUN_1420c6890((uint32_t*)node);
    }
}

void FUN_142168ed0(Holder_142168ed0* holder)
{
    processNode_142168ed0(&holder->second);
    processNode_142168ed0(&holder->first);
}
}   // namespace f4m_142168ed0

// @f4 0x142168f60
namespace f4m_142168f60 {
// src: PC_PDB_2019 0x142168f60
// Scaleform Hash<ConstStringKey, const ClassInfo*>::~Hash: marks every used entry empty, frees the table through the
// global heap and leaves the hash without a table.

namespace Scaleform
{
class String
{
public:
    static unsigned __int64 BernsteinHashFunction(const void* pdataIn, unsigned __int64 size,
                                                  unsigned __int64 seed = 5381);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;

namespace Instances
{
namespace fl
{
struct ConstStringKey
{
    const char* pStr;
};

class ConstStringHashFn
{
public:
    unsigned __int64 operator()(const ConstStringKey& key) const
    {
        return String::BernsteinHashFunction(key.pStr, strlen(key.pStr));
    }
};
}
}
}
}

// TYPES}

class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

template <class T, int SID>
struct AllocatorGH
{
    static void Free(void* p)
    {
        if (p)
            DAT_146577eb0->Free(p);
    }
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;

        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
        NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) {}

        unsigned __int64 GetHash() const { return HashF()(*pFirst); }
        operator const C&() const { return *pFirst; }
    };

    struct NodeHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return data.GetHash();
        }
    };

    struct NodeAltHashF
    {
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    ~HashSetBase() { Clear(); }

    void Clear()
    {
        if (pTable)
        {
            unsigned __int64 i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Clear();
            }
            Allocator::Free(pTable);
            pTable = 0;
        }
    }

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const unsigned __int64 hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    template <class CRef>
    void add(void* pmemAddr, const CRef& key, unsigned __int64 hashValue);

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;

    template <class CRef>
    void Add(const CRef& key)
    {
        BaseType::Add(this, key);
    }
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    ~Hash();

    Container mHash;
};

// TYPEDEFS{
typedef GFx::AS3::Instances::fl::ConstStringKey AddKey;
typedef const GFx::AS3::ClassInfo* AddValue;
typedef GFx::AS3::Instances::fl::ConstStringHashFn AddHashF;
typedef AllocatorGH<AddKey, 328> AddAllocator;
// }TYPEDEFS
typedef HashNode<AddKey, AddValue, AddHashF> AddNode;
typedef HashsetCachedNodeEntry<AddNode, AddNode::NodeHashF> AddEntry;
typedef HashSet<AddNode, AddNode::NodeHashF, AddNode::NodeAltHashF, AddAllocator, AddEntry> AddSet;

template <>
Hash<AddKey, AddValue, AddHashF, AddAllocator, AddNode, AddEntry, AddSet>::~Hash()
{
}
}
}   // namespace f4m_142168f60
