// src/f4staging/f4blk_140840000_9_f4_mnipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1408499f0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1408499f0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1408499f0
// void CombatBehaviorWithdraw::Initialize()
// Unit: Game/AI/Combat/CombatBehaviorChargingMovement.cpp (CombatBehaviorChargingMovement.obj)






struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T*& arpPtr)
    {
        if (_InterlockedDecrement(&arpPtr->uiRefCount) == 0)
            arpPtr->DeleteThis(1);
    }
};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) { }

    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->uiRefCount);
    }

    ~BSTSmartPointer()
    {
        if (pObject)
            Policy::Release(pObject);
    }

private:
    T* pObject;
};

// src: PC_PDB_2019 BSPathingRequest / CombatPathingRequest
class BSPathingRequest
{
public:
    virtual void DeleteThis(unsigned int auiFlags);

    long uiRefCount;
    unsigned char unk0c[0x84];
    float fSpeed;
    unsigned char unk94[0x12c];
};

class CombatPathingRequest : public BSPathingRequest
{
};

// src: modding community form layout
class TESForm
{
public:
    virtual ~TESForm();
    virtual void v008();
    virtual void v010();
    virtual void v018();
    virtual void v020();
    virtual void v028();
    virtual void v030();
    virtual void v038();
    virtual void v040();
    virtual void v048();
    virtual void v050();
    virtual void v058();
    virtual void v060();
    virtual void v068();
    virtual void v070();
    virtual void v078();
    virtual void v080();
    virtual void v088();
    virtual void v090();
    virtual void v098();
    virtual void v0a0();
    virtual void v0a8();
    virtual void v0b0();
    virtual void v0b8();
    virtual void v0c0();
    virtual void v0c8();
    virtual void v0d0();
    virtual void v0d8();
    virtual void v0e0();
    virtual void v0e8();
    virtual void v0f0();
    virtual void v0f8();
    virtual void v100();
    virtual void v108();
    virtual void v110();
    virtual void v118();
    virtual void v120();
    virtual void v128();
    virtual void v130();
    virtual void v138();
    virtual void v140();
    virtual void v148();
    virtual void v150();
    virtual void v158();
    virtual void v160();
    virtual void v168();
    virtual void v170();
    virtual void v178();
    virtual void v180();
    virtual void v188();
    virtual void v190();
    virtual void v198();
    virtual void v1a0();
    virtual void v1a8();
    virtual void v1b0();
    virtual void v1b8();
    virtual void v1c0();
    virtual void v1c8();
    virtual void v1d0();
    virtual void v1d8();
    virtual void v1e0();
    virtual void v1e8();
    virtual void v1f0();
    virtual void v1f8();
    virtual void v200();
    virtual void v208();
    virtual void v210();
    virtual void v218();
    virtual void v220();
    virtual void v228();
    virtual void v230();
    virtual void v238();
    virtual void v240();
    virtual void v248();
    virtual void v250();
    virtual void v258();
    virtual void v260();
    virtual void v268();
    virtual void v270();
    virtual void v278();
    virtual void v280();
    virtual void v288();
    virtual void v290();
    virtual void v298();
    virtual void v2a0();
    virtual void v2a8();
    virtual void v2b0();
    virtual void v2b8();
    virtual void v2c0();
    virtual void v2c8();
    virtual void v2d0();
    virtual void v2d8();
    virtual void v2e0();
    virtual void v2e8();
    virtual void v2f0();
    virtual void v2f8();
    virtual void v300();
    virtual void v308();
    virtual void v310();
    virtual void v318();
    virtual void v320();
    virtual void v328();
    virtual void v330();
    virtual void v338();
    virtual void v340();
    virtual void v348();
    virtual void v350();
    virtual void v358();
    virtual void v360();
    virtual void v368();
    virtual void v370();
    virtual void v378();
    virtual void v380();
    virtual void v388();
    virtual void v390();
    virtual void v398();
    virtual void v3a0();
    virtual void v3a8();
    virtual void v3b0();
    virtual void v3b8();
    virtual void v3c0();
    virtual void v3c8();
    virtual void v3d0();
    virtual void v3d8();
    virtual void v3e0();
    virtual void v3e8();
    virtual void v3f0();
    virtual void v3f8();
    virtual void v400();
    virtual void v408();
    virtual void v410();
    virtual void v418();
    virtual void v420();
    virtual void v428();
    virtual void v430();
    virtual void v438();
    virtual void v440();
    virtual void v448();
    virtual void v450();
    virtual void v458();
    virtual void v460();
    virtual void v468();
    virtual void v470();
    virtual void v478();
    virtual void v480();
    virtual void v488();
    virtual void v490();
    virtual void v498();
    virtual void v4a0();
    virtual void v4a8();
    virtual void v4b0();
    virtual void v4b8();
    virtual void v4c0();
    virtual void v4c8();
    virtual void v4d0();
    virtual void v4d8();
    virtual void v4e0();
    virtual void v4e8();
    virtual void v4f0();
    virtual void v4f8();
    virtual void v500();
    virtual void v508();
    virtual void v510();
    virtual void v518();
    virtual void v520();
    virtual void v528();
    virtual void v530();
    virtual void v538();
    virtual void v540();
    virtual void v548();
    virtual void v550();
    virtual void v558();
    virtual void v560();
    virtual void v568();
    virtual void v570();
    virtual void v578();
    virtual void v580();
    virtual void v588();
    virtual void v590();
    virtual void v598();
    virtual void v5a0();
    virtual void v5a8();
    virtual void v5b0();
    virtual void v5b8();
    virtual void v5c0();
    virtual void v5c8();
    virtual void v5d0();
    virtual void v5d8();
    virtual void v5e0();
    virtual void v5e8();
    virtual void v5f0();
    virtual void v5f8();
    virtual void v600();
    virtual void v608();
    virtual void v610();
    virtual void v618();
    virtual void v620();
    virtual void v628();
    virtual void v630();

private:
    void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

// src: PC_PDB_2019 BGSWorldLocation  (shared/tesforms/world/bgsworldlocation.h)
class BGSWorldLocation
{
public:
    BGSWorldLocation() {}

