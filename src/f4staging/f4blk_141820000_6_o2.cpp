// src/f4staging/f4blk_141820000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <cstdint>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>

// @f4 0x141826000
namespace f4m_141826000 {
struct HashSlot_141826190;
struct HashTable_141826190;

struct HashSlot_141826000
{
    uint32_t value;
};

struct HashTable_141826000
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141826190*,void*,HashTable_141826190*,int,int);

HashSlot_141826000* FUN_141826000(HashTable_141826000* table, HashSlot_141826000* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141826190*)slot, key, (HashTable_141826190*)table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141826000

// @f4 0x141826050
namespace f4m_141826050 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141826050 {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141826050
template <>
hkResult hkArrayBase<Elem_141826050>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141826050)));
    }
    return hkResult(0);
}
}   // namespace f4m_141826050

// @f4 0x1418260a0
namespace f4m_1418260a0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1418260a0 {
    uint8_t unk00[48];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418260a0
template <>
hkResult hkArrayBase<Elem_1418260a0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1418260a0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1418260a0

// @f4 0x1418260f0
namespace f4m_1418260f0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1418260f0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418260f0
template <>
hkResult hkArrayBase<Elem_1418260f0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1418260f0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1418260f0

// @f4 0x141826140
namespace f4m_141826140 {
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
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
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
class hkSphere { public: __m128 m_pos; };

// src: PC_PDB_2019 0x141826140
template <>
hkResult hkArrayBase<hkSphere>::_reserve(hkMemoryAllocator& alloc, int n) {
    const int cap = getCapacity();
    if (cap < n) {
        int cc = (n < 2 * cap) ? 2 * cap : n;
        return hkArrayUtil::_reserve(alloc, this, cc, sizeof(hkSphere));
    }
    return hkResult(0);
}
}   // namespace f4m_141826140

// @f4 0x141826190
namespace f4m_141826190 {
struct HashSlot_141826190
{
    uint32_t value;
};

struct HashTable_141826190
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_141826190* slot, void* key, HashTable_141826190* table, int capacity, int mode);

HashSlot_141826190* FUN_141826190(HashTable_141826190* table, HashSlot_141826190* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        FUN_1414d7140(slot, key, table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141826190

// @f4 0x1418261e0
namespace f4m_1418261e0 {
struct HashSlot_141826190;
struct HashTable_141826190;

struct HashSlot_1418261e0
{
    uint32_t value;
};

struct HashTable_1418261e0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141826190*,void*,HashTable_141826190*,int,int);

HashSlot_1418261e0* FUN_1418261e0(HashTable_1418261e0* table, HashSlot_1418261e0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
        FUN_1414d7140((HashSlot_141826190*)slot, key, (HashTable_141826190*)table, capacity, 0x10);
    else
        slot->value = 0;
    return slot;
}
}   // namespace f4m_1418261e0

// @f4 0x1418262f0
namespace f4m_1418262f0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkResult
{
    int m_value;
};

extern hkResult FUN_1414d7140(hkResult* result, hkMemoryAllocator& alloc, void* array, int minCapacity, int elementSize);

extern __m128 DAT_143828470;

namespace
{
    struct VertexInfo
    {
        int index;
        int pad04;
        int pad08;
        int pad0c;
        __m128 value;
        unsigned __int64 pad20;
        unsigned __int64 pad28;
    };
}

class hkArrayBaseVertexInfo
{
public:
    void _setSize(hkMemoryAllocator& alloc, int n);

    VertexInfo* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1418262f0
void hkArrayBaseVertexInfo::_setSize(hkMemoryAllocator& alloc, int n)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < n)
    {
        int doubled = capacity + capacity;
        hkResult result;
        FUN_1414d7140(&result, alloc, this, n < doubled ? doubled : n, 0x30);
    }

    int count = n - m_size;
    VertexInfo* dst = m_data + m_size;
    __int64 remaining = count;
    if (count > 0)
    {
        do
        {
            if (dst)
            {
                dst->index = 0;
                dst->value = DAT_143828470;
            }
            ++dst;
            --remaining;
        } while (remaining);
    }
    m_size = n;
}
}   // namespace f4m_1418262f0

// @f4 0x141826380
namespace f4m_141826380 {
// src: PC_PDB_2019 0x1417607b0 (twin 0x141826380)

extern "C" void* DAT_14382a4d0;

struct hkMemoryAllocator_141826380 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct CellData_141826380 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    CellData_141826380() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}
    ~CellData_141826380() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141826380*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkResult_141826380 {
    int m_enum;
};

