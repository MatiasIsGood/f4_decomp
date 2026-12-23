// src/f4staging/f4blk_141960000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <new>
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141965010
namespace f4m_141965010 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_141965010(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141965010

// @f4 0x141965060
namespace f4m_141965060 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_141965060(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141965060

// @f4 0x1419650b0
namespace f4m_1419650b0 {
// Storage of a dynamic array as this function sees it: the element block pointer, the element count and the
// allocated capacity, whose top two bits hold flags.
struct BSTArrayStorage {
    void* items;
    uint32_t count;
    uint32_t capacity;
};

void FUN_1414d7140(uint32_t* result, void* allocator, BSTArrayStorage* storage, int32_t newCapacity,
                   int32_t alignment);

// Makes room for at least `count` elements, growing to at least twice the current capacity.
uint32_t* FUN_1419650b0(BSTArrayStorage* storage, uint32_t* result, void* allocator, int32_t count) {
    int32_t capacity = storage->capacity & 0x3fffffff;
    if (capacity < count) {
        capacity = capacity + capacity;
        if (count < capacity) {
            count = capacity;
        }
        FUN_1414d7140(result, allocator, storage, count, 16);
        return result;
    }
    *result = 0;
    return result;
}
}   // namespace f4m_1419650b0

// @f4 0x141965100
namespace f4m_141965100 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_141965100(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141965100

// @f4 0x141965150
namespace f4m_141965150 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* FUN_141965150(hkArray8* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        FUN_1414d7140(res, alloc, self, numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141965150

// @f4 0x1419651a0
namespace f4m_1419651a0 {
class hkMemoryAllocator;

struct hkResult {
    int value;
};

struct HavokPointerArray {
    void** data;
    int size;
    int capacityAndFlags;
};

hkResult* FUN_1414d7140(hkResult* result, hkMemoryAllocator* allocator, HavokPointerArray* array,
                      int capacity, int elementSize);

// src: reasoned name from growing the Havok array and setting its logical size.
void ResizeHavokPointerArray(HavokPointerArray* array, hkMemoryAllocator* allocator, int size)
{
    const int capacityMask = 0x3fffffff;
    const int capacity = array->capacityAndFlags & capacityMask;
    if (capacity < size) {
        const int doubledCapacity = capacity * 2;
        const int newCapacity = size < doubledCapacity ? doubledCapacity : size;
        hkResult result;
        FUN_1414d7140(&result, allocator, array, newCapacity, sizeof(*array->data));
    }
    array->size = size;
}
}   // namespace f4m_1419651a0

// @f4 0x141965200
namespace f4m_141965200 {
struct ArrayAllocator;

struct PointerArray
{
    void** entries;
    int32_t size;
    int32_t capacityAndFlags;
};

struct ReserveResult
{
    int32_t code;
};

void FUN_1414d7140(ReserveResult* result, ArrayAllocator* allocator, PointerArray* array,
                   int32_t capacity, int32_t elementSize);

void FUN_141965200(PointerArray* array, ArrayAllocator* allocator, int32_t size, void* const& fill)
{
    const int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        const int32_t doubled = capacity * 2;
        const int32_t requested = size < doubled ? doubled : size;
        ReserveResult result;
        FUN_1414d7140(&result, allocator, array, requested, sizeof(*array->entries));
    }

    const int32_t appendedCount = size - array->size;
    void** appended = array->entries + array->size;
    for (int64_t index = 0; index < appendedCount; ++index)
        appended[index] = fill;
    array->size = size;
}
}   // namespace f4m_141965200

// @f4 0x141965290
namespace f4m_141965290 {
class hkMemoryAllocator;

struct hkResult141965290 {
    int value;
};

struct HavokPointerArray141965290 {
    void** data;
    int size;
    int capacityAndFlags;
};

hkResult141965290* FUN_1414d7140(hkResult141965290* result, hkMemoryAllocator* allocator, HavokPointerArray141965290* array,
                      int capacity, int elementSize);

// src: reasoned name from growing the Havok array and setting its logical size.
void ResizeHavokPointerArray_141965290(HavokPointerArray141965290* array, hkMemoryAllocator* allocator, int size)
{
    const int capacityMask = 0x3fffffff;
    const int capacity = array->capacityAndFlags & capacityMask;
    if (capacity < size) {
        const int doubledCapacity = capacity * 2;
        const int newCapacity = size < doubledCapacity ? doubledCapacity : size;
        hkResult141965290 result;
        FUN_1414d7140(&result, allocator, array, newCapacity, sizeof(*array->data));
    }
    array->size = size;
}
}   // namespace f4m_141965290

// @f4 0x1419652f0
namespace f4m_1419652f0 {
// src: PC_PDB_2019 0x1417607b0 (twin 0x1419652f0)

extern "C" void* DAT_14382a4d0;

struct hkMemoryAllocator_1419652f0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct CellData_1419652f0 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    CellData_1419652f0() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}
    ~CellData_1419652f0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419652f0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 16);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkResult_1419652f0 {
    int m_enum;
};

extern "C" void FUN_1414d7140(hkResult_1419652f0* out, hkMemoryAllocator_1419652f0& alloc, void* arr, int reqCap, int elemSize);

struct hkArrayBase_1419652f0 {
    CellData_1419652f0* m_data;
    int m_size;
    int m_capacityAndFlags;

    void FUN_1419652f0(hkMemoryAllocator_1419652f0& alloc, int n) {
        int cap = m_capacityAndFlags & 0x3FFFFFFF;
        if (cap < n) {
            int cap2 = cap * 2;
            hkResult_1419652f0 res;
            FUN_1414d7140(&res, alloc, this, (n < cap2) ? cap2 : n, sizeof(CellData_1419652f0));
        }
        int numDestruct = m_size - n;
        CellData_1419652f0* p = m_data + n;
        for (int i = numDestruct - 1; i >= 0; --i) {
            p[i].~CellData_1419652f0();
        }
        int numConstruct = n - m_size;
        CellData_1419652f0* q = m_data + m_size;
        for (int i = 0; i < numConstruct; ++i) {
            ::new (static_cast<void*>(q + i)) CellData_1419652f0();
        }
        m_size = n;
    }
};

void call_1419652f0(hkArrayBase_1419652f0* a, hkMemoryAllocator_1419652f0& alloc, int n) {
    a->FUN_1419652f0(alloc, n);
}
}   // namespace f4m_1419652f0

// @f4 0x1419653f0
namespace f4m_1419653f0 {
// src: PC_PDB_2019 0x1417607b0 (twin 0x1419653f0)

extern "C" void* DAT_14382a4d0;

struct hkMemoryAllocator_1419653f0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct CellData_1419653f0 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    CellData_1419653f0() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}
    ~CellData_1419653f0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419653f0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 32);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkResult_1419653f0 {
    int m_enum;
};

extern "C" void FUN_1414d7140(hkResult_1419653f0* out, hkMemoryAllocator_1419653f0& alloc, void* arr, int reqCap, int elemSize);

struct hkArrayBase_1419653f0 {
    CellData_1419653f0* m_data;
    int m_size;
    int m_capacityAndFlags;

    void FUN_1419653f0(hkMemoryAllocator_1419653f0& alloc, int n) {
        int cap = m_capacityAndFlags & 0x3FFFFFFF;
        if (cap < n) {
            int cap2 = cap * 2;
            hkResult_1419653f0 res;
            FUN_1414d7140(&res, alloc, this, (n < cap2) ? cap2 : n, sizeof(CellData_1419653f0));
        }
        int numDestruct = m_size - n;
        CellData_1419653f0* p = m_data + n;
        for (int i = numDestruct - 1; i >= 0; --i) {
            p[i].~CellData_1419653f0();
        }
        int numConstruct = n - m_size;
        CellData_1419653f0* q = m_data + m_size;
        for (int i = 0; i < numConstruct; ++i) {
            ::new (static_cast<void*>(q + i)) CellData_1419653f0();
        }
        m_size = n;
    }
};

void call_1419653f0(hkArrayBase_1419653f0* a, hkMemoryAllocator_1419653f0& alloc, int n) {
    a->FUN_1419653f0(alloc, n);
}
}   // namespace f4m_1419653f0

