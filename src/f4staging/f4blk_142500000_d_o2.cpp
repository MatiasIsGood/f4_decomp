// src/f4staging/f4blk_142500000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <algorithm>
#include <cstdint>
#include "MemoryManager.h"

// @f4 0x14250d080
namespace f4m_14250d080 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t aIndex) { return ((T*)this->data)[aIndex]; }
};

template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& a, const T& b) const
    {
        if (a > b)
            return 1;
        if (b > a)
            return -1;
        return 0;
    }
};

// src: PC_PDB_2019 0x14250d080
template <class T, class Functor, class Allocator>
void ArrayBuildHeap(BSTArray<T, Allocator>& arArray, unsigned int auiStart, unsigned int auiEnd, const Functor& arFunctor)
{
    unsigned int uiRoot = auiStart;
    unsigned int uiChild = auiStart * 2 + 1;
    T tValue = arArray[auiStart];
    while (uiChild < auiEnd)
    {
        if (uiChild + 1 < auiEnd && arFunctor(arArray[uiChild], arArray[uiChild + 1]) < 0)
            ++uiChild;
        if (arFunctor(arArray[uiChild], tValue) < 0)
            break;
        arArray[uiRoot] = arArray[uiChild];
        uiRoot = uiChild;
        uiChild = uiChild * 2 + 1;
    }
    arArray[uiRoot] = tValue;
}

template void ArrayBuildHeap<unsigned short, ArrayQuickSortFunctor<unsigned short>, BSTArrayHeapAllocator>(BSTArray<unsigned short, BSTArrayHeapAllocator>&, unsigned int, unsigned int, const ArrayQuickSortFunctor<unsigned short>&);
}   // namespace f4m_14250d080

// @f4 0x14250d900
namespace f4m_14250d900 {
struct Heap_14250d900 {
    char pad[8];
    uint16_t* items;
    char pad2[8];
    uint32_t count;
};
void FUN_14250cfd0(Heap_14250d900* heap, int start, int end, void* cmp);

static inline void Swap_14250d900(uint16_t& a, uint16_t& b) { uint16_t t = a; a = b; b = t; }

void FUN_14250d900(Heap_14250d900* heap, void* cmp)
{
    uint32_t n = heap->count;
    if (n > 1) {
        for (int i = (int)(n >> 1) - 1; i >= 0; --i)
            FUN_14250cfd0(heap, i, heap->count, cmp);
        for (int last = heap->count - 1; last > 0; --last) {
            uint16_t* d = heap->items;
            Swap_14250d900(d[0], d[last]);
            FUN_14250cfd0(heap, 0, last, cmp);
        }
    }
}
}   // namespace f4m_14250d900

// @f4 0x14250d9b0
namespace f4m_14250d9b0 {
struct Comparison;
struct IndexArray
{
    uint16_t* entries;
    size_t capacity;
    uint32_t count;

    void FUN_14250d9b0(const Comparison& compare);
};

void FUN_14250d080(IndexArray* array, int32_t root, uint32_t limit, const Comparison& compare);

void IndexArray::FUN_14250d9b0(const Comparison& compare)
{
    const uint32_t size = count;
    if (size > 1)
    {
        for (int32_t root = (size >> 1) - 1; root >= 0; --root)
            FUN_14250d080(this, root, count, compare);

        for (int32_t last = count - 1; last > 0; --last)
        {
            uint16_t* values = entries;
            std::swap(values[0], values[last]);
            FUN_14250d080(this, 0, last, compare);
        }
    }
}
}   // namespace f4m_14250d9b0

// @f4 0x14250da50
namespace f4m_14250da50 {
// src: PC_PDB_2019 0x14250da50

class BSScrapArrayAllocator {
public:
    void* pAllocator;  // +0x00
    void* data;        // +0x08
    uint32_t capacity; // +0x10
};

template <typename T, class Allocator = BSScrapArrayAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t i) {
        return static_cast<T*>(this->data)[i];
    }
    const T& operator[](uint32_t i) const {
        return static_cast<const T*>(this->data)[i];
    }
};

static inline int CompareU16(const uint16_t& a, const uint16_t& b) {
    if (a > b)
        return 1;
    if (b > a)
        return -1;
    return 0;
}

void FUN_14250da50(BSTArray<uint16_t, BSScrapArrayAllocator>& aArray) {
    uint32_t count = aArray.size;
    if (count <= 1)
        return;

    for (int32_t i = static_cast<int32_t>(count >> 1) - 1; i >= 0; --i) {
        uint32_t n = aArray.size;
        uint32_t hole = static_cast<uint32_t>(i);
        uint16_t val = aArray[i];
        uint32_t child = static_cast<uint32_t>(i * 2 + 1);
        while (child < n) {
            if (child + 1 < n) {
                if (CompareU16(aArray[child], aArray[child + 1]) < 0) {
                    child = child + 1;
                }
            }
            if (CompareU16(aArray[child], val) < 0)
                break;
            aArray[hole] = aArray[child];
            hole = child;
            child = child * 2 + 1;
        }
        aArray[hole] = val;
    }

    for (int32_t end = static_cast<int32_t>(aArray.size) - 1; end > 0; --end) {
        uint16_t& last = aArray[end];
        uint16_t& first = aArray[0];
        uint16_t tmp = first;
        first = last;
        last = tmp;

        uint32_t hole = 0;
        uint32_t child = 1;
        uint16_t val = aArray[0];
        while (child < static_cast<uint32_t>(end)) {
            if (child + 1 < static_cast<uint32_t>(end)) {
                if (CompareU16(aArray[child], aArray[child + 1]) < 0) {
                    child = child + 1;
                }
            }
            if (CompareU16(aArray[child], val) < 0)
                break;
            aArray[hole] = aArray[child];
            hole = child;
            child = child * 2 + 1;
        }
        aArray[hole] = val;
    }
}
}   // namespace f4m_14250da50