extern "C" void FUN_1414d7140(hkResult_141826380* out, hkMemoryAllocator_141826380& alloc, void* arr, int reqCap, int elemSize);

struct hkArrayBase_141826380 {
    CellData_141826380* m_data;
    int m_size;
    int m_capacityAndFlags;

    void FUN_141826380(hkMemoryAllocator_141826380& alloc, int n) {
        int cap = m_capacityAndFlags & 0x3FFFFFFF;
        if (cap < n) {
            int cap2 = cap * 2;
            hkResult_141826380 res;
            FUN_1414d7140(&res, alloc, this, (n < cap2) ? cap2 : n, sizeof(CellData_141826380));
        }
        int numDestruct = m_size - n;
        CellData_141826380* p = m_data + n;
        for (int i = numDestruct - 1; i >= 0; --i) {
            p[i].~CellData_141826380();
        }
        int numConstruct = n - m_size;
        CellData_141826380* q = m_data + m_size;
        for (int i = 0; i < numConstruct; ++i) {
            ::new (static_cast<void*>(q + i)) CellData_141826380();
        }
        m_size = n;
    }
};

void call_141826380(hkArrayBase_141826380* a, hkMemoryAllocator_141826380& alloc, int n) {
    a->FUN_141826380(alloc, n);
}
}   // namespace f4m_141826380

// @f4 0x1418264f0
namespace f4m_1418264f0 {
// src: PC_PDB_2019 0x1418264f0 (declaration types; members are read and written at byte offsets)

uint8_t* FUN_141826860(uint8_t*);

uint8_t* FUN_1418264f0(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t v2;
    uint64_t t0;
    uint8_t* r1;
    uint8_t* r2;
    uint64_t t3;
    uint64_t t4;
    t0 = *(uint64_t*)(self);
    if ((t0 != (uint64_t)0)) {
        if ((*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x1000) == (uint64_t)0)) {
            r1 = FUN_141826860(self);
            v0 = r1;
        } else {
            v0 = (uint8_t*)t0;
        }
        v1 = v0;
    } else {
        r2 = FUN_141826860(self);
        v1 = r2;
    }
    if (((uint64_t)v1 != (uint64_t)0)) {
        t3 = *(uint64_t*)(v1 + 0x1000);
        *(uint64_t*)(v1 + 0x1000) = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x70) = (uint64_t)v1;
        *(uint32_t*)(v1 + 0x1018) = (*(uint32_t*)(v1 + 0x1018) + 1);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x10) = *(uint64_t*)(a1 + 0x10);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x18) = *(uint64_t*)(a1 + 0x18);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x20) = *(uint64_t*)(a1 + 0x20);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x28) = *(uint64_t*)(a1 + 0x28);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x30) = *(uint64_t*)(a1 + 0x30);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x38) = *(uint64_t*)(a1 + 0x38);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x40) = *(uint64_t*)(a1 + 0x40);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x48) = *(uint64_t*)(a1 + 0x48);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x50) = *(uint64_t*)(a1 + 0x50);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x58) = *(uint64_t*)(a1 + 0x58);
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x60) = *(uint32_t*)(a1 + 0x60);
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x64) = *(uint32_t*)(a1 + 0x64);
        ((uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x8))[0] = (uint64_t)0;
        *(uint64_t*)((uint8_t*)(uint8_t*)t3) = *(uint64_t*)(self + 0x8);
        t4 = *(uint64_t*)(self + 0x8);
        if ((t4 != (uint64_t)0)) {
            *(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x8) = t3;
            v2 = t4;
        } else {
            v2 = (uint64_t)0;
        }
        *(uint32_t*)(self + 0x10) = (*(uint32_t*)(self + 0x10) + 1);
        *(uint64_t*)(self + 0x8) = t3;
        return (uint8_t*)t3;
    } else {
        return 0;
    }
}
}   // namespace f4m_1418264f0

