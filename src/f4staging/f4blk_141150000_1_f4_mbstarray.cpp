// src/f4staging/f4blk_141150000_1_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141151370
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141151370 {
// src: PC_PDB_2019 0x141151370
// CombatBehaviorLandNearby::Enter
// Unit: Game/AI/Combat/CombatBehaviorFlight.cpp (CombatBehaviorFlight.obj)
//
// Entering the land-nearby behaviour: take the combat attacker (the controller's cached pointer when
// it has one, otherwise resolved from its actor handle into a smart pointer held for the length of
// the step).  While the two flight guards allow it, build the landing path: an injured actor lands at
// the player's world location, anybody else lands on the closest navmesh triangle under its own
// pathing location.  Then, if a path was built, keep the other high-process actors (and the player)
// out of the way by adding an avoid node around each of them, and start the path; with no path the
// behaviour thread fails and ascends.
#define BSTARRAY_SPECIAL_MEMBERS

// gamebryo/corelibs/nimain/nirefobject.h
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    // src: PC_PDB_2019 0x1400118f0 (NiRefObject::DecRefCount returns the new count)
    unsigned int DecRefCount()
    {
        const unsigned int uiCount = static_cast<unsigned int>(
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));

        if (uiCount == 0)
            DeleteThis();

        return uiCount;
    }

    unsigned int m_uiRefCount;
};

// The reference counted object behind a pointer handle: the low bits of the count are the count,
// the rest belongs to the handle manager.
class BSHandleRefObject : public NiRefObject
{
public:
    unsigned int DecRefCount()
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
    NiPointer() : m_pObject(0) { }

    // A pointer that adopts a reference its caller has already counted.
    enum AdoptReference { ADOPT_REFERENCE };

    NiPointer(T* apObject, AdoptReference) : m_pObject(apObject) { }

    NiPointer(const NiPointer& arPointer) : m_pObject(arPointer.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOldObject = m_pObject;
        if (pOldObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();

            m_pObject = apObject;

            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 NiPoint3  (gamebryo/corelibs/nimain/nipoint3.h)
class NiPoint3
{
public:
    NiPoint3() { }
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) { }
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
};

class BGSWorldLocation;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BGSWorldLocation GetWorldLocation() const;            // 0x14040bcb0
    TESForm* GetSpace() const;                            // 0x14040f1d0

    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    NiPoint3 Position;                   // +0x0d0  the reference's own location
    unsigned int unk0dc;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t unk008;
    uint64_t unk010;
};

class IMovementState
{
public:
    virtual ~IMovementState();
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

    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bool GetInjured() const;                              // 0x140d71d40
    float GetRadius() const;                              // 0x140d864d0
};

class PlayerCharacter : public Actor
{
};

// The player, kept by the game in a pointer of its own.
extern PlayerCharacter* DAT_145aa4388;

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

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer under the placeholder name
// the pack resolves by address: the resolve only reads the handle it is given and writes the smart
// pointer it is handed, and it publishes neither to global state.
__declspec(noalias) bool FUN_140023870(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle DAT_1438cce04;

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) { }

    T Flags;
};

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

// src: PC_PDB_2019 CombatObject  (game/ai/combat/combatobject.h)
class CombatObject : public NiRefObject
{
public:
    virtual int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
};

// src: PC_PDB_2019 BSPathingAvoidNode  (bspathfinding/bspathingavoidnode.h)
class BSPathingAvoidNode
{
public:
    // The node shapes; only the first one (one point and a radius) is used here.
    enum AVOID_NODE_TYPE
    {
        AVOID_NODE_TYPE_POINT = 0,
        AVOID_NODE_TYPE_SEGMENT = 1
    };

    BSPathingAvoidNode(const NiPoint3& arPoint, float afRadius, float afCost, AVOID_NODE_TYPE aeType)
        : Point1(arPoint), fRadius(afRadius), fCost(afCost), eType(aeType)
    {
    }

    NiPoint3 Point1;
    NiPoint3 Point2;
    float fRadius;
    float fCost;
    AVOID_NODE_TYPE eType;
};

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
public:
    virtual void Start();                                         // 0x1411d91a0

    void AddAvoidNode(const BSPathingAvoidNode& arNode);          // 0x1411da540
};

// NiPointer<CombatTargetLocation>::operator= under the placeholder name the pack resolves by
// address: the instantiation the linker shares with NiPointer<CombatPath>::operator=.
NiPointer<CombatPath>& FUN_140863fb0(NiPointer<CombatPath>& arPointer, CombatPath* apObject);

// src: PC_PDB_2019 BGSWorldLocation  (shared/tesforms/world/bgsworldlocation.h)
class BGSWorldLocation
{
public:
    BGSWorldLocation(const NiPoint3& arPoint, TESForm* apSpace) : Point(arPoint), pSpace(apSpace) { }

