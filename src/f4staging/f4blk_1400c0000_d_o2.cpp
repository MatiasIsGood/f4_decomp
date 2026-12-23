// src/f4staging/f4blk_1400c0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1400cd2e0
namespace f4m_1400cd2e0 {
class BGSKeyword;

// A keyword and a flag.  src: PC_PDB_2019 0x1400cd2e0 (BSTTuple<const BGSKeyword*, bool>)
struct Unknown1400cd2e0Tuple {
    Unknown1400cd2e0Tuple(const Unknown1400cd2e0Tuple& other) : first(other.first), second(other.second) {}
    Unknown1400cd2e0Tuple& operator=(const Unknown1400cd2e0Tuple& other)
    {
        if (&other != this) {
            first = other.first;
            second = other.second;
        }
        return *this;
    }

    const BGSKeyword* first;
    bool second;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1400cd2e0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown1400cd2e0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in the array.
class Unknown1400cd2e0Iterator {
public:
    explicit Unknown1400cd2e0Iterator(Unknown1400cd2e0Tuple* item) : item(item) {}
    Unknown1400cd2e0Tuple& operator*() const { return *item; }
    Unknown1400cd2e0Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1400cd2e0Iterator& other) const { return item != other.item; }

    Unknown1400cd2e0Tuple* item;
};

// A BSTArray of the tuples on the heap allocator.
class Unknown1400cd2e0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1400cd2e0Iterator begin() const
    {
        Unknown1400cd2e0Tuple* first = nullptr;
        if (size) {
            first = static_cast<Unknown1400cd2e0Tuple*>(data);
        }
        return Unknown1400cd2e0Iterator(first);
    }
    Unknown1400cd2e0Iterator end() const
    {
        Unknown1400cd2e0Tuple* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown1400cd2e0Tuple*>(data) + size;
        }
        return Unknown1400cd2e0Iterator(last);
    }

    Unknown1400cd2e0Tuple& operator[](uint32_t index) { return static_cast<Unknown1400cd2e0Tuple*>(data)[index]; }
    bool FUN_1400dd3a0(uint32_t auiSize);

    // Copies every tuple of this array into arDestArray; false when arDestArray cannot grow.
    bool FUN_1400cd2e0(Unknown1400cd2e0Array& arDestArray) const;
};

bool Unknown1400cd2e0Array::FUN_1400cd2e0(Unknown1400cd2e0Array& arDestArray) const
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        arDestArray.FUN_1400dd3a0(size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown1400cd2e0Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &arDestArray;
            if (!FUN_141b10f40(&arDestArray, functor, arDestArray.capacity, size, sizeof(Unknown1400cd2e0Tuple))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++] = item;
            } else {
                Unknown1400cd2e0Functor functor;
                functor.vtable = DAT_142c4a948;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(Unknown1400cd2e0Tuple));
                functor.vtable = DAT_142c496c8;
                if (added != 0xffffffff) {
                    new (&arDestArray[added]) Unknown1400cd2e0Tuple(item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_1400cd2e0

// @f4 0x1400cd480
namespace f4m_1400cd480 {
// src: PC_PDB_2019 (SubgraphHandle: one 64-bit handle)
struct SubgraphHandle
{
    // Q14: a user copy assignment (same effect as the implicit one); the implicit one gives the index
    // zero-extension after the buffer select instead of before it.
    SubgraphHandle& operator=(const SubgraphHandle& arRHS)
    {
        uiHandle = arRHS.uiHandle;
        return *this;
    }

    uint64_t uiHandle;
};

struct BSTObjectArenaScrapAlloc
{
    void* pAllocator;
};

// A heap allocator with a local buffer of N bytes, used until the array outgrows it (top bit of the size).
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return (uiAllocSize & 0x80000000) ? static_cast<void*>(cLocalBuffer) : pHeapBuffer; }
    uint32_t QAllocSize() const { return uiAllocSize & 0x7FFFFFFF; }

    uint32_t uiAllocSize;
    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    // Grows the buffer to hold auiCount items.
    bool Reserve(uint32_t auiCount)
    {
        const uint32_t uiCapacity = this->QAllocSize();
        return uiCapacity >= auiCount || BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), uiCapacity, auiCount, sizeof(T));
    }
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        T aItems[N];
        Page* pNext;
    };

    class const_iterator
    {
    public:
        const_iterator(const T* apCurrent, const Page* apPage) : pCurrent(apCurrent), pPage(apPage) {}
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const_iterator& operator++()
        {
            const T* pPageEnd = pPage->aItems + N;
            ++pCurrent;
            if (pCurrent >= pPageEnd) {
                pPage = pPage->pNext;
                if (pPage)
                    pCurrent = pPage->aItems;
            }
            return *this;
        }
        const T& operator*() const { return *pCurrent; }
        const T* pCurrent;
        const Page* pPage;
    };

    const_iterator end() const
    {
        const T* p = reinterpret_cast<const T*>(pCurrAddPos);
        if (pCurr) {
            if (p >= pCurr->aItems + N && pCurr->pNext)
                p = pCurr->pNext->aItems;
        }
        return const_iterator(p, 0);
    }

    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? reinterpret_cast<const T*>(pCurrHeadPos) : 0, pHead);
    }

    template <class A>
    bool CopyTo(BSTArray<T, A>& arDestArray) const;

    Page* pHead;          // +08
    Page** ppTail;        // +10
    Page* pCurr;          // +18
    Page* pAvail;         // +20
    char* pCurrAddPos;    // +28
    char* pCurrHeadPos;   // +30
    unsigned int Size;    // +38
};

