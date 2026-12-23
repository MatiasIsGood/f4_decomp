// src/f4staging/f4blk_1417c0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1417cd200
namespace f4m_1417cd200 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02960;

struct ScratchAllocator
{
    void* dispatch;
    void* slab;
    int32_t maximumInlineSize;
    uintptr_t cursor;
    uintptr_t limit;
};

void* FUN_141506f20(ScratchAllocator* allocator, int32_t bytes);

inline void* AllocateScratch(uint32_t count)
{
    ScratchAllocator* allocator = static_cast<ScratchAllocator*>(TlsGetValue(DAT_145b02960));
    const int32_t bytes = (count * sizeof(void*) + 127u) & ~127u;
    const uintptr_t cursor = allocator->cursor;
    const uintptr_t next = cursor + bytes;
    if (bytes > allocator->maximumInlineSize || next > allocator->limit)
        return FUN_141506f20(allocator, bytes);
    allocator->cursor = next;
    return reinterpret_cast<void*>(cursor);
}

struct ScratchArray
{
    void* data;
    uint32_t size;
    int32_t capacityAndFlags;
    void* allocation;
    uint32_t initialCapacity;
};

ScratchArray* FUN_1417cd200(ScratchArray* array, int32_t capacity)
{
    const int32_t externalStorage = INT32_MIN;
    array->capacityAndFlags = externalStorage;
    array->initialCapacity = capacity;
    array->data = 0;
    array->size = 0;

    void* storage = capacity ? AllocateScratch(capacity) : 0;
    array->data = storage;
    array->allocation = storage;
    array->capacityAndFlags = capacity | externalStorage;
    return array;
}
}   // namespace f4m_1417cd200

// @f4 0x1417cd290
namespace f4m_1417cd290 {
extern void* (__stdcall *DAT_142c175d0)(unsigned long idx);
extern unsigned long DAT_145b02960;

struct ScratchHeap_1417cd290 {
    char pad[0x10];
    int limit;
    char* cursor;
    char* end;
};

void* FUN_141506f20(ScratchHeap_1417cd290* heap, int size);

enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

struct ScratchArray_1417cd290 {
    void* data;
    int size;
    int capacityAndFlags;
    void* data2;
    int count;
};

ScratchArray_1417cd290* FUN_1417cd290(ScratchArray_1417cd290* t, int n) {
    t->capacityAndFlags = DONT_DEALLOCATE_FLAG;
    t->count = n;
    t->data = 0;
    t->size = 0;
    void* mem = 0;
    if (n != 0) {
        ScratchHeap_1417cd290* heap = (ScratchHeap_1417cd290*)DAT_142c175d0(DAT_145b02960);
        int bytes = (n * 8 + 0x7f) & ~0x7f;
        char* newCursor = heap->cursor + bytes;
        if (bytes <= heap->limit && newCursor <= heap->end) {
            mem = heap->cursor;
            heap->cursor = newCursor;
        } else {
            mem = FUN_141506f20(heap, bytes);
        }
    }
    t->data = mem;
    t->data2 = mem;
    t->capacityAndFlags = n | DONT_DEALLOCATE_FLAG;
    return t;
}
}   // namespace f4m_1417cd290

// @f4 0x1417cd450
namespace f4m_1417cd450 {
// An empty tag passed by value.
struct Tag1417cd450 {
};
struct Object1417cd450 {
    Object1417cd450* FUN_1417cd450();
};
void FUN_1417c88c0(Object1417cd450* object, Tag1417cd450 tag);

Object1417cd450* Object1417cd450::FUN_1417cd450()
{
    FUN_1417c88c0(this, Tag1417cd450());
    return this;
}
}   // namespace f4m_1417cd450

// @f4 0x1417cd470
namespace f4m_1417cd470 {
// An empty tag passed by value.
struct Tag1417cd470 {
};
struct Object1417cd470 {
    Object1417cd470* FUN_1417cd470();
};
void FUN_1417c88c0(Object1417cd470* object, Tag1417cd470 tag);

Object1417cd470* Object1417cd470::FUN_1417cd470()
{
    FUN_1417c88c0(this, Tag1417cd470());
    return this;
}
}   // namespace f4m_1417cd470

// @f4 0x1417cd490
namespace f4m_1417cd490 {
// An empty tag passed by value.
struct Tag1417cd490 {
};
struct Object1417cd490 {
    Object1417cd490* FUN_1417cd490();
};
void FUN_1417c88c0(Object1417cd490* object, Tag1417cd490 tag);

Object1417cd490* Object1417cd490::FUN_1417cd490()
{
    FUN_1417c88c0(this, Tag1417cd490());
    return this;
}
}   // namespace f4m_1417cd490

