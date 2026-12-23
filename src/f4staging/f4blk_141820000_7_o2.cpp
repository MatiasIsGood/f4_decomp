// src/f4staging/f4blk_141820000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141827280
namespace f4m_141827280 {
// Havok's memory allocator interface; the shared headers do not carry it yet.
class hkMemoryAllocator
{
public:
    virtual void vf0() = 0;
    virtual void* vf1(int size) = 0;
    virtual void deallocate(void* p, int size) = 0;   // vtable slot 2
};

// One block of the pool: the free-list links sit at the end of the block.
struct hkgpTriangleNode
{
    uint8_t m_data[0x1008];    // 0x0000
    hkgpTriangleNode* m_prev;  // 0x1008
    hkgpTriangleNode* m_next;  // 0x1010
};

// The pool a convex hull's triangles come from.
class hkgpTrianglePool
{
public:
    void clear();

    hkgpTriangleNode* m_freeList;   // 0x0000
};

// The global allocator the pools use.
extern "C" char DAT_14382a4d0;

// src: PC_PDB_2019 0x141827280
void hkgpTrianglePool::clear()
{
    while (m_freeList != 0)
    {
        hkgpTriangleNode* const p = m_freeList;
        if (p->m_prev != 0)
            p->m_prev->m_next = p->m_next;
        else
            m_freeList = p->m_next;
        if (p->m_next != 0)
            p->m_next->m_prev = p->m_prev;
        reinterpret_cast<hkMemoryAllocator*>(&DAT_14382a4d0)->deallocate(p, 0x1020);
    }
}
}   // namespace f4m_141827280

// @f4 0x1418272f0
namespace f4m_1418272f0 {
// src: PC_PDB_2019 0x1418272f0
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

class PoolD2_1418272f0
{
public:
	PoolBlock* m_pFreeList;

	~PoolD2_1418272f0();
};

PoolD2_1418272f0::~PoolD2_1418272f0()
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
}   // namespace f4m_1418272f0

// @f4 0x141827400
namespace f4m_141827400 {
// src: PC_PDB_2019 0x141827400
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = DAT_14382a4d0;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct CellLike_141827400
{
	hkArray<int, hkContainerHeapAllocator> m_items;
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x141827400
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<CellLike_141827400>;
}   // namespace f4m_141827400

// @f4 0x1418274a0
namespace f4m_1418274a0 {
// src: PC_PDB_2019 0x1418274a0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = DAT_14382a4d0;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Edge_1418274a0
{
	char m_pad[16];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x1418274a0
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<hkArray<Edge_1418274a0, hkContainerHeapAllocator> >;
}   // namespace f4m_1418274a0

// @f4 0x141827560
namespace f4m_141827560 {
// src: PC_PDB_2019 0x140060630 (twin 0x141827560)

struct hkMemoryAllocator_141827560 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141827560 {
    uint64_t f;
};

template <typename T>
struct hkArray_141827560 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141827560*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141827560<Elem_141827560>;
}   // namespace f4m_141827560

// @f4 0x1418275c0
namespace f4m_1418275c0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get(const void*) {
        return DAT_14382a4d0;
    }
};

class hkgpConvexHullImpl {
public:
    struct Vertex;
};

template <typename T, typename Allocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1418275c0
template <typename T, typename Allocator>
void hkArray<T, Allocator>::clearAndDeallocate() {
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
        Allocator::get(this).bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(T)));
    }
    m_data = nullptr;
    m_capacityAndFlags = static_cast<int>(DONT_DEALLOCATE_FLAG);
}

template void hkArray<hkgpConvexHullImpl::Vertex*, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_1418275c0

// @f4 0x141827620
namespace f4m_141827620 {
// src: PC_PDB_2019 0x140060630 (twin 0x141827620)

struct hkMemoryAllocator_141827620 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141827620 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141827620 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141827620*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141827620<Elem_141827620>;
}   // namespace f4m_141827620

// @f4 0x141827680
namespace f4m_141827680 {
// src: PC_PDB_2019 0x140060630 (twin 0x141827680)

struct hkMemoryAllocator_141827680 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_141827680 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141827680 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141827680*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141827680<Elem_141827680>;
}   // namespace f4m_141827680

// @f4 0x1418276e0
namespace f4m_1418276e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418276e0)

struct hkMemoryAllocator_1418276e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_1418276e0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_1418276e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418276e0*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418276e0<Elem_1418276e0>;
}   // namespace f4m_1418276e0

// @f4 0x141827740
namespace f4m_141827740 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141827740)

struct hkMemoryAllocator_141827740 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141827740 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_141827740 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141827740() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141827740*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141827740<Elem_141827740>;
}   // namespace f4m_141827740

// @f4 0x1418277a0
namespace f4m_1418277a0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418277a0)

struct hkMemoryAllocator_1418277a0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418277a0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1418277a0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418277a0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418277a0<Elem_1418277a0>;
}   // namespace f4m_1418277a0

// @f4 0x141827800
namespace f4m_141827800 {
// src: PC_PDB_2019 0x140060630 (twin 0x141827800)

struct hkMemoryAllocator_141827800 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141827800 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_141827800 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141827800*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141827800<Elem_141827800>;
}   // namespace f4m_141827800

// @f4 0x141827860
namespace f4m_141827860 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141827860)

struct hkMemoryAllocator_141827860 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141827860 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_141827860 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141827860() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141827860*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141827860<Elem_141827860>;
}   // namespace f4m_141827860

// @f4 0x1418278c0
namespace f4m_1418278c0 {
// src: PC_PDB_2019 0x141572400 (twin 0x1418278c0)

extern "C" void* DAT_14382a4d0;

struct hkMemoryAllocator_1418278c0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_1418278c0 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    

    ~InnerArr_1418278c0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418278c0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_1418278c0 {
    InnerArr_1418278c0* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1418278c0();
};

hkArray_1418278c0::~hkArray_1418278c0() {
    InnerArr_1418278c0* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_1418278c0();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_1418278c0*>(&DAT_14382a4d0)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_1418278c0)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1418278c0

// @f4 0x141827980
namespace f4m_141827980 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_141827980 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_141827980 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_141827980 {
    ItemList_141827980* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t DAT_14382a4d0[];

static inline MemoryAllocator_141827980* Allocator_141827980()
{
    return reinterpret_cast<MemoryAllocator_141827980*>(DAT_14382a4d0);
}

void FUN_141827980(ListArray_141827980* array)
{
    ItemList_141827980* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_141827980& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_141827980()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_141827980()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141827980

// @f4 0x141827a40
namespace f4m_141827a40 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141827a40)

struct hkMemoryAllocator_141827a40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141827a40 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_141827a40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141827a40() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141827a40*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141827a40<Elem_141827a40>;
}   // namespace f4m_141827a40

// @f4 0x141827aa0
namespace f4m_141827aa0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141827aa0)

struct hkMemoryAllocator_141827aa0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_141827aa0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141827aa0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141827aa0*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141827aa0<Elem_141827aa0>;
}   // namespace f4m_141827aa0
