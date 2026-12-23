// src/f4staging/f4blk_140af0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"

// @f4 0x140af4380
namespace f4m_140af4380 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and
// BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4b9d0[];
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The extra data of an inventory stack.  src: f4decomp_symbols.json (ExtraDataList::CompareListForUI)
class ExtraDataList {
public:
    bool CompareListForUI(const ExtraDataList& other) const;
};

// A BSTSmartPointer<ExtraDataList>.
class Unknown140af4380ExtraPtr {
public:
    ExtraDataList& operator*() const { return *pObject; }
    ExtraDataList* operator->() const { return pObject; }

    ExtraDataList* pObject;
};

class TESBoundObject;

// An inventory item: the form and its stacks.  src: PC_PDB_2019 BGSInventoryItem
class BGSInventoryItem {
public:
    // One stack of the item.  src: PC_PDB_2019 BGSInventoryItem::Stack
    class Stack {
    public:
        virtual ~Stack();

        uint32_t refCount;
        Stack* spNextStack;
        Unknown140af4380ExtraPtr spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    const Stack* GetStackAt(uint32_t auiIndex) const;

    TESBoundObject* pObject;
    Stack* spStackData;
};

// src: f4decomp_symbols.json (InventoryUserUIUtils::IsValidItem)
namespace InventoryUserUIUtils {
bool IsValidItem(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack* apStack);
}
// The block of a BSTSmallArrayHeapAllocator<8>: kept in place while the local bit is set.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
struct Unknown140af4380SmallAllocator {
    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        uint16_t* heap;
        uint8_t localData[8];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown140af4380SmallFunctor {
    const void* const* vtable;
    Unknown140af4380SmallAllocator* allocator;
};

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    void* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140af4380ScrapFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

class Unknown140af4380Indices;

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::~BSTArrayBase,
// BSTSmallArrayHeapAllocatorCore::Deallocate, BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> > copy constructor)
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();
void FUN_141b11be0(Unknown140af4380SmallAllocator* allocator) throw();
void FUN_140a9a000(Unknown140af4380Indices* array, const Unknown140af4380Indices* other) throw();

// A BSTSmallArray<unsigned short,4>: the indices of the stacks that share one entry.
// src: PC_PDB_2019 BSTSmallArray<unsigned short,4>
class Unknown140af4380Indices {
public:
    Unknown140af4380Indices()
    {
        allocator.capacity = 0;
        allocator.local = 1;
        FUN_141b10d00(&base);
    }
    Unknown140af4380Indices(const Unknown140af4380Indices& other) { FUN_140a9a000(this, &other); }
    ~Unknown140af4380Indices()
    {
        if (allocator.local || allocator.heap) {
            FUN_141b11be0(&allocator);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    uint16_t* GetData()
    {
        uint16_t* pData;
        if (allocator.local) {
            pData = reinterpret_cast<uint16_t*>(allocator.localData);
        } else {
            pData = allocator.heap;
        }
        return pData;
    }

    void Add(const uint16_t& value)
    {
        Unknown140af4380SmallFunctor functor;
        functor.vtable = DAT_142c4b9d0;
        functor.allocator = &allocator;
        uint32_t at = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint16_t));
        functor.vtable = DAT_142c496c8;
        if (at != 0xffffffff) {
            new (GetData() + at) uint16_t(value);
        }
    }

    Unknown140af4380SmallAllocator allocator;
    BSTArrayBase base;
};

// A stack and the indices of the stacks that show as one entry.
// src: PC_PDB_2019 BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >
struct Unknown140af4380Entry {
    Unknown140af4380Entry() {}
    Unknown140af4380Entry(const Unknown140af4380Entry& other) : first(other.first), second(other.second) {}

    const BGSInventoryItem::Stack* first;
    Unknown140af4380Indices second;
};

// A position in the entry array.
class Unknown140af4380Iterator {
public:
    explicit Unknown140af4380Iterator(Unknown140af4380Entry* item) : item(item) {}
    Unknown140af4380Entry& operator*() const { return *item; }
    Unknown140af4380Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown140af4380Iterator& other) const { return item != other.item; }

    Unknown140af4380Entry* item;
};

// A BSScrapArray of entries.
class Unknown140af4380Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    Unknown140af4380Entry* begin()
    {
        Unknown140af4380Entry* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Unknown140af4380Entry*>(pBuffer);
        }
        return first;
    }
    Unknown140af4380Entry* end()
    {
        Unknown140af4380Entry* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140af4380Entry*>(pBuffer) + size;
        }
        return last;
    }

    void Add(const Unknown140af4380Entry& item)
    {
        Unknown140af4380ScrapFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t at = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), uiBufferSize, sizeof(Unknown140af4380Entry));
        functor.vtable = DAT_142c496c8;
        if (at != 0xffffffff) {
            new (static_cast<Unknown140af4380Entry*>(pBuffer) + at) Unknown140af4380Entry(item);
        }
    }
};