// @f4 0x1417cd4e0
namespace f4m_1417cd4e0 {
// FUN_1417cd4e0: 54 bytes.
// Real name (PC_PDB_2019): ArrayOfTuplesImplementation::ArrayOfTuplesImplementation
// Declaration: ArrayOfTuplesImplementation::ArrayOfTuplesImplementation(hkDataWorldDict* world, hkDataArrayImpl* arr, int tc)
// Decorated: ??0ArrayOfTuplesImplementation@@QEAA@PEAVhkDataWorldDict@@PEAVhkDataArrayImpl@@H@Z
// Original source file: Havok/Common/Serialize/Data/Dict/hkDataObjectDict.cpp
// Tag it: // src: PC_PDB_2019 0x1417cd4e0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1417cd4e0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

// src: PC_PDB_2019 0x1417cd4e0

class hkDataWorldDict;

class hkDataRefCounted
{
public:
    hkDataRefCounted() : m_externalCount(0), m_memSize(0xffff), m_count(0) {}
    virtual ~hkDataRefCounted() {}

    void addReference() const { ++m_count; }

    unsigned short m_externalCount;
    unsigned short m_memSize;
    mutable int m_count;
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual ~hkDataArrayImpl() {}
};

struct ArrayOfTuplesImplementation : public hkDataArrayImpl
{
    ArrayOfTuplesImplementation(hkDataWorldDict* world, hkDataArrayImpl* arr, int tc);
    virtual ~ArrayOfTuplesImplementation();

    hkDataWorldDict* m_world;
    hkDataArrayImpl* m_impl;
    int m_tupleCount;
    ArrayOfTuplesImplementation* m_swizzle;
};

ArrayOfTuplesImplementation::ArrayOfTuplesImplementation(hkDataWorldDict* world, hkDataArrayImpl* arr, int tc) :
    m_world(world), m_impl(arr), m_tupleCount(tc), m_swizzle(0)
{
    if (m_impl)
        m_impl->addReference();
}
}   // namespace f4m_1417cd4e0

// @f4 0x1417cd520
namespace f4m_1417cd520 {
struct Cinfo;

struct Cinfo
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    int m18; // +0x18
    unsigned int m1c; // +0x1c
    void* m20; // +0x20
    void* m28; // +0x28
};

extern unsigned char DAT_142dc82d8[];

Cinfo* FUN_1417cd520(Cinfo* apThis, void* apArg1, void* apArg2)
{
    apThis->m8 = 0xffff0000;
    apThis->mc = 0;
    apThis->m10 = 0;
    apThis->m18 = 0;
    (&apThis->m1c)[0] = 0x80000000;
    apThis->m20 = apArg1;
    apThis->m0 = DAT_142dc82d8;
    apThis->m28 = apArg2;
    return apThis;
}
}   // namespace f4m_1417cd520

// @f4 0x1417cd550
namespace f4m_1417cd550 {
struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned int u20;
	unsigned int u24;
};


Object* FUN_1417cd550(Object* apThis)
{
	apThis->u24 = 0x80000000;
	apThis->u18 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace f4m_1417cd550

// @f4 0x1417cd570
namespace f4m_1417cd570 {
extern uint8_t DAT_142dc8f58[];

uint64_t * FUN_1417cd570(uint64_t *argument1,uint64_t argument2,uint64_t argument3)
{
  *(uint32_t *)(argument1 + 1) = 0xffff0000;
  *(uint32_t *)((int64_t)argument1 + 0xc) = 0;
  argument1[2] = 0;
  *(uint32_t *)(argument1 + 3) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x1c) = 0x80000000;
  argument1[4] = argument2;
  ((void **)argument1)[0] = (void *)&DAT_142dc8f58;
  argument1[5] = argument3;
  return argument1;
}
}   // namespace f4m_1417cd570

// @f4 0x1417cd5a0
namespace f4m_1417cd5a0 {
void* FUN_1417cd5a0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1417cd5a0

// @f4 0x1417cd5b0
namespace f4m_1417cd5b0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_1417cd5b0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_1417cd5b0

// @f4 0x1417cd5c0
namespace f4m_1417cd5c0 {
class Shared_1417cd5c0
{
public:
    char pad00[8];
    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void AddRef() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old + 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
        }
    }
};

struct Ref_1417cd5c0
{
    Shared_1417cd5c0* object;
};

Ref_1417cd5c0* FUN_1417cd5c0(Ref_1417cd5c0* self, Ref_1417cd5c0* other)
{
    Shared_1417cd5c0* p = other->object;
    if (p)
        p->AddRef();
    self->object = other->object;
    return self;
}
}   // namespace f4m_1417cd5c0

