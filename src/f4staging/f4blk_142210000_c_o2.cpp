// src/f4staging/f4blk_142210000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14221c060
namespace f4m_14221c060 {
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

void* FUN_14221c060(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c060

// @f4 0x14221c0a0
namespace f4m_14221c0a0 {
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

void* FUN_14221c0a0(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c0a0

// @f4 0x14221c0e0
namespace f4m_14221c0e0 {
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
void FUN_142219050(void*, int);

void* FUN_14221c0e0(void* apArg1, int apArg2)
{
    FUN_142219050(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c0e0

// @f4 0x14221c120
namespace f4m_14221c120 {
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

Traits* target_14221c120(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14221c120

// @f4 0x14221c190
namespace f4m_14221c190 {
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

void* FUN_14221c190(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c190

// @f4 0x14221c1d0
namespace f4m_14221c1d0 {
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

Traits* target_14221c1d0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14221c1d0

// @f4 0x14221c240
namespace f4m_14221c240 {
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

void* FUN_14221c240(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c240

// @f4 0x14221c280
namespace f4m_14221c280 {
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

Traits* target_14221c280(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14221c280

// @f4 0x14221c2f0
namespace f4m_14221c2f0 {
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

void* FUN_14221c2f0(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c2f0

// @f4 0x14221c330
namespace f4m_14221c330 {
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

void* FUN_14221c330(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c330

// @f4 0x14221c370
namespace f4m_14221c370 {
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
void FUN_142219d30(void*, int);

void* FUN_14221c370(void* apArg1, int apArg2)
{
    FUN_142219d30(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c370

// @f4 0x14221c3b0
namespace f4m_14221c3b0 {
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

Traits* target_14221c3b0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14221c3b0

// @f4 0x14221c420
namespace f4m_14221c420 {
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

void* FUN_14221c420(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c420

// @f4 0x14221c460
namespace f4m_14221c460 {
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

void* FUN_14221c460(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c460

// @f4 0x14221c4a0
namespace f4m_14221c4a0 {
struct Holder_142218d10;
struct Manager_14221b0b0;
struct RefCounted_14221eb10;

struct RefCounted_14221c4a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;   
};

struct Object_14221c4a0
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
    RefCounted_14221c4a0* unk60;   
    RefCounted_14221c4a0* unk68;   
};

struct Allocator_14221c4a0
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
    virtual void Free(void* object);   
};

extern Manager_14221b0b0* DAT_146577eb0;
void FUN_1421aca00(RefCounted_14221eb10*);
void FUN_142219050(Holder_142218d10*);

Object_14221c4a0* FUN_14221c4a0(Object_14221c4a0* object, int flags)
{
    RefCounted_14221c4a0* a = object->unk68;
    if (--a->refCount == 0)
        FUN_1421aca00(reinterpret_cast<RefCounted_14221eb10*>(a));

    RefCounted_14221c4a0* b = object->unk60;
    if (--b->refCount == 0)
        FUN_1421aca00(reinterpret_cast<RefCounted_14221eb10*>(b));

    FUN_142219050(reinterpret_cast<Holder_142218d10*>(object));

    if (flags & 1)
        (*reinterpret_cast<Allocator_14221c4a0**>(&DAT_146577eb0))->Free(object);

    return object;
}
}   // namespace f4m_14221c4a0

// @f4 0x14221c500
namespace f4m_14221c500 {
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

Traits* target_14221c500(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14221c500

// @f4 0x14221c570
namespace f4m_14221c570 {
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

void* FUN_14221c570(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c570

// @f4 0x14221c5b0
namespace f4m_14221c5b0 {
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

Traits* target_14221c5b0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14221c5b0

// @f4 0x14221c620
namespace f4m_14221c620 {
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

void* FUN_14221c620(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c620

// @f4 0x14221c660
namespace f4m_14221c660 {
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

void* FUN_14221c660(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c660

// @f4 0x14221c6a0
namespace f4m_14221c6a0 {
struct Heap_14221c6a0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // slot 12 (+0x60)  src: reasoned
};

struct ASStringNode_14221c6a0 {
    char pad[0x18];
    int RefCount;
    void FUN_1421aca00();   // ReleaseNode  src: PDB
};

struct ErrorEvent_14221c6a0 {
    char pad[0x60];
    ASStringNode_14221c6a0* pText;   // src: reasoned
    void FUN_142219050();   // Event::~Event  src: PDB
};

extern Heap_14221c6a0* DAT_146577eb0;   // src: reasoned

// src: PC_PDB_2019 0x14221c6a0
ErrorEvent_14221c6a0* FUN_14221c6a0(ErrorEvent_14221c6a0* self, unsigned flags) {
    ASStringNode_14221c6a0* node = self->pText;
    if (--node->RefCount == 0) {
        node->FUN_1421aca00();
    }
    self->FUN_142219050();
    if (flags & 1) {
        DAT_146577eb0->Free(self);
    }
    return self;
}
}   // namespace f4m_14221c6a0

// @f4 0x14221c6f0
namespace f4m_14221c6f0 {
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

Traits* target_14221c6f0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14221c6f0

// @f4 0x14221c760
namespace f4m_14221c760 {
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

void* FUN_14221c760(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c760

// @f4 0x14221c7a0
namespace f4m_14221c7a0 {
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

void* FUN_14221c7a0(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c7a0

// @f4 0x14221c7e0
namespace f4m_14221c7e0 {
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
void FUN_142219050(void*, int);

void* FUN_14221c7e0(void* apArg1, int apArg2)
{
    FUN_142219050(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c7e0

// @f4 0x14221c820
namespace f4m_14221c820 {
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

Traits* target_14221c820(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14221c820

// @f4 0x14221c890
namespace f4m_14221c890 {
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

void* FUN_14221c890(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c890

// @f4 0x14221c8d0
namespace f4m_14221c8d0 {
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

void* FUN_14221c8d0(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c8d0

// @f4 0x14221c980
namespace f4m_14221c980 {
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

Traits* target_14221c980(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14221c980

// @f4 0x14221c9f0
namespace f4m_14221c9f0 {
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

void* FUN_14221c9f0(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221c9f0

// @f4 0x14221ca30
namespace f4m_14221ca30 {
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

void* FUN_14221ca30(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221ca30

// @f4 0x14221ca70
namespace f4m_14221ca70 {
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
void FUN_142219050(void*, int);

void* FUN_14221ca70(void* apArg1, int apArg2)
{
    FUN_142219050(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14221ca70

// @f4 0x14221cab0
namespace f4m_14221cab0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) throw() : Result(r) {}
    bool Result;
};

class StringManager;

class Value
{
public:
    void Assign(const Value& other);
    CheckResult ToStringValue(StringManager& sm);

    int GetKind() const { return Flags & 0x1f; }
    bool IsNullObject() const
    {
        int kind = GetKind();
        return ((kind >= 12 && kind <= 15) || kind == 10) && pObject == 0;
    }

    unsigned long Flags;        // 0x00
    char pad04[4];
    void* Bonus;                // 0x08
    void* pObject;              // 0x10
    void* pExtra;               // 0x18
};

struct VM_14221cab0
{
    char pad00[0x10];
    StringManager* pStringManager;      // 0x10
};

struct Traits_14221cab0
{
    char pad00[0x80];
    VM_14221cab0* pVM;                  // 0x80
};

namespace Instances {
namespace fl {
class Object
{
public:
    virtual ~Object();
    char pad08[0x20];
    Traits_14221cab0* pTraits;          // 0x28
    char pad30[0x10];
};
}
namespace fl_events {

class Event : public fl::Object
{
protected:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);
    char pad40[0x20];
};

class AppLifecycleEvent : public Event
{
protected:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);
public:
    Value Status;                       // 0x60
};

// src: PC_PDB_2019 0x14221cab0
void AppLifecycleEvent::AS3Constructor(unsigned int argc, const Value* argv)
{
    Event::AS3Constructor(argc, argv);
    VM_14221cab0* vm = pTraits->pVM;
    if (argc >= 4)
    {
        Status.Assign(argv[3]);
        if (!argv[3].IsNullObject())
            Status.ToStringValue(*vm->pStringManager);
    }
}

}}}}}
}   // namespace f4m_14221cab0

// @f4 0x14221cb30
namespace f4m_14221cb30 {
struct SourceObject_14221cea0;
struct TargetObject_14221cea0;

struct SourceData_14221cb30
{
    uint8_t unk00[0x60];
    uint32_t flags;          
    uint8_t unk64[0x0c];
    uint64_t value;          
};

struct TargetData_14221cb30
{
    uint8_t unk00[0x68];
    uint32_t field68;        
};
void FUN_14221cb90(SourceObject_14221cea0*,uint32_t,TargetObject_14221cea0*);

void FUN_14221cb30(TargetData_14221cb30* target, uint32_t count, SourceData_14221cb30* source)
{
    FUN_14221cb90((SourceObject_14221cea0*)target, count, (TargetObject_14221cea0*)source);

    if (count < 4)
        return;

    uint32_t kind = source->flags & 0x1f;

    if (kind - 0xc <= 3 || kind == 0xa)
    {
        if (source->value == 0)
            return;
    }

    if (kind - 2 <= 1)
        target->field68 = (uint32_t)source->value;
}
}   // namespace f4m_14221cb30

// @f4 0x14221cb90
namespace f4m_14221cb90 {
struct Shared_14221cb90 {
    char pad[0x18];
    int refCount;
};

struct Temp_14221cb90 {
    void* pad0;
    Shared_14221cb90* shared;
};

Temp_14221cb90* FUN_14205fb80(Temp_14221cb90* out, int id, void* arg);
void FUN_1420d83e0(void* arg, Temp_14221cb90* text);
void FUN_1421aca00(Shared_14221cb90* shared);

namespace Scaleform { namespace GFx {

class ASString
{
public:
    void* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

class Value
{
public:
    CheckResult Convert2String(ASString& result) const;
    bool Convert2Boolean() const;
    char pad[0x20];
};

struct Services_14221cb90 {
    char pad[0x80];
    void* settings;
};

namespace Instances { namespace fl {

class Object
{
public:
    virtual ~Object();
    char pad08[0x20];
    Services_14221cb90* services;   // 0x28
    char pad30[0x10];
};

}

namespace fl_events {

class Event : public fl::Object
{
protected:
    // src: PC_PDB_2019 0x14221cb90
    virtual void AS3Constructor(unsigned int argc, const Value* argv);

public:
    ASString Type;          // 0x40
    void* CurrentTarget;    // 0x48
    void* Target;           // 0x50
    unsigned int Phase;     // 0x58
    bool Bubbles : 1;       // 0x5c
    bool Cancelable : 1;
};

void Event::AS3Constructor(unsigned int argc, const Value* argv)
{
    if (argc < 1)
    {
        void* settings = services->settings;
        Temp_14221cb90 temp;
        FUN_1420d83e0(settings, FUN_14205fb80(&temp, 0x427, settings));
        Shared_14221cb90* shared = temp.shared;
        if (--shared->refCount == 0)
            FUN_1421aca00(shared);
        return;
    }
    argv[0].Convert2String(Type);
    if (argc >= 2)
        Bubbles = argv[1].Convert2Boolean();
    if (argc >= 3)
        Cancelable = argv[2].Convert2Boolean();
}

}}}}}
}   // namespace f4m_14221cb90

// @f4 0x14221cc50
namespace f4m_14221cc50 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    Object4* m28; // +0x28
    uint8_t pad30[0x30];
    unsigned char m60; // +0x60
    uint8_t pad61[0x3];
    int m64; // +0x64
    Object2* m68; // +0x68
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    uint8_t pad61[0xf];
    void* m70; // +0x70
    uint8_t pad78[0x8];
    unsigned char m80; // +0x80
    uint8_t pad81[0x1f];
    unsigned char ma0; // +0xa0
};

struct Object4
{
    uint8_t pad0[0x80];
    Object5* m80; // +0x80
};

struct Object5
{
    uint8_t pad0[0x1a0];
    void* m1a0; // +0x1a0
};

struct StackObj48
{
};

unsigned char FUN_142086f10(void*);
void* FUN_142088350(void*, void*, void*);
unsigned char FUN_1420b49a0(void*, void*, const char*, void*);
void* FUN_1420c6790(void*);
void* FUN_14221cb90(void*, int, void*);
void* FUN_142225450(void*, void*);

void FUN_14221cc50(Object* apArg1, int apArg2, Object3* apArg3)
{
    int tmp;
    StackObj48 tmp2;
    FUN_14221cb90(apArg1, apArg2, apArg3);
    if ((unsigned int)apArg2 >= 4)
    {
        if (apArg1->m68 != 0)
        {
            if ((((unsigned __int64)apArg1->m68) & 1) != 0)
            {
                apArg1->m68 = (Object2*)((uint8_t*)apArg1->m68 - 1);
            }
            else
            {
                if ((apArg1->m68->m20 & 0x3fffff) != 0)
                {
                    void* value3 = apArg1->m68;
                    apArg1->m68->m20 = apArg1->m68->m20 - 1;
                    FUN_1420c6790(value3);
                }
            }
            apArg1->m68 = 0;
        }
        void* value8 = apArg3->m70;
        if (apArg3->m70 != 0)
        {
            void* value5 = apArg3->m70;
            unsigned char result3 = FUN_1420b49a0(apArg1->m28->m80, &apArg3->m60, "flash.display.InteractiveObject", apArg1->m28->m80->m1a0);
            if (result3 != 0)
            {
                FUN_142225450(&apArg1->m68, value5);
            }
            value8 = value5;
        }
    }
    if ((unsigned int)apArg2 >= 5)
    {
        unsigned char result5 = FUN_142086f10(&apArg3->m80);
        apArg1->m60 = result5;
    }
    if ((unsigned int)apArg2 >= 6)
    {
        FUN_142088350(&apArg3->ma0, &tmp2, &tmp);
        apArg1->m64 = tmp;
    }
}
}   // namespace f4m_14221cc50

// @f4 0x14221cea0
namespace f4m_14221cea0 {
struct SourceObject_14221cea0
{
    void* unk00;                     
    void* unk08;                     
    void* unk10;                     
    void* unk18;                     
    void* unk20;                     
    void* unk28;                     
    void* unk30;                     
    void* unk38;                     
    void* unk40;                     
    void* unk48;                     
    void* unk50;                     
    void* unk58;                     
    void* unk60;                     
    void* unk68;                     
    void* unk70;                     
};

struct TargetObject_14221cea0
{
    void* unk00;                     
    void* unk08;                     
    void* unk10;                     
    void* unk18;                     
    void* unk20;                     
    void* unk28;                     
    void* unk30;                     
    void* unk38;                     
    void* unk40;                     
    void* unk48;                     
    void* unk50;                     
    void* unk58;                     
    void* unk60;                     
};

void FUN_14221cb90(SourceObject_14221cea0* source, uint32_t count, TargetObject_14221cea0* target);
void FUN_142087920(void* targetData, uint32_t* result, void* sourceData);

void FUN_14221cea0(SourceObject_14221cea0* source, uint32_t count, TargetObject_14221cea0* target)
{
    FUN_14221cb90(source, count, target);

    if (count >= 4)
    {
        uint32_t result;
        FUN_142087920(&target->unk60, &result, &source->unk70);
    }
}
}   // namespace f4m_14221cea0

// @f4 0x14221cef0
namespace f4m_14221cef0 {
// src: PC_PDB_2019 0x14221cef0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, virtual slots)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (header helper PixelsToTwips)
        template <class T> T PixelsToTwips(T value);

        template <>
        inline double PixelsToTwips<double>(double value)
        {
            return value * 20.0;
        }
    }

    namespace GFx
    {
        namespace AS3
        {
            class Object;
            class VMAppDomain;

            // src: PDB 1.10.155 (member, constructor, destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}

                bool Result;
            };

            // src: PDB 1.10.155 (members, Number, GetObject, conversions)
            class Value
            {
            public:
                typedef double Number;

                Object* GetObject() const { return VObj; }

                CheckResult Convert2Number(Number& result) const;
                CheckResult Convert2Int32(long& result) const;
                bool Convert2Boolean() const;

                unsigned long Flags;
                uint8_t unknown004[0xc];
                Object* VObj;
                uint8_t unknown018[0x8];
            };

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, members, AddRef, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                void AddRef() const { RefCount = (RefCount + 1) & 0x8fbfffff; }
                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            template <class T> class SPtr;

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<VMAppDomain>
            {
            public:
                VMAppDomain& operator*() const { return *pObject; }

                VMAppDomain* pObject;
            };

            // src: PDB 1.10.155 (members, IsOfType, GetCurrentAppDomain)
            class VM
            {
            public:
                bool IsOfType(const Value& value, const char* typeName, VMAppDomain& domain);

                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

                uint8_t unknown000[0x1a0];
                SPtr<VMAppDomain> CurrentDomain;
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<Traits>
            {
            public:
                Traits& operator*() const { return *pObject; }

                Traits* pObject;
            };

            // src: PDB 1.10.155 (base, slots, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknownVirtual030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void AS3Constructor(unsigned int argc, const Value* argv);

                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_display
                {
                    class InteractiveObject : public fl::Object
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (member, operator=, SetPtr, Release)
            template <>
            class SPtr<Instances::fl_display::InteractiveObject>
            {
            public:
                SPtr& operator=(Instances::fl_display::InteractiveObject* p) { return SetPtr(p); }

                SPtr& SetPtr(Instances::fl_display::InteractiveObject* p)
                {
                    if (p != pObject)
                    {
                        if (p)
                        {
                            p->AddRef();
                        }
                        Release();
                        pObject = p;
                    }
                    return *this;
                }

                void Release()
                {
                    if (pObject)
                    {
                        // a tagged pointer holds no reference
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<Instances::fl_display::InteractiveObject*>(
                                reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                mutable Instances::fl_display::InteractiveObject* pObject;
            };

            namespace Instances
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, members, AS3Constructor)
                    class Event : public fl::Object
                    {
                    protected:
                        virtual void AS3Constructor(unsigned int argc, const Value* argv);

                    public:
                        uint8_t unknown040[0x1c];
                        bool Bubbles : 1;
                    };

                    // src: PDB 1.10.155 (base, members, AS3Constructor)
                    class MouseEvent : public Event
                    {
                    protected:
                        virtual void AS3Constructor(unsigned int argc, const Value* argv);

                    public:
                        int Delta;
                        SPtr<fl_display::InteractiveObject> RelatedObj;
                        double LocalX;
                        double LocalY;
                        unsigned int ButtonsMask;
                        bool AltKey;
                        bool CtrlKey;
                        bool ShiftKey;
                    };

                    void MouseEvent::AS3Constructor(unsigned int argc, const Value* argv)
                    {
                        Event::AS3Constructor(argc, argv);

                        if (argc < 2)
                        {
                            // a mouse event bubbles by default
                            Bubbles = true;
                        }
                        if (argc >= 4)
                        {
                            Value::Number v;
                            argv[3].Convert2Number(v).DoNotCheck();
                            LocalX = Render::PixelsToTwips(v);
                        }
                        if (argc >= 5)
                        {
                            Value::Number v;
                            argv[4].Convert2Number(v).DoNotCheck();
                            LocalY = Render::PixelsToTwips(v);
                        }
                        if (argc >= 6)
                        {
                            RelatedObj = 0;
                            AS3::Object* related = argv[5].GetObject();
                            if (related)
                            {
                                if (GetVM().IsOfType(argv[5], "flash.display.InteractiveObject", GetVM().GetCurrentAppDomain()))
                                {
                                    RelatedObj = static_cast<fl_display::InteractiveObject*>(related);
                                }
                            }
                        }
                        if (argc >= 7)
                        {
                            CtrlKey = argv[6].Convert2Boolean();
                        }
                        if (argc >= 8)
                        {
                            AltKey = argv[7].Convert2Boolean();
                        }
                        if (argc >= 9)
                        {
                            ShiftKey = argv[8].Convert2Boolean();
                        }
                        if (argc >= 10)
                        {
                            // the left button
                            if (argv[9].Convert2Boolean())
                            {
                                ButtonsMask |= 1;
                            }
                            else
                            {
                                ButtonsMask &= ~1;
                            }
                        }
                        if (argc >= 11)
                        {
                            long v;
                            argv[10].Convert2Int32(v).DoNotCheck();
                            Delta = v;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14221cef0
