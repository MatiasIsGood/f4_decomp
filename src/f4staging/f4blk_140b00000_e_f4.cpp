// src/f4staging/f4blk_140b00000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"

// @f4 0x140b0e270
namespace f4m_140b0e270 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and
// BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4b9d0[];
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The core of BSTSmallArrayHeapAllocator: the capacity and a "local storage" flag.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown140b0e270SmallFunctor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140b0e270ScrapFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();

class Unknown140b0e270IndexArray;

// BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >::BSTArray(const BSTArray&).  src: f4decomp_symbols.json
void FUN_140a9a000(Unknown140b0e270IndexArray* apArray, const Unknown140b0e270IndexArray& arCopy);

// A BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >.  src: PC_PDB_2019 (layout)
class Unknown140b0e270IndexArray {
public:
    Unknown140b0e270IndexArray()
    {
        allocator.uiCapacity = 0;
        allocator.bLocal = 1;
        FUN_141b10d00(&base);
    }
    Unknown140b0e270IndexArray(const Unknown140b0e270IndexArray& arCopy) { FUN_140a9a000(this, arCopy); }
    ~Unknown140b0e270IndexArray()
    {
        if (Data()) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    uint16_t* Data()
    {
        uint16_t* pData;
        if (allocator.bLocal) {
            pData = local;
        } else {
            pData = static_cast<uint16_t*>(heap);
        }
        return pData;
    }

    void Add(const uint16_t& item)
    {
        Unknown140b0e270SmallFunctor functor;
        functor.vtable = DAT_142c4b9d0;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiCapacity, sizeof(uint16_t));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            uint16_t* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint16_t local[4];
    };
    BSTArrayBase base;
};


class ExtraDataList;

// The extra data of a stack of items.  src: f4decomp_symbols.json (ExtraDataList::CompareListForUI)
class ExtraDataList {
public:
    bool CompareListForUI(const ExtraDataList& arOther) const;
};

// A BSTSmartPointer<ExtraDataList>.  src: PC_PDB_2019 (BGSInventoryItem::Stack::spExtra)
class Unknown140b0e270ExtraPtr {
public:
    ExtraDataList* operator->() const { return pObject; }
    ExtraDataList& operator*() const { return *pObject; }

    ExtraDataList* pObject;
};

// A stack of an inventory item.  src: PC_PDB_2019 BGSInventoryItem::Stack
class Unknown140b0e270Stack {
public:
    virtual ~Unknown140b0e270Stack();

    uint32_t uiRefCount;
    Unknown140b0e270Stack* spNextStack;
    Unknown140b0e270ExtraPtr spExtra;
    uint32_t uiCount;
    uint16_t usFlags;
};

// The stacks that show as one entry, and their indices.  src: PC_PDB_2019 0x140b0e270 (local newEntryInfo)
struct Unknown140b0e270EntryInfo {
    const Unknown140b0e270Stack* pStack;
    Unknown140b0e270IndexArray StackIndices;
};

// A position in the entry array.
class Unknown140b0e270Iterator {
public:
    explicit Unknown140b0e270Iterator(Unknown140b0e270EntryInfo* item) : item(item) {}
    Unknown140b0e270EntryInfo*& Get() { return item; }
    Unknown140b0e270EntryInfo& operator*() const { return *item; }
    Unknown140b0e270Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140b0e270Iterator& other) const { return item != other.item; }

    Unknown140b0e270EntryInfo* item;
};

// A BSScrapArray<EntryInfo>.
class Unknown140b0e270EntryArray {
public:
    Unknown140b0e270Iterator begin()
    {
        Unknown140b0e270EntryInfo* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Unknown140b0e270EntryInfo*>(allocator.data);
        }
        return Unknown140b0e270Iterator(first);
    }
    Unknown140b0e270Iterator end()
    {
        Unknown140b0e270EntryInfo* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140b0e270EntryInfo*>(allocator.data) + base.size;
        }
        return Unknown140b0e270Iterator(last);
    }

    void Add(const Unknown140b0e270EntryInfo& item)
    {
        Unknown140b0e270ScrapFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown140b0e270EntryInfo));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown140b0e270EntryInfo*>(allocator.data) + index) Unknown140b0e270EntryInfo(item);
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

