// src/f4staging/f4blk_140e60000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSTSmallArrayHeapAllocator_16.h"
#include "MemoryManager.h"

// @f4 0x140e66010
namespace f4m_140e66010 {
struct Object_140e66010 {
    uint32_t flags;          
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t count;          
    uint32_t unk1c;
};

void FUN_140f91f80(void* a, void* b);
void FUN_140e66750(Object_140e66010* buffer, void* arg);
void FUN_140f91ee0(void* a, void* b, uint8_t c);
void FUN_141b11be0(Object_140e66010* buffer);

typedef bool (*Callback_140e66010)(void* context, Object_140e66010* buffer);

void FUN_140e66010(void* context, Callback_140e66010 callback, void* arg1, void* arg2, Object_140e66010* buffer, void* arg3)
{
    if (buffer->count != 0)
    {
        if (!callback(context, buffer))
        {
            FUN_140f91f80(arg3, arg2);
            FUN_140e66750(buffer, arg1);
        }

        FUN_140f91ee0(context, arg3, 1);

        void* data;
        if (buffer->flags & 0x80000000)
            data = (uint8_t*)buffer + 8;
        else
            data = *(void**)((uint8_t*)buffer + 8);

        if (data != 0)
        {
            FUN_141b11be0(buffer);
            buffer->count = 0;
        }
    }
}
}   // namespace f4m_140e66010

// @f4 0x140e660b0
namespace f4m_140e660b0 {
struct SubgraphIdentifier {
    void* ptr;
};

struct BSTArray {
    uint32_t flags;
    uint32_t pad0;
    SubgraphIdentifier* data;
    uint64_t pad1;
    uint32_t size;
};

void* FUN_140e6aaf0(void* arArray, uint32_t index);

bool FUN_140e660b0(BSTArray* arArray, BSTArray* arOtherArray, void* arFunctor)
{
    uint32_t otherSize = arOtherArray->size;
    uint32_t size = arArray->size;
    bool bResult;
    if (otherSize == size)
    {
        bResult = true;
        for (uint32_t i = 0; i < size; i++)
        {
            if (!bResult)
                break;
            bResult = false;
            for (uint32_t j = 0; j < otherSize; j++)
            {
                if (bResult)
                    break;
                SubgraphIdentifier* data;
                if (arOtherArray->flags & 0x80000000)
                    data = (SubgraphIdentifier*)((uint8_t*)arOtherArray + 8);
                else
                    data = arOtherArray->data;
                bResult = (*(void**)FUN_140e6aaf0(arArray, i) == data[j].ptr);
            }
        }
    }
    else
    {
        return false;
    }
    return bResult;
}
}   // namespace f4m_140e660b0

// @f4 0x140e663e0
namespace f4m_140e663e0 {
class BSFixedString;
extern void FUN_141b41d70(BSFixedString*, const BSFixedString*) throw();

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) { FUN_141b41d70(this, &other); }
private:
    const char* text;
};

namespace AnimationSpeedInformationTypes {
    struct AnimationStateAdjustment {
        BSFixedString state;
        float adjustment;
        bool enabled;
        bool relative;
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template <class P0>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0&& aP0);
};

typedef AnimationSpeedInformationTypes::AnimationStateAdjustment Adjustment;

template <> template <>
// src: PC_PDB_2019 0x140e663e0
void BSTArray<Adjustment, BSTArrayHeapAllocator>::ConstructItems<const Adjustment&>(
    unsigned aiStartIndex, unsigned aiCount, const Adjustment& aP0) {
    Adjustment* next = static_cast<Adjustment*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Adjustment(aP0);
}
}   // namespace f4m_140e663e0

