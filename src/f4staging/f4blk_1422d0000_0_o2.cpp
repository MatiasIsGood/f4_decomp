// src/f4staging/f4blk_1422d0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x1422d0090
namespace f4m_1422d0090 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x1422d0090)

struct Heap_1422d0090 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_1422d0090 {
    uint64_t f0[6];
    Heap_1422d0090* MHeap;
};

struct Traits_1422d0090 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_1422d0090 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_1422d0090 {
    uint8_t data[80];
};

struct Pickable_1422d0090 {
    Traits_1422d0090* p;
    Pickable_1422d0090(Traits_1422d0090* q) : p(q) {}
    Pickable_1422d0090(const Pickable_1422d0090& o) : p(o.p) {}
};

extern "C" void* DAT_142ee6560;
extern "C" void* DAT_142ee6920;
extern "C" void FUN_142165860(Traits_1422d0090* t, VM_1422d0090* vm, void* ci);
extern "C" InstTraits_1422d0090* FUN_1421658c0(InstTraits_1422d0090* t, VM_1422d0090* vm, void* ci);
extern "C" void FUN_1420cfe40(Traits_1422d0090* t, InstTraits_1422d0090* it);
extern "C" void FUN_14205f840(Ctor_1422d0090* c, Traits_1422d0090* t);

Pickable_1422d0090 FUN_1422d0090(VM_1422d0090& vm) {
    Heap_1422d0090* heap = vm.MHeap;
    Traits_1422d0090* mem = static_cast<Traits_1422d0090*>(heap->Alloc(0xd0, 0));
    Pickable_1422d0090 result(mem ? (FUN_142165860(mem, &vm, &DAT_142ee6560), mem->vftable = &DAT_142ee6920, mem) : nullptr);
    InstTraits_1422d0090* mem2 = static_cast<InstTraits_1422d0090*>(heap->Alloc(0xf0, 0));
    FUN_1420cfe40(result.p, mem2 ? FUN_1421658c0(mem2, &vm, &DAT_142ee6560) : nullptr);
    Ctor_1422d0090* mem3 = static_cast<Ctor_1422d0090*>(heap->Alloc(0x50, 0));
    if (mem3) {
        FUN_14205f840(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_1422d0090

// @f4 0x1422d0170
namespace f4m_1422d0170 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x1422d0170)

struct Heap_1422d0170 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_1422d0170 {
    uint64_t f0[6];
    Heap_1422d0170* MHeap;
};

struct Traits_1422d0170 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_1422d0170 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_1422d0170 {
    uint8_t data[80];
};

struct Pickable_1422d0170 {
    Traits_1422d0170* p;
    Pickable_1422d0170(Traits_1422d0170* q) : p(q) {}
    Pickable_1422d0170(const Pickable_1422d0170& o) : p(o.p) {}
};

extern "C" void* DAT_142ee65c0;
extern "C" void* DAT_142ee6740;
extern "C" void FUN_142165860(Traits_1422d0170* t, VM_1422d0170* vm, void* ci);
extern "C" InstTraits_1422d0170* FUN_1421658c0(InstTraits_1422d0170* t, VM_1422d0170* vm, void* ci);
extern "C" void FUN_1420cfe40(Traits_1422d0170* t, InstTraits_1422d0170* it);
extern "C" void FUN_14205f840(Ctor_1422d0170* c, Traits_1422d0170* t);

Pickable_1422d0170 FUN_1422d0170(VM_1422d0170& vm) {
    Heap_1422d0170* heap = vm.MHeap;
    Traits_1422d0170* mem = static_cast<Traits_1422d0170*>(heap->Alloc(0xd0, 0));
    Pickable_1422d0170 result(mem ? (FUN_142165860(mem, &vm, &DAT_142ee65c0), mem->vftable = &DAT_142ee6740, mem) : nullptr);
    InstTraits_1422d0170* mem2 = static_cast<InstTraits_1422d0170*>(heap->Alloc(0xf0, 0));
    FUN_1420cfe40(result.p, mem2 ? FUN_1421658c0(mem2, &vm, &DAT_142ee65c0) : nullptr);
    Ctor_1422d0170* mem3 = static_cast<Ctor_1422d0170*>(heap->Alloc(0x50, 0));
    if (mem3) {
        FUN_14205f840(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_1422d0170

// @f4 0x1422d0250
namespace f4m_1422d0250 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_142165860(ConstructedObject* object);

extern const char DAT_142ee6800;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_1422d0250(ConstructedObject* object)
{
    FUN_142165860(object);
    object->vtable = &DAT_142ee6800;
    return object;
}
}   // namespace f4m_1422d0250

// @f4 0x1422d0280
namespace f4m_1422d0280 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee67a0[];
void FUN_142165860(void*);

void* FUN_1422d0280(Object* apArg1)
{
    FUN_142165860(apArg1);
    apArg1->m0 = DAT_142ee67a0;
    return apArg1;
}
}   // namespace f4m_1422d0280

// @f4 0x1422d02b0
namespace f4m_1422d02b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee66e0[];
void FUN_142165860(void*);

void* FUN_1422d02b0(Object* apArg1)
{
    FUN_142165860(apArg1);
    apArg1->m0 = DAT_142ee66e0;
    return apArg1;
}
}   // namespace f4m_1422d02b0

// @f4 0x1422d02e0
namespace f4m_1422d02e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6740[];
void FUN_142165860(void*);

void* FUN_1422d02e0(Object* apArg1)
{
    FUN_142165860(apArg1);
    apArg1->m0 = DAT_142ee6740;
    return apArg1;
}
}   // namespace f4m_1422d02e0

// @f4 0x1422d0310
namespace f4m_1422d0310 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6860[];
void FUN_142165860(void*);

void* FUN_1422d0310(Object* apArg1)
{
    FUN_142165860(apArg1);
    apArg1->m0 = DAT_142ee6860;
    return apArg1;
}
}   // namespace f4m_1422d0310

