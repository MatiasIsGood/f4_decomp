// src/f4staging/f4blk_1409d0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1409d80e0
namespace f4m_1409d80e0 {
void FUN_141b10930(void*);
void FUN_1409da600(void*, void*);
void FUN_141b10bf0(void*);

void FUN_1409d80e0(void* apArg1, void* apArg2)
{
    FUN_141b10930(apArg1);
    FUN_1409da600((uint8_t*)apArg1 + 0x10, apArg2);
    if (apArg1 != 0)
    {
        FUN_141b10bf0(apArg1);
    }
}
}   // namespace f4m_1409d80e0

// @f4 0x1409d81e0
namespace f4m_1409d81e0 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool FUN_1401a6c20(Element* element, int flags);
extern int FUN_1409d0ae0(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (FUN_1401a6c20(element, 0)) {
        return FUN_1409d0ae0(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int FUN_1409d81e0(ElementList* list, void** context) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, context);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1409d81e0

// @f4 0x1409d8270
namespace f4m_1409d8270 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void FUN_1409d81e0(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void FUN_1409d8270(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    FUN_1409d81e0(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_1409d8270

// @f4 0x1409d82c0
namespace f4m_1409d82c0 {
// One inventory entry: the object and its stack of extra data.  src: PDB 1.10.155
struct BGSInventoryItem {
    void* pObject;
    void* spStackData;
};

// The visitor a caller hands to the array iteration.  src: PDB 1.10.155
struct InventoryItemVisitor;

// The visitor's operator(): returns 1 to keep iterating, anything else to stop.  src: PDB 1.10.155
int FUN_1409d54e0(__int64 visitor, __int64 item);

// BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>: the heap block first, then the element count.
// src: PDB 1.10.155
struct InventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Visits every inventory entry until the visitor asks to stop; returns the visitor's last answer.
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach  src: PDB 1.10.155
int FUN_1409d82c0(const InventoryItemArray& items, const InventoryItemVisitor& visitor)
{
    unsigned int count = items.size;
    BGSInventoryItem* itemEnd = nullptr;
    BGSInventoryItem* item = nullptr;
    if (count != 0) {
        item = (BGSInventoryItem*)items.data;
        itemEnd = item + count;
    }
    int result = 1;
    while (item != itemEnd) {
        result = FUN_1409d54e0((__int64)&visitor, (__int64)item);
        if (result != 1)
            break;
        ++item;
    }
    return result;
}
}   // namespace f4m_1409d82c0

// @f4 0x1409d8330
namespace f4m_1409d8330 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void FUN_1409d82c0(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void FUN_1409d8330(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    FUN_1409d82c0(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_1409d8330

// @f4 0x1409d8380
namespace f4m_1409d8380 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;
class TBO_InstanceData;

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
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

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

class ExtraDataList;

// src: PC_PDB_2019 (TESForm: form type at 0x1a)
class TESFormLayout
{
public:
    char cData[0x1a];
    unsigned char cFormType;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, extra data at 0x18, count at 0x20, flags at 0x24)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int uiRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
        unsigned int iCount;
        // Stack flag 5.
        bool QFlag5() const { return bFlag5; }

        unsigned short usFlagsLow : 5;
        unsigned short bFlag5 : 1;
    };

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

// Remembers the first armor stack with stack flag 5 set (bit 5 of its flags).
struct FlaggedStackMatcher
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        if (arStack.QFlag5())
        {
            rpItem = pCurrentItem;
            rpStack = &arStack;
        }
        return rpItem ? BSContainer::Stop : BSContainer::Continue;
    }

    const BGSInventoryItem*& rpItem;
    const BGSInventoryItem::Stack*& rpStack;
    const BGSInventoryItem* pCurrentItem;
};

// The lambda in PowerArmor.cpp that finds the power armor piece whose stack has flag 5.
class lambda_9fb7a8de59feceedd84ebf62bb0fc349
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        const TESFormLayout* pObject = reinterpret_cast<const TESFormLayout*>(arItem.pObject);
        if (pObject && pObject->cFormType == 0x1d)
        {
            const FlaggedStackMatcher kMatcher = { rpItem, rpStack, &arItem };
            arItem.ForEachStack(kMatcher);
        }
        return BSContainer::Continue;
    }

    const BGSInventoryItem*& rpItem;
    const BGSInventoryItem::Stack*& rpStack;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x1409d8380
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(const F& functor) const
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

template BSContainer::ForEachResult BSTArray<BGSInventoryItem>::ForEach<lambda_9fb7a8de59feceedd84ebf62bb0fc349>(const lambda_9fb7a8de59feceedd84ebf62bb0fc349& functor) const;
}   // namespace f4m_1409d8380

// @f4 0x1409d83f0
namespace f4m_1409d83f0 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void FUN_1409d8380(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void FUN_1409d83f0(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    FUN_1409d8380(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_1409d83f0

// @f4 0x1409d8440
namespace f4m_1409d8440 {
class HeapItem10Visitor;

// src: reasoned name. A 0x10-byte item of the array.
struct HeapItem10 {
    char bytes[0x10];
};

// src: reasoned name. A heap array of 0x10-byte items (block at +0, count at +0x10).
struct HeapItem10Array {
    HeapItem10* data;     // 00
    uint32_t capacity;    // 08
    uint32_t pad0C;       // 0C
    uint32_t size;        // 10
};

bool FUN_1401a6c20(HeapItem10* item, uint32_t unk);                // whether the item takes part
uint32_t FUN_1409dc5a0(HeapItem10Visitor* visitor, HeapItem10* item);  // visits one item; 1 continues the walk

// Visits the item when it takes part; an item that does not counts as 1.
inline uint32_t VisitIfActive_1409dc5a0(HeapItem10Visitor** visitor, HeapItem10* item)
{
    if (FUN_1401a6c20(item, 0)) {
        return FUN_1409dc5a0(*visitor, item);
    }
    return 1;
}

// src: reasoned name (one instance of a filtered walk template). Visits the taking-part items while the visitor
// answers 1 and returns the last answer (1 when nothing stopped it).
uint32_t FUN_1409d8440(HeapItem10Array* array, HeapItem10Visitor** visitor)
{
    HeapItem10* it = array->size == 0 ? 0 : array->data;
    HeapItem10* end = array->size == 0 ? 0 : array->data + array->size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = VisitIfActive_1409dc5a0(visitor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1409d8440

// @f4 0x1409d84d0
namespace f4m_1409d84d0 {
struct LockObject
{
    uint32_t state;
};
struct Registry;

void FUN_141b10930(LockObject* lock);
void FUN_141b10bf0(LockObject* lock);
void FUN_1409d8440(Registry* registry, void* entry);

struct Owner
{
    uint8_t reserved[0x58];
    uint64_t registry;
    uint8_t reserved2[0x18];
    LockObject lock;

    void FUN_1409d84d0(void* entry);
};

// Holds a lock for the duration of a scope.
struct LockHolder
{
    LockObject* held;

    void Enter(LockObject* target)
    {
        held = target;
        FUN_141b10930(target);
    }
    void Leave()
    {
        if (held)
        {
            FUN_141b10bf0(held);
        }
    }
};

// Passes the entry to the registry while holding the owner's lock.
void Owner::FUN_1409d84d0(void* entry)
{
    LockHolder holder;
    holder.Enter(&lock);
    FUN_1409d8440(reinterpret_cast<Registry*>(&registry), entry);
    holder.Leave();
}
}   // namespace f4m_1409d84d0

// @f4 0x1409d8520
namespace f4m_1409d8520 {
class HeapItem10Visitor;

// src: reasoned name. A 0x10-byte item of the array.
struct HeapItem10 {
    char bytes[0x10];
};

// src: reasoned name. A heap array of 0x10-byte items (block at +0, count at +0x10).
struct HeapItem10Array {
    HeapItem10* data;     // 00
    uint32_t capacity;    // 08
    uint32_t pad0C;       // 0C
    uint32_t size;        // 10
};

bool FUN_1401a6c20(HeapItem10* item, uint32_t unk);                // whether the item takes part
uint32_t FUN_1409d1130(HeapItem10Visitor* visitor, HeapItem10* item);  // visits one item; 1 continues the walk

// Visits the item when it takes part; an item that does not counts as 1.
inline uint32_t VisitIfActive_1409d1130(HeapItem10Visitor** visitor, HeapItem10* item)
{
    if (FUN_1401a6c20(item, 0)) {
        return FUN_1409d1130(*visitor, item);
    }
    return 1;
}

// src: reasoned name (one instance of a filtered walk template). Visits the taking-part items while the visitor
// answers 1 and returns the last answer (1 when nothing stopped it).
uint32_t FUN_1409d8520(HeapItem10Array* array, HeapItem10Visitor** visitor)
{
    HeapItem10* it = array->size == 0 ? 0 : array->data;
    HeapItem10* end = array->size == 0 ? 0 : array->data + array->size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = VisitIfActive_1409d1130(visitor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1409d8520

// @f4 0x1409d85b0
namespace f4m_1409d85b0 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void FUN_1409d8520(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void FUN_1409d85b0(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    FUN_1409d8520(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_1409d85b0

// @f4 0x1409d8600
namespace f4m_1409d8600 {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

struct SetAddonTextureDegradeFunctor;

void* FUN_1401e2a10();

struct ArmorAddonEquipCheck
{
    virtual void unk00();
    virtual bool IsValid(void* apContext, bool abFlag);
};

struct ArmorAddonArray
{
    BSContainer::ForEachResult FUN_1409d7730(SetAddonTextureDegradeFunctor& arFunctor) const;
};

struct TESObjectARMO
{
    uint8_t unk00[0x1a];
    uint8_t formType;
    uint8_t unk1b[0x210 - 0x1b];
    ArmorAddonEquipCheck kEquipCheck;
    uint8_t unk218[0x2a8 - 0x218];
    ArmorAddonArray kAddons;
};

struct InventoryStack
{
    uint8_t unk00[0x10];
    InventoryStack* pNextStack;
    uint8_t unk18[0x24 - 0x18];
    uint16_t usFlags;

    bool IsEquipped() const { return ((usFlags >> 4) & 1) != 0; }
    bool HasSlotFlags() const { return (usFlags & 7) != 0; }
};

struct BGSInventoryItem
{
    TESObjectARMO* pObject;
    InventoryStack* pStackData;
};

struct ReequipArmorAddonsClosure
{
    SetAddonTextureDegradeFunctor& rFunctor;

    __forceinline BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        TESObjectARMO* pArmor = arItem.pObject;
        if (pArmor && pArmor->formType == 0x1D)
        {
            SetAddonTextureDegradeFunctor& rAddonFunctor = rFunctor;
            InventoryStack* pStack = arItem.pStackData;
            BSContainer::ForEachResult eResult = BSContainer::kContinue;
            do
            {
                if (!pStack)
                    break;
                if (pStack->IsEquipped() || (pStack->HasSlotFlags() && !pArmor->kEquipCheck.IsValid(FUN_1401e2a10(), false)))
                {
                    ArmorAddonArray* pAddons = &pArmor->kAddons;
                    if (pAddons)
                        pAddons->FUN_1409d7730(rAddonFunctor);
                }
                eResult = BSContainer::kContinue;
                pStack = pStack->pNextStack;
            } while (eResult == BSContainer::kContinue);
        }
        return BSContainer::kContinue;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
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

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& arFunctor) const;
};

// src: PC_PDB_2019 0x1409d8600
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<ReequipArmorAddonsClosure>(const ReequipArmorAddonsClosure& arFunctor) const
{
    for (auto& rItem : *this)
    {
        if (arFunctor(rItem) != BSContainer::kContinue)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1409d8600

// @f4 0x1409d86f0
namespace f4m_1409d86f0 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void FUN_1409d8600(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void FUN_1409d86f0(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    FUN_1409d8600(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_1409d86f0

// @f4 0x1409d8740
namespace f4m_1409d8740 {
class TESForm;

template <class T>
class BSTArrayIterator_1409d8740
{
public:
    BSTArrayIterator_1409d8740(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator_1409d8740& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator_1409d8740& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray_1409d8740 : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator_1409d8740<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

class TESDataHandler_1409d8740
{
public:
    uint8_t ucUnknown00[0xdd0];
    BSTArray_1409d8740<TESForm*> pFormArrayA[2];
};

extern TESDataHandler_1409d8740* DAT_1458cf080;

struct LambdaContext_1409d8740
{
    TESForm** ppCurrent;
    bool* pbFlag;
    void* pContext;
};

int FUN_1409d5f00(LambdaContext_1409d8740* apContext, TESForm* apForm) throw();

struct FormList_1409d8740
{
    uint64_t uiUnknown00;
    BSTArray_1409d8740<TESForm*> kForms;
};

int FUN_1409d8740(FormList_1409d8740* apList, void** apContext)
{
    BSTArray_1409d8740<TESForm*>::iterator it = apList->kForms.begin();
    BSTArray_1409d8740<TESForm*>::iterator end = apList->kForms.end();
    for (; it != end; ++it) {
        TESForm* pCurrent = *it;
        bool bFlag = false;
        LambdaContext_1409d8740 kContext = { &pCurrent, &bFlag, *apContext };
        BSTArray_1409d8740<TESForm*>& kAll = DAT_1458cf080->pFormArrayA[0];
        BSTArray_1409d8740<TESForm*>::iterator jt = kAll.begin();
        BSTArray_1409d8740<TESForm*>::iterator jend = kAll.end();
        for (; jt != jend; ++jt) {
            if (*jt && !FUN_1409d5f00(&kContext, *jt))
                break;
        }
    }
    return 1;
}
}   // namespace f4m_1409d8740

// @f4 0x1409d8830
namespace f4m_1409d8830 {
template <class T>
struct ArrayIterator {
    T* ptr;
    ArrayIterator(T* p) : ptr(p) {}
    bool operator!=(const ArrayIterator& other) const { return ptr != other.ptr; }
    ArrayIterator& operator++() { ++ptr; return *this; }
    T& operator*() const { return *ptr; }
};

// Minimal view of the engine's dynamic array: heap block, then the element count.
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(data) + size; }


    template <class Functor>
    void ForEach(Functor& functor)
    {
        ArrayIterator<T> it(begin());
        ArrayIterator<T> last(end());
        for (; it != last; ++it) {
            if (functor.FUN_1409dc680(*it) != 1)
                break;
        }
    }
};

struct BGSAddonEntry {
    void* addon;
    uint64_t unk08;
};

struct QueueAddonsFunctor {
    int FUN_1409dc680(BGSAddonEntry& entry);
};

struct AddonHolder {
    BSTArray<BGSAddonEntry> addons;
};

struct FormBase {
    void* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

struct AddonForm : FormBase {
    uint8_t unk1b;
    uint8_t unk1c[0x284];
};

struct AddonFormFull : AddonForm, AddonHolder {
};

struct FormFunctor {
    QueueAddonsFunctor* functor;
    int operator()(FormBase* form)
    {
        if (form->formType == 0x1d) {
            AddonHolder* holder = static_cast<AddonFormFull*>(form);
            if (holder)
                holder->addons.ForEach(*functor);
        }
        return 1;
    }
};

struct FormList {
    uint64_t unk00;
    BSTArray<FormBase*> forms;
};

// Runs the addon-queueing functor over the addon list of every form of type 0x1d in the list.
int FUN_1409d8830(FormList* list, FormFunctor* functor)
{
    ArrayIterator<FormBase*> it(list->forms.begin());
    ArrayIterator<FormBase*> last(list->forms.end());
    for (; it != last; ++it) {
        if ((*functor)(*it) != 1)
            break;
    }
    return 1;
}
}   // namespace f4m_1409d8830

// @f4 0x1409d88f0
namespace f4m_1409d88f0 {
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

uint32_t FUN_1409d4680(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_1409d88f0(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_1409d4680(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1409d88f0

// @f4 0x1409d8960
namespace f4m_1409d8960 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void FUN_1409d88f0(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void FUN_1409d8960(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    FUN_1409d88f0(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_1409d8960

// @f4 0x1409d89b0
namespace f4m_1409d89b0 {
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

uint32_t FUN_1409d1ff0(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_1409d89b0(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_1409d1ff0(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1409d89b0

// @f4 0x1409d8af0
namespace f4m_1409d8af0 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void FUN_1409d8a20(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void FUN_1409d8af0(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    FUN_1409d8a20(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_1409d8af0

// @f4 0x1409d8b40
namespace f4m_1409d8b40 {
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

uint32_t FUN_1409d3c20(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_1409d8b40(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_1409d3c20(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1409d8b40

// @f4 0x1409d8bb0
namespace f4m_1409d8bb0 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void FUN_1409d8b40(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void FUN_1409d8bb0(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    FUN_1409d8b40(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_1409d8bb0

// @f4 0x1409d8c00
namespace f4m_1409d8c00 {
struct Item16_FUN_1409d8c00 { void* a; void* b; };

bool FUN_1401a6c20(Item16_FUN_1409d8c00* item, void* arg);
int FUN_1409d2d80(void* context, Item16_FUN_1409d8c00* item);

struct Visitor_FUN_1409d8c00
{
    void* context;

    int operator()(Item16_FUN_1409d8c00* item)
    {
        if (FUN_1401a6c20(item, 0))
            return FUN_1409d2d80(context, item);
        return 1;
    }
};

struct ItemArray_FUN_1409d8c00
{
    Item16_FUN_1409d8c00* data;     // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0C;
    uint32_t size;                  // 0x10

    Item16_FUN_1409d8c00* begin() { return size == 0 ? 0 : data; }
    Item16_FUN_1409d8c00* end() { return size == 0 ? 0 : data + size; }

    int FUN_1409d8c00(Visitor_FUN_1409d8c00& visit);
};

int ItemArray_FUN_1409d8c00::FUN_1409d8c00(Visitor_FUN_1409d8c00& visit)
{
    Item16_FUN_1409d8c00* it = begin();
    Item16_FUN_1409d8c00* last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = visit(it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1409d8c00

// @f4 0x1409d8c90
namespace f4m_1409d8c90 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void FUN_1409d8c00(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void FUN_1409d8c90(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    FUN_1409d8c00(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_1409d8c90

// @f4 0x1409d8ce0
namespace f4m_1409d8ce0 {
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

uint32_t FUN_1409d4e60(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_1409d8ce0(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_1409d4e60(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1409d8ce0

// @f4 0x1409d8d50
namespace f4m_1409d8d50 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void FUN_1409d8ce0(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void FUN_1409d8d50(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    FUN_1409d8ce0(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_1409d8d50

// @f4 0x1409d8da0
namespace f4m_1409d8da0 {
struct Keyword;

struct KeywordCollection
{
    virtual ~KeywordCollection();
    virtual bool HasKeyword(const Keyword* keyword, void* context);
};

struct Form
{
    void* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t changeFlags;
    uint8_t formType;

    KeywordCollection* ArmorKeywords()
    {
        const size_t keywordsOffset = 0x210;
        return reinterpret_cast<KeywordCollection*>(reinterpret_cast<char*>(this) + keywordsOffset);
    }
};

struct FormArray
{
    Form** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;

    Form** Begin() const { return !size ? 0 : entries; }
    Form** End() const { return !size ? 0 : entries + size; }
};

enum VisitResult { Stop, Continue };

struct ArmorKeywordVisitor
{
    const Keyword* keyword;
    bool found;

    VisitResult Visit(Form* form)
    {
        if (form->formType == 0x1d && form->ArmorKeywords()->HasKeyword(keyword, 0))
            found = true;
        return found ? Stop : Continue;
    }
};

VisitResult FUN_1409d8da0(const FormArray* forms, ArmorKeywordVisitor& visitor)
{
    Form** current = forms->Begin();
    Form** end = forms->End();
    VisitResult result = Continue;
    for (; current != end; ++current)
    {
        result = visitor.Visit(*current);
        if (result != Continue)
            break;
    }
    return result;
}
}   // namespace f4m_1409d8da0

// @f4 0x1409d8e40
namespace f4m_1409d8e40 {
class ActorValueInfo;

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& arInfo, float afDelta);
    virtual void RestoreActorValue(int aeModifier, const ActorValueInfo& arInfo, float afDelta);
};

class Actor
{
public:
    uint8_t uiFormHeader[0x58];
    ActorValueOwner kActorValueOwner;
};

// The saved value of every actor value, in actor value order.
struct SavedActorValues
{
    uint64_t uiHeader;
    float* pValues;
};

// Restores each actor value of an actor whose saved value is not positive.
struct RestoreSavedValueFunctor
{
    void operator()(const ActorValueInfo& arInfo) const
    {
        const float fSaved = rSaved.pValues[rIndex];
        if (!(fSaved > 0.0f))
            pActor->kActorValueOwner.RestoreActorValue(2, arInfo, fSaved - 1.0f);
        ++rIndex;
    }

    SavedActorValues& rSaved;
    uint32_t& rIndex;
    Actor* pActor;
};

// Calls the functor for each actor value form of the requested type.
struct ForEachFormOfTypeFunctor
{
    const int* pType;
    const RestoreSavedValueFunctor* pFunctor;
};

class TESDataHandler
{
public:
    void FUN_1409da510(int aeFormType, const ForEachFormOfTypeFunctor& arFunctor);
};

extern TESDataHandler* DAT_1458cf080;

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(T* apEntry) : pEntry(apEntry) {}
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        T& operator*() const { return *pEntry; }

        T* pEntry;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? static_cast<T*>(0) : static_cast<T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? static_cast<T*>(0) : static_cast<T*>(data) + size); }
};

class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    static void FUN_1409d8e40(const RestoreSavedValueFunctor& arFunctor, int aeType);

    ActorValueInfo* pNamedValues[0x87];
    BSTArray<ActorValueInfo*> kIndexedValues;
};

// Type 5 walks the indexed actor value list; any other type walks the actor value forms of that type.
void ActorValue::FUN_1409d8e40(const RestoreSavedValueFunctor& arFunctor, int aeType)
{
    if (aeType == 5)
    {
        for (ActorValueInfo* pInfo : QInstance().kIndexedValues)
        {
            if (pInfo)
                arFunctor(*pInfo);
        }
    }
    else
    {
        ForEachFormOfTypeFunctor kVisitor = { &aeType, &arFunctor };
        DAT_1458cf080->FUN_1409da510(0x62, kVisitor);
    }
}
}   // namespace f4m_1409d8e40

// @f4 0x1409d8f30
namespace f4m_1409d8f30 {
// FUN_1409d8f30: hands the actor values of one type to FUN_1409d4b50 with the visitor until it answers 0. For the
// condition type the list is ActorValue's condition values; otherwise every actor value form of that type (or of any
// type for 10), leaving out those with flag bit 1. Names after CommonLibF4 (ActorValueInfo.h, TESDataHandler.h,
// TESForms.h); the classes are private stand-ins (untouched ranges by offset), BSTArray from include/.

class Visitor;

class TESForm
{
};

class ActorValueInfo : public TESForm
{
public:
    bool IsFlagSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    uint8_t unknown000[0x16c];
    uint32_t flags;
    int32_t avType;
};

template <class T>
struct PointerArray
{
    bool empty() const { return base.size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(allocator.data); }
    T** end() { return empty() ? 0 : static_cast<T**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class ActorValue
{
public:
    uint8_t unknown000[0x438];
    PointerArray<ActorValueInfo> conditionActorValues;
};

const uint32_t kAVIF = 0x62;   // the actor value form type (CommonLibF4 TESForms.h)

class TESDataHandler
{
public:
    uint8_t unknown000[0x68];
    PointerArray<TESForm> formArrays[kAVIF + 1];
};

const int32_t kCondition = 5;   // AVType (CommonLibF4 ActorValueInfo.h)
const int32_t kAnyType = 10;

ActorValue* FUN_14006b1f0();          // ActorValue::GetSingleton (src: CommonLibF4 id 405390)
extern TESDataHandler* DAT_1458cf080;  // TESDataHandler::singleton (src: CommonLibF4 id 711558)
int FUN_1409d4b50(Visitor* visitor, ActorValueInfo* info);

void FUN_1409d8f30(Visitor* visitor, int32_t type)
{
    if (type == kCondition)
    {
        for (ActorValueInfo* info : FUN_14006b1f0()->conditionActorValues)
        {
            if (info && !FUN_1409d4b50(visitor, info))
                return;
        }
    }
    else
    {
        for (TESForm* form : DAT_1458cf080->formArrays[kAVIF])
        {
            ActorValueInfo* info = static_cast<ActorValueInfo*>(form);
            if (info && (type == kAnyType || info->avType == type) && !info->IsFlagSet(1))
            {
                if (!FUN_1409d4b50(visitor, info))
                    return;
            }
        }
    }
}
}   // namespace f4m_1409d8f30
