// src/f4staging/f4blk_141580000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1415853f0
namespace f4m_1415853f0 {
struct hkMemoryAllocator_1415853f0 {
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
void __fastcall FUN_1415cf840(const void* tree, void* stack, void* wrapper);
}

struct Elem_1415853f0 {
    uint8_t raw[48];
};

struct hkLifoAllocator_1415853f0 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_1415853f0 {
    Elem_1415853f0* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_1415853f0* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_1415853f0(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_1415853f0* lifo = static_cast<hkLifoAllocator_1415853f0*>(TlsGetValue(DAT_145b02960));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_1415853f0))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_1415853f0* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_1415853f0*>(cur);
        } else {
            mem = static_cast<Elem_1415853f0*>(FUN_141506f20(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_1415853f0() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_1415853f0* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_1415853f0))) + 0x7f) & ~0x7f;
        hkLifoAllocator_1415853f0* lifo = static_cast<hkLifoAllocator_1415853f0*>(TlsGetValue(DAT_145b02960));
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
            reinterpret_cast<hkMemoryAllocator_1415853f0*>(DAT_14382a4d0)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_1415853f0)));
        }
    }
};

struct Ray_1415853f0 {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper_1415853f0 {
    void* collector;
    uint64_t pad08;
    Ray_1415853f0 ray;
    __m128 halfExtents;
    uint32_t pad50;
};

// Allocates a LIFO-backed traversal stack and runs an AABB cast tree query.
// src: PC_PDB_2019 0x1415853f0
void hkcdTreeQueries_aabbCast_1415853f0(const void* tree, const Ray_1415853f0& ray, const __m128& halfExtents, void* collector) {
    Wrapper_1415853f0 w;
    w.collector = collector;
    w.ray = ray;
    w.halfExtents = halfExtents;
    hkLocalArray_1415853f0 stack(0x40);
    FUN_1415cf840(tree, &stack, &w);
}
}   // namespace f4m_1415853f0

// @f4 0x141585550
namespace f4m_141585550 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141585550 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141585550 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141585550*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141585550 { uint8_t data[48]; };

struct DynamicStack_141585550 {
    Slot_141585550* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141585550* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141585550(int32_t cap);
    __forceinline ~DynamicStack_141585550();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_141585550 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_141585550* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_141585550* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141585550(hkLifoAllocator_141585550* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_141585550(hkLifoAllocator_141585550* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_141585550::DynamicStack_141585550(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141585550* alloc = (hkLifoAllocator_141585550*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141585550) + 0x7f) & ~0x7f;
    Slot_141585550* p = (Slot_141585550*)FastBlockAlloc_141585550(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141585550::~DynamicStack_141585550() {
    Slot_141585550* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141585550) + 0x7f) & ~0x7f;
    hkLifoAllocator_141585550* alloc = (hkLifoAllocator_141585550*)TlsGetValue(DAT_145b02960);
    FastBlockFree_141585550(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_141585550));
    }
}

struct hkAabb_141585550 {
    __m128 min;
    __m128 max;
    __forceinline void set(__m128 a, __m128 b) { min = a; max = b; }
};

struct AabbNearMissWrap_141585550 {
    void* query;
    uint64_t unk08;
    hkAabb_141585550 aabb;
    hkAabb_141585550 nearMiss;
};

extern "C" void FUN_1415cfe00(const void* tree, DynamicStack_141585550& stack, AabbNearMissWrap_141585550& wrap);

// src: PC_PDB_2019 0x141585550
void aabbOverlapsNearMiss_141585550(const void* tree, const hkAabb_141585550& aabb, void* query, hkAabb_141585550& nearMissOut) {
    AabbNearMissWrap_141585550 wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    wrap.nearMiss = nearMissOut;
    {
        DynamicStack_141585550 stack(64);
        FUN_1415cfe00(tree, stack, wrap);
    }
    nearMissOut.set(wrap.nearMiss.min, wrap.nearMiss.max);
}
}   // namespace f4m_141585550

// @f4 0x1415856d0
namespace f4m_1415856d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_1415856d0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_1415856d0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_1415856d0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_1415856d0 { uint8_t data[48]; };

struct DynamicStack_1415856d0 {
    Slot_1415856d0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_1415856d0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_1415856d0(int32_t cap);
    __forceinline ~DynamicStack_1415856d0();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_1415856d0 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_1415856d0* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_1415856d0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_1415856d0(hkLifoAllocator_1415856d0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_1415856d0(hkLifoAllocator_1415856d0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_1415856d0::DynamicStack_1415856d0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_1415856d0* alloc = (hkLifoAllocator_1415856d0*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_1415856d0) + 0x7f) & ~0x7f;
    Slot_1415856d0* p = (Slot_1415856d0*)FastBlockAlloc_1415856d0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_1415856d0::~DynamicStack_1415856d0() {
    Slot_1415856d0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_1415856d0) + 0x7f) & ~0x7f;
    hkLifoAllocator_1415856d0* alloc = (hkLifoAllocator_1415856d0*)TlsGetValue(DAT_145b02960);
    FastBlockFree_1415856d0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_1415856d0));
    }
}

