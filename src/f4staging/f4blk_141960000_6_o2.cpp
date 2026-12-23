// src/f4staging/f4blk_141960000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "havok_base.h"

// @f4 0x141966000
namespace f4m_141966000 {
struct MeshTriangleBlock;
struct MeshTriangleSlot {
  MeshTriangleSlot *next;
  MeshTriangleSlot *previous;
  uint8_t geometry[80 - 2 * sizeof(void *)];
  MeshTriangleBlock *block;
  uint8_t slotTail[96 - 80 - sizeof(void *)];
};
struct MeshTriangleBlock {
  MeshTriangleSlot slots[32];
  MeshTriangleSlot *freeList;
  MeshTriangleBlock *previous;
  MeshTriangleBlock *next;
  int used;
};
struct MeshTrianglePool {
  MeshTriangleBlock *firstBlock;
  MeshTriangleSlot *first;
  int count;
};
static_assert(sizeof(MeshTriangleSlot) == 96, "Mesh pool slot stride");
struct MeshHeap {
  const void *const *dispatch;
  void *Allocate(int bytes) {
    typedef void *(*AllocateFn)(MeshHeap *, int);
    return reinterpret_cast<AllocateFn>(dispatch[1])(this, bytes);
  }
};
extern MeshHeap DAT_14382a4d0;

// src: allocates a triangulator block and links its 32 triangle slots in
// address order.
MeshTriangleBlock *AllocateMeshTriangleBlock(MeshTrianglePool *pool) {
  MeshTriangleSlot *head = 0;
  MeshTriangleBlock *block = static_cast<MeshTriangleBlock *>(
      DAT_14382a4d0.Allocate(sizeof(MeshTriangleBlock)));
  if (block) {
    for (int i = 31; i >= 0; --i) {
      MeshTriangleSlot *slot = &block->slots[i];
      slot->next = head;
      head = slot;
    }
    block->used = 0;
    block->freeList = head;
    block->previous = 0;
    block->next = pool->firstBlock;
    pool->firstBlock = block;
    if (block->next)
      block->next->previous = block;
  }
  return block;
}
}   // namespace f4m_141966000

// @f4 0x1419660a0
namespace f4m_1419660a0 {
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct Triangle_1419660a0
{
	Triangle_1419660a0* m_nextFree;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	uint64_t m_unk40;
	uint64_t m_unk48;
	uint64_t m_unk50;
	uint64_t m_unk58;
	uint64_t m_unk60;
	uint64_t m_unk68;
	uint64_t m_unk70;
	uint64_t m_unk78;
};

struct Pool_1419660a0
{
	Triangle_1419660a0 m_items[32];
	Triangle_1419660a0* m_free;
	Pool_1419660a0* m_next;
	Pool_1419660a0* m_prev;
	int m_used;
};

struct PoolAllocator_1419660a0
{
	Pool_1419660a0* m_pools;
	Pool_1419660a0* FUN_1419660a0();
};

// src: PC_PDB_2019 0x1419660a0
Pool_1419660a0* PoolAllocator_1419660a0::FUN_1419660a0()
{
	hkMemoryAllocator& allocator = DAT_14382a4d0;
	Triangle_1419660a0* head = 0;
	Pool_1419660a0* pool = static_cast<Pool_1419660a0*>(allocator.blockAlloc(sizeof(Pool_1419660a0)));
	if (pool) {
		for (__int64 i = 31; i >= 0; --i) {
			Triangle_1419660a0* tri = &pool->m_items[i];
			tri->m_nextFree = head;
			head = tri;
		}
		pool->m_used = 0;
		pool->m_free = head;
		pool->m_next = 0;
		pool->m_prev = m_pools;
		m_pools = pool;
		if (pool->m_prev)
			pool->m_prev->m_next = pool;
	}
	return pool;
}
}   // namespace f4m_1419660a0

