// src/f4staging/f4blk_141140000_f_f5_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <type_traits>

// @f4 0x14114f0c0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14114f0c0 {
// src: PC_PDB_2019 0x14114f0c0
// CombatBehaviorHover::Enter
// Unit: Game/AI/Combat/CombatBehaviorFlight.cpp (CombatBehaviorFlight.obj)
//
// Entering the hover behaviour: take the combat attacker and the combat target (each the
// controller's cached pointer when it has one, otherwise resolved from its actor handle into a
// smart pointer held for the length of the step).  While the attacker is in a worldspace and the
// flight guard allows it, collect the qualifying hover spots around the target's anticipated
// location, shuffle them, and turn the first few the attacker can aim from into the goals of a
// hover path.  With at least one goal the path is built and started and the behaviour takes a
// fresh track-target aim controller; with none the behaviour thread fails and ascends.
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
    __forceinline unsigned int DecRefCount()
    {
        const unsigned int uiCount = static_cast<unsigned int>(
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }

    unsigned int m_uiRefCount;
};

// The handled objects keep the free-list bits of their handle in the low bits of the count.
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
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) { }

    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& arPoint) const
    {
        return NiPoint3(x - arPoint.x, y - arPoint.y, z - arPoint.z);
    }

    // src: PC_PDB_2019 0x141b8f7d0
    float GetUnclampedZAngleFromVector() const;

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 NiPoint3A  (gamebryo/corelibs/nimain/nipoint3.h)
// The sixteen byte aligned point.
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() { }
    NiPoint3A(float afX, float afY, float afZ) : NiPoint3(afX, afY, afZ) { }
    ~NiPoint3A() { }
};

// The invalid point every pathing goal starts out aimed at, and the one a face target that only
// names an angle carries.
extern const NiPoint3 DAT_145c08da0;
extern const NiPoint3 DAT_1438487e0;

// The compiler's own float constants (read out of the image): FLT_MAX and the goal radius.
extern const float DAT_142c48d68;
extern const float DAT_142c52e94;

class TESObjectCELL;
class TESWorldSpace;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14040f290
    TESWorldSpace* GetWorldspace();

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
    TESObjectCELL* volatile pParentCell;         // +0x0b8
};

// src: PC_PDB_2019 Actor  (game/ai/actor.h)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140d86550
    float GetFlightRadius() const;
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
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
};

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle DAT_1438cce04;

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : iFlags(aFlags) { }

    bool GetBit(unsigned int auiBit) const
    {
        return ((static_cast<unsigned int>(iFlags) >> auiBit) & 1) != 0;
    }
    bool IsBitClear(unsigned int auiBit) const { return !GetBit(auiBit); }

    T iFlags;
};

// The game time the AI timers run on.
extern const float DAT_145ac7a08;

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
class AITimer
{
public:
    bool IsTimeElapsed() const { return DAT_145ac7a08 - fStartTime >= fTargetTime; }

    float fStartTime;
    float fTargetTime;
};

class BSNavmeshInfo;

// src: PC_PDB_2019 BSPathingLocation  (bspathfinding/bspathinglocation.h)
class BSPathingLocation
{
public:
    BSPathingLocation();                                        // 0x142488da0
    BSPathingLocation(const BSPathingLocation& arLocation);     // 0x142488de0
    ~BSPathingLocation();                                       // 0x1424891c0
    BSPathingLocation& operator=(const BSPathingLocation& arLocation);   // 0x1424891f0

    NiPoint3 Location;                   // +0x00
    unsigned int unk00c;
    const BSNavmeshInfo* pNavMesh;       // +0x10
    const void* pNavMeshes;              // +0x18
    uint64_t spCell;                     // +0x20
    unsigned short usTriangle;           // +0x28
    unsigned char uiFlags;               // +0x2a
    union
    {
        unsigned char uiClientData;      // +0x2b  (every READ)
        volatile unsigned char uiClientDataW;    // the write-only twin (every STORE)
    };
};

// src: PC_PDB_2019 BSPathingFaceTarget  (bspathfinding/bspathingfacetarget.h)
struct BSPathingFaceTarget
{
    enum FACE_TARGET_TYPE
    {
        FACE_TARGET_TYPE_NONE = 0,
        FACE_TARGET_TYPE_ANGLE = 1
    };