    NiPoint3 Point;
    TESForm* pSpace;
};

// src: modding community reference hierarchy
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BGSWorldLocation GetWorldLocation() const;

    unsigned char unk30[0xa0];
    NiPoint3 Position;
};

// src: PC_PDB_2019 0x140d71530 (Actor::GetHeading)
class Actor : public TESObjectREFR
{
public:
    virtual float GetHeading() const;
};

// src: PC_PDB_2019 0x140023870
class HandleManager;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    unsigned int iHandle;  // guess

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}

    operator bool() const { return iHandle != 0; }
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern BSPointerHandle<Actor> DAT_1438cce04;  // an empty handle (guess)

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>, 16 bytes; member names are guesses)
// An actor known either by a cached pointer or, when there is none, by its handle.
template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;                 // +00
    BSPointerHandle<T> hObject; // +08

    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject)
    {
    }
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>, 16 bytes; member names are guesses)
// The object of a CombatHandlePtrProxy; a reference is held only when it was looked up through the handle.
template <class T>
class CombatHandlePtr
{
public:
    NiPointer<T> spObject;  // +00
    T* pObject;             // +08

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject)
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
};

class CombatController;

class CombatController
{
    unsigned char unk00[0x68];
public:
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    unsigned char unk70[0x108];
    Actor* pCachedAttacker;
    Actor* pCachedTarget;

};

// src: reasoned names for the controller used by the active behavior thread
class CombatBehaviorController
{
    unsigned char unk00[0x68];

public:
    CombatController* pCombatController;
};

// src: PC_PDB_2019 0x1410c7be0
class CombatBehaviorThread
{
    unsigned char unk00[0x158];

public:
    CombatBehaviorController* pBehaviorController;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// src: PC_PDB_2019 BSPathingAvoidNode  (bspathfinding/bspathingavoidnode.h)
class BSPathingAvoidNode
{
public:
    enum AVOID_NODE_TYPE
    {
        kDefault = 0
    };

