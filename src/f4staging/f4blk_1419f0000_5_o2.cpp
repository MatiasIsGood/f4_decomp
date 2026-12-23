// src/f4staging/f4blk_1419f0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x1419f51c0
namespace f4m_1419f51c0 {
namespace hkgpCgoInternal {

struct Triangle {
    uint64_t uiPad00[8];
    uint64_t uiKey;
};

struct HTriangle {
    Triangle* pTriangle;
};

}

namespace hkAlgorithm {

template <typename T>
struct less {
    bool operator()(const T& arA, const T& arB) const {
        return arA.pTriangle->uiKey < arB.pTriangle->uiKey;
    }
};

void FUN_1419f51c0(
    hkgpCgoInternal::HTriangle* pArr,
    int d,
    int h,
    less<hkgpCgoInternal::HTriangle> cmpLess)
{
    begin:
    int i = h;
    int j = d;
    hkgpCgoInternal::HTriangle str = pArr[(d + h) >> 1];

    do
    {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j)
        {
            if (i != j)
            {
                hkgpCgoInternal::HTriangle zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i)
    {
        FUN_1419f51c0(pArr, d, i, cmpLess);
    }
    if (j < h)
    {
        d = j;
        goto begin;
    }
}

}
}   // namespace f4m_1419f51c0

// @f4 0x1419f53a0
namespace f4m_1419f53a0 {
extern const float DAT_142cbf224;

namespace hkgpCgoInternal
{
    // src: PDB 1.10.155
    struct EdgeInfo
    {
        char m_edge[0x10];       // hkgpIndexedMeshDefinitions::Edge
        hkVector4f m_vertex;     // midpoint of the edge
        float m_error;           // collapse error
    };

    // src: PDB 1.10.155
    struct ErrorCollector
    {
        hkArray<float, hkContainerHeapAllocator> m_values;
    };
}

// src: PDB 1.10.155
template <typename T, typename COMP, typename INDEX, int GROWTH>
struct hkSortedTree
{
    struct Node
    {
        T m_value;
        INDEX m_children[2];
        INDEX m_parent;
    };

    hkArray<Node, hkContainerHeapAllocator> m_nodes;
    int m_size;
    INDEX m_root;
};

typedef hkSortedTree<hkgpCgoInternal::EdgeInfo*, hkgpCgoInternal::EdgeInfo, int, 16> Tree;

void FUN_1419f53a0(const Tree* tree, hkgpCgoInternal::ErrorCollector* functor, int root)
{
    const float maxError = DAT_142cbf224;

    for (;;)
    {
        if (root == 0)
            root = tree->m_root;

        if (root == 0)
            return;

        const Tree::Node& node = tree->m_nodes[root];

        if (node.m_children[0] != 0)
            FUN_1419f53a0(tree, functor, node.m_children[0]);

        if (node.m_value->m_error < maxError)
            functor->m_values.pushBack(node.m_value->m_error);

        if (node.m_children[1] == 0)
            return;

        root = node.m_children[1];
    }
}
}   // namespace f4m_1419f53a0

// @f4 0x1419f5660
namespace f4m_1419f5660 {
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
void FUN_1419f5660(ValueBuffer* buffer)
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
}   // namespace f4m_1419f5660

// @f4 0x1419f56d0
namespace f4m_1419f56d0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419f56d0)

struct hkMemoryAllocator_1419f56d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419f56d0 {
    uint32_t f;
};

template <typename T>
struct hkArray_1419f56d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419f56d0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419f56d0<Elem_1419f56d0>;
}   // namespace f4m_1419f56d0

// @f4 0x1419f5740
namespace f4m_1419f5740 {
extern unsigned char DAT_14382a4d0[];

class hkMemoryAllocator
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4f_9f5740
{
    uint8_t data[16];
};

struct HTriangle
{
    uint8_t data[8];
};

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate()
    {
        int capacityAndFlags = m_capacityAndFlags;
        m_size = 0;
        if (capacityAndFlags >= 0)
        {
            reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0)->bufFree(m_data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkSimdFloat32;
enum hkgpCgoInternal_Action;

namespace hkgpCgoInternal
{

struct ProcessConfig
{
    hkArray<HTriangle> m_ring;
    hkArray<hkVector4f_9f5740> m_planes;
    hkSimdFloat32* m_vtxError;
    hkSimdFloat32* m_vertexW;
    uint8_t pad40[0x60];
    hkgpCgoInternal_Action* m_action;
    hkSimdFloat32* m_maxError;
    hkVector4f_9f5740* m_vertex;

    ~ProcessConfig();
};

// src: PC_PDB_2019 0x1419f5740
ProcessConfig::~ProcessConfig()
{
    m_planes.clearAndDeallocate();
    m_ring.clearAndDeallocate();
}

}
}   // namespace f4m_1419f5740

// @f4 0x1419f57d0
namespace f4m_1419f57d0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1419f57d0(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x58));
  return;
}
}   // namespace f4m_1419f57d0