// @f4 0x141966140
namespace f4m_141966140 {
struct MeshVertexBlock;
struct MeshVertexSlot {
  MeshVertexSlot *next;
  MeshVertexSlot *previous;
  uint8_t geometry[32 - 2 * sizeof(void *)];
  MeshVertexBlock *block;
  uint8_t slotTail[48 - 32 - sizeof(void *)];
};
struct MeshVertexBlock {
  MeshVertexSlot slots[32];
  MeshVertexSlot *freeList;
  MeshVertexBlock *previous;
  MeshVertexBlock *next;
  int used;
};
struct MeshVertexPool {
  MeshVertexBlock *firstBlock;
  MeshVertexSlot *first;
  int count;
};
static_assert(sizeof(MeshVertexSlot) == 48, "Mesh pool slot stride");
struct MeshHeap {
  const void *const *dispatch;
  void *Allocate(int bytes) {
    typedef void *(*AllocateFn)(MeshHeap *, int);
    return reinterpret_cast<AllocateFn>(dispatch[1])(this, bytes);
  }
};
extern MeshHeap DAT_14382a4d0;

// src: allocates a triangulator block and links its 32 vertex slots in address
// order.
MeshVertexBlock *AllocateMeshVertexBlock(MeshVertexPool *pool) {
  MeshVertexSlot *head = 0;
  MeshVertexBlock *block = static_cast<MeshVertexBlock *>(
      DAT_14382a4d0.Allocate(sizeof(MeshVertexBlock)));
  if (block) {
    for (int i = 31; i >= 0; --i) {
      MeshVertexSlot *slot = &block->slots[i];
      slot->next = head;
      head = slot;
    }
    block->used = 0;
    block->freeList = head;
    block->previous = 0;
    block->next = pool->firstBlock;
    pool->firstBlock = block;
    if (block->next)
      block->next->previous = block;
  }
  return block;
}
}   // namespace f4m_141966140

// @f4 0x1419661e0
namespace f4m_1419661e0 {
class Allocator {
public:
    virtual void Slot0();
    virtual void *Allocate(int size);
};

extern Allocator DAT_14382a4d0;

struct Slot {
    Slot *next;
    char data[0x68];
};

struct Page {
    Slot slots[32];
    Slot *freeList;
    Page *previous;
    Page *next;
    uint32_t used;
    char pad[4];
};

struct PageList {
    Page *head;
    Page *FUN_1419661e0();
};

Page *PageList::FUN_1419661e0() {
    Allocator &allocator = DAT_14382a4d0;
    Slot *free = 0;
    Page *page = (Page *)allocator.Allocate(sizeof(Page));
    if (page) {
        for (int index = 31; index >= 0; --index) {
            Slot* slot = &page->slots[index];
            slot->next = free;
            free = slot;
        }
        page->used = 0;
        page->freeList = free;
        page->previous = 0;
        page->next = head;
        head = page;
        if (page->next)
            page->next->previous = page;
    }
    return page;
}
}   // namespace f4m_1419661e0

// @f4 0x141966300
namespace f4m_141966300 {
// hkContainerHeapAllocator::s_alloc, passed to hkArrayUtil::_reserveMore as the hkMemoryAllocator.  // src: PDB 1.10.155
struct hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

void FUN_1414d7200(hkMemoryAllocator& alloc, void* array, int sizeElem);  // hkArrayUtil::_reserveMore  // src: PDB 1.10.155

typedef unsigned __int64 hkUlong;  // src: PDB 1.10.155

// hkIsPodType tags a trivially copyable element type.  // src: PDB 1.10.155
struct hkTypeIsPod
{
};

template <typename T>
struct hkIsPodType
{
    typedef hkTypeIsPod type;
};

namespace hkArrayUtil
{
// Copies n elements into uninitialised storage.  // src: PDB 1.10.155
template <typename T>
void constructWithCopy(T* t, int n, const T& tcopy, hkTypeIsPod)
{
    for (int i = 0; i < n; ++i)
        t[i] = tcopy;
}
}

// hkArray<T> storage and the indexOf/pushBack inlines it uses.  // src: PDB 1.10.155
template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getSize() const
    {
        return m_size;
    }

