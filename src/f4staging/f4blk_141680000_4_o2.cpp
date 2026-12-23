// src/f4staging/f4blk_141680000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141684850
namespace f4m_141684850 {
struct hkMemoryAllocator_141684850 {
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
void __fastcall FUN_1416870e0(const void* tree, void* stack, void* wrapper);
}

struct Elem_141684850 {
    uint8_t raw[48];
};

struct hkLifoAllocator_141684850 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141684850 {
    Elem_141684850* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141684850* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141684850(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141684850* lifo = static_cast<hkLifoAllocator_141684850*>(TlsGetValue(DAT_145b02960));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141684850))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141684850* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141684850*>(cur);
        } else {
            mem = static_cast<Elem_141684850*>(FUN_141506f20(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141684850() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141684850* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141684850))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141684850* lifo = static_cast<hkLifoAllocator_141684850*>(TlsGetValue(DAT_145b02960));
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
            reinterpret_cast<hkMemoryAllocator_141684850*>(DAT_14382a4d0)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141684850)));
        }
    }
};

struct Ray_141684850 {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper_141684850 {
    void* collector;
    uint64_t pad08;
    Ray_141684850 ray;
    uint32_t pad40;
};

// Allocates a LIFO-backed traversal stack and runs a ray cast tree query.
// src: PC_PDB_2019 0x141684850
void hkcdTreeQueries_rayCast_141684850(const void* tree, const Ray_141684850& ray, void* collector) {
    Wrapper_141684850 w;
    w.collector = collector;
    w.ray = ray;
    w.pad40 = 0xffffffffu;
    hkLocalArray_141684850 stack(0x40);
    FUN_1416870e0(tree, &stack, &w);
}
}   // namespace f4m_141684850

// @f4 0x141684c60
namespace f4m_141684c60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141684c60 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141684c60 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141684c60*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141684c60 { uint8_t data[48]; };

struct DynamicStack_141684c60 {
    Slot_141684c60* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141684c60* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141684c60(int32_t cap);
    __forceinline ~DynamicStack_141684c60();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_141684c60 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_141684c60* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_141684c60* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141684c60(hkLifoAllocator_141684c60* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_141684c60(hkLifoAllocator_141684c60* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_141684c60::DynamicStack_141684c60(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141684c60* alloc = (hkLifoAllocator_141684c60*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141684c60) + 0x7f) & ~0x7f;
    Slot_141684c60* p = (Slot_141684c60*)FastBlockAlloc_141684c60(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141684c60::~DynamicStack_141684c60() {
    Slot_141684c60* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141684c60) + 0x7f) & ~0x7f;
    hkLifoAllocator_141684c60* alloc = (hkLifoAllocator_141684c60*)TlsGetValue(DAT_145b02960);
    FastBlockFree_141684c60(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_141684c60));
    }
}

extern "C" void FUN_141685250(const void* tree, DynamicStack_141684c60& stack, void* query);

// src: PC_PDB_2019 0x141684c60
void unary_141684c60(const void* tree, void* query) {
    DynamicStack_141684c60 stack(64);
    FUN_141685250(tree, stack, query);
}
}   // namespace f4m_141684c60

// @f4 0x141684d90
namespace f4m_141684d90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141684d90 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141684d90 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141684d90*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141684d90 { uint8_t data[48]; };

struct DynamicStack_141684d90 {
    Slot_141684d90* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141684d90* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141684d90(int32_t cap);
    __forceinline ~DynamicStack_141684d90();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_141684d90 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_141684d90* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_141684d90* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141684d90(hkLifoAllocator_141684d90* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_141684d90(hkLifoAllocator_141684d90* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_141684d90::DynamicStack_141684d90(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141684d90* alloc = (hkLifoAllocator_141684d90*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141684d90) + 0x7f) & ~0x7f;
    Slot_141684d90* p = (Slot_141684d90*)FastBlockAlloc_141684d90(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141684d90::~DynamicStack_141684d90() {
    Slot_141684d90* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141684d90) + 0x7f) & ~0x7f;
    hkLifoAllocator_141684d90* alloc = (hkLifoAllocator_141684d90*)TlsGetValue(DAT_145b02960);
    FastBlockFree_141684d90(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_141684d90));
    }
}

extern "C" void FUN_141685aa0(const void* tree, DynamicStack_141684d90& stack, void* query);

// src: PC_PDB_2019 0x141684d90
void unary_141684d90(const void* tree, void* query) {
    DynamicStack_141684d90 stack(64);
    FUN_141685aa0(tree, stack, query);
}
}   // namespace f4m_141684d90

// @f4 0x141684ec0
namespace f4m_141684ec0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141684ec0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141684ec0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141684ec0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141684ec0 { uint8_t data[48]; };

struct DynamicStack_141684ec0 {
    Slot_141684ec0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141684ec0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141684ec0(int32_t cap);
    __forceinline ~DynamicStack_141684ec0();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_141684ec0 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_141684ec0* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_141684ec0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141684ec0(hkLifoAllocator_141684ec0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_141684ec0(hkLifoAllocator_141684ec0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_141684ec0::DynamicStack_141684ec0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141684ec0* alloc = (hkLifoAllocator_141684ec0*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141684ec0) + 0x7f) & ~0x7f;
    Slot_141684ec0* p = (Slot_141684ec0*)FastBlockAlloc_141684ec0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141684ec0::~DynamicStack_141684ec0() {
    Slot_141684ec0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141684ec0) + 0x7f) & ~0x7f;
    hkLifoAllocator_141684ec0* alloc = (hkLifoAllocator_141684ec0*)TlsGetValue(DAT_145b02960);
    FastBlockFree_141684ec0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_141684ec0));
    }
}

extern "C" void FUN_141686000(const void* tree, DynamicStack_141684ec0& stack, void* query);

// src: PC_PDB_2019 0x141684ec0
void unary_141684ec0(const void* tree, void* query) {
    DynamicStack_141684ec0 stack(64);
    FUN_141686000(tree, stack, query);
}
}   // namespace f4m_141684ec0
