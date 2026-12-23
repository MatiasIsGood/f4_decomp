// src/f4staging/f4blk_141540000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141546000
namespace f4m_141546000 {
struct hkMemoryAllocator_141546000 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t DAT_145b02960;
extern uint8_t DAT_14382a4d0[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall FUN_141506f20(void* lifo, int32_t alignedBytes);
void __fastcall FUN_141507190(void* lifo, void* ptr, int32_t numBytes);
void __fastcall FUN_1415661f0(const void* tree, void* stack, void* wrapper);
}

struct Elem_141546000 {
    uint8_t raw[48];
};

struct hkLifoAllocator_141546000 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141546000 {
    Elem_141546000* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141546000* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141546000(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141546000* lifo = static_cast<hkLifoAllocator_141546000*>(TlsGetValue(DAT_145b02960));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141546000))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141546000* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141546000*>(cur);
        } else {
            mem = static_cast<Elem_141546000*>(FUN_141506f20(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141546000() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141546000* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141546000))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141546000* lifo = static_cast<hkLifoAllocator_141546000*>(TlsGetValue(DAT_145b02960));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            FUN_141507190(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_141546000*>(DAT_14382a4d0)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141546000)));
        }
    }
};

struct Ray_141546000 {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper_141546000 {
    void* collector;
    uint64_t pad08;
    Ray_141546000 ray;
    __m128 halfExtents;
    uint32_t pad50;
};

// Allocates a LIFO-backed traversal stack and runs an AABB cast tree query.
// src: PC_PDB_2019 0x141546000
void hkcdTreeQueries_aabbCast_141546000(const void* tree, const Ray_141546000& ray, const __m128& halfExtents, void* collector) {
    Wrapper_141546000 w;
    w.collector = collector;
    w.ray = ray;
    w.halfExtents = halfExtents;
    hkLocalArray_141546000 stack(0x40);
    FUN_1415661f0(tree, &stack, &w);
}
}   // namespace f4m_141546000

// @f4 0x1415462e0
namespace f4m_1415462e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_1415462e0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_1415462e0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_1415462e0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_1415462e0 { uint8_t data[48]; };

struct DynamicStack_1415462e0 {
    Slot_1415462e0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_1415462e0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_1415462e0(int32_t cap);
    __forceinline ~DynamicStack_1415462e0();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_1415462e0 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_1415462e0* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_1415462e0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_1415462e0(hkLifoAllocator_1415462e0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_1415462e0(hkLifoAllocator_1415462e0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_1415462e0::DynamicStack_1415462e0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_1415462e0* alloc = (hkLifoAllocator_1415462e0*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_1415462e0) + 0x7f) & ~0x7f;
    Slot_1415462e0* p = (Slot_1415462e0*)FastBlockAlloc_1415462e0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_1415462e0::~DynamicStack_1415462e0() {
    Slot_1415462e0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_1415462e0) + 0x7f) & ~0x7f;
    hkLifoAllocator_1415462e0* alloc = (hkLifoAllocator_1415462e0*)TlsGetValue(DAT_145b02960);
    FastBlockFree_1415462e0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_1415462e0));
    }
}

struct hkAabb_1415462e0 {
    __m128 min;
    __m128 max;
    __forceinline void set(__m128 a, __m128 b) { min = a; max = b; }
};

struct AabbNearMissWrap_1415462e0 {
    void* query;
    uint64_t unk08;
    hkAabb_1415462e0 aabb;
    hkAabb_1415462e0 nearMiss;
};

extern "C" void FUN_141567550(const void* tree, DynamicStack_1415462e0& stack, AabbNearMissWrap_1415462e0& wrap);

