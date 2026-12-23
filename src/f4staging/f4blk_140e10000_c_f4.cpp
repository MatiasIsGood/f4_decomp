// src/f4staging/f4blk_140e10000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140e1c0b0
namespace f4m_140e1c0b0 {
class Actor;
class BGSEquipSlot;
class TESBoundObject;
class TBO_InstanceData;

class BGSObjectInstance {
public:
    TESBoundObject* object;
    TBO_InstanceData* instanceData;
    BGSObjectInstance(const BGSObjectInstance&);
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT(const BGSObjectInstance& arInstance) : BGSObjectInstance(arInstance) {}
};

class Actor {
public:
    bool ShouldQueueEquipObject(TESBoundObject* apObject) const;
};

struct ObjectEquipParams {
    unsigned uiStackID;
    unsigned uiNumber;
    const BGSEquipSlot* pEquipSlot;
    const BGSEquipSlot* pSlotBeingReplaced;
    bool bQueueEquip;
    bool bForceEquip;
    bool bPlayEquipSounds;
    bool bApplyNow;
    bool bLocked;
    bool bExtraWasDeleted;

};

namespace ActorEquipManagerEvent {
struct Event {
    unsigned short changeType;
    const BGSObjectInstance* pItem;
    Actor* pActor;
    unsigned uiStackID;
};
}

template <class T>
class BSTEventSource {
public:
    void Notify(const T& arEvent);
    char pad[0x58];
};

template <class T, class S>
class BSTSingletonSDM {
public:
    char pad[8];
};
struct BSTSingletonSDMOpStaticBuffer;

extern BSSpinLock DAT_145ac72c8;
extern __declspec(thread) const BGSEquipSlot* DAT_146a8c8c8;

class ActorEquipManager : public BSTSingletonSDM<ActorEquipManager, BSTSingletonSDMOpStaticBuffer>,
                          public BSTEventSource<ActorEquipManagerEvent::Event> {
public:
    bool UnequipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned auiNumber, const BGSEquipSlot* apSlot,
                       unsigned auiStackID, bool abQueueEquip, bool abForceEquip, bool abPlaySounds, bool abApplyNow,
                       const BGSEquipSlot* apSlotBeingReplaced);
protected:
    const BGSEquipSlot* GetDesiredUnequipSlot(Actor* apEquipper, const BGSObjectInstance& arItem);
    template <class T, class P>
    void Unequip(Actor* apEquipper, T apEquipItem, P& arParams);
};

// src: PC_PDB_2019 0x140e1c0b0
bool ActorEquipManager::UnequipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned auiNumber,
                                      const BGSEquipSlot* apSlot, unsigned auiStackID, bool abQueueEquip,
                                      bool abForceEquip, bool abPlaySounds, bool abApplyNow,
                                      const BGSEquipSlot* apSlotBeingReplaced)
{
    bool bResult = false;
    if (apActor && arObject.object) {
        BSAutoLock<BSSpinLock> lock(DAT_145ac72c8);
        if (!apSlot)
            apSlot = GetDesiredUnequipSlot(apActor, arObject);
        bool bQueue = abQueueEquip && apActor->ShouldQueueEquipObject(arObject.object);
        ObjectEquipParams params = {auiStackID, auiNumber, apSlot, 0, bQueue, abForceEquip, abPlaySounds, abApplyNow, false, false};
        const BGSEquipSlot* pOldSlot = DAT_146a8c8c8;
        if (apSlotBeingReplaced)
            DAT_146a8c8c8 = apSlotBeingReplaced;
        Unequip(apActor, BGSObjectInstanceT<TESBoundObject>(arObject), params);
        ActorEquipManagerEvent::Event event;
        event.changeType = 1;
        event.pItem = &arObject;
        event.pActor = apActor;
        event.uiStackID = 0;
        Notify(event);
        DAT_146a8c8c8 = pOldSlot;
        bResult = params.bExtraWasDeleted;
    }
    return bResult;

}
}   // namespace f4m_140e1c0b0

// @f4 0x140e1c270
namespace f4m_140e1c270 {
class Actor;
class BGSEquipSlot;

class SpellItem : public TESForm
{
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    long iRefCount;   // BSIntrusiveRefCounted
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData = 0);
    ~BGSObjectInstance() {
        TBO_InstanceData* pData = spInstanceData;
        if (pData && _InterlockedDecrement(&pData->iRefCount) == 0) {
            delete pData;
        }
    }

    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

struct MagicEquipParams {
    MagicEquipParams(const BGSEquipSlot* apSlot) : pEquipSlot(apSlot), bQueueEquip(false), bPlayEquipSounds(false) {}