    BSPathingAvoidNode(const NiPoint3& arPoint, float afRadius, float afCost,
        AVOID_NODE_TYPE aeType)
        : Point1(arPoint), fRadius(afRadius), fCost(afCost), eType(aeType)
    {
    }

    NiPoint3 Point1;
    NiPoint3 Point2;
    float fRadius;
    float fCost;
    AVOID_NODE_TYPE eType;
};

// src: PC_PDB_2019 CombatFlagsT  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags = 0) : Flags(aFlags) { }

    T Flags;
};

// src: PC_PDB_2019 CombatObject / CombatPath  (game/ai/combat/combatpath.h)
class CombatObject : public NiRefObject
{
};

class CombatPath : public CombatObject
{
public:
    enum SPEED
    {
        kDefaultSpeed = 0
    };

    enum STATE
    {
        kInactive = 0
    };

    virtual void p010();
    virtual void p018();
    virtual void p020();
    virtual void p028();
    virtual void p030();
    virtual void Start();
    virtual void p040();
    virtual void p048();
    virtual void p050();
    virtual void p058();
    virtual void p060();
    virtual void p068();
    virtual void p070();
    virtual void p078();
    virtual void p080();
    virtual CombatPathingRequest* GetPathingRequest() const;
    virtual void p090();
    virtual void p098();
    virtual void p0a0();
    virtual void SetFlags(CombatFlagsT<__int64> aFlags);

    CombatPath(Actor* apActor, CombatFlagsT<__int64> aFlags);

    static float GetNormalizedSpeed(SPEED aeSpeed);

    void AddAvoidNode(const BSPathingAvoidNode& arNode);

private:
    BSPointerHandle<Actor> hActor;
    STATE eState;
    STATE eLastState;
    SPEED eSpeed;
    unsigned char unk20[0x18];
    int Flags;
};

// src: PC_PDB_2019 CombatPathingGoalPolicy  (game/ai/combat/combatpathingpolicy.h)
class CombatNavmeshSearch;

class CombatPathingGoalPolicy
{
public:
    CombatPathingGoalPolicy() : pSearch(0) { }

    CombatNavmeshSearch* pSearch;
};

// src: PC_PDB_2019 CombatPathingGoalPolicyWithdraw
class CombatPathingGoalPolicyWithdraw : public CombatPathingGoalPolicy
{
public:
    CombatPathingGoalPolicyWithdraw(const NiPoint3& arStartLocation, float afChargeDistance)
        : StartLocation(arStartLocation), fChargeDistance(afChargeDistance)
    {
    }

    NiPoint3 StartLocation;
    NiPoint3 GoalLocation;
    float fChargeDistance;
};

class CombatPathingSearchPolicy
{
public:
    CombatPathingSearchPolicy() : pSearch(0) { }

    CombatNavmeshSearch* pSearch;
};

// src: PC_PDB_2019 CombatPathingSearchPolicyStandard
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
    CombatPathingSearchPolicyStandard()
        : pRequest(0), bBackwardSearch(false), bLargeActor(false), bCanWalk(true),
          bCanSwim(false), bCanFloat(false)
    {
    }

    CombatPathingRequest* pRequest;
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// src: PC_PDB_2019 CombatPathingSearchPolicyWithdraw
class CombatPathingSearchPolicyWithdraw : public CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyWithdraw(float afGoalDirection) : fGoalDirection(afGoalDirection) { }

    float fGoalDirection;
};

template <class TGoal, class TSearch>
class CombatPathingRequestGeneric;

// src: PC_PDB_2019 CombatPathRequest  (game/ai/combat/combatpath.h)
template <class TRequest>
class CombatPathRequest
{
public:
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
};

// src: PC_PDB_2019 CombatPathRequestGeneric
template <class TGoal, class TSearch>
class CombatPathRequestGeneric
    : public CombatPathRequest<CombatPathingRequestGeneric<TGoal, TSearch> >
{
public:
    CombatPathRequestGeneric(const TGoal& arGoalData, const TSearch& arSearchData)
        : GoalData(arGoalData), SearchData(arSearchData)
    {
    }

    TGoal GoalData;
    TSearch SearchData;
};

