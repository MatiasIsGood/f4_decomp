// src/f4staging/f4blk_1405e0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x1405e7000
namespace f4m_1405e7000 {
// BGSQuestObjective  // src: PDB 1.10.155
struct QuestObjective_1405e7000
{
    char padding[0x1c];
    uint16_t usIndex;   // 0x1c
};

// Compares two objectives by their sort index.  A missing side sorts equal.
static inline int CompareQuestObjective_1405e7000(const QuestObjective_1405e7000* a, const QuestObjective_1405e7000* b)
{
    if (!a || !b) return 0;
    if (a->usIndex < b->usIndex) return -1;
    if (a->usIndex > b->usIndex) return 1;
    return 0;
}

// BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>  // src: PDB 1.10.155
class QuestObjectiveArray_1405e7000
{
public:
    // FindFirstGreaterEqualSorted  // src: PDB 1.10.155
    int FindFirstGreaterEqual(const QuestObjective_1405e7000* const* value);

    QuestObjective_1405e7000** data;      // 0x00
    uint32_t capacity;                    // 0x08
    uint32_t padding0C;
    BSTArrayBase base;                    // 0x10
};

int QuestObjectiveArray_1405e7000::FindFirstGreaterEqual(const QuestObjective_1405e7000* const* value)
{
    uint32_t iSize = base.size;
    int found = -1;
    int low = 0;
    if (iSize != 0)
    {
        int high = (int)iSize - 1;
        if (high < 0)
            goto return_low;
        bool done = false;
        while (!done)
        {
            if (found != -1)
                return found;
            uint32_t mid = low + ((high - low) >> 1);
            int c = CompareQuestObjective_1405e7000(*value, data[mid]);
            if (c < 0)
                high = mid - 1;
            else if (c > 0)
                low = mid + 1;
            else
                found = mid;
            if (low > high)
                done = true;
        }
    }
    if (found != -1)
        return found;
return_low:
    return low;
}
}   // namespace f4m_1405e7000

// @f4 0x1405e70a0
namespace f4m_1405e70a0 {
// src: PC_PDB_2019 0x1405e70a0
// FindFirstGreaterEqualSorted<BGSQuestObjective*, lambda, BSTArrayHeapAllocator, BGSQuestObjective*>
// (Shared/TESForms/Character/TESQuest.cpp): binary search of a quest's objectives sorted by index; returns the index
// of an equal item (and sets arbFoundExact) or the index the value would be inserted at.

// src: PC_PDB_2019 (BGSQuestObjective, reduced)
class BGSQuestObjective
{
public:
    const char* strDisplayText;      // 00 (BGSLocalizedString)
    void* pOwnerQuest;               // 08 (TESQuest*)
    void* pTargetsA;                 // 10 (TESQuestTarget**)
    unsigned int uiNumTargets;       // 18
    unsigned short usIndex;          // 1C
    bool bInitialized;               // 1E
    char cState;                     // 1F
    unsigned int uiFlags;            // 20
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, reduced)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// The shared binary-search core, inlined into every FindFirstGreaterEqualSorted instance.
template <class T, class Func, class Allocator, class V>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const V& arValue, const Func& arFunctor,
    bool& arbFoundExact)
{
    arbFoundExact = false;
    int iCount = arArray.size;
    int iFound = -1;
    int iLow = 0;
    if (iCount == 0)
        return iLow;

    int iHigh = iCount - 1;
    while (iLow <= iHigh && iFound == -1) {
        int iMid = iLow + ((iHigh - iLow) >> 1);
        int iResult = arFunctor(arValue, arArray[iMid]);
        if (iResult > 0) {
            iLow = iMid + 1;
        } else if (iResult < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }
    if (iFound != -1)
        return iFound;
    return iLow;
}

// The sorting lambda of TESQuest's objective list: orders objectives by their index.
struct QuestObjectiveIndexCompare
{
    int operator()(BGSQuestObjective* apLeft, BGSQuestObjective* apRight) const
    {
        if (apLeft && apRight) {
            if (apLeft->usIndex < apRight->usIndex)
                return -1;
            if (apLeft->usIndex > apRight->usIndex)
                return 1;
        }
        return 0;
    }
};

template <class T, class Func, class Allocator, class V>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const V& arValue, const Func& arFunctor,
    bool& arbFoundExact)
{
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}

template unsigned int FindFirstGreaterEqualSorted<BGSQuestObjective*, QuestObjectiveIndexCompare, BSTArrayHeapAllocator,
    BGSQuestObjective*>(const BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>& arArray,
    BGSQuestObjective* const& arValue, const QuestObjectiveIndexCompare& arFunctor, bool& arbFoundExact);
}   // namespace f4m_1405e70a0

