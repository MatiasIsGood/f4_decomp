// src/f4staging/f4blk_141820000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "havok_base.h"
#include <cstdint>
#include <Windows.h>
#include <xmmintrin.h>
#include <windows.h>

// @f4 0x141824060
namespace f4m_141824060 {
struct hkgpConvexHullImpl
{
    struct Vertex;
    struct Triangle;
    struct Edge;
};

struct hkgpConvexHullImpl::Vertex
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    int32_t m_coords[3];
};

struct hkgpConvexHullImpl::Triangle
{
    uint64_t unk00;
    uint64_t unk08;
    Vertex* m_vertices[3];
    uint64_t m_links[3];
};

struct hkgpConvexHullImpl::Edge
{
    Triangle* m_triangle;
    int32_t m_index;
    uint32_t m_pad;

    bool isValid() const { return m_triangle != 0; }
    bool isBound() const { return (m_triangle->m_links[m_index] & ~3ULL) != 0; }

    bool isMaster() const
    {
        const Vertex* v0 = m_triangle->m_vertices[m_index];
        const int32_t nextIdx = static_cast<int32_t>((9LL >> (m_index + m_index)) & 3);
        const Vertex* v1 = m_triangle->m_vertices[nextIdx];
        for (int i = 0; i < 3; ++i)
        {
            if (v0->m_coords[i] < v1->m_coords[i])
            {
                return true;
            }
            if (v0->m_coords[i] > v1->m_coords[i])
            {
                return !isBound();
            }
        }
        return true;
    }
};

template <class EDGE, class VERTEX, class TRIANGLE, class ALLOCATOR>
struct hkgpAbstractMesh
{
    struct EdgeIterator
    {
    private:
        EDGE m_edge;

        EdgeIterator(EDGE first);
        void next();
    };
};

// src: PC_PDB_2019 0x141824060
template <>
hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::EdgeIterator::EdgeIterator(hkgpConvexHullImpl::Edge first)
    : m_edge(first)
{
    if (m_edge.isValid())
    {
        const hkgpConvexHullImpl::Triangle* tri = m_edge.m_triangle;
        const int32_t idx = m_edge.m_index;
        const int32_t nextIdx = static_cast<int32_t>((9LL >> (idx + idx)) & 3);
        const hkgpConvexHullImpl::Vertex* v1 = tri->m_vertices[nextIdx];
        const hkgpConvexHullImpl::Vertex* v0 = tri->m_vertices[idx];
        for (int i = 0; i < 3; ++i)
        {
            if (v0->m_coords[i] < v1->m_coords[i])
            {
                return;
            }
            if (v0->m_coords[i] > v1->m_coords[i])
            {
                if ((tri->m_links[idx] & ~3ULL) != 0)
                {
                    next();
                }
                return;
            }
        }
    }
}
}   // namespace f4m_141824060

// @f4 0x1418242d0
namespace f4m_1418242d0 {
void FUN_141824310(void*);
void FUN_14182d450(void*);

void FUN_1418242d0(void* apArg1)
{
    FUN_14182d450(apArg1);
    FUN_141824310(apArg1);
}
}   // namespace f4m_1418242d0

// @f4 0x1418242f0
namespace f4m_1418242f0 {
void FUN_141824380(void*);
void FUN_14182d4e0(void*);

void FUN_1418242f0(void* apArg1)
{
    FUN_14182d4e0(apArg1);
    FUN_141824380(apArg1);
}
}   // namespace f4m_1418242f0

// @f4 0x141824310
namespace f4m_141824310 {
class hkMemoryAllocator
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Free(void* block, int numBytes) throw();   // 0x10
};

class hkMemoryAllocatorImpl : public hkMemoryAllocator
{
public:
    virtual void Slot0();
};

extern hkMemoryAllocatorImpl DAT_14382a4d0;

struct hkgpConvexHullImpl
{
    struct Triangle { char data[0x80]; };
};

namespace hkGeometryProcessing {

template <typename T, int N, typename Allocator>
struct PoolAllocator
{
    struct Pool
    {
        char data[0x1008];
        Pool* m_prev;       // 0x1008
        Pool* m_next;       // 0x1010
        char pad[8];
    };

    ~PoolAllocator();
    Pool* m_firstPool;
};

struct hkContainerHeapAllocator {};

}

using namespace hkGeometryProcessing;

// src: PC_PDB_2019 0x141824310
template <>
PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>::~PoolAllocator()
{
    while (m_firstPool)
    {
        Pool* pool = m_firstPool;
        if (pool->m_prev)
            pool->m_prev->m_next = pool->m_next;
        else
            m_firstPool = pool->m_next;
        if (pool->m_next)
            pool->m_next->m_prev = pool->m_prev;
        hkMemoryAllocator& allocator = DAT_14382a4d0;
        allocator.Free(pool, sizeof(Pool));
    }
}
}   // namespace f4m_141824310