// @f4 0x1419654f0
namespace f4m_1419654f0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x1419654f0
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkgpMesh
{
public:
    // A 40-byte edge record.
    struct SingleEdge
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
    };
};

template void hkArrayBase<hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator> >::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_1419654f0

// @f4 0x1419655f0
namespace f4m_1419655f0 {
// src: PC_PDB_2019 0x1417607b0 (twin 0x1419655f0)

extern "C" void* DAT_14382a4d0;

struct hkMemoryAllocator_1419655f0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct CellData_1419655f0 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    CellData_1419655f0() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}
    ~CellData_1419655f0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419655f0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 16);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkResult_1419655f0 {
    int m_enum;
};

extern "C" void FUN_1414d7140(hkResult_1419655f0* out, hkMemoryAllocator_1419655f0& alloc, void* arr, int reqCap, int elemSize);

struct hkArrayBase_1419655f0 {
    CellData_1419655f0* m_data;
    int m_size;
    int m_capacityAndFlags;

    void FUN_1419655f0(hkMemoryAllocator_1419655f0& alloc, int n) {
        int cap = m_capacityAndFlags & 0x3FFFFFFF;
        if (cap < n) {
            int cap2 = cap * 2;
            hkResult_1419655f0 res;
            FUN_1414d7140(&res, alloc, this, (n < cap2) ? cap2 : n, sizeof(CellData_1419655f0));
        }
        int numDestruct = m_size - n;
        CellData_1419655f0* p = m_data + n;
        for (int i = numDestruct - 1; i >= 0; --i) {
            p[i].~CellData_1419655f0();
        }
        int numConstruct = n - m_size;
        CellData_1419655f0* q = m_data + m_size;
        for (int i = 0; i < numConstruct; ++i) {
            ::new (static_cast<void*>(q + i)) CellData_1419655f0();
        }
        m_size = n;
    }
};