// @f4 0x1418265e0
namespace f4m_1418265e0 {
// src: PC_PDB_2019 0x1418265e0 (declaration types; members are read and written at byte offsets)

uint8_t* FUN_141826900(uint8_t*);

uint8_t* FUN_1418265e0(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t v2;
    uint64_t t0;
    uint8_t* r1;
    uint8_t* r2;
    uint64_t t3;
    uint64_t t4;
    t0 = *(uint64_t*)(self);
    if ((t0 != (uint64_t)0)) {
        if ((*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0xa00) == (uint64_t)0)) {
            r1 = FUN_141826900(self);
            v0 = r1;
        } else {
            v0 = (uint8_t*)t0;
        }
        v1 = v0;
    } else {
        r2 = FUN_141826900(self);
        v1 = r2;
    }
    if (((uint64_t)v1 != (uint64_t)0)) {
        t3 = *(uint64_t*)(v1 + 0xa00);
        *(uint64_t*)(v1 + 0xa00) = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x40) = (uint64_t)v1;
        *(uint32_t*)(v1 + 0xa18) = (*(uint32_t*)(v1 + 0xa18) + 1);
        _mm_storeu_ps((float*)((uint8_t*)(uint8_t*)t3 + 0x10), *(__m128*)(a1 + 0x10));
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x20) = *(uint32_t*)(a1 + 0x20);
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x24) = *(uint32_t*)(a1 + 0x24);
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x28) = *(uint32_t*)(a1 + 0x28);
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x2c) = *(uint32_t*)(a1 + 0x2c);
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x30) = *(uint32_t*)(a1 + 0x30);
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x34) = *(uint32_t*)(a1 + 0x34);
        ((uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x8))[0] = (uint64_t)0;
        *(uint64_t*)((uint8_t*)(uint8_t*)t3) = *(uint64_t*)(self + 0x8);
        t4 = *(uint64_t*)(self + 0x8);
        if ((t4 != (uint64_t)0)) {
            *(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x8) = t3;
            v2 = t4;
        } else {
            v2 = (uint64_t)0;
        }
        *(uint32_t*)(self + 0x10) = (*(uint32_t*)(self + 0x10) + 1);
        *(uint64_t*)(self + 0x8) = t3;
        return (uint8_t*)t3;
    } else {
        return 0;
    }
}
}   // namespace f4m_1418265e0

// @f4 0x141826690
namespace f4m_141826690 {
// hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>::allocate(const Triangle& value)
// src: PC_PDB_2019 0x141826690 (Havok/Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHull.cpp)
// Takes a free item from the first pool (or a new pool) and copy-constructs the value into it.

struct hkContainerHeapAllocator;

namespace hkgpConvexHull
{
    struct Triangle;
}

namespace hkgpAbstractMeshDefinitions
{
    // src: Havok (intrusive list links of mesh elements; copies keep their own links)
    template <typename T>
    struct Links
    {
        Links() {}
        Links(const Links&) {}

        T* m_next;      // 00
        T* m_prev;      // 08
    };

    // src: PC_PDB_2019 (base of hkgpConvexHullImpl::Triangle)
    template <typename T, typename BASE, typename VERTEX>
    struct Triangle : public Links<T>
    {
        VERTEX m_vertices[3];       // 10
        unsigned __int64 m_links[3];// 28
    };
}

namespace hkgpConvexHullImpl
{
    struct Vertex;

    // src: PC_PDB_2019 (32 bytes, exact integer plane)
    struct Plane
    {
        __int64 m_n[3];
        __int64 m_d;
    };

    // src: PC_PDB_2019
    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, hkgpConvexHull::Triangle, Vertex*>
    {
        Plane m_plane;      // 40
        int m_pid;          // 60
        int m_index;        // 64
    };
}

namespace hkGeometryProcessing
{
    // src: PC_PDB_2019
    template <typename T, int N, typename ALLOCATOR>
    struct PoolAllocator
    {
        struct Pool;

        struct Item : public T
        {
            __declspec(align(16)) Pool* m_pool;     // 70
        };

        struct Pool
        {
            Item m_items[N];        // 0000
            Item* m_free;           // 1000
            Pool* m_prev;           // 1008
            Pool* m_next;           // 1010
            int m_used;             // 1018
        };

        T* allocate(const T& value);

    private:
        Pool* allocateNewPool();

    public:
        Pool* m_firstPool;
    };

    template <typename T, int N, typename ALLOCATOR>
    T* PoolAllocator<T, N, ALLOCATOR>::allocate(const T& value)
    {
        Pool* pool = m_firstPool;
        if (!pool || !pool->m_free)
            pool = allocateNewPool();
        if (pool)
        {
            Item* item = pool->m_free;
            pool->m_free = static_cast<Item*>(item->m_next);
            item->m_pool = pool;
            pool->m_used++;
            return new (static_cast<T*>(item)) T(value);
        }
        return 0;
    }

    template hkgpConvexHullImpl::Triangle* PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>::allocate(
        const hkgpConvexHullImpl::Triangle& value);
}
}   // namespace f4m_141826690

