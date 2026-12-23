// src/f4staging/f4blk_140a90000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140a96590
namespace f4m_140a96590 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and
// BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4b9d0[];
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The core of BSTSmallArrayHeapAllocator<8>: the capacity, a "local storage" bit, then the heap block or the
// local items.  src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
struct Unknown140a96590SmallAllocator {
    uint32_t capacity : 31;
    uint32_t local : 1;
    void* data;
};

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown140a96590ScrapAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown140a96590SmallFunctor {
    const void* const* vtable;
    Unknown140a96590SmallAllocator* allocator;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140a96590ScrapFunctor {
    const void* const* vtable;
    Unknown140a96590ScrapAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::~BSTArrayBase,
// BSTSmallArrayHeapAllocatorCore::Deallocate)
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();
void FUN_141b11be0(Unknown140a96590SmallAllocator* allocator) throw();

// A BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >.
struct Unknown140a96590IndexArray {
    Unknown140a96590IndexArray()
    {
        allocator.capacity = 0;
        allocator.local = 1;
        FUN_141b10d00(&base);
    }
    ~Unknown140a96590IndexArray()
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
        Unknown140a96590SmallFunctor functor;
        functor.vtable = DAT_142c4b9d0;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint16_t));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&GetData()[index]) uint16_t(item);
        }
    }

    Unknown140a96590SmallAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >::BSTArray(const BSTArray&).  src: f4decomp_symbols.json
Unknown140a96590IndexArray* FUN_140a9a000(Unknown140a96590IndexArray* array, const Unknown140a96590IndexArray& aCopy);

// src: f4decomp_symbols.json
class ExtraDataList {
public:
    bool CompareListForUI(const ExtraDataList& other) const;
};

// A BSTSmartPointer<ExtraDataList>.
class Unknown140a96590ExtraPtr {
public:
    ExtraDataList& operator*() const { return *pointer; }
    ExtraDataList* operator->() const { return pointer; }

    ExtraDataList* pointer;
};

// A stack of an inventory item: its extra data at 0x18.  src: PC_PDB_2019 (BGSInventoryItem::Stack)
class Unknown140a96590Stack {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Unknown140a96590ExtraPtr extra;
};

// One entry of the list being built: a stack and the indices that share its extra data.
struct Unknown140a96590EntryInfo {
    const Unknown140a96590Stack* stack;
    Unknown140a96590IndexArray indices;
};

// A position in the list.
class Unknown140a96590Iterator {
public:
    explicit Unknown140a96590Iterator(Unknown140a96590EntryInfo* item) : item(item) {}
    Unknown140a96590EntryInfo& operator*() const { return *item; }
    Unknown140a96590Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown140a96590Iterator& other) const { return item != other.item; }

    Unknown140a96590EntryInfo* item;
};

// A BSScrapArray of entries.
struct Unknown140a96590EntryArray {
    Unknown140a96590Iterator begin()
    {
        Unknown140a96590EntryInfo* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Unknown140a96590EntryInfo*>(allocator.data);
        }
        return Unknown140a96590Iterator(first);
    }
    Unknown140a96590Iterator end()
    {
        Unknown140a96590EntryInfo* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140a96590EntryInfo*>(allocator.data) + base.size;
        }
        return Unknown140a96590Iterator(last);
    }

    void Add(const Unknown140a96590EntryInfo& item)
    {
        Unknown140a96590ScrapFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown140a96590EntryInfo));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown140a96590EntryInfo* slot = static_cast<Unknown140a96590EntryInfo*>(allocator.data) + index;
            if (slot) {
                slot->stack = item.stack;
                FUN_140a9a000(&slot->indices, item.indices);
            }
        }
    }

    Unknown140a96590ScrapAllocator allocator;
    BSTArrayBase base;
};

class TESObject;

// src: f4decomp_symbols.json
class TESContainer {
public:
    static bool IsGold(const TESObject* apObject);
};

// An inventory item: its object first.  src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem {
public:
    TESObject* object;
};

namespace InventoryUserUIUtils {
// src: f4decomp_symbols.json
bool IsValidItem(const BGSInventoryItem& arItem, uint32_t auiStackIndex);
}