// @f4 0x1419f5800
namespace f4m_1419f5800 {
// hkgpIndexedMesh::EdgeBarrier::operator delete  // src: PC_PDB_2019 0x1419f5800

extern unsigned DAT_145b02960;               // hkMemoryRouter::s_memoryRouter.m_slotID

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// Allocator vtable (Havok memory allocator interface)
struct AllocatorVtable
{
    void* reserved;
    void* (__fastcall* allocate)(void* allocator, unsigned __int64 size);
    void (__fastcall* deallocate)(void* allocator, void* p, unsigned __int64 size);
};

// Allocator object (vtable pointer + implementation data)
struct Allocator
{
    AllocatorVtable* vtable;
};

namespace hkgpIndexedMesh
{
    struct EdgeBarrier
    {
        static void operator delete(void* p, unsigned __int64 nbytes);
    };
}

void hkgpIndexedMesh::EdgeBarrier::operator delete(void* p, unsigned __int64 nbytes) // src: PC_PDB_2019 0x1419f5800
{
    if (p != nullptr)
    {
        Allocator** router = (Allocator**)TlsGetValue(DAT_145b02960);
        Allocator* allocator = router[11];
        allocator->vtable->deallocate(allocator, p, 88);
    }
}
}   // namespace f4m_1419f5800

// @f4 0x1419f5840
namespace f4m_1419f5840 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1419f5840(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace f4m_1419f5840

// @f4 0x1419f5880
namespace f4m_1419f5880 {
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

void FUN_1419f5880(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_1419f5880

// @f4 0x1419f5a40
namespace f4m_1419f5a40 {
struct PtrArray_1419f5d30;

void FUN_1414d7200(void*,PtrArray_1419f5d30*,int32_t);
extern uint8_t DAT_14382a4d0;

struct IntArray_1419f5a40
{
    int* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
inline void constructWithCopy_1419f5a40(T* p, int n, const T& value)
{
    for (int i = 0; i < n; ++i)
    {
        p[i] = value;
    }
}

namespace hkgpCgoInternal
{
    // src: PC_PDB_2019 0x1419f5a40
    template <typename T>
    struct ArrayCollector
    {
        void operator()(const T& item);

        IntArray_1419f5a40& m_items;
    };
}

// src: PC_PDB_2019 0x1419f5a40
template <>
void hkgpCgoInternal::ArrayCollector<int>::operator()(const int& item)
{
    IntArray_1419f5a40& items = m_items;
    if (items.m_size == (items.m_capacityAndFlags & 0x3fffffff))
    {
        FUN_1414d7200(&DAT_14382a4d0, (PtrArray_1419f5d30*)&items, sizeof(int));
    }
    constructWithCopy_1419f5a40(items.m_data + items.m_size, 1, item);
    items.m_size++;
}
}   // namespace f4m_1419f5a40

// @f4 0x1419f5a90
namespace f4m_1419f5a90 {
struct PtrArray_1419f5d30;

struct PtrArray_1419f5a90 {
    uint64_t* data;     
    int32_t size;       
    uint32_t sizeAndFlags;  
};

struct PtrArrayOwner_1419f5a90 {
    PtrArray_1419f5a90* array;  
};

extern uint8_t DAT_14382a4d0;
void FUN_1414d7200(void*,PtrArray_1419f5d30*,int32_t);

void FUN_1419f5a90(PtrArrayOwner_1419f5a90* owner, const uint64_t* value)
{
    PtrArray_1419f5a90* array = owner->array;

    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (PtrArray_1419f5d30*)array, 8);

    uint64_t* slot = &array->data[array->size];
    if (slot != 0)
        *slot = *value;
    ++array->size;
}
}   // namespace f4m_1419f5a90

// @f4 0x1419f5b50
namespace f4m_1419f5b50 {
struct PtrArray_1419f5d30;

struct IntArray_1419f5b50 {
    int32_t* data;      
    uint32_t size;      
    uint32_t capacity;  
};

struct FloatHolder_1419f5b50 {
    uint32_t unk00;     
    uint32_t unk04;     
    uint32_t unk08;     
    uint32_t unk0c;     
    uint32_t unk10;     
    uint32_t unk14;     
    uint32_t unk18;     
    uint32_t unk1c;     
    uint32_t value;     
};

extern uint8_t DAT_14382a4d0;
extern float DAT_142cbf224;
void FUN_1414d7200(void*,PtrArray_1419f5d30*,int32_t);

void FUN_1419f5b50(IntArray_1419f5b50* array, uint32_t unused, FloatHolder_1419f5b50* holder)
{
    if (DAT_142cbf224 > *(float*)&holder->value)
    {
        if (array->size == (array->capacity & 0x3fffffff))
            FUN_1414d7200(&DAT_14382a4d0, (PtrArray_1419f5d30*)array, 4);

        array->data[(int64_t)(int32_t)array->size] = holder->value;
        array->size++;
    }
}
}   // namespace f4m_1419f5b50

// @f4 0x1419f5bc0
namespace f4m_1419f5bc0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141962360(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_1419f5bc0(void* self, uint32_t flags) {
    FUN_141962360(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x58);
    }
    return self;
}
}   // namespace f4m_1419f5bc0

// @f4 0x1419f5c10
namespace f4m_1419f5c10 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142df14a8[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * FUN_1419f5c10(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142df14a8);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_1419f5c10

// @f4 0x1419f5c50
namespace f4m_1419f5c50 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142de1458[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * FUN_1419f5c50(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142de1458);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x18));
  }
  return argument1;
}
}   // namespace f4m_1419f5c50

