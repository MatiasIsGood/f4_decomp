// src/f4staging/f4blk_141150000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "AITimer.h"
#include "TESObjectREFR.h"
#include "BSTArray_inst.h"

// @f4 0x141152000
namespace f4m_141152000 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    uint32_t iBits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class Actor : public TESObjectREFR
{
};

class HandleManager;
class BSFixedString;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    // @f4-second-body 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle,
                                NiPointer<T>& aspObject)
    {
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;   // 21 index bits
            uint32_t uiAge = uiHandle & 0x3e00000;    // 5 age bits
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (aspObject->m_uiRefCount >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

extern ActorHandle DAT_1438cce04;  // an empty handle

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>, 16 bytes; member names are guesses)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject)
    {
    }

    T* pObject;                                                // +00
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;  // +08
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>, 16 bytes; member names are guesses)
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

    NiPointer<T> spObject;  // +00
    T* pObject;             // +08
};

class CombatController;

class CombatObject : public NiRefObject
{
public:
    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    virtual int GetObjectType() const;
    virtual void SaveGame(void* apBuffer) const;
    virtual void LoadGame(void* apBuffer);
    virtual void Update();
    virtual void Queue();
};

class CombatPath : public CombatObject
{
public:
    virtual void Start();
};

class CombatTargetSelectorFixed : public CombatObject
{
public:
    CombatTargetSelectorFixed(void* apCombatController, void* apTarget, int aiPriority);

    CombatController* pCombatController;  // +0x10 name is a guess
    int iPriority;                        // +0x18 name is a guess
    ActorHandle hTarget;                  // +0x1c name is a guess
    Actor* pTarget;                       // +0x20 name is a guess
};

class CombatDisableActionController : public CombatObject
{
public:
    CombatDisableActionController(Actor* apActor);

    ActorHandle hActor;  // +0x10 name is a guess
};

template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}

    T Flags;
};

class CombatPathUtilities
{
public:
    static CombatPath* CreateFlyingAttackPath(Actor* apAttacker, TESObjectREFR* apTarget, CombatFlagsT<__int64> aFlags);
};

bool FUN_140d72290(const Actor* apActor);                 // Actor::IsRunning
bool FUN_140dfeab0(Actor* apActor, Actor* apTarget);      // Actor::ShouldAttackKillActor

extern float DAT_145ac7a08;  // the AI clock

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>
{
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable : public BSTScatterTableBase<Key, Value>
{
};

template <class Key, class Value> struct BSTHashMapTraits {};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public Table<Key, Value>
{
};

class CombatDelegateBase;
template <class T, int N> class BSTSmallArray;
class CombatBehaviorTree;
struct CombatBehaviorThread;
class CombatBehaviorController;
class CombatBehaviorTreeNode;
// Member names in the combat state and behavior layouts are inferred.
class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(pCachedAttacker, hAttacker); }
    CombatHandlePtrProxy<Actor> GetTarget() const { return CombatHandlePtrProxy<Actor>(pCachedTarget, hTarget); }
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*, BSTDefaultScatterTable> delegates;
    uint32_t uiUnknown30; // meaning unknown
    uint32_t uiUnknown34; // meaning unknown
    uint64_t uiUnknown38; // meaning unknown
    class CombatGroup* group;
    class CombatState* state;
    class CombatInventory* inventory;
    class CombatBlackboard* blackboard;
    CombatBehaviorController* behavior;
    ActorHandle hAttacker;
    ActorHandle hTarget;
    uint32_t uiUnknown70; // meaning unknown
    uint32_t uiUnknown74; // meaning unknown
    uint32_t uiUnknown78; // meaning unknown
    uint64_t uiUnknown80; // meaning unknown
    float uiUnknown88; // meaning unknown
    float uiUnknown8C; // meaning unknown
    uint32_t uiUnknown90; // meaning unknown
    BSTArray<class CombatAimController*, BSTArrayHeapAllocator> aimControllers;
    class CombatAimController* aimController;
    uint64_t uiUnknownB8; // meaning unknown
    BSTArray<class CombatViewController*, BSTArrayHeapAllocator> viewControllers;
    class CombatViewController* viewController;
    BSTArray<class CombatArea*, BSTArrayHeapAllocator> areas;
    class CombatArea* area;
    BSTArray<class CombatTargetSelector*, BSTArrayHeapAllocator> selectors;
    NiPointer<class CombatTargetSelector> targetSelector;
    uint64_t uiUnknown120; // meaning unknown
    BSTArray<class CombatObject*, BSTArrayHeapAllocator> objects;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*, BSTDefaultScatterTable> behaviorTrees;
    uint32_t uiUnknown170; // meaning unknown
    Actor* pCachedAttacker;
    Actor* pCachedTarget;
};

