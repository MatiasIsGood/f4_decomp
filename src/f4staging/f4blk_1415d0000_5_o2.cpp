// src/f4staging/f4blk_1415d0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x1415d5050
namespace f4m_1415d5050 {
// src: PC_PDB_2019 0x1415d5050

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct LifoAlloc_1415d5050 {
    uint8_t pad00[0x10];
    int32_t m_elemCap;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

extern "C" void* FUN_141506f20(LifoAlloc_1415d5050* alloc, int32_t size);

struct Elem_1415d5050 {
    uint8_t data[0x60];
};

struct hkLocalArray_1415d5050 {
    Elem_1415d5050* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_1415d5050* m_localMemory;
    int32_t m_initialCapacity;
};

hkLocalArray_1415d5050* FUN_1415d5050(hkLocalArray_1415d5050* self, int32_t capacity) {
    int32_t cap = (capacity > 0x40) ? capacity : 0x40;
    self->m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    self->m_data = nullptr;
    self->m_size = 0;
    self->m_initialCapacity = cap;
    Elem_1415d5050* mem = nullptr;
    if (cap != 0) {
        auto* alloc = static_cast<LifoAlloc_1415d5050*>(TlsGetValue(DAT_145b02960));
        int32_t bytes = (cap * 0x60 + 0x7f) & ~0x7f;
        uint8_t* cur = alloc->m_cur;
        uint8_t* nxt = cur + static_cast<int64_t>(bytes);
        if (bytes <= alloc->m_elemCap && nxt <= alloc->m_end) {
            alloc->m_cur = nxt;
            mem = reinterpret_cast<Elem_1415d5050*>(cur);
        } else {
            mem = static_cast<Elem_1415d5050*>(FUN_141506f20(alloc, bytes));
        }
    }
    self->m_data = mem;
    self->m_localMemory = mem;
    self->m_capacityAndFlags = cap | static_cast<int32_t>(0x80000000u);
    return self;
}
}   // namespace f4m_1415d5050

// @f4 0x1415d50e0
namespace f4m_1415d50e0 {
extern unsigned DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkLifoAllocator
{
public:
    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20

protected:
    void* allocateFromNewSlab(int size);

    friend struct hkcdTreeQueriesStacks;
};


template <class T>
struct hkLocalArray
{
    T* m_data;                      // 0x00
    int m_size;                     // 0x08
    int m_capacityAndFlags;         // 0x0c
    T* m_localMemory;               // 0x10
    int m_initialCapacity;          // 0x18
};

namespace hkcdStaticTree
{
    class DynamicStorage5;

    template <class S>
    struct Tree
    {
        struct Slot { char data[0x30]; };
    };
}

struct hkcdTreeQueriesStacks
{
    template <int N, class Slot>
    struct Dynamic
    {
        Dynamic(int reserve);

        hkLocalArray<Slot> m_stack;
    };
};

// src: PC_PDB_2019 0x1415d50e0
template <>
hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>::Dynamic(int reserve)
{
    int capacity = reserve > 64 ? reserve : 64;
    m_stack.m_capacityAndFlags = 0x80000000;
    m_stack.m_initialCapacity = capacity;
    m_stack.m_data = 0;
    m_stack.m_size = 0;
    void* memory = 0;
    if (capacity != 0)
    {
        hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
        int bytes = (capacity * 48 + 127) & ~127;
        char* p = allocator->cur;
        char* next = p + bytes;
        if (bytes > allocator->slabSize || next > allocator->end)
            memory = allocator->allocateFromNewSlab(bytes);
        else
        {
            allocator->cur = next;
            memory = p;
        }
    }
    m_stack.m_data = (hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot*)memory;
    m_stack.m_localMemory = (hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot*)memory;
    m_stack.m_capacityAndFlags = capacity | 0x80000000;
}
}   // namespace f4m_1415d50e0

// @f4 0x1415d5570
namespace f4m_1415d5570 {
// A fixed-capacity Havok array: elements are stored inline and m_size follows them.
template <typename T, int N>
struct hkFixedInplaceArray
{
    T m_data[N];
    int m_size;

    hkFixedInplaceArray() : m_size(0) {}
};

template <typename A, typename B, int C, int D>
struct hkcdStaticMeshTreeCommonConfig {};

struct hknpCompressedMeshShapeTreeDataRun {};

template <typename Config, typename DataRun>
struct hkcdStaticMeshTree
{
    struct RootToSectionData  // src: PDB 1.10.155
    {
        hkAabb m_aabb;
        hkFixedInplaceArray<unsigned __int64, 128> m_data;
        hkFixedInplaceArray<unsigned __int64, 128> m_leaves;