    const BGSEquipSlot* pEquipSlot;
    bool bQueueEquip;
    bool bPlayEquipSounds;
};

class ActorEquipManager {
public:
    void UnequipSpell(Actor* apActor, SpellItem* apSpell, const BGSEquipSlot* apSlot);

protected:
    const BGSEquipSlot* GetDesiredUnequipSlot(Actor* apActor, const BGSObjectInstance& arObject);
    template <class T, class P>
    void Unequip(Actor* apActor, T aItem, P& arParams);
};

// src: PC_PDB_2019 0x140e1c270
void ActorEquipManager::UnequipSpell(Actor* apActor, SpellItem* apSpell, const BGSEquipSlot* apSlot)
{
    if (apActor && apSpell) {
        const BGSEquipSlot* pSlot =
            apSlot ? apSlot : GetDesiredUnequipSlot(apActor, apSpell);
        MagicEquipParams kParams(pSlot);
        Unequip<SpellItem*, MagicEquipParams>(apActor, apSpell, kParams);
    }
}
}   // namespace f4m_140e1c270

// @f4 0x140e1c690
namespace f4m_140e1c690 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

enum ENUM_FORM_ID
{
};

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

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    struct Stack;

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

// src: PC_PDB_2019 (TESObjectREFR::inventoryList at 0xf8)
class Actor
{
public:
    char cTESObjectREFR[0xf8];
    BGSInventoryList* inventoryList;
};

bool HasIndexedStackActivity(const void* apItem, unsigned int auiIndex);

struct UnequipFormTypeFunctor
{
    UnequipFormTypeFunctor(Actor& arActor, ENUM_FORM_ID aeFormType, bool abMultiple)
        : rActor(arActor), eFormType(aeFormType), bMultiple(abMultiple)
    {
    }
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

    Actor& rActor;
    ENUM_FORM_ID eFormType;
    bool bMultiple;
};

class ActorEquipManager
{
public:
    void UnequipFormType(Actor& arActor, ENUM_FORM_ID aeFormType, bool abMultiple);
};

// Unequips the items of one form type (all of them, or the first).
// src: PC_PDB_2019 0x140e1c690
void ActorEquipManager::UnequipFormType(Actor& arActor, ENUM_FORM_ID aeFormType, bool abMultiple)
{
    UnequipFormTypeFunctor kFunctor(arActor, aeFormType, abMultiple);
    BGSInventoryList* pList = arActor.inventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(pList->rwLock);
        for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
        {
            const BGSInventoryItem* pItem = &*it;
            if (HasIndexedStackActivity(pItem, 0) && kFunctor(*pItem) != BSContainer::Continue)
                break;
        }
    }
}
}   // namespace f4m_140e1c690