// src: PC_PDB_2019 0x1400cd480
template <>
template <>
bool BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::CopyTo<BSTSmallArrayHeapAllocator<8> >(BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= Size)
    {
        uint32_t uiIndex = 0;
        for (const_iterator kIter = begin(), kEnd = end(); kIter != kEnd; ++kIter)
            arDestArray[uiIndex++] = *kIter;
        arDestArray.SetSize(Size);
        bResult = true;
    }
    else if (arDestArray.Reserve(Size))
    {
        uint32_t uiIndex = 0;
        const uint32_t uiDestSize = arDestArray.size;
        for (const_iterator kIter = begin(), kEnd = end(); kIter != kEnd; ++kIter)
        {
            if (uiIndex < uiDestSize)
                arDestArray[uiIndex++] = *kIter;
            else
                arDestArray.Add(*kIter);
        }
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_1400cd480

// @f4 0x1400cdb50
namespace f4m_1400cdb50 {
struct Elem { char pad[0x24]; uint8_t f24; };
uint32_t FUN_1400cdb50(char* self, uint32_t* value, uint32_t start)
{
    uint32_t size = *(uint32_t*)(self + 0x10);
    uint32_t idx = 0xffffffff;
    for (uint32_t i = start; i < size; ++i) {
        if (idx != 0xffffffff) break;
        Elem* e = (Elem*)((void**)(*(void**)self))[i];
        if (e && e->f24 == *value) idx = i;
    }
    return idx;
}
}   // namespace f4m_1400cdb50

// @f4 0x1400cdba0
namespace f4m_1400cdba0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_1400cdba0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1400cdba0

// @f4 0x1400cdbf0
namespace f4m_1400cdbf0 {
struct TESQuest;  // TESQuest

// BSTArray<TESQuest*, BSTArrayHeapAllocator>
struct TESQuestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_1400cdbf0(TESQuestPtrArray& array, TESQuest*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<TESQuest**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1400cdbf0

// @f4 0x1400cdcc0
namespace f4m_1400cdcc0 {
typedef bool (*ArrayElementPredicate)(const void* element, const void* key);

// src: reasoned name; finds the first matching 24-byte element at or after the starting index.
uint32_t FindArrayElementIndex(const BSTArrayHeapAllocator* allocator, const void* key,
                               uint32_t startIndex, const ArrayElementPredicate* predicate)
{
    const uint32_t count = reinterpret_cast<const BSTArrayBase*>(allocator + 1)->size;
    uint32_t match = UINT32_MAX;

    for (uint32_t index = startIndex; index < count && match == UINT32_MAX; ++index) {
        const unsigned char* elements = static_cast<const unsigned char*>(allocator->data);
        if ((*predicate)(elements + static_cast<size_t>(index) * 24, key)) {
            match = index;
        }
    }

    return match;
}
}   // namespace f4m_1400cdcc0

// @f4 0x1400cdd30
namespace f4m_1400cdd30 {
struct E3 { uint32_t a; char p[4]; void* b; uint8_t c; char q[7]; };
uint32_t FUN_1400cdd30(char* self, E3* value, uint32_t start)
{
    uint32_t size = *(uint32_t*)(self + 0x10);
    uint32_t idx = 0xffffffff;
    for (uint32_t i = start; i < size; ++i) {
        if (idx != 0xffffffff) break;
        E3* e = &((E3*)(*(void**)self))[i];
        if (e->a == value->a && e->b == value->b && e->c == value->c) idx = i;
    }
    return idx;
}
}   // namespace f4m_1400cdd30

// @f4 0x1400cdd90
namespace f4m_1400cdd90 {
struct E3 { uint32_t a; char p[4]; void* b; uint8_t c; char q[7]; };
uint32_t FUN_1400cdd90(char* self, E3* value)
{
    uint32_t size = *(uint32_t*)(self + 0x10);
    uint32_t idx = 0xffffffff;
    for (uint32_t i = 0; i < size; ++i) {
        if (idx != 0xffffffff) break;
        E3* e = &((E3*)(*(void**)self))[i];
        if (e->a == value->a && e->b == value->b && e->c == value->c) idx = i;
    }
    return idx;
}
}   // namespace f4m_1400cdd90

// @f4 0x1400cddf0
namespace f4m_1400cddf0 {
class BGSKeyword;

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* QData() const { return static_cast<const T*>(this->data); }
    uint32_t QSize() const { return this->size; }
};

// Binary search of a sorted array: the index of an element equal to arValue, otherwise the index of the first
// element greater than arValue. The result doubles as the found index while the search runs.
// src: PC_PDB_2019 0x1400cddf0
template <class T, class Functor, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& arValue, Functor& arFunctor);

typedef BSTTuple<const BGSKeyword*, bool> KwTuple;
typedef int (&KwCompare)(const KwTuple&, const KwTuple&);

template <>
unsigned int FindFirstGreaterEqualSorted<KwTuple, int(const KwTuple&, const KwTuple&), BSTArrayHeapAllocator, KwTuple>(
    const BSTArray<KwTuple, BSTArrayHeapAllocator>& arArray, const KwTuple& arValue, int (&arFunctor)(const KwTuple&, const KwTuple&))
{
    unsigned int uiResult = (unsigned int)-1;
    int iLow = 0;
    if (arArray.QSize() == 0) {
        uiResult = iLow;
    } else {
        int iHigh = arArray.QSize() - 1;
        while (iLow <= iHigh && uiResult == (unsigned int)-1) {
            unsigned int uiMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = arFunctor(arValue, arArray.QData()[uiMid]);
            if (iCmp > 0) {
                iLow = uiMid + 1;
            } else if (iCmp < 0) {
                iHigh = uiMid - 1;
            } else {
                uiResult = uiMid;
            }
        }
        if (uiResult == (unsigned int)-1) {
            uiResult = iLow;
        }
    }
    return uiResult;
}
}   // namespace f4m_1400cddf0

// @f4 0x1400cde90
namespace f4m_1400cde90 {
class BGSKeyword;

// src: PC_PDB_2019 BSTTuple<BGSKeyword const *,bool>
template <class FirstType, class SecondType>
struct BSTTuple {
    FirstType First;
    SecondType Second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }

    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

typedef BSTTuple<const BGSKeyword*, bool> KeywordFlag;
typedef int CompareKeywordFlags(const KeywordFlag&, const KeywordFlag&);

// src: PC_PDB_2019 0x1400cde90
template <class T, class Compare, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
    const Key& arValue, const Compare& arFunctor, bool& arbFoundExact);

template <>
unsigned int FindFirstGreaterEqualSorted<KeywordFlag, CompareKeywordFlags, BSTArrayHeapAllocator, KeywordFlag>(
    const BSTArray<KeywordFlag, BSTArrayHeapAllocator>& arArray,
    const KeywordFlag& arValue, CompareKeywordFlags& arFunctor, bool& arbFoundExact) {
    arbFoundExact = false;
    int match = -1;
    int lower = 0;
    const unsigned int count = arArray.GetSize();
    if (count == 0) {
        match = lower;
    } else {
        int upper = count - 1;
        while (lower <= upper && match == -1) {
            int middle = lower + ((upper - lower) >> 1);
            int comparison = arFunctor(arValue, arArray[middle]);
            if (comparison > 0) {
                lower = middle + 1;
            } else if (comparison < 0) {
                upper = middle - 1;
            } else {
                match = middle;
                arbFoundExact = true;
            }
        }
        if (match == -1)
            match = lower;
    }

    return match;
}
}   // namespace f4m_1400cde90

