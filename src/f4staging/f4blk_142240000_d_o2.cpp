// src/f4staging/f4blk_142240000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14224d000
namespace f4m_14224d000 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edb108[];
void FUN_140003110(Object*, unsigned char);

void* FUN_14224d000(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142edb108;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_14224d000

// @f4 0x14224d030
namespace f4m_14224d030 {
void FreeDefaultAlignedAllocation(void* apMemory);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};
}
}
}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{
class MovieClip
{
public:
    class FrameScript
    {
    public:
        class Descr
        {
        public:
            ~Descr();
            static void operator delete(void* apMemory) { FreeDefaultAlignedAllocation(apMemory); }

            Value Method;                   // +0x00
            unsigned int Frame;             // +0x20
        };
    };
};
}
}
}
}
}

// src: PC_PDB_2019 0x14224d030
Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr::~Descr()
{
    if ((Method.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(Method.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&Method);
        else
            FUN_1420c6890(&Method);
    }
}

void DeleteDescr(Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr* apDescr)
{
    delete apDescr;
}
}   // namespace f4m_14224d030

// @f4 0x14224d080
namespace f4m_14224d080 {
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

Traits* target_14224d080(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224d080

// @f4 0x14224d0f0
namespace f4m_14224d0f0 {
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

void* FUN_14224d0f0(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224d0f0

// @f4 0x14224d130
namespace f4m_14224d130 {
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
void FUN_14224aa70(void*, int);

void* FUN_14224d130(void* apArg1, int apArg2)
{
    FUN_14224aa70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224d130

// @f4 0x14224d170
namespace f4m_14224d170 {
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

Traits* target_14224d170(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224d170

// @f4 0x14224d1e0
namespace f4m_14224d1e0 {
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

void* FUN_14224d1e0(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224d1e0

// @f4 0x14224d220
namespace f4m_14224d220 {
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

void* FUN_14224d220(Object* apArg1, int apArg2)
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
}   // namespace f4m_14224d220

// @f4 0x14224d2a0
namespace f4m_14224d2a0 {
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

Traits* target_14224d2a0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224d2a0

// @f4 0x14224d310
namespace f4m_14224d310 {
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

void* FUN_14224d310(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224d310

// @f4 0x14224d350
namespace f4m_14224d350 {
struct Owner_14224acb0;
struct RefCounted_14224acb0;

struct SubObject_14224d350
{
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint32_t count;  
};

struct MainObject_14224d350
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
    SubObject_14224d350* sub;  
};

struct Listener_14224d350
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

extern Listener_14224d350* DAT_146577eb0;
void FUN_1421aca00(RefCounted_14224acb0*);
void FUN_14206c290(Owner_14224acb0*);

MainObject_14224d350* FUN_14224d350(MainObject_14224d350* object, uint32_t flags)
{
    SubObject_14224d350* sub = object->sub;
    if (--sub->count == 0)
        FUN_1421aca00((RefCounted_14224acb0*)sub);
    FUN_14206c290((Owner_14224acb0*)object);
    if ((uint8_t)flags & 1)
        DAT_146577eb0->unk60(object);
    return object;
}
}   // namespace f4m_14224d350

// @f4 0x14224d3a0
namespace f4m_14224d3a0 {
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

Traits* target_14224d3a0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224d3a0

// @f4 0x14224d410
namespace f4m_14224d410 {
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

void* FUN_14224d410(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224d410

// @f4 0x14224d450
namespace f4m_14224d450 {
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

Traits* target_14224d450(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224d450

// @f4 0x14224d4c0
namespace f4m_14224d4c0 {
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

void* FUN_14224d4c0(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224d4c0

// @f4 0x14224d500
namespace f4m_14224d500 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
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

void* FUN_14224d500(Object* apArg1, int apArg2)
{
    if (apArg1->m40 != 0)
    {
        FUN_14210ecb0(apArg1->m40, apArg2);
    }
    FUN_14206c290(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224d500

// @f4 0x14224d550
namespace f4m_14224d550 {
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

Traits* target_14224d550(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224d550

// @f4 0x14224d5c0
namespace f4m_14224d5c0 {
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

void* FUN_14224d5c0(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224d5c0

// @f4 0x14224d600
namespace f4m_14224d600 {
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
void FUN_14224ae70(void*, int);

void* FUN_14224d600(void* apArg1, int apArg2)
{
    FUN_14224ae70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224d600

// @f4 0x14224d640
namespace f4m_14224d640 {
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

Traits* target_14224d640(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224d640

// @f4 0x14224d6b0
namespace f4m_14224d6b0 {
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

void* FUN_14224d6b0(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224d6b0

// @f4 0x14224d6f0
namespace f4m_14224d6f0 {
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

Traits* target_14224d6f0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224d6f0

// @f4 0x14224d760
namespace f4m_14224d760 {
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

void* FUN_14224d760(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224d760

// @f4 0x14224d7a0
namespace f4m_14224d7a0 {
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

Traits* target_14224d7a0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224d7a0

// @f4 0x14224d810
namespace f4m_14224d810 {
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

Traits* target_14224d810(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224d810

// @f4 0x14224d880
namespace f4m_14224d880 {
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

Traits* target_14224d880(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224d880

// @f4 0x14224d8f0
namespace f4m_14224d8f0 {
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

Traits* target_14224d8f0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224d8f0

// @f4 0x14224d960
namespace f4m_14224d960 {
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

void* FUN_14224d960(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224d960

// @f4 0x14224d9a0
namespace f4m_14224d9a0 {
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

void* FUN_14224d9a0(Object* apArg1, int apArg2)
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
}   // namespace f4m_14224d9a0

// @f4 0x14224da20
namespace f4m_14224da20 {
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

Traits* target_14224da20(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224da20

// @f4 0x14224da90
namespace f4m_14224da90 {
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

void* FUN_14224da90(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224da90

// @f4 0x14224dad0
namespace f4m_14224dad0 {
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

Traits* target_14224dad0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224dad0

// @f4 0x14224db40
namespace f4m_14224db40 {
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

void* FUN_14224db40(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224db40

// @f4 0x14224db80
namespace f4m_14224db80 {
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

Traits* target_14224db80(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224db80

// @f4 0x14224dbf0
namespace f4m_14224dbf0 {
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

void* FUN_14224dbf0(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224dbf0

// @f4 0x14224dc30
namespace f4m_14224dc30 {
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

Traits* target_14224dc30(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224dc30

// @f4 0x14224dca0
namespace f4m_14224dca0 {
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

void* FUN_14224dca0(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224dca0

// @f4 0x14224dce0
namespace f4m_14224dce0 {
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
void FUN_14224b390(void*, int);

void* FUN_14224dce0(void* apArg1, int apArg2)
{
    FUN_14224b390(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224dce0

// @f4 0x14224dd20
namespace f4m_14224dd20 {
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

Traits* target_14224dd20(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224dd20

// @f4 0x14224dd90
namespace f4m_14224dd90 {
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

void* FUN_14224dd90(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224dd90

// @f4 0x14224ddd0
namespace f4m_14224ddd0 {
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

void* FUN_14224ddd0(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224ddd0

// @f4 0x14224de10
namespace f4m_14224de10 {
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
void FUN_14224b4a0(void*, int);

void* FUN_14224de10(void* apArg1, int apArg2)
{
    FUN_14224b4a0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224de10

// @f4 0x14224de50
namespace f4m_14224de50 {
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

Traits* target_14224de50(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224de50

// @f4 0x14224dec0
namespace f4m_14224dec0 {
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

void* FUN_14224dec0(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224dec0

// @f4 0x14224df00
namespace f4m_14224df00 {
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
void FUN_14224aa70(void*, int);

void* FUN_14224df00(void* apArg1, int apArg2)
{
    FUN_14224aa70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224df00

// @f4 0x14224df40
namespace f4m_14224df40 {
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

Traits* target_14224df40(Traits* self, uint32_t flags) {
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
}   // namespace f4m_14224df40

// @f4 0x14224dfb0
namespace f4m_14224dfb0 {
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

void* FUN_14224dfb0(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224dfb0

// @f4 0x14224dff0
namespace f4m_14224dff0 {
extern "C" void* DAT_146577eb0;

extern "C" void FUN_14224f530(void* object);
extern "C" void FUN_14224bbe0(void* object);

struct Manager_14224dff0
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

void* FUN_14224dff0(void* object, uint32_t flags)
{
    FUN_14224f530((uint8_t*)object + 0x80);
    FUN_14224bbe0(object);
    if (flags & 1)
    {
        Manager_14224dff0* manager = (Manager_14224dff0*)DAT_146577eb0;
        manager->unk60(object);
    }
    return object;
}
}   // namespace f4m_14224dff0