class Unknown140b0e270Item;

// Decides whether a stack is listed.
class Unknown140b0e270Filter {
public:
    virtual bool operator()(const Unknown140b0e270Item& arItem, uint16_t ausIndex) = 0;
};

// The result of one visit.  src: PC_PDB_2019 BSContainer::ForEachResult
enum Unknown140b0e270Result {
    kStop = 0,
    kContinue = 1,
};

// The lambda that sorts the stacks of an item into entries.  src: PC_PDB_2019 0x140b0e270
struct Unknown140b0e270 {
    Unknown140b0e270EntryArray& entries;
    uint16_t& usIndex;
    Unknown140b0e270Filter& filter;
    const Unknown140b0e270Item& item;

    // operator(): adds the stack to the entry whose extra data matches, or makes a new entry when the filter lets it.
    Unknown140b0e270Result FUN_140b0e270(const Unknown140b0e270Stack& arStack) const;
};

Unknown140b0e270Result Unknown140b0e270::FUN_140b0e270(const Unknown140b0e270Stack& arStack) const
{
    bool bFound = false;
    for (auto& entry : entries) {
        if (!arStack.spExtra->CompareListForUI(*entry.pStack->spExtra)) {
            entry.StackIndices.Add(usIndex);
            bFound = true;
        }
    }
    if (!bFound && filter(item, usIndex)) {
        Unknown140b0e270EntryInfo newEntryInfo;
        newEntryInfo.pStack = &arStack;
        newEntryInfo.StackIndices.Add(usIndex);
        entries.Add(newEntryInfo);
    }
    ++usIndex;
    return kContinue;
}
}   // namespace f4m_140b0e270

// @f4 0x140b0e5e0
namespace f4m_140b0e5e0 {
class TESBoundObject;

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator(const BSTArrayIterator& aRhs) : pEntry(aRhs.pEntry) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }

    template <class Visitor>
    BSContainer::ForEachResult ForEach(Visitor& visit) const
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (current != last) {
            result = visit(*current);
            if (result != BSContainer::kContinue)
                break;
            ++current;
        }
        return result;
    }
};

class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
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

class ContainerMenuBase
{
public:
    class ItemSorter;
};
class InvInterfaceStateChangeEvent;
// Stands for the anonymous <lambda_7fe1c1d2ea0b83bb8783bb95b160ac89> validation lambda.
class lambda_7fe1c1d2ea0b83bb8783bb95b160ac89;
class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent>
{
public:
    template <class Validator, class Sorter>
    void AddEntries(const Validator& arValidationFunc, const Sorter& arSortingFunc);

    BSPointerHandle<TESObjectREFR> hInventoryRef;
};

// Name is ours: the original is the anonymous <lambda_3dafc9562918b247d90c56c317a96471>;
// FUN_140b0d8d0 is its operator().
struct EntryVisitor;
BSContainer::ForEachResult FUN_140b0d8d0(const EntryVisitor&, BGSInventoryItem&);

struct EntryVisitor
{
    const lambda_7fe1c1d2ea0b83bb8783bb95b160ac89& validation;
    InventoryUserUIInterface* owner;
    const ContainerMenuBase::ItemSorter& sorting;

    BSContainer::ForEachResult operator()(BGSInventoryItem& item) const
    {
        return FUN_140b0d8d0(*this, item);
    }
};

// src: PC_PDB_2019 0x140b0e5e0
template <>
void InventoryUserUIInterface::AddEntries(
    const lambda_7fe1c1d2ea0b83bb8783bb95b160ac89& arValidationFunc,
    const ContainerMenuBase::ItemSorter& arSortingFunc)
{
    NiPointer<TESObjectREFR> spcontainerRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hInventoryRef, spcontainerRef);
    if (spcontainerRef) {
        BGSInventoryList* list = spcontainerRef->pInventoryList;
        if (list) {
            EntryVisitor visitor = { arValidationFunc, this, arSortingFunc };
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(list->Lock);
            list->Items.ForEach(visitor);
        }
    }
}
}   // namespace f4m_140b0e5e0