// src: PC_PDB_2019 CombatPathDestinationLocation
class CombatPathDestination
{
};

class CombatPathDestinationLocation : public CombatPathDestination
{
public:
    CombatPathDestinationLocation(const BGSWorldLocation& arDestination, float afRadius)
        : fRadius(afRadius)
    {
        Destination = arDestination;
    }

    BGSWorldLocation Destination;
    float fRadius;
};

class CombatCoveredPath : public CombatPath
{
public:
    CombatCoveredPath(Actor* apActor, CombatFlagsT<__int64> aFlags);
};

template <class TBase>
class CombatSharedPathT : public TBase
{
public:
    CombatSharedPathT(Actor* apActor, CombatFlagsT<__int64> aFlags);
};

template <class TBase, class TRequest, class TDestination>
class CombatPathT : public TBase
{
public:
    // @f4-second-body 0x14085fdb0
    // (the same template body is also instantiated at 0x14085f350, 0x14085f6d0 and 0x14085fa40)
    CombatPathT(Actor* apActor, const TRequest& arRequest, const TDestination& arDestination,
        CombatFlagsT<__int64> aFlags)
        : TBase(apActor, aFlags), Request(arRequest), Destination(arDestination)
    {
    }

    static void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 0, false);
    }
    static void operator delete(void* apMemory)
    {
        MemoryManager::Instance().Deallocate(apMemory, false);
    }

    TRequest Request;
    TDestination Destination;
};

bool FUN_1411f96f0(Actor* apActor, CombatFlagsT<__int64> aFlags);

class CombatBehaviorWithdraw;

// src: PC_PDB_2019 0x1408574b0 (CombatPathUtilities::CreateCombatPath)
class CombatPathUtilities
{
public:
    template <class TGoal, class TSearch, class TDestination>
    static CombatPath* CreateGenericPath(Actor* apActor, const TGoal& arGoalData,
        const TSearch& arSearchData, const TDestination& arDestination, CombatFlagsT<__int64> aFlags)
    {
        return CreateCombatPath(apActor,
            CombatPathRequestGeneric<TGoal, TSearch>(arGoalData, arSearchData),
            arDestination, aFlags);
    }

protected:
    static bool CheckUseCoveredPath(Actor* apActor, CombatFlagsT<__int64> aFlags);

    // @f4-second-body 0x1408574b0
    template <class TRequest, class TDestination>
    static CombatPath* CreateCombatPath(Actor* apActor, const TRequest& arRequest,
        const TDestination& arDestination, CombatFlagsT<__int64> aFlags)
    {
        CombatPath* pPath;
        if (CheckUseCoveredPath(apActor, aFlags))
        {
            if (FUN_1411f96f0(apActor, aFlags))
                pPath = new CombatPathT<CombatSharedPathT<CombatCoveredPath>, TRequest, TDestination>(apActor, arRequest, arDestination, aFlags);
            else
                pPath = new CombatPathT<CombatCoveredPath, TRequest, TDestination>(apActor, arRequest, arDestination, aFlags);
        }
        else
        {
            if (FUN_1411f96f0(apActor, aFlags))
                pPath = new CombatPathT<CombatSharedPathT<CombatPath>, TRequest, TDestination>(apActor, arRequest, arDestination, aFlags);
            else
                pPath = new CombatPathT<CombatPath, TRequest, TDestination>(apActor, arRequest, arDestination, aFlags);
        }
        pPath->SetFlags(aFlags);
        return pPath;
    }
};

// src: PC_PDB_2019 MemoryManager



// src: PC_PDB_2019 CombatAimController  (game/ai/combat/combataimcontroller.h)
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
void* FUN_141b0efd0(void* apSelf, uint64_t auiSize, uint32_t auiAlignment, bool abAligned);
void FUN_141b0f450(char* apBuffer, unsigned int* apuiFence);

class CombatAimControllerBase : public NiRefObject
{
public:
    static void* operator new(size_t uiSize)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, uiSize, 0, false);
    }
};

