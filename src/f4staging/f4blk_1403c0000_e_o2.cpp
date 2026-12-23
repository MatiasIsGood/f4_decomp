// src/f4staging/f4blk_1403c0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x1403ce0d0
namespace f4m_1403ce0d0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    unsigned capacity;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template <class P>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template <> template <>
// src: PC_PDB_2019 0x1403ce0d0
void BSTArray<NiPoint3, BSScrapArrayAllocator>::ConstructItems<const NiPoint3&>(unsigned aiStartIndex, unsigned aiCount, const NiPoint3& aP0)
{
    NiPoint3* next = static_cast<NiPoint3*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NiPoint3(aP0);
}
}   // namespace f4m_1403ce0d0

// @f4 0x1403ce4e0
namespace f4m_1403ce4e0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_1403ce4e0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1403ce4e0

// @f4 0x1403ce610
namespace f4m_1403ce610 {
// BSTScatterTableEntry of the water-update set: item pointer, next pointer. // src: PDB 1.10.155
struct WaterUpdateEntry
{
    void* item;
    WaterUpdateEntry* pNext;
};

// BSTSetBase of water-update callbacks: uiSize at 0x0C, table at 0x28. // src: PDB 1.10.155
struct WaterUpdateSet
{
    char gap0[0x0C];
    uint32_t uiSize;
    char gap10[0x18];
    WaterUpdateEntry* pTable;

    WaterUpdateEntry* end() const { return pTable != nullptr ? pTable + uiSize : nullptr; }
};

// The disabled flag captured by TESObjectCELL::SetWaterObjectsDisabled's lambda. // src: PDB 1.10.155
struct SetDisabledFunctor
{
    unsigned char abDisabled;
};

// BGSWaterCollisionManager::BGSWaterUpdateI::SetDisabled. // src: PDB 1.10.155
extern "C" void __fastcall FUN_1407d7a00(void* apObject, unsigned char aDisabled);

// An unused slot stops the scan; used ones are handed to the functor. // src: PDB 1.10.155
static bool IsEmpty(const WaterUpdateEntry* cur, const WaterUpdateEntry* end)
{
    return cur < end && cur->pNext == nullptr;
}

// BSTSetBase<...>::ForEach<lambda> // src: PDB 1.10.155
extern "C" void __fastcall FUN_1403ce610(WaterUpdateSet* aSet, const SetDisabledFunctor* arFunctor)
{
    WaterUpdateEntry* pTable = aSet->pTable;
    WaterUpdateEntry* entry = nullptr;
    WaterUpdateEntry* last = nullptr;
    WaterUpdateEntry* scanEnd = nullptr;

    if (pTable != nullptr)
    {
        entry = pTable;
        scanEnd = aSet->end();
        while (IsEmpty(entry, scanEnd))
            ++entry;
    }
    last = aSet->end();

    while (entry != last)
    {
        FUN_1407d7a00(entry->item, arFunctor->abDisabled);
        do
            ++entry;
        while (entry < scanEnd && entry->pNext == nullptr);
    }
}
}   // namespace f4m_1403ce610

// @f4 0x1403ce6b0
namespace f4m_1403ce6b0 {
// Walks a table of 16-byte reference entries and drops the manager's reference
// to each live entry.  src: reasoned from the disassembly

struct RefEntry {
    void* object;
    uint64_t count;
};

struct RefTable {
    uint8_t unknown0[0xc];
    uint32_t capacity;
    uint8_t unknown1[0x18];
    RefEntry* entries;
};

void* FUN_14012ad40();
void FUN_1401b9080(void* manager, void* object);

static bool IsEmpty(const RefEntry* cur, const RefEntry* end) {
    return cur < end && cur->count == 0;
}

void FUN_1403ce6b0(RefTable* table) {
    RefEntry* last = 0;
    RefEntry* it = 0;
    RefEntry* end = 0;
    if (table->entries) {
        it = table->entries;
        end = table->entries + table->capacity;
        while (IsEmpty(it, end)) {
            ++it;
        }
    }
    if (table->entries) {
        last = table->entries + table->capacity;
    }
    while (it != last) {
        void* object = it->object;
        FUN_1401b9080(FUN_14012ad40(), object);
        do {
            ++it;
        } while (IsEmpty(it, end));
    }
}
}   // namespace f4m_1403ce6b0