    BSPathingFaceTarget(FACE_TARGET_TYPE aeType, const NiPoint3& arPoint, float afAngle,
                        float afAngleToleranceCCW, float afAngleToleranceCW)
        : eType(aeType), Point(arPoint), fAngle(afAngle),
          fAngleToleranceCCW(afAngleToleranceCCW), fAngleToleranceCW(afAngleToleranceCW)
    {
    }

    FACE_TARGET_TYPE eType;              // +0x00
    NiPoint3 Point;                      // +0x04
    float fAngle;                        // +0x10
    float fAngleToleranceCCW;            // +0x14
    float fAngleToleranceCW;             // +0x18
};

// src: PC_PDB_2019 BSPathingGoal  (bspathfinding/bspathinggoal.h)
class BSPathingGoal
{
public:
    BSPathingGoal();

    // The goal keeps the client data of the location it already has.
    __forceinline void SetLocation(const BSPathingLocation& arLocation)
    {
        const unsigned char uiClientData = Location.uiClientData;
        Location = arLocation;
        Location.uiClientData = uiClientData;
    }

    void SetFaceTarget(const BSPathingFaceTarget& arFaceTarget);         // 0x1425035e0

    NiPoint3 TargetPoint;                // +0x00
    float fTargetAngleTolerance;         // +0x0c
    BSPathingLocation Location;          // +0x10
    float fZDelta;                       // +0x40
    float fGoalRadius;                   // +0x44
    float fNormalizedSpeedAtGoal;        // +0x48
};

inline BSPathingGoal::BSPathingGoal()
    : TargetPoint(DAT_145c08da0), fTargetAngleTolerance(DAT_142c48d68),
      fZDelta(3.402823466e+38f), fGoalRadius(3.402823466e+38f), fNormalizedSpeedAtGoal(0.0f)
{
    Location.uiClientDataW = 0;
}

// src: PC_PDB_2019 Pathing  (bspathfinding/pathing.h)
class Pathing
{
public:
    // src: PC_PDB_2019 0x140768690
    BSPathingLocation MakePathingLocation(const NiPoint3& arPoint, TESObjectCELL* apCell);

    static Pathing* GetSingleton();
};

// Pathing::pinstanceS, the pathing singleton.  src: PC_PDB_2019 0x1458cd038
extern Pathing* DAT_1458cd038;

__forceinline Pathing* Pathing::GetSingleton()
{
    return DAT_1458cd038;
}

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int auiLimit);        // 0x141b12c80
    float Float(float afMin, float afMax);                 // 0x141b12e50
}

namespace BSTArrayInternal
{
    void SwapElements(void* apFirst, void* apSecond, void* apTemp, unsigned int auiItemSize);
}

class ScrapHeap;

// src: PC_PDB_2019 BSScrapArrayAllocator  (bscore/bsscraparray.h)
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) { }

    void Deallocate();                              // 0x141b114b0

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

// The engine's dynamic array: the allocator it was built on, then the element count.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() { }

    __forceinline ~BSTArray()
    {
        if (this->pBuffer)
        {
            DestroyItems();
            this->Deallocate();
            this->size = 0;
        }
    }

    __forceinline void DestroyItems()
    {
        const unsigned int uiCount = this->size;
        if (uiCount != 0)
        {
            size_t uiLeft = uiCount;
            T* pItem = static_cast<T*>(this->pBuffer);
            do
            {
                pItem->~T();
                ++pItem;
            } while (--uiLeft);
        }
    }

    __forceinline unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this),
                                                      this->uiAllocSize, sizeof(T));
        if (uiIndex == 0xffffffff)
            return 0xffffffff;

        T* const pItem = static_cast<T*>(this->pBuffer) + uiIndex;
        if (pItem != 0)
            new (static_cast<void*>(pItem)) T(arItem);

        return uiIndex;
    }

    // Fisher-Yates over the array's own block: the item the random index names is swapped with
    // the one at the running byte offset from the back.
    __forceinline void Shuffle()
    {
        const unsigned int uiCount = this->size;
        if (uiCount > 1)
        {
            unsigned int i = uiCount - 1;
            if (i != 0)
            {
                size_t nOffset = static_cast<size_t>(i) * sizeof(T);
                do
                {
                    const unsigned int uiIndex = BSRandom::UnsignedInt(i + 1);
                    T kTemp;
                    BSTArrayInternal::SwapElements(
                        reinterpret_cast<char*>(this->pBuffer) + nOffset,
                        static_cast<T*>(this->pBuffer) + uiIndex, &kTemp, sizeof(T));
                    nOffset -= sizeof(T);
                    --i;
                } while (i != 0);
            }
        }
    }

    unsigned int QSize() const { return this->size; }

    T* QItems() const { return static_cast<T*>(this->pBuffer); }
};

