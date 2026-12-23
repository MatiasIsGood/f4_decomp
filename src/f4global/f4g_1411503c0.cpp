// src: PC_PDB_2019 0x1411503c0
// CombatBehaviorGroundAttack::Enter
// Unit: Game/AI/Combat/CombatBehaviorFlight.cpp (CombatBehaviorFlight.obj)
//
// Entering the ground attack a flying creature makes on its target: while the two flight guards
// allow it, take the attacker and the target (each the combat controller's cached pointer when it
// has one, otherwise resolved from its actor handle into a smart pointer held for the length of the
// step) and build a landing path to the target's world location, along the attacker's heading and
// at the optimal range of its weapon.  The target itself and every other high process actor (the
// player included) get an avoid node around them so the landing keeps clear of them, then the path
// is started and the attacker's own actions are disabled for the length of the behaviour.
#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>

inline void* operator new(size_t, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) { }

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
            _InterlockedExchangeAdd(reinterpret_cast<long*>(&m_uiRefCount), -1) - 1);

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

    // The owner of a pointer that is still needed after the assignment re-reads it in both arms:
    // the interlocked counts are barriers, so the value cannot be carried across them.
    template <class U, class S>
    void AssignThen(T* apObject, U*& arpOut, S& arSource)
    {
        T* pOldObject = m_pObject;
        if (pOldObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
                arpOut = arSource.pActor;
            }

            m_pObject = apObject;

            if (pOldObject)
            {
                pOldObject->DecRefCount();
                arpOut = arSource.pActor;
            }
        }
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class Actor;
class BGSWorldLocation;