// @f4 0x140b0e6d0
namespace f4m_140b0e6d0 {
class TESBoundObject;

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator(const BSTArrayIterator& aRhs) : pEntry(aRhs.pEntry) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }

    template <class Visitor>
    BSContainer::ForEachResult ForEach(Visitor& visit) const
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (current != last) {
            result = visit(*current);
            if (result != BSContainer::kContinue)
                break;
            ++current;
        }
        return result;
    }
};

class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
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

class ContainerMenuBase
{
public:
    class ItemSorter;
    class IValidFunc;
};
class InvInterfaceStateChangeEvent;
class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent>
{
protected:
    template <class Validator, class Sorter>
    void AddEntries(const Validator& arValidationFunc, const Sorter& arSortingFunc);

public:
    BSPointerHandle<TESObjectREFR> hInventoryRef;
};

// Name is ours: the original is the anonymous <lambda_dfe16f1f34cd310db60cc908a919e8a2>;
// FUN_140b0dc60 is its operator().
struct ContainerMenuEntryVisitor;
BSContainer::ForEachResult FUN_140b0dc60(const ContainerMenuEntryVisitor&, BGSInventoryItem&);

struct ContainerMenuEntryVisitor
{
    const ContainerMenuBase::IValidFunc& validation;
    InventoryUserUIInterface* owner;
    const ContainerMenuBase::ItemSorter& sorting;

    BSContainer::ForEachResult operator()(BGSInventoryItem& item) const
    {
        return FUN_140b0dc60(*this, item);
    }
};

// src: PC_PDB_2019 0x140b0e6d0
template <>
void InventoryUserUIInterface::AddEntries(
    const ContainerMenuBase::IValidFunc& arValidationFunc,
    const ContainerMenuBase::ItemSorter& arSortingFunc)
{
    NiPointer<TESObjectREFR> spcontainerRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hInventoryRef, spcontainerRef);
    if (spcontainerRef) {
        BGSInventoryList* list = spcontainerRef->pInventoryList;
        if (list) {
            ContainerMenuEntryVisitor visitor = { arValidationFunc, this, arSortingFunc };
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(list->Lock);
            list->Items.ForEach(visitor);
        }
    }
}
}   // namespace f4m_140b0e6d0

// @f4 0x140b0e7e0
namespace f4m_140b0e7e0 {
// src: PC_PDB_2019 0x140b0e7e0
// BSTArray<InventoryUserUIInterfaceEntry,BSTArrayHeapAllocator>::ConditionalRemove<lambda>(const lambda& aFunctor,
//     bool abRemoveFast) (Game/Interface/Menus/ContainerMenuBase.cpp): walks the menu's inventory entries and drops
// the ones whose object needs a partial update, announcing each removal by index. Its lambda's type name cannot be
// written in source, so it is a FUN_ member here.

// BSTArrayBase destructor (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);

class TESBoundObject;

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

struct PartialUpdateRemoveFunctor140b0e7e0;

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        ~iterator() {}

        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        T& operator*() const { return *pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }

        T* pItem;
    };

    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }

    __forceinline iterator begin() { return iterator(this->size == 0 ? 0 : (T*)this->data); }
    __forceinline iterator end() { return iterator(this->size == 0 ? 0 : (T*)this->data + this->size); }
    __forceinline iterator at(unsigned int auiIndex) { return iterator(this->size == 0 ? 0 : (T*)this->data + auiIndex); }

    // Remove (not bound yet)
    void FUN_140af80e0(unsigned int auiIndex, unsigned int auiCount);

    __forceinline void RemoveFast(unsigned int auiIndex, unsigned int auiCount)
    {
        unsigned int uiRest = this->size - auiIndex - auiCount;
        unsigned int uiMoveCount = uiRest < auiCount ? uiRest : auiCount;
        T* items = (T*)this->data + auiIndex;
        for (unsigned int i = 0; i < auiCount; ++i)
            items[i].~T();
        MoveItems(this->data, auiIndex, this->size - uiMoveCount, uiMoveCount, sizeof(T));
        this->size -= auiCount;
    }

    // ConditionalRemove<lambda>
    void FUN_140b0e7e0(const PartialUpdateRemoveFunctor140b0e7e0& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (it != end() && result == BSContainer::kContinue) {
            bool bShouldDelete = false;
            result = aFunctor(*it, bShouldDelete);
            if (bShouldDelete) {
                if (abRemoveFast) {
                    unsigned int index = (unsigned int)(it.pItem - (T*)this->data);
                    RemoveFast(index, 1);
                    it = at(index);
                } else {
                    unsigned int index = (unsigned int)(it.pItem - (T*)this->data);
                    FUN_140af80e0(index, 1);
                    it = at(index);
                }
            } else {
                ++it;
            }
        }
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

namespace InventoryInterface {

// src: PC_PDB_2019 (InventoryInterface::Handle; its destructor is FUN_1401a3530)
struct Handle
{
    ~Handle() { FUN_1401a3530(); }
    void FUN_1401a3530();

    uint32_t uiID;
};

}   // namespace InventoryInterface

// src: PC_PDB_2019 (InventoryUserUIInterfaceEntry, reduced)
struct InventoryUserUIInterfaceEntry
{
    InventoryInterface::Handle hItem;           // 00
    BSTSmallArray<unsigned short, 4> StacksA;   // 08
};

// src: PC_PDB_2019 (BGSInventoryInterface)
class BGSInventoryInterface
{
public:
    TESBoundObject* GetObjectA(const uint32_t& arHandleID) const;
};
extern BGSInventoryInterface* DAT_1458d4980;   // BGSInventoryInterface::pinstanceS

namespace InventoryUserUIUtils {
bool ShouldPerformPartialUpdate(const TESBoundObject* apObject, const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& arObjects,
                                bool abFirst, bool abSecond);
}

// src: PC_PDB_2019 (InvInterfaceStateChangeEvent)
struct InvInterfaceStateChangeEvent
{
    InvInterfaceStateChangeEvent(uint32_t auiChangeType, uint32_t auiIndex) : uiChangeType(auiChangeType), uiIndex(auiIndex) {}

    uint32_t uiChangeType;   // 00 (1: an entry was removed)
    uint32_t uiIndex;        // 04
};

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};

// The objects a partial update is checked against (captured by reference by the menu code).
struct PartialUpdateArgs
{
    const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& rObjects;
    const bool& rbFirst;
    const bool& rbSecond;
};

// The lambda of ContainerMenuBase.cpp handed to ConditionalRemove.
struct PartialUpdateRemoveFunctor140b0e7e0
{
    BSContainer::ForEachResult operator()(InventoryUserUIInterfaceEntry& arEntry, bool& abShouldDelete) const
    {
        const PartialUpdateArgs& args = rArgs;
        if (InventoryUserUIUtils::ShouldPerformPartialUpdate(DAT_1458d4980->GetObjectA(arEntry.hItem.uiID), args.rObjects,
                                                             args.rbFirst, args.rbSecond)) {
            InvInterfaceStateChangeEvent event(1, ruiIndex);
            rSource.Notify(event);
            abShouldDelete = true;
        } else {
            ++ruiIndex;
        }
        return BSContainer::kContinue;
    }

    const PartialUpdateArgs& rArgs;
    uint32_t& ruiIndex;
    BSTEventSource<InvInterfaceStateChangeEvent>& rSource;
};

template void BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>::FUN_140b0e7e0(
    const PartialUpdateRemoveFunctor140b0e7e0& aFunctor, bool abRemoveFast);
}   // namespace f4m_140b0e7e0
