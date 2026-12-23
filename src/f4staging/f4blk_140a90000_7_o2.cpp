// src/f4staging/f4blk_140a90000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTSmallArrayHeapAllocator_8.h"

// @f4 0x140a97280
namespace f4m_140a97280 {
// src: reasoned name. A pointer-sized item stored in a BSTArray block.
struct PointerSlotItem {
    void* value;
};

// src: reasoned name. An array whose block is at +0.
struct PointerSlotArray {
    PointerSlotItem* data;  // 00
};

// src: reasoned name (one instance of an array template: constructs count copies of the value from the index on,
// as BSTArray does after making room).
void FUN_140a97280(PointerSlotArray* array, uint32_t index, uint32_t count, const PointerSlotItem* value)
{
    PointerSlotItem* slot = array->data + index;
    if (count) {
        uint64_t i = count;
        do {
            new (slot) PointerSlotItem(*value);
            ++slot;
        } while (--i);
    }
}
}   // namespace f4m_140a97280

// @f4 0x140a972b0
namespace f4m_140a972b0 {
// src: reasoned name. A pointer-sized item stored in a BSTArray block.
struct PointerSlotItem {
    void* value;
};

// src: reasoned name. An array whose block is at +0.
struct PointerSlotArray {
    PointerSlotItem* data;  // 00
};

// src: reasoned name (one instance of an array template: constructs count copies of the value from the index on,
// as BSTArray does after making room).
void FUN_140a972b0(PointerSlotArray* array, uint32_t index, uint32_t count, const PointerSlotItem* value)
{
    PointerSlotItem* slot = array->data + index;
    if (count) {
        uint64_t i = count;
        do {
            new (slot) PointerSlotItem(*value);
            ++slot;
        } while (--i);
    }
}
}   // namespace f4m_140a972b0

// @f4 0x140a972e0
namespace f4m_140a972e0 {
// src: reasoned name. A pointer-sized item stored in a BSTArray block.
struct PointerSlotItem {
    void* value;
};

// src: reasoned name. An array whose block is at +0.
struct PointerSlotArray {
    PointerSlotItem* data;  // 00
};

// src: reasoned name (one instance of an array template: constructs count copies of the value from the index on,
// as BSTArray does after making room).
void FUN_140a972e0(PointerSlotArray* array, uint32_t index, uint32_t count, const PointerSlotItem* value)
{
    PointerSlotItem* slot = array->data + index;
    if (count) {
        uint64_t i = count;
        do {
            new (slot) PointerSlotItem(*value);
            ++slot;
        } while (--i);
    }
}
}   // namespace f4m_140a972e0

// @f4 0x140a97310
namespace f4m_140a97310 {
// src: reasoned name. A pointer-sized item stored in a BSTArray block.
struct PointerSlotItem {
    void* value;
};

// src: reasoned name. An array whose block is at +0.
struct PointerSlotArray {
    PointerSlotItem* data;  // 00
};

// src: reasoned name (one instance of an array template: constructs count copies of the value from the index on,
// as BSTArray does after making room).
void FUN_140a97310(PointerSlotArray* array, uint32_t index, uint32_t count, const PointerSlotItem* value)
{
    PointerSlotItem* slot = array->data + index;
    if (count) {
        uint64_t i = count;
        do {
            new (slot) PointerSlotItem(*value);
            ++slot;
        } while (--i);
    }
}
}   // namespace f4m_140a97310

// @f4 0x140a97340
namespace f4m_140a97340 {
class BGSInventoryItem {
public:
    class Stack;
};
class ScrapHeap;
template<class T, unsigned N>
class BSTSmallArray {
public:
    BSTSmallArray(const BSTSmallArray&);
private:
    unsigned capacityAndFlags;
    union { T* heap; T local[N]; };
    unsigned size;
};
typedef BSTSmallArray<unsigned short, 4> StackIndices;
extern void FUN_140a9a000(StackIndices*, const StackIndices&) throw();
template<>
inline StackIndices::BSTSmallArray(const StackIndices& other) { FUN_140a9a000(this, other); }

template<class A, class B>
struct BSTTuple {
    A first;
    B second;
};
typedef BSTTuple<const BGSInventoryItem::Stack*, StackIndices> StackEntry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x140a97340
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

template void BSTArray<StackEntry, BSScrapArrayAllocator>::ConstructItems<const StackEntry&>(
    unsigned, unsigned, const StackEntry&);
}   // namespace f4m_140a97340