// The form's own interface: only the entry this behaviour calls is named, the ones before it keep
// their slots.
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unk_001();
    virtual void Unk_002();
    virtual void Unk_003();
    virtual void Unk_004();
    virtual void Unk_005();
    virtual void Unk_006();
    virtual void Unk_007();
    virtual void Unk_008();
    virtual void Unk_009();
    virtual void Unk_010();
    virtual void Unk_011();
    virtual void Unk_012();
    virtual void Unk_013();
    virtual void Unk_014();
    virtual void Unk_015();
    virtual void Unk_016();
    virtual void Unk_017();
    virtual void Unk_018();
    virtual void Unk_019();
    virtual void Unk_020();
    virtual void Unk_021();
    virtual void Unk_022();
    virtual void Unk_023();
    virtual void Unk_024();
    virtual void Unk_025();
    virtual void Unk_026();
    virtual void Unk_027();
    virtual void Unk_028();
    virtual void Unk_029();
    virtual void Unk_030();
    virtual void Unk_031();
    virtual void Unk_032();
    virtual void Unk_033();
    virtual void Unk_034();
    virtual void Unk_035();
    virtual void Unk_036();
    virtual void Unk_037();
    virtual void Unk_038();
    virtual void Unk_039();
    virtual void Unk_040();
    virtual void Unk_041();
    virtual void Unk_042();
    virtual void Unk_043();
    virtual void Unk_044();
    virtual void Unk_045();
    virtual void Unk_046();
    virtual void Unk_047();
    virtual void Unk_048();
    virtual void Unk_049();
    virtual void Unk_050();
    virtual void Unk_051();
    virtual void Unk_052();
    virtual void Unk_053();
    virtual void Unk_054();
    virtual void Unk_055();
    virtual void Unk_056();
    virtual void Unk_057();
    virtual void Unk_058();
    virtual void Unk_059();
    virtual void Unk_060();
    virtual void Unk_061();
    virtual void Unk_062();
    virtual void Unk_063();
    virtual void Unk_064();
    virtual void Unk_065();
    virtual void Unk_066();
    virtual void Unk_067();
    virtual void Unk_068();
    virtual void Unk_069();
    virtual void Unk_070();
    virtual void Unk_071();
    virtual void Unk_072();
    virtual void Unk_073();
    virtual void Unk_074();
    virtual void Unk_075();
    virtual void Unk_076();
    virtual void Unk_077();
    virtual void Unk_078();
    virtual void Unk_079();
    virtual void Unk_080();
    virtual void Unk_081();
    virtual void Unk_082();
    virtual void Unk_083();
    virtual void Unk_084();
    virtual void Unk_085();
    virtual void Unk_086();
    virtual void Unk_087();
    virtual void Unk_088();
    virtual void Unk_089();
    virtual void Unk_090();
    virtual void Unk_091();
    virtual void Unk_092();
    virtual void Unk_093();
    virtual void Unk_094();
    virtual void Unk_095();
    virtual void Unk_096();
    virtual void Unk_097();
    virtual void Unk_098();
    virtual void Unk_099();
    virtual void Unk_100();
    virtual void Unk_101();
    virtual void Unk_102();
    virtual void Unk_103();
    virtual void Unk_104();
    virtual void Unk_105();
    virtual void Unk_106();
    virtual void Unk_107();
    virtual void Unk_108();
    virtual void Unk_109();
    virtual void Unk_110();
    virtual void Unk_111();
    virtual void Unk_112();
    virtual void Unk_113();
    virtual void Unk_114();
    virtual void Unk_115();
    virtual void Unk_116();
    virtual void Unk_117();
    virtual void Unk_118();
    virtual void Unk_119();
    virtual void Unk_120();
    virtual void Unk_121();
    virtual void Unk_122();
    virtual void Unk_123();
    virtual void Unk_124();
    virtual void Unk_125();
    virtual void Unk_126();
    virtual void Unk_127();
    virtual void Unk_128();
    virtual void Unk_129();
    virtual void Unk_130();
    virtual void Unk_131();
    virtual void Unk_132();
    virtual void Unk_133();
    virtual void Unk_134();
    virtual void Unk_135();
    virtual void Unk_136();
    virtual void Unk_137();
    virtual void Unk_138();
    virtual void Unk_139();
    virtual void Unk_140();
    virtual void Unk_141();
    virtual void Unk_142();
    virtual void Unk_143();
    virtual void Unk_144();
    virtual void Unk_145();
    virtual void Unk_146();
    virtual void Unk_147();
    virtual void Unk_148();
    virtual void Unk_149();
    virtual void Unk_150();
    virtual void Unk_151();
    virtual void Unk_152();
    virtual void Unk_153();
    virtual void Unk_154();
    virtual void Unk_155();
    virtual void Unk_156();
    virtual void Unk_157();
    virtual void Unk_158();
    virtual void Unk_159();
    virtual void Unk_160();
    virtual void Unk_161();
    virtual void Unk_162();
    virtual void Unk_163();
    virtual void Unk_164();
    virtual void Unk_165();
    virtual void Unk_166();
    virtual void Unk_167();
    virtual void Unk_168();
    virtual void Unk_169();
    virtual void Unk_170();
    virtual void Unk_171();
    virtual void Unk_172();
    virtual void Unk_173();
    virtual void Unk_174();
    virtual void Unk_175();
    virtual void Unk_176();
    virtual void Unk_177();
    virtual void Unk_178();
    virtual void Unk_179();
    virtual void Unk_180();
    virtual void Unk_181();
    virtual void Unk_182();
    virtual void Unk_183();
    virtual void Unk_184();
    virtual void Unk_185();
    virtual void Unk_186();
    virtual void Unk_187();
    virtual void Unk_188();
    virtual void Unk_189();
    virtual void Unk_190();
    virtual void Unk_191();
    virtual void Unk_192();
    virtual void Unk_193();
    virtual void Unk_194();
    virtual void Unk_195();
    virtual void Unk_196();
    virtual void Unk_197();
    virtual void Unk_198();

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BGSWorldLocation GetWorldLocation() const;            // 0x14040bcb0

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

    unsigned int uiStateFlags;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    virtual float GetHeading();                           // the actor's facing, vtable +0x638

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

class HandleManager;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
};