// @f4 0x1405e7280
namespace f4m_1405e7280 {
class MemoryManager {
public:
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* manager, uint32_t* state);

    template <class T>
    friend struct HeapObject;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b10fc0(BSTArrayBase* array);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Class operator delete through the game's memory manager.
template <class T>
struct HeapObject {
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        DAT_1438cc980.Deallocate(memory, false);
    }
};

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };

    template <class T>
    struct ArrayElementDeleter {
        ForEachResult operator()(T*& element) const
        {
            delete element;
            return kContinue;
        }
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin()
    {
        T* first = 0;
        if (size)
            first = static_cast<T*>(this->data);
        return first;
    }
    T* end() { return size == 0 ? 0 : static_cast<T*>(this->data) + size; }

    void Destroy()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace {
    class SharedConditionCache : public HeapObject<SharedConditionCache> {
    public:
        ~SharedConditionCache()
        {
            conditions.Destroy();
            forms.Destroy();
        }

        void* owner;
        BSTArray<void*, BSTArrayHeapAllocator> forms;
        BSTArray<void*, BSTArrayHeapAllocator> conditions;
    };
}

// src: PC_PDB_2019 0x1405e7280
template <>
template <>
BSContainer::ForEachResult BSTArray<SharedConditionCache*, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<SharedConditionCache> >(BSContainer::ArrayElementDeleter<SharedConditionCache>& functor)
{
    for (SharedConditionCache*& element : *this) {
        if (functor(element) != BSContainer::kContinue)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1405e7280

// @f4 0x1405e7380
namespace f4m_1405e7380 {
// FUN_1405e7380: destroys every item an array points to with FUN_140574810 and returns its memory to the heap;
// empty slots are passed over. Returns 1. The array and its items are private stand-ins; MemoryManager::Deallocate is
// bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class Item;

void FUN_140574810(Item* item);

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_1405e7380(ItemArray* items)
{
    for (Item* item : *items)
    {
        if (item)
        {
            FUN_140574810(item);
            GetMemoryManager().Deallocate(item, false);
        }
    }
    return 1;
}
}   // namespace f4m_1405e7380

// @f4 0x1405e7410
namespace f4m_1405e7410 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);

// Stand-in for the element type; its destructor is FUN_140577380.
class Element_FUN_140577380
{
public:
    ~Element_FUN_140577380() throw();

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
    }

    char data[8];
};

struct List_1405e7410
{
    Element_FUN_140577380** data;   // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    uint32_t size;                  // 0x10

    Element_FUN_140577380** begin() { return size == 0 ? 0 : data; }
    Element_FUN_140577380** end() { return size == 0 ? 0 : data + size; }
};

int FUN_1405e7410(List_1405e7410* list)
{
    Element_FUN_140577380** it = list->begin();
    Element_FUN_140577380** last = list->end();
    for (; it != last; ++it)
    {
        Element_FUN_140577380* e = *it;
        if (e)
            delete e;
    }
    return 1;
}
}   // namespace f4m_1405e7410

// @f4 0x1405e74a0
namespace f4m_1405e74a0 {
// FUN_1405e74a0: destroys every item an array points to with FUN_1405f8e40 and returns its memory to the heap;
// empty slots are passed over. Returns 1. The array and its items are private stand-ins; MemoryManager::Deallocate is
// bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class Item;

void FUN_1405f8e40(Item* item);

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_1405e74a0(ItemArray* items)
{
    for (Item* item : *items)
    {
        if (item)
        {
            FUN_1405f8e40(item);
            GetMemoryManager().Deallocate(item, false);
        }
    }
    return 1;
}
}   // namespace f4m_1405e74a0

// @f4 0x1405e7530
namespace f4m_1405e7530 {
// A 32-bit object handle (copied by value).
class Handle_1405e7530
{
public:
    Handle_1405e7530(const Handle_1405e7530& other) : value(other.value) {}

    uint32_t value;
};

int FUN_1405f01c0(void* visitor, Handle_1405e7530 handle);

struct HandleArray_1405e7530
{
    Handle_1405e7530* data;     // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10