void call_1419655f0(hkArrayBase_1419655f0* a, hkMemoryAllocator_1419655f0& alloc, int n) {
    a->FUN_1419655f0(alloc, n);
}
}   // namespace f4m_1419655f0

// @f4 0x1419656f0
namespace f4m_1419656f0 {
struct __declspec(align(16)) Temp {
    uint32_t v[4];
};

extern Temp DAT_143828620;

struct Sink {
    virtual void a0();
    virtual void a1();
    virtual void Put(const Temp *t, void *p);
};

void FUN_1419656f0(void *, void *, Sink *first, Sink *second,
                   int *flagA, void *pA, int *flagB, void *pB)
{
    Temp t = DAT_143828620;
    *flagA = 1;
    *flagB = 1;
    first->Put(&t, pA);
    second->Put(&t, pB);
}
}   // namespace f4m_1419656f0

// @f4 0x141965750
namespace f4m_141965750 {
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
MeshTriangleBlock *FUN_141966000(MeshTrianglePool *pool);

// src: the triangulator takes a triangle slot from the free list and links it
// into the active list.
MeshTriangleSlot *AcquireMeshTriangle(MeshTrianglePool *pool) {
  MeshTriangleBlock *block = pool->firstBlock;
  if (!block || !block->freeList)
    block = FUN_141966000(pool);
  if (block) {
    MeshTriangleSlot *slot = block->freeList;
    block->freeList = slot->next;
    slot->block = block;
    ++block->used;
    slot->previous = 0;
    slot->next = pool->first;
    if (pool->first)
      pool->first->previous = slot;
    ++pool->count;
    pool->first = slot;
    return slot;
  }
  return 0;
}
}   // namespace f4m_141965750

// @f4 0x1419657d0
namespace f4m_1419657d0 {
struct NodeColor
{
    float r;
    float g;
    float b;
    float a;

    NodeColor& operator=(const NodeColor& other)
    {
        _mm_storeu_ps(&r, _mm_load_ps(&other.r));
        return *this;
    }
};

struct NodePayload
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    NodeColor color;
    float unk40;
    float unk44;
    float unk48;
    void* unk50;
    void* unk58;
};

struct PoolBlock;

struct PoolNode
{
    PoolNode* next;
    PoolNode* prev;
    NodePayload payload;
    PoolBlock* block;
};

struct PoolBlock
{
    uint8_t storage[0x1000];
    PoolNode* freeList;
    uint8_t unk1008[0x10];
    uint32_t usedCount;
};

struct PooledList
{
    PoolBlock* block;
    PoolNode* head;
    uint32_t count;

    PoolBlock* FUN_1419660a0();
    PoolNode* FUN_1419657d0(const PoolNode& source);
};

PoolNode* PooledList::FUN_1419657d0(const PoolNode& source)
{
    PoolBlock* current = block;
    if (!current || !current->freeList)
        current = FUN_1419660a0();
    if (current)
    {
        PoolNode* node = current->freeList;
        current->freeList = node->next;
        node->block = current;
        ++current->usedCount;
        node->payload = source.payload;
        node->prev = 0;
        node->next = head;
        if (head)
            head->prev = node;
        ++count;
        head = node;
        return node;
    }
    return 0;
}
}   // namespace f4m_1419657d0

// @f4 0x1419658c0
namespace f4m_1419658c0 {
// src: PC_PDB_2019 0x1419658c0
// Take a node off the allocator's free list (or ask the allocator for a new
// pool), splice it in at the tail of the list and return it.

namespace hkgpMeshBase
{
    struct Triangle
    {
        Triangle* m_pPrev;          // +0x00, also the free-list link
        Triangle* m_pNext;          // +0x08
        uint8_t   m_pad10[0x60];    // +0x10
        void*     m_pPool;          // +0x70
    };
}

struct hkContainerHeapAllocator
{
};

struct MeshList;

namespace hkGeometryProcessing
{
    template <class T, int N, class TAllocator>
    struct PoolAllocator
    {
        struct Pool
        {
            uint8_t m_pad0000[0x1000];  // +0x0000
            T*      m_pFreeList;        // +0x1000
            uint8_t m_pad1008[0x10];    // +0x1008
            int     m_nUsed;            // +0x1018
        };