// src: PC_PDB_2019 BSScrapArray<T>  (bscore/bsscraparray.h)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// The goal array's teardown: the only non-trivial element destructor this unit instantiates.
// Walking the element's BSPathingLocation member directly puts the member's offset on the
// pointer before the loop, where the game has it.
template <>
__forceinline void BSTArray<BSPathingGoal, BSScrapArrayAllocator>::DestroyItems()
{
    const unsigned int uiCount = this->size;
    if (uiCount != 0)
    {
        BSPathingLocation* pLocation = &static_cast<BSPathingGoal*>(this->pBuffer)->Location;
        size_t uiLeft = uiCount;
        do
        {
            pLocation->~BSPathingLocation();
            pLocation = reinterpret_cast<BSPathingLocation*>(
                reinterpret_cast<char*>(pLocation) + sizeof(BSPathingGoal));
        } while (--uiLeft);
    }
}

// src: PC_PDB_2019 MemoryManager  (bsmain/memorymanager.h)
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAlignmentRequired);

    static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char* apManager, unsigned int* apuiInitState);
};

extern MemoryManager DAT_1438cc980;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);

    return DAT_1438cc980;
}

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
    virtual void Start();                                       // +0x038
};

class CombatController;

// src: PC_PDB_2019 CombatAimControllerBase  (game/ai/combat/combataimcontroller.h)
class CombatAimControllerBase : public CombatObject
{
public:
    virtual void Reset();
    virtual void Clear();
    virtual void Begin();
    virtual void End();
    virtual void Setup();
};

// src: PC_PDB_2019 CombatAimController  (game/ai/combat/combataimcontroller.h)
class CombatAimController : public CombatAimControllerBase
{
public:
    enum PRIORITY
    {
        PRIORITY_DEFAULT = 0,
        PRIORITY_LOW = 1,
        PRIORITY_HIGH = 2
    };

    virtual void UpdateTarget();
    virtual void UpdateAim();                                   // +0x068

    CombatController* pCombatController;                        // +0x10
    NiPoint3 AimLocation;                                       // +0x18
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;   // +0x24
    PRIORITY ePriority;                                         // +0x28
    PRIORITY eCurrentPriority;                                  // +0x2c
    unsigned int uiOwnerID;                                     // +0x30
    CombatFlagsT<int> Flags;                                    // +0x34
    AITimer UpdateTimer;                                        // +0x38
};

// src: PC_PDB_2019 CombatTrackTargetAimController  (game/ai/combat/combataimcontroller.h)
class CombatTrackTargetAimController : public CombatAimController
{
public:
    // src: PC_PDB_2019 0x140ff0e40
    CombatTrackTargetAimController(CombatController* apCombatController,
                                   CombatAimController::PRIORITY aePriority,
                                   float afMaxDistance, bool abTrackLastSeen);

    float fMaxDistance;                                         // +0x40
    bool bTrackLastSeen;                                        // +0x44
};

// src: PC_PDB_2019 CombatInventory  (game/ai/combat/combatinventory.h)
class CombatInventory
{
public:
    std::aligned_storage<0x1b0, 8>::type InventoryData;         // +0x000
    float fMaxRange;                                            // +0x1b0
    float fOptimalMinRange;                                     // +0x1b4
    float fOptimalMaxRange;                                     // +0x1b8
};

class CombatBehaviorController;

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    // src: PC_PDB_2019 0x1408a0420
    bool CheckAim(const NiPoint3& arLocation) const;

    std::aligned_storage<0x50, 8>::type ControllerData;         // +0x000
    CombatInventory* pCombatInventory;                          // +0x050
    std::aligned_storage<0x10, 8>::type BlackboardData;         // +0x058
    ActorHandle hAttacker;                                      // +0x068
    ActorHandle hTarget;                                        // +0x06c
    std::aligned_storage<0x108, 8>::type TargetData;            // +0x070
    NiPointer<Actor> spCachedAttacker;                          // +0x178
    NiPointer<Actor> spCachedTarget;                            // +0x180
};

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    static CombatBehaviorThread* GetCurrentThread();

    void SetFailed(bool abFailed);                              // 0x1410c7fd0
    void Ascend();                                              // 0x1410c7be0

    std::aligned_storage<0x158, 8>::type ThreadData;            // +0x000
    CombatBehaviorController* pController;                      // +0x158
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
    std::aligned_storage<0x68, 8>::type ControllerData;         // +0x000
    CombatController* pCombatController;                        // +0x068
};