// @f4 0x1400cdf30
namespace f4m_1400cdf30 {
class BGSKeyword;

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    T* pData;
    unsigned int uiCapacity;
    uint8_t pad0[4];
    unsigned int uiSize;

    unsigned int size() const { return uiSize; }
    const T& operator[](unsigned int auiIndex) const { return pData[auiIndex]; }
};

// src: PC_PDB_2019 0x1400cdf30
unsigned int FUN_1400cdf30(
    const BSTArray<BSTTuple<const BGSKeyword*, bool>, BSTArrayHeapAllocator>& arArray,
    const BGSKeyword* const& arValue,
    int (&arFunctor)(const BGSKeyword*, const BSTTuple<const BGSKeyword*, bool>&),
    bool& arbFoundExact)
{
    int iFound = -1;
    arbFoundExact = false;

    if (arArray.size() == 0) {
        iFound = 0;
    } else {
        int iLow = 0;
        int iHigh = static_cast<int>(arArray.size()) - 1;

        while (iLow <= iHigh && iFound == -1) {
            int iMid = ((iHigh - iLow) >> 1) + iLow;
            int iComp = arFunctor(arValue, arArray[static_cast<unsigned int>(iMid)]);
            if (iComp > 0) {
                iLow = iMid + 1;
            } else if (iComp < 0) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        }

        if (iFound == -1) {
            iFound = iLow;
        }
    }

    return static_cast<unsigned int>(iFound);
}
}   // namespace f4m_1400cdf30