        RootToSectionData() : m_data(), m_leaves() {}
    };
};

typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>,
                           hknpCompressedMeshShapeTreeDataRun>::RootToSectionData RootToSectionData;

typedef hkArray<RootToSectionData, hkContainerHeapAllocator> RootToSectionArray;

struct RootArrayImpl : RootToSectionArray
{
    RootArrayImpl* FUN_1415d5570(int n);
};

RootArrayImpl* RootArrayImpl::FUN_1415d5570(int n)
{
    m_data = 0;
    m_size = 0;
    m_capacityAndFlags = hkArrayBase<RootToSectionData>::DONT_DEALLOCATE_FLAG;

    hkMemoryAllocator& a = hkContainerHeapAllocator().get(this);
    const int size = n;
    RootToSectionData* p = n ? a._bufAlloc<RootToSectionData>(n) : 0;
    int cap = n ? n : hkArrayBase<RootToSectionData>::DONT_DEALLOCATE_FLAG;
    hkArrayBase<RootToSectionData>::_setDataUnchecked(p, size, cap);
    hkArrayUtil::construct(p, size, hkTrait::IsPodType<RootToSectionData>::type());
    return this;
}
}   // namespace f4m_1415d5570

// @f4 0x1415d5bc0
namespace f4m_1415d5bc0 {
extern "C" uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" void* FUN_141506f20(void* lifo, int32_t alignedBytes);

struct hkLifoAllocator_1415d5bc0 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkLocalArray_1415d5bc0 {
    uint64_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    uint64_t* m_localMemory;
    int32_t m_initialCapacity;

    hkLocalArray_1415d5bc0(int32_t capacity);
};

// Constructs a Havok LIFO-backed local array with the requested initial capacity.
// src: PC_PDB_2019 0x1415d5bc0
hkLocalArray_1415d5bc0::hkLocalArray_1415d5bc0(int32_t capacity)
    : m_data(nullptr)
    , m_size(0)
    , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
    , m_initialCapacity(capacity)
{
    uint64_t* mem = nullptr;
    if (capacity != 0) {
        hkLifoAllocator_1415d5bc0* lifo = static_cast<hkLifoAllocator_1415d5bc0*>(TlsGetValue(DAT_145b02960));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(uint64_t))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<uint64_t*>(cur);
        } else {
            mem = static_cast<uint64_t*>(FUN_141506f20(lifo, alignedBytes));
        }
    }
    m_data = mem;
    m_localMemory = mem;
    m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1415d5bc0

// @f4 0x1415d5c50
namespace f4m_1415d5c50 {
extern unsigned DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkLifoAllocator
{
public:
    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20

protected:
    void* allocateFromNewSlab(int size);

    friend struct hkLocalArraySlotPair_1415d5c50;
};

struct SlotPair_1415d5c50 { char data[0x60]; };

struct hkLocalArraySlotPair_1415d5c50
{
    hkLocalArraySlotPair_1415d5c50(int capacity);

    SlotPair_1415d5c50* m_data;           // 0x00
    int m_size;                             // 0x08
    int m_capacityAndFlags;                 // 0x0c
    SlotPair_1415d5c50* m_localMemory;    // 0x10
    int m_initialCapacity;                  // 0x18
};

// src: PC_PDB_2019 0x1415d5c50
hkLocalArraySlotPair_1415d5c50::hkLocalArraySlotPair_1415d5c50(int capacity)
{
    m_capacityAndFlags = 0x80000000;
    m_initialCapacity = capacity;
    m_data = 0;
    m_size = 0;
    void* memory = 0;
    if (capacity != 0)
    {
        hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
        int bytes = (capacity * (int)sizeof(SlotPair_1415d5c50) + 127) & ~127;
        char* p = allocator->cur;
        char* next = p + bytes;
        if (bytes > allocator->slabSize || next > allocator->end)
            memory = allocator->allocateFromNewSlab(bytes);
        else
        {
            allocator->cur = next;
            memory = p;
        }
    }
    m_data = (SlotPair_1415d5c50*)memory;
    m_localMemory = (SlotPair_1415d5c50*)memory;
    m_capacityAndFlags = capacity | 0x80000000;
}
}   // namespace f4m_1415d5c50

// @f4 0x1415d5cd0
namespace f4m_1415d5cd0 {
extern "C" unsigned int DAT_145b02960;
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned int);

struct LocalArray;

struct hkLifoAllocator
{
    uint8_t pad0[0x10];
    int m_slabSize;
    uint8_t pad14[4];
    char* m_top;
    char* m_end;

    friend LocalArray* FUN_1415d5cd0(LocalArray* self, int capacity);
protected:
    void* allocateFromNewSlab(int size);
};

struct LocalArray
{
    void* m_data;
    int m_size;
    int m_capacity;
    void* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x1415d5cd0
LocalArray* FUN_1415d5cd0(LocalArray* self, int capacity)
{
    self->m_capacity = (int)0x80000000;
    self->m_initialCapacity = capacity;
    self->m_data = nullptr;
    self->m_size = 0;

    void* result = nullptr;
    if (capacity != 0)
    {
        hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
        int bytes = ((capacity * 3) << 4) + 0x7f;
        bytes &= ~0x7f;
        char* top = allocator->m_top;
        char* newTop = top + bytes;
        if (bytes > allocator->m_slabSize || newTop > allocator->m_end)
            result = allocator->allocateFromNewSlab(bytes);
        else
        {
            allocator->m_top = newTop;
            result = top;
        }
    }
    self->m_data = result;
    self->m_localMemory = result;
    self->m_capacity = capacity | (int)0x80000000;
    return self;
}
}   // namespace f4m_1415d5cd0