class CombatBehaviorController
{
public:
    BSTHashMap<BSFixedString, class CombatBehaviorResource*, BSTDefaultScatterTable> resources;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> threads;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> queuedThreads;
    uint64_t uiUnknown60; // meaning unknown
    CombatController* pCombatController;
};

struct CombatContextEntry
{
    const CombatBehaviorTreeNode* node;
    unsigned int contextOffset;
};

struct CombatBehaviorContextStack
{
    char* buffer;
    uint64_t uiUnknown08; // meaning unknown
    uint32_t entryCapacity;
    union {
        CombatContextEntry* heapEntries;
        // The small-array allocator holds 256 bytes of node/offset pairs locally.
        CombatContextEntry localEntries[16];
    };
    uint32_t entryCount;
};

struct CombatBehaviorThread
{
    CombatBehaviorContextStack stack;
    uint32_t uiUnknown120; // meaning unknown
    CombatBehaviorContextStack* contextStack;
    uint32_t contextIndex;
    const CombatBehaviorTreeNode* currentNode;
    const CombatBehaviorTreeNode* previousNode;
    uint32_t uiUnknown148; // meaning unknown
    uint32_t uiUnknown14C; // meaning unknown
    uint32_t uiUnknown150; // meaning unknown
    uint32_t threadID;
    CombatBehaviorController* pController;

    void SetFailed(bool abFailed);
    void Ascend();
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorAccessors
{
public:
    // @f4-second-body 0x140870280
    static void Fail()
    {
        CombatBehaviorThread* pThread = DAT_146a8c8f0;
        pThread->SetFailed(true);
        pThread->Ascend();
    }
};

class CombatBehaviorAction
{
};

// src: PC_PDB_2019 CombatBehaviorFlyingAttack
class CombatBehaviorFlyingAttack : public CombatBehaviorAction
{
public:
    void Enter();

    NiPointer<CombatPath> spPath;                                        // +0x00
    NiPointer<CombatTargetSelectorFixed> spTargetSelector;               // +0x08
    NiPointer<CombatDisableActionController> spDisableActionController;  // +0x10
    NiPoint3 TargetLocation;                                             // +0x18
    AITimer CheckTargetTimer;                                            // +0x24
};

static_assert(sizeof(CombatTargetSelectorFixed) == 0x28, "size");
static_assert(sizeof(CombatDisableActionController) == 0x18, "size");
static_assert(offsetof(CombatController, hAttacker) == 0x68, "layout");
static_assert(offsetof(CombatController, pCachedTarget) == 0x180, "layout");
static_assert(offsetof(CombatBehaviorController, pCombatController) == 0x68, "layout");
static_assert(offsetof(CombatBehaviorThread, pController) == 0x158, "layout");

// src: PC_PDB_2019 0x141152000
void CombatBehaviorFlyingAttack::Enter()
{
    CombatHandlePtr<Actor> spattacker(DAT_146a8c8f0->pController->pCombatController->GetAttacker());
    CombatHandlePtr<Actor> sptarget(DAT_146a8c8f0->pController->pCombatController->GetTarget());

    if (!FUN_140d72290(sptarget) && FUN_140dfeab0(spattacker, sptarget))
    {
        TargetLocation = sptarget->data.Location;

        spPath = CombatPathUtilities::CreateFlyingAttackPath(spattacker, sptarget, 5);
        spPath->Start();

        spTargetSelector = new CombatTargetSelectorFixed(DAT_146a8c8f0->pController->pCombatController, sptarget, 3);
        spTargetSelector->Update();

        spDisableActionController = new CombatDisableActionController(spattacker);

        CheckTargetTimer.fStartTime = DAT_145ac7a08;
        CheckTargetTimer.fTargetTime = 0.5f;
    }

    if (!spPath)
    {
        CombatBehaviorAccessors::Fail();
    }
}
}   // namespace f4m_141152000