// The same resolve under the placeholder name the pack resolves by address, for the one holder the
// resolve does not publish: it only reads the handle it is given and writes the smart pointer it is
// handed.
__declspec(noalias) bool FUN_140023870(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle DAT_1438cce04;

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(const T& arFlags) : Flags(arFlags) { }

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

// src: PC_PDB_2019 BGSWorldLocation  (shared/tesforms/world/bgsworldlocation.h)
class BGSWorldLocation
{
public:
    BGSWorldLocation(const NiPoint3& arPoint, TESForm* apSpace) : Point(arPoint), pSpace(apSpace) { }

    NiPoint3 Point;
    unsigned int unk00c;
    TESForm* pSpace;
};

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

// src: PC_PDB_2019 CombatDisableActionController  (game/ai/combat/combatbehaviormisc.h)
class CombatDisableActionController : public CombatObject
{
public:
    CombatDisableActionController(Actor* apActor);      // 0x14116f990

    ActorHandle hActor;                                 // +0x10
};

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

// src: PC_PDB_2019 CombatInventory  (game/ai/combat/combatinventory.h)
class CombatInventory
{
public:
    uint64_t InventoryData[54];                      // +0x000
    float fMaxRange;                                 // +0x1b0
    float fOptimalMinRange;                          // +0x1b4
    unsigned int unk1b8;
    float fLandingAvoidRadius;                       // +0x1bc
};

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
    CombatInventory* pCombatInventory;               // +0x050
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
    Actor* pActor;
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
                                         float afAngle, float afDistance,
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

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
class AITimer
{
public:
    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 CombatBehaviorGroundAttack  (game/ai/combat/combatbehaviorflight.h)
class CombatBehaviorGroundAttack
    : public CombatBehaviorTrackedFlightAction<CombatBehaviorGroundAttack>
{
public:
    void Enter();

    NiPointer<CombatPath> spPath;                                           // +0x00
    NiPointer<CombatDisableActionController> spDisableActionController;     // +0x08
    AITimer WaitTimer;                                                      // +0x10
};

// src: PC_PDB_2019 0x1411503c0
void CombatBehaviorGroundAttack::Enter()
{
    if (DAT_145ad9784 <= 1 && DAT_145ad9788 <= 1)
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
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, spattacker.spActor);
            pAttacker = spattacker.spActor.m_pObject;
        }
        spattacker.pActor = pAttacker;

        CombatActorPtr sptarget;
        CombatController* const pTargetController =
            CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
        const ActorHandle hTargetContext = pTargetController->hTarget;
        Actor* const pCachedTarget = pTargetController->spCachedTarget.m_pObject;
        CombatActorRef kTargetRef;
        kTargetRef.hActor = pCachedTarget ? DAT_1438cce04 : hTargetContext;
        kTargetRef.pActor = pCachedTarget;
        if (kTargetRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kTargetRef.hActor, sptarget.spActor);
            sptarget.pActor = sptarget.spActor.m_pObject;
        }
        else
        {
            sptarget.pActor = kTargetRef.pActor;
        }

        const CombatInventory* const pInventory = CombatBehaviorThread::GetCurrentThread()
                                                      ->pController->pCombatController
                                                      ->pCombatInventory;
        const float fDistance = pInventory->fOptimalMinRange;
        const float fAvoidRadius = pInventory->fLandingAvoidRadius;

        const float fRadius = pAttacker->GetRadius();
        const BGSWorldLocation targetWorldLoc = sptarget.pActor->GetWorldLocation();

        // The holder takes the new path and drops the old one; the attacker is read from its holder
        // again after each reference count, the state the counts leave the step's own pointer in.
        spPath.AssignThen(CombatPathUtilities::CreateLandingPath(pAttacker, targetWorldLoc,
                                                                pAttacker->GetHeading(), fDistance,
                                                                LANDING_TYPE_MARKER, 5),
                          pAttacker, spattacker);

        spPath->AddAvoidNode(BSPathingAvoidNode(targetWorldLoc.Point, fAvoidRadius, 1000.0f,
                                                BSPathingAvoidNode::AVOID_NODE_TYPE_POINT));

        FindLandingAvoidActorsFunctor functor;
        DAT_1458cee98->ForHighProcessArray(functor);

        // The player is kept out of the way too: its reference is counted here, and the attacker is
        // read from its holder again after the count.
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
            if (functor.Array[i] != pAttacker && functor.Array[i] != sptarget.pActor)
            {
                Actor* const pAvoidActor = functor.Array[i];
                __declspec(align(4)) BSPathingAvoidNode kNode(
                    pAvoidActor->Position, functor.Array[i]->GetRadius() + fRadius, 1000.0f,
                    BSPathingAvoidNode::AVOID_NODE_TYPE_POINT);
                spPath->AddAvoidNode(kNode);
            }
        }

        spPath->Start();

        void* const pStorage = MemoryManager::Instance().Allocate(
            sizeof(CombatDisableActionController), 0, false);

        spDisableActionController = pStorage != 0
            ? new (pStorage) CombatDisableActionController(pAttacker)
            : 0;
    }
    else
    {
        CombatBehaviorAccessors::Fail();
    }
}
