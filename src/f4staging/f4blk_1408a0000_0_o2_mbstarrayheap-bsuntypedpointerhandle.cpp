// src/f4staging/f4blk_1408a0000_0_o2_mbstarrayheap-bsuntypedpointerhandle.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "AITimer.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"

// @f4 0x1408a0320
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace f4m_1408a0320 {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class Actor;
class CombatBehaviorController;
class CombatBlackboard;
class CombatController;
class CombatGroup;
class CombatInventory;
class CombatState;
class TESCombatStyle;
class TESObjectREFR;
enum COMBAT_STANCE { COMBAT_STANCE_NONE = 0 };

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern const ActorHandle DAT_1438cce04;

static inline ActorHandle MakeActorHandle(unsigned int auiBits)
{
    ActorHandle hResult;
    hResult.iBits = auiBits;
    return hResult;
}

// src: PC_PDB_2019 (CombatAimController, size 0x40; derives from NiRefObject through empty CombatObject/CombatAimControllerBase bases)
class CombatAimController : public NiRefObject
{
public:
    enum PRIORITY { PRIORITY_NONE = 0 };

    bool QFlag(int aFlag) const { return ((static_cast<unsigned int>(iFlags) >> aFlag) & 1u) != 0; }
    bool IsInitialized() const { return QFlag(0); }
    bool IsEnabled() const { return !QFlag(1); }
    bool IsFinished() const { return QFlag(4); }
    bool IsPaused() const { return QFlag(14); }
    bool IsActive() const
    {
        return IsEnabled() && IsInitialized() && !IsPaused() && !IsFinished();
    }

    ActorHandle GetControllerTarget() const;
    ActorHandle GetAimTarget() const;

    CombatController* pCombatController;   // 0x10
    NiPoint3 AimLocation;                  // 0x18
    ObjectRefHandle hTarget;               // 0x24
    PRIORITY ePriority;                    // 0x28
    PRIORITY eCurrentPriority;             // 0x2C
    unsigned int uiOwnerID;                // 0x30
    int iFlags;                            // 0x34
    AITimer UpdateTimer;                   // 0x38
};

// src: PC_PDB_2019 (CombatEventSource, size 0x40; untouched leading range named by offset)
class CombatEventSource
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    BSSpinLock Lock;                  // 0x30
    unsigned int uiRegisteredEvents;  // 0x38
    unsigned int uiModifiedCount;     // 0x3C
};

// src: PC_PDB_2019 (CombatController; fields up through AimControllerArray at their PDB offsets)
class CombatController : public CombatEventSource
{
public:
    CombatAimController* GetAimControllerAt(unsigned int auiIndex) const
    {
        return static_cast<CombatAimController* const*>(AimControllerArray.QBuffer())[auiIndex];
    }

    // src: PC_PDB_2019 0x1408a0320
    ActorHandle GetAimTarget(unsigned int auiOwnerID) const;

    CombatGroup* pCombatGroup;                                                  // 0x40
    CombatState* pCombatState;                                                  // 0x48
    CombatInventory* pCombatInventory;                                          // 0x50
    CombatBlackboard* pCombatBlackboard;                                        // 0x58
    CombatBehaviorController* pBehaviorController;                              // 0x60
    ActorHandle hAttacker;                                                      // 0x68
    ActorHandle hTarget;                                                        // 0x6C
    ActorHandle hLastTarget;                                                    // 0x70
    COMBAT_STANCE eCurrentStance;                                               // 0x74
    COMBAT_STANCE eDesiredStance;                                               // 0x78
    TESCombatStyle* pCurrentCombatStyle;                                        // 0x80
    AITimer UpdateTimer;                                                        // 0x88
    float fLowMovementDelta;                                                    // 0x90
    BSTArray<CombatAimController*, BSTArrayHeapAllocator> AimControllerArray;   // 0x98
};

inline ActorHandle CombatAimController::GetControllerTarget() const
{
    return pCombatController ? ActorHandle(pCombatController->hTarget) : ActorHandle(DAT_1438cce04);
}

inline ActorHandle CombatAimController::GetAimTarget() const
{
    return hTarget.iBits != 0 ? MakeActorHandle(hTarget.iBits) : GetControllerTarget();
}

// Q14: static inline helper taking const BSTArray& keeps `this` in rbx and array size in edi
static inline unsigned int FindActiveAimController(
    const BSTArray<CombatAimController*, BSTArrayHeapAllocator>& arAimControllers,
    unsigned int auiOwnerID)
{
    unsigned int uiIndex = 0xFFFFFFFFu;
    for (unsigned int uiAimController = 0;
         uiAimController < arAimControllers.size && uiIndex == 0xFFFFFFFFu;
         ++uiAimController)
    {
        CombatAimController* pAimController =
            static_cast<CombatAimController* const*>(arAimControllers.QBuffer())[uiAimController];
        if (pAimController->uiOwnerID == auiOwnerID && pAimController->IsActive())
        {
            uiIndex = uiAimController;
        }
    }
    return uiIndex;
}

// src: PC_PDB_2019 0x1408a0320
ActorHandle CombatController::GetAimTarget(unsigned int auiOwnerID) const
{
    unsigned int uiIndex = FindActiveAimController(AimControllerArray, auiOwnerID);
    return (uiIndex < AimControllerArray.size && GetAimControllerAt(uiIndex)->IsEnabled())
        ? GetAimControllerAt(uiIndex)->GetAimTarget()
        : ActorHandle(DAT_1438cce04);
}
}   // namespace f4m_1408a0320
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