// @f4 0x141826740
namespace f4m_141826740 {
struct Pool_141826810;

struct Node_141826740;

struct Source_141826740 {
    __m128 unk00;                       
    __m128 unk10;                       
    uint32_t unk20;                     
    uint32_t unk24;                     
    uint32_t unk28;                     
    uint32_t unk2c;                     
    uint32_t unk30;                     
    uint32_t unk34;                     
};

struct Node_141826740 {
    Node_141826740* next;               
    uint64_t unk08;                     
    __m128 unk10;                       
    uint32_t unk20;                     
    uint32_t unk24;                     
    uint32_t unk28;                     
    uint32_t unk2c;                     
    uint32_t unk30;                     
    uint32_t unk34;                     
    uint64_t unk38;                     
    void* arena;                        
};

struct Arena_141826740 {
    uint8_t unk000[0xa00];              
    Node_141826740* freeList;           
    uint8_t unka08[0x10];               
    uint32_t count;                     
};

struct Context_141826740 {
    Arena_141826740* arena;             
};
Pool_141826810* FUN_141826900(Pool_141826810**);

Node_141826740* FUN_141826740(Context_141826740* context, Source_141826740* source)
{
    Arena_141826740* arena = context->arena;
    if (arena == 0 || arena->freeList == 0)
        arena = reinterpret_cast<Arena_141826740*>(FUN_141826900(reinterpret_cast<Pool_141826810**>(context)));
    if (arena != 0) {
        Node_141826740* node = arena->freeList;
        arena->freeList = node->next;
        node->arena = arena;
        ++arena->count;

        _mm_storeu_ps((float*)&node->unk10, source->unk10);
        node->unk20 = source->unk20;
        node->unk24 = source->unk24;
        node->unk28 = source->unk28;
        node->unk2c = source->unk2c;
        node->unk30 = source->unk30;
        node->unk34 = source->unk34;
        return node;
    }
    return 0;
}
}   // namespace f4m_141826740

