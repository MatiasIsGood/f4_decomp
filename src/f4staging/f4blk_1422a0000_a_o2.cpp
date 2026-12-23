// src/f4staging/f4blk_1422a0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422aa040
namespace f4m_1422aa040 {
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
void FUN_14206bcd0(void*, int);

void* FUN_1422aa040(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422aa040

// @f4 0x1422aa080
namespace f4m_1422aa080 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* DAT_146577eb0;
extern "C" void FUN_1420c6790(RCntPtr* p);
extern "C" void FUN_14206e3c0(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1422aa080(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            FUN_1420c6790(p);
        }
    }
    FUN_14206e3c0(self);
    if (flags & 1) {
        DAT_146577eb0->Free(self);
    }
    return self;
}
}   // namespace f4m_1422aa080

// @f4 0x1422aa0f0
namespace f4m_1422aa0f0 {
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
void FUN_14206bcd0(void*, int);

void* FUN_1422aa0f0(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422aa0f0

// @f4 0x1422aa130
namespace f4m_1422aa130 {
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
void FUN_14206ba40(void*, int);

void* FUN_1422aa130(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422aa130

// @f4 0x1422aa170
namespace f4m_1422aa170 {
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
void FUN_14206c290(void*, int);

void* FUN_1422aa170(void* apArg1, int apArg2)
{
    FUN_14206c290(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422aa170

// @f4 0x1422aa1b0
namespace f4m_1422aa1b0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* DAT_146577eb0;
extern "C" void FUN_1420c6790(RCntPtr* p);
extern "C" void FUN_14206e3c0(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1422aa1b0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            FUN_1420c6790(p);
        }
    }
    FUN_14206e3c0(self);
    if (flags & 1) {
        DAT_146577eb0->Free(self);
    }
    return self;
}
}   // namespace f4m_1422aa1b0

// @f4 0x1422aa220
namespace f4m_1422aa220 {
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
void FUN_14206bcd0(void*, int);

void* FUN_1422aa220(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422aa220

// @f4 0x1422aa260
namespace f4m_1422aa260 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* DAT_146577eb0;
extern "C" void FUN_1420c6790(RCntPtr* p);
extern "C" void FUN_14206e3c0(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1422aa260(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            FUN_1420c6790(p);
        }
    }
    FUN_14206e3c0(self);
    if (flags & 1) {
        DAT_146577eb0->Free(self);
    }
    return self;
}
}   // namespace f4m_1422aa260

// @f4 0x1422aa2d0
namespace f4m_1422aa2d0 {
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
void FUN_14206bcd0(void*, int);

void* FUN_1422aa2d0(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422aa2d0

// @f4 0x1422aa5e0
namespace f4m_1422aa5e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    void* m48; // +0x48
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    void* m58; // +0x58
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4b40[];
Object* FUN_142080150(void*, void*);
void FUN_142166f40(Object*, void*);

void* FUN_1422aa5e0(Object2* apArg1, void* apArg2)
{
    Object* result = FUN_142080150(apArg2, apArg2);
    if (result != 0)
    {
        FUN_142166f40(result, apArg2);
        result->m40 = 0;
        result->m0 = DAT_142ee4b40;
        apArg1->m0 = result;
        result->m48 = 0;
        result->m50 = 0;
        result->m58 = 0;
        return apArg1;
    }
    apArg1->m0 = result;
    return apArg1;
}
}   // namespace f4m_1422aa5e0

// @f4 0x1422aa660
namespace f4m_1422aa660 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee48f0[];
Object2* FUN_142080150(void*, void*);
void FUN_142166f40(Object2*, void*);

void* FUN_1422aa660(Object* apArg1, void* apArg2)
{
    Object2* result = FUN_142080150(apArg2, apArg2);
    if (result != 0)
    {
        FUN_142166f40(result, apArg2);
        apArg1->m0 = result;
        result->m0 = DAT_142ee48f0;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1422aa660

// @f4 0x1422aa6d0
namespace f4m_1422aa6d0 {
// src: PC_PDB_2019 0x1422aa6d0 (declaration types; members are read and written at byte offsets)

struct VM1422aa6d0;
struct Domain1422aa6d0 { uint8_t pad00[0x20]; uint32_t RefCount; void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffffu; } };
struct Traits1422aa6d0 {
    uint8_t pad00[0x80];
    VM1422aa6d0* pVM;
    VM1422aa6d0& GetVM() const { return *pVM; }
};
extern const void* const DAT_142ee3d50[];
Domain1422aa6d0* FUN_1420a6360(VM1422aa6d0&) throw();
uint8_t* FUN_142080150(uint8_t*);
void FUN_142166f40(void*, uint8_t*) throw();

struct Base1422aa6d0 {
    const void* vt;
    uint8_t pad08[0x20];
    Traits1422aa6d0* pTraits;
    uint8_t pad30[0x10];
    Base1422aa6d0(uint8_t* t) { FUN_142166f40(this, t); }
    Traits1422aa6d0& GetTraits() const { return *pTraits; }
    VM1422aa6d0& GetVM() const { return GetTraits().GetVM(); }
};
struct Obj1422aa6d0 : Base1422aa6d0 {
    Domain1422aa6d0* VMDomain;
    Obj1422aa6d0(uint8_t* t) : Base1422aa6d0(t) {
        vt = DAT_142ee3d50;
        VMDomain = FUN_1420a6360(GetVM());
        if (VMDomain) VMDomain->AddRef();
    }
};

uint8_t* FUN_1422aa6d0(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    Obj1422aa6d0* r0 = new (FUN_142080150(a2)) Obj1422aa6d0(a2);
    *(Obj1422aa6d0**)(a1) = r0;
    return a1;
}
}   // namespace f4m_1422aa6d0

// @f4 0x1422aa770
namespace f4m_1422aa770 {
// src: PC_PDB_2019 0x1422aa770 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142ee3d50[];
uint8_t* FUN_142080150(uint8_t*);
uint8_t* FUN_1420a6360(uint8_t*);
void FUN_1420be0d0(uint8_t*, uint8_t*);
void FUN_142166f40(uint8_t*, uint8_t*);

void FUN_1422aa770(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* r0;
    uint64_t t1;
    uint64_t t2;
    uint8_t* r3;
    r0 = FUN_142080150(a2);
    if (((uint64_t)r0 != (uint64_t)0)) {
        FUN_142166f40(r0, a2);
        *(uint64_t*)(r0) = (uint64_t)DAT_142ee3d50;
        t1 = *(uint64_t*)(r0 + 0x28);
        t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x80);
        r3 = FUN_1420a6360((uint8_t*)t2);
        *(uint64_t*)(r0 + 0x40) = (uint64_t)r3;
        if (((uint64_t)r3 != (uint64_t)0)) {
            *(uint32_t*)(r3 + 0x20) = ((*(uint32_t*)(r3 + 0x20) + 1) & 0x8fbfffffu);
            v0 = r3;
        } else {
            v0 = 0;
        }
        v1 = r0;
        v2 = v0;
    } else {
        v1 = 0;
        v2 = 0;
    }
    FUN_1420be0d0(a1, v1);
}
}   // namespace f4m_1422aa770

// @f4 0x1422aa7f0
namespace f4m_1422aa7f0 {
struct Object;

struct Object
{
    void* __restrict m0; // +0x0
    int8_t pad8[0x38];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    void* m48; // +0x48
    unsigned char m50; // +0x50
    bool pad51[0x7];
    void* m58; // +0x58
};

extern unsigned char DAT_142ee4b40[];
Object* FUN_142080150(void*, void*, void*);
void FUN_1420be0d0(void*, Object*);
void* FUN_142166f40(Object*, void*) throw();
void FUN_1422aa7f0(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(FUN_142080150(apArg3, apArg2, apArg3));
    Object* value4;
    if (result != 0)
    {
        FUN_142166f40(result, apArg3);
        result->m40 = 0;
        result->m0 = DAT_142ee4b40;
        (&result->m48)[0] = 0;
        (&result->m50)[0] = 0;
        result->m58 = 0;
        value4 = result;
    }
    else
    {
        value4 = 0;
    }
    FUN_1420be0d0(apArg2, value4);
}
}   // namespace f4m_1422aa7f0

// @f4 0x1422aa860
namespace f4m_1422aa860 {
extern unsigned char DAT_142ee48f0[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* FUN_142080150(void* source);
void FUN_142166f40(CreatedObject* object, void* source);
void* FUN_1420be0d0(void* output, CreatedObject* object);

void* FUN_1422aa860(void* object, void* output, void* source)
{
    CreatedObject* created = FUN_142080150(source);
    if (created != NULL)
    {
        FUN_142166f40(created, source);
        created->unknown000 = DAT_142ee48f0;
    }
    else
    {
        created = NULL;
    }
    return FUN_1420be0d0(output, created);
}
}   // namespace f4m_1422aa860

// @f4 0x1422aa900
namespace f4m_1422aa900 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void FUN_1420c6790(RCntPtr* p);

RCntPtr** target_1422aa900(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                FUN_1420c6790(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_1422aa900

// @f4 0x1422aa970
namespace f4m_1422aa970 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_1421a0220(void*);

void FUN_1422aa970(Object* apArg1)
{
    FUN_1421a0220(&apArg1->m40);
}
}   // namespace f4m_1422aa970

// @f4 0x1422aa980
namespace f4m_1422aa980 {
void FUN_1420c6790(void);

uint64_t* FUN_1422aa980(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_1422aa980

// @f4 0x1422aaa00
namespace f4m_1422aaa00 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Classes {
namespace fl_system {

class Capabilities
{
public:
    void avHardwareDisableGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method class_::Capabilities::avHardwareDisableGet() is not implemented"
void Capabilities::avHardwareDisableGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method class_::Capabilities::avHardwareDisableGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422aaa00

// @f4 0x1422aaba0
namespace f4m_1422aaba0 {
// src: PC_PDB_2019 0x1422aaba0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142ee3d50[];
uint8_t* FUN_142080150(uint8_t*);
uint8_t* FUN_1420a6360(uint8_t*);
uint8_t* FUN_1421a0220(uint8_t*, uint8_t*);
void FUN_1420c6790(uint8_t*);
void FUN_142166f40(uint8_t*, uint8_t*);

void FUN_1422aaba0(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint64_t t0;
    uint64_t t1;
    uint8_t* r2;
    uint64_t t3;
    uint64_t t4;
    uint8_t* r5;
    uint64_t t6;
    uint64_t t7;
    uint64_t t8;
    uint64_t t9;
    uint64_t t10;
    t0 = *(uint64_t*)(self + 0x28);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0xc8);
    r2 = FUN_142080150((uint8_t*)t1);
    if (((uint64_t)r2 != (uint64_t)0)) {
        FUN_142166f40(r2, (uint8_t*)t1);
        *(uint64_t*)(r2) = (uint64_t)DAT_142ee3d50;
        t3 = *(uint64_t*)(r2 + 0x28);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x80);
        r5 = FUN_1420a6360((uint8_t*)t4);
        *(uint64_t*)(r2 + 0x40) = (uint64_t)r5;
        if (((uint64_t)r5 != (uint64_t)0)) {
            *(uint32_t*)(r5 + 0x20) = ((*(uint32_t*)(r5 + 0x20) + 1) & 0x8fbfffffu);
            v0 = r5;
        } else {
            v0 = 0;
        }
        v1 = v0;
        v2 = r2;
    } else {
        v1 = 0;
        v2 = 0;
    }
    t6 = *(uint64_t*)(a1);
    if (((uint64_t)v2 != t6)) {
        if ((t6 != (uint64_t)0)) {
            if (((uint8_t)((uint8_t)t6 & (uint8_t)0x1) != (uint8_t)0x0)) {
                *(uint64_t*)(a1) = (t6 + 0xffffffffffffffffull);
            } else {
                if (((*(uint32_t*)((uint8_t*)(uint8_t*)t6 + 0x20) & 0x3fffff) != 0)) {
                    *(uint32_t*)((uint8_t*)(uint8_t*)t6 + 0x20) = (*(uint32_t*)((uint8_t*)(uint8_t*)t6 + 0x20) - 1);
                    FUN_1420c6790((uint8_t*)t6);
                }
            }
        }
        *(uint64_t*)(a1) = (uint64_t)v2;
    }
    t7 = *(uint64_t*)(self + 0x28);
    t8 = *(uint64_t*)(a1);
    t9 = *(uint64_t*)((uint8_t*)(uint8_t*)t7 + 0x80);
    t10 = *(uint64_t*)((uint8_t*)(uint8_t*)t9 + 0x1a0);
    FUN_1421a0220((uint8_t*)(t8 + (uint64_t)0x40), (uint8_t*)t10);
}
}   // namespace f4m_1422aaba0

// @f4 0x1422aac80
namespace f4m_1422aac80 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_system { class SecurityDomain; }
}

namespace Classes {
namespace fl_system {

class SecurityDomain
{
public:
    void currentDomainGet(SPtr<Instances::fl_system::SecurityDomain>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method class_::SecurityDomain::currentDomainGet() is not implemented"
void SecurityDomain::currentDomainGet(SPtr<Instances::fl_system::SecurityDomain>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method class_::SecurityDomain::currentDomainGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422aac80

// @f4 0x1422aacb0
namespace f4m_1422aacb0 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Classes {
namespace fl_system {

class IME
{
public:
    void doConversion(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method class_::IME::doConversion() is not implemented"
void IME::doConversion(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method class_::IME::doConversion() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422aacb0

// @f4 0x1422aaf10
namespace f4m_1422aaf10 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1422aaf10;
struct Object2_1422aaf10;
struct Object3_1422aaf10;
struct Object4_1422aaf10;
struct Object5_1422aaf10;

struct Object_1422aaf10
{
    uint8_t pad0[0x28];
    Object2_1422aaf10* m28; // +0x28
};

struct Object2_1422aaf10
{
    uint8_t pad0[0x80];
    Object3_1422aaf10* m80; // +0x80
};

struct Object3_1422aaf10
{
    uint8_t pad0[0x2d0];
    Object4_1422aaf10* m2d0; // +0x2d0
};

struct Object4_1422aaf10
{
    uint8_t pad0[0x10];
    Object5_1422aaf10* m10; // +0x10
};

struct Object5_1422aaf10
{
    uint8_t pad0[0x2f80];
    int m2f80; // +0x2f80
};


void* FUN_1422aaf10(Object_1422aaf10* apArg1)
{
    void* value = apArg1->m28->m80->m2d0;
    apArg1->m28->m80->m2d0->m10->m2f80 |= 0x200000;
    return value;
}
}   // namespace f4m_1422aaf10

// @f4 0x1422aaf40
namespace f4m_1422aaf40 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1422aaf40;
struct Object2_1422aaf40;
struct Object3_1422aaf40;
struct Object4_1422aaf40;

struct Object_1422aaf40
{
    uint8_t pad0[0x28];
    Object2_1422aaf40* m28; // +0x28
};

struct Object2_1422aaf40
{
    uint8_t pad0[0x80];
    Object3_1422aaf40* m80; // +0x80
};

struct Object3_1422aaf40
{
    uint8_t pad0[0x18];
    Object4_1422aaf40* m18; // +0x18
};

struct Object4_1422aaf40
{
    uint8_t pad0[0xe0];
    int me0; // +0xe0
};


void* FUN_1422aaf40(Object_1422aaf40* apArg1)
{
    void* value = apArg1->m28->m80->m18;
    apArg1->m28->m80->m18->me0 = 0x28;
    return value;
}
}   // namespace f4m_1422aaf40
