// src/f4staging/f4blk_141430000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141431040
namespace f4m_141431040 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

struct NativeFunction
{
    NativeFunction* FUN_141431040(uint32_t flags);
};

void FUN_14270dc70(NativeFunction* function);

NativeFunction* NativeFunction::FUN_141431040(uint32_t flags)
{
    FUN_14270dc70(this);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141431040

// @f4 0x1414310a0
namespace f4m_1414310a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1414310a0(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1414310a0

// @f4 0x141431100
namespace f4m_141431100 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_141431100(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141431100

// @f4 0x141431160
namespace f4m_141431160 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_141431160(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141431160

// @f4 0x1414311c0
namespace f4m_1414311c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1414311c0(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1414311c0

// @f4 0x141431220
namespace f4m_141431220 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_141431220(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141431220

// @f4 0x141431280
namespace f4m_141431280 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_141431280(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141431280

// @f4 0x1414312e0
namespace f4m_1414312e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1414312e0(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1414312e0

// @f4 0x141431340
namespace f4m_141431340 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_141431340(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141431340

// @f4 0x1414313a0
namespace f4m_1414313a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1414313a0(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1414313a0

// @f4 0x141431400
namespace f4m_141431400 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_141431400(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141431400

// @f4 0x141431460
namespace f4m_141431460 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_141431460(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141431460

// @f4 0x1414314c0
namespace f4m_1414314c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142db0d98[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1414314c0(void** self, uint32_t flags) {
    *self = DAT_142db0d98;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1414314c0

// @f4 0x141431510
namespace f4m_141431510 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142db0d98[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141431510(void** self, uint32_t flags) {
    *self = DAT_142db0d98;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141431510

// @f4 0x141431560
namespace f4m_141431560 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142db0d98[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141431560(void** self, uint32_t flags) {
    *self = DAT_142db0d98;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141431560

// @f4 0x1414315b0
namespace f4m_1414315b0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142db0d98[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1414315b0(void** self, uint32_t flags) {
    *self = DAT_142db0d98;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1414315b0

// @f4 0x141431600
namespace f4m_141431600 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142db0d98[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141431600(void** self, uint32_t flags) {
    *self = DAT_142db0d98;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141431600

// @f4 0x141431650
namespace f4m_141431650 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142db0d98[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141431650(void** self, uint32_t flags) {
    *self = DAT_142db0d98;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141431650

// @f4 0x1414316a0
namespace f4m_1414316a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142db0d98[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1414316a0(void** self, uint32_t flags) {
    *self = DAT_142db0d98;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1414316a0

// @f4 0x1414316f0
namespace f4m_1414316f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142db0d98[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1414316f0(void** self, uint32_t flags) {
    *self = DAT_142db0d98;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1414316f0

// @f4 0x141431740
namespace f4m_141431740 {
extern "C" uint8_t DAT_142db0ea8[];
extern "C" uint8_t DAT_142db0d98[];
extern "C" void FUN_141b41e60(void* string);
extern "C" uint8_t DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* manager, void* state);
extern "C" void FUN_141b0f2e0(void* manager, void* object, bool unk);

// One std::function implementation object.  src: reasoned name
struct FuncImpl
{
    void* m_pVtable;       // 0x00
    uint8_t m_string[0x8]; // 0x08
};

// src: reasoned name — the deleting destructor for the implementation object.
void* FUN_141431740(FuncImpl* self, uint32_t flags)
{
    uint8_t* string = self->m_string;
    self->m_pVtable = DAT_142db0ea8;
    FUN_141b41e60(string);
    self->m_pVtable = DAT_142db0d98;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }

    return self;
}
}   // namespace f4m_141431740

// @f4 0x1414317b0
namespace f4m_1414317b0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_1412d45e0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1414317b0(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[4]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    FUN_1412d45e0(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1414317b0

// @f4 0x141431830
namespace f4m_141431830 {
extern "C" void FUN_1412ce4c0(void* self, void* func, uint8_t flag);
extern "C" void FUN_1412d2cd0(void);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, uint8_t flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" uint64_t DAT_145adc8f8;

extern "C" void* FUN_141431830(void* self, uint32_t flags)
{
    FUN_1412ce4c0((uint8_t*)self + 0x18, (void*)FUN_1412d2cd0, 1);
    DAT_145adc8f8 = 0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141431830

// @f4 0x1414318a0
namespace f4m_1414318a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_1412d45e0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1414318a0(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[5]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    FUN_1412d45e0(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1414318a0

// @f4 0x141431920
namespace f4m_141431920 {
struct RefCounted
{
    void** vtable;
    long   count;
};

struct ManagedObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    RefCounted* ref;
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void*, int*);
void FUN_141b0f2e0(void*, void*, bool);
void FUN_1412d45e0(ManagedObject*);

ManagedObject* FUN_141431920(ManagedObject* object, uint32_t flags)
{
    RefCounted* ref = object->ref;
    if (ref != nullptr)
    {
        if (_InterlockedDecrement(&ref->count) == 0)
            ((void (*)(RefCounted*, int))ref->vtable[0])(ref, 1);
    }

    FUN_1412d45e0(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }

    return object;
}
}   // namespace f4m_141431920

// @f4 0x1414319a0
namespace f4m_1414319a0 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_1412d45e0(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1414319a0(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_1412d45e0(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1414319a0

// @f4 0x141431a20
namespace f4m_141431a20 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_1412d45e0(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_141431a20(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_1412d45e0(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_141431a20

// @f4 0x141431aa0
namespace f4m_141431aa0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_1412d45e0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141431aa0(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[4]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    FUN_1412d45e0(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141431aa0

// @f4 0x141431b20
namespace f4m_141431b20 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_1412d45e0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141431b20(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[4]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    FUN_1412d45e0(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141431b20

// @f4 0x141431ba0
namespace f4m_141431ba0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_1412d45e0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141431ba0(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[2]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    FUN_1412d45e0(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141431ba0

// @f4 0x141431c20
namespace f4m_141431c20 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_1412d45e0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141431c20(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[2]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    FUN_1412d45e0(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141431c20

// @f4 0x141431ca0
namespace f4m_141431ca0 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_1412d45e0(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_141431ca0(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_1412d45e0(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_141431ca0

// @f4 0x141431d20
namespace f4m_141431d20 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_1412d45e0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141431d20(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[2]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    FUN_1412d45e0(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141431d20

// @f4 0x141431da0
namespace f4m_141431da0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
    uint8_t pad18[0x8];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_1412d45e0(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_141431da0(Object* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        Object2* value = apArg1->m20;
        if (_InterlockedDecrement((long*)&apArg1->m20->m8) == 0)
        {
            value->vf0(1);
        }
    }
    if (apArg1->m10 != 0)
    {
        Object3* value3 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value3->vf0(1);
        }
    }
    FUN_1412d45e0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141431da0

// @f4 0x141431e40
namespace f4m_141431e40 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_1412d45e0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141431e40(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[2]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    FUN_1412d45e0(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141431e40

// @f4 0x141431ec0
namespace f4m_141431ec0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Base of reference-counted engine objects (NiRefObject).
class NiRefObject
{
public:
    virtual ~NiRefObject();

    long refCount;  // 0x08
};

// Script latent functor that moves a reference back to its editor location.
struct MoveToOwnEditorLocFunctor
{
    uint8_t base[0x10];
    NiRefObject* target;  // 0x10

    MoveToOwnEditorLocFunctor* FUN_141431ec0(uint32_t flags);
};

void FUN_1412d45e0(MoveToOwnEditorLocFunctor* functor);

// Deleting destructor: drops the target reference, destroys the base, and frees the object when asked to.
MoveToOwnEditorLocFunctor* MoveToOwnEditorLocFunctor::FUN_141431ec0(uint32_t flags)
{
    NiRefObject* object = target;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        delete object;
    FUN_1412d45e0(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_141431ec0

// @f4 0x141431f40
namespace f4m_141431f40 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_1412d45e0(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_141431f40(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_1412d45e0(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_141431f40

// @f4 0x141431fc0
namespace f4m_141431fc0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_1412d45e0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141431fc0(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[2]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    FUN_1412d45e0(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141431fc0