// @f4 0x141824380
namespace f4m_141824380 {
// src: PC_PDB_2019 0x141824380
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

struct PoolBlock
{
	char m_data[0xa08];
	PoolBlock* m_pPrev;
	PoolBlock* m_pNext;
	char m_tail[8];
};

class PoolD2_141824380
{
public:
	PoolBlock* m_pFreeList;

	~PoolD2_141824380();
};

PoolD2_141824380::~PoolD2_141824380()
{
	while (m_pFreeList)
	{
		PoolBlock* p = m_pFreeList;
		if (p->m_pPrev)
			p->m_pPrev->m_pNext = p->m_pNext;
		else
			m_pFreeList = p->m_pNext;
		if (p->m_pNext)
			p->m_pNext->m_pPrev = p->m_pPrev;
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(p, sizeof(PoolBlock));
	}
}
}   // namespace f4m_141824380

// @f4 0x1418243f0
namespace f4m_1418243f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418243f0)

struct hkMemoryAllocator_1418243f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418243f0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418243f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418243f0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418243f0<Elem_1418243f0>;
}   // namespace f4m_1418243f0

// @f4 0x141824450
namespace f4m_141824450 {
// src: PC_PDB_2019 0x140060630 (twin 0x141824450)

struct hkMemoryAllocator_141824450 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141824450 {
    uint64_t f;
};

template <typename T>
struct hkArray_141824450 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141824450*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141824450<Elem_141824450>;
}   // namespace f4m_141824450

// @f4 0x1418244b0
namespace f4m_1418244b0 {
// src: PC_PDB_2019 0x1418244b0

struct hkContainerHeapAllocator
{
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqSize);
    virtual void bufFree(void* buf, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

class hkgpConvexHullImpl
{
public:
    struct Edge
    {
        int m_vertexA;
        int m_vertexB;
        int m_triangleA;
        int m_triangleB;
    };
};

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename A>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray();
};

template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
    int capacityAndFlags = this->m_capacityAndFlags;
    this->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        hkMemoryAllocator& allocator = DAT_14382a4d0;
        allocator.bufFree(this->m_data, (capacityAndFlags & 0x3FFFFFFF) * (int)sizeof(T));
    }
    this->m_data = 0;
    this->m_capacityAndFlags = (int)0x80000000u;
}

template class hkArray<hkgpConvexHullImpl::Edge, hkContainerHeapAllocator>;
}   // namespace f4m_1418244b0

// @f4 0x141824510
namespace f4m_141824510 {
// src: PC_PDB_2019 0x140060630 (twin 0x141824510)

struct hkMemoryAllocator_141824510 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_141824510 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141824510 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141824510*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141824510<Elem_141824510>;
}   // namespace f4m_141824510

// @f4 0x141824570
namespace f4m_141824570 {
// src: PC_PDB_2019 0x140060630 (twin 0x141824570)

struct hkMemoryAllocator_141824570 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_141824570 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141824570 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141824570*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141824570<Elem_141824570>;
}   // namespace f4m_141824570

// @f4 0x1418245d0
namespace f4m_1418245d0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418245d0)

struct hkMemoryAllocator_1418245d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418245d0 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_1418245d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1418245d0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418245d0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418245d0<Elem_1418245d0>;
}   // namespace f4m_1418245d0

// @f4 0x141824630
namespace f4m_141824630 {
// src: PC_PDB_2019 0x140060630 (twin 0x141824630)

struct hkMemoryAllocator_141824630 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141824630 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141824630 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141824630*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141824630<Elem_141824630>;
}   // namespace f4m_141824630

// @f4 0x141824690
namespace f4m_141824690 {
// src: PC_PDB_2019 0x140060630 (twin 0x141824690)

struct hkMemoryAllocator_141824690 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141824690 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_141824690 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141824690*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141824690<Elem_141824690>;
}   // namespace f4m_141824690

// @f4 0x1418246f0
namespace f4m_1418246f0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418246f0)

struct hkMemoryAllocator_1418246f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418246f0 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_1418246f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1418246f0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418246f0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418246f0<Elem_1418246f0>;
}   // namespace f4m_1418246f0

// @f4 0x141824750
namespace f4m_141824750 {
// src: PC_PDB_2019 0x141572400 (twin 0x141824750)

extern "C" void* DAT_14382a4d0;

struct hkMemoryAllocator_141824750 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_141824750 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    