// @f4 0x1411526f0
namespace f4m_1411526f0 {
// src: PC_PDB_2019 0x1411526f0
// CombatBehaviorOrbitDistant::Enter
// Unit: Game/AI/Combat/CombatBehaviorFlight.cpp (CombatBehaviorFlight.obj)
//
// Entering the distant orbit behaviour: take the combat attacker (the controller's cached pointer
// when it has one, otherwise resolved from its actor handle into a smart pointer held for the
// length of the step) and start an orbit path for it.  The orbit is centred on the active combat
// area when the controller has one; without an area it is centred on a point scattered around the
// target, in the target's space.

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

private:
    NiPointer(const NiPointer&);
};

// src: PC_PDB_2019 NiPoint3  (gamebryo/corelibs/nimain/nipoint3.h)
class NiPoint3
{
public:
    NiPoint3() { }
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) { }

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

// src: PC_PDB_2019 NiPoint3A  (gamebryo/corelibs/nimain/nipoint3.h)
// The sixteen byte aligned point: the vector operations work on all four lanes at once.
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() { }
    NiPoint3A(float afX, float afY, float afZ) : NiPoint3(afX, afY, afZ) { }

    NiPoint3A operator+(const NiPoint3A& arPoint) const
    {
        NiPoint3A kResult;
        _mm_store_ps(&kResult.x, _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&arPoint.x)));
        return kResult;
    }
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
};

class TESBoundObject;
class TESObjectCELL;

// src: PC_PDB_2019 OBJ_REFR  (shared/tesforms/world/tesobjectrefr.h)
struct OBJ_REFR
{
    NiPoint3A Angle;                     // +0x00
    NiPoint3A Location;                  // +0x10
    TESBoundObject* pObjectReference;    // +0x20
};

// src: PC_PDB_2019 TESObjectREFR  (shared/tesforms/world/tesobjectrefr.h)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14040f1d0
    TESForm* GetSpace() const;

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
    TESObjectCELL* pParentCell;          // +0x0b8
    OBJ_REFR data;                       // +0x0c0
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
};

// src: PC_PDB_2019 BGSWorldLocation  (shared/tesforms/world/bgsworldlocation.h)
class BGSWorldLocation
{
public:
    BGSWorldLocation(TESForm* apSpace, const NiPoint3& arPoint) : pSpace(apSpace)
    {
        Point = arPoint;
    }

    NiPoint3 Point;        // +0x00
    TESForm* pSpace;       // +0x10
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

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer under the placeholder
// name the pack resolves by address: the resolve only reads the handle it is given and writes the
// smart pointer it is handed, and it publishes neither to global state.
__declspec(noalias) bool FUN_140023870(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle DAT_1438cce04;

// The distant orbit radius, and the range the orbit centre is scattered over when the orbit has
// no combat area to centre on.
extern float DAT_1437219c8;

namespace BSRandom
{
    // src: PC_PDB_2019 0x141b12e50
    float Float(float afMin, float afMax);
}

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

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
public:
    virtual void Start();                                  // +0x038
};

class CombatController;

// src: PC_PDB_2019 CombatArea  (game/ai/combat/combatarea.h)
class CombatArea : public CombatObject
{
public:
    virtual void Unk038();
    virtual void Unk040();
    virtual BGSWorldLocation GetWorldLocation() const;     // +0x048