        Pool* m_pPool;                  // +0x0000

    private:
        Pool* allocateNewPool();

        friend struct MeshList;
    };
}

typedef hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Triangle, 32, hkContainerHeapAllocator> TrianglePoolAllocator;

struct MeshList : TrianglePoolAllocator
{
    hkgpMeshBase::Triangle* m_pTail;    // +0x08
    int                     m_nCount;   // +0x10

    hkgpMeshBase::Triangle* FUN_1419658c0();
};

hkgpMeshBase::Triangle* MeshList::FUN_1419658c0()
{
    typedef TrianglePoolAllocator::Pool Pool;

    Pool* pool = this->m_pPool;
    if (pool == 0 || pool->m_pFreeList == 0)
        pool = this->allocateNewPool();

    if (pool != 0)
    {
        hkgpMeshBase::Triangle* item = pool->m_pFreeList;
        pool->m_pFreeList = item->m_pPrev;
        item->m_pPool = pool;
        ++pool->m_nUsed;
        item->m_pNext = 0;
        item->m_pPrev = this->m_pTail;
        if (this->m_pTail != 0)
            this->m_pTail->m_pNext = item;
        ++this->m_nCount;
        this->m_pTail = item;
        return item;
    }
    return 0;
}
}   // namespace f4m_1419658c0

// @f4 0x141965940
namespace f4m_141965940 {
struct NodeBlock;
struct PooledNode
{
    PooledNode* next;
    PooledNode* previous;
    void* payload;
    void* payloadContext;
    NodeBlock* block;
    uint64_t payloadState;
};

struct NodeBlock
{
    PooledNode nodes[32];
    PooledNode* freeHead;
    NodeBlock* previous;
    NodeBlock* next;
    uint32_t liveCount;
};

struct NodePool
{
    NodeBlock* block;
    PooledNode* activeHead;
    uint32_t activeCount;
};

NodeBlock* FUN_141966140(NodePool* pool);

PooledNode* FUN_141965940(NodePool* pool)
{
    NodeBlock* block = pool->block;
    if (!block || !block->freeHead)
        block = FUN_141966140(pool);

    PooledNode* result = 0;
    if (block)
    {
        PooledNode* node = block->freeHead;
        block->freeHead = node->next;
        node->block = block;
        ++block->liveCount;

        node->previous = 0;
        node->next = pool->activeHead;
        if (pool->activeHead)
            pool->activeHead->previous = node;
        ++pool->activeCount;
        pool->activeHead = node;
        result = node;
    }
    return result;
}
}   // namespace f4m_141965940

