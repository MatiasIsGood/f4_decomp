// src/f4staging/f4blk_141560000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141564520
namespace f4m_141564520 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct hkMemoryAllocator_1415c2b10 {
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
void __fastcall FUN_14156c010(const void* tree, void* stack, void* wrapper);
}

struct Elem_1415c2b10 {
    uint8_t raw[48];
};

struct hkLifoAllocator_1415c2b10 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_1415c2b10 {
    Elem_1415c2b10* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_1415c2b10* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_1415c2b10(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_1415c2b10* lifo = static_cast<hkLifoAllocator_1415c2b10*>(TlsGetValue(DAT_145b02960));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_1415c2b10))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_1415c2b10* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_1415c2b10*>(cur);
        } else {
            mem = static_cast<Elem_1415c2b10*>(FUN_141506f20(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_1415c2b10() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_1415c2b10* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_1415c2b10))) + 0x7f) & ~0x7f;
        hkLifoAllocator_1415c2b10* lifo = static_cast<hkLifoAllocator_1415c2b10*>(TlsGetValue(DAT_145b02960));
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
            reinterpret_cast<hkMemoryAllocator_1415c2b10*>(DAT_14382a4d0)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_1415c2b10)));
        }
    }
};

struct Ray_1415c2b10 {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper_1415c2b10 {
    void* collector;
    uint64_t pad08;
    Ray_1415c2b10 ray;
    uint32_t pad40;
};

// Allocates a LIFO-backed traversal stack and runs a ray cast tree query.
// src: PC_PDB_2019 0x141564520
void hkcdTreeQueries_rayCast_141564520(const void* tree, const Ray_1415c2b10& ray, void* collector) {
    Wrapper_1415c2b10 w;
    w.collector = collector;
    w.ray = ray;
    w.pad40 = 0xffffffffu;
    hkLocalArray_1415c2b10 stack(0x40);
    FUN_14156c010(tree, &stack, &w);
}
}   // namespace f4m_141564520

// @f4 0x141564680
namespace f4m_141564680 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct hkMemoryAllocator_1415c2b10 {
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
void __fastcall FUN_14156ca90(const void* tree, void* stack, void* wrapper);
}

struct Elem_1415c2b10 {
    uint8_t raw[48];
};

struct hkLifoAllocator_1415c2b10 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_1415c2b10 {
    Elem_1415c2b10* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_1415c2b10* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_1415c2b10(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_1415c2b10* lifo = static_cast<hkLifoAllocator_1415c2b10*>(TlsGetValue(DAT_145b02960));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_1415c2b10))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_1415c2b10* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_1415c2b10*>(cur);
        } else {
            mem = static_cast<Elem_1415c2b10*>(FUN_141506f20(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_1415c2b10() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_1415c2b10* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_1415c2b10))) + 0x7f) & ~0x7f;
        hkLifoAllocator_1415c2b10* lifo = static_cast<hkLifoAllocator_1415c2b10*>(TlsGetValue(DAT_145b02960));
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
            reinterpret_cast<hkMemoryAllocator_1415c2b10*>(DAT_14382a4d0)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_1415c2b10)));
        }
    }
};

struct Ray_1415c2b10 {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper_1415c2b10 {
    void* collector;
    uint64_t pad08;
    Ray_1415c2b10 ray;
    uint32_t pad40;
};

// Allocates a LIFO-backed traversal stack and runs a ray cast tree query.
// src: PC_PDB_2019 0x141564680
void hkcdTreeQueries_rayCast_141564680(const void* tree, const Ray_1415c2b10& ray, void* collector) {
    Wrapper_1415c2b10 w;
    w.collector = collector;
    w.ray = ray;
    w.pad40 = 0xffffffffu;
    hkLocalArray_1415c2b10 stack(0x40);
    FUN_14156ca90(tree, &stack, &w);
}
}   // namespace f4m_141564680