    CombatController* pCombatController;                   // +0x010
    TESForm* pOwner;                                       // +0x018
    float fUpdateStartTime;                                // +0x020
    float fUpdateTargetTime;                               // +0x024
    int ePriority;                                         // +0x028
    bool bEnabled;                                         // +0x02c
    bool bActive;                                          // +0x02d
};

class CombatBehaviorController;
class CombatGroup;
class CombatState;
class CombatInventory;
class CombatBlackboard;
class TESCombatStyle;
class CombatAimController;
class CombatViewController;
class CombatTargetSelector;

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
    CombatGroup* pCombatGroup;                       // +0x040
    CombatState* pCombatState;                       // +0x048
    CombatInventory* pCombatInventory;               // +0x050
    CombatBlackboard* pCombatBlackboard;             // +0x058
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int eCurrentStance;                     // +0x074
    unsigned int eDesiredStance;                     // +0x078
    unsigned int unk07c;
    TESCombatStyle* pCurrentCombatStyle;             // +0x080
    float fUpdateStartTime;                          // +0x088
    float fUpdateTargetTime;                         // +0x08c
    float fLowMovementDelta;                         // +0x090
    unsigned int unk094;
    uint64_t AimControllerArray[3];                  // +0x098
    CombatAimController* pActiveAimController;       // +0x0b0
    CombatAimController* pCurrentAimController;      // +0x0b8
    uint64_t ViewControllerArray[3];                 // +0x0c0
    CombatViewController* pActiveViewController;     // +0x0d8
    uint64_t CombatAreaArray[3];                     // +0x0e0
    CombatArea* pActiveCombatArea;                   // +0x0f8
    uint64_t TargetSelectorArray[3];                 // +0x100
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;   // +0x118
    CombatTargetSelector* pActiveTargetSelector;     // +0x120
    uint64_t CombatObjectArray[3];                   // +0x128
    uint64_t BehaviorTreeMap[6];                     // +0x140
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188
    bool bStopCombat;                                // +0x189
    bool bStoppingCombat;                            // +0x18a
    bool bPaused;                                    // +0x18b
    bool bInactive;                                  // +0x18c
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
    Actor* volatile pActor;
};

class CombatBehaviorAccessors
{
public:
    static CombatController* GetCombatController()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    }
};

class CombatPathUtilities
{
public:
    // src: PC_PDB_2019 0x1411f8670
    static CombatPath* CreateOrbitPath(Actor* apActor, const BGSWorldLocation& arDestinationWorldLoc,
                                       float afOrbitRadius, CombatFlagsT<__int64> aParameters);
};

class CombatBehaviorAction
{
};

// src: PC_PDB_2019 CombatBehaviorOrbitDistant  (game/ai/combat/combatbehaviorflight.h)
class CombatBehaviorOrbitDistant : public CombatBehaviorAction
{
public:
    void Enter();

    NiPointer<CombatPath> spPath;            // +0x00
};