    Handle_1405e7530* begin() { return size == 0 ? 0 : data; }
    Handle_1405e7530* end() { return size == 0 ? 0 : data + size; }
};

// Visits every handle; stops at the first result other than 1 and returns it.
int FUN_1405e7530(HandleArray_1405e7530* handles, void* visitor)
{
    Handle_1405e7530* it = handles->begin();
    Handle_1405e7530* last = handles->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = FUN_1405f01c0(visitor, *it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1405e7530

// @f4 0x1405e75b0
namespace f4m_1405e75b0 {
namespace BSContainer {
enum ForEachResult {
    Stop = 0,
    Continue = 1
};
}

namespace BSCRC32 {
void GenerateCRC(uint32_t& aOutCrc, uint64_t aKey, uint32_t aSeed);
}

class BGSBaseAlias;

struct AliasIdEntry {
    BGSBaseAlias* pKey;
    int32_t iValue;
    uint32_t uiPad0C;
    AliasIdEntry* pNext;
};

struct AliasIdMap {
    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    AliasIdEntry* pSentinel;
    uint64_t uiPad18;
    AliasIdEntry* pEntries;

    AliasIdEntry* FindEntryInChain(AliasIdEntry* apEntry, BGSBaseAlias* aKey) const {
        AliasIdEntry* pResult = 0;
        AliasIdEntry* pEnd = pSentinel;
        do {
            if (apEntry->pKey == aKey) {
                pResult = apEntry;
                break;
            }
            apEntry = apEntry->pNext;
        } while (apEntry != 0 && apEntry != pEnd);
        return pResult;
    }

    bool GetAt(BGSBaseAlias* aKey, int32_t& arValue) const {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(aKey), 0);
        AliasIdEntry* pBucket = pEntries ? &pEntries[uiHash & (uiSize - 1)] : 0;
        AliasIdEntry* pFound = 0;
        if (pBucket && pBucket->pNext != 0) {
            pFound = FindEntryInChain(pBucket, aKey);
        }
        if (pFound) {
            arValue = pFound->iValue;
            return true;
        }
        return false;
    }
};

extern AliasIdMap DAT_143714138;

namespace {
class FindForceIntoFunc {
public:
    bool bFound;
    int32_t iTargetValue;
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct const_iterator {
        const T* pCurrent;

        explicit const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}

        const T& operator*() const {
            return *pCurrent;
        }

        const_iterator& operator++() {
            ++pCurrent;
            return *this;
        }

        bool operator!=(const const_iterator& arOther) const {
            return pCurrent != arOther.pCurrent;
        }
    };

    const_iterator begin() const {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(data));
    }

    const_iterator end() const {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size);
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor) const;
};

// src: PC_PDB_2019 0x1405e75b0
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>::ForEach<FindForceIntoFunc>(FindForceIntoFunc& functor) const {
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    const_iterator it = begin();
    const_iterator itEnd = end();
    while (it != itEnd) {
        BGSBaseAlias* pAlias = *it;
        if (pAlias) {
            int32_t iAliasId = -1;
            DAT_143714138.GetAt(pAlias, iAliasId);
            if (iAliasId == functor.iTargetValue) {
                functor.bFound = true;
            }
        }
        eResult = functor.bFound ? BSContainer::Stop : BSContainer::Continue;
        if (eResult != BSContainer::Continue) {
            break;
        }
        ++it;
    }
    return eResult;
}
}   // namespace f4m_1405e75b0

// @f4 0x1405e76a0
namespace f4m_1405e76a0 {
// addr: 0x1405e76a0

// BSTArray<BGSBaseAlias_1405e76a0*,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::SetForcedIntoFunc>
// src: public symbol PC_PDB_2019 0x1405e76a0
namespace BSContainer { enum ForEachResult_1405e76a0 { kStop = 0, kContinue = 1 }; }

class BGSBaseAlias_1405e76a0
{
public:
    char pad[0x18];
    unsigned int uiAliasID;   // +0x18
    unsigned int uiFlags;     // +0x1c
};

struct FindForceIntoFunc_1405e76a0
{
    bool bFound;
    unsigned int uiAliasID;
};

struct AliasArray_1405e76a0
{
    BGSBaseAlias_1405e76a0** pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;

    BGSBaseAlias_1405e76a0* const* begin() const { return uiSize == 0 ? NULL : pData; }
    BGSBaseAlias_1405e76a0* const* end() const { return uiSize == 0 ? NULL : pData + uiSize; }

