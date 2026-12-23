#include "f4_common.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include <intrin.h>

// src: PDB 1.10.155 for every type, member and local name below unless tagged otherwise

class BGSKeyword;
class TESObjectCELL;
class TESQuest;
class TESWorldSpace;
class BSPathingAvoidNodeArray;
class HandleManager;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > TESObjectREFRHandle;

extern float DAT_14371aaa8;   // fAIMarkerDestinationRadius
// Thread-local memory context id at .tls + 0x9c0.
extern __declspec(thread) int DAT_146a8c9c0;

// Sets the thread's memory context for the scope and restores it on exit.  // src: reasoned
struct MemoryContextScope
{
    int iSavedContext;
    explicit MemoryContextScope(int aiContext) : iSavedContext(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = iSavedContext; }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Q14: noalias on both overloads stands in for the body the game's compiler saw (the callee keeps no reference to the
    // smart pointer it fills).
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject);   // Q14: noalias
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject);   // Q14: noalias
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> REFRHandleManager;

// A NiPointer filled from a handle by its manager.
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    explicit BSPointerHandleSmartPointer(TESObjectREFRHandle& ahHandle) { Manager::GetSmartPointer(ahHandle, *this); }
    explicit BSPointerHandleSmartPointer(const TESObjectREFRHandle& ahHandle) { Manager::GetSmartPointer(ahHandle, *this); }
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr) { apPtr->IncRef(); }
    static void Release(T* apPtr)
    {
        if (apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template <class T, template <class> class RefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            RefCount<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld)
            RefCount<T>::Release(pOld);
    }
    const BSTSmartPointer& operator=(T* apPtr);
    template <class U>
    BSTSmartPointer& operator=(const BSTSmartPointer<U, RefCount>& arPointer)
    {
        T* pOld = pPtr;
        if (arPointer.pPtr)
            RefCount<U>::Acquire(arPointer.pPtr);
        pPtr = arPointer.pPtr;
        if (pOld)
            RefCount<T>::Release(pOld);
        return *this;
    }
    void Reset()
    {
        T* pOld = pPtr;
        if (pOld)
        {
            pPtr = nullptr;
            RefCount<T>::Release(pOld);
        }
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount;
};

class BSNavmeshInfo;
class BSPathingCell;

struct BSPathingLocation
{
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;

    // Sets and clears bits of the client data.  // src: reasoned
    void SetClientData(unsigned char auiSet, unsigned char auiClear)
    {
        uiClientData &= ~auiClear;
        uiClientData |= auiSet;
    }
};

struct BSPathingStart
{
    BSPathingLocation Location;
    float Tangent;
};

struct BSPathingGoal
{
    // Aims the goal at a heading instead of a point.  // src: reasoned
    void SetTargetAngle(float afAngle)
    {
        Location.SetClientData(4, 8);
        TargetPoint.x = afAngle;
        fTargetAngleTolerance = 0.0f;
    }

    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

struct BSPathingSearchParameters
{
    float fPreferredCostFactor;
    float fTangentSmoothingFactor;
    unsigned short uiRetryCount;
    unsigned short uiFlags;
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    BSPathingStart Start;   // 0x10
    BSPathingGoal Goal;   // 0x48
    unsigned char Restrictions[0x18];   // 0x98
    BSPathingSearchParameters SearchParameters;   // 0xb0
    unsigned char padRest[0x84];
};
typedef BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> BSPathingRequestPtr;

class PathingRequest : public BSPathingRequest
{
public:
    PathingRequest();
};

enum LANDING_TYPE
{
    LANDING_TYPE_DEFAULT = 0
};

class PathingRequestFlyLand : public PathingRequest
{
public:
    PathingRequestFlyLand();

