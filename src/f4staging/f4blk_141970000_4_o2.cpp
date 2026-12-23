// src/f4staging/f4blk_141970000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <stdint.h>
#include <type_traits>
#include <new>

// @f4 0x141974700
namespace f4m_141974700 {
// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

namespace hkcdDynamicTree {

struct DynamicStoragePtr {};

// CodecRawUlong node: a leaf keeps its user data where an internal node keeps its second child.
struct Node {
    hkVector4f m_aabbMin;
    hkVector4f m_aabbMax;
    hkUlong m_parent;
    hkUlong m_firstChild;
    void* m_leafData;
};

template <typename Storage>
struct Tree {
    struct NodeContext {
        hkVector4f m_aabbMin;
        hkVector4f m_aabbMax;
        const Node* m_node;
        uint32_t m_index;
    };
};

}  // namespace hkcdDynamicTree

namespace hkgpMeshInternals {

struct SimpleCollector {
    hkArrayBase<void*> m_triangles;

    unsigned int processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf);
};

// src: PC_PDB_2019 0x141974700
unsigned int SimpleCollector::processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf)
{
    m_triangles._pushBack(DAT_14382a4d0, leaf.m_node->m_leafData);
    return 1;
}

}  // namespace hkgpMeshInternals
}   // namespace f4m_141974700

// @f4 0x141974760
namespace f4m_141974760 {
class hkVector4f { public: __m128 m_quad; };

unsigned int hkcdIntersectTriangleTriangle(const hkVector4f (&a)[3], const hkVector4f (&b)[3]);

struct Vertex { char pad[0x20]; hkVector4f pos; };
struct Triangle { char pad[0x10]; Vertex* v0; Vertex* v1; Vertex* v2; };
struct Node { char pad[0x30]; Triangle* tri; };

struct NodeContext { char aabb[0x20]; Node* m_node; unsigned long long m_index; };

namespace hkgpMeshInternals {
struct TriangleOverlap
{
    unsigned int m_found;
    unsigned int pad[3];
    hkVector4f m_vertices[3];
    unsigned int processLeaf(const NodeContext& leaf);
};

// src: PC_PDB_2019 0x141974760
unsigned int TriangleOverlap::processLeaf(const NodeContext& leaf)
{
    const Triangle* t = leaf.m_node->tri;
    hkVector4f v[3];
    v[0] = t->v0->pos;
    v[1] = t->v1->pos;
    v[2] = t->v2->pos;
    m_found |= hkcdIntersectTriangleTriangle(m_vertices, v);
    return m_found == 0;
}
}
}   // namespace f4m_141974760

// @f4 0x1419747c0
namespace f4m_1419747c0 {
extern uint8_t DAT_14382a4d0[];
void FUN_1414d7200(uint64_t, uint64_t, uint64_t);

uint32_t FUN_1419747c0(int64_t *argument1,int64_t argument2,int64_t argument3)



{

  uint64_t *destination1;

  

  argument1 = (int64_t *)*argument1;

  if (*(uint32_t *)(argument1 + 1) == (*(uint32_t *)((int64_t)argument1 + 0xc) & 0x3fffffff)) {

    FUN_1414d7200((uint64_t)(reinterpret_cast<uintptr_t>(DAT_14382a4d0)),(uint64_t)(argument1),(uint64_t)(0x10));

  }

  destination1 = (uint64_t *)((int64_t)(int)argument1[1] * 0x10 + *argument1);

  *(int *)(argument1 + 1) = (int)argument1[1] + 1;

  *destination1 = *(uint64_t *)(*(int64_t *)(argument2 + 0x20) + 0x30);

  destination1[1] = *(uint64_t *)(*(int64_t *)(argument3 + 0x20) + 0x30);

  return static_cast<uint32_t>(1);

}
}   // namespace f4m_1419747c0

