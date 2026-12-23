// src/f4staging/f4blk_141800000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x14180b2f0
namespace f4m_14180b2f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_14180b2f0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_14180b2f0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_14180b2f0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

typedef uint32_t Slot_14180b2f0;

struct DynamicStack_14180b2f0 {
    Slot_14180b2f0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_14180b2f0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_14180b2f0(int32_t cap);
    __forceinline ~DynamicStack_14180b2f0();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_14180b2f0 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_14180b2f0* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_14180b2f0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_14180b2f0(hkLifoAllocator_14180b2f0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_14180b2f0(hkLifoAllocator_14180b2f0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_14180b2f0::DynamicStack_14180b2f0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_14180b2f0* alloc = (hkLifoAllocator_14180b2f0*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_14180b2f0) + 0x7f) & ~0x7f;
    Slot_14180b2f0* p = (Slot_14180b2f0*)FastBlockAlloc_14180b2f0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_14180b2f0::~DynamicStack_14180b2f0() {
    Slot_14180b2f0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_14180b2f0) + 0x7f) & ~0x7f;
    hkLifoAllocator_14180b2f0* alloc = (hkLifoAllocator_14180b2f0*)TlsGetValue(DAT_145b02960);
    FastBlockFree_14180b2f0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_14180b2f0));
    }
}

extern "C" void FUN_14180b420(const void* tree, DynamicStack_14180b2f0& stack, void* query);

// src: PC_PDB_2019 0x14180b2f0
void unary_14180b2f0(const void* tree, void* query) {
    DynamicStack_14180b2f0 stack(64);
    FUN_14180b420(tree, stack, query);
}
}   // namespace f4m_14180b2f0

// @f4 0x14180b7f0
namespace f4m_14180b7f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_14180b7f0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_14180b7f0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_14180b7f0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_14180b7f0 { uint8_t data[8]; };

struct DynamicStack_14180b7f0 {
    Slot_14180b7f0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_14180b7f0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_14180b7f0(int32_t cap);
    __forceinline ~DynamicStack_14180b7f0();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_14180b7f0 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_14180b7f0* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_14180b7f0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_14180b7f0(hkLifoAllocator_14180b7f0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_14180b7f0(hkLifoAllocator_14180b7f0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_14180b7f0::DynamicStack_14180b7f0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_14180b7f0* alloc = (hkLifoAllocator_14180b7f0*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_14180b7f0) + 0x7f) & ~0x7f;
    Slot_14180b7f0* p = (Slot_14180b7f0*)FastBlockAlloc_14180b7f0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_14180b7f0::~DynamicStack_14180b7f0() {
    Slot_14180b7f0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_14180b7f0) + 0x7f) & ~0x7f;
    hkLifoAllocator_14180b7f0* alloc = (hkLifoAllocator_14180b7f0*)TlsGetValue(DAT_145b02960);
    FastBlockFree_14180b7f0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_14180b7f0));
    }
}

extern "C" void FUN_14180b920(const void* tree, DynamicStack_14180b7f0& stack, void* query);

// src: PC_PDB_2019 0x14180b7f0
void unary_14180b7f0(const void* tree, void* query) {
    DynamicStack_14180b7f0 stack(64);
    FUN_14180b920(tree, stack, query);
}
}   // namespace f4m_14180b7f0