// Whether the item can be listed at the index: when it is valid there, or when it is gold.
inline bool CanShow(const BGSInventoryItem& arItem, uint16_t auiIndex)
{
    return InventoryUserUIUtils::IsValidItem(arItem, auiIndex) || TESContainer::IsGold(arItem.object);
}

// The lambda's captures, all by reference.
struct Unknown140a96590Lambda {
    uint32_t FUN_140a96590(const Unknown140a96590Stack& arStack) const;

    Unknown140a96590EntryArray* entries;
    uint16_t* index;
    void* unk10;
    BGSInventoryItem* item;
};

// Adds the index of the stack to every entry whose extra data the comparison does not reject; when there is none
// and the item is valid at that index (or is gold), starts a new entry for the stack. Moves on to the next index.
// src: PC_PDB_2019 0x140a96590
uint32_t Unknown140a96590Lambda::FUN_140a96590(const Unknown140a96590Stack& arStack) const
{
    bool found = false;
    for (auto& entry : *entries) {
        if (!arStack.extra->CompareListForUI(*entry.stack->extra)) {
            entry.indices.Add(*index);
            found = true;
        }
    }
    if (!found) {
        if (CanShow(*item, *index)) {
            Unknown140a96590EntryInfo newEntryInfo;
            newEntryInfo.stack = &arStack;
            newEntryInfo.indices.Add(*index);
            entries->Add(newEntryInfo);
        }
    }
    ++*index;
    return 1;
}
}   // namespace f4m_140a96590

// @f4 0x140a96890
namespace f4m_140a96890 {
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
// Stands for the anonymous <lambda_c8b619b893f782d645518415d4445507> validation lambda.
class lambda_c8b619b893f782d645518415d4445507;
class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent>
{
public:
    template <class Validator, class Sorter>
    void AddEntries(const Validator& arValidationFunc, const Sorter& arSortingFunc);

    BSPointerHandle<TESObjectREFR> hInventoryRef;
};

// Name is ours: the original is the anonymous <lambda_6e1e06659427c058fd2796349d0fbc26>;
// FUN_140a96230 is its operator().
struct EntryVisitor;
BSContainer::ForEachResult FUN_140a96230(const EntryVisitor&, BGSInventoryItem&);

struct EntryVisitor
{
    const lambda_c8b619b893f782d645518415d4445507& validation;
    InventoryUserUIInterface* owner;
    const InventoryUserUIUtils::ItemSorter& sorting;

    BSContainer::ForEachResult operator()(BGSInventoryItem& item) const
    {
        return FUN_140a96230(*this, item);
    }
};

// src: PC_PDB_2019 0x140a96890
template <>
void InventoryUserUIInterface::AddEntries(
    const lambda_c8b619b893f782d645518415d4445507& arValidationFunc,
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
}   // namespace f4m_140a96890

// @f4 0x140a96980
namespace f4m_140a96980 {
template <uint32_t Size>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heapData;
        char localData[Size];
    };
};

struct Object {
    virtual ~Object();
};

struct SmallArray {
    BSTSmallArrayHeapAllocator<512> allocator;
    BSTArrayBase base;
};

struct Container {
    char field_000[8];
    SmallArray array;
    BSSpinLock lock;
};

void FUN_1400244d0(BSSpinLock* lock, int spin);
void FUN_142050280(Object* object, void* source, int count);

struct SpinLockGuard {
    BSSpinLock* lock;
    SpinLockGuard(BSSpinLock* target) : lock(target) { FUN_1400244d0(lock, 0); }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Hands an object to a helper, then appends it to the container's array under the lock.
void FUN_140a96980(Container* self, void* source, int count, Object** objectSlot)
{
    SpinLockGuard guard(&self->lock);
    FUN_142050280(*objectSlot, source, count);
    Object* object = *objectSlot;
    *objectSlot = 0;
    SmallArray* array = &self->array;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512> > functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity & 0x7fffffff, 8);
    Object** data = (array->allocator.capacity & 0x80000000) ? reinterpret_cast<Object**>(&array->allocator.localData) : static_cast<Object**>(array->allocator.heapData);
    Object** slot = &data[index];
    if (slot)
        *slot = object;
    else if (object)
        delete object;
}
}   // namespace f4m_140a96980