    ~InnerArr_141824750() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141824750*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_141824750 {
    InnerArr_141824750* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141824750();
};

hkArray_141824750::~hkArray_141824750() {
    InnerArr_141824750* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_141824750();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_141824750*>(&DAT_14382a4d0)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_141824750)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141824750

// @f4 0x141824810
namespace f4m_141824810 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_141824810 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_141824810 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_141824810 {
    ItemList_141824810* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t DAT_14382a4d0[];

static inline MemoryAllocator_141824810* Allocator_141824810()
{
    return reinterpret_cast<MemoryAllocator_141824810*>(DAT_14382a4d0);
}

void FUN_141824810(ListArray_141824810* array)
{
    ItemList_141824810* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_141824810& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_141824810()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_141824810()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141824810

// @f4 0x1418248d0
namespace f4m_1418248d0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418248d0)

struct hkMemoryAllocator_1418248d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418248d0 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_1418248d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1418248d0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418248d0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418248d0<Elem_1418248d0>;
}   // namespace f4m_1418248d0

// @f4 0x141824930
namespace f4m_141824930 {
// src: PC_PDB_2019 0x140060630 (twin 0x141824930)

struct hkMemoryAllocator_141824930 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_141824930 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141824930 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141824930*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141824930<Elem_141824930>;
}   // namespace f4m_141824930

// @f4 0x141824a60
namespace f4m_141824a60 {
// src: PC_PDB_2019 0x141824a60
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;
extern hkContainerTempAllocator DAT_14382a4c8;

class Unnamed_141824a60;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141824a60
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141824a60
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<Unnamed_141824a60, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_141824a60

// @f4 0x141824ac0
namespace f4m_141824ac0 {
// src: placeholder name for hkLocalArray destructor FUN_141824ac0 (hkLifoAllocator inline blockFree; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int DAT_145b02960;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub DAT_14382a4d0;
class hkLifoAllocator {
public:
    void blockFree(void *p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char *)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void *p, int numBytes);
    char pad0[0x10];
    int m_slabSize; int pad1;
    void *m_cur; char pad2[8];
    void *m_firstNonLifoEnd;
};
struct hkLocalArrayStub_141824ac0 {
    char *m_data; int m_size; int m_capacityAndFlags; char *m_localMemory; int m_initialCapacity;
    ~hkLocalArrayStub_141824ac0();
};
hkLocalArrayStub_141824ac0::~hkLocalArrayStub_141824ac0()
{
    if (m_localMemory == m_data) m_size = 0;
    int numBytes = (m_initialCapacity * (3 << 4) + 127) & ~127;
    ((hkLifoAllocator *)TlsGetValue(DAT_145b02960))->blockFree(m_localMemory, numBytes);
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(DAT_14382a4d0).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (3 << 4));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141824ac0

// @f4 0x141824b80
namespace f4m_141824b80 {
extern DWORD DAT_145b02960;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);

public:
    void blockFree(void* p, int numBytes)
    {
        int alignedSize = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize &&
            static_cast<char*>(p) + alignedSize == m_cur &&
            m_firstNonLifoEnd != p)
            m_cur = static_cast<char*>(p);
        else
            slowBlockFree(p, alignedSize);
    }
};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    ~hkLocalBuffer();
};

template <int M>
class hkMxVector {
    __m128 m_vec[M];
};

// src: PC_PDB_2019 0x141824b80
template <>
hkLocalBuffer<hkMxVector<4>>::~hkLocalBuffer()
{
    int numBytes = (m_size * static_cast<int>(sizeof(hkMxVector<4>)) + 127) & ~127;
    hkMxVector<4>* p = m_data;
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    allocator->blockFree(p, numBytes);
}
}   // namespace f4m_141824b80

