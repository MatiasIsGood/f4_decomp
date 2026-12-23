// src/f4staging/f4blk_1401a0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x1401ab1c0
namespace f4m_1401ab1c0 {
// src: PC_PDB_2019 0x1401ab1c0

namespace BGSInventoryListEvent {
    struct Event {};
}

template <class T>
class BSTEventSource {
public:
    ~BSTEventSource();
    uint8_t pad[0x58];
};

class BGSInventoryItem {
public:
    ~BGSInventoryItem();
    uint8_t pad[0x10];
};

extern "C" void FUN_141b10fc0(BSTArrayBase* base);
extern "C" void FUN_141b11250(BSTArrayHeapAllocator* alloc);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t pad14;
    ~BSTArray() {
        if (this->data) {
            uint32_t n = this->size;
            if (n) {
                T* p = static_cast<T*>(this->data);
                for (size_t i = n; i != 0; --i) {
                    p->~T();
                    ++p;
                }
            }
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
public:
    ~BGSInventoryList();
    void Clear();

    BSTArray<BGSInventoryItem> DataA;
    float fCachedWeight;
    uint32_t hOwner;
    uint64_t RWLock;
};

BGSInventoryList::~BGSInventoryList() {
    Clear();
}
}   // namespace f4m_1401ab1c0

// @f4 0x1401ab350
namespace f4m_1401ab350 {
void FUN_141b109b0(void* lock);
void FUN_141b10c00(void* lock);
void FUN_1401afc60(void* target, void** owner);

struct Holder_1401ab350 {
    char unk00[0x78];
    void* lock;
};

struct ScopedWriteLock_1401ab350 {
    void* lock;

    explicit ScopedWriteLock_1401ab350(void* target) : lock(target)
    {
        FUN_141b109b0(lock);
    }

    ~ScopedWriteLock_1401ab350()
    {
        if (lock != 0)
            FUN_141b10c00(lock);
    }
};

void FUN_1401ab350(Holder_1401ab350* holder, void* target)
{
    ScopedWriteLock_1401ab350 guard(&holder->lock);
    void* owner = holder;
    FUN_1401afc60(target, &owner);
}
}   // namespace f4m_1401ab350

// @f4 0x1401aba60
namespace f4m_1401aba60 {
// src: PC_PDB_2019 0x1401aba60
// void BGSInventoryList::Clear() (Shared/misc/BGSInventoryList.cpp): under the write lock, destroys every item stack,
// frees the array, drops the owner's inventory agents and tells the listeners the list was cleared.

// src: PC_PDB_2019 (BSReadWriteLock, reduced to what this function uses)
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;   // 00
    uint32_t uiLockCount;      // 04
};

// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;   // 00
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>)
class TESObjectREFR;
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
};

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryItem, one stack list of a base object)
class BGSInventoryItem
{
public:
    ~BGSInventoryItem();

    TESBoundObject* pObject;   // 00
    void* pStackData;          // 08
};

// src: PC_PDB_2019 (BGSInventoryListEvent::Event)
namespace BGSInventoryListEvent
{
enum Type
{
    kAddStack = 0,
    kChangedStack = 1,
    kAddNewItem = 2,
    kRemoveItem = 3,
    kClear = 4,
    kUpdateWeight = 5
};

struct Event
{
    Event(Type aeChangeType, BSPointerHandle<TESObjectREFR> ahOwner, TESBoundObject* apObjAffected,
          uint32_t auiCount, uint32_t auiStackID)
        : usChangeType((uint16_t)aeChangeType), hOwner(ahOwner), pObjAffected(apObjAffected), uiCount(auiCount),
          uiStackID(auiStackID)
    {
    }

    uint16_t usChangeType;                   // 00
    BSPointerHandle<TESObjectREFR> hOwner;   // 04
    TESBoundObject* pObjAffected;            // 08
    uint32_t uiCount;                        // 10
    uint32_t uiStackID;                      // 14
};
}

// src: PC_PDB_2019 (BSTEventSource<BGSInventoryListEvent::Event>, reduced)
template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);

    char Sinks[0x58];   // 00
};

// src: PC_PDB_2019 (BGSInventoryInterface)
class BGSInventoryInterface
{
public:
    void RemoveAllAgents(BSPointerHandle<TESObjectREFR> ahOwner);
};