// @f4 0x1419f5c90
namespace f4m_1419f5c90 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one uninitialized element and returns it.
    // src: PC_PDB_2019 0x1419f5c90
    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkgpCgoInternal { 
struct TriangleInfo
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};
} 

template hkgpCgoInternal::TriangleInfo& hkArrayBase<hkgpCgoInternal::TriangleInfo>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace f4m_1419f5c90

// @f4 0x1419f5ce0
namespace f4m_1419f5ce0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

namespace hkgpCgoInternal { struct EdgeInfo; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1419f5ce0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkgpCgoInternal::EdgeInfo*>::_pushBack(hkMemoryAllocator& alloc, hkgpCgoInternal::EdgeInfo* const& t);
}   // namespace f4m_1419f5ce0

// @f4 0x1419f5d30
namespace f4m_1419f5d30 {
struct PtrArray_1419f5d30 {
    void** items;              
    int32_t size;              
    uint32_t sizeAndFlags;     
};

void FUN_1414d7200(void* lock, PtrArray_1419f5d30* array, int32_t itemSize);

void FUN_1419f5d30(PtrArray_1419f5d30* array, void* lock, void** value)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        FUN_1414d7200(lock, array, 8);

    void** slot = &array->items[array->size];
    if (slot != 0)
        *slot = *value;
    ++array->size;
}
}   // namespace f4m_1419f5d30

// @f4 0x1419f5d90
namespace f4m_1419f5d90 {
struct HashSlot_1419f5d90
{
    uint32_t value;
};

struct HashTable_1419f5d90
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_1419f5d90* slot, void* key, HashTable_1419f5d90* table, int capacity, int mode);

HashSlot_1419f5d90* FUN_1419f5d90(HashTable_1419f5d90* table, HashSlot_1419f5d90* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1419f5d90

// @f4 0x1419f5de0
namespace f4m_1419f5de0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1419f5de0 {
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

// src: PC_PDB_2019 0x1419f5de0
template <>
hkResult hkArrayBase<Elem_1419f5de0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1419f5de0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1419f5de0

// @f4 0x1419f5e30
namespace f4m_1419f5e30 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1419f5e30 {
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

// src: PC_PDB_2019 0x1419f5e30
template <>
hkResult hkArrayBase<Elem_1419f5e30>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1419f5e30)));
    }
    return hkResult(0);
}
}   // namespace f4m_1419f5e30

// @f4 0x1419f5e80
namespace f4m_1419f5e80 {
struct HashSlot_1419f5d90;
struct HashTable_1419f5d90;

struct HashSlot_1419f5e80
{
    uint32_t value;
};

struct HashTable_1419f5e80
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_1419f5d90*,void*,HashTable_1419f5d90*,int,int);

HashSlot_1419f5e80* FUN_1419f5e80(HashTable_1419f5e80* table, HashSlot_1419f5e80* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_1419f5d90*)slot, key, (HashTable_1419f5d90*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1419f5e80

// @f4 0x1419f5ed0
namespace f4m_1419f5ed0 {
struct HashSlot_1419f5d90;
struct HashTable_1419f5d90;

struct HashSlot_1419f5ed0
{
    uint32_t value;
};

struct HashTable_1419f5ed0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_1419f5d90*,void*,HashTable_1419f5d90*,int,int);

HashSlot_1419f5ed0* FUN_1419f5ed0(HashTable_1419f5ed0* table, HashSlot_1419f5ed0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_1419f5d90*)slot, key, (HashTable_1419f5d90*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1419f5ed0

// @f4 0x1419f5f20
namespace f4m_1419f5f20 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1419f5f20 {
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

// src: PC_PDB_2019 0x1419f5f20
template <>
hkResult hkArrayBase<Elem_1419f5f20>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1419f5f20)));
    }
    return hkResult(0);
}
}   // namespace f4m_1419f5f20

// @f4 0x1419f5f70
namespace f4m_1419f5f70 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1419f5f70 {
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

// src: PC_PDB_2019 0x1419f5f70
template <>
hkResult hkArrayBase<Elem_1419f5f70>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1419f5f70)));
    }
    return hkResult(0);
}
}   // namespace f4m_1419f5f70

// @f4 0x1419f5fc0
namespace f4m_1419f5fc0 {
struct HashSlot_1419f5d90;
struct HashTable_1419f5d90;

struct HashSlot_1419f5fc0
{
    uint32_t value;
};

struct HashTable_1419f5fc0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_1419f5d90*,void*,HashTable_1419f5d90*,int,int);

HashSlot_1419f5fc0* FUN_1419f5fc0(HashTable_1419f5fc0* table, HashSlot_1419f5fc0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_1419f5d90*)slot, key, (HashTable_1419f5d90*)table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1419f5fc0