enum ForEachResult {
    FOR_EACH_STOP,
    FOR_EACH_CONTINUE
};

// Whether the item has a form and the stack at auiIndex is one the menu shows.
inline bool IsValidStack(const BGSInventoryItem& arItem, uint32_t auiIndex)
{
    return arItem.pObject && arItem.spStackData && InventoryUserUIUtils::IsValidItem(arItem, arItem.GetStackAt(auiIndex));
}

// The lambda: adds the stack's index to every entry that shows the same, or gives a valid stack an entry of its own.
struct Unknown140af4380 {
    // src: PC_PDB_2019 0x140af4380 (a lambda's operator())
    ForEachResult FUN_140af4380(const BGSInventoryItem::Stack& arStack) const;

    Unknown140af4380Array& entries;
    uint16_t& index;
    void* unk10;
    const BGSInventoryItem& item;
};

ForEachResult Unknown140af4380::FUN_140af4380(const BGSInventoryItem::Stack& arStack) const
{
    bool found = false;
    for (auto& entry : entries) {        if (!arStack.spExtra->CompareListForUI(*entry.first->spExtra)) {
            entry.second.Add(index);
            found = true;
        }
    }
    if (!found) {
        const BGSInventoryItem& rItem = item;
        if (IsValidStack(rItem, index)) {
            Unknown140af4380Entry newEntry;
            newEntry.first = &arStack;
            newEntry.second.Add(index);
            entries.Add(newEntry);
        }
    }    ++index;
    return FOR_EACH_CONTINUE;
}
}   // namespace f4m_140af4380

// @f4 0x140af49d0
namespace f4m_140af49d0 {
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

namespace InventoryUserUIUtils { class ItemSorter; }
class InvInterfaceStateChangeEvent;
// Stands for the anonymous <lambda_670a1832acc6ac568eab64bde5e07ede> validation lambda.
class lambda_670a1832acc6ac568eab64bde5e07ede;
class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent>
{
public:
    template <class Validator, class Sorter>
    void AddEntries(const Validator& arValidationFunc, const Sorter& arSortingFunc);

    BSPointerHandle<TESObjectREFR> hInventoryRef;
};

// Name is ours: the original is the anonymous <lambda_aca54ab589a798452c1dc4fdbea8c1f1>;
// FUN_140af40b0 is its operator().
struct EntryVisitor;
BSContainer::ForEachResult FUN_140af40b0(const EntryVisitor&, BGSInventoryItem&);

struct EntryVisitor
{
    const lambda_670a1832acc6ac568eab64bde5e07ede& validation;
    InventoryUserUIInterface* owner;
    const InventoryUserUIUtils::ItemSorter& sorting;

    BSContainer::ForEachResult operator()(BGSInventoryItem& item) const
    {
        return FUN_140af40b0(*this, item);
    }
};

// src: PC_PDB_2019 0x140af49d0
template <>
void InventoryUserUIInterface::AddEntries(
    const lambda_670a1832acc6ac568eab64bde5e07ede& arValidationFunc,
    const InventoryUserUIUtils::ItemSorter& arSortingFunc)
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
}   // namespace f4m_140af49d0

// @f4 0x140af4ac0
namespace f4m_140af4ac0 {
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

class InventoryUserUIUtils
{
public:
    class ItemSorter;
};
class InvInterfaceStateChangeEvent;
// Stands for the anonymous <lambda_e104b686c95ec0310a24d1706b4a9499> validation lambda.
class lambda_e104b686c95ec0310a24d1706b4a9499;
class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent>
{
public:
    template <class Validator, class Sorter>
    void AddEntries(const Validator& arValidationFunc, const Sorter& arSortingFunc);

    BSPointerHandle<TESObjectREFR> hInventoryRef;
};

// Name is ours: the original is the anonymous <lambda_446b67ed2d85c90a522e68b9d09ebc57>;
// FUN_140af3ca0 is its operator().
struct EntryVisitor;
BSContainer::ForEachResult FUN_140af3ca0(const EntryVisitor&, BGSInventoryItem&);

struct EntryVisitor
{
    const lambda_e104b686c95ec0310a24d1706b4a9499& validation;
    InventoryUserUIInterface* owner;
    const InventoryUserUIUtils::ItemSorter& sorting;

    BSContainer::ForEachResult operator()(BGSInventoryItem& item) const
    {
        return FUN_140af3ca0(*this, item);
    }
};

// src: PC_PDB_2019 0x140af4ac0
template <>
void InventoryUserUIInterface::AddEntries(
    const lambda_e104b686c95ec0310a24d1706b4a9499& arValidationFunc,
    const InventoryUserUIUtils::ItemSorter& arSortingFunc)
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
}   // namespace f4m_140af4ac0