// @f4 0x140e664d0
namespace f4m_140e664d0 {
// src: PC_PDB_2019 0x140e664d0
// BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator>::CopyTo<..., BSTObjectArenaScrapAlloc, 16>
// (Game/AI/AIProcess_High.cpp): empties the destination arena, then appends this array's adjustments to it.

// src: modding community (BSFixedString)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

namespace AnimationSpeedInformationTypes
{
    // src: PC_PDB_2019 (AnimationSpeedInformationTypes::AnimationStateAdjustment, 16 bytes; field names reasoned)
    struct AnimationStateAdjustment
    {
        BSFixedString StateName;   // 00
        float fSpeedMult;          // 08
    };
}

// src: PC_PDB_2019 (BSTObjectArenaScrapAlloc)
struct BSTObjectArenaScrapAlloc
{
    void* pScrapHeap;   // 00
};

// src: PC_PDB_2019 (BSTObjectArena<T, Allocator, N>: a queue of T kept in pages of N items)
template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T Items[N];      // 000
        Page* pNext;     // N * sizeof(T)
    };

    __forceinline void Clear()
    {
        while (Size) {
            ((T*)pCurrHeadPos)->~T();
            Page* pPage = pHead;
            pCurrHeadPos += sizeof(T);
            if (pCurrHeadPos >= (char*)&pPage->pNext)
                ReleaseHeadPage(pPage);
            --Size;
        }
        while (pHead)
            ReleaseHeadPage(pHead, pHead->pNext);
        ppTail = &pHead;
        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
    }

private:
    void ReleaseHeadPage(Page* pPage)
    {
        ReleaseHeadPage(pPage, pPage->pNext);
    }

    void ReleaseHeadPage(Page* pPage, Page* pNext)
    {
        if (pPage == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = (char*)pNext;
        }
        pPage->pNext = pAvail;
        pAvail = pHead;
        pHead = pNext;
    }

public:
    Page* pHead;            // 08
    Page** ppTail;          // 10
    Page* pCurr;            // 18
    Page* pAvail;           // 20
    char* pCurrAddPos;      // 28
    char* pCurrHeadPos;     // 30
    unsigned int Size;      // 38
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, reduced)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U, class ArenaAllocator, unsigned int N>
    bool AppendTo(BSTObjectArena<U, ArenaAllocator, N>& arDestObjectArena) const;

    template <class U, class ArenaAllocator, unsigned int N>
    bool CopyTo(BSTObjectArena<U, ArenaAllocator, N>& arDestObjectArena) const
    {
        arDestObjectArena.Clear();
        return AppendTo(arDestObjectArena);
    }
};

template bool BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator>::CopyTo<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>(
    BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>& arDestObjectArena) const;
}   // namespace f4m_140e664d0

// @f4 0x140e665d0
namespace f4m_140e665d0 {
struct SubgraphHandle
{
    SubgraphHandle& operator=(const SubgraphHandle& arOther)
    {
        uiValue = arOther.uiValue;
        return *this;
    }

    uint64_t uiValue;
};


template <class T, class Allocator>
class BSTArray;

template <>
class BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16> > : public BSTSmallArrayHeapAllocator<16>, public BSTArrayBase
{
    typedef SubgraphHandle T;

public:
    struct const_iterator {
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

    uint32_t QAllocFlags() const { return *reinterpret_cast<const uint32_t*>(ExtendedBuffer); }
    uint32_t QCapacity() const { return QAllocFlags() & 0x7FFFFFFF; }
    T* QData() { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<T*>(ExtendedBuffer + 8) : *reinterpret_cast<T**>(ExtendedBuffer + 8); }
    const T* QData() const { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<const T*>(ExtendedBuffer + 8) : *reinterpret_cast<T* const*>(ExtendedBuffer + 8); }

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : QData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : QData() + size); }
    T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140e665d0
template <>
bool BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16> >::CopyTo<SubgraphHandle, BSTSmallArrayHeapAllocator<16> >(BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.QCapacity();
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >(&arDestArray), uiCapacity, size, sizeof(T)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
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
}   // namespace f4m_140e665d0

// @f4 0x140e66750
namespace f4m_140e66750 {
struct SubgraphIdentifier
{
    SubgraphIdentifier& operator=(const SubgraphIdentifier& arOther)
    {
        uiValue = arOther.uiValue;
        return *this;
    }

    uint64_t uiValue;
};


template <class T, class Allocator>
class BSTArray;

template <>
class BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16> > : public BSTSmallArrayHeapAllocator<16>, public BSTArrayBase
{
    typedef SubgraphIdentifier T;

public:
    struct const_iterator {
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