// @f4 0x141824bf0
namespace f4m_141824bf0 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_141824bf0(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_141824bf0

// @f4 0x141824c20
namespace f4m_141824c20 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_141824c20(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_141824c20

// @f4 0x141824c50
namespace f4m_141824c50 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_141824c50(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_141824c50

// @f4 0x141824c80
namespace f4m_141824c80 {
extern void* DAT_142dcb170;
extern void* DAT_142c4a7c0;

struct MeshPartA_141824c80
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
};

struct MeshPartB_141824c80
{
    uint64_t unk00;      
};

struct MeshObject_141824c80
{
    void** vtable;                   
    uint64_t unk08;                  
    MeshPartA_141824c80 partA;       
    MeshPartB_141824c80 partB;       
};

void FUN_14182d450(MeshPartB_141824c80* part);
void FUN_141824310(MeshPartB_141824c80* part);
void FUN_14182d4e0(MeshPartA_141824c80* part);
void FUN_141824380(MeshPartA_141824c80* part);

void FUN_141824c80(MeshObject_141824c80* self)
{
    self->vtable = &DAT_142dcb170;
    FUN_14182d450(&self->partB);
    FUN_141824310(&self->partB);
    FUN_14182d4e0(&self->partA);
    FUN_141824380(&self->partA);
    self->vtable = &DAT_142c4a7c0;
}
}   // namespace f4m_141824c80

// @f4 0x141824ce0
namespace f4m_141824ce0 {
// src: PC_PDB_2019 0x141824ce0

// The hull keeps its state in a small mesh of lists, three growable arrays and a
// cached build configuration; the destructor clears the hull and releases the arrays.

extern "C" void FUN_14182d590(void* self, bool clear);   // hkgpConvexHullImpl::reset
extern "C" void FUN_14182d450(void* list);               // List<Triangle>::reset
extern "C" void FUN_14182d4e0(void* list);               // List<Vertex>::reset
extern "C" void FUN_141824310(void* allocator);          // ~PoolAllocator<Triangle>
extern "C" void FUN_141824380(void* allocator);          // ~PoolAllocator<Vertex>

extern "C" unsigned char DAT_142dcb170[];   // hkgpAbstractMesh vftable
extern "C" unsigned char DAT_142c4a7c0[];   // hkBaseObject vftable

// The Havok heap allocator interface; the block release entry is vtable slot 4.
class hkMemoryAllocator
{
public:
    virtual void unused00();
    virtual void unused08();
    virtual void unused10();
    virtual void unused18();
    virtual void blockFree(void* memory, int numBytes);
};

// The heap allocator the hull arrays release their storage to.
extern "C" unsigned char DAT_14382a4d0[];

// A growable Havok array: the top bit of the capacity word marks storage the array
// does not own and must not release.
template <typename T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray() throw()
    {
        m_size = 0;

        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator& alloc = *(hkMemoryAllocator*)DAT_14382a4d0;
            alloc.blockFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }

        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};

struct hkVector4f
{
    float m_quad[4];
};

// Three transposed points held as three 16-byte vectors.
struct hkFourTransposedPointsf
{
    hkVector4f m_planes[3];
};

// A pool-backed list of the mesh: the pool allocator object sits at its start.
struct hkgpMeshList
{
    void* m_pool00;
    void* m_pool08;
    void* m_pool10;
};

// One vertex of the mesh.
struct hkgpMeshVertex
{
    unsigned char m_bytes[64];
};

// The working mesh of the hull: a referenced object of vertices and triangles.
struct hkgpConvexHullMesh
{
    void* m_vfptr;                          // 0x00
    unsigned int m_referenceCount;          // 0x08
    unsigned short m_memSize;               // 0x0c
    unsigned short m_memFlags;              // 0x0e
    hkgpMeshList m_vertices;                // 0x10
    hkgpMeshList m_triangles;               // 0x28

    ~hkgpConvexHullMesh() throw()
    {
        m_vfptr = DAT_142dcb170;

        FUN_14182d450(&m_triangles);
        FUN_141824310(&m_triangles);
        FUN_14182d4e0(&m_vertices);
        FUN_141824380(&m_vertices);

        m_vfptr = DAT_142c4a7c0;
    }
};

// Cached settings the hull was built with.
struct hkgpConvexHullBuildConfig
{
    unsigned char m_bytes[16];
};

class hkgpConvexHullImpl
{
public:
    ~hkgpConvexHullImpl();

    hkgpConvexHullBuildConfig m_config;             // 0x00
    void* m_hull;                                   // 0x10
    hkgpConvexHullMesh m_mesh;                      // 0x18
    hkArray<hkgpMeshVertex> m_pendings;             // 0x58
    hkArray<hkVector4f> m_planes;                   // 0x68
    hkArray<hkFourTransposedPointsf> m_supportCache; // 0x78
};

// src: PC_PDB_2019 0x141824ce0
hkgpConvexHullImpl::~hkgpConvexHullImpl()
{
    FUN_14182d590(this, false);
}
}   // namespace f4m_141824ce0

// @f4 0x141824e30
namespace f4m_141824e30 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141824e30(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141824e30

// @f4 0x141824e60
namespace f4m_141824e60 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141824e60(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x1f0));
  return;
}
}   // namespace f4m_141824e60

// @f4 0x141824e90
namespace f4m_141824e90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_141824e90(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141824e90

// @f4 0x141824ed0
namespace f4m_141824ed0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141824ed0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141824ed0

// @f4 0x141824f20
namespace f4m_141824f20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141824f20(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141824f20

// @f4 0x141824f70
namespace f4m_141824f70 {
extern uint32_t DAT_145b02960;

struct Dispatcher_141824f70
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t value);
};

struct ThreadState_141824f70
{
    uint8_t unk00[0x58];
    Dispatcher_141824f70* unk58;
};

void FUN_141824f70(void* object)
{
    if (object == 0)
        return;

    ThreadState_141824f70* state = (ThreadState_141824f70*)TlsGetValue(DAT_145b02960);
    state->unk58->unk10(object, 0x1f0);
}
}   // namespace f4m_141824f70