// @f4 0x140af4d80
namespace f4m_140af4d80 {
class TESBoundObject {
public:
  char formHeader[0x1a];
  unsigned char formType;
};
class BGSInventoryInterface;
extern BGSInventoryInterface *DAT_1458d4980;
extern TESBoundObject *FUN_1401a3740(const BGSInventoryInterface *,
                                     const unsigned &);
struct InvInterfaceStateChangeEvent {
  unsigned change, index;
};
extern void FUN_140aa25e0(void *, const InvInterfaceStateChangeEvent &);
extern void FUN_141b10fc0(BSTArrayBase *);

template <class T, unsigned N> class BSTSmallArrayHeapAllocator {
protected:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    T stack[N];
    T *heap;
  };
  T *GetBuffer() { return local ? stack : heap; }
  void FUN_141b11be0();
};

template <class T, unsigned N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>,
                      public BSTArrayBase {
public:
  ~BSTSmallArray() {
    if (this->GetBuffer()) {
      this->FUN_141b11be0();
      size = 0;
    }
    FUN_141b10fc0(this);
  }
};

class InventoryInterface {
public:
  class Handle {
  public:
    unsigned uiID;
    void FUN_1401a3530();
    ~Handle() { FUN_1401a3530(); }
  };
};

class InventoryUserUIInterfaceEntry {
public:
  InventoryInterface::Handle hInvHandle;
  BSTSmallArray<unsigned short, 4> usStackIndexA;
};

struct ObjectList : BSTArrayHeapAllocator, BSTArrayBase {
  bool contains(const TESBoundObject *object) const {
    unsigned index = -1;
    unsigned count = size;
    for (unsigned i = 0; i < count && index == -1; ++i)
      if (static_cast<TESBoundObject **>(data)[i] == object)
        index = i;
    return index != -1;
  }
};
struct InventoryFilter {
  ObjectList *objects;
  bool *excludeWeapons;
  bool *excludeArmor;
};
enum VisitAction { Stop, Continue };
struct RemoveInventoryEntries {
  InventoryFilter *filter;
  unsigned *index;
  void *eventSource;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
  T *values() const { return static_cast<T *>(data); }
  struct Iterator {
    T *entry;
    Iterator(BSTArray &array, unsigned index) {
      entry = !array.size ? 0 : array.values() + index;
    }
    Iterator(const Iterator &other) : entry(other.entry) {}
    ~Iterator() {}
    Iterator &operator=(const Iterator &rhs) {
      if (this != &rhs)
        entry = rhs.entry;
      return *this;
    }
    bool operator!=(const Iterator &rhs) const { return entry != rhs.entry; }
  };

public:
  template <class F>
  void ConditionalRemove(const F &aFunctor, bool abRemoveFast);
  void FUN_140af80e0(unsigned index, unsigned count);
};

typedef BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>
    InventoryArray;
// src: PC_PDB_2019 0x140af4d80
template <>
template <>
void InventoryArray::ConditionalRemove<RemoveInventoryEntries>(
    const RemoveInventoryEntries &aFunctor, bool abRemoveFast) {
  Iterator it(*this, 0);
  VisitAction action = Continue;
  while (action == Continue && it != Iterator(*this, size)) {
    bool remove;
    {
      const InventoryUserUIInterfaceEntry &entry = *it.entry;
      InventoryFilter &filter = *aFunctor.filter;
      ObjectList &list = *filter.objects;
      bool skipArmor = *filter.excludeArmor,
           skipWeapons = *filter.excludeWeapons;
      TESBoundObject *object =
          FUN_1401a3740(DAT_1458d4980, entry.hInvHandle.uiID);
      bool valid = object && (!skipWeapons || object->formType != 0x2B) &&
                   (!skipArmor || object->formType != 0x1D) &&
                   list.contains(object);
      (void)valid;
      remove = list.contains(object);
      if (remove) {
        unsigned index = *aFunctor.index;
        InvInterfaceStateChangeEvent event = {1, index};
        FUN_140aa25e0(aFunctor.eventSource, event);
      } else
        ++*aFunctor.index;
    }
    if (remove) {
      if (abRemoveFast) {
        unsigned index = static_cast<unsigned>(it.entry - values());
        unsigned remaining = size - index - 1, moved = 1;
        if (remaining < moved)
          moved = remaining;
        values()[index].~InventoryUserUIInterfaceEntry();
        MoveItems(values(), index, size - moved, moved,
                  sizeof(InventoryUserUIInterfaceEntry));
        --size;
        it = Iterator(*this, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - values());
        FUN_140af80e0(index, 1);
        it = Iterator(*this, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_140af4d80