// @f4 0x1419659c0
namespace f4m_1419659c0 {
struct __declspec(align(16)) hkVector4f
{
    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

struct hkContainerHeapAllocator
{
};

namespace hkgpMeshBase
{
struct Vertex
{
    Vertex* m_next;
    Vertex* volatile m_prev;
    hkVector4f m_source;
    hkVector4f m_position;
    hkVector4f m_normal;
    hkVector4f m_data;
    int m_refs;
    int m_tag;
    char m_padding[8];
};
}

struct VertexList;

hkgpMeshBase::Vertex* FUN_1419659c0(VertexList* self, const hkgpMeshBase::Vertex& value);

namespace hkGeometryProcessing
{
template <typename T, int Capacity, typename Allocator>
struct PoolAllocator
{
    struct Pool
    {
        char m_items[0xe00];
        T* m_free;
        char m_padding[0x10];
        int m_used;
    };

private:
    Pool* allocateNewPool();
    friend hkgpMeshBase::Vertex* f4m_1419659c0::FUN_1419659c0(VertexList*, const hkgpMeshBase::Vertex&);

public:
    Pool* m_pool;
};
}

typedef hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Vertex, 32, hkContainerHeapAllocator> VertexAllocator;

struct VertexList
{
    VertexAllocator m_allocator;
    hkgpMeshBase::Vertex* m_used;
    int m_numUsed;
    unsigned int m_uid;
};

// src: PC_PDB_2019 0x1419659c0
hkgpMeshBase::Vertex* FUN_1419659c0(VertexList* self, const hkgpMeshBase::Vertex& value)
{
    VertexAllocator::Pool* result = self->m_allocator.m_pool;
    if (result == nullptr || result->m_free == nullptr)
        result = self->m_allocator.allocateNewPool();

    if (result != nullptr)
    {
        hkgpMeshBase::Vertex* vertex = result->m_free;
        result->m_free = vertex->m_next;
        vertex[1].m_next = reinterpret_cast<hkgpMeshBase::Vertex*>(result);
        ++result->m_used;

        _mm_storeu_ps(reinterpret_cast<float*>(&vertex->m_source), _mm_load_ps(reinterpret_cast<const float*>(&value.m_source)));
        _mm_storeu_ps(reinterpret_cast<float*>(&vertex->m_position), _mm_load_ps(reinterpret_cast<const float*>(&value.m_position)));
        _mm_storeu_ps(reinterpret_cast<float*>(&vertex->m_normal), _mm_load_ps(reinterpret_cast<const float*>(&value.m_normal)));
        _mm_storeu_ps(reinterpret_cast<float*>(&vertex->m_data), _mm_load_ps(reinterpret_cast<const float*>(&value.m_data)));
        vertex->m_refs = value.m_refs;
        vertex->m_tag = value.m_tag;
        vertex->m_prev = nullptr;
        vertex->m_next = self->m_used;
        hkgpMeshBase::Vertex* used = self->m_used;
        if (used != nullptr)
            used->m_prev = vertex;
        ++self->m_numUsed;
        self->m_used = vertex;
        return vertex;
    }
    return reinterpret_cast<hkgpMeshBase::Vertex*>(result);
}
}   // namespace f4m_1419659c0

// @f4 0x141965a70
namespace f4m_141965a70 {
struct NodePool;

struct PooledNode {
    PooledNode* next;
    PooledNode* previous;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    int64_t id;
    uint64_t unk58;
    NodePool* pool;
};

struct NodePool;
inline PooledNode*& FreeList(NodePool* pool) {
    return *reinterpret_cast<PooledNode**>(reinterpret_cast<char*>(pool) + 0xE00);
}
inline uint32_t& UsedCount(NodePool* pool) {
    return *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(pool) + 0xE18);
}

struct NodeList {
    NodePool* pool;
    PooledNode* head;
    uint32_t count;
};

NodePool* FUN_1419661e0(NodeList* list);

// Takes a node from the list's pool (growing it when empty) and pushes it at the front.
PooledNode* FUN_141965a70(NodeList* list) {
    NodePool* pool = list->pool;
    if (!pool || !FreeList(pool)) {
        pool = FUN_1419661e0(list);
    }
    PooledNode* node = 0;
    if (pool) {
    node = FreeList(pool);
    FreeList(pool) = node->next;
    node->pool = pool;
    ++UsedCount(pool);
    node->id = -1;
    node->previous = 0;
    node->next = list->head;
    if (list->head) {
        list->head->previous = node;
    }
    ++list->count;
    list->head = node;
    }
    return node;
}
}   // namespace f4m_141965a70

// @f4 0x141965af0
namespace f4m_141965af0 {
uint64_t FUN_141965f60();

int64_t * FUN_141965af0(int64_t *argument1)



{

  int64_t *destination1;

  int64_t value2;

  

  value2 = *argument1;

  if ((value2 == 0) || (*(int64_t *)(value2 + 0x600) == 0)) {

    value2 = FUN_141965f60();

  }

  if (value2 != 0) {

    destination1 = *(int64_t **)(value2 + 0x600);

    *(int64_t *)(value2 + 0x600) = *destination1;

    destination1[4] = value2;

    *(int *)(value2 + 0x618) = *(int *)(value2 + 0x618) + 1;

    *(uint32_t *)(destination1 + 1) = 0;

    *(uint32_t *)((int64_t)destination1 + 0xc) = 0x80000002;

    *destination1 = (int64_t)(destination1 + 2);

    return destination1;

  }

  return (int64_t *)0x0;

}
}   // namespace f4m_141965af0

// @f4 0x141965b50
namespace f4m_141965b50 {
struct PoolBlock;

// Pooled item: free-list link, payload, and the block that owns it.
struct PoolItem
{
    PoolItem* nextFree;
    uint8_t itemData[0x48];
    PoolBlock* block;  // 0x50
};

// Block of pooled items with its free list and use count.
struct PoolBlock
{
    uint8_t items[0xc00];
    PoolItem* freeList;  // 0xc00
    uint8_t padc08[0x10];
    uint32_t usedCount;  // 0xc18
};

// Item pool: the block currently handing out items.
struct ItemPool
{
    PoolBlock* current;
};

PoolBlock* FUN_141966000(ItemPool* pool);

// Takes a free item from the current block, getting a block with room first when needed.
PoolItem* FUN_141965b50(ItemPool* pool)
{
    PoolBlock* block = pool->current;
    if (!block || !block->freeList)
        block = FUN_141966000(pool);
    if (block)
    {
        PoolItem* item = block->freeList;
        block->freeList = item->nextFree;
        item->block = block;
        ++block->usedCount;
        return item;
    }
    return 0;
}
}   // namespace f4m_141965b50

