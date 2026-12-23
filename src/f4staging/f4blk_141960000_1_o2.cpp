// src/f4staging/f4blk_141960000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <xmmintrin.h>

// @f4 0x141961080
namespace f4m_141961080 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
namespace hkgpMeshBase { struct Triangle; }
namespace hkGeometryProcessing {
template <class T, int N, class Allocator>
class PoolAllocator {
public:
    struct Block {
        uint8_t m_storage[0x1008];
        Block* m_prev;        // 1008
        Block* m_next;        // 1010
        uint64_t m_numUsed;   // 1018
    };
    ~PoolAllocator();
    void releaseBlock(Block* b) {
        if (b->m_prev)
            b->m_prev->m_next = b->m_next;
        else
            m_firstBlock = b->m_next;
        if (b->m_next)
            b->m_next->m_prev = b->m_prev;
        Allocator::get().blockFree(b, sizeof(Block));
    }
    Block* m_firstBlock;
};
}
typedef hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Triangle, 32, hkContainerHeapAllocator> VertexPool;

// src: PC_PDB_2019 0x141961080
template <>
VertexPool::~PoolAllocator() {
    while (m_firstBlock)
        releaseBlock(m_firstBlock);
}
}   // namespace f4m_141961080

// @f4 0x1419610f0
namespace f4m_1419610f0 {
// src: PC_PDB_2019 0x1419610f0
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
	char m_data[0x608];
	PoolBlock* m_pPrev;
	PoolBlock* m_pNext;
	char m_tail[8];
};

class Pool_1419610f0
{
public:
	PoolBlock* m_pFreeList;

	~Pool_1419610f0();
};

// src: PC_PDB_2019 0x1419610f0
Pool_1419610f0::~Pool_1419610f0()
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
}   // namespace f4m_1419610f0

// @f4 0x141961160
namespace f4m_141961160 {
// src: PC_PDB_2019 0x141961160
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
	char m_data[0xe08];
	PoolBlock* m_pPrev;
	PoolBlock* m_pNext;
	char m_tail[8];
};

class PoolD_141961160
{
public:
	PoolBlock* m_pFreeList;

	~PoolD_141961160();
};

// src: PC_PDB_2019 0x141961160
PoolD_141961160::~PoolD_141961160()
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
}   // namespace f4m_141961160

// @f4 0x1419611d0
namespace f4m_1419611d0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint64_t DAT_14382a4d0;
extern void FUN_141960fa0(uint64_t);
extern void FUN_141963460(uint64_t, uint64_t);

void FUN_1419611d0(int64_t *argument1)
{
  if (*argument1 != 0) {
    FUN_141963460((uint64_t)(*argument1), (uint64_t)(0));
    ((Callback3V)(*(uint64_t *)(DAT_14382a4d0 + 0x10)))((uint64_t)(&DAT_14382a4d0), (uint64_t)(*argument1), (uint64_t)(0x18));
    *argument1 = 0;
  }
  FUN_141960fa0((uint64_t)(argument1 + 1));
  return;
}
}   // namespace f4m_1419611d0

// @f4 0x141961220
namespace f4m_141961220 {
// src: PC_PDB_2019 0x140060630 (twin 0x141961220)

struct hkMemoryAllocator_141961220 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141961220 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141961220 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141961220*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141961220<Elem_141961220>;
}   // namespace f4m_141961220

// @f4 0x141961280
namespace f4m_141961280 {
// src: PC_PDB_2019 0x140060630 (twin 0x141961280)

struct hkMemoryAllocator_141961280 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141961280 {
    uint64_t f;
};

template <typename T>
struct hkArray_141961280 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141961280*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141961280<Elem_141961280>;
}   // namespace f4m_141961280

// @f4 0x1419612e0
namespace f4m_1419612e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419612e0)

struct hkMemoryAllocator_1419612e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419612e0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419612e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419612e0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419612e0<Elem_1419612e0>;
}   // namespace f4m_1419612e0

// @f4 0x141961340
namespace f4m_141961340 {
// src: PC_PDB_2019 0x140060630 (twin 0x141961340)

struct hkMemoryAllocator_141961340 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141961340 {
    uint64_t f;
};

template <typename T>
struct hkArray_141961340 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141961340*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141961340<Elem_141961340>;
}   // namespace f4m_141961340

