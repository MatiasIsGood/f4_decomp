// src/f4staging/f4blk_140530000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140536500
namespace f4m_140536500 {
// src: PC_PDB_2019 0x140536500
// A console command's per-stack lambda (Shared/TESForms/Gameplay/TESScriptFunctions_Console.cpp): adds each
// inventory stack of the source to the target reference and, when the stack was equipped and there is an actor,
// equips the item on the actor under the next stack id. Its real name is a compiler-generated lambda name.

extern unsigned int DAT_1438cce00;      // MemoryManager::uiinitFence
extern MemoryManager DAT_1438cc980;     // MemoryManager singleton storage (cbuffer)
void FUN_141b0f450(MemoryManager* apBuffer, unsigned int* apFence);   // MemoryManager::UpdateInitState

// src: PC_PDB_2019 (ExtraDataList; BSIntrusiveRefCounted count at +00)
class ExtraDataList {
public:
    ~ExtraDataList();

    static void operator delete(void* apMemory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(apMemory, false);
    }

    volatile long uiRefCount;   // 00
};

// src: PC_PDB_2019 (the reference policy of BSTSmartPointer)
struct BSTSmartPointerIntrusiveRefCount {
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->uiRefCount);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pOther = arOther.pObject;
        if (pObject != pOther) {
            if (pOther)
                _InterlockedIncrement(&pOther->uiRefCount);
            T* pOld = pObject;
            pObject = pOther;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }

    T* pObject;
};

class TESForm;
class TESBoundObject;
class Actor;
class BGSEquipSlot;
struct INSTANCE_FILTER;

// src: PC_PDB_2019 (TBO_InstanceData; BSIntrusiveRefCounted count at +08)
class TBO_InstanceData {
public:
    // slot 0: the scalar deleting destructor
    virtual void* DeleteThis(unsigned int auiFlags);

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (BGSObjectInstance)
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0)
            pData->DeleteThis(1);
    }

    TESForm* pObject;                   // 00
    TBO_InstanceData* pInstanceData;    // 08
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR {
public:
    void AddInventoryItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList> aspExtra, unsigned int auiCount,
                          TESObjectREFR* apOldContainer, const INSTANCE_FILTER* apFilter, const TESObjectREFR* apNewContainer);
};

// src: PC_PDB_2019 (ActorEquipManager)
class ActorEquipManager {
public:
    bool EquipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiStackID, unsigned int auiNumber,
                     const BGSEquipSlot* apSlot, bool abQueueEquip, bool abForceEquip, bool abPlaySounds,
                     bool abApplyNow, bool abLocked);
};

extern ActorEquipManager* DAT_1459d75c8;    // ActorEquipManager::pinstanceS

// src: modding community (BGSInventoryItem::Stack)
class BGSInventoryItemStack {
public:
    virtual ~BGSInventoryItemStack();

    volatile long uiRefCount;                   // 08
    BGSInventoryItemStack* pNextStack;          // 10
    BSTSmartPointer<ExtraDataList> spExtra;     // 18
    unsigned int uiCount;                       // 20
    unsigned short usFlags;                     // 24
};

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// The lambda's captures, all by reference.
struct AddStackToRefLambda140536500 {
    TESObjectREFR*& rpTarget;       // 00
    TESBoundObject*& rpObject;      // 08
    Actor*& rpActor;                // 10
    unsigned int& ruiStackID;       // 18

    BSContainer::ForEachResult FUN_140536500(BGSInventoryItemStack& arStack) const
    {
        BSTSmartPointer<ExtraDataList> spExtra;
        spExtra = arStack.spExtra;
        unsigned int uiCount = arStack.uiCount;
        rpTarget->AddInventoryItem(rpObject, spExtra, uiCount, 0, 0, 0);
        if ((arStack.usFlags & 7) && rpActor) {
            BGSObjectInstance kInstance((TESForm*)rpObject, 0);
            DAT_1459d75c8->EquipObject(rpActor, kInstance, ruiStackID, 1, 0, false, false, true, false, false);
        }
        ++ruiStackID;
        return BSContainer::kContinue;
    }
};

// Takes the call operator's address so the inline body is emitted.
BSContainer::ForEachResult (AddStackToRefLambda140536500::*pAddStackToRefCall)(BGSInventoryItemStack&) const = &AddStackToRefLambda140536500::FUN_140536500;
}   // namespace f4m_140536500
