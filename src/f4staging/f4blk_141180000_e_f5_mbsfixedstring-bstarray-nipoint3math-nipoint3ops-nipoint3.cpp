// src/f4staging/f4blk_141180000_e_f5_mbsfixedstring-bstarray-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "AITimer.h"
#include "Setting.h"
#include "TESObjectREFR.h"
#include "MagicTarget.h"

// @f4 0x14118e490
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14118e490 {
// src: PC_PDB_2019 0x14118e490
// CombatBehaviorAdjustRange::Enter
// Unit: Game/AI/Combat/CombatBehaviorRangedMovement.cpp (CombatBehaviorRangedMovement.obj)
//
// Entering the "adjust range" step: once the context's timer has run out, and the attacker is free to
// move and facing its target, the step measures how far the attacker stands from the optimal range
// band, picks whether to close in or back off (possibly turned a little to the side), and tries a
// shuffle animation or a straight path to a point along that line, both ways round. With no path the
// step fails.
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

class Actor;

class HandleManager;

template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Q14: the handle manager's lookup, defined in this unit as in the game's header
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// The empty handle (BSUntypedPointerHandle<21,5>::hNull).
extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;

// Q14: the actor handle with a copy constructor (the PDB declares one), so a handle passed by value is a temporary in memory
template <>
class BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > : public BSUntypedPointerHandle<21, 5>
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) { iBits = arHandle.iBits; }
    BSPointerHandle(const BSUntypedPointerHandle<21, 5>& arHandle) { iBits = arHandle.iBits; }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;


// src: PC_PDB_2019 IMovementState  (bspathfinding/imovementstate.h). Declared here with its non-virtual CanStrafe
// (0x1424cba60), which the shared header does not carry.
struct IMovementState
{
    virtual ~IMovementState();
    bool CanStrafe() const;
};

class ActorState : public IMovementState
{
};

// The actor as far as this step reads it: the reference, the magic target and the actor state at 0x128.
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// An actor known by its cached pointer or, when there is none, by its handle.
template <class T>
class CombatHandlePtrProxy
{
public:
    // Q14: the handle taken by value
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject)
    {
    }
    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

// Q14: an actor held for the length of the step (the resolved smart pointer and the pointer to use).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// Actor::IsMovementAnimationDriven, Actor::IsPointInAimCone, Actor::GetRadius, Actor::IsStartingAction and
// Actor::GetMobilityCrippled (not declared by the shared headers).
bool FUN_140d89f00(Actor* apActor);
bool FUN_140dab700(Actor* apActor, const NiPoint3& arPoint, float afAngle);
float FUN_140d864d0(Actor* apActor);
bool FUN_140e00d90(Actor* apActor);
unsigned char FUN_140df76c0(Actor* apActor);


// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT() : Flags(0) {}
    CombatFlagsT(T aFlags) : Flags(aFlags) {}

    T Flags;
};

class CombatRange
{
public:
    CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) {}
    // Q14: inline accessor, as in CombatBehaviorAcquireOptimalRange::Enter of the same file (0x14118db80): read
    // through it, the maximum is taken before the other arguments, which is the order the game loads them in.
    float QMaxRange() const { return fMaxRange; }
    float fMinRange;
    float fMaxRange;
};

class CombatState
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
    bool bUnk21;
    uint8_t unk22;
    uint8_t unk23;
    uint16_t unk24;
    uint8_t unk26;
    bool bUnk27;
};

class CombatObject : public NiRefObject
{
};

class BSPathingLocation;

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
public:
    enum SPEED
    {
        SPEED_NONE = 0,
        SPEED_WALK = 1,
        SPEED_JOG = 2
    };

    enum DIRECTION
    {
        DIRECTION_NONE = 0,
        DIRECTION_BACK = 1
    };

    virtual unsigned int GetClassType() const;
    virtual void SaveGame(void*) const;
    virtual void LoadGame(void*);
    virtual void Update();
    virtual void Queue();
    virtual void Start();

    static float CalculateSpeed(Actor* apActor, SPEED aeSpeed, DIRECTION aeDirection);
};