extern BGSInventoryInterface* DAT_1458d4980;   // BGSInventoryInterface singleton

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear()
    {
        if (this->data) {
            unsigned int count = this->size;
            T* items = (T*)this->data;
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019
class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event>
{
public:
    void Clear();

    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;   // 58
    float fCachedWeight;                                        // 70
    BSPointerHandle<TESObjectREFR> hOwner;                      // 74
    BSReadWriteLock RWLock;                                     // 78
};

void BGSInventoryList::Clear()
{
    if (DataA.size) {
        BSAutoWriteLock locker(&RWLock);
        DataA.Clear();
        DAT_1458d4980->RemoveAllAgents(hOwner);
        Notify(BGSInventoryListEvent::Event(BGSInventoryListEvent::kClear, hOwner, 0, 0, 0));
    }
}
}   // namespace f4m_1401aba60

// @f4 0x1401abb40
namespace f4m_1401abb40 {
// The engine's reader/writer lock.  src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the owning thread's id,
// then the lock count). LockForRead is 0x141b10930 and UnlockRead is 0x141b10bf0.
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t owningThread;
    volatile uint32_t lockCount;
};

// The scoped guard policy that takes the reader side of the lock.
// src: PC_PDB_2019 (BSAutoLockReadLockPolicy<BSReadWriteLock>; the game inlines both halves at the call site,
// its out-of-line forms are 0x14000af90-style entries in the symbol registry).
template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

// src: PC_PDB_2019 (class TESBoundObject, 104 bytes, base TESObject)
class TESBoundObject;

// One entry of an actor's inventory.  src: PC_PDB_2019 (class BGSInventoryItem, 16 bytes)
class BGSInventoryItem {
public:
    unsigned int SumStackCounts() const;  // 0x1401a61d0

    class TESBoundObject* object;
    uint32_t count;
    uint32_t flags;
};

// The engine's dynamic array: the allocator's block first, then the shared element count.
// src: PC_PDB_2019 (class BSTArray<T, Allocator>, base BSTArrayHeapAllocator at 0, BSTArrayBase at 0x10)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const { return static_cast<T*>(this->data); }
    T& operator[](uint32_t index) const { return begin()[index]; }
};

// src: PC_PDB_2019 (struct BGSInventoryListEvent, nested Event)
struct BGSInventoryListEvent {
    struct Event {
        enum EventID id;
    };

    enum EventID { kAdd, kRemove, kMove, kEquip, kUnk };
};

// The engine's event dispatcher.  src: PC_PDB_2019 (class BSTEventSource<T>, 0x58 bytes: the lock at +0,
// the sink list at +8, the pending registers at +0x20, the pending unregisters at +0x38, the notify depth at +0x50)
template <class Event>
class BSTEventSource {
public:
    BSSpinLock kLock;
    BSSimpleList<Event*> sinks;
    BSSimpleList<Event*>* reg;
    BSSimpleList<Event*> pendingSinks;
    BSSimpleList<Event*>* unreg;
    BSSimpleList<Event*> pendingUnreg;
    BSSimpleList<Event*>* pendingUnregTail;
    uint8_t notifyDepth;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 4 bytes)
template <class T, class Base>
class BSPointerHandle {
public:
    uint32_t id;
};

// src: PC_PDB_2019 (class BGSInventoryList, 128 bytes, base BSTEventSource<BGSInventoryListEvent::Event>)
class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
public:
    // src: PC_PDB_2019 0x1401abb40
    unsigned int GetCount(const TESBoundObject* apObject) const;

    unsigned int FindItemIndex(const TESBoundObject* apObject) const;  // 0x1401abc40

    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;
    float fCachedWeight;
    BSPointerHandle<class TESObjectREFR, class BSUntypedPointerHandle> hOwner;
    mutable BSReadWriteLock RWLock;
};

// The total stack count of one object in the inventory, read under the lock's reader side.
// src: PC_PDB_2019 0x1401abb40
unsigned int BGSInventoryList::GetCount(const TESBoundObject* apObject) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(RWLock);
    const uint32_t index = FindItemIndex(apObject);
    if (index < DataA.size) {
        return DataA[index].SumStackCounts();
    }
    return 0;
}
}   // namespace f4m_1401abb40

// @f4 0x1401abbb0
namespace f4m_1401abbb0 {
class TESObjectREFR;

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile int32_t iLock;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class ExtraDataList
{
public:
    bool HasQuestObjectAlias() const;
};

class TESForm
{
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

class TESBoundObject : public TESForm
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        uint8_t pad00[0x10];
        Stack* pNextStack;            // +0x10
        ExtraDataList* pExtra;        // +0x18
        int32_t iCount;               // +0x20
    };

