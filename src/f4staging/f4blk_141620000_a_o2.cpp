// src/f4staging/f4blk_141620000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include "BSFixedString.h"
#include <new>

// @f4 0x14162a0a0
namespace f4m_14162a0a0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14162a0a0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool FUN_141b10f40(BSTArrayBase* base, Unknown14162a0a0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

namespace BShkbUtils {
    // A saved hkVector4.  src: PC_PDB_2019 BShkbUtils::SavedLookAtModifierBoneData (field type)
    struct SavedHavokVectorData {
        float x;
        float y;
        float z;
        float w;
    };

    // A saved hkQuaternion.  src: PC_PDB_2019 BShkbUtils::SavedLookAtModifierBoneData (field type)
    struct SavedHavokQuaternionData {
        float x;
        float y;
        float z;
        float w;
    };

    // A saved hkQsTransform: translation, rotation and scale.  src: PC_PDB_2019 (field type)
    struct SavedHavokQsTransformData {
        SavedHavokVectorData Translation;
        SavedHavokQuaternionData Rotation;
        SavedHavokVectorData Scale;
    };

    // The saved state of one look-at bone.  src: PC_PDB_2019 BShkbUtils::SavedLookAtModifierBoneData
    struct SavedLookAtModifierBoneData {
        SavedHavokVectorData CurrentFwdAxisLS;
        SavedHavokQuaternionData CurrentRotMS;
        float fCurrentGain;
        float fDefaultOffsetFwd;
        float fDefaultOffsetVert;
        SavedHavokQsTransformData CustomRefTransformMS;
        SavedHavokQsTransformData CustomRefTransformLS;
        float fCustomOffsetFwd;
        float fCustomOffsetVert;
        SavedHavokQsTransformData CurrentRefTransformMS;
        SavedHavokQsTransformData CurrentRefTransformLS;
        float fCurrentOffsetFwd;
        float fCurrentOffsetVert;
    };
}

// A position in the array.
template <class T>
class Unknown14162a0a0Iterator {
public:
    explicit Unknown14162a0a0Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown14162a0a0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown14162a0a0Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray<BShkbUtils::SavedLookAtModifierBoneData, BSScrapArrayAllocator>.  src: PC_PDB_2019 0x14162a0a0
class Unknown14162a0a0 : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    typedef BShkbUtils::SavedLookAtModifierBoneData Item;

    Item* Data() const { return static_cast<Item*>(pBuffer); }

    Unknown14162a0a0Iterator<const Item> begin() const
    {
        const Item* first = nullptr;
        if (size) {
            first = Data();
        }
        return Unknown14162a0a0Iterator<const Item>(first);
    }
    Unknown14162a0a0Iterator<const Item> end() const
    {
        const Item* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = Data() + size;
        }
        return Unknown14162a0a0Iterator<const Item>(last);
    }

    void Add(const Item& item)
    {
        Unknown14162a0a0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(Item));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            FUN_141629ea0(index, 1, item);
        }
    }

    // BSTArray::SetSize.  src: f4decomp_symbols.json
    bool FUN_141647460(uint32_t count);

    // CopyTo: copies every item into arDestArray, growing it when it is shorter.  src: PC_PDB_2019 0x14162a0a0
    bool FUN_14162a0a0(Unknown14162a0a0& arDestArray) const;

private:
    // Copy-constructs count items from item at index.  src: f4decomp_symbols.json (BSTArray::ConstructItems)
    void FUN_141629ea0(uint32_t index, uint32_t count, const Item& item);
};

bool Unknown14162a0a0::FUN_14162a0a0(Unknown14162a0a0& arDestArray) const
{
    if (arDestArray.size >= size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            arDestArray.Data()[i++] = item;
        }
        arDestArray.FUN_141647460(size);
        return true;
    }
    if (arDestArray.uiAllocSize < size) {
        Unknown14162a0a0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &arDestArray;
        if (!FUN_141b10f40(&arDestArray, functor, arDestArray.uiAllocSize, size, sizeof(Item))) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = arDestArray.size;
    for (auto& item : *this) {
        if (i < count) {
            arDestArray.Data()[i++] = item;
        } else {
            arDestArray.Add(item);
        }
    }
    return true;
}
}   // namespace f4m_14162a0a0

