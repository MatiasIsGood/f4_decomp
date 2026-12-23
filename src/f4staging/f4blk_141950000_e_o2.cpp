// src/f4staging/f4blk_141950000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x14195e2c0
namespace f4m_14195e2c0 {
// src: PC_PDB_2019 0x14195e2c0

class hkgpMesh
{
public:
	void* m_pad0[6];                    // 0x00: base-class state
	void* m_verticesData;               // 0x30
	int m_verticesSize;                 // 0x38: number of vertices in the set
	unsigned int m_verticesCapacity;    // 0x3c
	int getNumVertices() const { return m_verticesSize; }
};

namespace hkgpMeshInternals
{
	struct CompareSetSize
	{
		bool operator()(const hkgpMesh* a, const hkgpMesh* b) const
		{
			return a->getNumVertices() < b->getNumVertices();
		}
	};
}

namespace hkAlgorithm
{
	// Hoare partition of pArr[d..h]: the lower part is recursed into, the upper part is
	// handled by the loop, which restarts at the pivot of the remaining range.
	template<typename T, typename LESS>
	void quickSortRecursive(T* pArr, int d, int h, LESS cmpLess)
	{
		int i, j;
		T pivot;
	loop:
		j = h;
		pivot = pArr[(d + h) >> 1];
		i = d;
		do
		{
			while (cmpLess(pArr[i], pivot))
				i++;
			while (cmpLess(pivot, pArr[j]))
				j--;
			if (j >= i)
			{
				if (j != i)
				{
					T tmp = pArr[j];
					pArr[j] = pArr[i];
					pArr[i] = tmp;
				}
				j--;
				i++;
			}
		} while (i <= j);
		if (d < j)
			quickSortRecursive(pArr, d, j, cmpLess);
		if (i >= h)
			return;
		d = i;
		goto loop;
	}

	template void quickSortRecursive<hkgpMesh*, hkgpMeshInternals::CompareSetSize>(hkgpMesh** pArr, int d, int h, hkgpMeshInternals::CompareSetSize cmpLess);
}
}   // namespace f4m_14195e2c0

// @f4 0x14195e3a0
namespace f4m_14195e3a0 {
struct TriangulatorTriangle;

// A half-edge: a triangle and the index (0-2) of the edge within it.
struct TriangulatorEdge
{
    TriangulatorEdge() {}
    TriangulatorEdge(TriangulatorTriangle* apTriangle, int aIndex) : m_triangle(apTriangle), m_index(aIndex) {}

    uintptr_t linkValue() const;
    bool isNaked() const { return (linkValue() & ~uintptr_t(3)) == 0; }
    TriangulatorEdge link() const
    {
        const uintptr_t value = linkValue();
        TriangulatorEdge twin;
        twin.m_index = static_cast<int>(value & 3);
        twin.m_triangle = reinterpret_cast<TriangulatorTriangle*>(value & ~uintptr_t(3));
        return twin;
    }

    TriangulatorTriangle* m_triangle;
    int m_index;
};

// Each link packs the neighbouring triangle pointer with the neighbour's edge index in the low two bits.
struct TriangulatorTriangle
{
    void* m_vertices[3];
    TriangulatorTriangle* m_next;
    TriangulatorTriangle* m_prev;
    uintptr_t m_links[3];
};

inline uintptr_t TriangulatorEdge::linkValue() const { return m_triangle->m_links[m_index]; }

struct DefaultEdgeData
{
    uint64_t m_values[4];
};

struct Triangulator
{
    void FUN_141977540(const TriangulatorEdge& arEdge, const DefaultEdgeData& arData);
};

struct EdgeDataPolicy
{
    struct EdgeDataValue
    {
        bool m_hasData;
        DefaultEdgeData m_data;
    };

    struct EdgeDataState
    {
        EdgeDataValue m_values[2];
    };

    void FUN_14195e3a0(Triangulator& arTriangulator, TriangulatorEdge aEdge, const EdgeDataState& arState);
};

// Restores the saved data of an edge and of its twin across the shared side.
void EdgeDataPolicy::FUN_14195e3a0(Triangulator& arTriangulator, TriangulatorEdge aEdge, const EdgeDataState& arState)
{
    for (int i = 0; i < 2; ++i)
    {
        if (arState.m_values[i].m_hasData)
            arTriangulator.FUN_141977540(aEdge, arState.m_values[i].m_data);
        if (aEdge.isNaked())
            break;
        aEdge = aEdge.link();
    }
}
}   // namespace f4m_14195e3a0

// @f4 0x14195e7b0
namespace f4m_14195e7b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_14195e7b0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_14195e7b0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_14195e7b0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_14195e7b0 { uint8_t data[8]; };

struct DynamicStack_14195e7b0 {
    Slot_14195e7b0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_14195e7b0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_14195e7b0(int32_t cap);
    __forceinline ~DynamicStack_14195e7b0();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_14195e7b0 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_14195e7b0* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_14195e7b0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_14195e7b0(hkLifoAllocator_14195e7b0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_14195e7b0(hkLifoAllocator_14195e7b0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_14195e7b0::DynamicStack_14195e7b0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_14195e7b0* alloc = (hkLifoAllocator_14195e7b0*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_14195e7b0) + 0x7f) & ~0x7f;
    Slot_14195e7b0* p = (Slot_14195e7b0*)FastBlockAlloc_14195e7b0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_14195e7b0::~DynamicStack_14195e7b0() {
    Slot_14195e7b0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_14195e7b0) + 0x7f) & ~0x7f;
    hkLifoAllocator_14195e7b0* alloc = (hkLifoAllocator_14195e7b0*)TlsGetValue(DAT_145b02960);
    FastBlockFree_14195e7b0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_14195e7b0));
    }
}

