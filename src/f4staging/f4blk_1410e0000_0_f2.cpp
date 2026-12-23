// src/f4staging/f4blk_1410e0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <type_traits>

// @f4 0x1410e0360
namespace f4m_1410e0360 {
// src: PC_PDB_2019 0x1410e0360
// CombatBehaviorContextAvoidThreat::CheckShouldDodge
// Unit: Game/AI/Combat/CombatBehaviorAvoidThreat.cpp (CombatBehaviorAvoidThreat.obj)
//
// Whether the attacker should dodge the threat it is avoiding.  The dodge chance decides first;
// after that the actor must be in the open (or in the one cover type a dodge still works from),
// and the threat must be one a dodge helps against: a projectile or a line of fire it is not
// already pathing around (then dodging or strafing is enough), or a melee threat (then only a
// dodge animation will do).  An actor that is flying, mid melee attack, incapacitated or the
// target of the player's VATS attack does not dodge.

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

class Actor;
class HandleManager;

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

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
};

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle DAT_1438cce04;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 IMovementState  (bspathfinding/imovementstate.h)
class IMovementInterface
{
public:
    virtual ~IMovementInterface();
};

class IMovementState : public IMovementInterface
{
public:
    bool CanStrafe() const;
};

// src: PC_PDB_2019 ActorState  (game/ai/actorstate.h)
class ActorState : public IMovementState
{
public:
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int uiStateFlags;
};

// The flight states an actor can be in: only an actor on the ground, or one perched on something,
// is in a position to dodge.
enum FLY_STATE
{
    FLY_STATE_NONE = 0,
    FLY_STATE_TAKEOFF = 1,
    FLY_STATE_CRUISING = 2,
    FLY_STATE_HOVERING = 3,
    FLY_STATE_LANDING = 4,
    FLY_STATE_PERCHING = 5
};

// src: PC_PDB_2019 Actor  (game/ai/actor.h)
class Actor : public TESObjectREFR
{
public:
    unsigned char GetMobilityCrippled() const;

    std::aligned_storage<0xf8, 8>::type ActorData;              // +0x030
    ActorState State;                                           // +0x128
};

// Actor::IsPathing: whether the actor is already following a path around the threat.
bool FUN_140daf800(const Actor* apActor);
// Actor::IsMidMeleeAttack.
bool FUN_140e00c30(const Actor* apActor);

// src: PC_PDB_2019 VATS  (game/ai/combat/vats.h)
class VATS
{
public:
    std::aligned_storage<0x90, 8>::type VATSData;               // +0x000
    NiPointer<TESObjectREFR> spVATSTarget;                      // +0x090
};

extern VATS* DAT_1458e2a30;

// src: PC_PDB_2019 CombatObjectBase  (game/ai/combat/combatobject.h)
class CombatObjectBase : public NiRefObject
{
public:
    virtual unsigned int GetClassType() const;

    static unsigned int GenerateClassType(const char* apClassName);
};

class CombatObject : public CombatObjectBase
{
public:
    unsigned int uiObjectID;
    unsigned int uiPad00c;
};

// src: PC_PDB_2019 CombatThreat  (game/ai/combat/combatthreatmap.h)
class CombatThreat : public CombatObject
{
public:
    unsigned int iThreatID;                                     // +0x010
};

// The class type each threat kind generates once, and the flag that says it already has.
extern unsigned int DAT_145ad87a8;
extern unsigned int DAT_145ad87ac;
extern unsigned int DAT_145ad87b8;
extern unsigned int DAT_145ad87bc;

// src: PC_PDB_2019 CombatThreatProjectile  (game/ai/combat/combatthreatmap.h)
class CombatThreatProjectile : public CombatThreat
{
public:
    __forceinline static unsigned int GetClassType()
    {
        const unsigned int uiGenerated = DAT_145ad87ac;
        if ((uiGenerated & 1) == 0)
        {
            DAT_145ad87ac = uiGenerated | 1;
            DAT_145ad87a8 = CombatObjectBase::GenerateClassType("CombatThreatProjectile");
        }
        return DAT_145ad87a8;
    }
};

// src: PC_PDB_2019 CombatThreatMelee  (game/ai/combat/combatthreatmap.h)
class CombatThreatMelee : public CombatThreat
{
public:
    __forceinline static unsigned int GetClassType()
    {
        const unsigned int uiGenerated = DAT_145ad87bc;
        if ((uiGenerated & 1) == 0)
        {
            DAT_145ad87bc = uiGenerated | 1;
            DAT_145ad87b8 = CombatObjectBase::GenerateClassType("CombatThreatMelee");
        }
        return DAT_145ad87b8;
    }
};

// CombatThreatLOF::GetClassType: the shared symbol map has no name for this address.
unsigned int FUN_1410ad540();