// @f4 0x14162a3b0
namespace f4m_14162a3b0 {
class hkbBehaviorGraph;

template <class T>
struct BSTSmartPointerHavokRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>; operator= is out of line, 0x1416391f0)
template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS);

    T* pPtr;
};

// src: PC_PDB_2019 (LoadedBehavior: the loaded behavior graph)
struct LoadedBehavior
{
    BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount> spBehaviorGraph;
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

// src: PC_PDB_2019 0x14162a3b0
template <>
template <>
bool BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::CopyTo<BSTSmallArrayHeapAllocator<8> >(BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8> >& arDestArray) const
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
}   // namespace f4m_14162a3b0

// @f4 0x14162a600
namespace f4m_14162a600 {
namespace BShkbAnimationGraph {
struct PushediStateInfo {
    uint64_t state;
    uint32_t priority;
    uint32_t pad10;
};
}

struct BSTTupleIntPushediStateInfo {
    int First;
    uint8_t pad04[4];
    BShkbAnimationGraph::PushediStateInfo Second;
};

namespace {
struct iStateComparison {
};
}

struct StateInfoArray {
    uint32_t capacityAndFlags;   // 0x00
    uint32_t pad04;              // 0x04
    uint8_t data[8];             // 0x08
    uint32_t pad10[4];           // 0x10
    uint32_t size;               // 0x20
    uint32_t pad24;              // 0x24
};

// src: PC_PDB_2019 0x14162a600
unsigned int Find(StateInfoArray const& arArray, BSTTupleIntPushediStateInfo const& arValue, unsigned int aiStartIndex, iStateComparison const& arFunctor)
{
    unsigned int result = 0xffffffffu;
    for (unsigned int index = aiStartIndex; index < arArray.size && result == 0xffffffffu; ++index) {
        BSTTupleIntPushediStateInfo* entries = (arArray.capacityAndFlags & 0x80000000u) ? (BSTTupleIntPushediStateInfo*)((uint8_t*)&arArray + 8) : *(BSTTupleIntPushediStateInfo**)((uint8_t*)&arArray + 8);
        const BSTTupleIntPushediStateInfo& item = entries[index];
        if (item.First == arValue.First && item.Second.priority == arValue.Second.priority && item.Second.state == arValue.Second.state)
            result = index;
    }
    return result;
}
}   // namespace f4m_14162a600

// @f4 0x14162a680
namespace f4m_14162a680 {
struct Entry
{
    uint64_t first;
    uint64_t second;
};

struct Container
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

struct SearchValue
{
    uint64_t first;
    uint64_t second;
};

int FUN_14162a680(Container* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    while (startIndex < count)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].first == target->first &&
            object->entries[startIndex].second == target->second)
            result = (int)startIndex;
        ++startIndex;
    }
    return result;
}
}   // namespace f4m_14162a680

// @f4 0x14162a6e0
namespace f4m_14162a6e0 {
struct Key_14162a6e0
{
    uint64_t a;
    uint64_t b;
};

struct KeyArray_14162a6e0
{
    char pad00[8];
    Key_14162a6e0* data;        // 0x08
    char pad10[8];
    uint32_t size;              // 0x18

    uint32_t FUN_14162a6e0(const Key_14162a6e0* key);
};

uint32_t KeyArray_14162a6e0::FUN_14162a6e0(const Key_14162a6e0* key)
{
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < size && found == 0xffffffff; ++i)
    {
        if (data[i].a == key->a && data[i].b == key->b)
            found = i;
    }
    return found;
}
}   // namespace f4m_14162a6e0