// An actor named by the combat controller: its cached pointer, and the handle to resolve when
// there is none.
struct CombatActorRef
{
    CombatActorRef(Actor* apActor, const ActorHandle& arhContext)
        : pActor(apActor), hActor(apActor ? DAT_1438cce04 : arhContext)
    {
    }

    Actor* pActor;
    ActorHandle hActor;
};

// An actor held for the length of a behaviour step: the smart pointer that keeps a resolved actor
// alive, and the pointer the step hands on.
struct CombatActorPtr
{
    NiPointer<Actor> spActor;
    Actor* pActor;
};

// src: PC_PDB_2019 TESWorldSpace  (shared/tesforms/world/tesworldspace.h)
class TESWorldSpace
{
public:
    // src: PC_PDB_2019 0x1404976f0
    void FindQualifyingFlightMaxHeightLocationsFromPoint(
        const NiPoint3& arPoint, float afRadius, float afMinDistance, float afMaxDistance,
        float afMaxHeight, BSScrapArray<NiPoint3>& arLocations) const;
};

class CombatUtilities
{
public:
    // src: PC_PDB_2019 0x1410b2710
    static void CalculateAnticipatedLocation(TESObjectREFR* apRef, float afTime,
                                             NiPoint3& arLocation);
};

class CombatPathUtilities
{
public:
    // src: PC_PDB_2019 0x1411f88b0
    static CombatPath* CreateHoverPath(Actor* apActor,
                                       const BSScrapArray<BSPathingGoal>& arDestinations,
                                       CombatFlagsT<__int64> aParameters);
};

class CombatBehaviorAccessors
{
public:
    static CombatController* GetCombatController()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    }

    static ActorHandle GetAttackerHandle() { return GetCombatController()->hAttacker; }
    static Actor* GetCachedAttacker() { return GetCombatController()->spCachedAttacker.m_pObject; }
    static ActorHandle GetTargetHandle() { return GetCombatController()->hTarget; }
    static Actor* GetCachedTarget() { return GetCombatController()->spCachedTarget.m_pObject; }

    __forceinline static Actor* GetAttacker(CombatActorPtr& arAttacker)
    {
        const ActorHandle hContext = GetAttackerHandle();
        const CombatActorRef kRef(GetCachedAttacker(), hContext);
        Actor* pAttacker = kRef.pActor;
        arAttacker.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arAttacker.spActor);
            pAttacker = arAttacker.spActor.m_pObject;
            arAttacker.pActor = pAttacker;
        }
        else
        {
            arAttacker.pActor = pAttacker;
        }
        return pAttacker;
    }

    __forceinline static Actor* GetTarget(CombatActorPtr& arTarget)
    {
        arTarget.spActor.m_pObject = 0;
        const ActorHandle hContext = GetTargetHandle();
        const CombatActorRef kRef(GetCachedTarget(), hContext);
        Actor* pTarget = kRef.pActor;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arTarget.spActor);
            pTarget = arTarget.spActor.m_pObject;
            arTarget.pActor = pTarget;
        }
        else
        {
            arTarget.pActor = pTarget;
        }
        return pTarget;
    }

    // src: PC_PDB_2019 0x140870280
    static void Fail()
    {
        CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    }
};

class CombatBehavior : public CombatBehaviorAccessors
{
};

// game/ai/combat/combatbehaviorcontext.h
class CombatBehaviorAction : public CombatBehavior
{
};

// src: PC_PDB_2019 CombatBehaviorTrackedFlightAction<T>  (game/ai/combat/combatbehaviorflight.h)
template <class TAction>
class CombatBehaviorTrackedFlightAction : public CombatBehaviorAction
{
public:
    static unsigned int uiActiveCount;
};

// The flight guard every flight behaviour reads before it builds a path, the anticipation time of
// the target's location, the hover distance pad, the two hover height bounds and the number of
// hover spots a single step may try.
extern unsigned int DAT_145ad9780;
extern const float DAT_14371cc10;
extern const float DAT_143721aa0;
extern const float DAT_143721ab8;
extern const float DAT_143721ad0;
extern unsigned int DAT_143721ae8;