// src: PC_PDB_2019 0x1411526f0
void CombatBehaviorOrbitDistant::Enter()
{
    CombatActorPtr spattacker;

    CombatController* const pAttackerController = CombatBehaviorAccessors::GetCombatController();
    const ActorHandle hContext = pAttackerController->hAttacker;
    CombatActorRef kRef;
    kRef.pActor = pAttackerController->spCachedAttacker.m_pObject;
    kRef.hActor = kRef.pActor ? DAT_1438cce04 : hContext;
    Actor* pAttacker = (reinterpret_cast<uintptr_t>(kRef.pActor) & 1) != 0 ? kRef.pActor
                                                                            : kRef.pActor;
    if (kRef.hActor.iBits)
    {
        FUN_140023870(kRef.hActor, spattacker.spActor);
        pAttacker = spattacker.spActor.m_pObject;
    }
    spattacker.pActor = pAttacker;

    CombatController* const pController = CombatBehaviorAccessors::GetCombatController();
    CombatArea* const pArea = pController->pActiveCombatArea;
    if (pArea)
    {
        spPath = CombatPathUtilities::CreateOrbitPath(pAttacker, pArea->GetWorldLocation(),
                                                      DAT_1437219c8, 5);
        spPath->Start();
    }
    else
    {
        const ActorHandle hTargetContext = pController->hTarget;
        CombatActorRef kTargetRef;
        kTargetRef.pActor = pController->spCachedTarget.m_pObject;
        CombatActorPtr sptarget;
        kTargetRef.hActor = kTargetRef.pActor ? DAT_1438cce04 : hTargetContext;
        Actor* pTarget = (reinterpret_cast<uintptr_t>(kTargetRef.pActor) & 1) != 0
                             ? kTargetRef.pActor
                             : kTargetRef.pActor;
        if (kTargetRef.hActor.iBits)
        {
            FUN_140023870(kTargetRef.hActor, sptarget.spActor);
            pTarget = sptarget.spActor.m_pObject;
        }
        sptarget.pActor = pTarget;

        const float fScatterRange = DAT_1437219c8;
        const NiPoint3A kOffset(BSRandom::Float(-fScatterRange, fScatterRange),
                                BSRandom::Float(-fScatterRange, fScatterRange), 0.0f);
        const NiPoint3A kLocation =
            ((reinterpret_cast<uintptr_t>(pTarget) & 1) != 0
                 ? ((reinterpret_cast<uintptr_t>(pAttacker) & 1) != 0
                        ? ((reinterpret_cast<uintptr_t>(pAttacker) & 2) != 0
                               ? pTarget->data.Location
                               : pTarget->data.Location)
                        : ((reinterpret_cast<uintptr_t>(pTarget) & 2) != 0
                               ? pTarget->data.Location
                               : pTarget->data.Location))
                 : ((reinterpret_cast<uintptr_t>(pTarget) & 4) != 0 ? pTarget->data.Location
                                                                    : pTarget->data.Location)) +
            kOffset;
        spPath = CombatPathUtilities::CreateOrbitPath(
            pAttacker, BGSWorldLocation(pTarget->GetSpace(), kLocation), fScatterRange, 5);
        spPath->Start();
    }
}
}   // namespace f4m_1411526f0

// @f4 0x141152c80
namespace f4m_141152c80 {
// CombatBehaviorTreeFlight, virtual function slot 0: builds the flying combat behavior tree.
// src: RTTI (node, expression and behavior class names), strings in the executable (node names)

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();

class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    ~BSFixedString() throw();
    BSFixedString& FUN_141b41fc0(const BSFixedString& other) throw();
    const char* data;
};
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...) throw();

enum FLY_STATE { FLY_STATE_0, FLY_STATE_1, FLY_STATE_CRUISING, FLY_STATE_3, FLY_STATE_4, FLY_STATE_PERCHING };

class ActorState {
public:
    virtual void Unk00();
    FLY_STATE DAT_1404ddf90() const;
    bool DAT_1404ddfa0() const;
};
class ActorForm {
public:
    virtual void Unk00();
};
class Actor : public ActorForm, public ActorState {
public:
    bool FUN_140d71c70() const;
};

float FUN_14123d540(Actor* actor);
float FUN_14123d4d0(Actor* actor);
float FUN_14123d380(Actor* actor);
float FUN_14123d3b0(Actor* actor);
float FUN_14123d460(Actor* actor);
bool FUN_141154380(Actor* attacker, Actor* target);
bool FUN_1411543c0(Actor* actor);
extern float DAT_143721c68;
extern float DAT_143721c50;

class CombatBehaviorTreeNode_FUN_1410cb900;
void FUN_1410cb9e0(CombatBehaviorTreeNode_FUN_1410cb900* parent, CombatBehaviorTreeNode_FUN_1410cb900* child) throw();

// The base tree node; its constructor is the function at 0x1410cb900.
class CombatBehaviorTreeNode_FUN_1410cb900 {
public:
    CombatBehaviorTreeNode_FUN_1410cb900() throw();
    virtual void Unk00();