// @f4 0x1418267c0
namespace f4m_1418267c0 {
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

extern Node* FUN_141826860();

Link* FUN_1418267c0(Wrapper* wrapper)
{
    Node* node = wrapper->node;
    if (node == NULL || node->link == NULL)
        node = FUN_141826860();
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
}   // namespace f4m_1418267c0

// @f4 0x141826810
namespace f4m_141826810 {
struct Pool_141826810;

struct Node_141826810
{
    Node_141826810* next;            
    uint8_t unk08[0x38];             
    Pool_141826810* owner;           
};

struct Pool_141826810
{
    uint8_t unk00[0xa00];            
    Node_141826810* freeList;        
    uint8_t unkA08[0x10];            
    uint32_t count;                  
};

Pool_141826810* FUN_141826900(Pool_141826810** handle);

Node_141826810* FUN_141826810(Pool_141826810** handle)
{
    Pool_141826810* pool = *handle;
    if (!pool || !pool->freeList)
        pool = FUN_141826900(handle);
    if (pool)
    {
        Node_141826810* node = pool->freeList;
        pool->freeList = node->next;
        node->owner = pool;
        ++pool->count;
        return node;
    }
    return 0;
}
}   // namespace f4m_141826810

// @f4 0x141826860
namespace f4m_141826860 {
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct Triangle_141826860
{
	Triangle_141826860* m_nextFree;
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

struct Pool_141826860
{
	Triangle_141826860 m_items[32];
	Triangle_141826860* m_free;
	Pool_141826860* m_next;
	Pool_141826860* m_prev;
	int m_used;
};

struct PoolAllocator_141826860
{
	Pool_141826860* m_pools;
	Pool_141826860* FUN_141826860();
};

// src: PC_PDB_2019 0x141826860
Pool_141826860* PoolAllocator_141826860::FUN_141826860()
{
	hkMemoryAllocator& allocator = DAT_14382a4d0;
	Triangle_141826860* head = 0;
	Pool_141826860* pool = static_cast<Pool_141826860*>(allocator.blockAlloc(sizeof(Pool_141826860)));
	if (pool) {
		for (__int64 i = 31; i >= 0; --i) {
			Triangle_141826860* tri = &pool->m_items[i];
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
}   // namespace f4m_141826860

// @f4 0x141826900
namespace f4m_141826900 {
// The interface of a Havok memory allocator.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

// The allocator of Havok's containers: the heap allocator.
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

struct hkgpConvexHullImpl {
    struct Vertex {
        char m_data[0x50];
    };
};

namespace hkGeometryProcessing {

// A pool allocator handing out items from fixed-size pools linked in a list.
template <class T, int N, class ALLOCATOR>
struct PoolAllocator {
    union Item {
        Item* m_next;
        char m_data[sizeof(T)];
    };
    struct Pool {
        Item m_items[N];
        Item* m_free;
        Pool* m_links[2];
        int m_used;
    };

private:
    Pool* allocateNewPool();

public:
    Pool* m_firstPool;
};

// src: PC_PDB_2019 0x141826900
// Allocates a pool, threads its items into a free list and pushes it in front of the pool list.
template <class T, int N, class ALLOCATOR>
typename PoolAllocator<T, N, ALLOCATOR>::Pool* PoolAllocator<T, N, ALLOCATOR>::allocateNewPool()
{
    Item* f = 0;
    Pool* p = (Pool*)ALLOCATOR::get().blockAlloc(sizeof(Pool));
    if (p) {
        for (__int64 i = N - 1; i >= 0; --i) {
            Item* it = &p->m_items[i];
            it->m_next = f;
            f = it;
        }
        p->m_used = 0;
        p->m_free = f;
        p->m_links[0] = 0;
        p->m_links[1] = m_firstPool;
        m_firstPool = p;
        if (p->m_links[1]) p->m_links[1]->m_links[0] = p;
    }
    return p;
}

template struct PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>;

}
}   // namespace f4m_141826900

// @f4 0x141826e40
namespace f4m_141826e40 {
void FUN_14181ed40(void*, void*);

void* FUN_141826e40(void* apArg1, void* apArg2)
{
    FUN_14181ed40(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141826e40

// @f4 0x141826e60
namespace f4m_141826e60 {
// `anonymous namespace'::VertexInfo::calculateDeterminant
// src: PC_PDB_2019 0x141826e60
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkgpConvexHull
{
public:
    const hkVector4f& getPlane(int index) const;
};

namespace {

struct VertexInfo
{
    int m_vertex;
    int m_planes[3];      // +0x04
    hkSimdFloat32 m_det;  // +0x10
    hkSimdFloat32 m_absDet; // +0x20
    void calculateDeterminant(const hkgpConvexHull* hull);
};

void VertexInfo::calculateDeterminant(const hkgpConvexHull* hull)
{
    const hkVector4f& a = hull->getPlane(m_planes[1]);
    const hkVector4f& b = hull->getPlane(m_planes[0]);
    __m128 diff = _mm_sub_ps(_mm_mul_ps(_mm_shuffle_ps(a.m_quad, a.m_quad, 0xc9), b.m_quad),
                             _mm_mul_ps(_mm_shuffle_ps(b.m_quad, b.m_quad, 0xc9), a.m_quad));
    __m128 cross = _mm_shuffle_ps(diff, diff, 0xc9);
    const hkVector4f& c = hull->getPlane(m_planes[2]);
    __m128 x2 = _mm_mul_ps(cross, c.m_quad);
    __m128 xy = _mm_add_ps(_mm_shuffle_ps(x2, x2, 0x55), _mm_shuffle_ps(x2, x2, 0x00));
    __m128 det = _mm_add_ps(xy, _mm_shuffle_ps(x2, x2, 0xaa));
    m_det.m_real = det;
    m_absDet.m_real = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(m_det.m_real), 1), 1));
}

}
}   // namespace f4m_141826e60

// @f4 0x141826f10
#pragma push_macro("g_vectorfConstants")
namespace f4m_141826f10 {
#define g_vectorfConstants DAT_143828450


class EdgeCollapseData {
public:
    static bool checkMatrixInversion(const hkMatrix4f &m, const hkMatrix4f &mInv, const hkSimdFloat32 &epsilon);
};
// src: PC_PDB_2019 0x141826f10
bool EdgeCollapseData::checkMatrixInversion(const hkMatrix4f &m, const hkMatrix4f &mInv, const hkSimdFloat32 &epsilon) {
    hkMatrix4f check1, check2, id;
    check1.setMul(m, mInv);
    check2.setMul(mInv, m);
    id.setIdentity();
    check1.sub(id);
    check2.sub(id);
    hkMxVectorf<4> first, second, maximum;
    first.moveLoad(&check1.getColumn(0));
    second.moveLoad(&check2.getColumn(0));
    first.setAbs(first);
    second.setAbs(second);
    maximum.setMax(first, second);
    hkVector4f columns;
    maximum.horizontalMax<4>(columns);
    return columns.horizontalMax<4>().isLess(epsilon);
}
}   // namespace f4m_141826f10
#pragma pop_macro("g_vectorfConstants")