// @f4 0x1419613a0
namespace f4m_1419613a0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct hkResult {
    hkResult() {}
    int m_enum;
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqCapacity, int sizeElem);
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _reserve(hkMemoryAllocator& alloc, int n) {
        const int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }
    T* _expandBy(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

struct hkgpMeshBase {
    struct Edge {
        uint64_t m_triangle;
        uint64_t m_index;
    };
};
typedef hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator> EdgeArray;

// src: PC_PDB_2019 0x1419613a0
template <>
hkArray<EdgeArray*, hkContainerHeapAllocator>::~hkArray() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace f4m_1419613a0

// @f4 0x141961400
namespace f4m_141961400 {
// src: PC_PDB_2019 0x140060630 (twin 0x141961400)

struct hkMemoryAllocator_141961400 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141961400 {
    uint64_t f;
};

template <typename T>
struct hkArray_141961400 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141961400*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141961400<Elem_141961400>;
}   // namespace f4m_141961400

// @f4 0x141961460
namespace f4m_141961460 {
// src: PC_PDB_2019 0x140060630 (twin 0x141961460)

struct hkMemoryAllocator_141961460 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141961460 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141961460 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141961460*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141961460<Elem_141961460>;
}   // namespace f4m_141961460

// @f4 0x1419614c0
namespace f4m_1419614c0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
struct hkContainerHeapAllocatorTag;
template <class A, class V, class T, class E, class P, int I, int J, int K, int L>
struct hkgpTriangulatorType {
    struct Edge {
        uint64_t m_triangle;
        uint64_t m_index;
    };
};
namespace hkgpTriangulatorBase {
struct VertexBase;
struct TriangleBase;
template <class A> struct DefaultEdgeData;
template <class D, class A> struct SparseEdgeDataPolicy;
}
typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Edge TriEdge;

// src: PC_PDB_2019 0x1419614c0
template <>
hkArray<TriEdge, hkContainerHeapAllocator>::~hkArray() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace f4m_1419614c0

// @f4 0x141961520
namespace f4m_141961520 {
// src: PC_PDB_2019 0x140060630 (twin 0x141961520)

struct hkMemoryAllocator_141961520 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141961520 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141961520 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141961520*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141961520<Elem_141961520>;
}   // namespace f4m_141961520

// @f4 0x141961580
namespace f4m_141961580 {
// src: PC_PDB_2019 0x140060630 (twin 0x141961580)

struct hkMemoryAllocator_141961580 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141961580 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141961580 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141961580*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141961580<Elem_141961580>;
}   // namespace f4m_141961580

// @f4 0x1419615e0
namespace f4m_1419615e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419615e0)

struct hkMemoryAllocator_1419615e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419615e0 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_1419615e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419615e0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419615e0<Elem_1419615e0>;
}   // namespace f4m_1419615e0

// @f4 0x141961640
namespace f4m_141961640 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141961640)

struct hkMemoryAllocator_141961640 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141961640 {
    uint64_t f[18];
};

template <typename T>
struct hkArray_141961640 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141961640() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141961640*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141961640<Elem_141961640>;
}   // namespace f4m_141961640

// @f4 0x1419616a0
namespace f4m_1419616a0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1419616a0)

struct hkMemoryAllocator_1419616a0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419616a0 {
    uint64_t f[5];
};

template <typename T>
struct hkArray_1419616a0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1419616a0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419616a0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419616a0<Elem_1419616a0>;
}   // namespace f4m_1419616a0

// @f4 0x141961700
namespace f4m_141961700 {
// src: PC_PDB_2019 0x140060630 (twin 0x141961700)

struct hkMemoryAllocator_141961700 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141961700 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141961700 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141961700*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141961700<Elem_141961700>;
}   // namespace f4m_141961700

// @f4 0x141961760
namespace f4m_141961760 {
// src: PC_PDB_2019 0x140060630 (twin 0x141961760)

struct hkMemoryAllocator_141961760 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141961760 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141961760 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141961760*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141961760<Elem_141961760>;
}   // namespace f4m_141961760

// @f4 0x1419617c0
namespace f4m_1419617c0 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_1419617c0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_1419617c0 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_1419617c0 {
    ItemList_1419617c0* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t DAT_14382a4d0[];

static inline MemoryAllocator_1419617c0* Allocator_1419617c0()
{
    return reinterpret_cast<MemoryAllocator_1419617c0*>(DAT_14382a4d0);
}

void FUN_1419617c0(ListArray_1419617c0* array)
{
    ItemList_1419617c0* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_1419617c0& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_1419617c0()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_1419617c0()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_1419617c0

// @f4 0x141961880
namespace f4m_141961880 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_141961880 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_141961880 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_141961880 {
    ItemList_141961880* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t DAT_14382a4d0[];

static inline MemoryAllocator_141961880* Allocator_141961880()
{
    return reinterpret_cast<MemoryAllocator_141961880*>(DAT_14382a4d0);
}

void FUN_141961880(ListArray_141961880* array)
{
    ItemList_141961880* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_141961880& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_141961880()->Free(entry.data, (capacity & 0x3fffffff) * 32);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_141961880()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141961880

// @f4 0x141961940
namespace f4m_141961940 {
// src: PC_PDB_2019 0x141961940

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
    static hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

class hkgpMesh {
public:
    struct SingleEdge {
        uint8_t data[40];
    };
};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        for (int i = m_size - 1; i >= 0; --i) {
            m_data[i].~T();
        }
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int>(DONT_DEALLOCATE_FLAG);
    }
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
};

template <>
inline hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator>::~hkArray() {
    this->_clearAndDeallocate(hkContainerHeapAllocator::get(this));
}

template <>
hkArray<hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArray() {
    hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator>* data = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator>& elem = data[i];
        elem.m_size = 0;
        if ((elem.m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            hkContainerHeapAllocator::get(&elem).bufFree(
                elem.m_data,
                (elem.m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkgpMesh::SingleEdge)));
        }
        elem.m_data = 0;
        elem.m_capacityAndFlags = static_cast<int>(DONT_DEALLOCATE_FLAG);
    }
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
        hkContainerHeapAllocator::get(this).bufFree(
            m_data,
            (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator>)));
    }
    m_data = 0;
    m_capacityAndFlags = static_cast<int>(DONT_DEALLOCATE_FLAG);
}
}   // namespace f4m_141961940

