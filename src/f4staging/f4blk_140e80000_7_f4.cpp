// src/f4staging/f4blk_140e80000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140e87120
namespace f4m_140e87120 {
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
    BSContainer::ForEachResult ForEach(F& functor) const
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
};

class TESBoundObject;

class TESForm;
class BGSEquipSlot;

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long iRefCount;   // BSIntrusiveRefCounted
};

// src: PC_PDB_2019 (BGSObjectInstance: the object and its instance data)
class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& arRhs);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = spInstanceData;
        if (pData && _InterlockedDecrement(&pData->iRefCount) == 0)
            delete pData;
    }

    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

// src: PC_PDB_2019 (BGSEquipType::GetEquipSlotIndex)
class BGSEquipType
{
public:
    static unsigned int GetEquipSlotIndex(const BGSObjectInstance& arObject, const BGSEquipSlot* apSlot);
};

// src: PC_PDB_2019 (EquippedItem: the object instance, then its slot)
class EquippedItem : public BGSObjectInstance
{
public:
    const BGSEquipSlot* pEquipSlot;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    struct Stack;

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    // Finds whether the object in the given slot can be unequipped.
    struct CanUnequipObjectFunctor
    {
        CanUnequipObjectFunctor(const BGSObjectInstance& arObject, unsigned int auiSlotIndex)
            : kObject(arObject), uiSlotIndex(auiSlotIndex), bCanUnequip(true)
        {
        }
        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

        BGSObjectInstance kObject;
        unsigned int uiSlotIndex;
        bool bCanUnequip;
    };

    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

class TESContainer;

// src: PC_PDB_2019 (TESObjectREFR::pInventoryList at 0xf8)
class Actor
{
public:
    char cTESObjectREFR[0xf8];
    BGSInventoryList* pInventoryList;
};

TESContainer* FUN_1404011f0(Actor* apRef);   // TESObjectREFR::HasContainer

// The container lambda: visits the base container's objects through the scratch item.
struct ContainerObjectVisitor
{
    BGSInventoryItem& rScratchItem;
    BGSInventoryList::CanUnequipObjectFunctor& rFunctor;
};

void FUN_140e8a260(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

// src: PC_PDB_2019 (ActorEquipManager)
class ActorEquipManager
{
public:
    bool UnequipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiNumber, const BGSEquipSlot* apSlot, unsigned int auiStackID,
                       bool abPreventEquip, bool abForceUnequip, bool abPlaySound, bool abApplyNow, const BGSEquipSlot* apSlotBeingReplaced);
};

extern ActorEquipManager* DAT_1459d75c8;   // ActorEquipManager::pinstanceS

// A lambda in AIProcess_MiddleHigh.cpp that unequips an equipped item when the inventory allows it: what it captures.
class UnequipEquippedItemFunctor
{
public:
    BSContainer::ForEachResult FUN_140e87120(const EquippedItem& arEquippedItem) const;

    Actor*& rpActor;
};

// Unequips one equipped item of the actor, unless something in the inventory keeps it equipped.
BSContainer::ForEachResult UnequipEquippedItemFunctor::FUN_140e87120(const EquippedItem& arEquippedItem) const
{
    BGSInventoryList::CanUnequipObjectFunctor checkCanUnequip(arEquippedItem, BGSEquipType::GetEquipSlotIndex(arEquippedItem, arEquippedItem.pEquipSlot));
    BGSInventoryList* pList = rpActor->pInventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(pList->rwLock);
        pList->data.ForEach(checkCanUnequip);
    }
    else
    {
        TESContainer* pContainer = FUN_1404011f0(rpActor);
        if (pContainer)
        {
            ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), checkCanUnequip };
            FUN_140e8a260(pContainer, kVisitor);
        }
    }
    if (checkCanUnequip.bCanUnequip)
        DAT_1459d75c8->UnequipObject(rpActor, arEquippedItem, 1, 0, 0xffffffff, false, false, true, false, 0);
    return BSContainer::Continue;
}
}   // namespace f4m_140e87120

// @f4 0x140e872e0
namespace f4m_140e872e0 {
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

class TESForm;
class BGSEquipSlot;

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long iRefCount;   // BSIntrusiveRefCounted
};

// src: PC_PDB_2019 (BGSObjectInstance: the object and its instance data)
class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& arRhs);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = spInstanceData;
        if (pData && _InterlockedDecrement(&pData->iRefCount) == 0)
            delete pData;
    }

    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

// src: PC_PDB_2019 (BGSEquipType::GetEquipSlotIndex)
class BGSEquipType
{
public:
    static unsigned int GetEquipSlotIndex(const BGSObjectInstance& arObject, const BGSEquipSlot* apSlot);
};