    BSContainer::ForEachResult_1405e76a0 FUN_1405e75b0(FindForceIntoFunc_1405e76a0& functor); // ForEach<FindForceIntoFunc>
};

struct Quest_1405e76a0
{
    char pad[0x70];
    AliasArray_1405e76a0 kAliases; // +0x70
};

struct SetForcedIntoFunc_1405e76a0
{
    Quest_1405e76a0* pQuest;
    BSContainer::ForEachResult_1405e76a0 operator()(BGSBaseAlias_1405e76a0* apAlias)
    {
        FindForceIntoFunc_1405e76a0 kFind = { false, apAlias->uiAliasID };
        pQuest->kAliases.FUN_1405e75b0(kFind);
        if (kFind.bFound)
            apAlias->uiFlags |= 0x800;
        else
            apAlias->uiFlags &= ~0x800u;
        return BSContainer::kContinue;
    }
};

struct AliasArrayOwner_1405e76a0 : AliasArray_1405e76a0
{
    struct iterator_1405e76a0
    {
        BGSBaseAlias_1405e76a0** p;
        BGSBaseAlias_1405e76a0*& operator*() const { return *p; }
        iterator_1405e76a0& operator++() { ++p; return *this; }
        bool operator!=(BGSBaseAlias_1405e76a0** o) const { return p != o; }
    };
    iterator_1405e76a0 begin() { iterator_1405e76a0 r; r.p = uiSize == 0 ? 0 : pData; return r; }
    BGSBaseAlias_1405e76a0** end() { return uiSize == 0 ? 0 : pData + uiSize; }
    BSContainer::ForEachResult_1405e76a0 FUN_1405e76a0(SetForcedIntoFunc_1405e76a0& functor);
};

BSContainer::ForEachResult_1405e76a0 AliasArrayOwner_1405e76a0::FUN_1405e76a0(SetForcedIntoFunc_1405e76a0& functor)
{
    iterator_1405e76a0 it = begin();
    BGSBaseAlias_1405e76a0** itEnd = end();
    for (; it != itEnd; ++it)
        functor(*it);
    return BSContainer::kContinue;
}
}   // namespace f4m_1405e76a0