class CombatAimController : public CombatAimControllerBase
{
public:
    enum PRIORITY
    {
        kPriorityDisable = 6
    };

    CombatController* pCombatController;
    NiPoint3 AimLocation;
    BSPointerHandle<TESObjectREFR> hTarget;
    int ePriority;
    int eCurrentPriority;
    unsigned int uiOwnerID;
    int Flags;
    unsigned int UpdateTimer;
};

// src: PC_PDB_2019 0x140ff4bc0
class CombatDisableAimController : public CombatAimController
{
public:
    CombatDisableAimController(CombatController* apCombatController, PRIORITY aePriority,
        CombatFlagsT<int> aFlags = 0);
};

class CombatDisableActionController;
class CombatBehaviorAction { };
class CombatNonSupportContactEvent;

template <class Context, class Action>
class CombatBehaviorContextChild : public Action
{
public:
    Context* GetContext() const;
};

class CombatBehaviorContextChargingMovement;

template <class Context>
class CombatBehaviorContextAction
    : public CombatBehaviorContextChild<Context, CombatBehaviorAction>
{
};

template <class Action, class Event>
class CombatBehaviorEventSink
{
};

// src: PC_PDB_2019 CombatAIFormulas
class CombatAIFormulas
{
public:
    static float CalcRelentDistance(Actor* aspattacker, Actor* apTarget);
};

float FUN_14123c610(Actor* aspattacker, Actor* apTarget);

extern const float DAT_142d79a04;
extern const float DAT_142c52e94;

// src: PC_PDB_2019 0x1408499f0
class CombatBehaviorWithdraw
    : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>,
      public CombatBehaviorEventSink<CombatBehaviorWithdraw, const CombatNonSupportContactEvent>
{
public:
    void Initialize();

private:
    CombatPath::SPEED eSpeed;
    CombatPath::SPEED eGoalSpeed;
    NiPointer<CombatPath> spPath;
    NiPointer<CombatAimController> spAimController;
    NiPointer<CombatDisableActionController> spDisableActionController;
    bool bRelentMode;
};

typedef CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw,
    CombatPathingSearchPolicyWithdraw> WithdrawPathRequest;

// src: PC_PDB_2019 0x1408499f0
void CombatBehaviorWithdraw::Initialize()
{
    CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(
        DAT_146a8c8f0->pBehaviorController->pCombatController->pCachedAttacker,
        DAT_146a8c8f0->pBehaviorController->pCombatController->hAttacker));
    CombatHandlePtr<Actor> sptarget(CombatHandlePtrProxy<Actor>(
        DAT_146a8c8f0->pBehaviorController->pCombatController->pCachedTarget,
        DAT_146a8c8f0->pBehaviorController->pCombatController->hTarget));

    float fDistance = FUN_14123c610(spattacker, sptarget);
    if (bRelentMode)
    {
        const float fRelentDistance = CombatAIFormulas::CalcRelentDistance(spattacker, sptarget);
        if (!(fDistance > fRelentDistance))
            fDistance = fRelentDistance;
    }

    CombatPathDestinationLocation destination(sptarget->GetWorldLocation(), DAT_142d79a04);

    spPath = CombatPathUtilities::CreateGenericPath(spattacker,
        CombatPathingGoalPolicyWithdraw(NiPoint3::ZERO, fDistance),
        CombatPathingSearchPolicyWithdraw(spattacker->GetHeading()),
        destination, eSpeed | 0x10000i64);

    spPath->AddAvoidNode(BSPathingAvoidNode(sptarget->Position, fDistance, DAT_142c52e94,
        BSPathingAvoidNode::kDefault));

    spPath->GetPathingRequest()->fSpeed = CombatPath::GetNormalizedSpeed(eGoalSpeed);
    spPath->Start();

    if (!bRelentMode)
    {
        spAimController = new CombatDisableAimController(
            DAT_146a8c8f0->pBehaviorController->pCombatController,
            CombatAimController::kPriorityDisable, 0);
    }
}
}   // namespace f4m_1408499f0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