// NiPointer<CombatPath>::operator=(CombatPath*), the game's out-of-line copy.
NiPointer<CombatPath>& FUN_140863fb0(NiPointer<CombatPath>* apThis, CombatPath* apPath);

class CombatPathUtilities
{
public:
    static CombatPath* CreateStraightPath(Actor* apActor, const NiPoint3& arLocation,
                                          float afRadius, CombatFlagsT<__int64> aFlags);
    static CombatPath* CreateAnimatedPath(Actor* apActor, const NiPoint3& arLocation,
                                          CombatFlagsT<__int64> aFlags);
};

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(pCachedAttacker, hAttacker); }
    CombatHandlePtrProxy<Actor> GetTarget() const { return CombatHandlePtrProxy<Actor>(pCachedTarget, hTarget); }

    bool CheckAim(const NiPoint3& arLocation) const;
    bool CheckLocation(const NiPoint3& arLocation, float afTime, CombatFlagsT<int> aFlags) const;
    bool CheckStraightPath(NiPoint3& arLocation, float afSpeed, float afRadius,
                           CombatFlagsT<int> aFlags) const;
    bool ChooseBestMovementDirection(const NiPoint3& arFirst, const NiPoint3& arSecond,
                                     float afScale) const;

    uint64_t EventSource[8];                         // +0x000
    uint64_t pCombatGroup;                           // +0x040
    CombatState* pCombatState;                       // +0x048
    uint64_t pCombatInventory;                       // +0x050
    uint64_t pCombatBlackboard;                      // +0x058
    uint64_t pBehaviorController;                    // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int eCurrentStance;                     // +0x074
    unsigned int eDesiredStance;                     // +0x078
    unsigned int unk07c;
    uint64_t pCurrentCombatStyle;                    // +0x080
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
    Actor* pCachedAttacker;                         // +0x178
    Actor* pCachedTarget;                            // +0x180
};

// CombatController::SetStance-like request taken when the attacker steps out of cover range.
void FUN_14089ed40(CombatController* apController, int aiStance);

class CombatAIFormulas
{
public:
    static void CalcOptimalRanges(Actor* apActor, const NiPoint3& arLocation, CombatRange& arRange);
    static float Interpolate(float afX, float afX1, float afX2, float afX3, float afY1, float afY2, float afY3);
};

class BSUtilities
{
public:
    static void RotateVector(NiPoint3& arVector, float afAngle, unsigned int auiAxis);
};

namespace BSRandom
{
    unsigned int UnsignedInt();
    float Float(float afMin, float afMax);
    float Float0To1();
}

// src: PC_PDB_2019 ActionInput  (shared/misc/bgsactiondata.h)
class ActionInput
{
public:
    virtual ~ActionInput() throw();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: PC_PDB_2019 BGSActionData  (shared/misc/bgsactiondata.h)
class BGSActionData : public ActionInput
{
public:
    virtual ~BGSActionData() throw() {}

    BSFixedString strAnimEvent;                      // +0x028
    BSFixedString strTargetAnimEvent;                // +0x030
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

namespace AnimationSystemUtils
{
    class UtilsClipData
    {
    public:
        ~UtilsClipData() throw();

        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
    };
}

// Q14: the scrap array's destructor, as the engine's BSTArray template writes it
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSScrapArray() throw()
    {
        T* pBuffer = static_cast<T*>(QBuffer());
        if (pBuffer)
        {
            const uint32_t uiSize = size;
            for (uint32_t i = 0; i < uiSize; ++i)
                pBuffer[i].~T();
            Deallocate();
            size = 0;
        }
    }
};

// src: PC_PDB_2019 CombatAnimation  (game/ai/combat/combatanimation.h)
class CombatAnimation
{
public:
    enum ANIM
    {
        ANIM_SHUFFLE = 29
    };