// @f4 0x141974840
namespace f4m_141974840 {
struct Heap;
struct EntryArray;
extern Heap DAT_14382a4d0;
void FUN_1414d7200(Heap* heap, EntryArray* array, int32_t elementSize);

struct Entry
{
    std::aligned_storage<16, 8>::type data;
};

struct EntryArray
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;

    Entry* FUN_141974840();
};

Entry* EntryArray::FUN_141974840()
{
    if (count == (capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, this, sizeof(Entry));

    Entry* entry = &entries[count];
    ++count;
    return entry;
}
}   // namespace f4m_141974840

// @f4 0x141974890
namespace f4m_141974890 {
// FUN_141974890: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_141974890(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141974890(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141974890(const uint64_t& t);
}   // namespace f4m_141974890

// @f4 0x1419748f0
namespace f4m_1419748f0 {
// FUN_1419748f0: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_1419748f0(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_1419748f0(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_1419748f0(const uint64_t& t);
}   // namespace f4m_1419748f0

// @f4 0x141974950
namespace f4m_141974950 {
// FUN_141974950: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_141974950(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141974950(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141974950(const uint64_t& t);
}   // namespace f4m_141974950

// @f4 0x1419749b0
namespace f4m_1419749b0 {
// FUN_1419749b0: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_1419749b0(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_1419749b0(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_1419749b0(const uint64_t& t);
}   // namespace f4m_1419749b0

// @f4 0x141974a10
namespace f4m_141974a10 {
struct Elem_141974a10
{
    uint64_t q[2];
};

inline void* operator new(size_t, void* p) throw() { return p; }

extern char DAT_14382a4d0;
void FUN_1414d7200(void* allocator, void* array, int elemSize);

struct hkArray_141974a10
{
    Elem_141974a10* data;           // 0x00
    int size;                       // 0x08
    int capacityAndFlags;           // 0x0C

    void FUN_141974a10(const Elem_141974a10* value);
};

void hkArray_141974a10::FUN_141974a10(const Elem_141974a10* value)
{
    if (size == (capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, this, 0x10);
    new (&data[size]) Elem_141974a10(*value);
    ++size;
}
}   // namespace f4m_141974a10

// @f4 0x141974a70
namespace f4m_141974a70 {
struct PairEntry
{
    void* object;
    void* associatedObject;
};

struct EntryArray
{
    PairEntry* entries;
    int32_t size;
    uint32_t capacityAndFlags;
};

struct HeapAllocator;
extern HeapAllocator DAT_14382a4d0;

void FUN_1414d7200(HeapAllocator* allocator, EntryArray* array, uint32_t elementSize);

void FUN_141974a70(EntryArray* array, const PairEntry& entry)
{
    if (array->size == static_cast<int32_t>(array->capacityAndFlags & 0x3fffffffu))
        FUN_1414d7200(&DAT_14382a4d0, array, sizeof(PairEntry));
    new (array->entries + array->size) PairEntry(entry);
    ++array->size;
}
}   // namespace f4m_141974a70

// @f4 0x141974ad0
namespace f4m_141974ad0 {
namespace hkgpMeshInternals {

__declspec(align(16)) struct Segment
{
    unsigned char m_vertices[32];
    unsigned char m_normals[32];
    unsigned char m_offsets[32];
    unsigned char m_offsetsValues[32];
    bool m_valid[2];
    bool m_planar;
    int m_depth;
};

}

class hkMemoryAllocator { };

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

extern "C" { extern hkMemoryAllocator DAT_14382a4d0; }

struct hkArrayBaseSeg
{
    hkgpMeshInternals::Segment* m_data;
    int m_size;
    int m_capacity;
};

// src: PC_PDB_2019 0x141974ad0
void hkArrayPushBack(hkArrayBaseSeg* arr, hkgpMeshInternals::Segment const& e)
{
    int capacity = arr->m_capacity & 0x3fffffff;
    if (arr->m_size == capacity)
    {
        hkArrayUtil::_reserveMore(DAT_14382a4d0, arr, 144);
    }

    hkgpMeshInternals::Segment* dest = arr->m_data + arr->m_size;
    if (dest)
    {
        *dest = e;
    }
    arr->m_size++;
}
}   // namespace f4m_141974ad0

// @f4 0x141974c90
namespace f4m_141974c90 {
// Frees one element of a block-pooled list: unlinks the element from the owner's list of live elements, then drops
// its block's use count; an unused 0x1020-byte block is unlinked from the owner's block list and returned to the
// Havok container heap. Name unknown.
struct FUN_141974c90_Block
{
    char cStorage[0x1008];                // 000
    FUN_141974c90_Block* pPrev;          // 1008
    FUN_141974c90_Block* pNext;          // 1010
    int iUseCount;                       // 1018
    int iPad101C;                        // 101C
};

struct FUN_141974c90_Element
{
    FUN_141974c90_Element* pNext;        // 00
    FUN_141974c90_Element* pPrev;        // 08
    char cData[0x60];                    // 10
    FUN_141974c90_Block* pBlock;         // 70
};

struct FUN_141974c90_Owner
{
    FUN_141974c90_Block* pBlocks;        // 00
    FUN_141974c90_Element* pElements;    // 08
    int iElementCount;                   // 10

