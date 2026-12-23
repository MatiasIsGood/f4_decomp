// src/f4staging/f4blk_141410000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESObjectREFR.h"

// @f4 0x14141c4d0
namespace f4m_14141c4d0 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_141418930(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_14141c4d0(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_141418930(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14141c4d0

// @f4 0x14141c540
namespace f4m_14141c540 {
extern "C" {
void FUN_14141c4d0(void* entries, void* entry);
void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
}

// Owner of a tracked entry list, together with the lock guarding that list.
struct EntryOwner {
    char header[0x58];
    char entries[0x20];
    BSSpinLock lock;
};

// Keeps the lock pointer for one protected operation.
struct LockScope {
    BSSpinLock* lock;

    void Lock() { FUN_141b10930(lock); }
    void Unlock() {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

void FUN_14141c540(EntryOwner* owner, void* entry) {
    LockScope scope;
    scope.lock = &owner->lock;
    scope.Lock();
    FUN_14141c4d0(&owner->entries, entry);
    scope.Unlock();
}
}   // namespace f4m_14141c540

// @f4 0x14141c590
namespace f4m_14141c590 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_1414199c0(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_14141c590(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_1414199c0(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14141c590

// @f4 0x14141c600
namespace f4m_14141c600 {
class BSReadWriteLock
{
public:
    void FUN_141b10930();  // lock for read
    void FUN_141b10bf0();  // unlock read

    uint32_t writerThread;  // 00
    uint32_t lockCount;     // 04
};

struct ReadLockScope
{
    BSReadWriteLock* lock;
};

class EntryVisitor;

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    int32_t FUN_14141c590(EntryVisitor& visitor);
};

struct EntryOwner
{
    uint8_t unk00[0x58];
    EntryArray entries;    // 58
    uint8_t unk70[0x8];
    BSReadWriteLock lock;  // 78

    void FUN_14141c600(EntryVisitor& visitor);
};

// Visits every entry while holding the read lock.
void EntryOwner::FUN_14141c600(EntryVisitor& visitor)
{
    ReadLockScope scope = { &lock };
    scope.lock->FUN_141b10930();
    entries.FUN_14141c590(visitor);
    if (scope.lock)
        scope.lock->FUN_141b10bf0();
}
}   // namespace f4m_14141c600

// @f4 0x14141c650
namespace f4m_14141c650 {
class Actor;
class TESBoundObject;

// src: callee symbols
class ExtraDataList {
public:
    Actor* GetOwnerAsRef() const;
    void GetUniqueID(uint16_t& uniqueID, uint32_t& ownerFormID) const;
};

// src: reasoned inventory stack layout
struct InventoryStack {
    virtual ~InventoryStack();

    uint32_t refCount;
    InventoryStack* next;
    ExtraDataList* extraData;
};

// src: reasoned owner search output layout
struct StackOwnerResult {
    Actor** owner;
};

enum VisitResult {
    Stop,
    Continue
};

// src: reasoned owner search layout
struct StackOwnerSearch {
    uint16_t uniqueID;
    StackOwnerResult** result;

    VisitResult operator()(const InventoryStack& stack) const
    {
        uint16_t stackID = 0;
        uint32_t ownerFormID = 0;
        stack.extraData->GetUniqueID(stackID, ownerFormID);
        VisitResult flow = Continue;
        if (stackID == uniqueID) {
            StackOwnerResult* target = *result;
            flow = Stop;
            *target->owner = stack.extraData->GetOwnerAsRef();
        }
        return flow;
    }
};

// src: reasoned inventory entry layout
struct InventoryEntry {
    TESBoundObject* object;
    InventoryStack* firstStack;

    VisitResult VisitStacks(uint16_t uniqueID, StackOwnerResult** output) const
    {
        StackOwnerSearch search = { uniqueID, output };
        VisitResult result = Continue;
        for (const InventoryStack* stack = firstStack; result == Continue && stack; stack = stack->next) {
            result = search(*stack);
        }
        return result;
    }
};

// src: reasoned array layout
struct InventoryEntries : BSTArrayHeapAllocator, BSTArrayBase {
    struct const_iterator {
        const InventoryEntry* entry;

        const_iterator() : entry(nullptr) {}
        explicit const_iterator(const InventoryEntry* item) : entry(item) {}

        const InventoryEntry* get() const { return entry; }
        const InventoryEntry* operator->() const { return entry; }
        const InventoryEntry& operator*() const { return *entry; }
        bool operator!=(const InventoryEntry* other) const { return entry != other; }
        const_iterator& operator++()
        {
            ++entry;
            return *this;
        }
    };

    const_iterator begin() const
    {
        if (size == 0) {
            return const_iterator();
        }
        return const_iterator(static_cast<const InventoryEntry*>(data));
    }

    const InventoryEntry* end() const
    {
        if (size == 0) {
            return nullptr;
        }
        return static_cast<const InventoryEntry*>(data) + size;
    }
};

// src: reasoned name for lookup of a stack owner by unique ID
VisitResult FUN_14141c650(const InventoryEntries& entries, const StackOwnerSearch& search)
{
    VisitResult result = Continue;
    InventoryEntries::const_iterator entry = entries.begin();
    const InventoryEntry* end = entries.end();
    for (; entry != end; ++entry) {
        result = entry->VisitStacks(search.uniqueID, search.result);
        if (result != Continue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_14141c650

// @f4 0x14141c760
namespace f4m_14141c760 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14141c760 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14141c760* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14141c760* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14141c760 {
    explicit ReadLockGuard14141c760(ReadWriteLock14141c760* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14141c760() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14141c760* lock;
};

struct Collection14141c760 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14141c760 lock;  // 78

    void FUN_14141c760(void* argument);
};
// Work on the items with `argument`.
void FUN_14141c650(void* items, void* argument) throw();

// Run FUN_14141c650 on the items under the read lock.
void Collection14141c760::FUN_14141c760(void* argument)
{
    ReadLockGuard14141c760 guard(&lock);
    FUN_14141c650(items, argument);
}
}   // namespace f4m_14141c760

// @f4 0x14141c7b0
namespace f4m_14141c7b0 {
class TestTarget;

// src: reasoned name. One 0x58-byte entry; the walk only looks at its first field.
struct WideEntry {
    void* key;                 // 00
    char unk08[0x58 - 0x08];   // 08
};

// src: reasoned name. The object the entries are tested against.
class TestTarget {
public:
    bool FUN_140ca6d90(void* key);  // whether the target accepts the key
};

// src: reasoned name. A visitor holding a pointer to the target pointer.
struct RejectKeyVisitor {
    TestTarget** target;  // 00
};

// src: reasoned name. A scrap-allocator array of wide entries (block at +8, count at +0x18).
class WideEntryArray {
public:
    uint32_t FUN_14141c7b0(RejectKeyVisitor& visitor);

    void* heap;         // 00
    WideEntry* data;    // 08
    uint32_t capacity;  // 10
    uint32_t pad14;     // 14
    uint32_t size;      // 18
};

// Walks the entries while the target rejects their keys; returns 0 at the first key it accepts, 1 otherwise.
uint32_t WideEntryArray::FUN_14141c7b0(RejectKeyVisitor& visitor)
{
    WideEntry* it = size == 0 ? 0 : data;
    WideEntry* end = size == 0 ? 0 : data + size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = !(*visitor.target)->FUN_140ca6d90(it->key);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_14141c7b0

// @f4 0x14141c840
namespace f4m_14141c840 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_1413fb990(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_14141c840(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_1413fb990(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14141c840

// @f4 0x14141c8b0
namespace f4m_14141c8b0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14141c8b0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14141c8b0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14141c8b0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14141c8b0 {
    explicit ReadLockGuard14141c8b0(ReadWriteLock14141c8b0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14141c8b0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14141c8b0* lock;
};

struct Collection14141c8b0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14141c8b0 lock;  // 78

    void FUN_14141c8b0(void* argument);
};
// Work on the items with `argument`.
void FUN_14141c840(void* items, void* argument) throw();

// Run FUN_14141c840 on the items under the read lock.
void Collection14141c8b0::FUN_14141c8b0(void* argument)
{
    ReadLockGuard14141c8b0 guard(&lock);
    FUN_14141c840(items, argument);
}
}   // namespace f4m_14141c8b0

// @f4 0x14141c900
namespace f4m_14141c900 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

class TESBoundObject;

class TESContainer;
class TESForm;

class TESBoundObject
{
};

class TESActorBase : public TESBoundObject
{
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void GetUniqueID(unsigned short& arusUniqueID, unsigned int& aruiOwnerFormID) const;
    TESActorBase* GetLevCreaOriginalBase() const;
    bool HasOwnerRef() const;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, its extra data list at 0x18)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int iRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
    };

    static BGSInventoryItem& GetScratchItem();

    // Visits the stacks until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (Stack* pStack = pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

TESContainer* FUN_1404011f0(const TESObjectREFR* apRef);   // TESObjectREFR::HasContainer

namespace GameScript
{
    // The lambda in BGSTESObjectREFRBindings.cpp that records whether the stack has an owner reference.
    class HasOwnerRefFunctor
    {
    public:
        void operator()(const BGSInventoryItem&, const BGSInventoryItem::Stack& arStack) const
        {
            bool*& rpbResult = rpbHasOwnerRef;
            *rpbResult = arStack.spExtra->HasOwnerRef();
        }

        bool*& rpbHasOwnerRef;
    };

    // Checks one stack of an item against the unique ID.
    template <class F>
    struct ReadInventoryObjStackVisitor
    {
        BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
        {
            unsigned short usStackID = 0;
            unsigned int uiOwnerFormID = 0;
            arStack.spExtra->GetUniqueID(usStackID, uiOwnerFormID);
            BSContainer::ForEachResult eResult = BSContainer::Continue;
            if (usStackID == usUniqueID)
            {
                eResult = BSContainer::Stop;
                rFunctor(rItem, arStack);
            }
            return eResult;
        }

        unsigned short usUniqueID;
        const F& rFunctor;
        const BGSInventoryItem& rItem;
    };

    // The lambda in BGSTESObjectREFRBindings.cpp that finds the stack with the unique ID: what it captures, in order.
    class lambda_4856fa62169c2c3a01cca1b6b1a9708e
    {
    public:
        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
        {
            ReadInventoryObjStackVisitor<HasOwnerRefFunctor> kStackVisitor = { usUniqueID, rFunctor, arItem };
            return arItem.ForEachStack(kStackVisitor);
        }

        unsigned short usUniqueID;
        const HasOwnerRefFunctor& rFunctor;
    };
}

// src: PC_PDB_2019 0x14141c900
template <class T>
template <class F>
BSContainer::ForEachResult BSTArray<T>::ForEach(const F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem>::ForEach<GameScript::lambda_4856fa62169c2c3a01cca1b6b1a9708e>(
    const GameScript::lambda_4856fa62169c2c3a01cca1b6b1a9708e& functor) const;
}   // namespace f4m_14141c900

// @f4 0x14141ca10
namespace f4m_14141ca10 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14141ca10 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14141ca10* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14141ca10* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14141ca10 {
    explicit ReadLockGuard14141ca10(ReadWriteLock14141ca10* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14141ca10() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14141ca10* lock;
};

struct Collection14141ca10 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14141ca10 lock;  // 78

    void FUN_14141ca10(void* argument);
};
// Work on the items with `argument`.
void FUN_14141c900(void* items, void* argument) throw();

// Run FUN_14141c900 on the items under the read lock.
void Collection14141ca10::FUN_14141ca10(void* argument)
{
    ReadLockGuard14141ca10 guard(&lock);
    FUN_14141c900(items, argument);
}
}   // namespace f4m_14141ca10

// @f4 0x14141ca60
namespace f4m_14141ca60 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

class TESBoundObject;

class TESContainer;
class TESForm;

class TESBoundObject
{
};

class TESActorBase : public TESBoundObject
{
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void GetUniqueID(unsigned short& arusUniqueID, unsigned int& aruiOwnerFormID) const;
    TESActorBase* GetLevCreaOriginalBase() const;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, its extra data list at 0x18)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int iRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
    };

    static BGSInventoryItem& GetScratchItem();

    // Visits the stacks until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (Stack* pStack = pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

TESContainer* FUN_1404011f0(const TESObjectREFR* apRef);   // TESObjectREFR::HasContainer

namespace GameScript
{
    // A lambda in BGSTESObjectREFRBindings.cpp that reads one stack; its operator() is out of line.
    class lambda_15176b79d9197eb1540083fe5aad869a
    {
    public:
        void operator()(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack& arStack) const { FUN_141408480(arItem, arStack); }
        void FUN_141408480(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack& arStack) const;   // operator(), out of line

        void* pCapture;
    };

    // Checks one stack of an item against the unique ID.
    template <class F>
    struct ReadInventoryObjStackVisitor
    {
        BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
        {
            unsigned short usStackID = 0;
            unsigned int uiOwnerFormID = 0;
            arStack.spExtra->GetUniqueID(usStackID, uiOwnerFormID);
            BSContainer::ForEachResult eResult = BSContainer::Continue;
            if (usStackID == usUniqueID)
            {
                eResult = BSContainer::Stop;
                rFunctor(rItem, arStack);
            }
            return eResult;
        }

        unsigned short usUniqueID;
        const F& rFunctor;
        const BGSInventoryItem& rItem;
    };

    // Finds the stack with the unique ID and hands it to the functor.
    template <class F>
    struct ReadInventoryObjVisitor
    {
        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
        {
            ReadInventoryObjStackVisitor<F> kStackVisitor = { usUniqueID, rFunctor, arItem };
            return arItem.ForEachStack(kStackVisitor);
        }

        unsigned short usUniqueID;
        const F& rFunctor;
    };

    // Visits the items of an inventory array until the visitor stops.
    BSContainer::ForEachResult FUN_14141ca60(const BSTArray<BGSInventoryItem>& arItems,
                                             const ReadInventoryObjVisitor<lambda_15176b79d9197eb1540083fe5aad869a>& arVisitor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (BSTArray<BGSInventoryItem>::const_iterator it = arItems.begin(), itEnd = arItems.end(); it != itEnd; ++it)
        {
            eResult = arVisitor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
}
}   // namespace f4m_14141ca60

// @f4 0x14141cb60
namespace f4m_14141cb60 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14141cb60 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14141cb60* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14141cb60* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14141cb60 {
    explicit ReadLockGuard14141cb60(ReadWriteLock14141cb60* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14141cb60() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14141cb60* lock;
};

struct Collection14141cb60 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14141cb60 lock;  // 78

    void FUN_14141cb60(void* argument);
};
// Work on the items with `argument`.
void FUN_14141ca60(void* items, void* argument) throw();

// Run FUN_14141ca60 on the items under the read lock.
void Collection14141cb60::FUN_14141cb60(void* argument)
{
    ReadLockGuard14141cb60 guard(&lock);
    FUN_14141ca60(items, argument);
}
}   // namespace f4m_14141cb60

// @f4 0x14141cbb0
namespace f4m_14141cbb0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

class TESBoundObject;

class TESContainer;
class TESForm;

class TESBoundObject
{
};

class TESActorBase : public TESBoundObject
{
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void GetUniqueID(unsigned short& arusUniqueID, unsigned int& aruiOwnerFormID) const;
    TESActorBase* GetLevCreaOriginalBase() const;
    bool HasQuestObjectAlias() const;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, its extra data list at 0x18)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int iRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
    };

    static BGSInventoryItem& GetScratchItem();

    // Visits the stacks until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (Stack* pStack = pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

TESContainer* FUN_1404011f0(const TESObjectREFR* apRef);   // TESObjectREFR::HasContainer

namespace GameScript
{
    // The lambda in BGSTESObjectREFRBindings.cpp that records whether the stack has a quest object alias.
    class HasQuestObjectAliasFunctor
    {
    public:
        void operator()(const BGSInventoryItem&, const BGSInventoryItem::Stack& arStack) const
        {
            bool*& rpbResult = rpbHasQuestObjectAlias;
            *rpbResult = arStack.spExtra->HasQuestObjectAlias();
        }

        bool*& rpbHasQuestObjectAlias;
    };

    // Checks one stack of an item against the unique ID.
    template <class F>
    struct ReadInventoryObjStackVisitor
    {
        BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
        {
            unsigned short usStackID = 0;
            unsigned int uiOwnerFormID = 0;
            arStack.spExtra->GetUniqueID(usStackID, uiOwnerFormID);
            BSContainer::ForEachResult eResult = BSContainer::Continue;
            if (usStackID == usUniqueID)
            {
                eResult = BSContainer::Stop;
                rFunctor(rItem, arStack);
            }
            return eResult;
        }

        unsigned short usUniqueID;
        const F& rFunctor;
        const BGSInventoryItem& rItem;
    };

    // Finds the stack with the unique ID and hands it to the functor.
    template <class F>
    struct ReadInventoryObjVisitor
    {
        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
        {
            ReadInventoryObjStackVisitor<F> kStackVisitor = { usUniqueID, rFunctor, arItem };
            return arItem.ForEachStack(kStackVisitor);
        }

        unsigned short usUniqueID;
        const F& rFunctor;
    };

    // Visits the items of an inventory array until the visitor stops.
    BSContainer::ForEachResult FUN_14141cbb0(const BSTArray<BGSInventoryItem>& arItems,
                                             const ReadInventoryObjVisitor<HasQuestObjectAliasFunctor>& arVisitor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (BSTArray<BGSInventoryItem>::const_iterator it = arItems.begin(), itEnd = arItems.end(); it != itEnd; ++it)
        {
            eResult = arVisitor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
}
}   // namespace f4m_14141cbb0

// @f4 0x14141ccc0
namespace f4m_14141ccc0 {
// Bucket table behind the holder: a bucket array of 16-byte chains.
// src: reasoned from the chains the lookup walks (no RTTI or string binds it)
struct BucketTable {
    void* buckets;
    uint32_t capacity;
    uint32_t unused;
    uint32_t count;
    uint32_t pad;
};

class KeywordHolder {
public:
    void FUN_14141ccc0(void* entry);

    char pad00[0x58];
    BucketTable table;   // +0x58
    char pad70[0x08];
    BSSpinLock lock;     // +0x78
};

extern "C" void FUN_141b10930(BSSpinLock* lock);
extern "C" void FUN_14141cbb0(BucketTable* table, void* entry);
extern "C" void FUN_141b10bf0(BSSpinLock* lock);

// Holds the owner's spin lock for the life of the scope.
struct ScopedSpinLock {
    BSSpinLock* lock;

    explicit ScopedSpinLock(BSSpinLock* value) : lock(value) { FUN_141b10930(lock); }
    ~ScopedSpinLock() {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

// Runs the bucket lookup while the holder's lock is held.
void KeywordHolder::FUN_14141ccc0(void* entry)
{
    ScopedSpinLock guard(&this->lock);
    FUN_14141cbb0(&this->table, entry);
}
}   // namespace f4m_14141ccc0

// @f4 0x14141cd10
namespace f4m_14141cd10 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_141419ba0(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_14141cd10(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_141419ba0(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14141cd10

// @f4 0x14141cd80
namespace f4m_14141cd80 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14141cd80 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14141cd80* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14141cd80* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14141cd80 {
    explicit ReadLockGuard14141cd80(ReadWriteLock14141cd80* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14141cd80() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14141cd80* lock;
};

struct Collection14141cd80 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14141cd80 lock;  // 78

    void FUN_14141cd80(void* argument);
};
// Work on the items with `argument`.
void FUN_14141cd10(void* items, void* argument) throw();

// Run FUN_14141cd10 on the items under the read lock.
void Collection14141cd80::FUN_14141cd80(void* argument)
{
    ReadLockGuard14141cd80 guard(&lock);
    FUN_14141cd10(items, argument);
}
}   // namespace f4m_14141cd80

// @f4 0x14141cdd0
namespace f4m_14141cdd0 {
// addr: 0x140bb2c10
// src: public symbol name, PC_PDB_2019 0x140bb2c10
// ActorValue::ForEachActorValue<lambda>(arFunctor, aeType)

struct ActorValueInfo_140bb2c10
{
    char pad000[0x16c];
    unsigned int flags;
    int type;
};

struct AVInfoArray_140bb2c10
{
    ActorValueInfo_140bb2c10** data;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;
};

struct ActorValue_140bb2c10
{
    char pad000[0x438];
    AVInfoArray_140bb2c10 avList;
};

struct ActorValueOwnerList_140bb2c10
{
    char pad000[0x998];
    AVInfoArray_140bb2c10 avList;
};

struct Lambda_140bb2c10;

// BSTSingletonImplicit<ActorValue>::QInstance
ActorValue_140bb2c10& FUN_14006b1f0();
// lambda operator()
int FUN_141407cc0(const Lambda_140bb2c10* functor, ActorValueInfo_140bb2c10* info);
extern ActorValueOwnerList_140bb2c10* DAT_1458cf080;

void FUN_14141cdd0(const Lambda_140bb2c10& arFunctor, int aeType)
{
    if (aeType == 5)
    {
        AVInfoArray_140bb2c10& arr = FUN_14006b1f0().avList;
        ActorValueInfo_140bb2c10** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo_140bb2c10** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo_140bb2c10* info = *it;
            if (info)
            {
                if (!FUN_141407cc0(&arFunctor, info))
                    return;
            }
        }
    }
    else
    {
        AVInfoArray_140bb2c10& arr = DAT_1458cf080->avList;
        ActorValueInfo_140bb2c10** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo_140bb2c10** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo_140bb2c10* info = *it;
            if (info && (aeType == 10 || info->type == aeType) && !(bool)((info->flags >> 1) & 1))
            {
                if (!FUN_141407cc0(&arFunctor, info))
                    return;
            }
        }
    }
}
}   // namespace f4m_14141cdd0

// @f4 0x14141ceb0
namespace f4m_14141ceb0 {
class ActorValueInfo;
class TESForm;

// src: PC_PDB_2019 (BSTSingletonImplicit<T>)
template <class T>
struct BSTSingletonImplicit {
    static T& QInstance();
};

// src: PC_PDB_2019 (BSTArray<T> as used here: storage, capacity, count)
template <class T>
class ArrayView14141ceb0 {
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++() { ++pItem; return *this; }
        T& operator*() const { return *pItem; }
        T* pItem;
    };

    iterator begin() const { T* p = 0; if (uiSize) p = pData; return iterator(p); }
    iterator end() const { return iterator(uiSize == 0 ? 0 : pData + uiSize); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (*it && arFunctor(*it) == 0)
                break;
        }
    }

    T* pData;               // 00
    uint32_t uiCapacity;    // 08
    uint32_t uiPad;         // 0c
    uint32_t uiSize;        // 10
};

// src: PC_PDB_2019 (ActorValueInfo)
class ActorValueInfo {
public:
    bool GetIsHidden() const { return ((uiFlags >> 1) & 1) != 0; }

    char unk000[0x16c];
    uint32_t uiFlags;       // 16c
    uint32_t eType;         // 170
};

// src: PC_PDB_2019 (ActorValue)
class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    enum AVType {
        kDerived = 5,
        kAll = 10
    };

    // ForEachActorValue<lambda> (its lambda type name cannot be written in source)
    static void FUN_14141ceb0(const struct SumDamageLambda14141ceb0& arFunctor, AVType aeType);

    ActorValueInfo* pNamedValues[0x87];             // 000 the named actor values (pABSORB_CHANCE...)
    ArrayView14141ceb0<ActorValueInfo*> DerivedA;   // 438
};

// src: PC_PDB_2019 (TESDataHandler, reduced)
class TESDataHandler {
public:
    char unk000[0x998];
    ArrayView14141ceb0<ActorValueInfo*> ActorValueInfoA;   // 998 formArrays[ACTOR_VALUE_INFO]
};

extern TESDataHandler* DAT_1458cf080;   // TESDataHandler::pinstanceS

// src: PC_PDB_2019 (ActorValueOwner)
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
};

class Actor {
public:
    char unk00[0x58];
    ActorValueOwner kActorValueOwner;   // 58
};

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// The lambda of the binding: sums base - current over the actor values.
struct SumDamageLambda14141ceb0 {
    float& rfTotal;     // 00
    Actor*& rpActor;    // 08

    __forceinline BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        rfTotal += rpActor->kActorValueOwner.GetBaseActorValue(*apInfo) - rpActor->kActorValueOwner.GetActorValue(*apInfo);
        return BSContainer::kContinue;
    }

    // The same call operator, as compiled out of line in the game.
    BSContainer::ForEachResult FUN_141407580(ActorValueInfo* apInfo) const;
};

// The filter of ForEachActorValue: the values of a type that are not hidden.
struct FilteredActorValueVisitor14141ceb0 {
    FilteredActorValueVisitor14141ceb0(const SumDamageLambda14141ceb0& arFunctor, ActorValue::AVType aeType) : rFunctor(arFunctor), eType(aeType) {}
    __forceinline BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        if ((eType == ActorValue::kAll || apInfo->eType == (uint32_t)eType) && !apInfo->GetIsHidden())
            return rFunctor.FUN_141407580(apInfo);
        return BSContainer::kContinue;
    }
    const SumDamageLambda14141ceb0& rFunctor;
    ActorValue::AVType eType;
};

// src: PC_PDB_2019 0x14141ceb0
void ActorValue::FUN_14141ceb0(const SumDamageLambda14141ceb0& arFunctor, AVType aeType)
{
    if (aeType == kDerived)
    {
        QInstance().DerivedA.ForEach(arFunctor);
    }
    else
    {
        FilteredActorValueVisitor14141ceb0 kVisitor(arFunctor, aeType);
        DAT_1458cf080->ActorValueInfoA.ForEach(kVisitor);
    }
}
}   // namespace f4m_14141ceb0

// @f4 0x14141cfe0
namespace f4m_14141cfe0 {
// The routine walks a two-dimensional index space held by the caller object and
// counts the entries that survive a sequence of filters.  Its real name is not
// known; the placeholder is kept so the address stays bound to this definition.

struct FilterOwner {
    void* unk00;
    void* unk08;
    uint32_t count;
};

struct FilterResults {
    bool* accepted;
    uint32_t* matches;
};

struct Candidate {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    uint32_t unkE8;
    uint16_t unkEC;
};

extern void* DAT_145aa4288;
extern void* DAT_1458cee90;

Candidate** FUN_1401d2d00(FilterOwner* owner, uint32_t outer, uint32_t inner);
bool FUN_1400f73a0(void* context, Candidate* candidate, uint32_t flags);
bool FUN_1400e51a0(void* context, Candidate* candidate, uint32_t flags);
bool FUN_1403b3820(Candidate* candidate);
bool FUN_1403c2d60(Candidate* candidate);
void FUN_1403b3b70(Candidate* candidate);

int FUN_14141cfe0(FilterOwner* owner, FilterResults* results)
{
    for (uint32_t outer = 0; outer < owner->count; ++outer) {
        for (uint32_t inner = 0; inner < owner->count; ++inner) {
            Candidate* candidate = *FUN_1401d2d00(owner, outer, inner);
            if (!candidate)
                continue;

            if (!FUN_1400f73a0(DAT_145aa4288, candidate, 0) ||
                FUN_1400e51a0(DAT_1458cee90, candidate, 0)) {
                *results->accepted = false;
                continue;
            }
            if (!FUN_1403b3820(candidate) ||
                (candidate->unkEC != 0 && !FUN_1403c2d60(candidate))) {
                FUN_1403b3b70(candidate);
                continue;
            }
            ++*results->matches;
        }
    }
    return 1;
}
}   // namespace f4m_14141cfe0
