// src/f4staging/f4blk_1411b0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <intrin.h>
#include <math.h>

// @f4 0x1411badf0
namespace f4m_1411badf0 {
// src: PC_PDB_2019 0x1411badf0
// CombatBehaviorContextCover::CalcCoverAdvanceChance
// Unit: Game/AI/Combat/CombatBehaviorUseCover.cpp (CombatBehaviorUseCover.obj)
//
// How likely the actor in cover is to advance on its target.  Without a cover location there is no
// chance at all.  Otherwise the formula's base chance for the attacker is scaled by how far the
// target's last suspected location is: past the detection range the advance is certain, inside it
// the distance is mapped through the optimal range settings.  A threatened or invalid attack
// location (or an attack from cover that has already failed) moves the chance towards certainty.

// The reference counted object behind a pointer handle: the low bits of the count are the count,
// the rest belongs to the handle manager.
class BSHandleRefObject : public NiRefObject
{
public:
    __forceinline unsigned int DecRefCount()
    {
        const unsigned int uiCount = static_cast<unsigned int>(
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));

        if ((uiCount & 0x3ff) == 0)
            DeleteThis();

        return uiCount;
    }
};

// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() { }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 NiPoint3  (gamebryo/corelibs/nimain/nipoint3.h)
class NiPoint3
{
public:
    NiPoint3() { }

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
class AITimer
{
public:
    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 AITimeStamp  (game/ai/aitimer.h)
class AITimeStamp
{
public:
    float fTimeStamp;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk030;
};

class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 BSUntypedPointerHandle<21,5>  (bscore/bspointerhandlemanager.h)
template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() { }
    BSPointerHandle(const BSPointerHandle& arHandle) : H(arHandle) { }
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        H::operator=(arHandle);
        return *this;
    }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
};

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle DAT_1438cce04;

// src: PC_PDB_2019 CombatState  (game/ai/combat/combatstate.h)
class CombatState
{
public:
    bool GetTargetLastSuspectedLocation(NiPoint3& arLocation) const;   // 0x14108d640
};

class CombatController;
class CombatInventoryItem;
class CombatInventoryItemDataMap;
class EquipSlotData;
class CombatEquipment;
class CombatEquippedItem;

// src: PC_PDB_2019 CombatInventory  (game/ai/combat/combatinventory.h)
class CombatInventory
{
public:
    CombatController* pCombatController;         // +0x000
    uint64_t InventoryArray[21];                 // +0x008
    uint64_t PrimaryItemArray[3];                // +0x0b0
    uint64_t SecondaryItemArray[3];              // +0x0c8
    uint64_t pEquipSlotArray;                    // +0x0e0
    uint64_t ItemDataMap[6];                     // +0x0e8
    uint64_t DefaultEquipmentArray[3];           // +0x118
    uint64_t DesiredEquipment[6];                // +0x130
    uint64_t CurrentEquipment[6];                // +0x160
    uint64_t EquippedItemArray[3];               // +0x190
    AITimer UpdateTimer;                         // +0x1a8
    float fMaxRange;                             // +0x1b0
    float fOptimalMinRange;                      // +0x1b4
    float fOptimalMaxRange;                      // +0x1b8
    float fActorExtents;                         // +0x1bc
    float fActorCollisionExtents;                // +0x1c0
    float fEffectiveDistanceMin;                 // +0x1c4
    float fEffectiveDistanceMax;                 // +0x1c8
    float fMaximumOffensiveRange;                // +0x1cc
    float fMaximumOptimalOffensiveRange;         // +0x1d0
    float fMinimumRange;                         // +0x1d4
    float fOptimalRangeMult;                     // +0x1d8
    float fDetectionRange;                       // +0x1dc
};