    void FUN_141974c90(FUN_141974c90_Element* apElement);
};

void FUN_141974c90_Owner::FUN_141974c90(FUN_141974c90_Element* apElement)
{
    FUN_141974c90_Element* pNext = apElement->pNext;
    FUN_141974c90_Element* pPrev = apElement->pPrev;
    if (pNext)
    {
        pNext->pPrev = pPrev;
    }
    if (pPrev)
    {
        pPrev->pNext = pNext;
    }
    else
    {
        pElements = pNext;
    }
    --iElementCount;

    FUN_141974c90_Block* pBlock = apElement->pBlock;
    if (--pBlock->iUseCount == 0)
    {
        if (pBlock->pPrev)
        {
            pBlock->pPrev->pNext = pBlock->pNext;
        }
        else
        {
            pBlocks = pBlock->pNext;
        }
        if (pBlock->pNext)
        {
            pBlock->pNext->pPrev = pBlock->pPrev;
        }
        hkContainerHeapAllocator().get(pBlock).blockFree(pBlock, sizeof(FUN_141974c90_Block));
    }
}
}   // namespace f4m_141974c90

// @f4 0x141974d10
namespace f4m_141974d10 {
// Frees one element of a block-pooled list: unlinks the element from the owner's list of live elements, then drops
// its block's use count; an unused 0x620-byte block is unlinked from the owner's block list and returned to the
// Havok container heap. Name unknown.
struct FUN_141974d10_Block
{
    char cStorage[0x608];                // 000
    FUN_141974d10_Block* pPrev;          // 608
    FUN_141974d10_Block* pNext;          // 610
    int iUseCount;                       // 618
    int iPad61C;                         // 61C
};

struct FUN_141974d10_Element
{
    FUN_141974d10_Element* pNext;        // 00
    FUN_141974d10_Element* pPrev;        // 08
    char cData[0x10];                    // 10
    FUN_141974d10_Block* pBlock;         // 20
};

struct FUN_141974d10_Owner
{
    FUN_141974d10_Block* pBlocks;        // 00
    FUN_141974d10_Element* pElements;    // 08
    int iElementCount;                   // 10