    uint32_t QAllocFlags() const { return *reinterpret_cast<const uint32_t*>(ExtendedBuffer); }
    uint32_t QCapacity() const { return QAllocFlags() & 0x7FFFFFFF; }
    T* QData() { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<T*>(ExtendedBuffer + 8) : *reinterpret_cast<T**>(ExtendedBuffer + 8); }
    const T* QData() const { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<const T*>(ExtendedBuffer + 8) : *reinterpret_cast<T* const*>(ExtendedBuffer + 8); }

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : QData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : QData() + size); }
    T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140e66750
template <>
bool BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16> >::CopyTo<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16> >(BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.QCapacity();
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >(&arDestArray), uiCapacity, size, sizeof(T)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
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
}   // namespace f4m_140e66750

// @f4 0x140e66960
namespace f4m_140e66960 {
struct Entry
{
    uint32_t value;
    uint8_t unknown004[0x24];
};

struct Container
{
    uint8_t unknown000[0x8];
    Entry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

int FUN_140e66960(Container* object, uint32_t* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (uint32_t i = startIndex; i < count && result == -1; ++i)
    {
        if (object->entries[i].value == *target)
            result = (int)i;
    }
    return result;
}
}   // namespace f4m_140e66960

// @f4 0x140e669b0
namespace f4m_140e669b0 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride4(const BSTArrayHeapAllocator* entries, const uint32_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140e669b0

// @f4 0x140e66a00
namespace f4m_140e66a00 {
class IProcedureTreeExecState;

class BGSProcedureTreeSimultaneousExecState {
public:
    struct ChildInfo {
        unsigned int iIndex;
        IProcedureTreeExecState* pExecState;
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const {
        return static_cast<const T*>(this->data)[auiIndex];
    }
};

template <class T>
struct ArrayQuickSortFunctor {
    int operator()(const T& arLeft, const T& arRight) const {
        if (arLeft.iIndex > arRight.iIndex) {
            return 1;
        }
        if (arRight.iIndex <= arLeft.iIndex) {
            return 0;
        }
        return -1;
    }
};

template <class T, class Functor, class Allocator, class Value>
unsigned int FUN_140e66a00(
    const BSTArray<T, Allocator>& arArray,
    const Value& arValue,
    const Functor& arFunctor)
{
    unsigned int uiFound = 0xFFFFFFFFu;
    if (arArray.size == 0) {
        uiFound = 0;
    } else {
        int iLow = 0;
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && uiFound == 0xFFFFFFFFu) {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = arFunctor(arValue, arArray[static_cast<uint32_t>(iMid)]);
            if (iCmp > 0) {
                iLow = iMid + 1;
            } else if (iCmp < 0) {
                iHigh = iMid - 1;
            } else {
                uiFound = static_cast<unsigned int>(iMid);
            }
        }
        if (uiFound == 0xFFFFFFFFu) {
            uiFound = static_cast<unsigned int>(iLow);
        }
    }
    return uiFound;
}

// src: PC_PDB_2019 0x140e66a00
template unsigned int FUN_140e66a00<
    BGSProcedureTreeSimultaneousExecState::ChildInfo,
    ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>,
    BSTArrayHeapAllocator,
    BGSProcedureTreeSimultaneousExecState::ChildInfo>(
    const BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>& arArray,
    const BGSProcedureTreeSimultaneousExecState::ChildInfo& arValue,
    const ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>& arFunctor);
}   // namespace f4m_140e66a00

// @f4 0x140e66a80
namespace f4m_140e66a80 {
class ActorKnowledge;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

namespace TupleUtils
{
    template <class T1, class T2>
    struct FirstObjectSortingFunctor
    {
        int operator()(const BSTTuple<T1, T2>& a, const BSTTuple<T1, T2>& b) const
        {
            if (a.first > b.first)
                return 1;
            if (b.first > a.first)
                return -1;
            return 0;
        }
    };
}

typedef BSTTuple<unsigned int, NiPointer<ActorKnowledge> > KnowledgeTuple;
typedef TupleUtils::FirstObjectSortingFunctor<unsigned int, NiPointer<ActorKnowledge> > KnowledgeFunctor;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }
};

template <class T, class F, class Allocator, class K>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const K& arKey, const F& arFunctor, bool& arbFoundExact);

template <class Array, class K, class F>
static inline int SearchRange(const Array& array, const K& key, const F& compare,
                              int low, int high, int& found, bool& foundExact)
{
    while (low <= high)
    {
        if (found != -1)
            return low;
        int mid = low + ((high - low) >> 1);
        int result = compare(key, array[mid]);
        if (result < 0)
            high = mid - 1;
        else if (result > 0)
            low = mid + 1;
        else
        {
            found = mid;
            foundExact = true;
        }
    }
    return low;
}

// src: PC_PDB_2019 0x140e66a80
template <>
unsigned int FindFirstGreaterEqualSorted<KnowledgeTuple, KnowledgeFunctor, BSTArrayHeapAllocator, KnowledgeTuple>(const BSTArray<KnowledgeTuple, BSTArrayHeapAllocator>& arArray, const KnowledgeTuple& arKey, const KnowledgeFunctor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iFound = -1;
    int iLow = 0;
    unsigned int uiResult;
    int iHigh = arArray.size;
    if (!iHigh)
        uiResult = iLow;
    else {
        --iHigh;
        iLow = SearchRange(arArray, arKey, arFunctor, iLow, iHigh, iFound, arbFoundExact);
        if (iFound != -1)
            uiResult = iFound;
        else
            uiResult = iLow;
    }
    return uiResult;
}
}   // namespace f4m_140e66a80

// @f4 0x140e66b20
namespace f4m_140e66b20 {
// src: PC_PDB_2019 0x140e66b20
class ActorKnowledge;

// src: PC_PDB_2019 0x140e66b20
template <class T>
class NiPointer {
    T* object; // src: Reasoned name for the stored pointer.
};

// src: PC_PDB_2019 0x140e66b20
template <class First, class Second>
struct BSTTuple {
    First first;   // src: Reasoned name for the first tuple element.
    Second second; // src: Reasoned name for the second tuple element.
};

// src: PC_PDB_2019 0x140e66b20
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const
    {
        return static_cast<const T*>(this->data)[index];
    }
};

namespace {

// src: PC_PDB_2019 0x140e66b20
struct FindSortedActorKnowledgeFunctor {
    int operator()(unsigned int key, const BSTTuple<unsigned int, NiPointer<ActorKnowledge>>& entry) const
    {
        if (key > entry.first) {
            return 1;
        }
        return key < entry.first ? -1 : 0;
    }
};

} // namespace

// src: Reasoned name for an actor knowledge entry.
typedef BSTTuple<unsigned int, NiPointer<ActorKnowledge>> ActorKnowledgeEntry;

// src: PC_PDB_2019 0x140e66b20
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue,
                                         const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    const unsigned int count = arArray.size;
    int foundIndex = -1;
    int low;
    if (count == 0) {
        low = 0;
    } else {
        low = 0;
        int high = static_cast<int>(count - 1);
        while (low <= high) {
            if (foundIndex != -1) {
                return static_cast<unsigned int>(foundIndex);
            }
            const int middle = low + ((high - low) >> 1);
            const int comparison = arFunctor(arValue, arArray[middle]);
            if (comparison > 0) {
                low = middle + 1;
            } else if (comparison < 0) {
                high = middle - 1;
            } else {
                foundIndex = middle;
                arbFoundExact = true;
            }
        }
        if (foundIndex != -1) {
            return static_cast<unsigned int>(foundIndex);
        }
    }
    return static_cast<unsigned int>(low);
}

template unsigned int FindFirstGreaterEqualSorted(
    const BSTArray<ActorKnowledgeEntry, BSTArrayHeapAllocator>&, const unsigned int&,
    const FindSortedActorKnowledgeFunctor&, bool&);
}   // namespace f4m_140e66b20

// @f4 0x140e66f90
namespace f4m_140e66f90 {
// FUN_140e66f90: gives every item of an array of heap blocks back to the heap (the array itself is left as it is) and
// returns 1. The array uses include/ BSTArray.h (begin and end after CommonLibF4's BSTArray: null for an
// empty array); MemoryManager::Deallocate is bound by name; the owning struct is a private stand-in.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct BlockArray
{
    uint32_t FUN_140e66f90();

    bool empty() const { return base.size == 0; }
    void** begin() { return empty() ? 0 : static_cast<void**>(allocator.data); }
    void** end() { return empty() ? 0 : static_cast<void**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BlockArray::FUN_140e66f90()
{
    for (void* block : *this)
        GetMemoryManager().Deallocate(block, false);
    return 1;
}
}   // namespace f4m_140e66f90