// @f4 0x1422d0340
namespace f4m_1422d0340 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee68c0[];
void FUN_142165860(void*);

void* FUN_1422d0340(Object* apArg1)
{
    FUN_142165860(apArg1);
    apArg1->m0 = DAT_142ee68c0;
    return apArg1;
}
}   // namespace f4m_1422d0340

// @f4 0x1422d0370
namespace f4m_1422d0370 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6920[];
void FUN_142165860(void*);

void* FUN_1422d0370(Object* apArg1)
{
    FUN_142165860(apArg1);
    apArg1->m0 = DAT_142ee6920;
    return apArg1;
}
}   // namespace f4m_1422d0370

// @f4 0x1422d03a0
namespace f4m_1422d03a0 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422d03a0 : public Traits {
    virtual ~TraitsSub_1422d03a0();
};

TraitsSub_1422d03a0::~TraitsSub_1422d03a0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422d03a0

// @f4 0x1422d0400
namespace f4m_1422d0400 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422d0400 : public Traits {
    virtual ~TraitsSub_1422d0400();
};

TraitsSub_1422d0400::~TraitsSub_1422d0400() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422d0400

// @f4 0x1422d0460
namespace f4m_1422d0460 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422d0460 : public Traits {
    virtual ~TraitsSub_1422d0460();
};

TraitsSub_1422d0460::~TraitsSub_1422d0460() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422d0460

// @f4 0x1422d04c0
namespace f4m_1422d04c0 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422d04c0 : public Traits {
    virtual ~TraitsSub_1422d04c0();
};

TraitsSub_1422d04c0::~TraitsSub_1422d04c0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422d04c0

// @f4 0x1422d0520
namespace f4m_1422d0520 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422d0520 : public Traits {
    virtual ~TraitsSub_1422d0520();
};

TraitsSub_1422d0520::~TraitsSub_1422d0520() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422d0520

// @f4 0x1422d0580
namespace f4m_1422d0580 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422d0580 : public Traits {
    virtual ~TraitsSub_1422d0580();
};

TraitsSub_1422d0580::~TraitsSub_1422d0580() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422d0580

// @f4 0x1422d05e0
namespace f4m_1422d05e0 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_1422d05e0 : public Traits {
    virtual ~TraitsSub_1422d05e0();
};

TraitsSub_1422d05e0::~TraitsSub_1422d05e0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1422d05e0

