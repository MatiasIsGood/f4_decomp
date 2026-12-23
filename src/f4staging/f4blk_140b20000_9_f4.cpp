// src/f4staging/f4blk_140b20000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"

// @f4 0x140b29550
namespace f4m_140b29550 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and
// BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4b9d0[];
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The core of BSTSmallArrayHeapAllocator<8>: the capacity, a "local storage" bit, then the heap block or the
// local items.  src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
struct Unknown140b29550SmallAllocator {
    uint32_t capacity : 31;
    uint32_t local : 1;
    void* data;
};

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown140b29550ScrapAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown140b29550SmallFunctor {
    const void* const* vtable;
    Unknown140b29550SmallAllocator* allocator;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140b29550ScrapFunctor {
    const void* const* vtable;
    Unknown140b29550ScrapAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::~BSTArrayBase,
// BSTSmallArrayHeapAllocatorCore::Deallocate)
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();
void FUN_141b11be0(Unknown140b29550SmallAllocator* allocator) throw();

// A BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >.
struct Unknown140b29550IndexArray {
    Unknown140b29550IndexArray()
    {
        allocator.capacity = 0;
        allocator.local = 1;
        FUN_141b10d00(&base);
    }
    ~Unknown140b29550IndexArray()
    {
        if (allocator.local || allocator.data) {
            FUN_141b11be0(&allocator);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    uint16_t* GetData()
    {
        uint16_t* pData;
        if (allocator.local) {
            pData = reinterpret_cast<uint16_t*>(&allocator.data);
        } else {
            pData = static_cast<uint16_t*>(allocator.data);
        }
        return pData;
    }

    void Add(const uint16_t& item)
    {
        Unknown140b29550SmallFunctor functor;
        functor.vtable = DAT_142c4b9d0;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint16_t));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&GetData()[index]) uint16_t(item);
        }
    }

    Unknown140b29550SmallAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >::BSTArray(const BSTArray&).  src: f4decomp_symbols.json
Unknown140b29550IndexArray* FUN_140a9a000(Unknown140b29550IndexArray* array, const Unknown140b29550IndexArray& aCopy);

// src: f4decomp_symbols.json
class ExtraDataList {
public:
    bool CompareListForUI(const ExtraDataList& other) const;
};

// A BSTSmartPointer<ExtraDataList>.
class Unknown140b29550ExtraPtr {
public:
    ExtraDataList& operator*() const { return *pointer; }
    ExtraDataList* operator->() const { return pointer; }

    ExtraDataList* pointer;
};

// A stack of an inventory item: its extra data at 0x18.  src: PC_PDB_2019 (BGSInventoryItem::Stack)
class Unknown140b29550Stack {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Unknown140b29550ExtraPtr extra;
};

// One entry of the list being built: a stack and the indices that share its extra data.
struct Unknown140b29550EntryInfo {
    const Unknown140b29550Stack* stack;
    Unknown140b29550IndexArray indices;
};

// A position in the list.
class Unknown140b29550Iterator {
public:
    explicit Unknown140b29550Iterator(Unknown140b29550EntryInfo* item) : item(item) {}
    Unknown140b29550EntryInfo& operator*() const { return *item; }
    Unknown140b29550Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown140b29550Iterator& other) const { return item != other.item; }

    Unknown140b29550EntryInfo* item;
};

// A BSScrapArray of entries.
struct Unknown140b29550EntryArray {
    Unknown140b29550Iterator begin()
    {
        Unknown140b29550EntryInfo* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Unknown140b29550EntryInfo*>(allocator.data);
        }
        return Unknown140b29550Iterator(first);
    }
    Unknown140b29550Iterator end()
    {
        Unknown140b29550EntryInfo* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140b29550EntryInfo*>(allocator.data) + base.size;
        }
        return Unknown140b29550Iterator(last);
    }

    void Add(const Unknown140b29550EntryInfo& item)
    {
        Unknown140b29550ScrapFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown140b29550EntryInfo));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown140b29550EntryInfo* slot = static_cast<Unknown140b29550EntryInfo*>(allocator.data) + index;
            if (slot) {
                slot->stack = item.stack;
                FUN_140a9a000(&slot->indices, item.indices);
            }
        }
    }

    Unknown140b29550ScrapAllocator allocator;
    BSTArrayBase base;
};

class Unknown140b29550Item;

// The object asked whether an item belongs in the list.
class Unknown140b29550Filter {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual bool Unk1a8(const Unknown140b29550Item& item, uint16_t index);

    bool Accepts(const Unknown140b29550Item& item, uint16_t index) { return Unk1a8(item, index); }
};

// The lambda's captures, all by reference.
struct Unknown140b29550Lambda {
    uint32_t FUN_140b29550(const Unknown140b29550Stack& arStack) const;

    Unknown140b29550EntryArray* entries;
    uint16_t* index;
    Unknown140b29550Filter** filter;
    Unknown140b29550Item* item;
};