    TESObjectREFRHandle hRef;   // 0x140 (PathingRequestFly)
    unsigned char padFly[0x1c];
    TESObjectREFRHandle hLandingRef;   // 0x160
    NiPoint3 GroundLocation;   // 0x164
    LANDING_TYPE eLandingType;   // 0x170
    unsigned char padLand[0xc];
};

enum FLY_STATE
{
    FLY_STATE_NONE = 0,
    FLY_STATE_TAKEOFF = 1,
    FLY_STATE_CRUISING = 2,
    FLY_STATE_HOVERING = 3,
    FLY_STATE_LANDING = 4,
    FLY_STATE_PERCHING = 5
};

enum SIT_SLEEP_STATE
{
    SIT_SLEEP_NORMAL = 0
};

// ActorState's virtual functions up to DoSetSitSleepState (slot 35).
class ActorStateInterface
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void DoSetSitSleepState(SIT_SLEEP_STATE aeState);
};

// IKeywordFormBase's virtual functions (slot 1 is HasKeyword).
class KeywordFormInterface
{
public:
    virtual ~KeywordFormInterface();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const void* apInstanceData) const;
};

class AIProcess
{
public:
    TESObjectREFRHandle FUN_140e75370() const;   // AIProcess::GetCurrentFurniture
};

bool FUN_14047c9a0(const TESObjectREFR* apRef);   // TESObjectREFR::IsFurniture
bool FUN_14047c9d0(const TESObjectREFR* apRef);   // TESObjectREFR::IsPerch
float FUN_14040f6f0(const TESObjectREFR* apRef, const TESObjectREFR* apOther, bool abIgnoreZ, bool abUseRadius, bool abCheckWorldspace);   // TESObjectREFR::GetDistanceSqFromReference
TESWorldSpace* FUN_14040f290(TESObjectREFR* apRef);   // TESObjectREFR::GetWorldSpace
TESObjectREFRHandle* FUN_140411410(TESObjectREFR* apRef, TESObjectREFRHandle* ahResult);   // TESObjectREFR::GetHandle
bool FUN_140d71c70(const Actor* apActor);   // Actor::CanFly
bool FUN_140d71a40(const Actor* apActor);   // Actor::DoesFly
bool FUN_140db8230(Actor* apActor, FLY_STATE aeState);   // Actor::SetFlyState
bool FUN_140daf800(const Actor* apActor);   // Actor::IsPathing
void FUN_140dae8e0(const Actor* apActor, BSPathingRequestPtr& arRequest);   // Actor::GetCurrentPathingRequest
void FUN_140daf050(Actor* apActor, const BSPathingRequestPtr& arRequest, const NiPoint3& arLocation, TESObjectCELL* apCell,
                   TESWorldSpace* apWorldSpace, float afRadius, BSPathingAvoidNodeArray* apAvoidNodes, bool abFlag);   // Actor::BuildRequest
bool FUN_140dae310(Actor* apActor, const BSPathingRequestPtr& arRequest);   // Actor::SetPathfindingGoal
BGSKeyword* FUN_1401e29d0();   // PowerArmor::GetFurnitureKeyword

namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& arActor);
    void SwitchToPowerArmor(Actor& arActor, TESObjectREFR* apFurniture, bool abInstant);
}

// Form flag 0x800 (initially disabled).  // src: reasoned
inline bool IsInitiallyDisabled(const TESForm* apForm)
{
    return (apForm->iFormFlags >> 11) & 1;
}

struct AITargetContext
{
    TESObjectREFR* rUser;
    const TESQuest* pQuest;
};

class IAITarget
{
public:
    virtual ~IAITarget();
    virtual void* AllocateLocation(void* apContext) const;
    virtual void* GetAsPackageLocation() const;
    virtual bool IsRefAtLocation(void* apContext, TESObjectREFR* apRef) const;
    virtual TESObjectREFRHandle GetRefOrContainer(AITargetContext& arContext) const;
    virtual void* GetObjectA(AITargetContext& arContext) const;
    virtual unsigned int GetAcquireType() const;
    virtual bool IsValidTarget(AITargetContext& arContext, const TESObjectREFR* apRef) const;
};

struct BGSProcessParams
{
    Actor& rProcessingActor;
    const TESQuest* pQuest;
};

class IProcedureTreeExecState;

class BGSProcessContext
{
public:
    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class BGSProcedureActivateExecState;

class BGSProcedureSitSleepExecState
{
public:
    void ProcessLow(BGSProcessContext& arContext);