// @f4 0x1422d0640
namespace f4m_1422d0640 {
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

Traits* target_1422d0640(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422d0640

// @f4 0x1422d06b0
namespace f4m_1422d06b0 {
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

Traits* target_1422d06b0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422d06b0

// @f4 0x1422d0720
namespace f4m_1422d0720 {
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

Traits* target_1422d0720(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422d0720

// @f4 0x1422d0790
namespace f4m_1422d0790 {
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

Traits* target_1422d0790(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422d0790

// @f4 0x1422d0800
namespace f4m_1422d0800 {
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

Traits* target_1422d0800(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422d0800

// @f4 0x1422d0870
namespace f4m_1422d0870 {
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

Traits* target_1422d0870(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422d0870

// @f4 0x1422d08e0
namespace f4m_1422d08e0 {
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

Traits* target_1422d08e0(Traits* self, uint32_t flags) {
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
}   // namespace f4m_1422d08e0

// @f4 0x1422d09a0
namespace f4m_1422d09a0 {
// src: PC_PDB_2019 0x1422d09a0
// Scaleform/Render/Render_Matrix3x4.cpp, SSE build: this = m1 * m2 (rows of three-by-four matrices,
// the translation column of m1 passes through via the w mask).

// Mask that keeps only the w lane {0, 0, 0, ~0}.
extern const __m128i DAT_14386c760;

namespace Scaleform
{
namespace Render
{
    template <typename T>
    class Matrix3x4Data
    {
    public:
        T M[3][4];
    };

    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    public:
        void MultiplyMatrix(const Matrix3x4<T>& m1, const Matrix3x4<T>& m2);
    };

    template <>
    void Matrix3x4<float>::MultiplyMatrix(const Matrix3x4<float>& m1, const Matrix3x4<float>& m2)
    {
        __m128 r0 = _mm_load_ps(m1.M[0]);
        __m128 r1 = _mm_load_ps(m1.M[1]);
        __m128 r2 = _mm_load_ps(m1.M[2]);
        __m128 m20 = _mm_load_ps(m2.M[0]);
        __m128 m21 = _mm_load_ps(m2.M[1]);
        __m128 m22 = _mm_load_ps(m2.M[2]);
        const __m128 mask = _mm_castsi128_ps(DAT_14386c760);
        _mm_store_ps(M[0], _mm_add_ps(_mm_add_ps(_mm_add_ps(
            _mm_mul_ps(_mm_shuffle_ps(r0, r0, _MM_SHUFFLE(0, 0, 0, 0)), m20),
            _mm_mul_ps(_mm_shuffle_ps(r0, r0, _MM_SHUFFLE(1, 1, 1, 1)), m21)),
            _mm_mul_ps(_mm_shuffle_ps(r0, r0, _MM_SHUFFLE(2, 2, 2, 2)), m22)),
            _mm_and_ps(r0, mask)));
        _mm_store_ps(M[1], _mm_add_ps(_mm_add_ps(_mm_add_ps(
            _mm_mul_ps(_mm_shuffle_ps(r1, r1, _MM_SHUFFLE(0, 0, 0, 0)), m20),
            _mm_mul_ps(_mm_shuffle_ps(r1, r1, _MM_SHUFFLE(1, 1, 1, 1)), m21)),
            _mm_mul_ps(_mm_shuffle_ps(r1, r1, _MM_SHUFFLE(2, 2, 2, 2)), m22)),
            _mm_and_ps(r1, mask)));
        _mm_store_ps(M[2], _mm_add_ps(_mm_add_ps(_mm_add_ps(
            _mm_mul_ps(_mm_shuffle_ps(r2, r2, _MM_SHUFFLE(0, 0, 0, 0)), m20),
            _mm_mul_ps(_mm_shuffle_ps(r2, r2, _MM_SHUFFLE(1, 1, 1, 1)), m21)),
            _mm_mul_ps(_mm_shuffle_ps(r2, r2, _MM_SHUFFLE(2, 2, 2, 2)), m22)),
            _mm_and_ps(r2, mask)));
    }
}
}
}   // namespace f4m_1422d09a0

// @f4 0x1422d0a90
namespace f4m_1422d0a90 {
// src: PC_PDB_2019 0x1422d0a90
// Scaleform/Render/Render_Matrix3x4.cpp, SSE build: this = m1 * m2 with a 2D matrix m2 (its rows act on
// x and y only; the z and w columns of m1 pass through via the mask).

// Mask that keeps only the z and w lanes {0, 0, ~0, ~0}.
extern const __m128i DAT_143871870;

namespace Scaleform
{
namespace Render
{
    template <typename T>
    class Matrix3x4Data
    {
    public:
        T M[3][4];
    };

    template <typename T>
    class Matrix2x4Data
    {
    public:
        T M[2][4];
    };

    template <typename T>
    class Matrix2x4 : public Matrix2x4Data<T>
    {
    };

    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    public:
        void MultiplyMatrix(const Matrix3x4<T>& m1, const Matrix2x4<T>& m2);
    };

    template <>
    void Matrix3x4<float>::MultiplyMatrix(const Matrix3x4<float>& m1, const Matrix2x4<float>& m2)
    {
        __m128 r0 = _mm_load_ps(m1.M[0]);
        __m128 r1 = _mm_load_ps(m1.M[1]);
        __m128 r2 = _mm_load_ps(m1.M[2]);
        __m128 m20 = _mm_load_ps(m2.M[0]);
        __m128 m21 = _mm_load_ps(m2.M[1]);
        const __m128 mask = _mm_castsi128_ps(DAT_143871870);
        _mm_store_ps(M[0], _mm_add_ps(_mm_add_ps(
            _mm_mul_ps(_mm_shuffle_ps(r0, r0, _MM_SHUFFLE(0, 0, 0, 0)), m20),
            _mm_mul_ps(_mm_shuffle_ps(r0, r0, _MM_SHUFFLE(1, 1, 1, 1)), m21)),
            _mm_and_ps(r0, mask)));
        _mm_store_ps(M[1], _mm_add_ps(_mm_add_ps(
            _mm_mul_ps(_mm_shuffle_ps(r1, r1, _MM_SHUFFLE(0, 0, 0, 0)), m20),
            _mm_mul_ps(_mm_shuffle_ps(r1, r1, _MM_SHUFFLE(1, 1, 1, 1)), m21)),
            _mm_and_ps(r1, mask)));
        _mm_store_ps(M[2], _mm_add_ps(_mm_add_ps(
            _mm_mul_ps(_mm_shuffle_ps(r2, r2, _MM_SHUFFLE(0, 0, 0, 0)), m20),
            _mm_mul_ps(_mm_shuffle_ps(r2, r2, _MM_SHUFFLE(1, 1, 1, 1)), m21)),
            _mm_and_ps(r2, mask)));
    }
}
}
}   // namespace f4m_1422d0a90

// @f4 0x1422d0b30
namespace f4m_1422d0b30 {
extern const __m128 DAT_14386c760;

namespace Scaleform
{
namespace Render
{
template <typename T>
class Matrix2x4Data
{
 public:
    T M[2][4];
};

template <typename T>
class Matrix3x4Data
{
 public:
    T M[3][4];
};

template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};

template <typename T>
class Matrix3x4 : public Matrix3x4Data<T>
{
 public:
    void MultiplyMatrix(const Matrix2x4<T>& m1, const Matrix3x4<T>& m2);
};

// src: PC_PDB_2019 0x1422d0b30
void Matrix3x4<float>::MultiplyMatrix(const Matrix2x4<float>& m1, const Matrix3x4<float>& m2)
{
    __m128 a0 = _mm_load_ps(m1.M[0]);
    __m128 a1 = _mm_load_ps(m1.M[1]);
    __m128 b0 = _mm_load_ps(m2.M[0]);
    __m128 b1 = _mm_load_ps(m2.M[1]);
    __m128 b2 = _mm_load_ps(m2.M[2]);
    __m128 mask = DAT_14386c760;

    __m128 r0 = _mm_mul_ps(_mm_shuffle_ps(a0, a0, 0x55), b1);
    r0 = _mm_add_ps(r0, _mm_mul_ps(_mm_shuffle_ps(a0, a0, 0x00), b0));
    r0 = _mm_add_ps(r0, _mm_mul_ps(_mm_shuffle_ps(a0, a0, 0xaa), b2));
    r0 = _mm_add_ps(r0, _mm_and_ps(mask, a0));

    __m128 r1 = _mm_mul_ps(_mm_shuffle_ps(a1, a1, 0x55), b1);
    r1 = _mm_add_ps(r1, _mm_mul_ps(_mm_shuffle_ps(a1, a1, 0x00), b0));
    r1 = _mm_add_ps(r1, _mm_mul_ps(_mm_shuffle_ps(a1, a1, 0xaa), b2));
    r1 = _mm_add_ps(r1, _mm_and_ps(mask, a1));

    _mm_store_ps(M[0], r0);
    _mm_store_ps(M[1], r1);
    _mm_store_ps(M[2], b2);
}
}
}
}   // namespace f4m_1422d0b30

// @f4 0x1422d0be0
namespace f4m_1422d0be0 {
struct RefObject_1422d0be0 {
    virtual void unk00();
    virtual void unk08();
};

struct Source_1422d0be0 {
    RefObject_1422d0be0* ref;
};

struct Holder_1422d0be0 {
    RefObject_1422d0be0* ref;
};

Holder_1422d0be0* FUN_1422d0be0(Holder_1422d0be0* holder, Source_1422d0be0* source)
{
    RefObject_1422d0be0* previous = source->ref;
    if (previous != 0)
        previous->unk08();
    holder->ref = source->ref;
    return holder;
}
}   // namespace f4m_1422d0be0

// @f4 0x1422d0c50
namespace f4m_1422d0c50 {
namespace Scaleform {
namespace Render {

class Lock;

struct DICommand_SourceRect_2d0c50
{
    uint8_t pad00[0x30];
};

struct Filter;

template <class T>
struct Ptr_2d0c50
{
    T* pV;
};

struct DICommand_ApplyFilter
{
    DICommand_SourceRect_2d0c50 base;
    uint8_t pad30[0x18];
    Ptr_2d0c50<Filter> pFilter;
};

class DICommandQueue
{
public:
    bool AddCommand(const DICommand_ApplyFilter& src) throw();

private:
    uint8_t pad00[0x70];
    Lock* QueueLock;
    uint8_t pad78[0x68];
};

}
}

extern "C" void* FUN_1423f5ec0(void* queue, unsigned int size, void* lock) throw();
extern "C" void FUN_1422d56e0(void* command, const void* src) throw();
extern "C" void FUN_14210ebf0(void* obj) throw();

extern char DAT_142ee6d10;

// src: PC_PDB_2019 0x1422d0c50
bool Scaleform::Render::DICommandQueue::AddCommand(const Scaleform::Render::DICommand_ApplyFilter& src) throw()
{
    void* command = FUN_1423f5ec0(this, 0x38, &QueueLock);
    if (command != 0) {
        FUN_1422d56e0(command, &src);
        *(void**)command = &DAT_142ee6d10;
        void* filter = *(void**)((uint8_t*)&src + 0x30);
        if (filter != 0) {
            FUN_14210ebf0(filter);
        }
        *(void**)((uint8_t*)command + 0x30) = *(void**)((uint8_t*)&src + 0x30);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d0c50

// @f4 0x1422d0cc0
namespace f4m_1422d0cc0 {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

struct RefObj {
    virtual void v0();
    virtual void AddRef();      // src: reasoned
};

namespace Render {

extern char DAT_142ee6ad0[];   // src: reasoned
extern char DAT_142ee6c10[];   // src: reasoned

struct DICommand_Clear {
    void* vtbl;
    RefObj* pTexture; unsigned FillColor;
    DICommand_Clear(const DICommand_Clear& src) throw()
    {
        vtbl = DAT_142ee6ad0;
        if (src.pTexture) {
            src.pTexture->AddRef();
        }
        pTexture = src.pTexture;
        vtbl = DAT_142ee6c10;
        FillColor = src.FillColor;
    }
};

class DICommandQueue {
public:
    void* FUN_1423f5ec0(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d0cc0
bool FUN_1422d0cc0(Render::DICommandQueue* queue, const Render::DICommand_Clear& src)
{
    void* mem = queue->FUN_1423f5ec0(sizeof(Render::DICommand_Clear), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_Clear(src);
        return true;
    }
    return false;
}

}
}   // namespace f4m_1422d0cc0

// @f4 0x1422d0d40
namespace f4m_1422d0d40 {
// Stand-ins for the render module's own headers: the layouts this function depends on.
// src: PC_PDB_2019 (class layouts from the symbols of the 2019 development build)

namespace Scaleform {

// The platform mutex the queue guards its command sets with.
class Mutex
{
public:
    Mutex();
    ~Mutex();
    void DoLock();
    void Unlock();
private:
    void*    OSMutex[5];
};

class WaitCondition
{
public:
    WaitCondition();
    ~WaitCondition();
    void Wait();
    void NotifyAll();
private:
    void*    Handle;
};

// A lock that keeps its own mutex, for the fine-grained guards around the queue's page list.
class Lock
{
public:
    Lock();
    ~Lock();
    void DoLock();
    void Unlock();
private:
    Mutex    MutexObject;
    unsigned int  LockCount;
    unsigned int  ThreadId;
    void*    pContext;
    void*    pEvent;
};

template<class T>
class ListNode
{
public:
    ListNode*   pPrev;
    ListNode*   pNext;
};

// The reference count every render object starts with.
template<class T, int StatType = 2>
class RefCountBase
{
public:
    RefCountBase();
    virtual ~RefCountBase();
    void AddRef();
    void Release();
private:
    int     RefCount;
};

namespace Render {

class DICommandSet;
class ThreadCommandQueue;

class DrawableImage
{
public:
    virtual void Release();
    virtual void AddRef();
};

template<class T> class Rect  { public: T x1, y1, x2, y2; };
template<class T> class Point { public: T x, y; };

// A counted pointer: taking it on adds a reference to the object it points at.
template<class T>
class Ptr
{
public:
    Ptr() {}
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    Ptr& operator=(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
        return *this;
    }
    T* GetPtr() const { return pObject; }
private:
    T*      pObject;
};

// The virtual table the render module publishes for a compare command.
extern const void* const DAT_142ee70c0[];

// A queued image command: its virtual table, the images and the rectangle it reads.
struct DICommand_SourceRect
{
    DICommand_SourceRect(const DICommand_SourceRect& src);

    const void* const*   pVftable;              // 0x00
    Ptr<DrawableImage>   pSourceImage1;         // 0x08
    Ptr<DrawableImage>   pSourceImage2;         // 0x10
    Rect<int>            SourceRect;            // 0x18
    Point<int>           SourcePoint;           // 0x28
};

// Compares two images against each other and writes the result into the destination.
struct DICommand_Compare : public DICommand_SourceRect
{
    DICommand_Compare(const DICommand_Compare& src) throw()
        : DICommand_SourceRect(src)
    {
        pVftable = DAT_142ee70c0;
        pImageCompare1 = src.pImageCompare1;
    }

    Ptr<DrawableImage>   pImageCompare1;        // 0x30
};

class DICommandQueue : public RefCountBase<DICommandQueue>, public ListNode<DICommandQueue>
{
public:
    template<class C>
    bool AddCommand(const C& src);

protected:
    void* allocCommandFromPage(unsigned int size, Lock* plock);

private:
    Mutex                CommandSetMutex;          // 0x20
    WaitCondition        CommandSetWC;             // 0x48
    DICommandSet*        pRTCommands;              // 0x50
    Ptr<DrawableImage>   pCPUModifiedImageList;    // 0x58
    Ptr<DrawableImage>   pGPUModifiedImageList;    // 0x60
    ThreadCommandQueue*  pRTCommandQueue;          // 0x68
public:
    Lock                 QueueLock;                // 0x70
};

// Allocates room for one more command in the current page of the queue and copies the given
// command into it. The page is owned by the queue, so the command is built in place and nothing
// is freed when the queue runs dry.
// src: PC_PDB_2019 0x1422d0d40
template<class C>
bool DICommandQueue::AddCommand(const C& src)
{
    C* pcmd = (C*)allocCommandFromPage(sizeof(C), &QueueLock);
    if (pcmd)
    {
        new (pcmd) C(src);
        return true;
    }
    return false;
}

template bool DICommandQueue::AddCommand<DICommand_Compare>(const DICommand_Compare& src);

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1422d0d40

// @f4 0x1422d0db0
namespace f4m_1422d0db0 {
struct AllocContext_1422d0db0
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
};

struct Source_1422d0db0
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint64_t unk28;   
    uint32_t value1;  
    uint32_t value2;  
};

struct Result_1422d0db0
{
    void* vtable;     
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint64_t unk28;   
    uint32_t value1;  
    uint32_t value2;  
};

extern uint8_t DAT_142ee6e70;
void* FUN_1423f5ec0(void*, uint32_t, void*);
void FUN_1422d56e0(Result_1422d0db0* result, Source_1422d0db0* source);

bool FUN_1422d0db0(AllocContext_1422d0db0* context, Source_1422d0db0* source)
{
    Result_1422d0db0* result = reinterpret_cast<Result_1422d0db0*>(FUN_1423f5ec0(context, 0x38, &context->unk70));
    if (result != 0)
    {
        FUN_1422d56e0(result, source);
        result->vtable = &DAT_142ee6e70;
        result->value1 = source->value1;
        result->value2 = source->value2;
        return true;
    }
    return false;
}
}   // namespace f4m_1422d0db0

// @f4 0x1422d0e20
namespace f4m_1422d0e20 {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

struct RefObj {
    virtual void v0();
    virtual void AddRef();      // src: reasoned
};

namespace Render {

extern char DAT_142ee6ad0[];   // src: reasoned
extern char DAT_142ee6b70[];   // src: reasoned

struct DICommand_CreateTexture {
    void* vtbl;
    RefObj* pTexture;
    DICommand_CreateTexture(const DICommand_CreateTexture& src) throw()
    {
        vtbl = DAT_142ee6ad0;
        if (src.pTexture) {
            src.pTexture->AddRef();
        }
        pTexture = src.pTexture;
        vtbl = DAT_142ee6b70;
    }
};

class DICommandQueue {
public:
    void* FUN_1423f5ec0(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d0e20
bool FUN_1422d0e20(Render::DICommandQueue* queue, const Render::DICommand_CreateTexture& src)
{
    void* mem = queue->FUN_1423f5ec0(sizeof(Render::DICommand_CreateTexture), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_CreateTexture(src);
        return true;
    }
    return false;
}

}
}   // namespace f4m_1422d0e20

// @f4 0x1422d0e90
namespace f4m_1422d0e90 {
void* FUN_1423f5ec0(void* parent, uint32_t size, void* field);
void FUN_1422d4310(void* object, void* arg);

struct Creator_1422d0e90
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
    void* unk70;     
};

bool FUN_1422d0e90(Creator_1422d0e90* creator, void* arg)
{
    void* created = FUN_1423f5ec0(creator, 0x30, &creator->unk70);
    if (created != 0) {
        FUN_1422d4310(created, arg);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d0e90

// @f4 0x1422d0ed0
namespace f4m_1422d0ed0 {
void* FUN_1423f5ec0(void* owner, uint32_t key, void* storage);
void FUN_1422d4430(void* entry, void* value);

struct Object_1422d0ed0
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
    void* storage;
};

bool FUN_1422d0ed0(Object_1422d0ed0* object, void* value)
{
    void* entry = FUN_1423f5ec0(object, 0x28, &object->storage);
    if (entry != 0) {
        FUN_1422d4430(entry, value);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d0ed0

// @f4 0x1422d0f20
namespace f4m_1422d0f20 {
void* FUN_1423f5ec0(void* owner, uint32_t key, void* storage);
void FUN_1422d4600(void* entry, void* value);

struct Object_1422d0f20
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
    void* storage;
};

bool FUN_1422d0f20(Object_1422d0f20* object, void* value)
{
    void* entry = FUN_1423f5ec0(object, 0x28, &object->storage);
    if (entry != 0) {
        FUN_1422d4600(entry, value);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d0f20

// @f4 0x1422d0f70
namespace f4m_1422d0f70 {
void* FUN_1423f5ec0(void* parent, uint32_t size, void* field);
void FUN_1422d47c0(void* object, void* arg);

struct Creator_1422d0f70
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
    void* unk70;     
};

bool FUN_1422d0f70(Creator_1422d0f70* creator, void* arg)
{
    void* created = FUN_1423f5ec0(creator, 0x30, &creator->unk70);
    if (created != 0) {
        FUN_1422d47c0(created, arg);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d0f70

// @f4 0x1422d0fb0
namespace f4m_1422d0fb0 {
void* FUN_1423f5ec0(void* owner, uint32_t key, void* storage);
void FUN_1422d48d0(void* entry, void* value);

struct Object_1422d0fb0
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
    void* storage;
};

bool FUN_1422d0fb0(Object_1422d0fb0* object, void* value)
{
    void* entry = FUN_1423f5ec0(object, 0x28, &object->storage);
    if (entry != 0) {
        FUN_1422d48d0(entry, value);
        return true;
    }
    return false;
}
}   // namespace f4m_1422d0fb0

// @f4 0x1422d0ff0
namespace f4m_1422d0ff0 {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

namespace Render {

struct DICommand_HitTest {
    DICommand_HitTest(const DICommand_HitTest& src) throw();   // src: PDB
    char data[0x48];
};

class DICommandQueue {
public:
    void* FUN_1423f5ec0(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d0ff0
bool FUN_1422d0ff0(Render::DICommandQueue* queue, const Render::DICommand_HitTest& src)
{
    void* mem = queue->FUN_1423f5ec0(sizeof(Render::DICommand_HitTest), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_HitTest(src);
        return true;
    }
    return false;
}

}
}   // namespace f4m_1422d0ff0