    int getCapacity() const
    {
        return m_capacityAndFlags & 0x3FFFFFFF;
    }

    const T& operator[](int i) const
    {
        return m_data[i];
    }

    int indexOf(const T& t, int startIdx = 0, int endIdx = -1) const
    {
        if (endIdx < 0)
            endIdx = m_size;
        for (int i = startIdx; i < endIdx; ++i)
        {
            if (m_data[i] == t)
                return i;
        }
        return -1;
    }

    void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            FUN_1414d7200(DAT_14382a4d0, this, sizeof(T));
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, typename hkIsPodType<T>::type());
        ++m_size;
    }
};

// hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>  // src: PDB 1.10.155
struct DefaultEdgeData
{
    hkArray<hkUlong> m_tags;
};

// hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>::appendOrReplace  // src: PDB 1.10.155
void FUN_141966300(DefaultEdgeData* self, const DefaultEdgeData* newData)
{
    for (int i = 0; i < newData->m_tags.getSize(); ++i)
    {
        if (self->m_tags.indexOf(newData->m_tags[i]) == -1)
            self->m_tags.pushBack(newData->m_tags[i]);
    }
}
}   // namespace f4m_141966300

// @f4 0x1419664b0
namespace f4m_1419664b0 {
// Havok geometry-processing topology (Common/Internal/GeometryProcessing/Topology/hkgpTopology.h).

namespace hkgpMeshBase
{
struct Edge;
struct Vertex;
struct Triangle;
}

namespace hkAlgorithm
{
template <typename T>
__forceinline void swap(T& x, T& y)
{
    T t(x);
    x = y;
    y = t;
}
}

namespace hkgpTopology
{
template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER>
struct Edge
{
    typedef EDGE tEdge;
    typedef VERTEX tVertex;
    typedef TRIANGLE tTriangle;
    typedef unsigned __int64 Uid;

    __forceinline Edge() {}
    __forceinline Edge(TRIANGLE* t, int i) : m_triangle(t), m_index(i) {}
    // Q14: the index is decoded before the triangle (the game keeps the link in the triangle register and copies it for the index)
    __forceinline Edge(Uid uid) { m_index = (int)(uid & 3); m_triangle = (TRIANGLE*)(uid & ~(Uid)3); }

    static __forceinline int next(int i) { return (9 >> (i << 1)) & 3; }
    static __forceinline int prev(int i) { return (18 >> (i << 1)) & 3; }
    static __forceinline const EDGE& null();

    // Q14: the index is widened as unsigned in the uid (the game zero-extends it here, sign-extends it as a subscript)
    __forceinline Uid uid() const { return (Uid)m_triangle + (unsigned int)m_index; }
    __forceinline bool isValid() const { return m_triangle != 0; }
    __forceinline EDGE next() const { return EDGE(m_triangle, next(m_index)); }
    __forceinline EDGE prev() const { return EDGE(m_triangle, prev(m_index)); }
    __forceinline EDGE link() const { return EDGE(m_triangle->m_links[m_index]); }
    __forceinline void bind(const EDGE& e) const
    {
        m_triangle->m_links[m_index] = e.uid();
        if (e.isValid())
            e.m_triangle->m_links[e.m_index] = uid();
    }
    void bindSides() const;