// @f4 0x1405e7740
namespace f4m_1405e7740 {
struct Item;
struct Context;

uint32_t FUN_1405f0bd0(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_1405e7740(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_1405f0bd0(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_1405e7740

// @f4 0x1405e77c0
namespace f4m_1405e77c0 {
// addr: 0x1405e77c0
// src: public symbol PC_PDB_2019 0x1405e77c0
// BSTArray<TESTopic*>::ForEach with the lambda that reloads every info of a topic

struct BGSSaveLoadGame;

struct TESTopicInfo_1405e77c0
{
    void* vtbl;                 // 0x00
    void* pSourceFiles;         // 0x08
    uint32_t iFormFlags;        // 0x10
};

// BGSSaveLoadGame::LoadForm
bool FUN_140cdc660(BGSSaveLoadGame* apSaveLoad, TESTopicInfo_1405e77c0* apForm);

extern BGSSaveLoadGame* DAT_145a73360;

struct TESTopic_1405e77c0
{
    char pad00[0x50];
    TESTopicInfo_1405e77c0** ppTopicInfos;     // 0x50
    char pad58[0x8];
    uint32_t uiInfoCount;       // 0x60
};

enum ForEachResult_1405e77c0
{
    kStop_1405e77c0 = 0,
    kContinue_1405e77c0 = 1
};

// captures of the lambda: the result of the enclosing iteration
struct ReloadInfosLambda_1405e77c0
{
    ForEachResult_1405e77c0* pResult;

    // reloads one info and clears its changed flag; always asks to continue
    static ForEachResult_1405e77c0 Reload(TESTopicInfo_1405e77c0* pInfo)
    {
        FUN_140cdc660(DAT_145a73360, pInfo);
        pInfo->iFormFlags &= 0xffdfffff;
        return kContinue_1405e77c0;
    }
    ForEachResult_1405e77c0 operator()(TESTopic_1405e77c0* apTopic) const
    {
        ForEachResult_1405e77c0 e = kContinue_1405e77c0;
        for (uint32_t i = 0; e == kContinue_1405e77c0 && i < apTopic->uiInfoCount; ++i)
        {
            TESTopicInfo_1405e77c0* pInfo = apTopic->ppTopicInfos[i];
            e = Reload(pInfo);
        }
        *pResult = kContinue_1405e77c0;
        return *pResult;
    }
};

struct TopicArray_1405e77c0 : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator_1405e77c0
    {
        TESTopic_1405e77c0** p;
        TESTopic_1405e77c0*& operator*() const { return *p; }
        iterator_1405e77c0& operator++() { ++p; return *this; }
        bool operator!=(TESTopic_1405e77c0** o) const { return p != o; }
    };
    iterator_1405e77c0 begin() { iterator_1405e77c0 r; r.p = size == 0 ? 0 : static_cast<TESTopic_1405e77c0**>(data); return r; }
    TESTopic_1405e77c0** end() { return size == 0 ? 0 : static_cast<TESTopic_1405e77c0**>(data) + size; }

    ForEachResult_1405e77c0 FUN_1405e77c0(ReloadInfosLambda_1405e77c0& arFunctor);
};

ForEachResult_1405e77c0 TopicArray_1405e77c0::FUN_1405e77c0(ReloadInfosLambda_1405e77c0& arFunctor)
{
    ForEachResult_1405e77c0 eResult = kContinue_1405e77c0;
    iterator_1405e77c0 it = begin();
    TESTopic_1405e77c0** itEnd = end();
    for (; it != itEnd; ++it)
    {
        eResult = arFunctor(*it);
        if (eResult != kContinue_1405e77c0)
            break;
    }
    return eResult;
}
}   // namespace f4m_1405e77c0

// @f4 0x1405e7940
namespace f4m_1405e7940 {
// An element of the list: a flags word at +0x10.
struct FlaggedItem5e7940
{
	void*     unk00;    // 00
	void*     unk08;    // 08
	uint32_t  m_flags;  // 10
};

extern void* DAT_145a73360;

// Hands one element to the manager held in DAT_145a73360.
void FUN_140cdc660(void* a_manager, FlaggedItem5e7940* a_item);

// An array of element pointers (data +0, capacity +8, count +0x10).
struct FlaggedList5e7940
{
	FlaggedItem5e7940** m_data;      // 00
	uint32_t            m_capacity;  // 08
	uint32_t            unk0C;       // 0C
	uint32_t            m_size;      // 10

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	struct iterator
	{
		FlaggedItem5e7940** m_pos;

		iterator(FlaggedItem5e7940** a_pos) : m_pos(a_pos) {}
		FlaggedItem5e7940*& operator*() const { return *m_pos; }
		iterator& operator++() { ++m_pos; return *this; }
		bool operator!=(const iterator& a_other) const { return m_pos != a_other.m_pos; }
	};

	iterator begin() { return iterator(empty() ? 0 : m_data); }
	iterator end() { return iterator(empty() ? 0 : m_data + m_size); }

	int FUN_1405e7940();
};

// Hands every element to the manager, then clears flag bit 21 on it; always returns 1.
int FlaggedList5e7940::FUN_1405e7940()
{
	for (FlaggedItem5e7940* item : *this) {
		FUN_140cdc660(DAT_145a73360, item);
		item->m_flags &= ~0x200000u;
	}
	return 1;
}
}   // namespace f4m_1405e7940

// @f4 0x1405e79b0
namespace f4m_1405e79b0 {
struct Entry
{
    void* object;
    uint32_t id;
    uint32_t unk0C;
};

struct SearchState
{
    void* object;
    uint32_t id;
    uint32_t unk0C;
    uint32_t unk10;
};

struct FoundData
{
    uint32_t id;
    uint32_t unk04;
    uint32_t unk08;
};

struct SearchTarget
{
    FoundData* found;
    uint32_t id;
};

struct FindVisitor
{
    SearchState* state;
    int* result;
    SearchTarget* target;

    int operator()(Entry& entry) const
    {
        state->object = entry.object;
        state->id = entry.id;
        SearchState* current = state;
        SearchTarget* wanted = target;
        int visit = 1;
        if (current->id == wanted->id)
        {
            FoundData* found = wanted->found;
            found->id = current->id;
            found->unk04 = current->unk0C;
            found->unk08 = current->unk10;
            visit = 0;
        }
        *result = visit;
        return *result;
    }
};

struct EntryArray
{
    Entry* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;

    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }

    int FUN_1405e79b0(FindVisitor& visitor);
};

int EntryArray::FUN_1405e79b0(FindVisitor& visitor)
{
    int result = 1;
    for (Entry& entry : *this)
    {
        result = visitor(entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1405e79b0

// @f4 0x1405e7a50
namespace f4m_1405e7a50 {
extern "C" void FUN_140cdc9d0(void* object, void* element, uint32_t flags);

extern void* DAT_145a73360;

class ItemArray
{
public:
    void** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t FUN_1405e7a50(ItemArray* array)
{
    void** current = array->count == 0 ? 0 : array->items;
    void** end = array->count == 0 ? 0 : array->items + array->count;
    for (; current != end; ++current)
        FUN_140cdc9d0(DAT_145a73360, *current, 0);
    return 1;
}
}   // namespace f4m_1405e7a50

// @f4 0x1405e7ad0
namespace f4m_1405e7ad0 {
// An element of the list: a flags word at +0x10.
struct FlaggedItem5e7ad0
{
	void*     unk00;    // 00
	void*     unk08;    // 08
	uint32_t  m_flags;  // 10
};

extern void* DAT_145a73360;

// Hands one element to the manager held in DAT_145a73360.
void FUN_140cdc660(void* a_manager, FlaggedItem5e7ad0* a_item);

// An array of element pointers (data +0, capacity +8, count +0x10).
struct FlaggedList5e7ad0
{
	FlaggedItem5e7ad0** m_data;      // 00
	uint32_t            m_capacity;  // 08
	uint32_t            unk0C;       // 0C
	uint32_t            m_size;      // 10

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	struct iterator
	{
		FlaggedItem5e7ad0** m_pos;

		iterator(FlaggedItem5e7ad0** a_pos) : m_pos(a_pos) {}
		FlaggedItem5e7ad0*& operator*() const { return *m_pos; }
		iterator& operator++() { ++m_pos; return *this; }
		bool operator!=(const iterator& a_other) const { return m_pos != a_other.m_pos; }
	};

	iterator begin() { return iterator(empty() ? 0 : m_data); }
	iterator end() { return iterator(empty() ? 0 : m_data + m_size); }

	int FUN_1405e7ad0();
};

// Hands every element to the manager, then clears flag bit 21 on it; always returns 1.
int FlaggedList5e7ad0::FUN_1405e7ad0()
{
	for (FlaggedItem5e7ad0* item : *this) {
		FUN_140cdc660(DAT_145a73360, item);
		item->m_flags &= ~0x200000u;
	}
	return 1;
}
}   // namespace f4m_1405e7ad0

// @f4 0x1405e7b40
namespace f4m_1405e7b40 {
// addr: 0x1405e77c0
// src: public symbol PC_PDB_2019 0x1405e77c0
// BSTArray<TESTopic*>::ForEach with the lambda that reloads every info of a topic

struct BGSSaveLoadGame;

struct TESTopicInfo_1405e77c0
{
    void* vtbl;                 // 0x00
    void* pSourceFiles;         // 0x08
    uint32_t iFormFlags;        // 0x10
};

// BGSSaveLoadGame::LoadForm
bool FUN_140cdc660(BGSSaveLoadGame* apSaveLoad, TESTopicInfo_1405e77c0* apForm);

extern BGSSaveLoadGame* DAT_145a73360;

struct TESTopic_1405e77c0
{
    char pad00[0x50];
    TESTopicInfo_1405e77c0** ppTopicInfos;     // 0x50
    char pad58[0x8];
    uint32_t uiInfoCount;       // 0x60
};

enum ForEachResult_1405e77c0
{
    kStop_1405e77c0 = 0,
    kContinue_1405e77c0 = 1
};

// captures of the lambda: the result of the enclosing iteration
struct ReloadInfosLambda_1405e77c0
{
    ForEachResult_1405e77c0* pResult;

    // reloads one info and clears its changed flag; always asks to continue
    static ForEachResult_1405e77c0 Reload(TESTopicInfo_1405e77c0* pInfo)
    {
        FUN_140cdc660(DAT_145a73360, pInfo);
        pInfo->iFormFlags &= 0xffdfffff;
        return kContinue_1405e77c0;
    }
    ForEachResult_1405e77c0 operator()(TESTopic_1405e77c0* apTopic) const
    {
        ForEachResult_1405e77c0 e = kContinue_1405e77c0;
        for (uint32_t i = 0; e == kContinue_1405e77c0 && i < apTopic->uiInfoCount; ++i)
        {
            TESTopicInfo_1405e77c0* pInfo = apTopic->ppTopicInfos[i];
            e = Reload(pInfo);
        }
        *pResult = kContinue_1405e77c0;
        return *pResult;
    }
};

struct TopicArray_1405e77c0 : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator_1405e77c0
    {
        TESTopic_1405e77c0** p;
        TESTopic_1405e77c0*& operator*() const { return *p; }
        iterator_1405e77c0& operator++() { ++p; return *this; }
        bool operator!=(TESTopic_1405e77c0** o) const { return p != o; }
    };
    iterator_1405e77c0 begin() { iterator_1405e77c0 r; r.p = size == 0 ? 0 : static_cast<TESTopic_1405e77c0**>(data); return r; }
    TESTopic_1405e77c0** end() { return size == 0 ? 0 : static_cast<TESTopic_1405e77c0**>(data) + size; }

    ForEachResult_1405e77c0 FUN_1405e7b40(ReloadInfosLambda_1405e77c0& arFunctor);
};

ForEachResult_1405e77c0 TopicArray_1405e77c0::FUN_1405e7b40(ReloadInfosLambda_1405e77c0& arFunctor)
{
    ForEachResult_1405e77c0 eResult = kContinue_1405e77c0;
    iterator_1405e77c0 it = begin();
    TESTopic_1405e77c0** itEnd = end();
    for (; it != itEnd; ++it)
    {
        eResult = arFunctor(*it);
        if (eResult != kContinue_1405e77c0)
            break;
    }
    return eResult;
}
}   // namespace f4m_1405e7b40

// @f4 0x1405e7c00
namespace f4m_1405e7c00 {
// FUN_1405e7c00: hands each 32-bit value of a small array to FUN_1405e3cd0 with the visitor, in order, and stops at
// the first answer other than 1 (go on), returning it; returns 1 when all are visited. The array keeps up to two
// values in place (the local flag in the top bit of its capacity) and more on the heap. The array uses include/
// BSTArray.h for its size; the allocator follows CommonLibF4's BSTSmallArrayHeapAllocator (BSTArray.h) and is a private
// stand-in until include/ has it; the visitor is in own words.

class IdVisitor;

uint32_t FUN_1405e3cd0(IdVisitor& visitor, const uint32_t& id);

// src: CommonLibF4 BSTArray.h (BSTSmallArrayHeapAllocator)
class BSTSmallArrayHeapAllocator
{
public:
    void* data() { return _local ? _stack : _heap; }

    uint32_t _capacity : 31;
    uint32_t _local : 1;
    union
    {
        void* _heap;
        uint8_t _stack[8];
    };
};

struct SmallIdArray
{
    uint32_t FUN_1405e7c00(IdVisitor& visitor);

    bool empty() const { return base.size == 0; }
    uint32_t* begin() { return empty() ? 0 : static_cast<uint32_t*>(allocator.data()); }
    uint32_t* end() { return empty() ? 0 : static_cast<uint32_t*>(allocator.data()) + base.size; }

    BSTSmallArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t SmallIdArray::FUN_1405e7c00(IdVisitor& visitor)
{
    uint32_t result = 1;
    for (uint32_t id : *this)
    {
        result = FUN_1405e3cd0(visitor, id);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1405e7c00

// @f4 0x1405e7ca0
namespace f4m_1405e7ca0 {
// The virtual slots the walk uses.  src: reasoned name
struct ItemVtable
{
    char pad0[0x38];
    void* (*m_pGetTarget)(void* aSelf);  // +0x38
};

// One item in the list.  src: reasoned name
struct Item
{
    ItemVtable* m_pVtable;      // +0x00
    char pad8[0x1C - 0x08];
    unsigned int m_uiFlags1C;   // +0x1C
};

// The list of items.  src: reasoned name
struct ItemList
{
    Item** m_pItems;           // +0x00
    char pad8[0x10 - 0x08];
    unsigned int m_uiCount;    // +0x10
};

// Applies the item's target to it.  src: reasoned name
extern "C" void FUN_1405f49d0(Item* aItem, void* aTarget);

// A half-open range of item slots.  src: reasoned name
struct ItemRange
{
    Item** m_pFirst;  // +0x00
    Item** m_pLast;   // +0x08
};

// Builds the range, empty when the count is zero.  src: reasoned name
static __forceinline ItemRange GetRange(Item** aData, unsigned int aCount)
{
    ItemRange range;
    range.m_pFirst = NULL;
    range.m_pLast = NULL;
    if (aCount != 0)
    {
        range.m_pFirst = aData;
        range.m_pLast = aData + aCount;
    }
    return range;
}

// Updates every active item.
// src: reasoned name
int FUN_1405e7ca0(ItemList* self)
{
    Item** end = NULL;
    Item** it = NULL;
    if (self->m_uiCount)
        it = self->m_pItems;
    if (self->m_uiCount)
        end = self->m_pItems + self->m_uiCount;

    for (; it != end; ++it)
    {
        Item* item = *it;
        if (item == NULL)
            continue;
        unsigned char active = (unsigned char)(item->m_uiFlags1C >> 20);
        if ((active & 1) == 0)
            continue;
        void* target = item->m_pVtable->m_pGetTarget(item);
        if (target != NULL)
            FUN_1405f49d0(item, target);
    }
    return 1;
}
}   // namespace f4m_1405e7ca0

// @f4 0x1405e7d90
namespace f4m_1405e7d90 {
struct Entry {
    void* key;
    void* value;
};

struct Converter;
void* FUN_1400ba4a0(Converter* converter, const Entry* entry, bool flag);

class Visitor {
public:
    virtual void v00();
    virtual uint32_t Visit(void* key, void* converted);
};

struct VisitContext {
    Visitor* visitor;
    Converter* converter;
    const bool* flag;
};

struct EntryArray {
    __forceinline Entry* Data() {
        return (capacityFlags & 0x80000000) ? reinterpret_cast<Entry*>(&storage) : storage.heap;
    }
    __forceinline Entry* begin() {
        return size == 0 ? 0 : Data();
    }
    __forceinline Entry* end() {
        return size == 0 ? 0 : Data() + size;
    }

    uint32_t FUN_1405e7d90(VisitContext& context);

    uint32_t capacityFlags;
    uint32_t pad04;
    union {
        Entry* heap;
        uint8_t local[0x10];
    } storage;
    uint32_t size;
};

// Visits every entry until the visitor stops.
uint32_t EntryArray::FUN_1405e7d90(VisitContext& context) {
    Entry* it = begin();
    Entry* last = end();
    uint32_t result = 1;
    for (; it != last; ++it) {
        result = context.visitor->Visit(it->key, FUN_1400ba4a0(context.converter, it, *context.flag));
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1405e7d90

// @f4 0x1405e7eb0
namespace f4m_1405e7eb0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BGSBaseAlias
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual BGSBaseAlias* GetLinkedAlias();

    bool LinksToAlias() const { return ((flags >> 20) & 1) != 0; }
    void LinkToAlias(BGSBaseAlias* alias);
    void UpdateLinkedAliases() const;

    void* owner;
    uint32_t aliasID;
    uint32_t pad14;
    uint32_t pad18;
    uint32_t flags;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* ptr) : current(ptr) {}
        T& operator*() const { return *current; }
        iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const iterator& other) const { return current != other.current; }

        T* current;
    };

    iterator begin() { return iterator(size == 0 ? 0 : (T*)data); }
    iterator end() { return iterator(size == 0 ? 0 : (T*)data + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor);
};

// The per-alias step of TESQuest's alias linking: link each alias that wants it, then refresh its linked aliases.
struct LinkQuestAliasesFunctor
{
    BSContainer::ForEachResult operator()(BGSBaseAlias* alias) const
    {
        if (alias)
        {
            if (alias->LinksToAlias())
            {
                BGSBaseAlias* linked = alias->GetLinkedAlias();
                if (linked)
                    alias->LinkToAlias(linked);
            }
            alias->UpdateLinkedAliases();
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x1405e7eb0
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>::ForEach<LinkQuestAliasesFunctor>(const LinkQuestAliasesFunctor& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_1405e7eb0

// @f4 0x1405e7f40
namespace f4m_1405e7f40 {
class Element
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
};

class ElementArray
{
public:
    uint32_t FUN_1405e7f40();

    Element** elements;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_1405e7f40()
{
    Element** begin = count == 0 ? 0 : elements;
    Element** end = count == 0 ? 0 : elements + count;
    for (Element** element = begin; element != end; ++element)
    {
        Element* item = *element;
        if (item)
            item->unknown030();
    }
    return 1;
}
}   // namespace f4m_1405e7f40

// @f4 0x1405e7fa0
namespace f4m_1405e7fa0 {
struct SpecialRefData
{
    uint64_t key;               // 0x00
    uint32_t value;             // 0x08
    uint32_t pad0c;
};

class SpecialRefDataArray
{
public:
    uint32_t Add(const SpecialRefData& data);
};

struct Filter_1405e7fa0
{
    SpecialRefDataArray* array; // 0x00
    uint64_t key;               // 0x08
    char pad10[8];
    uint8_t b0;                 // 0x18
    uint8_t b1;                 // 0x19
    uint8_t b2;                 // 0x1a
    uint8_t b3;                 // 0x1b
};

struct Visitor_1405e7fa0
{
    SpecialRefData* current;    // 0x00
    int* result;                // 0x08
    Filter_1405e7fa0* filter;   // 0x10
};

bool FUN_1405dbcf0(SpecialRefData* data, uint8_t a, uint8_t b, uint8_t c, uint8_t d);

struct ElemArray_1405e7fa0
{
    SpecialRefData* data;       // 0x00
    uint32_t pad08[2];
    uint32_t size;              // 0x10

    SpecialRefData* begin() { return size == 0 ? 0 : data; }
    SpecialRefData* end() { return size == 0 ? 0 : data + size; }
};

int FUN_1405e7fa0(ElemArray_1405e7fa0* list, Visitor_1405e7fa0* v)
{
    SpecialRefData* it = list->begin();
    SpecialRefData* last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        v->current->key = it->key;
        v->current->value = it->value;
        Filter_1405e7fa0* f = v->filter;
        SpecialRefData* cur = v->current;
        if (cur->key == f->key && FUN_1405dbcf0(cur, f->b0, f->b1, f->b2, f->b3))
            f->array->Add(*cur);
        *v->result = 1;
        result = *v->result;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1405e7fa0