    float GetLength();

    BGSActionData ActionData;                                        // +0x000
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipDataArray;  // +0x060
    uint64_t unk80;                                                  // +0x080
};

// src: PC_PDB_2019 CombatMovementAnimation  (game/ai/combat/combatanimation.h)
class CombatMovementAnimation : public CombatAnimation
{
public:
    CombatMovementAnimation(Actor* apActor, CombatAnimation::ANIM aeAnim, const NiPoint3& arVector);

    bool FindAnimation(float afMinDistance, float afMaxDistance, float afMinAngle, float afMaxAngle);
    bool Execute();

    uint64_t unk88;                                  // +0x088
    uint32_t unk90;                                  // +0x090
    NiPoint3 Location;                               // +0x094
    float unkA0;                                     // +0x0a0
    float fDistance;                                 // +0x0a4
};

// src: PC_PDB_2019 CombatBehaviorStack  (game/ai/combat/combatbehaviorstack.h)
class CombatBehaviorStack
{
public:
    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

template <class T1, class T2>
struct BSTTuple
{
public:
    T1 First;
    T2 Second;
};

// The small array's block: its own storage while the capacity fits, a heap block after that.
template <class T, unsigned int N>
class CombatSmallArray
{
public:
    T* QBuffer() const
    {
        return bLocal ? reinterpret_cast<T*>(const_cast<char*>(aLocal)) : pHeap;
    }

    const T& operator[](unsigned int auiIndex) const { return QBuffer()[auiIndex]; }

    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad;
    union
    {
        T* pHeap;
        char aLocal[N * sizeof(T)];
    };
    unsigned int uiSize;
};

class CombatBehaviorTreeNode;
class CombatBehaviorController;

// The offset of the ranged-movement context inside its stack frame.
extern unsigned int DAT_145ad9e60;

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
        unsigned int unk0C;
    };

    void SetFailed(bool abFailed);
    void Ascend();

    CombatBehaviorStack Stack;                                                      // +0x000
    CombatSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
        StackFrameArray;                                                            // +0x010
    unsigned int uiStackPosition;                                                   // +0x120
    unsigned int unk124;
    ObjectPtr ContextPtr;                                                           // +0x128
    const CombatBehaviorTreeNode* pCurrentNode;                                     // +0x138
    const CombatBehaviorTreeNode* pPreviousNode;                                    // +0x140
    int eStatus;                                                                    // +0x148
    int eState;                                                                     // +0x14c
    unsigned int Flags;                                                             // +0x150
    unsigned int uiThreadID;                                                        // +0x154
    CombatBehaviorController* pController;                                          // +0x158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    uint64_t ResourceMap[6];                     // +0x000
    uint64_t ThreadArray[3];                     // +0x030
    uint64_t CurrentThreadStack[3];              // +0x048
    CombatBehaviorThread* pDefaultThread;        // +0x060
    CombatController* pCombatController;         // +0x068
};

// Q14: the combat controller of the current behaviour thread.
static CombatController* GetCombatController()
{
    return DAT_146a8c8f0->pController->pCombatController;
}

class CombatBehaviorAction
{
};

template <class Context, class Action>
class CombatBehaviorContextChild : public Action
{
public:
    // Q14: the context frame pointer copied out of the thread, then the context found in the frame's stack buffer
    static Context* GetContext()
    {
        const CombatBehaviorThread::ObjectPtr contextPtr = DAT_146a8c8f0->ContextPtr;
        return reinterpret_cast<Context*>(contextPtr.pThread->Stack.pBuffer +
                                          contextPtr.pThread->StackFrameArray[contextPtr.uiStackIndex].Second +
                                          DAT_145ad9e60);
    }
};

template <class Context>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<Context, CombatBehaviorAction>
{
};