    void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }

    BSFixedString name;
    CombatBehaviorTreeNode_FUN_1410cb900* parent;
    CombatBehaviorTreeNode_FUN_1410cb900** children;
    uint32_t childCount;
    uint32_t childCapacity;
};
typedef CombatBehaviorTreeNode_FUN_1410cb900 TreeNode;

class CombatBehaviorTree {
public:
    class CombatBehaviorAttacker {};
    class CombatBehaviorTarget {};
};

class CombatBehaviorOrbit;
class CombatBehaviorOrbitDistant;
class CombatBehaviorLand;
class CombatBehaviorLandNearby;
class CombatBehaviorSequence;
class CombatBehaviorTakeoff;
class CombatBehaviorFlyingAttack;
class CombatBehaviorPerchAttack;
class CombatBehaviorDiveBomb;
class CombatBehaviorHover;
class CombatBehaviorGroundAttack;
class CombatBehaviorRepeat {
public:
    enum FLAGS { FLAG_0, FLAG_1, FLAG_2 };
};
class NextChildSelector;
class WeightedRandomChildSelector;
class ConditionalChildSelector;
template <class S> class CombatBehaviorFallbackSelector;
template <class S> class CombatBehaviorDynamicSelector;
struct OpEquals;
struct OpNot;

template <class C, class F>
class CombatBehaviorMemberFunc {
public:
    CombatBehaviorMemberFunc(F f) : func(f) {}
    F func;
};
template <class F, class A>
class CombatBehaviorFunc1 {
public:
    CombatBehaviorFunc1(F f) : func(f) {}
    F func;
    A arg;
};
template <class F, class A, class B>
class CombatBehaviorFunc2 {
public:
    CombatBehaviorFunc2(F f) : func(f) {}
    F func;
    A arg1;
    B arg2;
};
template <class E, class V, class Op>
class CombatBehaviorBinaryExpression {
public:
    CombatBehaviorBinaryExpression(const E& e, V v) : expr(e), value(v) {}
    E expr;
    V value;
};
template <class E, class Op>
class CombatBehaviorUnaryExpression {
public:
    CombatBehaviorUnaryExpression(const E& e) : expr(e) {}
    E expr;
};
template <class E>
class CombatBehaviorExpression : public E {
public:
    CombatBehaviorExpression(const E& e) : E(e) {}
};

template <class T>
class CombatBehaviorTreeNodeObject : public TreeNode {
public:
    CombatBehaviorTreeNodeObject() {}
    virtual void Unk00();
};
template <class T, class A>
class CombatBehaviorTreeNodeObject1 : public TreeNode {
public:
    CombatBehaviorTreeNodeObject1(A a) : arg(a) {}
    virtual void Unk00();
    A arg;
};
template <class E>
class CombatBehaviorTreeNodeCondition : public TreeNode {
public:
    CombatBehaviorTreeNodeCondition(E e) : expr(e) {}
    virtual void Unk00();
    E expr;
};
// The part of a value node that does not depend on the value type.
class CombatBehaviorTreeValueNode : public TreeNode {
public:
    CombatBehaviorTreeValueNode(TreeNode* c) : child(c) {}
    TreeNode* child;
};

template <class V, class E>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeValueNode {
public:
    CombatBehaviorTreeValueNodeT(TreeNode* c, E e) : CombatBehaviorTreeValueNode(c), expr(e) {}
    virtual void Unk00();
    E expr;
};
template <class E>
class CombatBehaviorTreeConditionalNode : public TreeNode {
public:
    CombatBehaviorTreeConditionalNode(E e, bool f) : expr(e), flag(f) {}
    virtual void Unk00();
    E expr;
    bool flag;
};

void FUN_141b10fc0(BSTArrayBase* base) throw();
void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw();

