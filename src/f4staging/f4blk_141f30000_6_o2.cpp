// src/f4staging/f4blk_141f30000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141f36080
namespace f4m_141f36080 {
// addr: 0x141f36080
// src: reasoned

typedef struct
{
    int m_enum;
} hkResult;

class hkAabb;
struct hkContainerTempAllocator;
template <typename T, typename A> class hkArray;

namespace hkcdDynamicTree { class DefaultTree48Storage; }

template <typename T>
hkResult hkcdAabbTree_queryAabbHits(const void*, const hkAabb&, hkArray<unsigned int, hkContainerTempAllocator>&);

struct Source141f36080
{
    char unk00[0x18];
    const void* tree;
};

void* FUN_141f36080(Source141f36080* src, void* out, hkArray<unsigned int, hkContainerTempAllocator>& arr)
{
    const void* tree = src->tree;
    if (!tree)
    {
        *(int*)out = 1;
        return out;
    }
    hkcdAabbTree_queryAabbHits<hkcdDynamicTree::DefaultTree48Storage>(out, *reinterpret_cast<const hkAabb*>(tree), arr);
    return out;
}
}   // namespace f4m_141f36080

// @f4 0x141f360d0
namespace f4m_141f360d0 {
extern void FUN_141f38230(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141f360d0(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  FUN_141f38230((uint64_t)(*(uint64_t *)(argument1 + 0x18)), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(0), (uint64_t)(argument4));
  return;
}
}   // namespace f4m_141f360d0

// @f4 0x141f361c0
namespace f4m_141f361c0 {
struct hkMemoryAllocator_141f361c0 {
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
void __fastcall FUN_141f39930(void* tree, void* stack, void* query);
}

struct Elem_141f361c0 {
    uint8_t raw[4];
};

struct hkLifoAllocator_141f361c0 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141f361c0 {
    Elem_141f361c0* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141f361c0* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141f361c0(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141f361c0* lifo = static_cast<hkLifoAllocator_141f361c0*>(TlsGetValue(DAT_145b02960));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141f361c0))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141f361c0* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141f361c0*>(cur);
        } else {
            mem = static_cast<Elem_141f361c0*>(FUN_141506f20(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141f361c0() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141f361c0* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141f361c0))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141f361c0* lifo = static_cast<hkLifoAllocator_141f361c0*>(TlsGetValue(DAT_145b02960));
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
            reinterpret_cast<hkMemoryAllocator_141f361c0*>(DAT_14382a4d0)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141f361c0)));
        }
    }
};

struct Aabb_141f361c0 {
    __m128 min;
    __m128 max;
};
struct Query_141f361c0 {
    void* cb;
    uint64_t pad08;
    Aabb_141f361c0 aabb;
};

// Runs a Havok tree AABB overlap query using a LIFO-backed traversal stack.
// src: PC_PDB_2019 0x141f361c0
void TreeQuery_141f361c0(void* tree, const Aabb_141f361c0* aabb, void* cb) {
    Query_141f361c0 q;
    q.cb = cb;
    q.aabb = *aabb;
    hkLocalArray_141f361c0 stack(0x40);
    FUN_141f39930(tree, &stack, &q);
}
}   // namespace f4m_141f361c0

// @f4 0x141f36300
namespace f4m_141f36300 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141f36300 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141f36300 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141f36300*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

typedef uint32_t Slot_141f36300;

struct DynamicStack_141f36300 {
    Slot_141f36300* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141f36300* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141f36300(int32_t cap);
    __forceinline ~DynamicStack_141f36300();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_141f36300 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_141f36300* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_141f36300* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141f36300(hkLifoAllocator_141f36300* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_141f36300(hkLifoAllocator_141f36300* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_141f36300::DynamicStack_141f36300(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141f36300* alloc = (hkLifoAllocator_141f36300*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141f36300) + 0x7f) & ~0x7f;
    Slot_141f36300* p = (Slot_141f36300*)FastBlockAlloc_141f36300(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141f36300::~DynamicStack_141f36300() {
    Slot_141f36300* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141f36300) + 0x7f) & ~0x7f;
    hkLifoAllocator_141f36300* alloc = (hkLifoAllocator_141f36300*)TlsGetValue(DAT_145b02960);
    FastBlockFree_141f36300(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_141f36300));
    }
}

struct hkAabb_141f36300 {
    __m128 min;
    __m128 max;
};

struct AabbEarlyExitWrap_141f36300 {
    void* query;
    int32_t earlyExit;
    uint32_t unk0c;
    hkAabb_141f36300 aabb;
};

extern "C" void FUN_141f39b40(const void* tree, DynamicStack_141f36300& stack, AabbEarlyExitWrap_141f36300& wrap);