// Adds the index of the stack to every entry whose extra data the comparison does not reject; when there is none
// and the filter accepts the item, starts a new entry for the stack. Moves on to the next index.
// src: PC_PDB_2019 0x140b29550
uint32_t Unknown140b29550Lambda::FUN_140b29550(const Unknown140b29550Stack& arStack) const
{
    bool found = false;
    for (auto& entry : *entries) {
        if (!arStack.extra->CompareListForUI(*entry.stack->extra)) {
            entry.indices.Add(*index);
            found = true;
        }
    }
    if (!found) {
        if ((*filter)->Accepts(*item, *index)) {
            Unknown140b29550EntryInfo newEntryInfo;
            newEntryInfo.stack = &arStack;
            newEntryInfo.indices.Add(*index);
            entries->Add(newEntryInfo);
        }
    }
    ++*index;
    return 1;
}
}   // namespace f4m_140b29550

// @f4 0x140b29c00
namespace f4m_140b29c00 {
class TESBoundObject;

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* entry) : pEntry(entry) {}
    BSTArrayIterator(const BSTArrayIterator& other) : pEntry(other.pEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    bool operator!=(const BSTArrayIterator& other) const { return pEntry != other.pEntry; }
private:
    T* pEntry;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() const
    {
        if (!size)
            return iterator(0);
        return iterator(static_cast<T*>(data));
    }
    iterator end() const
    {
        return iterator(size ? static_cast<T*>(data) + size : 0);
    }
};

class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:

    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class BGSInventoryItem
{
public:
    class Stack;
    TESBoundObject* pObject;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event>
{
public:
    BSTArray<BGSInventoryItem> Items;  // name is a guess
    float fCachedWeight;               // name is a guess
    BSPointerHandle<TESObjectREFR> hOwner;  // name is a guess
    BSReadWriteLock Lock;              // name is a guess
};

namespace InventoryUserUIUtils { class ItemSorter; }
class InvInterfaceStateChangeEvent;
class lambda_bf11cf91709535ee2ea95b273924fc17;
class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent>
{
public:
    template <class Validator, class Sorter>
    void AddEntries(const Validator& arValidationFunc, const Sorter& arSortingFunc);

    BSPointerHandle<TESObjectREFR> hInventoryRef;
};

// Stands in for the per-item lambda of AddEntries (its compiler-generated name); it captures by reference.
struct lambda_0f881832d1ec985b3fd5319fc03fb414
{
    const lambda_bf11cf91709535ee2ea95b273924fc17& validation;
    InventoryUserUIInterface* owner;
    const InventoryUserUIUtils::ItemSorter& sorting;
};

namespace BSContainer { enum ForEachResult { kStop, kContinue }; }  // enumerator names are guesses
BSContainer::ForEachResult FUN_140b29160(const lambda_0f881832d1ec985b3fd5319fc03fb414&, BGSInventoryItem&);

// src: PC_PDB_2019 0x140b29c00
template <>
void InventoryUserUIInterface::AddEntries(
    const lambda_bf11cf91709535ee2ea95b273924fc17& arValidationFunc,
    const InventoryUserUIUtils::ItemSorter& arSortingFunc)
{
    NiPointer<TESObjectREFR> spcontainerRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hInventoryRef, spcontainerRef);
    if (spcontainerRef) {
        BGSInventoryList* list = spcontainerRef->pInventoryList;
        if (list) {
            lambda_0f881832d1ec985b3fd5319fc03fb414 visitor = { arValidationFunc, this, arSortingFunc };
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(list->Lock);
            BSTArray<BGSInventoryItem>::iterator item = list->Items.begin();
            BSTArray<BGSInventoryItem>::iterator end = list->Items.end();
            for (; item != end; ++item) {
                if (FUN_140b29160(visitor, *item) != BSContainer::kContinue)
                    break;
            }
        }
    }
}
}   // namespace f4m_140b29c00

// @f4 0x140b29e90
namespace f4m_140b29e90 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap (the order is kept).
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    // Removes elements by moving the last ones into their place (the order is not kept).
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMove = uiTail < auiCount ? uiTail : auiCount;
        MoveItems(Allocator::data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 (BSTTuple)
template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(const BSTTuple& arRhs) : first(arRhs.first), second(arRhs.second) {}

    T1 first;
    T2 second;
};

class TESBoundObject;

typedef BSTTuple<TESBoundObject*, unsigned int> ObjectCount;   // an object and a count

// The lambda in ExamineMenu.cpp that marks the entries of one object and count for removal.
class lambda_9dd1f8a3abbb304b62e7b18a3253cd07
{
public:
    bool IsMatch(const ObjectCount& arEntry) const
    {
        const ObjectCount kEntry = arEntry;
        if (kEntry.first != rpObject)
            return false;
        return kEntry.second == ruiCount;
    }

    BSContainer::ForEachResult operator()(const ObjectCount& arEntry, bool& rbRemove) const
    {
        if (IsMatch(arEntry))
            rbRemove = true;
        return BSContainer::Continue;
    }

    TESBoundObject* const& rpObject;
    const unsigned int& ruiCount;
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x140b29e90
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    BSTArrayIterator<T> it = begin();
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<ObjectCount, BSScrapArrayAllocator>::ConditionalRemove<lambda_9dd1f8a3abbb304b62e7b18a3253cd07>(
    const lambda_9dd1f8a3abbb304b62e7b18a3253cd07& aFunctor, bool abRemoveFast);
}   // namespace f4m_140b29e90
