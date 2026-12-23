// src/f4staging/f4blk_141970000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141975270
namespace f4m_141975270 {
// src: PC_PDB_2019 0x141975270
// Havok/Common/Internal/GeometryProcessing/Mesh/hkgpMesh.cpp

struct EdgeDataBox {
    void* m_vertices[2];
    unsigned long long m_hash;
    void* m_data;
    bool operator==(EdgeDataBox const& o) const {
        return m_vertices[0] == o.m_vertices[0] && m_vertices[1] == o.m_vertices[1];
    }
};

struct Table {
    hkArray< hkArray<EdgeDataBox, hkContainerHeapAllocator>, hkContainerHeapAllocator > m_buckets;
    int m_numItems;
};

void FUN_141975270(Table* t, EdgeDataBox const& value) {
    unsigned long long hash = value.m_hash;
    --t->m_numItems;
    int idx = (unsigned int)hash % t->m_buckets.getSize();
    hkArray<EdgeDataBox, hkContainerHeapAllocator>& bucket = t->m_buckets[idx];
    if (bucket.indexOf(value) >= 0)
        bucket.removeAt(bucket.indexOf(value));
}
}   // namespace f4m_141975270

// @f4 0x1419755a0
namespace f4m_1419755a0 {
// The global allocator used by the array.  src: reasoned name
extern "C" char DAT_14382a4d0[];

// Resizes the array from the source array.  src: traced callee
extern "C" void FUN_1414d7140(void* out, void* allocator, void* array,
                              int32_t count, int32_t elementSize);

// The source array: the capacity word with its high flag bits at 0x0c.
// src: reasoned name
struct CountArray {
    uint8_t pad00[0x0c];
    uint32_t capacity;  // 0x0c
};

// Grows the destination to the requested size, doubling the source capacity
// when that is larger.  src: reasoned name
void* FUN_1419755a0(CountArray* source, void* out, int32_t requested)
{
    int32_t capacity = (int32_t)(source->capacity & 0x3fffffff);
    if (capacity < requested) {
        int32_t doubled = capacity + capacity;
        if (requested < doubled)
            requested = doubled;

        FUN_1414d7140(out, DAT_14382a4d0, source, requested, 0x10);
    } else {
        *(int32_t*)out = 0;
    }

    return out;
}
}   // namespace f4m_1419755a0

// @f4 0x141975600
namespace f4m_141975600 {
uint64_t FUN_1414d7140(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_14382a4d0[];

uint64_t FUN_141975600(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    if (!(static_cast<int32_t>((value1 & 0x3fffffff)) >= static_cast<int32_t>(static_cast<uint32_t>(arg3)))) {
        FUN_1414d7140(arg2, reinterpret_cast<uintptr_t>(DAT_14382a4d0), arg1, (static_cast<int32_t>(static_cast<uint32_t>(arg3)) < static_cast<int32_t>(((value1 & 0x3fffffff) + (value1 & 0x3fffffff)))) ? ((value1 & 0x3fffffff) + (value1 & 0x3fffffff)) : static_cast<uint32_t>(arg3), 16);
        return arg2;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    return arg2;
}
}   // namespace f4m_141975600

// @f4 0x141975660
namespace f4m_141975660 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult FUN_1414d7140(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void FUN_1414d7200(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// class key unknown (no RTTI)
class hkgpMeshBase {
public:
    // class key unknown (no RTTI)
    struct Edge {
        uint8_t data[0x10];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator Havok containers use)
extern hkMemoryAllocator DAT_14382a4d0;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
    hkResult reserveExactly(int n);
    void setSize(int n);
};

// Grows the block to room for at least n items (doubling).  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>::reserve(int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n < doubled ? doubled : n;
        return hkArrayUtil::FUN_1414d7140(hkContainerHeapAllocator::get(), this, newCapacity, sizeof(hkgpMeshBase::Edge));
    }
    return HK_SUCCESS;
}
}   // namespace f4m_141975660

// @f4 0x1419756d0
namespace f4m_1419756d0 {
uint64_t FUN_1414d7140(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_14382a4d0[];

uint64_t FUN_1419756d0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    if (!(static_cast<int32_t>((value1 & 0x3fffffff)) >= static_cast<int32_t>(static_cast<uint32_t>(arg3)))) {
        FUN_1414d7140(arg2, reinterpret_cast<uintptr_t>(DAT_14382a4d0), arg1, static_cast<uint32_t>(arg3), 8);
        return arg2;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    return arg2;
}
}   // namespace f4m_1419756d0

// @f4 0x141975720
namespace f4m_141975720 {
struct MeshPool
{
    char m_items[0xc08];
    MeshPool* m_links[2];
};

struct MeshAllocatorVtable
{
    void* m_unused0;
    void* m_unused1;
    void (*m_blockFree)(void* allocator, void* block, unsigned int size);
};

struct AllocatorObject
{
    MeshAllocatorVtable* m_vtable;
};

extern AllocatorObject DAT_14382a4d0;

struct MeshList
{
    MeshPool* m_firstPool;
    void* m_used;
    unsigned int m_numUsed;

