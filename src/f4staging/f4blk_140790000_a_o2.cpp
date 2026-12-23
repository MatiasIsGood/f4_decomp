// src/f4staging/f4blk_140790000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x14079a1e0
namespace f4m_14079a1e0 {
// A navigation request object: vtable at +0, intrusive count at +8.
struct NavTarget {
    virtual ~NavTarget() {}
    volatile long refCount;
};

// Holds one reference to a NavTarget for the duration of a scope.
struct NavRef {
    NavTarget* ptr;

    NavRef(NavTarget* p) : ptr(p) {
        if (p) _InterlockedIncrement(&p->refCount);
    }
    ~NavRef() {
        NavTarget* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) delete p;
    }
};

// Stand-in for the stack-local path builder object.
struct PathBuilderLocal {
    void* vtable;
    void* base00;
    void* base08;
    void* base10;
    void* base18;
    void* base20;
    void* base28;
    NavTarget* source;
    void* goal;
    void* field48;
    uint32_t field50;
    uint32_t field54;
    void* field58;
};

extern "C" void FUN_1425205c0(void* builder, NavRef* source, void* goal);
extern "C" bool FUN_142520750(void* builder);
extern "C" void FUN_1425206a0(void* builder);

bool FUN_14079a1e0(void* self, NavTarget** source, void* goal) {
    PathBuilderLocal builder;
    {
        NavRef held(*source);
        FUN_1425205c0(&builder, &held, goal);
    }
    bool ok = FUN_142520750(&builder);
    FUN_1425206a0(&builder);
    return ok;
}
}   // namespace f4m_14079a1e0

// @f4 0x14079a250
namespace f4m_14079a250 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0(int);
};


unsigned char FUN_140799960(void*, void*, void*);

int FUN_14079a250(void* apArg1, Object* apArg2, void* apArg3)
{
    Object3* tmp;
    tmp = (Object3*)apArg2->m0;
    Object2* value2 = apArg2->m0;
    if (apArg2->m0 != 0)
    {
        _InterlockedIncrement((long*)&apArg2->m0->m8);
        value2 = (Object2*)tmp;
    }
    unsigned char result = FUN_140799960(&tmp, apArg3, apArg3);
    if (value2 != 0)
    {
        if (_InterlockedDecrement((long*)&value2->m8) == 0)
        {
            tmp->vf0(1);
        }
    }
    return result;
}
}   // namespace f4m_14079a250

// @f4 0x14079a2b0
namespace f4m_14079a2b0 {
extern "C" bool FUN_140799960(void* self, void* arg);

struct RefCounted_14079a2b0 {
    void* vtable;
    volatile long refCount;
};

struct Cls_14079a2b0 {
    RefCounted_14079a2b0* ptr;
};

extern "C" uint8_t FUN_14079a2b0(Cls_14079a2b0* self, void* arg, void* r8)
{
    RefCounted_14079a2b0* rbx = *static_cast<RefCounted_14079a2b0**>(arg);
    RefCounted_14079a2b0* local = rbx;
    if (rbx != nullptr) {
        _InterlockedIncrement(&rbx->refCount);
        rbx = local;
    }
    uint8_t edi = FUN_140799960(&local, r8);
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            RefCounted_14079a2b0* p = local;
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(p, 1);
        }
    }
    return edi;
}
}   // namespace f4m_14079a2b0

// @f4 0x14079af50
namespace f4m_14079af50 {
extern void* DAT_142c543e0;
extern void* DAT_142c496c8;
extern uint32_t __fastcall FUN_141b10d80(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void __fastcall FUN_1424fb780(void* a1, float* a2, void* a3);

struct AllocatorFunctor_14079af50 {
    void* vftable;
    void* allocator;
};

uint32_t __fastcall FUN_14079af50(void* rcx, float* rdx, void* r8) {
    AllocatorFunctor_14079af50 functor;
    functor.vftable = &DAT_142c543e0;
    functor.allocator = rcx;

    uint32_t idx = FUN_141b10d80((char*)rcx + 0x78, &functor, *(uint32_t*)rcx & 0x7FFFFFFFu, 0x38);
    functor.vftable = &DAT_142c496c8;

    if (idx != 0xFFFFFFFFu) {
        float tmp[3];
        tmp[0] = rdx[0];
        tmp[1] = rdx[1];
        tmp[2] = rdx[2];

        char* base = (*(uint32_t*)rcx & 0x80000000u) ? ((char*)rcx + 8) : *(char**)((char*)rcx + 8);
        char* elem = base + (uint64_t)idx * 0x38;
        if (elem) {
            FUN_1424fb780(elem, tmp, r8);
        }
    }

    return idx;
}
}   // namespace f4m_14079af50