// src: PC_PDB_2019 0x141f36300
void aabbOverlapsWithEarlyExit_141f36300(const void* tree, const hkAabb_141f36300& aabb, void* query) {
    AabbEarlyExitWrap_141f36300 wrap;
    wrap.query = query;
    wrap.earlyExit = 1;
    wrap.aabb = aabb;
    DynamicStack_141f36300 stack(64);
    FUN_141f39b40(tree, stack, wrap);
}
}   // namespace f4m_141f36300

// @f4 0x141f36450
namespace f4m_141f36450 {
struct hkMemoryAllocator_141f36450 {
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
void __fastcall FUN_141f36860(bool flag, void* treeA, void* treeB, void* stack, void* cb, void* a5, void* a6);
}

struct Elem_141f36450 {
    uint8_t raw[8];
};

struct hkLifoAllocator_141f36450 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141f36450 {
    Elem_141f36450* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141f36450* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141f36450(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141f36450* lifo = static_cast<hkLifoAllocator_141f36450*>(TlsGetValue(DAT_145b02960));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141f36450))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141f36450* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141f36450*>(cur);
        } else {
            mem = static_cast<Elem_141f36450*>(FUN_141506f20(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141f36450() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141f36450* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141f36450))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141f36450* lifo = static_cast<hkLifoAllocator_141f36450*>(TlsGetValue(DAT_145b02960));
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
            reinterpret_cast<hkMemoryAllocator_141f36450*>(DAT_14382a4d0)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141f36450)));
        }
    }
};

// Allocates a LIFO-backed traversal stack and runs a self-overlap binary dynamic tree query.
// src: PC_PDB_2019 0x141f36450
void hkcdDynamicTree_self_141f36450(void* tree, void* cb) {
    void* localCb = cb;
    hkLocalArray_141f36450 stack(0x40);
    FUN_141f36860(true, tree, tree, &stack, &localCb, 0, 0);
}
}   // namespace f4m_141f36450

// @f4 0x141f365a0
namespace f4m_141f365a0 {
struct hkMemoryAllocator_141f365a0 {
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
void __fastcall FUN_141f36860(bool flag, void* treeA, void* treeB, void* stack, void* cb, void* a5, void* a6);
}

struct Elem_141f365a0 {
    uint8_t raw[8];
};

struct hkLifoAllocator_141f365a0 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141f365a0 {
    Elem_141f365a0* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141f365a0* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141f365a0(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141f365a0* lifo = static_cast<hkLifoAllocator_141f365a0*>(TlsGetValue(DAT_145b02960));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141f365a0))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141f365a0* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141f365a0*>(cur);
        } else {
            mem = static_cast<Elem_141f365a0*>(FUN_141506f20(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141f365a0() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141f365a0* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141f365a0))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141f365a0* lifo = static_cast<hkLifoAllocator_141f365a0*>(TlsGetValue(DAT_145b02960));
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
            reinterpret_cast<hkMemoryAllocator_141f365a0*>(DAT_14382a4d0)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141f365a0)));
        }
    }
};

// Allocates a LIFO-backed traversal stack and runs a two-tree binary dynamic tree query.
// src: PC_PDB_2019 0x141f365a0
void hkcdDynamicTree_pair_141f365a0(void* treeA, void* treeB, void* cb) {
    void* localCb = cb;
    hkLocalArray_141f365a0 stack(0x40);
    FUN_141f36860(false, treeA, treeB, &stack, &localCb, 0, 0);
}
}   // namespace f4m_141f365a0

// @f4 0x141f366f0
namespace f4m_141f366f0 {
struct hkMemoryAllocator_141f366f0 {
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
void __fastcall FUN_141f36860(bool flag, void* treeA, void* treeB, void* stack, void* cb, void* a5, void* a6);
}

struct Elem_141f366f0 {
    uint8_t raw[8];
};

struct hkLifoAllocator_141f366f0 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141f366f0 {
    Elem_141f366f0* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141f366f0* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141f366f0(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141f366f0* lifo = static_cast<hkLifoAllocator_141f366f0*>(TlsGetValue(DAT_145b02960));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141f366f0))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141f366f0* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141f366f0*>(cur);
        } else {
            mem = static_cast<Elem_141f366f0*>(FUN_141506f20(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141f366f0() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141f366f0* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141f366f0))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141f366f0* lifo = static_cast<hkLifoAllocator_141f366f0*>(TlsGetValue(DAT_145b02960));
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
            reinterpret_cast<hkMemoryAllocator_141f366f0*>(DAT_14382a4d0)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141f366f0)));
        }
    }
};

// Allocates a LIFO-backed traversal stack and invokes the binary dynamic tree query helper.
// src: PC_PDB_2019 0x141f366f0
void hkcdDynamicTree_binary_141f366f0(bool flag, void* treeA, void* treeB, void* cb, void* a5, void* a6) {
    hkLocalArray_141f366f0 stack(0x40);
    FUN_141f36860(flag, treeA, treeB, &stack, cb, a5, a6);
}
}   // namespace f4m_141f366f0