    TRIANGLE* m_triangle;
    int m_index;
};

}

namespace hkgpMeshBase
{
// src: reasoned layout (list links first; the edge links are read at +0x28)
struct Triangle
{
    Triangle* m_prev;
    Triangle* m_next;
    Vertex* m_vertices[3];
    unsigned __int64 m_links[3];
};

struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
{
    typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> tBase;
    __forceinline Edge() {}
    __forceinline Edge(Triangle* t, int i) : tBase(t, i) {}
    __forceinline Edge(tBase::Uid uid) : tBase(uid) {}
};
}

// The null edge is a function-local static of null() at the game's address; it is written with the game's guard by hand.
extern hkgpMeshBase::Edge DAT_145b07e60;
extern unsigned int DAT_145b07e70;

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER>
__forceinline const EDGE& hkgpTopology::Edge<EDGE, VERTEX, TRIANGLE, VERTEX_MEMBER>::null()
{
    if (!(DAT_145b07e70 & 1))
    {
        DAT_145b07e70 |= 1;
        DAT_145b07e60.m_triangle = 0;
        DAT_145b07e60.m_index = 0;
    }
    return DAT_145b07e60;
}

// src: PC_PDB_2019 0x1419664b0
template <>
void hkgpTopology::Edge<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkgpMeshBase::Vertex*>::bindSides() const
{
    tEdge n = next().link();
    tEdge p = prev().link();
    if (p.isValid())
        hkAlgorithm::swap(n, p);
    if (n.isValid())
    {
        n.bind(p);
        next().bind(null());
        prev().bind(null());
    }
}
}   // namespace f4m_1419664b0

// @f4 0x1419668c0
namespace f4m_1419668c0 {
class IConvexOverlapImpl
{
public:
    virtual void Dummy00();
    virtual float GetDistance(void* a, void* b, bool flag);
    virtual bool FUN_1419668c0(void* a, void* b, float threshold);
};

bool IConvexOverlapImpl::FUN_1419668c0(void* a, void* b, float threshold)
{
    return threshold >= GetDistance(a, b, true);
}
}   // namespace f4m_1419668c0

// @f4 0x141966b50
namespace f4m_141966b50 {
// FUN_141966b50: clears a Havok-style array of arrays. Destroys the inner arrays from last to
// first (freeing the 32-byte-element storage they own to the global allocator), then empties the
// outer array.

class HavokAllocator
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void BlockFree(void* a_block, unsigned int a_bytes);
};

extern HavokAllocator DAT_14382a4d0;

struct Element32
{
    unsigned char pad00[0x20];
};

struct InnerArray
{
    ~InnerArray()
    {
        size = 0;
        if (capacityAndFlags >= 0) {
            HavokAllocator* allocator = &DAT_14382a4d0;
            allocator->BlockFree(data, (capacityAndFlags & 0x3fffffff) * sizeof(Element32));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }

    Element32* data;
    int size;
    int capacityAndFlags;
};

struct OuterArray
{
    void FUN_141966b50();

    InnerArray* data;
    int size;
    int capacityAndFlags;
    int unk10;
};

void OuterArray::FUN_141966b50()
{
    InnerArray* elements = data;
    for (int i = size - 1; i >= 0; --i) {
        elements[i].~InnerArray();
    }
    unk10 = 0;
    size = 0;
}
}   // namespace f4m_141966b50

// @f4 0x141966bf0
namespace f4m_141966bf0 {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator DAT_14382a4d0;

struct Item_141966bf0 {
    char data[0x28];
};

struct hkItemArray_141966bf0
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = DAT_14382a4d0;
            allocator.Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(Item_141966bf0));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    Item_141966bf0* m_data;     // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};

struct Owner_141966bf0
{
    hkItemArray_141966bf0* m_data;      // 0x00
    int m_size;                         // 0x08
    int pad0c;
    int m_count;                        // 0x10

    void FUN_141966bf0();
};

void Owner_141966bf0::FUN_141966bf0()
{
    hkItemArray_141966bf0* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i]._clearAndDeallocate();
    m_count = 0;
    m_size = 0;
}
}   // namespace f4m_141966bf0

// @f4 0x141966c90
namespace f4m_141966c90 {
class hkMemoryAllocator_141966c90
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void BufFree(void* data, int bytes);   // 0x20
};