// @f4 0x140e1c750
namespace f4m_140e1c750 {
class Actor;
class BGSEquipSlot;
struct BGSInventoryInterface;
class ActorEquipManager;
class InventoryInterface { public: class Handle { public: unsigned id; }; };
class TESForm { public: char formHeader[0x1a]; unsigned char formType; };
class TESBoundObject : public TESForm {};
struct RefCounted {
    virtual ~RefCounted();
    mutable long refs;
    void release() const { if (!_InterlockedDecrement(&refs)) delete this; }
};
class TBO_InstanceData : public RefCounted {};
class BGSObjectInstance { public:
    TESBoundObject* object;
    TBO_InstanceData* instanceData;
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    ~BGSObjectInstance() { TBO_InstanceData* data = instanceData; if (data && !_InterlockedDecrement(&data->refs)) delete data; }
};
struct EquippedItemData {
    BGSObjectInstance item;
    unsigned count;
    unsigned slots[1];
    bool equipped, locked;
    EquippedItemData() : item(0,0), count(0), equipped(false), locked(false) { slots[0] = 0; }
};
class BGSInventoryItem { public:
    class Stack : public RefCounted { public:
        Stack* nextStack;
    };
    TESBoundObject* object;
    Stack* stackData;
    template<class Visitor> void ForEachStack(const Visitor& visit) const {
        bool keepGoing = true;
        for (Stack* current = stackData; keepGoing && current; current = current->nextStack)
            keepGoing = visit(*current);
    }
    const Stack* GetStackAt(unsigned) const;
};
extern BGSInventoryInterface* DAT_1458d4980;
struct BGSInventoryInterface {
    const BGSInventoryItem* RequestInventoryItem(const unsigned&) const;
    bool ForceMergeStacks(const unsigned&);
    void FUN_1401a3b70(const unsigned&, unsigned, EquippedItemData&);
};
class BGSEquipSlot {
public:
    unsigned GetSlotCount() const;
    const BGSEquipSlot* GetBaseSlot(unsigned) const;
};
class Actor { public: bool ShouldQueueEquipObject(TESBoundObject*) const; };
extern BGSEquipSlot* FUN_14013f630(TESBoundObject*,const TBO_InstanceData*);
extern void FUN_140ae1e90(const char*,const char*,bool,bool);
extern const char DAT_142d17440[];
extern const char *DAT_14372e648,*DAT_14372e6c0,*DAT_14372e708,*DAT_14372e678,*DAT_14372e660,*DAT_143731918;
struct UnequipSlots {
    ActorEquipManager* manager;
    Actor*& actor;
    EquippedItemData& data;
    unsigned& amount;
    BGSEquipSlot*& slot;
    bool& queue;
};
extern void FUN_140e1fc90(unsigned&, const UnequipSlots&);
extern bool FUN_1401a5900(const BGSInventoryItem::Stack*, const BGSInventoryItem::Stack&);
struct FindStack {
    const BGSInventoryItem::Stack* stack;
    unsigned& newStackID;
    bool operator()(const BGSInventoryItem::Stack& current) const {
        bool same = FUN_1401a5900(&current,*stack);
        if (!same) ++newStackID;
        return !same;
    }
};
class ActorEquipManager {
public:
    int FUN_140e1cd00(Actor&,const InventoryInterface::Handle&,unsigned);
    bool EquipObject(Actor*,const BGSObjectInstance&,unsigned,unsigned,const BGSEquipSlot*,bool,bool,bool,bool,bool);
    bool UnequipObject(Actor*,const BGSObjectInstance&,unsigned,const BGSEquipSlot*,unsigned,bool,bool,bool,bool,const BGSEquipSlot*);
    bool ToggleEquipItem(Actor*,const InventoryInterface::Handle&,unsigned,const BGSEquipSlot*,bool,bool);
};

// src: PC_PDB_2019 0x140e1c750
bool ActorEquipManager::ToggleEquipItem(Actor* apActor, const InventoryInterface::Handle& arhItem, unsigned auiStackID, const BGSEquipSlot* apSlot, bool abAllowUnequip, bool abForceEquip)
{
    bool success = false;
    const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(arhItem.id);
    if (item) {
        const BGSInventoryItem::Stack* stack = item->GetStackAt(auiStackID);
        if (stack) {
            _InterlockedIncrement(&stack->refs);
            if (DAT_1458d4980->ForceMergeStacks(arhItem.id)) {
                unsigned newStackID = 0;
                FindStack find = {stack,newStackID};
                item->ForEachStack(find);
                auiStackID = newStackID;
            }
            stack->release();
        }
    }
    EquippedItemData equippedItemData;
    DAT_1458d4980->FUN_1401a3b70(arhItem.id,auiStackID,equippedItemData);
    if (apActor && equippedItemData.item.object) {
        unsigned iamount = equippedItemData.item.object->formType == 44 ? equippedItemData.count : 1;
        BGSEquipSlot* pitemEquipSlot = FUN_14013f630(equippedItemData.item.object,equippedItemData.item.instanceData);
        unsigned slotCount = pitemEquipSlot ? pitemEquipSlot->GetSlotCount() : 1;
        unsigned equippedCount = 0;
        for (unsigned bits=equippedItemData.slots[0]; bits; bits &= bits-1) ++equippedCount;
        bool shouldQueueEquip = apActor && apActor->ShouldQueueEquipObject(equippedItemData.item.object);
        int result = FUN_140e1cd00(*apActor,arhItem,auiStackID);
        if (!result || (result == 5 && abForceEquip)) {
            success = true;
            if (slotCount > 1 && slotCount == equippedCount) {
                if (abAllowUnequip) {
                    if (!apSlot) {
                        UnequipSlots each = {this, apActor, equippedItemData, iamount, pitemEquipSlot, shouldQueueEquip};
                        FUN_140e1fc90(equippedItemData.slots[0],each);
                    } else UnequipObject(apActor,equippedItemData.item,iamount,apSlot,~0u,shouldQueueEquip,false,true,false,0);
                } else success = false;
            } else if (equippedCount) {
                unsigned firstSlot = ~0u;
                for (unsigned i=0; i<3 && firstSlot>3; ++i)
                    firstSlot = (equippedItemData.slots[0] & (1u << (i))) ? i : ~0u;
                const BGSEquipSlot* oldSlot = pitemEquipSlot ? pitemEquipSlot->GetBaseSlot(firstSlot) : 0;
                bool changeSlot = apSlot && apSlot != oldSlot && slotCount>1;
                if (equippedItemData.count>equippedCount && changeSlot)
                    EquipObject(apActor,equippedItemData.item,auiStackID,iamount,apSlot,shouldQueueEquip,abForceEquip,true,false,abForceEquip);
                else if (abAllowUnequip) {
                    UnequipObject(apActor,equippedItemData.item,iamount,oldSlot,~0u,shouldQueueEquip,abForceEquip,true,false,0);
                    if (changeSlot)
                        EquipObject(apActor,equippedItemData.item,auiStackID,iamount,apSlot,shouldQueueEquip,abForceEquip,true,false,abForceEquip);
                } else success = false;
            } else EquipObject(apActor,equippedItemData.item,auiStackID,iamount,apSlot,shouldQueueEquip,abForceEquip,true,false,abForceEquip);
        } else {
            success = false;
            switch (result) {
            case 2: FUN_140ae1e90(DAT_143731918,DAT_142d17440,true,true); break;
            case 3: FUN_140ae1e90(DAT_14372e660,DAT_142d17440,true,true); break;
            case 4: FUN_140ae1e90(DAT_14372e678,DAT_142d17440,true,true); break;
            case 6: FUN_140ae1e90(DAT_14372e708,DAT_142d17440,true,true); break;
            default: FUN_140ae1e90(equippedCount ? DAT_14372e6c0 : DAT_14372e648,DAT_142d17440,true,true); break;
            }
        }
    }
    return success;
}
}   // namespace f4m_140e1c750
