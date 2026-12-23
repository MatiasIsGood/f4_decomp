// src/f4staging/f4blk_141660000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141661650
namespace f4m_141661650 {
struct hkMemoryAllocator_141661650 {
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
void __fastcall FUN_141685250(const void* tree, void* stack, void* wrapper);
}

struct Elem_141661650 {
    uint8_t raw[48];
};

struct hkLifoAllocator_141661650 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141661650 {
    Elem_141661650* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141661650* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141661650(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141661650* lifo = static_cast<hkLifoAllocator_141661650*>(TlsGetValue(DAT_145b02960));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141661650))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141661650* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141661650*>(cur);
        } else {
            mem = static_cast<Elem_141661650*>(FUN_141506f20(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141661650() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141661650* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141661650))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141661650* lifo = static_cast<hkLifoAllocator_141661650*>(TlsGetValue(DAT_145b02960));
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
            reinterpret_cast<hkMemoryAllocator_141661650*>(DAT_14382a4d0)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141661650)));
        }
    }
};

struct Ray_141661650 {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper_141661650 {
    void* collector;
    uint64_t pad08;
    Ray_141661650 ray;
    __m128 halfExtents;
    uint32_t pad50;
};

// Allocates a LIFO-backed traversal stack and runs an AABB cast tree query.
// src: PC_PDB_2019 0x141661650
void hkcdTreeQueries_aabbCast_141661650(const void* tree, const Ray_141661650& ray, const __m128& halfExtents, void* collector) {
    Wrapper_141661650 w;
    w.collector = collector;
    w.ray = ray;
    w.halfExtents = halfExtents;
    hkLocalArray_141661650 stack(0x40);
    FUN_141685250(tree, &stack, &w);
}
}   // namespace f4m_141661650

// @f4 0x1416617b0
namespace f4m_1416617b0 {
void FUN_14166f750();

void FUN_1416617b0(void)
{
    FUN_14166f750();
    return;
}
}   // namespace f4m_1416617b0

// @f4 0x1416617c0
namespace f4m_1416617c0 {
struct VectorPair_1416617c0
{
    __m128 first;                 
    __m128 second;                
};

struct BroadcastAxes_1416617c0
{
    __m128 x0;                    
    __m128 x1;                    
    __m128 y0;                    
    __m128 y1;                    
    __m128 z0;                    
    __m128 z1;                    
};

void FUN_1416617b0(void* arg1, BroadcastAxes_1416617c0* axes, void* arg3, void* arg4);

void FUN_1416617c0(void* arg1, VectorPair_1416617c0* vectors, void* arg3, void* arg4)
{
    BroadcastAxes_1416617c0 axes;
    __m128 first = vectors->first;
    __m128 second = vectors->second;

    axes.x0 = _mm_shuffle_ps(first, first, 0);
    axes.y0 = _mm_shuffle_ps(first, first, 0x55);
    axes.z0 = _mm_shuffle_ps(first, first, 0xaa);

    axes.x1 = _mm_shuffle_ps(second, second, 0);
    axes.y1 = _mm_shuffle_ps(second, second, 0x55);
    axes.z1 = _mm_shuffle_ps(second, second, 0xaa);

    FUN_1416617b0(arg1, &axes, arg3, arg4);
}
}   // namespace f4m_1416617c0

// @f4 0x141661820
namespace f4m_141661820 {
void FUN_1416730d0();

void FUN_141661820(void)
{
    FUN_1416730d0();
    return;
}
}   // namespace f4m_141661820

// @f4 0x141661830
namespace f4m_141661830 {
struct VectorPair_141661830
{
    __m128 first;                 
    __m128 second;                
};

struct BroadcastAxes_141661830
{
    __m128 x0;                    
    __m128 x1;                    
    __m128 y0;                    
    __m128 y1;                    
    __m128 z0;                    
    __m128 z1;                    
};

void FUN_141661820(void* arg1, BroadcastAxes_141661830* axes, void* arg3, void* arg4);

void FUN_141661830(void* arg1, VectorPair_141661830* vectors, void* arg3, void* arg4)
{
    BroadcastAxes_141661830 axes;
    __m128 first = vectors->first;
    __m128 second = vectors->second;

    axes.x0 = _mm_shuffle_ps(first, first, 0);
    axes.y0 = _mm_shuffle_ps(first, first, 0x55);
    axes.z0 = _mm_shuffle_ps(first, first, 0xaa);

    axes.x1 = _mm_shuffle_ps(second, second, 0);
    axes.y1 = _mm_shuffle_ps(second, second, 0x55);
    axes.z1 = _mm_shuffle_ps(second, second, 0xaa);

    FUN_141661820(arg1, &axes, arg3, arg4);
}
}   // namespace f4m_141661830