// @f4 0x1417cd600
namespace f4m_1417cd600 {
// src: PC_PDB_2019 0x1417cd600
// `anonymous namespace'::InternedStringHandle::InternedStringHandle()

extern "C" {
    extern short DAT_143830482;
    extern long DAT_143830480;
    extern char DAT_143830478[];
}

struct InternedStringRefCounted
{
    void* vftable;      // +0x0
    union {
        long refCount;  // +0x8
        struct { short countLo; short flagsHi; };  // +0x8 / +0xa
    };
};

namespace {
struct InternedStringHandle
{
    InternedStringRefCounted* m_ptr;
    InternedStringHandle();
};

InternedStringHandle::InternedStringHandle()
{
    m_ptr = 0;
    if (DAT_143830482)
    {
        long old, n;
        do {
            old = DAT_143830480;
            long t = (old + 1) ^ old;
            n = (t & 0xffff) ^ old;
        } while (_InterlockedCompareExchange(&DAT_143830480, n, old) != old);
    }
    InternedStringRefCounted* p = m_ptr;
    if (p && p->flagsHi)
    {
        long old, n;
        do {
            old = p->refCount;
            long t = (old - 1) ^ old;
            n = (t & 0xffff) ^ old;
        } while (_InterlockedCompareExchange(&p->refCount, n, old) != old);
        if ((short)n == 0)
        {
            typedef void (*Fn)(void*);
            Fn* vt = *(Fn**)p;
            vt[3](p);
        }
    }
    m_ptr = (InternedStringRefCounted*)DAT_143830478;
}
}
}   // namespace f4m_1417cd600

// @f4 0x1417cda10
namespace f4m_1417cda10 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    int m20; // +0x20
    uint8_t pad24[0x4];
    void* m28; // +0x28
    void* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
    void* m40; // +0x40
    uint32_t m48; // +0x48
    uint32_t m4c; // +0x4c
    void* __restrict m50; // +0x50
    int m58; // +0x58
    unsigned int m5c; // +0x5c
};

struct Object2
{
    uint8_t pad0[0x10];
    void* __restrict m10; // +0x10
};

extern unsigned char DAT_142dc7e48[];
void FUN_1417d5260(void*, void*, void*, int) throw();
void* FUN_1417cda10(Object* apArg1, Object2* apArg2, void* apArg3, uint32_t apArg4)
{
    apArg1->m8 = 0xffff0000;
    apArg1->mc = 0;
    apArg1->m0 = DAT_142dc7e48;
    apArg1->m10 = apArg2;
    auto t1 = apArg2->m10;
    FUN_1417d5260(((t1)), &apArg1->m18, apArg3, apArg4);
    apArg1->m20 = apArg4;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    (&apArg1->m3c)[0] = 0x80000000;
    apArg1->m40 = 0;
    (&apArg1->m48)[0] = 0;
    (&apArg1->m4c)[0] = 0x80000000;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    apArg1->m5c = 0x80000000;
    return apArg1;
}
}   // namespace f4m_1417cda10

// @f4 0x1417cdb90
namespace f4m_1417cdb90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* __restrict m0; // +0x0
    bool pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[24];
    Object3* __restrict m18; // +0x18
};

struct Object3
{
    virtual void vf1() throw();
    virtual void vf0() throw();
    virtual void vf2();
    virtual void vf3() throw();
    virtual void vf4(void*, unsigned int);
};

extern bool DAT_142dc79b0[];
extern unsigned char DAT_142dc8198[];

void* FUN_1417cdb90(Object* apArg1)
{
    apArg1->m0 = DAT_142dc8198;
    int value2;
    Object3* value3;
    value3 = apArg1->m20->m18;
    value2 = (&apArg1->m1c)[0];
    (&apArg1->m18)[0] = 0;
    if (0 <= value2)
    {
        value3->vf4((apArg1->m10), value2 & 0x3fffffff);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    (&apArg1->m0)[0] = DAT_142dc79b0;
    return DAT_142dc79b0;
}
}   // namespace f4m_1417cdb90

// @f4 0x1417cdcb0
namespace f4m_1417cdcb0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3() throw();
    virtual void* vf4(void*, int);
};

extern unsigned char DAT_142dc79b0[];
extern unsigned char DAT_142dc9098[];

void* FUN_1417cdcb0(Object* apArg1)
{
    apArg1->m0 = DAT_142dc9098;
    Object3* value3 = apArg1->m20->m18;
    int value2 = (&apArg1->m1c)[0];
    (&apArg1->m18)[0] = 0;
    if (value2 >= 0)
    {
        auto t1 = apArg1->m10;
        value3->vf4(t1, 8 * (value2 & 0x3fffffff));
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = DAT_142dc79b0;
    return DAT_142dc79b0;
}
}   // namespace f4m_1417cdcb0