// @f4 0x1403ce760
namespace f4m_1403ce760 {
class TESObjectREFR;


namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

// A set stores only the key.
struct BSTSetKeyValuePolicy
{
};
template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    Key kKey;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
public:
    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Key, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
    typedef Key key_type;
    typedef BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>, Allocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >, 8> table_traits;
};

// The scatter table sits at +8 (two empty bases before it).
template <class Traits>
class BSTSetBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>, public BSTSetKeyValuePolicy,
                   public BSTScatterTableBase<typename Traits::table_traits>
{
public:
    typedef BSTScatterTableBase<typename Traits::table_traits> table_type;

    // Adapts a key-only functor for ForEachImpl.
    template <class F>
    struct SetForEachConstShimFunctor
    {
        BSContainer::ForEachResult operator()(const typename Traits::key_type& arKey) const { return (*pFunctor)(arKey); }
        const F* pFunctor;
    };

    template <class F>
    __forceinline void ForEach(const F& arFunctor) const
    {
        SetForEachConstShimFunctor<F> kShim = {&arFunctor};
        this->ForEachImpl(kShim);
    }
};



class TESObjectCELL
{
public:
    void AddReference(TESObjectREFR* apRef, bool abSkipList);
};
// src: reasoned names (only the parent cell at +0xb8 is used here)
class TESObjectREFR
{
public:
    char cRefData[0xb8];
    TESObjectCELL* pParentCell;
};

// The lambda passed to ForEach: add every reference back to its parent cell.
struct AddToParentCellFunctor
{
    BSContainer::ForEachResult operator()(TESObjectREFR* const& arpRef) const
    {
        if (arpRef && arpRef->pParentCell)
            arpRef->pParentCell->AddReference(arpRef, false);
        return BSContainer::kContinue;
    }
};

typedef BSTSetBase<BSTSetTraits<TESObjectREFR*, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> > TargetSet;

// BSTSetBase<...>::ForEach<AddToParentCellFunctor>; a lambda type cannot be named in a matching symbol, so the instantiation is written out here.
// src: PC_PDB_2019 0x1403ce760
void FUN_1403ce760(const TargetSet* apSet, const AddToParentCellFunctor& arFunctor)
{
    apSet->ForEach(arFunctor);
}
}   // namespace f4m_1403ce760