// The cover an actor is behind, if any: a dodge only works in the open or from the one type that
// leaves the actor room to move.
enum COVER_TYPE
{
    COVER_TYPE_NONE = 0,
    COVER_TYPE_LEFT = 1,
    COVER_TYPE_RIGHT = 2,
    COVER_TYPE_FRONT = 3,
    COVER_TYPE_OPEN = 4
};

namespace CombatCoverActorUtilities
{
    COVER_TYPE GetCoverType(const Actor& arActor);
}

namespace BSRandom
{
    float Float0To1();
}

class CombatAnimation
{
public:
    enum ANIM
    {
        ANIM_DODGE = 31
    };

    static bool CanExecute(Actor* apActor, ANIM aeAnim);
};

class CombatUtilities
{
public:
    static bool IsTargetIncapacitated(Actor* apTarget);
};

// CombatAIFormulas::CalcDodgeChance: the shared symbol map has no name for this address.
float FUN_14123f110(const Actor* apActor);

class CombatState;
class CombatInventory;
class CombatBehaviorController;
class TESCombatStyle;
class AITimer
{
public:
    float fStartTime;
    float fTargetTime;
};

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

    // src: PC_PDB_2019 0x1410ecfd0
    static ActorHandle GetAttackerHandle() { return GetCombatController()->hAttacker; }
    static Actor* GetCachedAttacker()
    {
        return GetCombatController()->spCachedAttacker.m_pObject;
    }
};

class CombatThreat;

// src: PC_PDB_2019 CombatBehaviorContext<T>  (game/ai/combat/combatbehaviorcontext.h)
template <class TContext>
class CombatBehaviorContext
{
};

// src: PC_PDB_2019 CombatBehaviorContextAvoidThreat  (game/ai/combat/combatbehavioravoidthreat.h)
class CombatBehaviorContextAvoidThreat :
    public CombatBehaviorContext<CombatBehaviorContextAvoidThreat>
{
public:
    bool CheckShouldDodge() const;

    NiPointer<CombatThreat> spThreat;                                               // +0x000
};

// src: PC_PDB_2019 0x1410e0360
bool CombatBehaviorContextAvoidThreat::CheckShouldDodge() const
{
    bool bShouldDodge = false;

    CombatActorPtr spattacker;
    Actor* pAcquiredAttacker;
    Actor* pattacker;
    {
        const ActorHandle hController = CombatBehaviorAccessors::GetAttackerHandle();
        CombatActorRef kAttacker;
        kAttacker.pActor = CombatBehaviorAccessors::GetCachedAttacker();
        kAttacker.hActor = kAttacker.pActor ? DAT_1438cce04 : hController;
        pAcquiredAttacker = 0;
        spattacker.spActor.m_pObject = 0;
        pattacker = kAttacker.pActor;
        if (kAttacker.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kAttacker.hActor, spattacker.spActor);
            pAcquiredAttacker = spattacker.spActor.m_pObject;
            pattacker = pAcquiredAttacker;
        }
        spattacker.pActor = pattacker;
    }

    const float fDodgeChance = FUN_14123f110(pattacker);
    if (BSRandom::Float0To1() <= fDodgeChance)
    {
        const COVER_TYPE eCoverType = CombatCoverActorUtilities::GetCoverType(*pattacker);
        if (eCoverType == COVER_TYPE_NONE || eCoverType == COVER_TYPE_OPEN)
        {
            const unsigned int uiThreatType = spThreat->GetClassType();
            const bool bCanDodge =
                CombatAnimation::CanExecute(pattacker, CombatAnimation::ANIM_DODGE) &&
                !pattacker->GetMobilityCrippled();

            bool bAvoidable;
            if (uiThreatType == CombatThreatProjectile::GetClassType() ||
                (eCoverType == COVER_TYPE_NONE && uiThreatType == FUN_1410ad540() &&
                 !FUN_140daf800(pattacker)))
                bAvoidable = bCanDodge || pattacker->State.CanStrafe();
            else
                bAvoidable = uiThreatType == CombatThreatMelee::GetClassType() && bCanDodge;

            if (bAvoidable)
            {
                const unsigned int nFlyState = pattacker->State.nFlyState;
                if (nFlyState == FLY_STATE_NONE || nFlyState == FLY_STATE_PERCHING)
                {
                    if (!FUN_140e00c30(pattacker) &&
                        !CombatUtilities::IsTargetIncapacitated(pattacker))
                    {
                        if (pattacker != DAT_1458e2a30->spVATSTarget.m_pObject)
                            bShouldDodge = true;
                    }
                }
            }
        }
    }

    if (pAcquiredAttacker)
        pAcquiredAttacker->DecRefCount();

    return bShouldDodge;
}
}   // namespace f4m_1410e0360