struct hkAabb_1415856d0 {
    __m128 min;
    __m128 max;
    __forceinline void set(__m128 a, __m128 b) { min = a; max = b; }
};

struct AabbNearMissWrap_1415856d0 {
    void* query;
    uint64_t unk08;
    hkAabb_1415856d0 aabb;
    hkAabb_1415856d0 nearMiss;
};

extern "C" void FUN_1415d0310(const void* tree, DynamicStack_1415856d0& stack, AabbNearMissWrap_1415856d0& wrap);

// src: PC_PDB_2019 0x1415856d0
void aabbOverlapsNearMiss_1415856d0(const void* tree, const hkAabb_1415856d0& aabb, void* query, hkAabb_1415856d0& nearMissOut) {
    AabbNearMissWrap_1415856d0 wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    wrap.nearMiss = nearMissOut;
    {
        DynamicStack_1415856d0 stack(64);
        FUN_1415d0310(tree, stack, wrap);
    }
    nearMissOut.set(wrap.nearMiss.min, wrap.nearMiss.max);
}
}   // namespace f4m_1415856d0

// @f4 0x141585850
namespace f4m_141585850 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141585850 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141585850 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141585850*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141585850 { uint8_t data[48]; };

struct DynamicStack_141585850 {
    Slot_141585850* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141585850* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141585850(int32_t cap);
    __forceinline ~DynamicStack_141585850();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_141585850 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_141585850* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_141585850* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141585850(hkLifoAllocator_141585850* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_141585850(hkLifoAllocator_141585850* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_141585850::DynamicStack_141585850(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141585850* alloc = (hkLifoAllocator_141585850*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141585850) + 0x7f) & ~0x7f;
    Slot_141585850* p = (Slot_141585850*)FastBlockAlloc_141585850(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141585850::~DynamicStack_141585850() {
    Slot_141585850* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141585850) + 0x7f) & ~0x7f;
    hkLifoAllocator_141585850* alloc = (hkLifoAllocator_141585850*)TlsGetValue(DAT_145b02960);
    FastBlockFree_141585850(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_141585850));
    }
}

struct hkAabb_141585850 {
    __m128 min;
    __m128 max;
};

struct AabbWrap_141585850 {
    void* query;
    uint64_t unk08;
    hkAabb_141585850 aabb;
};

extern "C" void FUN_1415d0820(const void* tree, DynamicStack_141585850& stack, AabbWrap_141585850& wrap);

// src: PC_PDB_2019 0x141585850
void aabbOverlaps_141585850(const void* tree, const hkAabb_141585850& aabb, void* query) {
    AabbWrap_141585850 wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    DynamicStack_141585850 stack(64);
    FUN_1415d0820(tree, stack, wrap);
}
}   // namespace f4m_141585850

// @f4 0x141585990
namespace f4m_141585990 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141585990 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141585990 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141585990*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141585990 { uint8_t data[48]; };

struct DynamicStack_141585990 {
    Slot_141585990* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141585990* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141585990(int32_t cap);
    __forceinline ~DynamicStack_141585990();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_141585990 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_141585990* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_141585990* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141585990(hkLifoAllocator_141585990* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_141585990(hkLifoAllocator_141585990* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_141585990::DynamicStack_141585990(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141585990* alloc = (hkLifoAllocator_141585990*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141585990) + 0x7f) & ~0x7f;
    Slot_141585990* p = (Slot_141585990*)FastBlockAlloc_141585990(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141585990::~DynamicStack_141585990() {
    Slot_141585990* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141585990) + 0x7f) & ~0x7f;
    hkLifoAllocator_141585990* alloc = (hkLifoAllocator_141585990*)TlsGetValue(DAT_145b02960);
    FastBlockFree_141585990(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_141585990));
    }
}

struct hkAabb_141585990 {
    __m128 min;
    __m128 max;
};

struct AabbWrap_141585990 {
    void* query;
    uint64_t unk08;
    hkAabb_141585990 aabb;
};

extern "C" void FUN_1415d0c30(const void* tree, DynamicStack_141585990& stack, AabbWrap_141585990& wrap);

// src: PC_PDB_2019 0x141585990
void aabbOverlaps_141585990(const void* tree, const hkAabb_141585990& aabb, void* query) {
    AabbWrap_141585990 wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    DynamicStack_141585990 stack(64);
    FUN_1415d0c30(tree, stack, wrap);
}
}   // namespace f4m_141585990
