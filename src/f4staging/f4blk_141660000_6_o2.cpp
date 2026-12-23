// src/f4staging/f4blk_141660000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x1416665c0
namespace f4m_1416665c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_1416665c0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_1416665c0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_1416665c0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_1416665c0 { uint8_t data[48]; };

struct DynamicStack_1416665c0 {
    Slot_1416665c0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_1416665c0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_1416665c0(int32_t cap);
    __forceinline ~DynamicStack_1416665c0();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_1416665c0 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_1416665c0* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_1416665c0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_1416665c0(hkLifoAllocator_1416665c0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_1416665c0(hkLifoAllocator_1416665c0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_1416665c0::DynamicStack_1416665c0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_1416665c0* alloc = (hkLifoAllocator_1416665c0*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_1416665c0) + 0x7f) & ~0x7f;
    Slot_1416665c0* p = (Slot_1416665c0*)FastBlockAlloc_1416665c0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_1416665c0::~DynamicStack_1416665c0() {
    Slot_1416665c0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_1416665c0) + 0x7f) & ~0x7f;
    hkLifoAllocator_1416665c0* alloc = (hkLifoAllocator_1416665c0*)TlsGetValue(DAT_145b02960);
    FastBlockFree_1416665c0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_1416665c0));
    }
}

struct hkAabb_1416665c0 {
    __m128 min;
    __m128 max;
    __forceinline void set(__m128 a, __m128 b) { min = a; max = b; }
};

struct AabbNearMissWrap_1416665c0 {
    void* query;
    uint64_t unk08;
    hkAabb_1416665c0 aabb;
    hkAabb_1416665c0 nearMiss;
};

extern "C" void FUN_141685aa0(const void* tree, DynamicStack_1416665c0& stack, AabbNearMissWrap_1416665c0& wrap);

// src: PC_PDB_2019 0x1416665c0
void aabbOverlapsNearMiss_1416665c0(const void* tree, const hkAabb_1416665c0& aabb, void* query, hkAabb_1416665c0& nearMissOut) {
    AabbNearMissWrap_1416665c0 wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    wrap.nearMiss = nearMissOut;
    {
        DynamicStack_1416665c0 stack(64);
        FUN_141685aa0(tree, stack, wrap);
    }
    nearMissOut.set(wrap.nearMiss.min, wrap.nearMiss.max);
}
}   // namespace f4m_1416665c0

// @f4 0x141666740
namespace f4m_141666740 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141666740 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141666740 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141666740*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141666740 { uint8_t data[48]; };

struct DynamicStack_141666740 {
    Slot_141666740* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141666740* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141666740(int32_t cap);
    __forceinline ~DynamicStack_141666740();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_141666740 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_141666740* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_141666740* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141666740(hkLifoAllocator_141666740* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_141666740(hkLifoAllocator_141666740* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_141666740::DynamicStack_141666740(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141666740* alloc = (hkLifoAllocator_141666740*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141666740) + 0x7f) & ~0x7f;
    Slot_141666740* p = (Slot_141666740*)FastBlockAlloc_141666740(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141666740::~DynamicStack_141666740() {
    Slot_141666740* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141666740) + 0x7f) & ~0x7f;
    hkLifoAllocator_141666740* alloc = (hkLifoAllocator_141666740*)TlsGetValue(DAT_145b02960);
    FastBlockFree_141666740(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_141666740));
    }
}

struct hkAabb_141666740 {
    __m128 min;
    __m128 max;
    __forceinline void set(__m128 a, __m128 b) { min = a; max = b; }
};

struct AabbNearMissWrap_141666740 {
    void* query;
    uint64_t unk08;
    hkAabb_141666740 aabb;
    hkAabb_141666740 nearMiss;
};

extern "C" void FUN_141686000(const void* tree, DynamicStack_141666740& stack, AabbNearMissWrap_141666740& wrap);