extern hkMemoryAllocator_141966c90 DAT_14382a4d0;   // container heap allocator

struct Element_141966c90
{
    char data[0x10];
};

struct InnerArray_141966c90
{
    Element_141966c90* data;    // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0C: 0x80000000 = do not deallocate

    void ClearAndDeallocate()
    {
        size = 0;
        if (capacityAndFlags >= 0)
        {
            hkMemoryAllocator_141966c90& allocator = DAT_14382a4d0;
            allocator.BufFree(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(Element_141966c90));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};

struct OuterArray_141966c90
{
    InnerArray_141966c90* data;   // 0x00
    int size;                     // 0x08
    int capacityAndFlags;         // 0x0C
    int count10;                  // 0x10

    void FUN_141966c90();
};

// Deallocates every inner array (last to first) and empties the outer array.
void OuterArray_141966c90::FUN_141966c90()
{
    InnerArray_141966c90* items = data;
    for (__int64 i = size - 1; i >= 0; --i)
        items[i].ClearAndDeallocate();
    count10 = 0;
    size = 0;
}
}   // namespace f4m_141966c90

// @f4 0x141966d30
namespace f4m_141966d30 {
// Havok geometry processing: empties a pool allocator of triangulator edge data by releasing its pools one by one
// (each pool is unlinked from the pool list and its block given back to the container heap allocator).
// Written after the Havok 2014.1.0 SDK headers (src: Havok 2014.1.0 SDK, hkGeometryProcessing.h/.inl,
// hkContainerAllocators.h, hkMemoryAllocator.h); the instance's names and the allocator global's name from the PDB
// (src: PDB 1.10.155). The global keeps its placeholder; the edge data is a private stand-in of its size.

typedef unsigned char hkUint8;   // src: Havok 2014.1.0 SDK, hkBaseTypes.h

// src: Havok 2014.1.0 SDK, hkMemoryAllocator.h (the first slots)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

// src: Havok 2014.1.0 SDK, hkContainerAllocators.h
struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
        virtual void* blockAlloc(int numBytes);
        virtual void blockFree(void* p, int numBytes);
    };

    hkMemoryAllocator& get(const void*);
};

extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc (src: PDB 1.10.155)

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

// src: PDB 1.10.155 (name and size)
struct hkgpTriangulatorBase
{
    template <typename ALLOCATOR>
    struct DefaultEdgeData
    {
        hkUint8 unknown000[0x20];
    };
};

namespace hkGeometryProcessing {

// src: Havok 2014.1.0 SDK, hkGeometryProcessing.h/.inl
template <typename T, const int N, typename ALLOCATOR>
struct PoolAllocator
{
    struct Item
    {
        __declspec(align(16)) hkUint8 m_data[sizeof(T)];
        __declspec(align(16)) void*   m_pool;
    };

    struct Pool
    {
        Item  m_items[N];
        Item* m_free;
        Pool* m_links[2];
        int   m_used;
    };

    void clear();

    void releasePool(Pool* pool)
    {
        ALLOCATOR allocatorType;
        hkMemoryAllocator& allocator(allocatorType.get(0));
        if (pool->m_links[0])
            pool->m_links[0]->m_links[1] = pool->m_links[1];
        else
            m_firstPool = pool->m_links[1];
        if (pool->m_links[1])
            pool->m_links[1]->m_links[0] = pool->m_links[0];
        allocator.blockFree(pool, sizeof(Pool));
    }

    Pool* m_firstPool;
};

}

typedef hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> EdgeData;

template <>
void hkGeometryProcessing::PoolAllocator<EdgeData, 32, hkContainerHeapAllocator>::clear()
{
    while (m_firstPool)
        releasePool(m_firstPool);
}
}   // namespace f4m_141966d30