// @f4 0x14162a740
namespace f4m_14162a740 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_14162a740(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14162a740

// @f4 0x14162a790
namespace f4m_14162a790 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_14162a790(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14162a790

// @f4 0x14162a7e0
namespace f4m_14162a7e0 {
struct PushediStateInfo
{
    uint64_t stateData[2];
};

struct StateTuple
{
    int First;
    PushediStateInfo Second;
};

template <unsigned Bytes>
class BSTSmallArrayHeapAllocator
{
protected:
    const void* GetData() const
    {
        return capacityAndFlags & 0x80000000u ? inlineStorage : data;
    }

private:
    uint32_t capacityAndFlags;
    union
    {
        uint8_t inlineStorage[Bytes];
        void* data;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(this->GetData())[index];
    }
};

struct iStateReverseSortingFunctor
{
    int operator()(const StateTuple& left, const StateTuple& right) const
    {
        if (left.First < right.First)
            return 1;
        if (right.First >= left.First)
            return 0;
        return -1;
    }
};

unsigned int FUN_14162a7e0(
    const BSTArray<StateTuple, BSTSmallArrayHeapAllocator<24> >& array,
    const StateTuple& value, const iStateReverseSortingFunctor& compare)
{
    unsigned int found = 0xffffffffu;
    if (array.size == 0) {
        found = 0;
    } else {
        int low = 0;
        int high = static_cast<int>(array.size) - 1;
        while (low <= high && found == 0xffffffffu) {
            const int middle = low + ((high - low) >> 1);
            const int result = compare(value, array[middle]);
            if (result < 0)
                high = middle - 1;
            else if (result > 0)
                low = middle + 1;
            else
                found = static_cast<unsigned int>(middle);
        }
        if (found == 0xffffffffu)
            found = static_cast<unsigned int>(low);
    }
    return found;
}
}   // namespace f4m_14162a7e0

// @f4 0x14162a870
namespace f4m_14162a870 {
// src: PC_PDB_2019 0x14162a870
// Binary search (FindFirstGreaterEqualSorted) over a reverse-sorted small array of iState entries.

struct PushediStateInfo
{
    uint64_t field00;
    uint64_t field08;
};

struct StateTuple
{
    int First;
    int pad04;
    PushediStateInfo Second;
};

struct SmallStateArray
{
    uint32_t uiCapacityAndFlags;
    uint32_t pad04;
    union
    {
        StateTuple* pHeap;
        uint8_t kLocal[24];
    };
    uint32_t uiSize;

    const StateTuple* GetData() const
    {
        return (uiCapacityAndFlags & 0x80000000u)
            ? reinterpret_cast<const StateTuple*>(kLocal)
            : pHeap;
    }

    const StateTuple& operator[](uint32_t i) const
    {
        return GetData()[i];
    }
};

struct iStateReverseSortingFunctor
{
    int operator()(const StateTuple& a, const StateTuple& b) const
    {
        if (a.First < b.First)
            return 1;
        if (b.First >= a.First)
            return 0;
        return -1;
    }
};

unsigned int FUN_14162a870(const SmallStateArray& arArray, const StateTuple& arValue, const iStateReverseSortingFunctor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iFound = -1;
    int iLow = 0;
    if (arArray.uiSize == 0) {
        iFound = iLow;
    } else {
        int iHigh = static_cast<int>(arArray.uiSize) - 1;
        while (iLow <= iHigh && iFound == -1) {
            const int iMid = iLow + ((iHigh - iLow) >> 1);
            const int iCmp = arFunctor(arValue, arArray[iMid]);
            if (iCmp < 0)
                iHigh = iMid - 1;
            else if (iCmp > 0)
                iLow = iMid + 1;
            else {
                iFound = iMid;
                arbFoundExact = true;
            }
        }
        if (iFound == -1)
            iFound = iLow;
    }
    return iFound;
}
}   // namespace f4m_14162a870

// @f4 0x14162a940
namespace f4m_14162a940 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

class hkbGeneratorOutput;

// A controller that runs outside the bone transforms.  src: PC_PDB_2019 (class name).  Reasoned virtual functions.
class BShkNonTransformController {
public:
    virtual ~BShkNonTransformController();
    virtual void Reset();
    virtual void SyncOutput(hkbGeneratorOutput& arOutput);
};

// src: PC_PDB_2019 (class and field names)
class NonTransControllerSyncFunctor {
public:
    BSContainer::ForEachResult operator()(BShkNonTransformController* apController)
    {
        if (apController) {
            apController->SyncOutput(rOutput);
        }
        return BSContainer::Continue;
    }

    hkbGeneratorOutput& rOutput;
};

// src: PC_PDB_2019 0x14162a940
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator>::ForEach(NonTransControllerSyncFunctor&);
}   // namespace f4m_14162a940

// @f4 0x14162a9a0
namespace f4m_14162a9a0 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

class NiAVObject;

// src: Havok SDK (class and member names).  Only the float slot names are used here.
class hkaSkeleton {
public:
    hkUint8 m_unk00[0x58];
    hkArray<const char*> m_floatSlots;   // hkStringPtr: one tagged char pointer each
};

// A controller that runs outside the bone transforms.  src: PC_PDB_2019 (class and member names).  Reasoned fields.
class BShkNonTransformController {
public:
    // What a controller is built from: the float slot name it drives and the scene root.
    class ConstructionInfo {
    public:
        struct Target {
            uint8_t unk00[0x4c];
        };

        const char* const* pSlotName;
        NiAVObject* pRoot;
        uint8_t unk10[0x54 - 0x10];
        Target kTarget;

    protected:
        friend class NonTransControllerTargetFinder;
        void ParseName();
    };

    virtual ~BShkNonTransformController();
    virtual void Reset();
    virtual void SyncOutput(void* apOutput);
    virtual void FindTarget(ConstructionInfo::Target& arTarget, NiAVObject* apRoot);

    int iFloatSlot;
};

// src: PC_PDB_2019 (class and field names)
class NonTransControllerTargetFinder {
public:
    BSContainer::ForEachResult operator()(BShkNonTransformController* apController)
    {
        if (apController && static_cast<unsigned int>(apController->iFloatSlot) < uiFloatSlots) {
            BShkNonTransformController::ConstructionInfo kInfo;
            kInfo.pSlotName = &pSkeleton->m_floatSlots[apController->iFloatSlot];
            kInfo.ParseName();
            kInfo.pRoot = pRoot;
            apController->FindTarget(kInfo.kTarget, kInfo.pRoot);
        }
        return BSContainer::Continue;
    }

    hkRefPtr<const hkaSkeleton> pSkeleton;
    NiAVObject* pRoot;
    unsigned int uiFloatSlots;
};

// src: PC_PDB_2019 0x14162a9a0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator>::ForEach(NonTransControllerTargetFinder&);
}   // namespace f4m_14162a9a0