    void* vtable;
    IAITarget* pFurniture;   // 0x8
    BGSProcedureActivateExecState* pActivateExecState;   // 0x10
    BSPathingRequestPtr spPathRequest;   // 0x18
    bool bSleep;   // 0x20
    bool bIgnoreReservations;   // 0x21
};

// src: PC_PDB_2019 0x1407007c0
void BGSProcedureSitSleepExecState::ProcessLow(BGSProcessContext& arContext)
{
    Actor& rProcessingActor = arContext.rParams.rProcessingActor;
    if (pFurniture)
    {
        AITargetContext targContext;
        targContext.pQuest = arContext.rParams.pQuest;
        targContext.rUser = &rProcessingActor;
        BSPointerHandleSmartPointer<REFRHandleManager> spcurrentFurniture(rProcessingActor.pCurrentProcess->FUN_140e75370());
        if (!spcurrentFurniture || !pFurniture->IsValidTarget(targContext, spcurrentFurniture))
        {
            ActorState* pActorState = &rProcessingActor;
            reinterpret_cast<ActorStateInterface*>(pActorState)->DoSetSitSleepState(SIT_SLEEP_NORMAL);
            TESObjectREFRHandle hfurniture = pFurniture->GetRefOrContainer(targContext);
            BSPointerHandleSmartPointer<REFRHandleManager> spfurniture(hfurniture);
            if (spPathRequest.pPtr)
            {
                BSPathingRequestPtr spcurrentRequest;
                FUN_140dae8e0(&rProcessingActor, spcurrentRequest);
                if (spPathRequest.pPtr != spcurrentRequest.pPtr || !FUN_140daf800(&rProcessingActor))
                    spPathRequest.Reset();
            }
            if (spfurniture)
            {
                if (FUN_14047c9a0(spfurniture) && !spPathRequest.pPtr)
                {
                    float fRadius = DAT_14371aaa8;
                    if (FUN_14040f6f0(spfurniture, &rProcessingActor, false, false, true) > fRadius * fRadius)
                    {
                        MemoryContextScope memoryContext(74);
                        if (FUN_140d71c70(&rProcessingActor) && FUN_14047c9d0(spfurniture))
                        {
                            FUN_140db8230(&rProcessingActor, FLY_STATE_CRUISING);
                            BSTSmartPointer<PathingRequestFlyLand, BSTSmartPointerIntrusiveRefCount> spFlyLand(new PathingRequestFlyLand);
                            TESObjectREFRHandle hactor;
                            spFlyLand->hRef = *FUN_140411410(&rProcessingActor, &hactor);
                            spFlyLand->Goal.SetTargetAngle(spfurniture->data.Angle.z);
                            spFlyLand->eLandingType = LANDING_TYPE_DEFAULT;
                            TESObjectREFRHandle hlanding;
                            spFlyLand->hLandingRef = *FUN_140411410(spfurniture, &hlanding);
                            spPathRequest = spFlyLand;
                        }
                        else
                        {
                            spPathRequest = new PathingRequest;
                        }
                        TESObjectCELL* pParentCell = spfurniture->pParentCell;
                        FUN_140daf050(&rProcessingActor, spPathRequest, spfurniture->data.Location, pParentCell, FUN_14040f290(spfurniture), DAT_14371aaa8, nullptr, false);
                        spPathRequest->Goal.Location.SetClientData(1, 2);
                        spPathRequest->SearchParameters.uiFlags &= ~1;
                        FUN_140dae310(&rProcessingActor, spPathRequest);
                    }
                    else
                    {
                        if (FUN_140d71a40(&rProcessingActor) && FUN_14047c9d0(spfurniture))
                            FUN_140db8230(&rProcessingActor, FLY_STATE_PERCHING);
                        if (!PowerArmor::QActorInPowerArmor(rProcessingActor) && !IsInitiallyDisabled(spfurniture))
                        {
                            BGSKeyword* pFurnitureKeyword = FUN_1401e29d0();
                            IKeywordFormBase* pKeywordForm = spfurniture;
                            if (reinterpret_cast<KeywordFormInterface*>(pKeywordForm)->HasKeyword(pFurnitureKeyword, nullptr))
                                PowerArmor::SwitchToPowerArmor(rProcessingActor, spfurniture, false);
                        }
                    }
                }
            }
        }
    }
}