// src: PC_PDB_2019 (EquippedItem: the object instance, then its slot)
class EquippedItem : public BGSObjectInstance
{
public:
    const BGSEquipSlot* pEquipSlot;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    struct Stack;

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    // Finds whether the object in the given slot can be unequipped.
    struct CanUnequipObjectFunctor
    {
        CanUnequipObjectFunctor(const BGSObjectInstance& arObject, unsigned int auiSlotIndex)
            : kObject(arObject), uiSlotIndex(auiSlotIndex), bCanUnequip(true)
        {
        }
        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

        BGSObjectInstance kObject;
        unsigned int uiSlotIndex;
        bool bCanUnequip;
    };

    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

class TESContainer;

// src: PC_PDB_2019 (TESObjectREFR::pInventoryList at 0xf8)
class Actor
{
public:
    char cTESObjectREFR[0xf8];
    BGSInventoryList* pInventoryList;
};

TESContainer* FUN_1404011f0(Actor* apRef);   // TESObjectREFR::HasContainer

// The container lambda: visits the base container's objects through the scratch item.
struct ContainerObjectVisitor
{
    BGSInventoryItem& rScratchItem;
    BGSInventoryList::CanUnequipObjectFunctor& rFunctor;
};

void FUN_140e8a260(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

// The lambda in AIProcess_MiddleHigh.cpp that checks an equipped item can be unequipped: what it captures, in order.
class lambda_e232aac21399607187c788e62a77e6da
{
public:
    BSContainer::ForEachResult operator()(const EquippedItem& arEquippedItem) const;

    Actor*& rpActor;
};

// src: PC_PDB_2019 0x140e872e0
BSContainer::ForEachResult lambda_e232aac21399607187c788e62a77e6da::operator()(const EquippedItem& arEquippedItem) const
{
    BGSInventoryList::CanUnequipObjectFunctor checkCanUnequip(arEquippedItem, BGSEquipType::GetEquipSlotIndex(arEquippedItem, arEquippedItem.pEquipSlot));
    Actor* pActor = rpActor;
    BGSInventoryList* pList = pActor->pInventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(pList->rwLock);
        for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
        {
            if (checkCanUnequip(*it) != BSContainer::Continue)
                break;
        }
    }
    else
    {
        TESContainer* pContainer = FUN_1404011f0(pActor);
        if (pContainer)
        {
            ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), checkCanUnequip };
            FUN_140e8a260(pContainer, kVisitor);
        }
    }
    return checkCanUnequip.bCanUnequip ? BSContainer::Continue : BSContainer::Stop;
}
}   // namespace f4m_140e872e0

// @f4 0x140e87450
namespace f4m_140e87450 {
inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

struct Counted_140e87450 {
    virtual void v0() = 0;
    virtual void Release() = 0;
    volatile long refCount;
};

struct Ref_140e87450 {
    Ref_140e87450() throw() : ptr(0) {}
    ~Ref_140e87450() throw() {
        Counted_140e87450* p = ptr;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->Release();
    }
    Counted_140e87450* ptr;
};

struct Provider_140e87450 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void* Get();
};

struct Target_140e87450 {
    char pad[0x78];
    Provider_140e87450 provider;
};

struct Owner_140e87450 {
    char pad[0x10];
    void* key;
    char pad2[0x40];
    void* source;
    char pad3[8];
    void* slot;
};

struct Args_140e87450 {
    void* first;
    void* second;
    char pad[0x10];
    Owner_140e87450* owner;
};

void* ResolveOverrideWithFallbacks(const void*, const void*, const void*) throw();
void* AllocateDefaultAlignedBytes(uint64_t size) throw();
bool FUN_141ca7d20(void*) throw();
uint32_t FUN_1402fb1a0(void*, Args_140e87450*) throw();
bool FUN_141c8e250(void*, Ref_140e87450*) throw();
void* FUN_1401ca9c0(void*, Counted_140e87450*, uint32_t) throw();
void FUN_140e8c2a0(void** slot, void* value) throw();

int FUN_140e87450(void* unused, Args_140e87450* args)
{
    Owner_140e87450* owner = args->owner;
    if (args->first) {
        void* r = ResolveOverrideWithFallbacks(args->first, owner->key, args->second);
        if (r) {
            if (!owner->slot && owner->source && FUN_141ca7d20(owner->source)) {
                uint32_t n = FUN_1402fb1a0(r, args);
                if (n) {
                    Ref_140e87450 tmp;
                    Target_140e87450* t = (Target_140e87450*)r;
                    void* p = t->provider.Get();
                    if (FUN_141c8e250(p, &tmp) && tmp.ptr) {
                        void* obj = 0;
                        void* mem = AllocateDefaultAlignedBytes(0x20);
                        if (mem)
                            obj = FUN_1401ca9c0(mem, tmp.ptr, n);
                        FUN_140e8c2a0(&owner->slot, obj);
                    }
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140e87450