// src: PC_PDB_2019 CombatBehaviorContextRangedMovement  (game/ai/combat/combatbehaviorrangedmovement.h)
class CombatBehaviorContextRangedMovement
{
public:
    AITimer Timer;
};

// src: PC_PDB_2019 CombatBehaviorAdjustRange  (game/ai/combat/combatbehaviorrangedmovement.h)
class CombatBehaviorAdjustRange : public CombatBehaviorContextAction<CombatBehaviorContextRangedMovement>
{
public:
    void Enter();

    NiPointer<CombatPath> spPath;                    // +0x000
};

// The current AI time.
extern float DAT_145ac7a08;

// DEG_1, DEG_60 and DEG_180.
extern const float DAT_145ad9de8;
extern const float DAT_145ad9e30;
extern const float DAT_145ad9e34;


// The default straight path radius.
extern const float DAT_142d79a04;

// The step's game settings (Setting objects; the value is read with Setting::Float, kept copy 0x140008840).
extern Setting DAT_14371f260;
extern Setting DAT_14371f278;
extern Setting DAT_14371f290;
extern Setting DAT_14371f2d8;
extern Setting DAT_14371f2f0;
extern Setting DAT_14371f308;
extern Setting DAT_14371f320;
extern Setting DAT_14371f338;
extern Setting DAT_14371f350;
extern Setting DAT_14371f368;
extern Setting DAT_14371f380;
extern Setting DAT_14371f398;
extern Setting DAT_14371f3b0;
extern Setting DAT_14371f3f8;
extern Setting DAT_14371f410;
extern Setting DAT_14371f428;

// Q14: named file-scope 0.5f constant orders the scheduler tie between loading -0.0f and targetVec.x after Interpolate.
const float fHalf = 0.5f;