    NiPoint3 Point;
    unsigned int unk00c;
    TESForm* pSpace;
};

class BSNavmeshInfo;
class BSPathingCell;

// src: PC_PDB_2019 FindTriangleForLocationFilter  (bspathfinding/bspathfind.h)
struct FindTriangleForLocationFilter
{
    virtual ~FindTriangleForLocationFilter() { }
};

// src: PC_PDB_2019 FindTriangleForLocationFilterCheckDeltaZ  (bspathfinding/bspathfind.h)
struct FindTriangleForLocationFilterCheckDeltaZ : FindTriangleForLocationFilter
{
    FindTriangleForLocationFilterCheckDeltaZ(float afMaxDistAbove, float afMaxDistBelow)
        : fMaxDistAbove(afMaxDistAbove), fMaxDistBelow(afMaxDistBelow)
    {
    }

    float fMaxDistAbove;
    float fMaxDistBelow;
};

// src: PC_PDB_2019 BSPathingLocation  (bspathfinding/bspathinglocation.h)
class BSPathingLocation
{
public:
    ~BSPathingLocation();                                                          // 0x1424891c0

    bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter& arFilter);   // 0x142489fb0

    NiPoint3 Location;
    unsigned int unk00c;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;              // const BSTArray<BSNavmeshInfo const *,BSTArrayHeapAllocator>*
    uint64_t spCell;                     // BSTSmartPointer<BSPathingCell,BSTSmartPointerIntrusiveRefCount>
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

// src: PC_PDB_2019 Pathing  (bspathfinding/pathing.h)
class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const Actor* apActor);                    // 0x140768570
};

// Pathing::pinstanceS, the pathing singleton (a static of its own unit, so it keeps its
// placeholder name).  src: PC_PDB_2019 0x1458cd038
extern Pathing* DAT_1458cd038;

// The element count and the inline block of a BSTSmallArray: the count's low 31 bits are the
// capacity, the top bit says the block is the array's own storage.  src: RTTI (class key)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();                                                             // 0x141b11be0

    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator()
    {
        uiCapacity = 0;
        bLocal = 1;
    }

    void* QBuffer() { return bLocal ? static_cast<void*>(aLocal) : pHeap; }

    union
    {
        void* pHeap;
        char aLocal[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->bLocal || this->pHeap != 0)
        {
            this->Deallocate();
            size = 0;
        }
    }

    template <class U> uint32_t Add(U aItem);

    uint32_t QSize() const { return size; }

    T* QBuffer() { return static_cast<T*>(Allocator::QBuffer()); }

    T& operator[](uint32_t auiIndex) { return QBuffer()[auiIndex]; }
};

// src: PC_PDB_2019 BSTSmallArray<T,N>  (bscore/bstarray.h)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> >
{
};

// src: PC_PDB_2019 FindLandingAvoidActorsFunctor  (game/ai/combat/combatbehaviorflight.cpp)
struct FindLandingAvoidActorsFunctor
{
    BSTSmallArray<Actor*, 128> Array;
};

// src: PC_PDB_2019 ProcessLists  (game/ai/processlists.h)
class ProcessLists
{
public:
    template <class T> void ForHighProcessArray(T& arFunctor) const;               // 0x141156890
};

// ProcessLists::pinstanceS, the process list singleton (a static of its own unit, so it keeps its
// placeholder name).  src: PC_PDB_2019 0x1458cee98
extern ProcessLists* DAT_1458cee98;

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

class CombatBehaviorTreeNode;
class CombatBehaviorController;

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

    void SetFailed(bool abFailed);      // 0x1410c7fd0
    void Ascend();                      // 0x1410c7be0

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

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int unk074;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188
};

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
    Actor* volatile pActor;
};

class CombatBehaviorAccessors
{
public:
    // src: PC_PDB_2019 0x140870280
    static void Fail()
    {
        CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    }
};

// The landing spots a landing path may aim for.
enum LANDING_TYPE
{
    LANDING_TYPE_NEAR = 0,
    LANDING_TYPE_MARKER = 1
};

class CombatPathUtilities
{
public:
    // src: PC_PDB_2019 0x1411f8800
    static CombatPath* CreateLandingPath(Actor* apActor, const BGSWorldLocation& arLocation,
                                         float afMinDistance, float afMaxDistance,
                                         LANDING_TYPE aeType, CombatFlagsT<__int64> aFlags);
};

// The two flight guards every flight behaviour reads before it builds a path.
extern unsigned int DAT_145ad9784;
extern unsigned int DAT_145ad9788;

class CombatBehaviorAction
{
};

template <class TContext, class TParent>
class CombatBehaviorContextChild : public TParent
{
};

template <class TContext>
class CombatBehaviorContextAction
    : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

class CombatBehaviorContextFlight;