// src: PC_PDB_2019 0x141666740
void aabbOverlapsNearMiss_141666740(const void* tree, const hkAabb_141666740& aabb, void* query, hkAabb_141666740& nearMissOut) {
    AabbNearMissWrap_141666740 wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    wrap.nearMiss = nearMissOut;
    {
        DynamicStack_141666740 stack(64);
        FUN_141686000(tree, stack, wrap);
    }
    nearMissOut.set(wrap.nearMiss.min, wrap.nearMiss.max);
}
}   // namespace f4m_141666740

// @f4 0x1416668c0
namespace f4m_1416668c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_1416668c0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_1416668c0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_1416668c0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_1416668c0 { uint8_t data[48]; };

struct DynamicStack_1416668c0 {
    Slot_1416668c0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_1416668c0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_1416668c0(int32_t cap);
    __forceinline ~DynamicStack_1416668c0();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_1416668c0 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_1416668c0* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_1416668c0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_1416668c0(hkLifoAllocator_1416668c0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_1416668c0(hkLifoAllocator_1416668c0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_1416668c0::DynamicStack_1416668c0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_1416668c0* alloc = (hkLifoAllocator_1416668c0*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_1416668c0) + 0x7f) & ~0x7f;
    Slot_1416668c0* p = (Slot_1416668c0*)FastBlockAlloc_1416668c0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_1416668c0::~DynamicStack_1416668c0() {
    Slot_1416668c0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_1416668c0) + 0x7f) & ~0x7f;
    hkLifoAllocator_1416668c0* alloc = (hkLifoAllocator_1416668c0*)TlsGetValue(DAT_145b02960);
    FastBlockFree_1416668c0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_1416668c0));
    }
}

struct hkAabb_1416668c0 {
    __m128 min;
    __m128 max;
};

struct AabbWrap_1416668c0 {
    void* query;
    uint64_t unk08;
    hkAabb_1416668c0 aabb;
};

extern "C" void FUN_1416866b0(const void* tree, DynamicStack_1416668c0& stack, AabbWrap_1416668c0& wrap);

// src: PC_PDB_2019 0x1416668c0
void aabbOverlaps_1416668c0(const void* tree, const hkAabb_1416668c0& aabb, void* query) {
    AabbWrap_1416668c0 wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    DynamicStack_1416668c0 stack(64);
    FUN_1416866b0(tree, stack, wrap);
}
}   // namespace f4m_1416668c0

// @f4 0x141666a00
namespace f4m_141666a00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141666a00 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141666a00 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141666a00*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141666a00 { uint8_t data[48]; };

struct DynamicStack_141666a00 {
    Slot_141666a00* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141666a00* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141666a00(int32_t cap);
    __forceinline ~DynamicStack_141666a00();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_141666a00 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_141666a00* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_141666a00* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141666a00(hkLifoAllocator_141666a00* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_141666a00(hkLifoAllocator_141666a00* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_141666a00::DynamicStack_141666a00(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141666a00* alloc = (hkLifoAllocator_141666a00*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141666a00) + 0x7f) & ~0x7f;
    Slot_141666a00* p = (Slot_141666a00*)FastBlockAlloc_141666a00(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141666a00::~DynamicStack_141666a00() {
    Slot_141666a00* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141666a00) + 0x7f) & ~0x7f;
    hkLifoAllocator_141666a00* alloc = (hkLifoAllocator_141666a00*)TlsGetValue(DAT_145b02960);
    FastBlockFree_141666a00(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_141666a00));
    }
}

struct hkAabb_141666a00 {
    __m128 min;
    __m128 max;
};

struct AabbWrap_141666a00 {
    void* query;
    uint64_t unk08;
    hkAabb_141666a00 aabb;
};

extern "C" void FUN_141686b20(const void* tree, DynamicStack_141666a00& stack, AabbWrap_141666a00& wrap);

// src: PC_PDB_2019 0x141666a00
void aabbOverlaps_141666a00(const void* tree, const hkAabb_141666a00& aabb, void* query) {
    AabbWrap_141666a00 wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    DynamicStack_141666a00 stack(64);
    FUN_141686b20(tree, stack, wrap);
}
}   // namespace f4m_141666a00