// src: PC_PDB_2019 0x14118e490
void CombatBehaviorAdjustRange::Enter()
{
    CombatHandlePtr<Actor> spattacker(GetCombatController()->GetAttacker());
    CombatHandlePtr<Actor> sptarget(GetCombatController()->GetTarget());
    // Q14: the target's location is named here, where the sibling Enter (0x14118db80) declares its targetLocation
    const NiPoint3& rtargetLocation = sptarget->data.Location;
    CombatController* pcombatController = GetCombatController();
    CombatBehaviorContextRangedMovement* pcontext = GetContext();

    if (DAT_145ac7a08 - pcontext->Timer.fStartTime >= pcontext->Timer.fTargetTime &&
        !FUN_140d89f00(spattacker) &&
        FUN_140dab700(spattacker, rtargetLocation, DAT_145ad9e30))
    {
        CombatState* pcombatState = pcombatController->pCombatState;
        if (!pcombatState->bUnk21)
        {
            const NiPoint3& rattackerLocation = spattacker->data.Location;

            NiPoint3 targetVec = rattackerLocation - rtargetLocation;
            const float fdistance = targetVec.UnitizeGetLength();
            const bool bflag = pcombatState->bUnk27;

            CombatRange optimalRange;
            CombatAIFormulas::CalcOptimalRanges(spattacker, rtargetLocation, optimalRange);
            const float fradius = FUN_140d864d0(spattacker);

            const float fscale = CombatAIFormulas::Interpolate(
                fdistance, optimalRange.fMinRange,
                (optimalRange.fMinRange + optimalRange.QMaxRange()) * fHalf,
                optimalRange.QMaxRange(), DAT_14371f2d8.Float(), DAT_14371f2f0.Float(), DAT_14371f308.Float());

            bool bcloseIn = pcombatController->ChooseBestMovementDirection(-targetVec, targetVec, fscale);

            if (bcloseIn || spattacker->CanStrafe())
            {
                const float fchance =
                    FUN_140dab700(sptarget, rattackerLocation, DAT_14371f380.Float() * DAT_145ad9de8)
                        ? DAT_14371f368.Float()
                        : DAT_14371f350.Float();
                if (BSRandom::Float0To1() <= fchance)
                {
                    const float fsign = BSRandom::UnsignedInt() < 0x7fffffff ? DAT_145ad9de8 : -DAT_145ad9de8;
                    BSUtilities::RotateVector(targetVec, BSRandom::Float(DAT_14371f320.Float(), DAT_14371f338.Float()) * fsign, 2);
                }
            }

            for (unsigned int i = 0; i < 2 && spPath == 0; ++i)
            {
                float frangeDelta = bcloseIn ? fdistance - optimalRange.fMinRange
                                             : optimalRange.QMaxRange() - fdistance;
                frangeDelta -= DAT_14371f290.Float();

                const float fminMove = DAT_14371f260.Float();
                if (frangeDelta > fminMove * fradius)
                {
                    float fmove = BSRandom::Float(fminMove, DAT_14371f278.Float()) * fradius;
                    if (fmove >= frangeDelta)
                        fmove = frangeDelta;

                    NiPoint3 newLocation = bcloseIn ? rattackerLocation - targetVec * fmove
                                                    : targetVec * fmove + rattackerLocation;

                    const float fspeed = CombatPath::CalculateSpeed(
                        spattacker, CombatPath::SPEED_JOG,
                        bcloseIn ? CombatPath::DIRECTION_NONE : CombatPath::DIRECTION_BACK);

                    const int iflags = bflag ? 0x2b : 0x23;

                    if (pcombatController->CheckStraightPath(newLocation, fspeed, fradius * 2.0f, iflags))
                    {
                        if (pcombatController->eCurrentStance == 2 && BSRandom::Float0To1() <= DAT_14371f398.Float())
                        {
                            const float fdx = rattackerLocation.x - newLocation.x;
                            const float fdy = rattackerLocation.y - newLocation.y;
                            const float fdz = rattackerLocation.z - newLocation.z;
                            if (!(fdx * fdx + fdy * fdy + fdz * fdz >= DAT_14371f3b0.Float() * DAT_14371f3b0.Float()) &&
                                (!bflag || pcombatController->CheckAim(newLocation)))
                            {
                                FUN_14089ed40(pcombatController, 2);
                            }
                        }

                        if (BSRandom::Float0To1() <= DAT_14371f3f8.Float() && !FUN_140e00d90(spattacker) &&
                            !FUN_140df76c0(spattacker))
                        {
                            CombatMovementAnimation shuffleAnim(spattacker, CombatAnimation::ANIM_SHUFFLE,
                                                                newLocation - rattackerLocation);

                            const float fanimDistance = shuffleAnim.fDistance;
                            float fminDistance = fanimDistance * DAT_14371f428.Float();
                            const float fmaxShort = fanimDistance - DAT_14371f410.Float();
                            if (fminDistance >= fmaxShort)
                                fminDistance = fmaxShort;
                            if (!(fminDistance > 0.0f))
                                fminDistance = 0.0f;

                            if (shuffleAnim.FindAnimation(fminDistance, fanimDistance, 0.0f, DAT_145ad9e34) &&
                                pcombatController->CheckLocation(shuffleAnim.Location, shuffleAnim.GetLength(), iflags))
                            {
                                FUN_140863fb0(&spPath, shuffleAnim.Execute()
                                                           ? CombatPathUtilities::CreateAnimatedPath(
                                                                 spattacker, shuffleAnim.Location,
                                                                 0)
                                                           : 0);
                            }
                        }

                        if (spPath == 0)
                        {
                            FUN_140863fb0(&spPath, CombatPathUtilities::CreateStraightPath(
                                                       spattacker, newLocation, DAT_142d79a04,
                                                       2));
                            spPath->Start();
                        }
                    }
                }

                bcloseIn = !bcloseIn;
            }
        }
    }

    if (spPath == 0)
    {
        CombatBehaviorThread* pthread = DAT_146a8c8f0;
        pthread->SetFailed(true);
        pthread->Ascend();
    }
}
}   // namespace f4m_14118e490
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