// src: PC_PDB_2019 0x1415462e0
void aabbOverlapsNearMiss_1415462e0(const void* tree, const hkAabb_1415462e0& aabb, void* query, hkAabb_1415462e0& nearMissOut) {
    AabbNearMissWrap_1415462e0 wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    wrap.nearMiss = nearMissOut;
    {
        DynamicStack_1415462e0 stack(64);
        FUN_141567550(tree, stack, wrap);
    }
    nearMissOut.set(wrap.nearMiss.min, wrap.nearMiss.max);
}
}   // namespace f4m_1415462e0

// @f4 0x141546460
namespace f4m_141546460 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141546460 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141546460 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141546460*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141546460 { uint8_t data[48]; };

struct DynamicStack_141546460 {
    Slot_141546460* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141546460* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141546460(int32_t cap);
    __forceinline ~DynamicStack_141546460();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_141546460 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_141546460* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_141546460* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141546460(hkLifoAllocator_141546460* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_141546460(hkLifoAllocator_141546460* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_141546460::DynamicStack_141546460(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141546460* alloc = (hkLifoAllocator_141546460*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141546460) + 0x7f) & ~0x7f;
    Slot_141546460* p = (Slot_141546460*)FastBlockAlloc_141546460(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141546460::~DynamicStack_141546460() {
    Slot_141546460* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141546460) + 0x7f) & ~0x7f;
    hkLifoAllocator_141546460* alloc = (hkLifoAllocator_141546460*)TlsGetValue(DAT_145b02960);
    FastBlockFree_141546460(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_141546460));
    }
}

struct hkAabb_141546460 {
    __m128 min;
    __m128 max;
    __forceinline void set(__m128 a, __m128 b) { min = a; max = b; }
};

struct AabbNearMissWrap_141546460 {
    void* query;
    uint64_t unk08;
    hkAabb_141546460 aabb;
    hkAabb_141546460 nearMiss;
};

extern "C" void FUN_141567ed0(const void* tree, DynamicStack_141546460& stack, AabbNearMissWrap_141546460& wrap);

// src: PC_PDB_2019 0x141546460
void aabbOverlapsNearMiss_141546460(const void* tree, const hkAabb_141546460& aabb, void* query, hkAabb_141546460& nearMissOut) {
    AabbNearMissWrap_141546460 wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    wrap.nearMiss = nearMissOut;
    {
        DynamicStack_141546460 stack(64);
        FUN_141567ed0(tree, stack, wrap);
    }
    nearMissOut.set(wrap.nearMiss.min, wrap.nearMiss.max);
}
}   // namespace f4m_141546460

// @f4 0x1415465e0
namespace f4m_1415465e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_1415465e0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_1415465e0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_1415465e0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_1415465e0 { uint8_t data[48]; };

struct DynamicStack_1415465e0 {
    Slot_1415465e0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_1415465e0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_1415465e0(int32_t cap);
    __forceinline ~DynamicStack_1415465e0();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_1415465e0 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_1415465e0* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_1415465e0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_1415465e0(hkLifoAllocator_1415465e0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_1415465e0(hkLifoAllocator_1415465e0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_1415465e0::DynamicStack_1415465e0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_1415465e0* alloc = (hkLifoAllocator_1415465e0*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_1415465e0) + 0x7f) & ~0x7f;
    Slot_1415465e0* p = (Slot_1415465e0*)FastBlockAlloc_1415465e0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_1415465e0::~DynamicStack_1415465e0() {
    Slot_1415465e0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_1415465e0) + 0x7f) & ~0x7f;
    hkLifoAllocator_1415465e0* alloc = (hkLifoAllocator_1415465e0*)TlsGetValue(DAT_145b02960);
    FastBlockFree_1415465e0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_1415465e0));
    }
}

struct hkAabb_1415465e0 {
    __m128 min;
    __m128 max;
    __forceinline void set(__m128 a, __m128 b) { min = a; max = b; }
};

struct AabbNearMissWrap_1415465e0 {
    void* query;
    uint64_t unk08;
    hkAabb_1415465e0 aabb;
    hkAabb_1415465e0 nearMiss;
};

extern "C" void FUN_141568730(const void* tree, DynamicStack_1415465e0& stack, AabbNearMissWrap_1415465e0& wrap);