// @f4 0x140a973a0
namespace f4m_140a973a0 {
class BSFixedStringCS {
    const char* data;
};

class InventoryItemDisplayData;
extern InventoryItemDisplayData* FUN_140aece30(InventoryItemDisplayData*, const InventoryItemDisplayData&) throw();

class InventoryItemDisplayData {
public:
    InventoryItemDisplayData(const InventoryItemDisplayData& other) throw() { FUN_140aece30(this, other); }
private:
    BSFixedStringCS itemName;
    unsigned itemCount;
    unsigned equipState;
    unsigned filterFlag;
    bool isLegendary;
    bool isFavorite;
    bool isTaggedForSearch;
    bool isBetterThanEquippedItem;
};

template <unsigned int Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };

    void* GetData() {
        return (capacity & 0x80000000u) ? local : heap;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

typedef BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120> > InventoryArray;

template <>
template <>
// src: PC_PDB_2019 0x140a973a0
void InventoryArray::ConstructItems<const InventoryItemDisplayData&>(
    unsigned aiStartIndex, unsigned aiCount, const InventoryItemDisplayData& aP0)
{
    InventoryItemDisplayData* next = static_cast<InventoryItemDisplayData*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) InventoryItemDisplayData(aP0);
}
}   // namespace f4m_140a973a0

// @f4 0x140a97400
namespace f4m_140a97400 {
class InventoryInterface {
public:
    struct Handle {
        unsigned id;
        void FUN_1401a3480(const Handle&) throw();
    };
};

struct StackIndices {
    unsigned capacity;
    union {
        unsigned char local[4];
        unsigned char* heap;
    };
    BSTArrayBase base;
    void FUN_140a97480(StackIndices&) const throw();
};
void FUN_141b10d00(BSTArrayBase*) throw();

class InventoryUserUIInterfaceEntry {
    InventoryInterface::Handle invHandle;
    StackIndices stackIndex;
public:
    InventoryUserUIInterfaceEntry(const InventoryUserUIInterfaceEntry& entry) {
        invHandle.FUN_1401a3480(entry.invHandle);
        stackIndex.capacity = 0x80000000u;
        FUN_141b10d00(&stackIndex.base);
        entry.stackIndex.FUN_140a97480(stackIndex);
    }
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140a97400
void BSTArray<InventoryUserUIInterfaceEntry>::ConstructItems<const InventoryUserUIInterfaceEntry&>(
    unsigned aiStartIndex, unsigned aiCount, const InventoryUserUIInterfaceEntry& aP0)
{
    InventoryUserUIInterfaceEntry* next = static_cast<InventoryUserUIInterfaceEntry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) InventoryUserUIInterfaceEntry(aP0);
}
}   // namespace f4m_140a97400

// @f4 0x140a97600
namespace f4m_140a97600 {
class BSFixedStringCS
{
public:
    BSFixedStringCS& operator=(const BSFixedStringCS& arOther);

private:
    const char* pData;
};

class InventoryItemDisplayData
{
public:
    BSFixedStringCS itemName;  // 0x00
    uint32_t uiItemCount;      // 0x08
    uint32_t uiEquipState;     // 0x0C
    uint32_t uiFilterFlag;     // 0x10
    bool bLegendary;           // 0x14
    bool bFavorite;            // 0x15
    bool bTaggedForSearch;     // 0x16
    bool bBetterThanEquipped;  // 0x17
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t QCapacity() const { return uiCapacity; }

    const void* QBuffer() const
    {
        return bLocal ? static_cast<const void*>(localBuffer) : pHeapBuffer;
    }

    void* QBuffer()
    {
        return bLocal ? static_cast<void*>(localBuffer) : pHeapBuffer;
    }

private:
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union
    {
        void* pHeapBuffer;
        char localBuffer[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}

        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }

        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }

        const T* pCurrent;
    };

    const_iterator begin() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::QBuffer()));
    }

    const_iterator end() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::QBuffer()) + size);
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::QBuffer())[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140a97600
template <>
template <>
bool BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120> >::CopyTo<
    InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120> >(
        BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size) {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    } else {
        const uint32_t uiCapacity = arDestArray.QCapacity();
        if (uiCapacity >= size ||
            arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120> >(&arDestArray),
                                      uiCapacity, size, sizeof(InventoryItemDisplayData))) {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (auto& rItem : *this) {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140a97600

// @f4 0x140a978b0
namespace f4m_140a978b0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a978b0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a978b0

// @f4 0x140a97900
namespace f4m_140a97900 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a97900(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97900

// @f4 0x140a97950
namespace f4m_140a97950 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a97950(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97950

// @f4 0x140a979a0
namespace f4m_140a979a0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a979a0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a979a0

// @f4 0x140a979f0
namespace f4m_140a979f0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a979f0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a979f0

// @f4 0x140a97a40
namespace f4m_140a97a40 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a97a40(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97a40

// @f4 0x140a97a90
namespace f4m_140a97a90 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a97a90(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97a90

// @f4 0x140a97ae0
namespace f4m_140a97ae0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a97ae0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97ae0

// @f4 0x140a97b30
namespace f4m_140a97b30 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a97b30(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97b30

// @f4 0x140a97b80
namespace f4m_140a97b80 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a97b80(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97b80

// @f4 0x140a97bd0
namespace f4m_140a97bd0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a97bd0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97bd0

// @f4 0x140a97c20
namespace f4m_140a97c20 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a97c20(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97c20

// @f4 0x140a97c70
namespace f4m_140a97c70 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a97c70(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97c70

// @f4 0x140a97cc0
namespace f4m_140a97cc0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a97cc0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97cc0

// @f4 0x140a97d10
namespace f4m_140a97d10 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a97d10(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97d10

// @f4 0x140a97d60
namespace f4m_140a97d60 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a97d60(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97d60

// @f4 0x140a97db0
namespace f4m_140a97db0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a97db0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97db0

// @f4 0x140a97e00
namespace f4m_140a97e00 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a97e00(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97e00

// @f4 0x140a97e50
namespace f4m_140a97e50 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a97e50(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97e50

// @f4 0x140a97ea0
namespace f4m_140a97ea0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a97ea0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97ea0

// @f4 0x140a97ef0
namespace f4m_140a97ef0 {
// Strict ordering comparator used by QuickSort and the sorted array searches.  src: PC_PDB_2019 (class key)
template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& arLeft, const T& arRight) const
    {
        if (arLeft > arRight)
            return 1;
        if (arRight > arLeft)
            return -1;
        return 0;
    }
};

template <class T, class SortFunctor, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& arValue, const SortFunctor& arFunctor);

// src: PC_PDB_2019 0x140a97ef0
template <>
unsigned int FindFirstGreaterEqualSorted<unsigned short, ArrayQuickSortFunctor<unsigned short>, BSTSmallArrayHeapAllocator<8>, unsigned short>(
    const BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >& arArray,
    const unsigned short& arValue,
    const ArrayQuickSortFunctor<unsigned short>& arFunctor)
{
    int iResult = -1;
    int iLow = 0;
    unsigned int uiSize = arArray.size;
    if (!uiSize)
    {
        iResult = iLow;
    }
    else
    {
        // Q14: binding the loop bounds to inner locals before the binary search keeps iResult in r8d and the buffer in r10.
        int iMin = iLow;
        int iMax = uiSize - 1;
        while (iMin <= iMax && iResult == -1)
        {
            int iMid = iMin + ((iMax - iMin) >> 1);
            const unsigned short* pBuffer = (*reinterpret_cast<const uint32_t*>(arArray.ExtendedBuffer) & 0x80000000u)
                ? reinterpret_cast<const unsigned short*>(arArray.ExtendedBuffer + 8)
                : *reinterpret_cast<const unsigned short* const*>(arArray.ExtendedBuffer + 8);
            int iCmp = arFunctor(arValue, pBuffer[static_cast<unsigned int>(iMid)]);
            if (iCmp < 0)
                iMax = iMid - 1;
            else if (iCmp > 0)
                iMin = iMid + 1;
            else
                iResult = iMid;
        }
        if (iResult == -1)
            iResult = iMin;
    }
    return iResult;
}
}   // namespace f4m_140a97ef0

// @f4 0x140a97f80
namespace f4m_140a97f80 {
// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    const void* GetData() const {
        return (uiCapacity & 0x80000000u) ? static_cast<const void*>(&kData) : kData.pHeapBuffer;
    }

    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    } kData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(this->GetData())[index];
    }
};

template <class T>
struct ArrayQuickSortFunctor {
    int operator()(const T& left, const T& right) const {
        if (left > right)
            return 1;
        if (right > left)
            return -1;
        return 0;
    }
};

// src: PC_PDB_2019 0x140a97f80
template <class T, class Functor, class Allocator, class V>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const V& arValue,
                                         const Functor& arFunctor, bool& arbFoundExact)
{
    unsigned int found = 0xffffffffu;
    arbFoundExact = false;
    if (!arArray.size) {
        found = 0;
    } else {
        int low = 0;
        int high = arArray.size - 1;
        while (low <= high && found == 0xffffffffu) {
            int mid = low + ((high - low) >> 1);
            int comparison = arFunctor(arValue, arArray[mid]);
            if (comparison < 0)
                high = mid - 1;
            else if (comparison > 0)
                low = mid + 1;
            else {
                found = mid;
                arbFoundExact = true;
            }
        }
        if (found == 0xffffffffu)
            found = low;
    }
    return found;
}

template unsigned int FindFirstGreaterEqualSorted<unsigned short, ArrayQuickSortFunctor<unsigned short>,
    BSTSmallArrayHeapAllocator<8>, unsigned short>(const BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >&,
    const unsigned short&, const ArrayQuickSortFunctor<unsigned short>&, bool&);
}   // namespace f4m_140a97f80