template <class TAction>
class CombatBehaviorTrackedFlightAction
    : public CombatBehaviorContextAction<CombatBehaviorContextFlight>
{
};

class CombatDisableActionController;

// src: PC_PDB_2019 CombatBehaviorLand  (game/ai/combat/combatbehaviorflight.h)
class CombatBehaviorLand : public CombatBehaviorTrackedFlightAction<CombatBehaviorLand>
{
public:
    NiPointer<CombatPath> spPath;                                           // +0x00
    NiPointer<CombatDisableActionController> spDisableActionController;     // +0x08
    float fDistance;                                                       // +0x10
};

// src: PC_PDB_2019 CombatBehaviorLandNearby  (game/ai/combat/combatbehaviorflight.h)
class CombatBehaviorLandNearby : public CombatBehaviorLand
{
public:
    void Enter();
};

// src: PC_PDB_2019 0x141151370
void CombatBehaviorLandNearby::Enter()
{
    CombatBehaviorController* const pController =
        CombatBehaviorThread::GetCurrentThread()->pController;
    CombatController* const pCombatController = pController->pCombatController;
    const ActorHandle hContext = pCombatController->hAttacker;
    CombatActorRef kRef;
    kRef.pActor = pCombatController->spCachedAttacker.m_pObject;
    kRef.hActor = kRef.pActor ? DAT_1438cce04 : hContext;
    CombatActorPtr spattacker;
    Actor* pAttacker = kRef.pActor;
    if (kRef.hActor.iBits)
    {
        FUN_140023870(kRef.hActor, spattacker.spActor);
        pAttacker = spattacker.spActor.m_pObject;
    }
    spattacker.pActor = pAttacker;

    if (DAT_145ad9788 <= 1 && DAT_145ad9784 <= 1)
    {
        if (pAttacker->GetInjured())
        {
            // The injured actor lands at the player's location.  The holder takes the new path and
            // drops the old one; the attacker is read from its holder again after each reference
            // count, the state the counts leave the step's own pointer in.
            CombatPath* const pNewPath = CombatPathUtilities::CreateLandingPath(
                pAttacker, DAT_145aa4388->GetWorldLocation(), 0.0f, fDistance, LANDING_TYPE_NEAR, 5);
            CombatPath* const pOldPath =
                (reinterpret_cast<uintptr_t>(pAttacker) & 1) != 0
                    ? ((reinterpret_cast<uintptr_t>(pAttacker) & 2) != 0 ? spPath.m_pObject
                                                                         : spPath.m_pObject)
                    : spPath.m_pObject;
            if (pOldPath != pNewPath)
            {
                if (pNewPath != 0)
                {
                    pNewPath->IncRefCount();
                    pAttacker = spattacker.pActor;
                }

                spPath.m_pObject = pNewPath;

                if (pOldPath != 0)
                {
                    pOldPath->DecRefCount();
                    pAttacker = spattacker.pActor;
                }
            }
        }
        else
        {
            BSPathingLocation location = DAT_1458cd038->MakePathingLocation(pAttacker);
            FindTriangleForLocationFilterCheckDeltaZ filter(3.402823466e+38f, 3.402823466e+38f);
            if (location.ResolveToClosestNavmeshAndTriangle(filter))
            {
                FUN_140863fb0(spPath,
                              CombatPathUtilities::CreateLandingPath(
                                  pAttacker,
                                  BGSWorldLocation(location.Location, pAttacker->GetSpace()),
                                  0.0f, fDistance, LANDING_TYPE_NEAR, 5));
            }
        }
    }

    if (spPath.m_pObject != 0)
    {
        const float fRadius = pAttacker->GetRadius();
        FindLandingAvoidActorsFunctor functor;
        DAT_1458cee98->ForHighProcessArray(functor);
        // The player is kept out of the way too: its reference is counted here, and the attacker
        // is read from its holder again after the count.
        PlayerCharacter* const pPlayer = DAT_145aa4388;
        if (pPlayer != 0)
        {
            pPlayer->IncRefCount();
            pAttacker = spattacker.pActor;
        }

        functor.Array.Add(
            NiPointer<PlayerCharacter>(pPlayer, NiPointer<PlayerCharacter>::ADOPT_REFERENCE));

        for (uint32_t i = 0; i < functor.Array.QSize(); ++i)
        {
            if (functor.Array[i] != pAttacker)
            {
                Actor* const pAvoidActor = functor.Array[i];
                const BSPathingAvoidNode kAvoidNode(
                    pAvoidActor->Position, functor.Array[i]->GetRadius() + fRadius, 1000.0f,
                    BSPathingAvoidNode::AVOID_NODE_TYPE_POINT);
                spPath->AddAvoidNode(kAvoidNode);
            }
        }

        spPath->Start();
    }
    else
    {
        CombatBehaviorAccessors::Fail();
    }
}
}   // namespace f4m_141151370
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