// src: PC_PDB_2019 0x1415465e0
void aabbOverlapsNearMiss_1415465e0(const void* tree, const hkAabb_1415465e0& aabb, void* query, hkAabb_1415465e0& nearMissOut) {
    AabbNearMissWrap_1415465e0 wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    wrap.nearMiss = nearMissOut;
    {
        DynamicStack_1415465e0 stack(64);
        FUN_141568730(tree, stack, wrap);
    }
    nearMissOut.set(wrap.nearMiss.min, wrap.nearMiss.max);
}
}   // namespace f4m_1415465e0

// @f4 0x141546760
namespace f4m_141546760 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141546760 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141546760 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141546760*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141546760 { uint8_t data[48]; };

struct DynamicStack_141546760 {
    Slot_141546760* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141546760* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141546760(int32_t cap);
    __forceinline ~DynamicStack_141546760();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_141546760 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_141546760* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_141546760* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141546760(hkLifoAllocator_141546760* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_141546760(hkLifoAllocator_141546760* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_141546760::DynamicStack_141546760(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141546760* alloc = (hkLifoAllocator_141546760*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141546760) + 0x7f) & ~0x7f;
    Slot_141546760* p = (Slot_141546760*)FastBlockAlloc_141546760(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141546760::~DynamicStack_141546760() {
    Slot_141546760* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141546760) + 0x7f) & ~0x7f;
    hkLifoAllocator_141546760* alloc = (hkLifoAllocator_141546760*)TlsGetValue(DAT_145b02960);
    FastBlockFree_141546760(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_141546760));
    }
}

struct hkAabb_141546760 {
    __m128 min;
    __m128 max;
};

struct AabbWrap_141546760 {
    void* query;
    uint64_t unk08;
    hkAabb_141546760 aabb;
};

extern "C" void FUN_141568ff0(const void* tree, DynamicStack_141546760& stack, AabbWrap_141546760& wrap);

// src: PC_PDB_2019 0x141546760
void aabbOverlaps_141546760(const void* tree, const hkAabb_141546760& aabb, void* query) {
    AabbWrap_141546760 wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    DynamicStack_141546760 stack(64);
    FUN_141568ff0(tree, stack, wrap);
}
}   // namespace f4m_141546760

// @f4 0x1415468a0
namespace f4m_1415468a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_1415468a0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_1415468a0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_1415468a0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_1415468a0 { uint8_t data[48]; };

struct DynamicStack_1415468a0 {
    Slot_1415468a0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_1415468a0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_1415468a0(int32_t cap);
    __forceinline ~DynamicStack_1415468a0();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_1415468a0 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_1415468a0* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_1415468a0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_1415468a0(hkLifoAllocator_1415468a0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_1415468a0(hkLifoAllocator_1415468a0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_1415468a0::DynamicStack_1415468a0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_1415468a0* alloc = (hkLifoAllocator_1415468a0*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_1415468a0) + 0x7f) & ~0x7f;
    Slot_1415468a0* p = (Slot_1415468a0*)FastBlockAlloc_1415468a0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_1415468a0::~DynamicStack_1415468a0() {
    Slot_1415468a0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_1415468a0) + 0x7f) & ~0x7f;
    hkLifoAllocator_1415468a0* alloc = (hkLifoAllocator_1415468a0*)TlsGetValue(DAT_145b02960);
    FastBlockFree_1415468a0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_1415468a0));
    }
}

struct hkAabb_1415468a0 {
    __m128 min;
    __m128 max;
};

struct AabbWrap_1415468a0 {
    void* query;
    uint64_t unk08;
    hkAabb_1415468a0 aabb;
};

extern "C" void FUN_1415697b0(const void* tree, DynamicStack_1415468a0& stack, AabbWrap_1415468a0& wrap);