class CombatBehaviorController;
class TESCombatStyle;

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    uint64_t EventSource[8];                         // +0x000
    uint64_t pCombatGroup;                           // +0x040
    CombatState* pCombatState;                       // +0x048
    CombatInventory* pCombatInventory;               // +0x050
    uint64_t pCombatBlackboard;                      // +0x058
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int eCurrentStance;                     // +0x074
    unsigned int eDesiredStance;                     // +0x078
    unsigned int unk07c;
    TESCombatStyle* pCurrentCombatStyle;             // +0x080
    AITimer UpdateTimer;                             // +0x088
    float fLowMovementDelta;                         // +0x090
    unsigned int unk094;
    uint64_t AimControllerArray[3];                  // +0x098
    uint64_t pActiveAimController;                   // +0x0b0
    uint64_t pCurrentAimController;                  // +0x0b8
    uint64_t ViewControllerArray[3];                 // +0x0c0
    uint64_t pActiveViewController;                  // +0x0d8
    uint64_t CombatAreaArray[3];                     // +0x0e0
    uint64_t pActiveCombatArea;                      // +0x0f8
    uint64_t TargetSelectorArray[3];                 // +0x100
    uint64_t spDefaultTargetSelector;                // +0x118
    uint64_t pActiveTargetSelector;                  // +0x120
    uint64_t CombatObjectArray[3];                   // +0x128
    uint64_t BehaviorTreeMap[6];                     // +0x140
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188
};

// src: PC_PDB_2019 CombatBehaviorStack  (game/ai/combat/combatbehaviorstack.h)
class CombatBehaviorStack
{
public:
    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

// src: PC_PDB_2019 BSTTuple<T1,T2>  (bscore/bsttuple.h)
template <class T1, class T2>
class BSTTuple
{
public:
    T1 First;
    T2 Second;
};

// The small array's block: its own storage while the capacity fits, a heap block after that.
template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad;
    union
    {
        T* pHeap;
        char aLocal[N * sizeof(T)];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>
{
public:
    unsigned int uiSize;
};

class CombatBehaviorTreeNode;

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) { }

    T Flags;
};

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };

    static CombatBehaviorThread* GetCurrentThread();

    CombatBehaviorStack Stack;                                                      // +0x000
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
        StackFrameArray;                                                            // +0x010
    unsigned int uiStackPosition;                                                   // +0x120
    unsigned int unk124;
    ObjectPtr ContextPtr;                                                           // +0x128
    const CombatBehaviorTreeNode* pCurrentNode;                                     // +0x138
    const CombatBehaviorTreeNode* pPreviousNode;                                    // +0x140
    int eStatus;                                                                    // +0x148
    int eState;                                                                     // +0x14c
    CombatFlagsT<int> Flags;                                                        // +0x150
    unsigned int uiThreadID;                                                        // +0x154
    CombatBehaviorController* pController;                                          // +0x158
    CombatBehaviorThread* pParentThread;                                            // +0x160
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                       // +0x168
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return DAT_146a8c8f0;
}

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    uint64_t ResourceMap[6];                     // +0x000
    uint64_t ThreadArray[3];                     // +0x030
    uint64_t CurrentThreadStack[3];              // +0x048
    CombatBehaviorThread* pDefaultThread;        // +0x060
    CombatController* pCombatController;         // +0x068
    unsigned int uiNextThreadID;                 // +0x070
};

// An actor named by the combat controller: its cached pointer, and the handle to resolve when
// there is none.
struct CombatActorRef
{
    Actor* pActor;
    ActorHandle hActor;
};

// An actor held for the length of a behaviour step: the smart pointer that keeps a resolved actor
// alive, and the pointer to use (the resolved one, or the controller's cached one).
struct CombatActorPtr
{
    NiPointer<Actor> spActor;
    Actor* pActor;
};

class CombatBehaviorAccessors
{
public:
    static CombatController* GetCombatController()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    }
    static CombatState* GetCombatState() { return GetCombatController()->pCombatState; }
    static CombatInventory* GetCombatInventory() { return GetCombatController()->pCombatInventory; }

    // src: PC_PDB_2019 0x1410ecfd0
    static ActorHandle GetAttackerHandle() { return GetCombatController()->hAttacker; }
    static Actor* GetCachedAttacker()
    {
        return GetCombatController()->spCachedAttacker.m_pObject;
    }
};

class CombatUtilities
{
public:
    // src: PC_PDB_2019 0x1410b6b10
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arLocation);
};

class CombatAIFormulas
{
public:
    // src: PC_PDB_2019 0x14123ba50 (maps a value from one range onto another, clamped)
    static float Interpolate(float afValue, float afFromMin, float afFromMax, float afToMin,
                             float afToMax);
    // src: PC_PDB_2019 0x14123bb50 (moves a value towards another by a fraction)
    static float Approach(float afFrom, float afTo, float afFraction);
};

// CombatAIFormulas::CalcCoverAdvanceChance: the attacker's own base chance to advance on cover.
// The shared symbol map has no name for this address, so it keeps its placeholder.
float FUN_14123cf50(Actor* apActor);