// @f4 0x1400cdfd0
namespace f4m_1400cdfd0 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }

    const T& operator[](unsigned int index) const {
        const T* elements = static_cast<const T*>(this->data);
        return *(index + elements);
    }
};

class TESQuest;
class BGSRefAlias;
class TESPackage;

// src: PC_PDB_2019 BGSRefAliasInstanceData
struct BGSRefAliasInstanceData {
    TESQuest* pQuest;
    const BGSRefAlias* pAlias;
    const BSTArray<TESPackage*, BSTArrayHeapAllocator>* pInstancedPackagesA;
};

typedef int CompareAliasInstanceData(const BGSRefAliasInstanceData&, const BGSRefAliasInstanceData&);

// src: PC_PDB_2019 0x1400cdfd0
template <class T, class Compare, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
    const Key& arValue, const Compare& arFunctor);

template <>
unsigned int FindFirstGreaterEqualSorted<BGSRefAliasInstanceData, CompareAliasInstanceData,
    BSTArrayHeapAllocator, BGSRefAliasInstanceData>(
    const BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>& arArray,
    const BGSRefAliasInstanceData& arValue, CompareAliasInstanceData& arFunctor) {
    int match = -1;
    int lower = 0;
    const unsigned int count = arArray.GetSize();
    if (count == 0) {
        match = lower;
    } else {
        int upper = count - 1;
        while (lower <= upper && match == -1) {
            unsigned int middle = lower + ((upper - lower) >> 1);
            int comparison = arFunctor(arValue, arArray[middle]);
            if (comparison > 0) {
                lower = middle + 1;
            } else if (comparison < 0) {
                upper = middle - 1;
            } else {
                match = middle;
            }
        }
        if (match == -1)
            match = lower;
    }

    return match;
}
}   // namespace f4m_1400cdfd0