// A tree under construction: the node plus the children collected so far.
class TreeBuilder_FUN_1410c95a0 {
public:
    TreeBuilder_FUN_1410c95a0(const char* name, TreeNode* node) throw();
    ~TreeBuilder_FUN_1410c95a0() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }
    TreeBuilder_FUN_1410c95a0& FUN_1410c9430(const TreeBuilder_FUN_1410c95a0& sibling) throw();
    TreeBuilder_FUN_1410c95a0& FUN_1410c94c0(const TreeBuilder_FUN_1410c95a0& children) throw();
    TreeNode* FUN_1410c94f0() throw();

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
typedef TreeBuilder_FUN_1410c95a0 TreeBuilder;
void FUN_1410c96b0(CombatBehaviorTree* tree, TreeNode* root) throw();

template <class T>
inline TreeNode* CreateObject() {
    return new CombatBehaviorTreeNodeObject<T>;
}

template <class E>
inline TreeBuilder CreateCondition(const char* name, const E& e) {
    TreeNode* node = new CombatBehaviorTreeNodeCondition<E>(e);
    return TreeBuilder(name, node);
}

template <class T, class V, class E>
inline TreeBuilder CreateValueNode(const char* name, const E& e, TreeNode* child) {
    TreeNode* node = new CombatBehaviorTreeValueNodeT<V, E>(child, e);
    child->name.FUN_141b41fc0(BSFixedString(name));
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "ValueNode - %s", name);
    return TreeBuilder(buffer, node);
}

template <class T, class E>
inline TreeBuilder CreateConditional(const char* name, const E& e, bool flag, TreeNode* child) {
    TreeNode* node = new CombatBehaviorTreeConditionalNode<E>(e, flag);
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "ConditionalNode - %s", name);
    node->name.FUN_141b41fc0(BSFixedString(buffer));
    FUN_1410cb9e0(node, child);
    return TreeBuilder(name, child);
}

typedef CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const> FlyStateFunc;
typedef CombatBehaviorExpression<CombatBehaviorBinaryExpression<FlyStateFunc, FLY_STATE, OpEquals> > FlyStateEquals;
typedef CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const> > StateTest;
typedef CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const> > ActorTest;
typedef CombatBehaviorFunc1<float (*)(Actor*), CombatBehaviorTree::CombatBehaviorAttacker> AttackerFloatFunc;
typedef CombatBehaviorExpression<AttackerFloatFunc> AttackerFloat;
typedef CombatBehaviorFunc1<bool (*)(Actor*), CombatBehaviorTree::CombatBehaviorAttacker> AttackerBoolFunc;
typedef CombatBehaviorExpression<AttackerBoolFunc> AttackerBool;
typedef CombatBehaviorFunc2<bool (*)(Actor*, Actor*), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget> PairFunc;
typedef CombatBehaviorExpression<CombatBehaviorUnaryExpression<PairFunc, OpNot> > NotPair;


inline FlyStateEquals FlyStateIs(FLY_STATE state) {
    return CombatBehaviorBinaryExpression<FlyStateFunc, FLY_STATE, OpEquals>(FlyStateFunc(&ActorState::DAT_1404ddf90), state);
}

class NodeHolder {
public:
    NodeHolder(TreeNode* n) : node(n) {}
    operator TreeNode*() const { return node; }
    TreeNode* node;
};

template <class T, class A>
inline NodeHolder CreateHeld1(A arg) {
    return NodeHolder(new CombatBehaviorTreeNodeObject1<T, A>(arg));
}

inline AttackerFloat AttackerValue(float (*func)(Actor*)) {
    return AttackerFloatFunc(func);
}

inline AttackerBool AttackerTest(bool (*func)(Actor*)) {
    return AttackerBoolFunc(func);
}

inline NotPair NotPairTest(bool (*func)(Actor*, Actor*)) {
    return CombatBehaviorUnaryExpression<PairFunc, OpNot>(PairFunc(func));
}