// How the distance to the target's last suspected location maps onto the advance chance, and the
// bonuses for an attack location the actor cannot use.
extern SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeMultMin;
extern SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeMultMax;
extern SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeChanceMin;
extern SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeChanceMax;
extern SettingT<GameSettingCollection> fCombatCoverAdvanceInvalidAttackFailedBonus;
extern SettingT<GameSettingCollection> fCombatCoverAdvanceThreatenedBonus;

class CombatCoverLocation;
class CombatSuppressiveFireBehavior;

// src: PC_PDB_2019 CombatBehaviorContextCover  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorContextCover
{
public:
    float CalcCoverAdvanceChance() const;

    NiPointer<CombatCoverLocation> spCoverLocation;                     // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior; // +0x08
    AITimer UpdateTimer;                                                // +0x10
    AITimeStamp fEnteredCoverTimeStamp;                                 // +0x18
    AITimeStamp fAttackedFromCoverTimeStamp;                            // +0x1c
    unsigned char ucAttackFromCoverFailedCount;                         // +0x20
    bool bAttackLocationThreatened;                                     // +0x21
    bool bAttackLocationInvalid;                                        // +0x22
};

// src: PC_PDB_2019 0x1411badf0
float CombatBehaviorContextCover::CalcCoverAdvanceChance() const
{
    float fChance = 0.0f;

    if (spCoverLocation.m_pObject)
    {
        CombatActorPtr spattacker;
        Actor* pattacker;
        Actor* pHeldAttacker;
        {
            const ActorHandle hController = CombatBehaviorAccessors::GetAttackerHandle();
            CombatActorRef kAttacker;
            kAttacker.pActor = CombatBehaviorAccessors::GetCachedAttacker();
            kAttacker.hActor = kAttacker.pActor ? DAT_1438cce04 : hController;
            pHeldAttacker = 0;
            spattacker.spActor.m_pObject = 0;
            pattacker = kAttacker.pActor;
            if (kAttacker.hActor.iBits)
            {
                BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                    kAttacker.hActor, spattacker.spActor);
                pHeldAttacker = spattacker.spActor.m_pObject;
                pattacker = pHeldAttacker;
                spattacker.pActor = pattacker;
            }
            else
            {
                spattacker.pActor = pattacker;
            }
        }

        if ((reinterpret_cast<uintptr_t>(this) & 1) != 0)
            fChance = FUN_14123cf50(pattacker);
        else
            fChance = FUN_14123cf50(pattacker);

        if (fChance > 0.0f)
        {
            NiPoint3 targetLocation;
            if (CombatBehaviorAccessors::GetCombatState()->GetTargetLastSuspectedLocation(
                    targetLocation))
            {
                const CombatInventory* const pInventory =
                    CombatBehaviorAccessors::GetCombatInventory();
                const float fDistanceSquared =
                    CombatUtilities::CalculateDistanceSquared(pattacker, targetLocation);
                const float fDetectionRange = pInventory->fDetectionRange;

                if (fDistanceSquared > fDetectionRange * fDetectionRange)
                {
                    fChance = 1.0f;
                }
                else
                {
                    const float fOptimalRange = pInventory->fOptimalMinRange;
                    const float fDistance = sqrtf(fDistanceSquared);
                    fChance *= CombatAIFormulas::Interpolate(
                        fDistance
                            / (fOptimalRange < fDetectionRange ? fOptimalRange : fDetectionRange),
                        fCombatCoverAdvanceOptimalRangeMultMin.uValue.f,
                        fCombatCoverAdvanceOptimalRangeMultMax.uValue.f,
                        fCombatCoverAdvanceOptimalRangeChanceMin.uValue.f,
                        fCombatCoverAdvanceOptimalRangeChanceMax.uValue.f);
                }
            }

            if (bAttackLocationInvalid || ucAttackFromCoverFailedCount > 0)
                fChance = CombatAIFormulas::Approach(
                    fChance, 1.0f, fCombatCoverAdvanceInvalidAttackFailedBonus.uValue.f);
            else if (bAttackLocationThreatened)
                fChance = CombatAIFormulas::Approach(
                    fChance, 1.0f, fCombatCoverAdvanceThreatenedBonus.uValue.f);
        }

        if (pHeldAttacker)
            pHeldAttacker->DecRefCount();
    }

    return fChance;
}
}   // namespace f4m_1411badf0