// @f4 0x14250dc10
namespace f4m_14250dc10 {
// src: PC_PDB_2019 0x14250dc10

template <typename T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t i) {
        return static_cast<T*>(this->data)[i];
    }
    const T& operator[](uint32_t i) const {
        return static_cast<const T*>(this->data)[i];
    }
};

static inline int CompareU16(const uint16_t& a, const uint16_t& b) {
    if (a > b)
        return 1;
    if (b > a)
        return -1;
    return 0;
}

void FUN_14250dc10(BSTArray<uint16_t, BSTArrayHeapAllocator>& aArray) {
    uint32_t count = aArray.size;
    if (count <= 1)
        return;

    for (int32_t i = static_cast<int32_t>(count >> 1) - 1; i >= 0; --i) {
        uint32_t n = aArray.size;
        uint32_t hole = static_cast<uint32_t>(i);
        uint16_t val = aArray[i];
        uint32_t child = static_cast<uint32_t>(i * 2 + 1);
        while (child < n) {
            if (child + 1 < n) {
                if (CompareU16(aArray[child], aArray[child + 1]) < 0) {
                    child = child + 1;
                }
            }
            if (CompareU16(aArray[child], val) < 0)
                break;
            aArray[hole] = aArray[child];
            hole = child;
            child = child * 2 + 1;
        }
        aArray[hole] = val;
    }

    for (int32_t end = static_cast<int32_t>(aArray.size) - 1; end > 0; --end) {
        uint16_t& last = aArray[end];
        uint16_t& first = aArray[0];
        uint16_t tmp = first;
        first = last;
        last = tmp;

        uint32_t hole = 0;
        uint32_t child = 1;
        uint16_t val = aArray[0];
        while (child < static_cast<uint32_t>(end)) {
            if (child + 1 < static_cast<uint32_t>(end)) {
                if (CompareU16(aArray[child], aArray[child + 1]) < 0) {
                    child = child + 1;
                }
            }
            if (CompareU16(aArray[child], val) < 0)
                break;
            aArray[hole] = aArray[child];
            hole = child;
            child = child * 2 + 1;
        }
        aArray[hole] = val;
    }
}
}   // namespace f4m_14250dc10

// @f4 0x14250dda0
namespace f4m_14250dda0 {
// src: REASONED reports whether an entry has a matching key.
bool ContainsWordKeyAt0Stride2(const BSTArrayHeapAllocator* entries, const uint16_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}
}   // namespace f4m_14250dda0

// @f4 0x14250de00
namespace f4m_14250de00 {
// src: REASONED reports whether an entry has a matching key.
bool ContainsWordKeyAt0Stride2_14250de00(const BSTArrayHeapAllocator* entries, const uint16_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}
}   // namespace f4m_14250de00

// @f4 0x14250de60
namespace f4m_14250de60 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    uint8_t pad8[0x8];
    int m10;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(int);
    virtual void vf5();
    virtual void* vf6(int);
};

bool FUN_14250de60(Object2* apArg1, Object* apArg2)
{
    int value = apArg2->m10;
    apArg1->vf4(value);
    unsigned __int64 value6 = value;
    if (value != 0)
    {
        unsigned __int64 cur = 0;
        unsigned __int64 cur2 = (unsigned int)value;
        do
        {
            apArg1->vf6((*(unsigned short*)((uint8_t*)apArg2->m0 + cur)));
            cur = cur + 2;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
        value6 = cur2;
    }
    return true;
}
}   // namespace f4m_14250de60

// @f4 0x14250dee0
namespace f4m_14250dee0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* allocator, void* state);
void FUN_141b10fc0(void* allocator);
void FUN_141b11250(void* array);

struct Element_14250dee0 : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct ArrayHeader_14250dee0
{
    int32_t count;              
    int32_t unk04;              
};

void* FUN_14250dee0(Element_14250dee0* elements, uint32_t flags)
{
    if ((flags & 2) != 0)
    {
        int32_t count = ((ArrayHeader_14250dee0*)elements)[-1].count;
        Element_14250dee0* element = elements + count;
        ArrayHeader_14250dee0* header = &((ArrayHeader_14250dee0*)elements)[-1];
        while (--count >= 0)
        {
            --element;
            if (element->data != 0)
            {
                element->Deallocate();
                element->size = 0;
            }
            FUN_141b10fc0(&element->size);
            FUN_141b11250(element);
        }
        if ((flags & 1) != 0)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(header, false);
        }
        return header;
    }
    Element_14250dee0* element = elements;
    if (element->data != 0)
    {
        element->Deallocate();
        element->size = 0;
    }
    FUN_141b10fc0(&element->size);
    FUN_141b11250(element);
    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(element, false);
    }
    return element;
}
}   // namespace f4m_14250dee0