// @f4 0x1403ce800
namespace f4m_1403ce800 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_1403cca00(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_1403ce800(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_1403cca00(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1403ce800

// @f4 0x1403ce870
namespace f4m_1403ce870 {
// Hands every non-null pointer in the array to FUN_1427af590 on the global manager DAT_1458d0aa8; returns 1.
// Real name unknown.

struct GlobalManager1458d0aa8;
extern GlobalManager1458d0aa8* DAT_1458d0aa8;

struct ArrayEntry1403ce870;
void FUN_1427af590(GlobalManager1458d0aa8* manager, ArrayEntry1403ce870* entry);

struct EntryArray1403ce870 : BSTArrayHeapAllocator, BSTArrayBase
{
    ArrayEntry1403ce870** begin() { ArrayEntry1403ce870** p = 0; if (size) p = (ArrayEntry1403ce870**)data; return p; }
    ArrayEntry1403ce870** end() { ArrayEntry1403ce870** p = 0; if (size) p = (ArrayEntry1403ce870**)data + size; return p; }
};

int FUN_1403ce870(EntryArray1403ce870& entries)
{
    for (ArrayEntry1403ce870** it = entries.begin(), **last = entries.end(); it != last; ++it) {
        if (*it)
            FUN_1427af590(DAT_1458d0aa8, *it);
    }
    return 1;
}
}   // namespace f4m_1403ce870

// @f4 0x1403ce8d0
namespace f4m_1403ce8d0 {
// TESObjectCELL::CullChildrenOfMultibounds  // src: PDB 1.10.155

struct NiAVObject;

// NiAVObject vtable prefix  // src: CommonLibF4
struct NiAVObject
{
    virtual ~NiAVObject();
    virtual void DeleteThis();
};

// BSHandleRefObject : NiRefObject  // src: CommonLibF4
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject(); // 0x00
    virtual void DeleteThis();    // 0x08
    unsigned int m_uiRefCount;    // 0x08

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// TESObjectREFR  // src: PDB 1.10.155
struct TESObjectREFR
{
    unsigned char m_pad00[0x20];
    BSHandleRefObject BSHandleRefObject; // 0x20  // src: PDB 1.10.155
};

typedef int CELL_CULL_NODE; // TESObjectCELL::CELL_CULL_NODE  // src: PDB 1.10.155

// TESObjectCELL::CullChildrenOfMultibounds::__l15::<lambda>  // src: PDB 1.10.155
struct ShowHideRefFunctor
{
    CELL_CULL_NODE* aeAsProxyForNode;
    bool* abCull;
};

// TESObjectCELL::CullChildrenOfMultibounds::__l45::<lambda>  // src: PDB 1.10.155
struct CullChildFunctor
{
    ShowHideRefFunctor* fnShowHideRef;
};

// BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct AlwaysRenderChildrenIterator
{
    NiAVObject** pCurrent;
};

struct AlwaysRenderChildrenArray : BSTArrayHeapAllocator, BSTArrayBase
{
    AlwaysRenderChildrenIterator begin() const
    {
        AlwaysRenderChildrenIterator it;
        it.pCurrent = size == 0 ? nullptr : reinterpret_cast<NiAVObject**>(data);
        return it;
    }

    NiAVObject** end() const
    {
        return size == 0 ? nullptr : reinterpret_cast<NiAVObject**>(data) + size;
    }
};

void FUN_1403c9fb0(ShowHideRefFunctor* apFunctor, TESObjectREFR* apRef); // <lambda>::operator()
TESObjectREFR* FUN_140408580(NiAVObject* apObject);                     // TESObjectREFR::FindReferenceFor3D

// BSContainer::ForEachResult (BSVisit::BSVisitControl)  // src: PDB 1.10.155
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1,
};
}

// BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>::ForEach<cull lambda>  // src: PDB 1.10.155
BSContainer::ForEachResult FUN_1403ce8d0(AlwaysRenderChildrenArray* apChildren, const CullChildFunctor* apFunctor)
{
    AlwaysRenderChildrenIterator it[1];
    it[0] = apChildren->begin();
    NiAVObject** itEnd = apChildren->end();
    for (; it[0].pCurrent != itEnd; ++it[0].pCurrent) {
        TESObjectREFR* pRef = FUN_140408580(*it[0].pCurrent);
        if (pRef != nullptr) {
            pRef->BSHandleRefObject.IncRefCount();
            FUN_1403c9fb0(apFunctor->fnShowHideRef, pRef);
            pRef->BSHandleRefObject.DecRefCount();
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1403ce8d0

// @f4 0x1403cea20
namespace f4m_1403cea20 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_1403cc930(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_1403cea20(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_1403cc930(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1403cea20

// @f4 0x1403cea90
namespace f4m_1403cea90 {
void FUN_1403cfb70(void* self, void** value);

void FUN_1403cea90(void* self, void* value)
{
    void* saved = value;
    FUN_1403cfb70((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_1403cea90

// @f4 0x1403ceab0
namespace f4m_1403ceab0 {
// Walks a table of 16-byte reference entries and drops the manager's reference
// to each live entry.  src: reasoned from the disassembly

struct RefEntry {
    void* object;
    uint64_t count;
};

struct RefTable {
    uint8_t unknown0[0xc];
    uint32_t capacity;
    uint8_t unknown1[0x18];
    RefEntry* entries;
};

void* FUN_14012ad40();
void FUN_1401b8c10(void* manager, void* object);

static bool IsEmpty(const RefEntry* cur, const RefEntry* end) {
    return cur < end && cur->count == 0;
}

void FUN_1403ceab0(RefTable* table) {
    RefEntry* last = 0;
    RefEntry* it = 0;
    RefEntry* end = 0;
    if (table->entries) {
        it = table->entries;
        end = table->entries + table->capacity;
        while (IsEmpty(it, end)) {
            ++it;
        }
    }
    if (table->entries) {
        last = table->entries + table->capacity;
    }
    while (it != last) {
        void* object = it->object;
        FUN_1401b8c10(FUN_14012ad40(), object);
        do {
            ++it;
        } while (IsEmpty(it, end));
    }
}
}   // namespace f4m_1403ceab0

// @f4 0x1403ceb50
namespace f4m_1403ceb50 {
// addr: 0x1403ceb50
// src: public symbols PC_PDB_2019 0x1403ceb50
// BSTArray<NiPointer<NiNode>,BSTArrayHeapAllocator>::ForEach instantiated for a lambda in TESObjectCELL.cpp

class BSFadeNode_1403ceb50;

struct Flags_1403ceb50
{
    unsigned __int64 uFlags;
    bool GetBit(unsigned __int64 auiMask) const { return (uFlags & auiMask) != 0; }
    void SetBit(bool abSet, unsigned __int64 auiMask) { if (abSet) uFlags |= auiMask; else uFlags &= ~auiMask; }
};

class NiAVObject_1403ceb50
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual BSFadeNode_1403ceb50* IsFadeNode();

    bool GetFlag14() const { return kFlags.GetBit(0x4000); }


    char pad008[0x100];
    Flags_1403ceb50 kFlags;   // 0x108
};

class BSFadeNode_1403ceb50 : public NiAVObject_1403ceb50
{
public:
    char pad110[0x90];
    float fCurrentFade;      // 0x1A0
    float fCurrentDecalFade; // 0x1A4
    char pad1A8[0xC];
    float fFadeScale;        // 0x1B4
};

struct NiPointer_1403ceb50
{
    NiAVObject_1403ceb50* _ptr;
    operator NiAVObject_1403ceb50*() const { return _ptr; }
};

namespace BSContainer
{
    enum ForEachResult_1403ceb50
    {
        kStop = 0,
        kContinue = 1
    };
}

struct FadeLambda_1403ceb50
{
    void operator()(const NiPointer_1403ceb50& aspNode) const
    {
        NiAVObject_1403ceb50* pNode = aspNode;
        if (pNode && pNode->GetFlag14())
        {
            BSFadeNode_1403ceb50* pFade = pNode->IsFadeNode();
            if (pFade)
            {
                pFade->fFadeScale = 1.0f;
                pFade->fCurrentDecalFade = 1.0f;
                pFade->fCurrentFade = 1.0f;
                pFade->kFlags.SetBit(true, 0x2000000000ui64);
            }
        }
    }
};

class NodeArray_1403ceb50
{
public:
    NiPointer_1403ceb50* pData;
    uint32_t uiCapacity;
    uint32_t uiPad;
    uint32_t uiSize;

    bool empty() const { return uiSize == 0; }
    NiPointer_1403ceb50* begin() { return empty() ? 0 : pData; }
    NiPointer_1403ceb50* end() { return empty() ? 0 : pData + uiSize; }

    BSContainer::ForEachResult_1403ceb50 FUN_1403ceb50(const FadeLambda_1403ceb50& aFunc);
};

BSContainer::ForEachResult_1403ceb50 NodeArray_1403ceb50::FUN_1403ceb50(const FadeLambda_1403ceb50& aFunc)
{
    NiPointer_1403ceb50* pIt = begin();
    NiPointer_1403ceb50* pEnd = end();
    for (; pIt != pEnd; ++pIt)
        aFunc(*pIt);
    return BSContainer::kContinue;
}
}   // namespace f4m_1403ceb50

// @f4 0x1403cec00
namespace f4m_1403cec00 {
// Hands every entry of the array (by address) to the manager in DAT_1458e0ae8 (FUN_1424d8240); returns 1. Real
// names unknown.

struct Manager1403cec00;
extern Manager1403cec00* DAT_1458e0ae8;
void FUN_1424d8240(Manager1403cec00* manager, void** entry);

struct EntryArray1403cec00 : BSTArrayHeapAllocator, BSTArrayBase
{
    void** begin() { void** p = 0; if (size) p = (void**)data; return p; }
    void** end() { void** p = 0; if (size) p = (void**)data + size; return p; }
};

int FUN_1403cec00(EntryArray1403cec00& entries)
{
    for (void** it = entries.begin(), **last = entries.end(); it != last; ++it)
        FUN_1424d8240(DAT_1458e0ae8, it);
    return 1;
}
}   // namespace f4m_1403cec00

// @f4 0x1403cec60
namespace f4m_1403cec60 {
extern BSSpinLock DAT_145a05fd0;
void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);

struct Entry;
struct EntryProcessor;
extern EntryProcessor* DAT_1458e0ae8;
void FUN_1424d8240(EntryProcessor* processor, Entry*& entry);

// Walks the items of an EntryArray.
class EntryIterator {
public:
    EntryIterator() : position(0) {}
    Entry*& operator*() const { return *position; }
    EntryIterator& operator++() {
        ++position;
        return *this;
    }
    bool operator!=(const EntryIterator& other) const { return position != other.position; }

    Entry** position;
};

// A BSTArray of entries on the heap.
struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    EntryIterator begin() {
        EntryIterator it;
        if (size) {
            it.position = static_cast<Entry**>(data);
        }
        return it;
    }
    EntryIterator end() {
        EntryIterator it;
        if (size) {
            it.position = static_cast<Entry**>(data) + size;
        }
        return it;
    }
};

// Hands every entry to the global processor under the global lock.
void FUN_1403cec60(EntryArray* entries) {
    FUN_141b10930(&DAT_145a05fd0);
    for (Entry*& entry : *entries) {
        FUN_1424d8240(DAT_1458e0ae8, entry);
    }
    FUN_141b10bf0(&DAT_145a05fd0);
}
}   // namespace f4m_1403cec60

// @f4 0x1403ced00
namespace f4m_1403ced00 {
void FUN_1403cfd50(void* self, void** value);

void FUN_1403ced00(void* self, void* value)
{
    void* saved = value;
    FUN_1403cfd50((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_1403ced00

// @f4 0x1403cedd0
namespace f4m_1403cedd0 {
// An entry stored in a grid cell; the byte at 0x44 holds its kind.
struct GridEntry
{
    uint8_t pad00[0x44];
    uint8_t kind;  // 0x44
};

// A square grid of entries, size cells on each side.
struct EntryGrid
{
    uint8_t pad00[0x10];
    uint32_t size;  // 0x10
};

struct EntryVisitor;

GridEntry** FUN_1401d2d00(EntryGrid* grid, uint32_t x, uint32_t y);
int FUN_1403c8550(EntryVisitor* visitor, GridEntry* entry);

// Visits every grid entry of kind 8, starting at startEntry when one is given, until the visitor stops returning 1.
int FUN_1403cedd0(EntryGrid* grid, EntryVisitor* visitor, GridEntry* startEntry)
{
    int result = 1;
    for (uint32_t x = 0; x < grid->size && result == 1; ++x)
    {
        for (uint32_t y = 0; y < grid->size && result == 1; ++y)
        {
            GridEntry* entry = *FUN_1401d2d00(grid, x, y);
            if (entry && entry->kind == 8)
            {
                if (startEntry)
                {
                    if (startEntry != entry)
                    {
                        continue;
                    }
                    startEntry = 0;
                }
                result = FUN_1403c8550(visitor, entry);
            }
        }
    }
    return result;
}
}   // namespace f4m_1403cedd0

// @f4 0x1403cee80
namespace f4m_1403cee80 {
struct ItemArray_1403cee80
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

struct Holder_1403cee80
{
    char pad00[0xd8];
    ItemArray_1403cee80 items;  // 0xd8
};

struct Owner_1403cee80
{
    char pad00[0xd0];
    Holder_1403cee80* holder;   // 0xd0

    void FUN_1403cee80();
};

extern void* DAT_1458d0aa8;
void FUN_1427af590(void* manager, void* item);

void Owner_1403cee80::FUN_1403cee80()
{
    Holder_1403cee80* h = holder;
    if (h)
    {
        ItemArray_1403cee80& a = h->items;
        void** it = a.begin();
        void** last = a.end();
        for (; it != last; ++it)
            if (*it) FUN_1427af590(DAT_1458d0aa8, *it);
    }
}
}   // namespace f4m_1403cee80

// @f4 0x1403cef30
namespace f4m_1403cef30 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct Handle_1403cef30
{
    char pad00[0x20];
    struct Ref
    {
        virtual ~Ref();
        virtual void DeleteThis();
        long refs;              // 0x08
    } ref;                      // 0x20 (refs at 0x28)
    char pad30[0x10];
};

struct Child_1403cef30;
Handle_1403cef30* FUN_140408580(Child_1403cef30* child);
void FUN_1403c9fb0(void* ctx, Handle_1403cef30* handle);

struct Owner_1403cef30
{
    char pad00[0x128];
    Child_1403cef30** children;     // 0x128
    uint16_t pad130;
    uint16_t count;                 // 0x132

    int FUN_1403cef30(void** ctx);
};

int Owner_1403cef30::FUN_1403cef30(void** ctx)
{
    uint32_t i = 0;
    bool done = false;
    while (!done)
    {
        if (i >= count)
        {
            done = true;
        }
        else
        {
            Child_1403cef30* child = children[i];
            if (child)
            {
                Handle_1403cef30* h = FUN_140408580(child);
                if (h)
                {
                    _InterlockedIncrement(&h->ref.refs);
                    FUN_1403c9fb0(*ctx, h);
                    Handle_1403cef30::Ref* r = &h->ref;
                    if ((AtomicDecrement(&r->refs) & 0x3ff) == 0)
                        r->DeleteThis();
                }
            }
            ++i;
        }
    }
    return true;
}
}   // namespace f4m_1403cef30

// @f4 0x1403cefd0
namespace f4m_1403cefd0 {
struct RunAnimationsParams;
class NiAVObject;
class TESObjectREFR;

namespace CELLJobs
{
    void Queue3D(NiAVObject* apObject, const RunAnimationsParams& arParams, bool abFlag);
}

struct TESObjectREFRVTable
{
    void (*methods[0x5b0 / sizeof(void*)])();
    void* (*GetReferenceData)(TESObjectREFR* apThis);
};

class TESObjectREFR
{
public:
    const TESObjectREFRVTable* vtable;

    void* GetReferenceData()
    {
        return vtable->GetReferenceData(this);
    }
};

class NiAVObject
{
public:
    uint8_t objectState[0x110];
    TESObjectREFR* userData;
};

class NiNode : public NiAVObject
{
public:
    uint64_t nodeFlags;
    uint64_t childArrayVtable;
    NiAVObject** childrenBase;
    uint16_t childrenCapacity;
    uint16_t childrenCount;

    bool GetChildAt(uint32_t auiIndex, NiAVObject*& arpChild) const
    {
        if (auiIndex >= childrenCount)
            return false;
        arpChild = childrenBase[auiIndex];
        return true;
    }

    int32_t FUN_1403cefd0(const RunAnimationsParams* const& arpParams);
};

int32_t NiNode::FUN_1403cefd0(const RunAnimationsParams* const& arpParams)
{
    uint32_t uiIndex = 0;
    NiAVObject* pChild = 0;
    while (GetChildAt(uiIndex, pChild))
    {
        if (pChild)
        {
            TESObjectREFR* pRef = pChild->userData;
            if (!pRef || !pRef->GetReferenceData())
            {
                CELLJobs::Queue3D(pChild, *arpParams, true);
            }
        }
        ++uiIndex;
    }
    return 1;
}
}   // namespace f4m_1403cefd0
