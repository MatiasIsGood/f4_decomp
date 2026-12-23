// src/f4staging/f4blk_140e20000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "ENUM_FORM_ID.h"
#include <intrin.h>

// @f4 0x140e20840
namespace f4m_140e20840 {
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
};
}

// src: PC_PDB_2019 (TESForm: the form type at 0x1a)
class TESForm
{
public:
    char cTESForm[0x1a];
    unsigned char cFormType;   // 0x1a
};

class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (TBO_InstanceData : BSIntrusiveRefCounted, virtual destructor)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long uiRefCount;   // 0x08
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }

    T* pPtr;
};

// src: PC_PDB_2019 (BGSObjectInstance: an object and its instance data)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance(const BGSObjectInstance& arInstance);

    TESForm* pObject;                                   // 0x00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;   // 0x08
};

// src: PC_PDB_2019 (BGSObjectInstanceT<T>)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(const BGSObjectInstance& arInstance) : BGSObjectInstance(arInstance) {}
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        enum Flag
        {
            FLAG_3 = 3,   // src: reasoned (the flag value this functor passes; its PDB name is not known)
        };
    };

    bool IsAnyStackFlagged(Stack::Flag aeFlag) const;

    TESBoundObject* pObject;   // 0x00
    void* spStackData;         // 0x08
};

class BGSEquipSlot;

// src: PC_PDB_2019 (Actor)
class Actor
{
public:
    bool ShouldQueueEquipObject(TESBoundObject* apObject) const;
};

// src: reasoned layout (the equip request ActorEquipManager::Unequip takes)
struct ObjectEquipParams
{
    unsigned int uiStackID;              // 0x00
    unsigned int uiCount;                // 0x04
    const BGSEquipSlot* pEquipSlot;      // 0x08
    const BGSEquipSlot* pSlotBeingReplaced;   // 0x10
    bool bQueueEquip;                    // 0x18
    bool bForceEquip;                    // 0x19
    bool bPlaySounds;                    // 0x1a
    bool bApplyNow;                      // 0x1b
    bool bLocked;                        // 0x1c
    bool bExtraWasDeleted;               // 0x1d
};

namespace ActorEquipManagerEvent
{
// src: reasoned layout (what ActorEquipManager sends when an object is equipped or unequipped)
struct Event
{
    unsigned short usChangeType;                // 0x00
    const BGSObjectInstance* pObjectInstance;   // 0x08
    Actor* pActor;                              // 0x10
    unsigned int uiStackID;                     // 0x18
};
}

template <class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent);
};

extern BSSpinLock DAT_145ac72c8;   // ActorEquipManager's equip lock
extern __declspec(thread) const BGSEquipSlot* DAT_146a8c8c8;   // the thread's slot being replaced

// src: PC_PDB_2019 (ActorEquipManager)
class ActorEquipManager
{
public:
    // src: PC_PDB_2019 0x140e1c0b0 (out of line in the game, where the functor's unit inlines it; defined in the class here
    // so that only the target is defined out of line)
    bool UnequipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiCount, const BGSEquipSlot* apSlot,
                           unsigned int auiStackID, bool abQueueEquip, bool abForceEquip, bool abPlaySounds, bool abApplyNow,
                           const BGSEquipSlot* apSlotBeingReplaced)
    {
        bool bResult = false;
        if (apActor && arObject.pObject)
        {
            BSAutoLock<BSSpinLock> kLock(DAT_145ac72c8);
            if (!apSlot)
                apSlot = GetDesiredUnequipSlot(apActor, arObject);
            ObjectEquipParams kParams;
            kParams.uiStackID = auiStackID;
            kParams.uiCount = auiCount;
            kParams.pEquipSlot = apSlot;
            kParams.pSlotBeingReplaced = 0;
            kParams.bQueueEquip = abQueueEquip && apActor->ShouldQueueEquipObject(static_cast<TESBoundObject*>(arObject.pObject));
            kParams.bForceEquip = abForceEquip;
            kParams.bPlaySounds = abPlaySounds;
            kParams.bApplyNow = abApplyNow;
            kParams.bLocked = false;
            kParams.bExtraWasDeleted = false;
            const BGSEquipSlot* pPrevious = DAT_146a8c8c8;
            if (apSlotBeingReplaced)
                DAT_146a8c8c8 = apSlotBeingReplaced;
            Unequip(apActor, BGSObjectInstanceT<TESBoundObject>(arObject), kParams);
            ActorEquipManagerEvent::Event kEvent;
            kEvent.usChangeType = 1;
            kEvent.pObjectInstance = &arObject;
            kEvent.pActor = apActor;
            kEvent.uiStackID = 0;
            kEventSource.Notify(kEvent);
            DAT_146a8c8c8 = pPrevious;
            bResult = kParams.bExtraWasDeleted;
        }
        return bResult;
    }

protected:
    const BGSEquipSlot* GetDesiredUnequipSlot(Actor* apActor, const BGSObjectInstance& arObject);
    template <class T, class P>
    void Unequip(Actor* apActor, T aObject, P& arParams);

public:
    char cPad00[8];
    BSTEventSource<ActorEquipManagerEvent::Event> kEventSource;   // 0x08
};

extern ActorEquipManager* DAT_1459d75c8;   // the ActorEquipManager singleton

// src: PC_PDB_2019 (UnequipFormTypeFunctor, 16 bytes)
class UnequipFormTypeFunctor
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

    Actor& rActor;            // 0x00
    ENUM_FORM_ID eFormType;   // 0x08
    bool bMultiple;           // 0x0c
};

// src: PC_PDB_2019 0x140e20840
BSContainer::ForEachResult UnequipFormTypeFunctor::operator()(const BGSInventoryItem& arItem)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    if (arItem.pObject && arItem.pObject->cFormType == eFormType && !arItem.IsAnyStackFlagged(BGSInventoryItem::Stack::FLAG_3))
    {
        {   // Q14: the instance in its own scope (released before the bMultiple test, as in the game)
            BGSObjectInstance kInstance(arItem.pObject, 0);
            DAT_1459d75c8->UnequipObject(&rActor, kInstance, 1, 0, 0xffffffff, false, false, true, false, 0);
        }
        if (!bMultiple)
            eResult = BSContainer::Stop;
    }
    return eResult;
}
}   // namespace f4m_140e20840