// @f4 0x14180bc30
namespace f4m_14180bc30 {
// src: PC_PDB_2019 0x14180bc30

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct LifoAlloc_14180bc30 {
    uint8_t pad00[0x10];
    int32_t m_elemCap;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

extern "C" void* FUN_141506f20(LifoAlloc_14180bc30* alloc, int32_t size);

struct hkLocalArray_14180bc30 {
    int32_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    int32_t* m_localMemory;
    int32_t m_initialCapacity;
};

hkLocalArray_14180bc30* FUN_14180bc30(hkLocalArray_14180bc30* self, int32_t capacity) {
    int32_t cap = (capacity > 0x40) ? capacity : 0x40;
    self->m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    self->m_data = nullptr;
    self->m_size = 0;
    self->m_initialCapacity = cap;
    int32_t* mem = nullptr;
    if (cap != 0) {
        auto* alloc = static_cast<LifoAlloc_14180bc30*>(TlsGetValue(DAT_145b02960));
        int32_t bytes = (cap * 4 + 0x7f) & ~0x7f;
        uint8_t* cur = alloc->m_cur;
        uint8_t* nxt = cur + static_cast<int64_t>(bytes);
        if (bytes <= alloc->m_elemCap && nxt <= alloc->m_end) {
            alloc->m_cur = nxt;
            mem = reinterpret_cast<int32_t*>(cur);
        } else {
            mem = static_cast<int32_t*>(FUN_141506f20(alloc, bytes));
        }
    }
    self->m_data = mem;
    self->m_localMemory = mem;
    self->m_capacityAndFlags = cap | static_cast<int32_t>(0x80000000u);
    return self;
}
}   // namespace f4m_14180bc30

// @f4 0x14180bcc0
namespace f4m_14180bcc0 {
extern unsigned long DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

class hkLifoAllocator
{
protected:
    void* allocateFromNewSlab(int bytes);

public:
    uint8_t pad0[0x10];
    int m10;
    uint8_t pad14[4];
    void* m18;
    void* m20;
};

class hkLifoAllocatorAccess : public hkLifoAllocator
{
public:
    void* callAllocate(int bytes)
    {
        return allocateFromNewSlab(bytes);
    }
};

namespace hkcdTreeQueriesStacks
{
template <int N, typename T>
class Dynamic
{
public:
    Dynamic(int reserve);

private:
    uint8_t m_stack[0x20];
};
}

// src: PC_PDB_2019 0x14180bcc0
hkcdTreeQueriesStacks::Dynamic<64, unsigned __int64>::Dynamic(int reserve)
{
    int capacity = 0x40;
    if (reserve > capacity)
        capacity = reserve;

    *(int*)(m_stack + 0xc) = 0x80000000;
    *(void**)m_stack = nullptr;
    *(int*)(m_stack + 8) = 0;
    *(int*)(m_stack + 0x18) = capacity;

    void* storage = nullptr;
    if (capacity != 0)
    {
        hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
        int bytes = (capacity * 8 + 0x7f) & 0xffffff80;
        void* oldTop = allocator->m18;
        void* newTop = (void*)((uint8_t*)oldTop + (intptr_t)bytes);
        if (bytes <= allocator->m10 && newTop <= allocator->m20)
        {
            allocator->m18 = newTop;
            storage = oldTop;
        }
        else
        {
            storage = ((hkLifoAllocatorAccess*)allocator)->callAllocate(bytes);
        }
    }

    *(void**)m_stack = storage;
    *(void**)(m_stack + 0x10) = storage;
    *(int*)(m_stack + 0xc) = capacity | 0x80000000;
}
}   // namespace f4m_14180bcc0

// @f4 0x14180bff0
namespace f4m_14180bff0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// TLS slot holding the calling thread's hkMemoryRouter.
extern unsigned long DAT_145b02960;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkLifoAllocator : public hkMemoryAllocator
{
public:
    void* fastBlockAlloc(int numBytes)
    {
        const int alignedSize = (numBytes + 127) & ~127;
        void* result = m_cur;
        void* next = static_cast<char*>(m_cur) + alignedSize;
        if (alignedSize <= m_slabSize && next <= m_end)
        {
            m_cur = next;
        }
        else
        {
            result = allocateFromNewSlab(alignedSize);
        }
        return result;
    }

protected:
    void* allocateFromNewSlab(int nbytes);

public:
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
};

// The router's lifo stack allocator is its first member.
inline hkLifoAllocator& GetThreadStack()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
}

struct hkContainerHeapAllocator;

template <class T, class Allocator>
class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x14180bff0
template <>
hkLocalArray<unsigned __int64>::hkLocalArray(int capacity)
    : m_initialCapacity(capacity)
{
    unsigned __int64* memory = 0;
    if (capacity)
    {
        memory = static_cast<unsigned __int64*>(GetThreadStack().fastBlockAlloc(capacity * static_cast<int>(sizeof(unsigned __int64))));
    }
    m_data = memory;
    m_localMemory = memory;
    m_capacityAndFlags = capacity | 0x80000000;
}
}   // namespace f4m_14180bff0