    template <class F>
    int ForEachStack(F& arFunctor) const
    {
        int eResult = 1;
        for (Stack* pStack = pStackData; eResult == 1 && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

struct CountQuestItemsFunctor
{
    CountQuestItemsFunctor(unsigned int& aruiCount) : ruiCount(aruiCount) {}
    int operator()(const BGSInventoryItem::Stack& arStack)
    {
        if (arStack.pExtra->HasQuestObjectAlias())
            ruiCount += arStack.iCount;
        return 1;
    }
    unsigned int& ruiCount;
};

class BGSInventoryList
{
public:
    unsigned int GetQuestItemCount(const TESBoundObject* apObject) const;
    unsigned int FindItemIndex(const TESBoundObject* apObject) const;

    uint8_t pad00[0x58];
    BSTArray<BGSInventoryItem> DataA;   // +0x58
    float fCachedWeight;                // +0x70
    uint32_t hOwner;                    // +0x74
    mutable BSReadWriteLock RWLock;     // +0x78
};

// src: PC_PDB_2019 0x1401abbb0
unsigned int BGSInventoryList::GetQuestItemCount(const TESBoundObject* apObject) const
{
    BSAutoReadLock lock(&RWLock);
    unsigned int uiCount = 0;
    unsigned int uiIndex = FindItemIndex(apObject);
    if (uiIndex < DataA.size)
    {
        CountQuestItemsFunctor functor(uiCount);
        DataA[uiIndex].ForEachStack(functor);
    }
    return uiCount;
}
}   // namespace f4m_1401abbb0

// @f4 0x1401abcc0
namespace f4m_1401abcc0 {
class HandleManager;
class TESBoundObject;
class ExtraDataList;
class BGSEquipSlot;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019 (BSReadWriteLock; 8 bytes)
// src: modding-community layout (the writing thread, then the lock count)
class BSReadWriteLock
{
public:
    void LockForRead();   // src: PC_PDB_2019 0x141b10930
    void UnlockRead();    // src: PC_PDB_2019 0x141b10bf0

    uint32_t uiWriterThread;    // 00
    uint32_t uiLock;            // 04
};

// src: PC_PDB_2019 (BGSEquipIndex; 4 bytes)
class BGSEquipIndex
{
public:
    uint32_t uiIndex;           // 00
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x1403fe4f0
    const BGSEquipSlot* GetEquipSlot(BGSEquipIndex aEquipIndex) const;
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BGSInventoryItem; 0x10 bytes: the base object, then the first stack)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 0x1401a6fd0
    void SetEquipState(bool abEquipped, const ExtraDataList* apExtra, const BGSEquipSlot* apSlot,
                       unsigned int auiNumber, bool abForceEquip, bool abLocked);

    TESBoundObject* pObject;    // 00
    void* spStackData;          // 08
};

// src: PC_PDB_2019 (BSTArrayIterator<T>: the element pointer)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    T& operator*() const { return *pCurrent; }
    T* operator->() const { return pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator ElementsBegin()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->data));
    }

    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator ElementsEnd()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size);
    }
};

// src: PC_PDB_2019 (BSTEventSource<BGSInventoryListEvent::Event>; 0x58 bytes)
// src: modding-community layout (the sinks, the sinks waiting to be added and removed, the lock, the notifying flag)
class BSTEventSource_BGSInventoryListEvent
{
public:
    BSTArray<void*, BSTArrayHeapAllocator> Sinks;                  // 00
    BSTArray<void*, BSTArrayHeapAllocator> PendingRegisters;       // 18
    BSTArray<void*, BSTArrayHeapAllocator> PendingUnregisters;     // 30
    BSSpinLock SinkLock;                                            // 48
    bool bNotifying;                                                // 50
};

// src: PC_PDB_2019 (BGSInventoryList; 0x80 bytes)
class BGSInventoryList : public BSTEventSource_BGSInventoryListEvent
{
public:
    void EquipItem(TESBoundObject* apObject, unsigned int auiNumber, const ExtraDataList* apExtra,
                   BGSEquipIndex aEquipIndex, bool abForceEquip);

    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;    // 58
    float fCachedWeight;                                        // 70
    BSPointerHandle<TESObjectREFR> hOwner;                      // 74
    BSReadWriteLock RWLock;                                     // 78
};

// src: PC_PDB_2019 0x1401abcc0
// Finds the item of the given object and equips it on the reference that owns the list.
void BGSInventoryList::EquipItem(TESBoundObject* apObject, unsigned int auiNumber, const ExtraDataList* apExtra,
                                 BGSEquipIndex aEquipIndex, bool abForceEquip)
{
    // Hold the list's read lock while the items are searched.
    // Q14: the lock is taken and released by hand, with the release written out on both ways out; a scoped lock
    // guard swaps the registers of the lock and of the object, and a single release at the end swaps the lock and
    // the list.
    BSReadWriteLock* pLock = &RWLock;
    pLock->LockForRead();
    for (BSTArrayIterator<BGSInventoryItem> it = DataA.ElementsBegin(), itEnd = DataA.ElementsEnd(); it != itEnd; ++it)
    {
        // Q14: the item is reached through a const reference to the iterator; using the iterator directly keeps it
        // in a register only, where the game also stores it on the stack after every step.
        const BSTArrayIterator<BGSInventoryItem>& itCurrent = it;
        if (itCurrent->pObject == apObject)
        {
            {
                // Look the owner up by its handle and equip the item on it in the slot asked for.
                BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(hOwner));
                if (spref)
                    itCurrent->SetEquipState(true, apExtra, spref->GetEquipSlot(aEquipIndex), auiNumber, abForceEquip,
                                             false);
            }
            if (pLock)
                pLock->UnlockRead();
            return;
        }
    }
    if (pLock)
        pLock->UnlockRead();
}
}   // namespace f4m_1401abcc0
