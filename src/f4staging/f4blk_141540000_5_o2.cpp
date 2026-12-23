// src/f4staging/f4blk_141540000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141545b20
namespace f4m_141545b20 {
extern "C" void* FUN_141545b20(void* self, uint32_t* value)
{
    uint32_t arg = *value << 5;
    void** vtable = *reinterpret_cast<void***>(self);
    void* result = reinterpret_cast<void*(*)(void*, uint32_t*)>(vtable[3])(self, &arg);
    *value = static_cast<uint32_t>(static_cast<int32_t>(arg) / 32);
    return result;
}
}   // namespace f4m_141545b20

// @f4 0x141545b60
namespace f4m_141545b60 {
// hkMemoryAllocator: vtable pointer is its only member.  // src: PDB 1.10.155
struct hkMemoryAllocatorVtbl;

struct hkMemoryAllocator
{
	hkMemoryAllocatorVtbl* vtable;
};

// bufAlloc occupies vtable slot 3 (offset 0x18).  // src: PDB 1.10.155
struct hkMemoryAllocatorVtbl
{
	void* (*unknown0)();
	void* (*unknown1)();
	void* (*unknown2)();
	void* (*bufAlloc)(hkMemoryAllocator* self, int* reqNumInOut);
};

// hkMemoryAllocator::_bufAlloc<unsigned __int64>  // src: PDB 1.10.155
unsigned long long* FUN_141545b60(hkMemoryAllocator* self, int* reqNumInOut)
{
	int n = 8 * *reqNumInOut;
	void* mem = self->vtable->bufAlloc(self, &n);
	*reqNumInOut = n / 8;
	return (unsigned long long*)mem;
}
}   // namespace f4m_141545b60

// @f4 0x141545ea0
namespace f4m_141545ea0 {
struct hkMemoryAllocator_141545ea0 {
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
void __fastcall FUN_1415656a0(const void* tree, void* stack, void* wrapper);
}

struct Elem_141545ea0 {
    uint8_t raw[48];
};

struct hkLifoAllocator_141545ea0 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141545ea0 {
    Elem_141545ea0* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141545ea0* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141545ea0(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141545ea0* lifo = static_cast<hkLifoAllocator_141545ea0*>(TlsGetValue(DAT_145b02960));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141545ea0))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141545ea0* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141545ea0*>(cur);
        } else {
            mem = static_cast<Elem_141545ea0*>(FUN_141506f20(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141545ea0() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141545ea0* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141545ea0))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141545ea0* lifo = static_cast<hkLifoAllocator_141545ea0*>(TlsGetValue(DAT_145b02960));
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
            reinterpret_cast<hkMemoryAllocator_141545ea0*>(DAT_14382a4d0)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141545ea0)));
        }
    }
};

struct Ray_141545ea0 {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper_141545ea0 {
    void* collector;
    uint64_t pad08;
    Ray_141545ea0 ray;
    __m128 halfExtents;
    uint32_t pad50;
};

// Allocates a LIFO-backed traversal stack and runs an AABB cast tree query.
// src: PC_PDB_2019 0x141545ea0
void hkcdTreeQueries_aabbCast_141545ea0(const void* tree, const Ray_141545ea0& ray, const __m128& halfExtents, void* collector) {
    Wrapper_141545ea0 w;
    w.collector = collector;
    w.ray = ray;
    w.halfExtents = halfExtents;
    hkLocalArray_141545ea0 stack(0x40);
    FUN_1415656a0(tree, &stack, &w);
}
}   // namespace f4m_141545ea0