// @f4 0x141965ba0
namespace f4m_141965ba0 {
struct hkContainerHeapAllocator;

namespace hkgpMeshBase
{
    struct Triangle;
}

namespace hkGeometryProcessing
{

template <typename T, int N, typename Allocator>
struct PoolAllocator
{
    struct Pool;

    struct __declspec(align(16)) Item
    {
        unsigned char m_data[sizeof(T)];
        Pool* m_pool;
    };

    struct Pool
    {
        Item m_items[N];
        Item* m_free;
        Pool* m_links[2];
        int m_used;
    };

    T* allocate(const T& value);

    Item* allocateItem()
    {
        Pool* pool = (m_firstPool && m_firstPool->m_free) ? m_firstPool : FUN_1419660a0(this);
        if (pool)
        {
            Item* item = pool->m_free;
            pool->m_free = *(Item**)item;
            item->m_pool = pool;
            ++pool->m_used;
            return item;
        }
        return 0;
    }

private:
    Pool* m_firstPool;
};

}

typedef hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Triangle,32,hkContainerHeapAllocator> Allocator_141965ba0;
Allocator_141965ba0::Pool* FUN_1419660a0(Allocator_141965ba0* allocator);

struct ListItem_141965ba0
{
    ListItem_141965ba0() {}
    ListItem_141965ba0(const ListItem_141965ba0&) {}
    void* m_next;
    void* m_prev;
};

namespace hkgpMeshBase
{

struct Triangle : ListItem_141965ba0
{
    void* m_vertices[3];
    unsigned __int64 m_links[3];
    float m_plane[4];
    int m_partId;
    int m_planeId;
    int m_material;
    unsigned __int64 m_tag;
    unsigned __int64 m_leafIdx;

    Triangle() {}
    Triangle(const Triangle& other)
    {
        m_vertices[0] = other.m_vertices[0];
        m_vertices[1] = other.m_vertices[1];
        m_vertices[2] = other.m_vertices[2];
        m_links[0] = other.m_links[0];
        m_links[1] = other.m_links[1];
        m_links[2] = other.m_links[2];
        _mm_storeu_ps(m_plane, _mm_load_ps(other.m_plane));
        m_partId = other.m_partId;
        m_planeId = other.m_planeId;
        m_material = other.m_material;
        m_tag = other.m_tag;
        m_leafIdx = other.m_leafIdx;
    }
};

}

hkgpMeshBase::Triangle* hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Triangle,32,hkContainerHeapAllocator>::allocate(const hkgpMeshBase::Triangle& value) // src: PC_PDB_2019 0x141965ba0
{
    return new (allocateItem()) hkgpMeshBase::Triangle(value);
}
}   // namespace f4m_141965ba0

// @f4 0x141965c50
namespace f4m_141965c50 {
struct Node;

struct Link
{
    Link* next;
    uint8_t unknown008[0x68];
    Node* node;
};

struct Node
{
    uint8_t unknown000[0x1000];
    Link* link;
    uint8_t unknown1008[0x10];
    uint32_t count;
};

struct Wrapper
{
    Node* node;
};

extern Node* FUN_1419660a0();

Link* FUN_141965c50(Wrapper* wrapper)
{
    Node* node = wrapper->node;
    if (node == NULL || node->link == NULL)
        node = FUN_1419660a0();
    if (node != NULL)
    {
        Link* link = node->link;
        node->link = link->next;
        link->node = node;
        node->count++;
        return link;
    }
    return NULL;
}
}   // namespace f4m_141965c50

// @f4 0x141965ca0
namespace f4m_141965ca0 {
struct Node;

struct List
{
    uint8_t unknown000[0x600];
    Node* firstNode;
    uint8_t unknown608[0x10];
    uint32_t count;
};

struct Node
{
    Node* next;
    uint8_t unknown008[0x18];
    List* list;
};

struct Owner
{
    List* list;
};

extern List* FUN_141966140();

Node* FUN_141965ca0(Owner* object)
{
    List* list = object->list;
    if (list == NULL || list->firstNode == NULL)
        list = FUN_141966140();
    if (list != NULL)
    {
        Node* node = list->firstNode;
        list->firstNode = node->next;
        node->list = list;
        list->count++;
        return node;
    }
    return NULL;
}
}   // namespace f4m_141965ca0