    void FUN_141975720();  // hkgpAbstractMeshDefinitions::List<...>::reset()  // src: PDB 1.10.155
};

void MeshList::FUN_141975720()
{
    if (m_firstPool)
    {
        while (m_firstPool)
        {
            MeshPool* pool = m_firstPool;
            MeshPool* previous = pool->m_links[0];
            MeshPool* next = pool->m_links[1];
            if (previous != nullptr)
                previous->m_links[1] = next;
            else
                m_firstPool = next;
            if (pool->m_links[1] != nullptr)
                pool->m_links[1]->m_links[0] = pool->m_links[0];
            DAT_14382a4d0.m_vtable->m_blockFree(&DAT_14382a4d0, pool, 0xc20);
        }
    }
    m_used = nullptr;
    m_numUsed = 0;
}
}   // namespace f4m_141975720

// @f4 0x1419757b0
namespace f4m_1419757b0 {
struct Node_1419757b0 {
    char pad[0x1008];
    Node_1419757b0* prev;           // 0x1008
    Node_1419757b0* next;           // 0x1010
};

struct Allocator_1419757b0 {
    virtual void d0();
    virtual void d1();
    virtual void Free(void* block, size_t size);
};

extern Allocator_1419757b0 DAT_14382a4d0;

struct List_1419757b0 {
    Node_1419757b0* head;           // 0x00
    void* tail;                     // 0x08
    uint32_t count;                 // 0x10

    void FUN_1419757b0();
};

void List_1419757b0::FUN_1419757b0()
{
    while (head) {
        Node_1419757b0* node = head;
        if (node->prev)
            node->prev->next = node->next;
        else
            head = node->next;
        if (node->next)
            node->next->prev = node->prev;
        Allocator_1419757b0& allocator = DAT_14382a4d0;
        allocator.Free(node, 0x1020);
    }
    tail = 0;
    count = 0;
}
}   // namespace f4m_1419757b0

// @f4 0x141975840
namespace f4m_141975840 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int32_t size);
    virtual void blockFree(void* block, int32_t size);
};

extern uint8_t DAT_14382a4d0[];

__forceinline hkMemoryAllocator* GetAllocator() {
    return reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
}

struct PoolBlock {
    uint8_t unk00[0x608];
    PoolBlock* prev;
    PoolBlock* next;
    uint8_t unk618[8];
};

struct BlockPool {
    void FUN_141975840();

    PoolBlock* head;
    uint64_t used;
    uint32_t count;
};

// Unlinks and frees every block.
void BlockPool::FUN_141975840() {
    while (head) {
        PoolBlock* block = head;
        if (block->prev) {
            block->prev->next = block->next;
        } else {
            head = block->next;
        }
        if (block->next) {
            block->next->prev = block->prev;
        }
        GetAllocator()->blockFree(block, sizeof(PoolBlock));
    }
    used = 0;
    count = 0;
}
}   // namespace f4m_141975840

// @f4 0x1419758d0
namespace f4m_1419758d0 {
// hkGeometryProcessing::PoolAllocator<T,N,A>::Pool: a 0xe20-byte chunk whose
// link pair sits at the tail of the chunk (previous, next). // src: PDB 1.10.155
struct MeshPool
{
    char m_items[0xe08];
    MeshPool* m_links[2];
};

struct MeshAllocatorVtable
{
    void* m_unused0;
    void* m_unused1;
    void (*m_blockFree)(void* allocator, void* block, unsigned int size);
};

struct AllocatorObject
{
    MeshAllocatorVtable* m_vtable;
};

extern AllocatorObject DAT_14382a4d0; // hkContainerHeapAllocator::s_alloc // src: PDB 1.10.155

// hkgpAbstractMeshDefinitions::List<...>: allocator state, current item and
// count of items in use. // src: PDB 1.10.155
struct MeshList
{
    MeshPool* m_firstPool;
    void* m_used;
    unsigned int m_numUsed;

    void FUN_1419758d0();  // hkgpAbstractMeshDefinitions::List<...>::reset()  // src: PDB 1.10.155
};

void MeshList::FUN_1419758d0()
{
    if (m_firstPool)
    {
        while (m_firstPool)
        {
            MeshPool* pool = m_firstPool;
            MeshPool* previous = pool->m_links[0];
            MeshPool* next = pool->m_links[1];
            if (previous != nullptr)
                previous->m_links[1] = next;
            else
                m_firstPool = next;
            if (pool->m_links[1] != nullptr)
                pool->m_links[1]->m_links[0] = pool->m_links[0];
            DAT_14382a4d0.m_vtable->m_blockFree(&DAT_14382a4d0, pool, 0xe20);
        }
    }
    m_used = nullptr;
    m_numUsed = 0;
}
}   // namespace f4m_1419758d0

// @f4 0x141975a10
namespace f4m_141975a10 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    unsigned char m28; // +0x28
};

void FUN_141975720(void*);
void FUN_141975840(void*);

void FUN_141975a10(Object* apArg1)
{
    FUN_141975840(&apArg1->m10);
    FUN_141975720(&apArg1->m28);
}
}   // namespace f4m_141975a10

// @f4 0x141975a30
namespace f4m_141975a30 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    unsigned char m28; // +0x28
};

void FUN_1419757b0(void*);
void FUN_1419758d0(void*);

void FUN_141975a30(Object* apArg1)
{
    FUN_1419758d0(&apArg1->m10);
    FUN_1419757b0(&apArg1->m28);
}
}   // namespace f4m_141975a30

// @f4 0x141975e40
namespace f4m_141975e40 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void FUN_141975e50(void*);

void FUN_141975e40(Object* apArg1)
{
    FUN_141975e50(apArg1->m40);
}
}   // namespace f4m_141975e40