    void FUN_141974d10(FUN_141974d10_Element* apElement);
};

void FUN_141974d10_Owner::FUN_141974d10(FUN_141974d10_Element* apElement)
{
    FUN_141974d10_Element* pNext = apElement->pNext;
    FUN_141974d10_Element* pPrev = apElement->pPrev;
    if (pNext)
    {
        pNext->pPrev = pPrev;
    }
    if (pPrev)
    {
        pPrev->pNext = pNext;
    }
    else
    {
        pElements = pNext;
    }
    --iElementCount;

    FUN_141974d10_Block* pBlock = apElement->pBlock;
    if (--pBlock->iUseCount == 0)
    {
        if (pBlock->pPrev)
        {
            pBlock->pPrev->pNext = pBlock->pNext;
        }
        else
        {
            pBlocks = pBlock->pNext;
        }
        if (pBlock->pNext)
        {
            pBlock->pNext->pPrev = pBlock->pPrev;
        }
        hkContainerHeapAllocator().get(pBlock).blockFree(pBlock, sizeof(FUN_141974d10_Block));
    }
}
}   // namespace f4m_141974d10

// @f4 0x141974d90
namespace f4m_141974d90 {
struct Group {
    uint8_t body[0xe08];
    Group* prev;
    Group* next;
    int32_t count;
};

struct Node {
    Node* prev;
    Node* next;
    uint8_t body[0x50];
    Group* group;
};

struct Allocator {
    void** vtable;
};

struct List {
    Group* head;
    Node* tail;
    int32_t count;
    void Remove(Node* n);
};

extern Allocator DAT_14382a4d0;

typedef void (*FreeFn)(Allocator*, Group*, uint32_t);

void List::Remove(Node* n)
{
    Node* p = n->prev;
    Node* nx = n->next;
    if (p) {
        p->next = nx;
    }
    if (nx) {
        nx->prev = p;
    } else {
        tail = p;
    }
    --count;
    Group* g = n->group;
    if (--g->count == 0) {
        Group* gp = g->prev;
        Group* gn = g->next;
        if (gp) {
            gp->next = gn;
        } else {
            head = gn;
        }
        if (g->next) {
            g->next->prev = g->prev;
        }
        ((FreeFn)DAT_14382a4d0.vtable[2])(&DAT_14382a4d0, g, 0xe20);
    }
}
}   // namespace f4m_141974d90

// @f4 0x141974e10
namespace f4m_141974e10 {
// The registry node owning a pool entry: doubly linked and reference counted.  src: reasoned name
struct PoolOwner {
    uint8_t pad000[0x608];
    PoolOwner* prev;    // 0x608
    PoolOwner* next;    // 0x610
    uint32_t refCount;  // 0x618
};

// A pool entry: the data block, the size/flags word, and the owning registry node.
// The size/flags word and the registry pointer are shared with the pool's readers.
// src: reasoned name
struct PoolEntry {
    void* data;                     // 0x00
    uint32_t field08;               // 0x08
    volatile int32_t sizeFlags;     // 0x0c
    uint8_t pad010[0x10];
    PoolOwner* volatile owner;      // 0x20
};

// The block allocator's virtual table.  src: reasoned name
struct AllocatorVTable {
    void* pad000[0x10 / 8];
    void (*releaseNode)(void* allocator, void* node, uint32_t size);  // 0x10
    void* pad018;
    void (*releaseBlock)(void* allocator, void* block, uint32_t size);  // 0x20
};

struct Allocator {
    AllocatorVTable* vtable;  // 0x00
};
extern "C" Allocator DAT_14382a4d0;

// Releases the entry's data block and unlinks and frees the owning registry node when
// this was its last entry.  src: reasoned name
void FUN_141974e10(PoolOwner** head, PoolEntry* entry)
{
    if (entry == NULL)
        return;

    int32_t sizeFlags = entry->sizeFlags;
    entry->field08 = 0;
    if (sizeFlags >= 0)
        DAT_14382a4d0.vtable->releaseBlock(&DAT_14382a4d0, entry->data,
                                           (uint32_t)(sizeFlags & 0x3fffffff) * 8);

    entry->data = NULL;
    entry->sizeFlags = 0x80000000;

    PoolOwner* owner = entry->owner;
    if (--owner->refCount == 0) {
        if (owner->prev != NULL)
            owner->prev->next = owner->next;
        else
            *head = owner->next;
        if (owner->next != NULL)
            owner->next->prev = owner->prev;
        DAT_14382a4d0.vtable->releaseNode(&DAT_14382a4d0, owner, 0x620);
    }
}
}   // namespace f4m_141974e10