// @f4 0x141965cf0
namespace f4m_141965cf0 {
struct Entry_141965cf0;

struct State_141965cf0
{
    uint8_t unk000[0xe00];
    Entry_141965cf0* freeEntry;
    uint8_t unke08[0x10];
    uint32_t count;
};

struct Holder_141965cf0
{
    State_141965cf0* state;
};

struct Source_141965cf0
{
    void* unk00;
    uint64_t unk08;
    __m128 data10;
    __m128 data20;
    __m128 data30;
    __m128 data40;
    uint32_t data50;
    uint32_t data54;
};

struct Entry_141965cf0
{
    Entry_141965cf0* next;
    uint64_t unk08;
    uint8_t data10[0x10];
    uint8_t data20[0x10];
    uint8_t data30[0x10];
    uint8_t data40[0x10];
    uint32_t data50;
    uint32_t data54;
    uint64_t unk58;
    void* owner;
};

State_141965cf0* FUN_1419661e0(Holder_141965cf0* holder, Source_141965cf0* source);

Entry_141965cf0* FUN_141965cf0(Holder_141965cf0* holder, Source_141965cf0* source)
{
    State_141965cf0* state = holder->state;
    if (state == 0 || state->freeEntry == 0)
        state = FUN_1419661e0(holder, source);

    if (state != 0)
    {
        Entry_141965cf0* entry = state->freeEntry;
        state->freeEntry = entry->next;
        entry->owner = state;
        ++state->count;

        __m128 value;
        value = _mm_load_ps(reinterpret_cast<const float*>(&source->data10));
        _mm_storeu_ps(reinterpret_cast<float*>(entry->data10), value);
        value = _mm_load_ps(reinterpret_cast<const float*>(&source->data20));
        _mm_storeu_ps(reinterpret_cast<float*>(entry->data20), value);
        value = _mm_load_ps(reinterpret_cast<const float*>(&source->data30));
        _mm_storeu_ps(reinterpret_cast<float*>(entry->data30), value);
        value = _mm_load_ps(reinterpret_cast<const float*>(&source->data40));
        _mm_storeu_ps(reinterpret_cast<float*>(entry->data40), value);
        entry->data50 = source->data50;
        entry->data54 = source->data54;
        return entry;
    }
    return 0;
}
}   // namespace f4m_141965cf0

// @f4 0x141965d70
namespace f4m_141965d70 {
uint64_t FUN_1419661e0();

uint64_t * FUN_141965d70(int64_t *argument1)



{

  uint64_t *value1;

  int64_t value2;

  

  value2 = *argument1;

  if ((value2 == 0) || (*(int64_t *)(value2 + 0xe00) == 0)) {

    value2 = FUN_1419661e0();

  }

  if (value2 != 0) {

    value1 = *(uint64_t **)(value2 + 0xe00);

    *(uint64_t *)(value2 + 0xe00) = *value1;

    value1[0xc] = value2;

    *(int *)(value2 + 0xe18) = *(int *)(value2 + 0xe18) + 1;

    value1[10] = 0xffffffffffffffff;

    return value1;

  }

  return (uint64_t *)0x0;

}
}   // namespace f4m_141965d70

// @f4 0x141965dd0
namespace f4m_141965dd0 {
struct Node;

struct List
{
    uint8_t unknown000[0x600];
    Node* firstNode;
    uint8_t unknown608[0x10];
    uint32_t count;
};

struct Node
{
    Node* next;
    uint8_t unknown008[0x18];
    List* list;
};

struct Owner
{
    List* list;
};

extern List* FUN_141965f60();

Node* FUN_141965dd0(Owner* object)
{
    List* list = object->list;
    if (list == NULL || list->firstNode == NULL)
        list = FUN_141965f60();
    if (list != NULL)
    {
        Node* node = list->firstNode;
        list->firstNode = node->next;
        node->list = list;
        list->count++;
        return node;
    }
    return NULL;
}
}   // namespace f4m_141965dd0

// @f4 0x141965e20
namespace f4m_141965e20 {
// Creates or returns the object pool.  src: traced callee
extern "C" void* FUN_141966000(void* owner);

// The node pool; the free-list head and the live count are at +0xc00 / +0xc18.
// src: reasoned name
struct NodePool {
    uint8_t m_pad000[0xc00];
    void* m_pFreeList;  // +0xc00
    uint8_t m_padC08[0x10];
    int32_t m_iCount;   // +0xc18
};

// One node; the next link is at +0 and the owning pool at +0x50.
// src: reasoned name
struct Node {
    Node* m_pNext;       // +0x00
    uint8_t m_pad08[0x48];
    NodePool* m_pPool50; // +0x50
};

// The owner object: only the pool pointer is read.  src: reasoned name
struct Owner {
    NodePool* m_pPool;  // +0x00
};

// src: reasoned name — takes one node from the pool's free list.
Node* FUN_141965e20(Owner* self)
{
    NodePool* pool = self->m_pPool;
    if (pool == NULL || pool->m_pFreeList == NULL)
        pool = (NodePool*)FUN_141966000(self);

    if (pool != NULL) {
        Node* node = (Node*)pool->m_pFreeList;
        pool->m_pFreeList = node->m_pNext;
        node->m_pPool50 = pool;
        ++pool->m_iCount;
        return node;
    }

    return NULL;
}
}   // namespace f4m_141965e20