// src: PC_PDB_2019 0x1415468a0
void aabbOverlaps_1415468a0(const void* tree, const hkAabb_1415468a0& aabb, void* query) {
    AabbWrap_1415468a0 wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    DynamicStack_1415468a0 stack(64);
    FUN_1415697b0(tree, stack, wrap);
}
}   // namespace f4m_1415468a0

// @f4 0x1415469e0
namespace f4m_1415469e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_1415469e0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_1415469e0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_1415469e0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_1415469e0 { uint8_t data[48]; };

struct DynamicStack_1415469e0 {
    Slot_1415469e0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_1415469e0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_1415469e0(int32_t cap);
    __forceinline ~DynamicStack_1415469e0();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_1415469e0 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_1415469e0* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_1415469e0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_1415469e0(hkLifoAllocator_1415469e0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_1415469e0(hkLifoAllocator_1415469e0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_1415469e0::DynamicStack_1415469e0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_1415469e0* alloc = (hkLifoAllocator_1415469e0*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_1415469e0) + 0x7f) & ~0x7f;
    Slot_1415469e0* p = (Slot_1415469e0*)FastBlockAlloc_1415469e0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_1415469e0::~DynamicStack_1415469e0() {
    Slot_1415469e0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_1415469e0) + 0x7f) & ~0x7f;
    hkLifoAllocator_1415469e0* alloc = (hkLifoAllocator_1415469e0*)TlsGetValue(DAT_145b02960);
    FastBlockFree_1415469e0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_1415469e0));
    }
}

struct hkAabb_1415469e0 {
    __m128 min;
    __m128 max;
};

struct AabbWrap_1415469e0 {
    void* query;
    uint64_t unk08;
    hkAabb_1415469e0 aabb;
};

extern "C" void FUN_14156a000(const void* tree, DynamicStack_1415469e0& stack, AabbWrap_1415469e0& wrap);

// src: PC_PDB_2019 0x1415469e0
void aabbOverlaps_1415469e0(const void* tree, const hkAabb_1415469e0& aabb, void* query) {
    AabbWrap_1415469e0 wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    DynamicStack_1415469e0 stack(64);
    FUN_14156a000(tree, stack, wrap);
}
}   // namespace f4m_1415469e0

// @f4 0x141546b20
namespace f4m_141546b20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141546b20 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141546b20 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141546b20*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141546b20 { uint8_t data[48]; };

struct DynamicStack_141546b20 {
    Slot_141546b20* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141546b20* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141546b20(int32_t cap);
    __forceinline ~DynamicStack_141546b20();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_141546b20 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_141546b20* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_141546b20* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141546b20(hkLifoAllocator_141546b20* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_141546b20(hkLifoAllocator_141546b20* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_141546b20::DynamicStack_141546b20(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141546b20* alloc = (hkLifoAllocator_141546b20*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141546b20) + 0x7f) & ~0x7f;
    Slot_141546b20* p = (Slot_141546b20*)FastBlockAlloc_141546b20(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141546b20::~DynamicStack_141546b20() {
    Slot_141546b20* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141546b20) + 0x7f) & ~0x7f;
    hkLifoAllocator_141546b20* alloc = (hkLifoAllocator_141546b20*)TlsGetValue(DAT_145b02960);
    FastBlockFree_141546b20(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_141546b20));
    }
}

struct hkAabb_141546b20 {
    __m128 min;
    __m128 max;
};

struct AabbWrap_141546b20 {
    void* query;
    uint64_t unk08;
    hkAabb_141546b20 aabb;
};

extern "C" void FUN_14156a730(const void* tree, DynamicStack_141546b20& stack, AabbWrap_141546b20& wrap);

// src: PC_PDB_2019 0x141546b20
void aabbOverlaps_141546b20(const void* tree, const hkAabb_141546b20& aabb, void* query) {
    AabbWrap_141546b20 wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    DynamicStack_141546b20 stack(64);
    FUN_14156a730(tree, stack, wrap);
}
}   // namespace f4m_141546b20