// @f4 0x14162aba0
namespace f4m_14162aba0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A hash table: variable names to values.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class VariableTable {
public:
    struct Entry {
        BSFixedString key;
        int32_t value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<`anonymous_namespace'::SaveVariablesFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_14162aba0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace {
// Saves each variable.  src: modding community (Buffout 4 PDB, name)
struct SaveVariablesFunctor {
    // SaveVariablesFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult FUN_14163ab20(BSFixedString& key, int32_t value);

    BSContainer::ForEachResult operator()(BSFixedString& key, int32_t& value) { return FUN_14163ab20(key, value); }
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void VariableTable::FUN_14162aba0<SaveVariablesFunctor>(SaveVariablesFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_14162aba0

// @f4 0x14162ad10
namespace f4m_14162ad10 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class BSFixedString {
public:
    BSFixedString& operator=(const BSFixedString& other);
    bool operator==(const BSFixedString& other) const { return data == other.data; }

private:
    const void* data;
};

class BGSMaterialSwap {
public:
    struct Entry {
        BSFixedString material;
        float colorRemappingIndex;
    };
};

struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, class Storage, class Hash, class Allocator,
          unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Hash HashPolicy;
};

template <class Traits> class BSTScatterTableKernel : private Traits, private Traits::HashPolicy {
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;

public:
    template <class Value>
    bool GetAt_14162ad10(const Entry* apTable, unsigned int auiHashValue, const Key& aKey, Value& aValue) const;

private:
    const Entry* FindEntry(const Entry* apTable, unsigned int auiHashValue, const Key& aKey) const
    {
        const Entry* result = nullptr;
        if (apTable) {
            const Entry* entry = apTable + (auiHashValue & (uiSize - 1));
            if (entry && entry->pNext) {
                do {
                    if (entry->key == aKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
};

typedef BSTScatterTableEntry<BSFixedString, BGSMaterialSwap::Entry, BSTScatterTableDefaultKVStorage>
    ScatterEntry;
typedef BSTScatterTableTraits<BSFixedString, BGSMaterialSwap::Entry, BSTScatterTableDefaultKVStorage,
                             BSTScatterTableDefaultHashPolicy<BSFixedString>,
                             BSTScatterTableHeapAllocator<ScatterEntry>, 8> ScatterTraits;

// src: PC_PDB_2019 0x14162ad10
template <>
template <>
bool BSTScatterTableKernel<ScatterTraits>::GetAt_14162ad10(const ScatterEntry* apTable, unsigned int auiHashValue,
                                                const BSFixedString& aKey, BGSMaterialSwap::Entry& aValue) const
{
    const ScatterEntry* entry = FindEntry(apTable, auiHashValue, aKey);
    const bool found = entry != nullptr;
    if (found)
        aValue = entry->value;
    return found;
}
}   // namespace f4m_14162ad10

// @f4 0x14162ada0
namespace f4m_14162ada0 {
// src: PC_PDB_2019 0x14162ada0
// BSTScatterTableKernel<BSFixedString -> BShkbUtils::SavedDirectAtModifierData>::GetAt<SavedDirectAtModifierData>
// (BSAnimation/BShkbAnimationGraph.cpp): finds the key's entry and copies its value out; true when found.

namespace BSStringPool
{
    struct Entry;
}

// src: PC_PDB_2019 (BSFixedString, reduced: pooled strings compare by entry)
class BSFixedString
{
public:
    bool operator==(const BSFixedString& rhs) const { return pData == rhs.pData; }

    BSStringPool::Entry* pData;
};

namespace BShkbUtils
{
    // src: PC_PDB_2019 (BShkbUtils::SavedHavokVectorData)
    struct SavedHavokVectorData
    {
        float x;
        float y;
        float z;
        float w;
    };

    // src: PC_PDB_2019 (BShkbUtils::SavedHavokQsTransformData, 0x30 bytes: translation, rotation, scale)
    struct SavedHavokQsTransformData
    {
        SavedHavokVectorData Translation;
        SavedHavokVectorData Rotation;
        SavedHavokVectorData Scale;
    };

    // src: PC_PDB_2019 (BShkbUtils::SavedDirectAtModifierData)
    struct SavedDirectAtModifierData
    {
        bool bFirstModify;                                  // 00
        float fHeadingOffset;                               // 04
        float fPitchOffset;                                 // 08
        bool bUseSourceBonePoseCapture;                     // 0c
        float fSourceBonePoseGain;                          // 10
        SavedHavokQsTransformData SourceBonePoseCapture;    // 14
        SavedHavokQsTransformData SourceBonePose;           // 44
        SavedHavokVectorData SourceBoneDirWS;               // 74
        bool SnapToTarget;                                  // 84
    };
}

// src: PC_PDB_2019 (BSTScatterTable building blocks)
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef HashPolicy hash_policy;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& aKey) const
    {
        const entry_type* pResult = 0;
        if (apTable)
        {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pResult;
    }

    template <class V>
    bool GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& aKey, V& aValue) const
    {
        const entry_type* pEntry = GetAt(apTable, auiHashValue, aKey);
        bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->value;
        return bFound;
    }

    unsigned int uiSize;           // 04
    unsigned int uiFree;           // 08
    unsigned int uiLastFree;       // 0c
    entry_type* pTerminator;       // 10
};

typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedDirectAtModifierData, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedDirectAtModifierData,
                                                                                 BSTScatterTableDefaultKVStorage> >,
                              8>
    SavedDirectAtModifierTableTraits;

template bool BSTScatterTableKernel<SavedDirectAtModifierTableTraits>::GetAt<BShkbUtils::SavedDirectAtModifierData>(
    const SavedDirectAtModifierTableTraits::entry_type* apTable, unsigned int auiHashValue, const BSFixedString& aKey,
    BShkbUtils::SavedDirectAtModifierData& aValue) const;
}   // namespace f4m_14162ada0

// @f4 0x14162aea0
namespace f4m_14162aea0 {
struct TextPart;
void FUN_14162a0a0(const TextPart* source, TextPart* destination) throw();

// A part of a value that is copied by the engine's own code.
struct TextPart {
    TextPart& operator=(const TextPart& other) throw()
    {
        FUN_14162a0a0(&other, this);
        return *this;
    }

    uint64_t storage[4];
};

// What the table stores for a key.
struct TableValue {
    uint8_t flag0;
    uint8_t flag1;
    uint8_t flag2;
    uint32_t number;
    uint8_t flag3;
    TextPart first;
    TextPart second;
};

// A slot of the table: the key, the value and the chain link (null while the slot is free).
struct TableEntry {
    uint64_t key;
    TableValue value;
    TableEntry* next;
};

// The bookkeeping of a scatter table.  src: modding community (BSTScatterTable field names)
struct ScatterTableState {
    TableEntry* Find(TableEntry* entries, uint32_t hash, const uint64_t& key) const throw()
    {
        TableEntry* found = 0;
        if (entries) {
            TableEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    bool FUN_14162aea0(TableEntry* entries, uint32_t hash, const uint64_t& key, TableValue* value) const throw();

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    TableEntry* sentinel;
};

// Looks the key up and copies its value out; false when the key is not in the table.
bool ScatterTableState::FUN_14162aea0(TableEntry* entries, uint32_t hash, const uint64_t& key, TableValue* value) const throw()
{
    TableEntry* found = Find(entries, hash, key);
    bool present = found != 0;
    if (present) {
        *value = found->value;
    }
    return present;
}
}   // namespace f4m_14162aea0

// @f4 0x14162af60
namespace f4m_14162af60 {
struct HashEntry5 {
    void* key;          
    uint32_t unk08;     
    uint32_t unk0c;     
    uint32_t unk10;     
    uint32_t unk14;     
    uint32_t unk18;     
    HashEntry5* next;   
};

struct HashTable5 {
    uint32_t unk00;        
    uint32_t bucketCount;  
    uint32_t unk08;        
    uint32_t unk0c;        
    HashEntry5* end;       
};

struct Payload5 {
    uint32_t a;   
    uint32_t b;   
    uint32_t c;   
    uint32_t d;   
    uint32_t e;   
};

bool FUN_14162af60(HashTable5* table, HashEntry5* buckets, uint32_t hash, void** key, Payload5* out)
{
    HashEntry5* found = 0;
    if (buckets != 0) {
        HashEntry5* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok) {
        out->a = found->unk08;
        out->b = found->unk0c;
        out->c = found->unk10;
        out->d = found->unk14;
        out->e = found->unk18;
    }
    return ok;
}
}   // namespace f4m_14162af60

// @f4 0x14162aff0
namespace f4m_14162aff0 {
struct Entry_14162aff0
{
    uint64_t key;                     // 0x00
    char name[8];                     // 0x08
    uint64_t data;                    // 0x10
    uint32_t dword18;                 // 0x18
    uint16_t w1c;                     // 0x1c
    uint16_t w1e;                     // 0x1e
    uint16_t w20;                     // 0x20
    uint16_t w22;                     // 0x22
    char pad24[4];
    Entry_14162aff0* next;            // 0x28
};

struct Table_14162aff0
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04
    char pad08[0x8];
    Entry_14162aff0* sentinel;        // 0x10
};

struct Out_14162aff0
{
    char name[8];                     // 0x00
    uint64_t data;                    // 0x08
    uint32_t dword10;                 // 0x10
    uint16_t w14;                     // 0x14
    uint16_t w16;                     // 0x16
    uint16_t w18;                     // 0x18
    uint16_t w1a;                     // 0x1a
};

void* FUN_141b41ed0(void* dst, void* src) throw();

static Entry_14162aff0* Find_14162aff0(Table_14162aff0* table, Entry_14162aff0* entries, uint32_t hash, const uint64_t* key)
{
    Entry_14162aff0* result = 0;
    if (entries)
    {
        Entry_14162aff0* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

bool FUN_14162aff0(Table_14162aff0* table, Entry_14162aff0* entries, uint32_t hash, const uint64_t* key, Out_14162aff0* out)
{
    Entry_14162aff0* found = Find_14162aff0(table, entries, hash, key);
    bool ok = found != 0;
    if (ok)
    {
        FUN_141b41ed0(out, found->name);
        out->data = found->data;
        out->dword10 = found->dword18;
        out->w14 = found->w1c;
        out->w16 = found->w1e;
        out->w18 = found->w20;
        out->w1a = found->w22;
    }
    return ok;
}
}   // namespace f4m_14162aff0