// @f4 0x1417cdd10
namespace f4m_1417cdd10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3() throw();
    virtual void* vf4(void*, int);
};

extern unsigned char DAT_142dc79b0[];
extern unsigned char DAT_142dc8b98[];

void* FUN_1417cdd10(Object* apArg1)
{
    apArg1->m0 = DAT_142dc8b98;
    Object3* value3 = apArg1->m20->m18;
    int value2 = (&apArg1->m1c)[0];
    (&apArg1->m18)[0] = 0;
    if (value2 >= 0)
    {
        auto t1 = apArg1->m10;
        value3->vf4(t1, 8 * (value2 & 0x3fffffff));
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = DAT_142dc79b0;
    return DAT_142dc79b0;
}
}   // namespace f4m_1417cdd10

// @f4 0x1417cdd70
namespace f4m_1417cdd70 {
extern unsigned __int64 DAT_14382a4c8;

// Havok array: data buffer, element count, capacity/flags word.
struct HkArrayDataArrayImpl
{
    void* m_data;             // 0x0
    int m_size;               // 0x8
    int m_capacityAndFlags;   // 0xc
};

struct HkContainerTempAllocatorVtable
{
    void* reserved[4];        // 0x00 .. 0x1f
    void (*bufFree)(void* allocator, void* data, unsigned int byteCount); // 0x20
};

// hkArray<hkDataArrayImpl *, hkContainerTempAllocator>::~hkArray  // src: PDB 1.10.155
void FUN_1417cdd70(HkArrayDataArrayImpl* array)
{
    int capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        ((HkContainerTempAllocatorVtable*)DAT_14382a4c8)->bufFree(
            &DAT_14382a4c8, array->m_data, (capacityAndFlags & 0x3fffffff) * 8);
        array->m_data = nullptr;
        array->m_capacityAndFlags = 0x80000000;
    }
    else
    {
        array->m_data = nullptr;
        array->m_capacityAndFlags = 0x80000000;
    }
}
}   // namespace f4m_1417cdd70

// @f4 0x1417cddd0
namespace f4m_1417cddd0 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char DAT_14382a4d0;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void FUN_1417cddd0();
};

void BufferStub::FUN_1417cddd0()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&DAT_14382a4d0;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1417cddd0

// @f4 0x1417cde30
namespace f4m_1417cde30 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char DAT_14382a4d0;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void FUN_1417cde30();
};

void BufferStub::FUN_1417cde30()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&DAT_14382a4d0;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1417cde30

// @f4 0x1417cde90
namespace f4m_1417cde90 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char DAT_14382a4c8;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void FUN_1417cde90();
};

void BufferStub::FUN_1417cde90()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&DAT_14382a4c8;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1417cde90

// @f4 0x1417cdef0
namespace f4m_1417cdef0 {
struct _1417cdef0_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void __fastcall Free(void* p, uint32_t bytes) = 0;
};

extern "C" uint8_t DAT_14382a4d0[];

struct _1417cdef0_Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void _1417cdef0_Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_1417cdef0_Alloc*)DAT_14382a4d0)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0x18);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace f4m_1417cdef0

// @f4 0x1417cdf50
namespace f4m_1417cdf50 {
struct ScratchAllocator
{
    virtual ~ScratchAllocator();
    virtual void* Allocate(uint32_t bytes);
    virtual void Reset();
    virtual void Trim();
    virtual void Release(void* memory, uint32_t bytes);
};

extern ScratchAllocator DAT_14382a4d0;

struct ScratchArray
{
    void* entries;
    uint32_t size;
    int32_t capacityAndFlags;

    void FUN_1417cdf50();
};

inline void ReleaseScratchBuffer(void* buffer, uint32_t bytes)
{
    ScratchAllocator* allocator = &DAT_14382a4d0;
    allocator->Release(buffer, bytes);
}

void ScratchArray::FUN_1417cdf50()
{
    int32_t capacity = capacityAndFlags;
    size = 0;
    if (capacity >= 0)
    {
        ReleaseScratchBuffer(entries, (capacity & 0x3fffffff) * 16u);
    }
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1417cdf50

// @f4 0x1417cdfb0
namespace f4m_1417cdfb0 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator1417cdfb0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char DAT_14382a4d0[];

// A 16-byte element.
struct Item1417cdfb0 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray1417cdfb0 {
    Item1417cdfb0* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void FUN_1417cdfb0();
};

// hkArray::clearAndDeallocate.
void HavokArray1417cdfb0::FUN_1417cdfb0()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator1417cdfb0*>(DAT_14382a4d0)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item1417cdfb0)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_1417cdfb0