// src: PC_PDB_2019 CombatBehaviorHover  (game/ai/combat/combatbehaviorflight.h)
class CombatBehaviorHover : public CombatBehaviorTrackedFlightAction<CombatBehaviorHover>
{
public:
    void Enter();

    NiPointer<CombatPath> spPath;                                   // +0x00
    NiPointer<CombatTrackTargetAimController> spAimController;      // +0x08
    AITimer HoverTimer;                                             // +0x10
    AITimer StrafeTimer;                                            // +0x18
};

// src: PC_PDB_2019 0x14114f0c0
void CombatBehaviorHover::Enter()
{
    CombatActorPtr spattacker;
    Actor* const attacker = CombatBehaviorAccessors::GetAttacker(spattacker);
    CombatActorPtr sptarget;
    Actor* const target = CombatBehaviorAccessors::GetTarget(sptarget);

    TESWorldSpace* const pWorldSpace = attacker->GetWorldspace();
    BSScrapArray<BSPathingGoal> destinationArray;

    if (pWorldSpace != 0 && DAT_145ad9780 <= 1)
    {
        CombatController* const pCombatController = CombatBehaviorAccessors::GetCombatController();
        const CombatInventory* const pInventory = pCombatController->pCombatInventory;
        const float fMinDistance = pInventory->fOptimalMinRange - DAT_143721aa0;
        const float fMaxDistance = DAT_143721aa0 + pInventory->fOptimalMaxRange;

        NiPoint3 targetLocation;
        CombatUtilities::CalculateAnticipatedLocation(target, DAT_14371cc10, targetLocation);

        BSScrapArray<NiPoint3> hoverLocationArray;
        const float fMaxHeight = DAT_143721ad0 + targetLocation.z;
        pWorldSpace->FindQualifyingFlightMaxHeightLocationsFromPoint(
            targetLocation, attacker->GetFlightRadius(), fMinDistance, fMaxDistance, fMaxHeight,
            hoverLocationArray);

        hoverLocationArray.Shuffle();

        for (unsigned int i = 0; i < hoverLocationArray.QSize() && i < DAT_143721ae8; ++i)
        {
            NiPoint3 hoverLocation = hoverLocationArray.QItems()[i];
            const float fRandomHeight = BSRandom::Float(DAT_143721ab8 + targetLocation.z,
                                                        DAT_143721ad0 + targetLocation.z);
            if (hoverLocation.z <= fRandomHeight)
                hoverLocation.z = fRandomHeight;

            if (pCombatController->CheckAim(hoverLocation))
            {
                BSPathingGoal goal;
                goal.SetLocation(
                    Pathing::GetSingleton()->MakePathingLocation(hoverLocation,
                                                                 target->pParentCell));
                goal.fGoalRadius = DAT_142c52e94;
                const NiPoint3 hoverVector(targetLocation.x - hoverLocation.x,
                                           targetLocation.y - hoverLocation.y,
                                           targetLocation.z - hoverLocation.z);
                goal.SetFaceTarget(BSPathingFaceTarget(
                    BSPathingFaceTarget::FACE_TARGET_TYPE_ANGLE, DAT_1438487e0,
                    hoverVector.GetUnclampedZAngleFromVector(), 0.0f, 0.0f));
                destinationArray.Add(goal);
            }
        }
    }

    if (destinationArray.QSize() != 0)
    {
        spPath = CombatPathUtilities::CreateHoverPath(attacker, destinationArray, 5);
        spPath->Start();

        void* const pStorage = MemoryManager::GetSingleton().Allocate(
            sizeof(CombatTrackTargetAimController), 0, false);

        CombatTrackTargetAimController* pAimController;
        if (pStorage != 0)
        {
            CombatController* const pAimCombatController =
                CombatBehaviorAccessors::GetCombatController();
            pAimController = new (pStorage) CombatTrackTargetAimController(
                pAimCombatController, CombatAimController::PRIORITY_HIGH, DAT_142c48d68, true);
        }
        else
        {
            pAimController = 0;
        }

        spAimController = pAimController;

        CombatTrackTargetAimController* const pAim = spAimController.m_pObject;
        if (pAim->UpdateTimer.IsTimeElapsed() && pAim->Flags.IsBitClear(1))
            pAim->UpdateAim();
    }
    else
    {
        CombatBehaviorAccessors::Fail();
    }
}
}   // namespace f4m_14114f0c0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
