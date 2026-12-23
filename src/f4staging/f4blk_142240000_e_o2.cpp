// src/f4staging/f4blk_142240000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14224e040
namespace f4m_14224e040 {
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

Traits* target_14224e040(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224e040

// @f4 0x14224e0b0
namespace f4m_14224e0b0 {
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

void* FUN_14224e0b0(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224e0b0

// @f4 0x14224e0f0
namespace f4m_14224e0f0 {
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

Traits* target_14224e0f0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224e0f0

// @f4 0x14224e160
namespace f4m_14224e160 {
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

void* FUN_14224e160(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224e160

// @f4 0x14224e1a0
namespace f4m_14224e1a0 {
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

Traits* target_14224e1a0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224e1a0

// @f4 0x14224e210
namespace f4m_14224e210 {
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

void* FUN_14224e210(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224e210

// @f4 0x14224e250
namespace f4m_14224e250 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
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
void FUN_14206c290(void*);
void FUN_14210ecb0(void*, int);

void* FUN_14224e250(Object* apArg1, int apArg2)
{
    if (apArg1->m48 != 0)
    {
        FUN_14210ecb0(apArg1->m48, apArg2);
    }
    FUN_14206c290(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224e250

// @f4 0x14224e2a0
namespace f4m_14224e2a0 {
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

Traits* target_14224e2a0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224e2a0

// @f4 0x14224e310
namespace f4m_14224e310 {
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

Traits* target_14224e310(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224e310

// @f4 0x14224e380
namespace f4m_14224e380 {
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

Traits* target_14224e380(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224e380

// @f4 0x14224e3f0
namespace f4m_14224e3f0 {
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

void* FUN_14224e3f0(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224e3f0

// @f4 0x14224e430
namespace f4m_14224e430 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    Object2* m70; // +0x70
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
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

extern Object3* DAT_146577eb0;
extern unsigned char DAT_142ede1f0[];
void FUN_1420c6790(void*, int);
void FUN_14224aa70(void*);

void* FUN_14224e430(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ede1f0;
    if (apArg1->m70 != 0)
    {
        if ((((unsigned __int64)apArg1->m70) & 1) != 0)
        {
            apArg1->m70 = (Object2*)((uint8_t*)apArg1->m70 - 1);
        }
        else
        {
            if ((apArg1->m70->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m70;
                apArg1->m70->m20 = apArg1->m70->m20 - 1;
                FUN_1420c6790(value2, apArg2);
            }
        }
    }
    FUN_14224aa70(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224e430

// @f4 0x14224e4b0
namespace f4m_14224e4b0 {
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

Traits* target_14224e4b0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224e4b0

// @f4 0x14224e520
namespace f4m_14224e520 {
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

void* FUN_14224e520(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224e520

// @f4 0x14224e560
namespace f4m_14224e560 {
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
void FUN_14224b9e0(void*, int);

void* FUN_14224e560(void* apArg1, int apArg2)
{
    FUN_14224b9e0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224e560

// @f4 0x14224e5a0
namespace f4m_14224e5a0 {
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

Traits* target_14224e5a0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224e5a0

// @f4 0x14224e610
namespace f4m_14224e610 {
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

void* FUN_14224e610(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224e610

// @f4 0x14224e650
namespace f4m_14224e650 {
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

Traits* target_14224e650(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224e650

// @f4 0x14224e6c0
namespace f4m_14224e6c0 {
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

void* FUN_14224e6c0(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224e6c0

// @f4 0x14224e700
namespace f4m_14224e700 {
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
void FUN_14224bbe0(void*, int);

void* FUN_14224e700(void* apArg1, int apArg2)
{
    FUN_14224bbe0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224e700

// @f4 0x14224e740
namespace f4m_14224e740 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct StageClassTraits;
struct Object2;
struct Object3;

struct StageClassTraits
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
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
    virtual void* vf12(void*);
};

extern Object3* DAT_146577eb0;
void* FUN_14206e3c0(void*);
void* FUN_1420c6790(void*, int);

// src: PC_PDB_2019 0x14224e740 (Scaleform::GFx::AS3::ClassTraits::fl_display::Stage scalar deleting destructor)
void* StageClassTraits_ScalarDeletingDestructor(StageClassTraits* self, int flags)
{
    if (self->mc8 != 0)
    {
        if ((((unsigned __int64)self->mc8) & 1) != 0)
        {
            self->mc8 = (Object2*)((uint8_t*)self->mc8 - 1);
        }
        else
        {
            if ((self->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = self->mc8;
                self->mc8->m20 = self->mc8->m20 - 1;
                FUN_1420c6790(value2, flags);
            }
        }
    }
    FUN_14206e3c0(self);
    if ((flags & 1) != 0)
    {
        DAT_146577eb0->vf12(self);
    }
    return self;
}
}   // namespace f4m_14224e740

// @f4 0x14224e7b0
namespace f4m_14224e7b0 {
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

void* FUN_14224e7b0(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224e7b0

// @f4 0x14224e7f0
namespace f4m_14224e7f0 {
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

void* FUN_14224e7f0(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224e7f0

// @f4 0x14224e830
namespace f4m_14224e830 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    Object2* m70; // +0x70
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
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

extern Object3* DAT_146577eb0;
extern unsigned char DAT_142edb760[];
void FUN_1420c6790(void*, int);
void FUN_14224aa70(void*);

void* FUN_14224e830(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142edb760;
    if (apArg1->m70 != 0)
    {
        if ((((unsigned __int64)apArg1->m70) & 1) != 0)
        {
            apArg1->m70 = (Object2*)((uint8_t*)apArg1->m70 - 1);
        }
        else
        {
            if ((apArg1->m70->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m70;
                apArg1->m70->m20 = apArg1->m70->m20 - 1;
                FUN_1420c6790(value2, apArg2);
            }
        }
    }
    FUN_14224aa70(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224e830

// @f4 0x14224e8b0
namespace f4m_14224e8b0 {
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

Traits* target_14224e8b0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224e8b0

// @f4 0x14224e920
namespace f4m_14224e920 {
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

void* FUN_14224e920(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224e920

// @f4 0x14224e960
namespace f4m_14224e960 {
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

Traits* target_14224e960(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224e960

// @f4 0x14224e9d0
namespace f4m_14224e9d0 {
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

void* FUN_14224e9d0(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224e9d0

// @f4 0x14224ea10
namespace f4m_14224ea10 {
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

Traits* target_14224ea10(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224ea10

// @f4 0x14224ea80
namespace f4m_14224ea80 {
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

void* FUN_14224ea80(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224ea80

// @f4 0x14224eac0
namespace f4m_14224eac0 {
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

Traits* target_14224eac0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224eac0

// @f4 0x14224eb30
namespace f4m_14224eb30 {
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

void* FUN_14224eb30(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224eb30

// @f4 0x14224ef30
namespace f4m_14224ef30 {
extern "C" const char DAT_142eb0500[];  // "flash.display.DisplayObject"

// Type layouts from the project's symbol data; offsets are the ones the code reads.
struct VMAppDomain;

struct VM {
    char pad0[0x1A0];
    VMAppDomain* CurrentDomain;
};

struct Traits {
    char pad0[0x80];
    VM* pVM;
};

struct DisplayObject {
    char pad0[0x6D];
    unsigned char AvmObjOffset;
    char pad6E[0x12];
};

struct AvmButton {
    char opaque;
};

struct StateObject {
    char pad0[0x60];
    DisplayObject* pLower;
};

struct Value {
    char pad0[0x10];
    StateObject* pState;
    char pad18[0x8];
};

struct SimpleButton {
    char pad0[0x28];
    Traits* pTraits;
    char pad30[0x30];
    DisplayObject* pDispObj;
    char pad68[0x38];
};

extern "C" bool FUN_1420b49a0(VM* vm, const Value& value, const char* typeName, VMAppDomain* domain);
extern "C" void FUN_1420d3be0(AvmButton* button, DisplayObject* object);
extern "C" void FUN_1420d0f70(AvmButton* button, DisplayObject* object);
extern "C" void FUN_1420cfb10(AvmButton* button, DisplayObject* object);
extern "C" void FUN_1420cfd30(AvmButton* button, DisplayObject* object);

extern "C" void FUN_14224ef30(SimpleButton* thisPtr, unsigned int argc, const Value* argv)
{
    AvmButton* hitButton = nullptr;

    if (argc >= 1 && FUN_1420b49a0(thisPtr->pTraits->pVM, argv[0], DAT_142eb0500, thisPtr->pTraits->pVM->CurrentDomain))
    {
        DisplayObject* state = argv[0].pState->pLower;
        DisplayObject* displayObject = thisPtr->pDispObj;
        FUN_1420d3be0(displayObject == nullptr ? nullptr : (AvmButton*)((char*)displayObject + (unsigned __int64)displayObject->AvmObjOffset * 4), state);
    }

    if (argc >= 2 && FUN_1420b49a0(thisPtr->pTraits->pVM, argv[1], DAT_142eb0500, thisPtr->pTraits->pVM->CurrentDomain))
    {
        DisplayObject* state = argv[1].pState->pLower;
        DisplayObject* displayObject = thisPtr->pDispObj;
        FUN_1420d0f70(displayObject == nullptr ? nullptr : (AvmButton*)((char*)displayObject + (unsigned __int64)displayObject->AvmObjOffset * 4), state);
    }

    if (argc >= 3 && FUN_1420b49a0(thisPtr->pTraits->pVM, argv[2], DAT_142eb0500, thisPtr->pTraits->pVM->CurrentDomain))
    {
        DisplayObject* state = argv[2].pState->pLower;
        DisplayObject* displayObject = thisPtr->pDispObj;
        FUN_1420cfb10(displayObject == nullptr ? nullptr : (AvmButton*)((char*)displayObject + (unsigned __int64)displayObject->AvmObjOffset * 4), state);
    }

    if (argc >= 4 && FUN_1420b49a0(thisPtr->pTraits->pVM, argv[3], DAT_142eb0500, thisPtr->pTraits->pVM->CurrentDomain))
    {
        DisplayObject* state = argv[3].pState->pLower;
        DisplayObject* displayObject = thisPtr->pDispObj;
        if (displayObject != nullptr)
            hitButton = (AvmButton*)((char*)displayObject + (unsigned __int64)displayObject->AvmObjOffset * 4);
        FUN_1420cfd30(hitButton, state);
    }
}
}   // namespace f4m_14224ef30