// @f4 0x141966da0
namespace f4m_141966da0 {
struct Alloc_141966da0 {
    virtual void V0();
    virtual void V1();
    virtual void Free(void* p, uint32_t size);
};

extern void* DAT_14382a4d0;

struct Node_141966da0 {
    uint8_t unk00[0xC08];
    Node_141966da0* prev;
    Node_141966da0* next;
};

struct List_141966da0 {
    Node_141966da0* head;
};

void target_141966da0(List_141966da0* self) {
    while (self->head) {
        Node_141966da0* n = self->head;
        Node_141966da0* prev = n->prev;
        Node_141966da0* next = n->next;
        if (prev) {
            prev->next = next;
        } else {
            self->head = next;
        }
        if (n->next) {
            n->next->prev = n->prev;
        }
        ((Alloc_141966da0*)&DAT_14382a4d0)->Free(n, 0xC20);
    }
}
}   // namespace f4m_141966da0

// @f4 0x141966e10
namespace f4m_141966e10 {
struct Alloc_141966e10 {
    virtual void V0();
    virtual void V1();
    virtual void Free(void* p, uint32_t size);
};

extern void* DAT_14382a4d0;

struct Node_141966e10 {
    uint8_t unk00[0x1008];
    Node_141966e10* prev;
    Node_141966e10* next;
};

struct List_141966e10 {
    Node_141966e10* head;
};

void target_141966e10(List_141966e10* self) {
    while (self->head) {
        Node_141966e10* n = self->head;
        Node_141966e10* prev = n->prev;
        Node_141966e10* next = n->next;
        if (prev) {
            prev->next = next;
        } else {
            self->head = next;
        }
        if (n->next) {
            n->next->prev = n->prev;
        }
        ((Alloc_141966e10*)&DAT_14382a4d0)->Free(n, 0x1020);
    }
}
}   // namespace f4m_141966e10

// @f4 0x141966e80
namespace f4m_141966e80 {
struct __declspec(align(16)) MeshPoolBlock
{
    unsigned char elementStorage[0x608];
    MeshPoolBlock* previous;
    MeshPoolBlock* next;
};

struct MeshAllocator
{
    virtual void Destroy();
    virtual void* Allocate(int32_t bytes);
    virtual void Free(void* block, int32_t bytes);
};

extern MeshAllocator DAT_14382a4d0;

struct MeshBlockList
{
    MeshPoolBlock* head;

    void FUN_141966e80();
};

void MeshBlockList::FUN_141966e80()
{
    MeshAllocator* allocator = &DAT_14382a4d0;
    while (head)
    {
        MeshPoolBlock* block = head;
        MeshPoolBlock* previous = block->previous;
        MeshPoolBlock* next = block->next;
        if (previous)
            previous->next = next;
        else
            head = next;
        if (block->next)
            block->next->previous = block->previous;
        allocator->Free(block, sizeof(MeshPoolBlock));
    }
}
}   // namespace f4m_141966e80

// @f4 0x141966ef0
namespace f4m_141966ef0 {
struct Alloc_141966ef0 {
    virtual void V0();
    virtual void V1();
    virtual void Free(void* p, uint32_t size);
};

extern void* DAT_14382a4d0;

struct Node_141966ef0 {
    uint8_t unk00[0xE08];
    Node_141966ef0* prev;
    Node_141966ef0* next;
};

struct List_141966ef0 {
    Node_141966ef0* head;
};

void target_141966ef0(List_141966ef0* self) {
    while (self->head) {
        Node_141966ef0* n = self->head;
        Node_141966ef0* prev = n->prev;
        Node_141966ef0* next = n->next;
        if (prev) {
            prev->next = next;
        } else {
            self->head = next;
        }
        if (n->next) {
            n->next->prev = n->prev;
        }
        ((Alloc_141966ef0*)&DAT_14382a4d0)->Free(n, 0xE20);
    }
}
}   // namespace f4m_141966ef0