// @f4 0x141961a00
namespace f4m_141961a00 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_141961a00 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_141961a00 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_141961a00 {
    ItemList_141961a00* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t DAT_14382a4d0[];

static inline MemoryAllocator_141961a00* Allocator_141961a00()
{
    return reinterpret_cast<MemoryAllocator_141961a00*>(DAT_14382a4d0);
}

void FUN_141961a00(ListArray_141961a00* array)
{
    ItemList_141961a00* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_141961a00& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_141961a00()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_141961a00()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141961a00

// @f4 0x141961bf0
namespace f4m_141961bf0 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void FUN_141961bf0(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &DAT_14382a4d0;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141961bf0

// @f4 0x141961c50
namespace f4m_141961c50 {
// src: PC_PDB_2019 0x140060630 (twin 0x141961c50)

struct hkMemoryAllocator_141961c50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141961c50 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141961c50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141961c50*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141961c50<Elem_141961c50>;
}   // namespace f4m_141961c50

// @f4 0x141961cb0
namespace f4m_141961cb0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141961cb0)

struct hkMemoryAllocator_141961cb0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141961cb0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141961cb0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141961cb0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141961cb0<Elem_141961cb0>;
}   // namespace f4m_141961cb0

// @f4 0x141961d10
namespace f4m_141961d10 {
// src: PC_PDB_2019 0x140060630 (twin 0x141961d10)

struct hkMemoryAllocator_141961d10 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141961d10 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141961d10 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141961d10*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141961d10<Elem_141961d10>;
}   // namespace f4m_141961d10

// @f4 0x141961d70
namespace f4m_141961d70 {
// src: PC_PDB_2019 0x140060630 (twin 0x141961d70)

struct hkMemoryAllocator_141961d70 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141961d70 {
    uint64_t f;
};

template <typename T>
struct hkArray_141961d70 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141961d70*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141961d70<Elem_141961d70>;
}   // namespace f4m_141961d70

// @f4 0x141961e90
namespace f4m_141961e90 {
// src: placeholder name for hkLocalArray destructor FUN_141961e90 (hkLifoAllocator inline blockFree; shape from local disassembly)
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
struct hkLocalArrayStub_141961e90 {
    char *m_data; int m_size; int m_capacityAndFlags; char *m_localMemory; int m_initialCapacity;
    ~hkLocalArrayStub_141961e90();
};
hkLocalArrayStub_141961e90::~hkLocalArrayStub_141961e90()
{
    if (m_localMemory == m_data) m_size = 0;
    int numBytes = (m_initialCapacity * (1 << 4) + 127) & ~127;
    ((hkLifoAllocator *)TlsGetValue(DAT_145b02960))->blockFree(m_localMemory, numBytes);
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(DAT_14382a4d0).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (1 << 4));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141961e90

// @f4 0x141961f50
namespace f4m_141961f50 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_141961f50(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_141961f50

// @f4 0x141961f80
namespace f4m_141961f80 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_141961f80(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_141961f80

// @f4 0x141961fb0
namespace f4m_141961fb0 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_141961fb0(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_141961fb0

// @f4 0x141961fe0
namespace f4m_141961fe0 {
extern void* DAT_142de0ff0;
extern void* DAT_142c4a7c0;

struct MeshPartA_141961fe0
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
};

struct MeshPartB_141961fe0
{
    uint64_t unk00;      
};

struct MeshObject_141961fe0
{
    void** vtable;                   
    uint64_t unk08;                  
    MeshPartA_141961fe0 partA;       
    MeshPartB_141961fe0 partB;       
};

void FUN_141975720(MeshPartB_141961fe0* part);
void FUN_141961010(MeshPartB_141961fe0* part);
void FUN_141975840(MeshPartA_141961fe0* part);
void FUN_1419610f0(MeshPartA_141961fe0* part);

void FUN_141961fe0(MeshObject_141961fe0* self)
{
    self->vtable = &DAT_142de0ff0;
    FUN_141975720(&self->partB);
    FUN_141961010(&self->partB);
    FUN_141975840(&self->partA);
    FUN_1419610f0(&self->partA);
    self->vtable = &DAT_142c4a7c0;
}
}   // namespace f4m_141961fe0