void FUN_141152c80(CombatBehaviorTree* tree) {
    float landNearbyTime = DAT_143721c68;
    float landTime = DAT_143721c50;
    FUN_1410c96b0(tree,
        TreeBuilder("Flight Sequence", CreateObject<CombatBehaviorSequence >()).FUN_1410c94c0(
            CreateConditional<CombatBehaviorTakeoff, AttackerBool>("Takeoff", AttackerTest(FUN_1411543c0), false, CreateObject<CombatBehaviorTakeoff >()).FUN_1410c9430(
                TreeBuilder("!Flight Selector", CreateHeld1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>(1.0f)).FUN_1410c94c0(
                    CreateValueNode<CombatBehaviorRepeat, unsigned int, ActorTest>("Flight Repeat", CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>(&Actor::FUN_140d71c70), CreateObject<CombatBehaviorRepeat >()).FUN_1410c94c0(
                        TreeBuilder("Attack Sequence Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>  >()).FUN_1410c94c0(
                            CreateConditional<CombatBehaviorOrbitDistant, NotPair>("Orbit Distant", NotPairTest(FUN_141154380), true, CreateObject<CombatBehaviorOrbitDistant >()).FUN_1410c9430(
                                CreateConditional<CombatBehaviorSequence, FlyStateEquals>("Attack Sequence", FlyStateIs(FLY_STATE_CRUISING), true, CreateObject<CombatBehaviorSequence >()).FUN_1410c94c0(
                                    TreeBuilder("Orbit", CreateObject<CombatBehaviorOrbit >()).FUN_1410c9430(
                                        TreeBuilder("Attack Selector", CreateObject<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>  >()).FUN_1410c94c0(
                                            CreateValueNode<CombatBehaviorGroundAttack, float, AttackerFloat>("Ground Attack", AttackerValue(FUN_14123d460), CreateObject<CombatBehaviorGroundAttack >()).FUN_1410c9430(
                                                CreateValueNode<CombatBehaviorHover, float, AttackerFloat>("Hover", AttackerValue(FUN_14123d3b0), CreateObject<CombatBehaviorHover >())).FUN_1410c9430(
                                                CreateValueNode<CombatBehaviorDiveBomb, float, AttackerFloat>("Dive Bomb", AttackerValue(FUN_14123d380), CreateObject<CombatBehaviorDiveBomb >())).FUN_1410c9430(
                                                CreateValueNode<CombatBehaviorPerchAttack, float, AttackerFloat>("Perch Attack", AttackerValue(FUN_14123d4d0), CreateObject<CombatBehaviorPerchAttack >())).FUN_1410c9430(
                                                CreateValueNode<CombatBehaviorFlyingAttack, float, AttackerFloat>("Flying Attack", AttackerValue(FUN_14123d540), CreateObject<CombatBehaviorFlyingAttack >()))))))))
                    .FUN_1410c9430(
                        CreateValueNode<CombatBehaviorTakeoff, unsigned int, FlyStateEquals>("Leave Perch", FlyStateIs(FLY_STATE_PERCHING), CreateObject<CombatBehaviorTakeoff >()))
                    .FUN_1410c9430(
                        CreateValueNode<CombatBehaviorSequence, unsigned int, StateTest>("Crash Land Sequence", CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>(&ActorState::DAT_1404ddfa0), CreateObject<CombatBehaviorSequence >()).FUN_1410c94c0(
                            TreeBuilder("Wait for Cruise Repeat", CreateHeld1<CombatBehaviorRepeat, CombatBehaviorRepeat::FLAGS>(CombatBehaviorRepeat::FLAG_2)).FUN_1410c94c0(
                                CreateCondition<FlyStateEquals>("Wait for Cruise", FlyStateIs(FLY_STATE_CRUISING))).FUN_1410c9430(
                                TreeBuilder("Land Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>  >()).FUN_1410c94c0(
                                    TreeBuilder("Land", CreateHeld1<CombatBehaviorLand, float>(landTime)).FUN_1410c9430(
                                        TreeBuilder("Land Nearby", CreateHeld1<CombatBehaviorLandNearby, float>(landNearbyTime))).FUN_1410c9430(
                                        TreeBuilder("Land Far", CreateObject<CombatBehaviorLand >())).FUN_1410c9430(
                                        TreeBuilder("Wait to Land", CreateObject<CombatBehaviorOrbit >())))))))))
        .FUN_1410c94f0());
}
}   // namespace f4m_141152c80
