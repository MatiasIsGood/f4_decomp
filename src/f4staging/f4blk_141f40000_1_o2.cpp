// src/f4staging/f4blk_141f40000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x141f41df0
namespace f4m_141f41df0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141f41df0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141f41df0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141f41df0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141f41df0 { uint8_t data[48]; };

struct DynamicStack_141f41df0 {
    Slot_141f41df0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141f41df0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141f41df0(int32_t cap);
    __forceinline ~DynamicStack_141f41df0();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_141f41df0 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_141f41df0* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_141f41df0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141f41df0(hkLifoAllocator_141f41df0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_141f41df0(hkLifoAllocator_141f41df0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_141f41df0::DynamicStack_141f41df0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141f41df0* alloc = (hkLifoAllocator_141f41df0*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141f41df0) + 0x7f) & ~0x7f;
    Slot_141f41df0* p = (Slot_141f41df0*)FastBlockAlloc_141f41df0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141f41df0::~DynamicStack_141f41df0() {
    Slot_141f41df0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141f41df0) + 0x7f) & ~0x7f;
    hkLifoAllocator_141f41df0* alloc = (hkLifoAllocator_141f41df0*)TlsGetValue(DAT_145b02960);
    FastBlockFree_141f41df0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_141f41df0));
    }
}

extern "C" void FUN_141f41420(const void* tree, DynamicStack_141f41df0& stack, void* query);

// src: PC_PDB_2019 0x141f41df0
void unary_141f41df0(const void* tree, void* query) {
    DynamicStack_141f41df0 stack(64);
    FUN_141f41420(tree, stack, query);
}
}   // namespace f4m_141f41df0

// @f4 0x141f41f20
namespace f4m_141f41f20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141f41f20 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141f41f20 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141f41f20*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141f41f20 { uint8_t data[48]; };

struct DynamicStack_141f41f20 {
    Slot_141f41f20* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141f41f20* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141f41f20(int32_t cap);
    __forceinline ~DynamicStack_141f41f20();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_141f41f20 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_141f41f20* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_141f41f20* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141f41f20(hkLifoAllocator_141f41f20* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_141f41f20(hkLifoAllocator_141f41f20* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_141f41f20::DynamicStack_141f41f20(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141f41f20* alloc = (hkLifoAllocator_141f41f20*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141f41f20) + 0x7f) & ~0x7f;
    Slot_141f41f20* p = (Slot_141f41f20*)FastBlockAlloc_141f41f20(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141f41f20::~DynamicStack_141f41f20() {
    Slot_141f41f20* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141f41f20) + 0x7f) & ~0x7f;
    hkLifoAllocator_141f41f20* alloc = (hkLifoAllocator_141f41f20*)TlsGetValue(DAT_145b02960);
    FastBlockFree_141f41f20(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_141f41f20));
    }
}

extern "C" void FUN_141f418f0(const void* tree, DynamicStack_141f41f20& stack, void* query);

// src: PC_PDB_2019 0x141f41f20
void unary_141f41f20(const void* tree, void* query) {
    DynamicStack_141f41f20 stack(64);
    FUN_141f418f0(tree, stack, query);
}
}   // namespace f4m_141f41f20