extern "C" void FUN_14195ec70(const void* tree, DynamicStack_14195e7b0& stack, void* query);

// src: PC_PDB_2019 0x14195e7b0
void unary_14195e7b0(const void* tree, void* query) {
    DynamicStack_14195e7b0 stack(64);
    FUN_14195ec70(tree, stack, query);
}
}   // namespace f4m_14195e7b0

// @f4 0x14195e8e0
namespace f4m_14195e8e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_14195e8e0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_14195e8e0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_14195e8e0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_14195e8e0 { uint8_t data[8]; };

struct DynamicStack_14195e8e0 {
    Slot_14195e8e0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_14195e8e0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_14195e8e0(int32_t cap);
    __forceinline ~DynamicStack_14195e8e0();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_14195e8e0 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_14195e8e0* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_14195e8e0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_14195e8e0(hkLifoAllocator_14195e8e0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_14195e8e0(hkLifoAllocator_14195e8e0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_14195e8e0::DynamicStack_14195e8e0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_14195e8e0* alloc = (hkLifoAllocator_14195e8e0*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_14195e8e0) + 0x7f) & ~0x7f;
    Slot_14195e8e0* p = (Slot_14195e8e0*)FastBlockAlloc_14195e8e0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_14195e8e0::~DynamicStack_14195e8e0() {
    Slot_14195e8e0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_14195e8e0) + 0x7f) & ~0x7f;
    hkLifoAllocator_14195e8e0* alloc = (hkLifoAllocator_14195e8e0*)TlsGetValue(DAT_145b02960);
    FastBlockFree_14195e8e0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_14195e8e0));
    }
}

extern "C" void FUN_14195efc0(const void* tree, DynamicStack_14195e8e0& stack, void* query);

// src: PC_PDB_2019 0x14195e8e0
void unary_14195e8e0(const void* tree, void* query) {
    DynamicStack_14195e8e0 stack(64);
    FUN_14195efc0(tree, stack, query);
}
}   // namespace f4m_14195e8e0

// @f4 0x14195ea10
namespace f4m_14195ea10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_14195ea10 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_14195ea10 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_14195ea10*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_14195ea10 { uint8_t data[8]; };

struct DynamicStack_14195ea10 {
    Slot_14195ea10* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_14195ea10* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_14195ea10(int32_t cap);
    __forceinline ~DynamicStack_14195ea10();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_14195ea10 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_14195ea10* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_14195ea10* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_14195ea10(hkLifoAllocator_14195ea10* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_14195ea10(hkLifoAllocator_14195ea10* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_14195ea10::DynamicStack_14195ea10(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_14195ea10* alloc = (hkLifoAllocator_14195ea10*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_14195ea10) + 0x7f) & ~0x7f;
    Slot_14195ea10* p = (Slot_14195ea10*)FastBlockAlloc_14195ea10(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_14195ea10::~DynamicStack_14195ea10() {
    Slot_14195ea10* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_14195ea10) + 0x7f) & ~0x7f;
    hkLifoAllocator_14195ea10* alloc = (hkLifoAllocator_14195ea10*)TlsGetValue(DAT_145b02960);
    FastBlockFree_14195ea10(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_14195ea10));
    }
}

extern "C" void FUN_14195f1b0(const void* tree, DynamicStack_14195ea10& stack, void* query);

// src: PC_PDB_2019 0x14195ea10
void unary_14195ea10(const void* tree, void* query) {
    DynamicStack_14195ea10 stack(64);
    FUN_14195f1b0(tree, stack, query);
}
}   // namespace f4m_14195ea10

// @f4 0x14195eb40
namespace f4m_14195eb40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_14195eb40 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_14195eb40 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_14195eb40*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_14195eb40 { uint8_t data[8]; };

struct DynamicStack_14195eb40 {
    Slot_14195eb40* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_14195eb40* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_14195eb40(int32_t cap);
    __forceinline ~DynamicStack_14195eb40();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_14195eb40 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_14195eb40* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_14195eb40* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_14195eb40(hkLifoAllocator_14195eb40* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_14195eb40(hkLifoAllocator_14195eb40* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_14195eb40::DynamicStack_14195eb40(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_14195eb40* alloc = (hkLifoAllocator_14195eb40*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_14195eb40) + 0x7f) & ~0x7f;
    Slot_14195eb40* p = (Slot_14195eb40*)FastBlockAlloc_14195eb40(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_14195eb40::~DynamicStack_14195eb40() {
    Slot_14195eb40* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_14195eb40) + 0x7f) & ~0x7f;
    hkLifoAllocator_14195eb40* alloc = (hkLifoAllocator_14195eb40*)TlsGetValue(DAT_145b02960);
    FastBlockFree_14195eb40(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_14195eb40));
    }
}

extern "C" void FUN_14195f3a0(const void* tree, DynamicStack_14195eb40& stack, void* query);

// src: PC_PDB_2019 0x14195eb40
void unary_14195eb40(const void* tree, void* query) {
    DynamicStack_14195eb40 stack(64);
    FUN_14195f3a0(tree, stack, query);
}
}   // namespace f4m_14195eb40