// @f4 0x141965e70
namespace f4m_141965e70 {
struct Node;

struct Link
{
    Link* next;
    uint8_t unknown008[0x68];
    Node* node;
};

struct Node
{
    uint8_t unknown000[0x1000];
    Link* link;
    uint8_t unknown1008[0x10];
    uint32_t count;
};

struct Wrapper
{
    Node* node;
};

extern Node* FUN_1419660a0();

Link* FUN_141965e70(Wrapper* wrapper)
{
    Node* node = wrapper->node;
    if (node == NULL || node->link == NULL)
        node = FUN_1419660a0();
    if (node != NULL)
    {
        Link* link = node->link;
        node->link = link->next;
        link->node = node;
        node->count++;
        return link;
    }
    return NULL;
}
}   // namespace f4m_141965e70

// @f4 0x141965ec0
namespace f4m_141965ec0 {
// src: reasoned name. A pool of fixed-size 0x30-byte elements kept in blocks of 32 (block layout from
// FUN_141966140, which carves a new 0x620-byte block into a free list and links it at the head).
struct PoolBlock;

struct PoolElement
{
    PoolElement* nextFree;  // 00 (while free)
    char         data[0x18];
    PoolBlock*   block;     // 20 owning block (while allocated)
    char         tail[0x8];
};

struct PoolBlock
{
    PoolElement  elements[32];  // 000
    PoolElement* freeList;      // 600
    PoolBlock*   prev;          // 608
    PoolBlock*   next;          // 610
    int          numAllocated;  // 618
};

struct BlockPool;
PoolBlock* FUN_141966140(BlockPool* pool);

struct BlockPool
{
    PoolElement* Allocate();

    PoolBlock* head;  // 00
};

// src: reasoned name (takes the first free element of the head block, adding a block when it is full)
PoolElement* BlockPool::Allocate()
{
    PoolBlock* block = head;
    if (!block || !block->freeList)
        block = FUN_141966140(this);
    if (block)
    {
        PoolElement* element = block->freeList;
        block->freeList = element->nextFree;
        element->block = block;
        ++block->numAllocated;
        return element;
    }
    return 0;
}
}   // namespace f4m_141965ec0

// @f4 0x141965f10
namespace f4m_141965f10 {
uint64_t FUN_1419661e0();

uint64_t * FUN_141965f10(int64_t *argument1)



{

  uint64_t *value1;

  int64_t value2;

  

  value2 = *argument1;

  if ((value2 == 0) || (*(int64_t *)(value2 + 0xe00) == 0)) {

    value2 = FUN_1419661e0();

  }

  if (value2 != 0) {

    value1 = *(uint64_t **)(value2 + 0xe00);

    *(uint64_t *)(value2 + 0xe00) = *value1;

    value1[0xc] = value2;

    *(int *)(value2 + 0xe18) = *(int *)(value2 + 0xe18) + 1;

    return value1;

  }

  return (uint64_t *)0x0;

}
}   // namespace f4m_141965f10

// @f4 0x141965f60
namespace f4m_141965f60 {
// Heap allocator singleton and its vtable.  // src: PDB 1.10.155
struct AllocatorVTable
{
    void* destructor;
    void* (*blockAlloc)(void* self, unsigned __int64 size);
};

struct AllocatorSingleton
{
    AllocatorVTable* vtable;
};

extern AllocatorSingleton DAT_14382a4d0; // src: PDB 1.10.155

// Free-list item and pool of the edge-data pool allocator.  // src: PDB 1.10.155
struct __declspec(align(16)) Item
{
    unsigned char m_data[32];
    void* m_pool;
};

struct Pool
{
    Item m_items[32];
    Item* m_free;
    Pool* m_links[2];
    int m_used;
};

struct PoolAllocator
{
    Pool* m_firstPool;

    // hkGeometryProcessing::PoolAllocator<DefaultEdgeData, 32>::allocateNewPool  // src: PDB 1.10.155
    Pool* FUN_141965f60();
};

Pool* PoolAllocator::FUN_141965f60()
{
    Item* prev = nullptr;
    Pool* pool = (Pool*)DAT_14382a4d0.vtable->blockAlloc(&DAT_14382a4d0, sizeof(Pool));
    if (pool != nullptr)
    {
        for (int64_t i = 31; i >= 0; --i)
        {
            Item** current = (Item**)&pool->m_items[i];
            *current = prev;
            prev = (Item*)current;
        }
        pool->m_used = 0;
        pool->m_free = prev;
        pool->m_links[0] = nullptr;
        pool->m_links[1] = m_firstPool;
        m_firstPool = pool;
        if (pool->m_links[1] != nullptr)
            pool->m_links[1]->m_links[0] = pool;
    }
    return pool;
}
}   // namespace f4m_141965f60
