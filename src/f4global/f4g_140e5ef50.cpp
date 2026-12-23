#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#include "Actor.h"
#include "AIProcess.h"
#include "BSPathingLocation.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include <intrin.h>
#include <math.h>

class Actor;
class BSPathingAvoidNodeArray;
class TESBoundObject : public TESForm {};
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

template <class T> class NiPointer {
  public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer &operator=(T *object) {
        if (m_pObject != object) {
            T *old = m_pObject;
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    operator T *() const { return m_pObject; }
    T *m_pObject;
};

enum SIT_SLEEP_STATE {
    SIT_SLEEP_NONE = 0,
    SIT_SLEEP_SITTING = 3,
    SIT_SLEEP_WAITING_FOR_GETUP = 7,
    SIT_SLEEP_COUNT = 9
};
struct HandleEntry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x14000ab60
bool FUN_14000ab60(ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

template <class T, template <class> class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
  public:
    BSTSmartPointer() : pPtr(nullptr) {}
    explicit BSTSmartPointer(T *p) : pPtr(p) {
        if (pPtr)
            _InterlockedIncrement(&pPtr->refCount);
    }
    ~BSTSmartPointer() {
        T *p = pPtr;
        if (p && !_InterlockedDecrement(&p->refCount))
            delete p;
    }
    T *pPtr;
};

extern BSPathingLocation &FUN_1424891f0(BSPathingLocation *self, const BSPathingLocation &arLoc);
extern void FUN_1424891c0(BSPathingLocation *self);

struct OwnedLocation : BSPathingLocation {
    ~OwnedLocation() { FUN_1424891c0(this); }
};

struct BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
    void SetLocation(const BSPathingLocation &arDestination) {
        unsigned char data = Location.uiClientData;
        FUN_1424891f0(&Location, arDestination);
        Location.uiClientData = data;
    }
};

struct BSPathingGoal {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

struct BSPathingActorAttributes {
    float fRadius;
    float fHeight;
    float fFloatHeight;
    void *spLockData;
    unsigned uiData;
    unsigned char ucTraversalFlags;
};

class __declspec(novtable) BSPathingRequest {
  public:
    virtual ~BSPathingRequest();
    long refCount;
    BSPathingStart Start;
    BSPathingGoal Goal;
    unsigned __int64 Restrictions[3];
    unsigned __int64 SearchParameters[2];
    BSPathingActorAttributes ActorAttributes;
    unsigned __int64 ActorAvoidanceParameters[4];
    void *spDefaultParameters;
    unsigned __int64 MeanderSettings[3];
    unsigned __int64 OptionalStartArray[3];
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

class __declspec(novtable) PathingRequest : public BSPathingRequest {
  public:
    ~PathingRequest();
};

class IValidateGoalFunctor {
  public:
    virtual ~IValidateGoalFunctor();
    long refCount;
};

class __declspec(novtable) PathingRequestClosePoint : public PathingRequest {
  public:
    PathingRequestClosePoint();
    BSTSmartPointer<IValidateGoalFunctor> spValidGoalFunc;
    OwnedLocation MinDistLoc;
    float fMinDistance;
    float fMaxDistance;
    bool bPreferredTrisOnly;
    bool NonPreferredTrisOnly;
    bool bStochastic;
    bool bSucceeded;
};

template <class T> class BSPathfindingTemporary : public T {
  public:
    BSPathfindingTemporary() { _InterlockedIncrement(&this->refCount); }
    virtual ~BSPathfindingTemporary() { _InterlockedDecrement(&this->refCount); }
};

class Pathing;
class TESDataHandler;
class PackageLocation;
class ActorMover;

class TESObjectCELL : public TESForm {
  public:
    char pad20[0x20];
    unsigned short sCellFlags;
    bool IsInterior() const { return (sCellFlags & 1) != 0; }
};

// ActorState slot 36 returns the state tested against sitting and sleeping.
struct ActorStateMethods {
    void *movementAndWeaponState[36];
    SIT_SLEEP_STATE (*DoGetSitSleepState)(const void *);
};
struct ActorStateView {
    unsigned char referenceAndMagicTarget[0x128];
    ActorStateMethods *pStateMethods;
};
// Slot 249 starts the get-up package before requesting a path.
struct ActorMethods {
    void *beforeInitiateGetUpPackage[249];
    void (*InitiateGetUpPackage)(Actor *);
};
static inline SIT_SLEEP_STATE GetSitSleepState(const Actor *apActor) {
    const ActorStateView *view = reinterpret_cast<const ActorStateView *>(apActor);
    return view->pStateMethods->DoGetSitSleepState(&view->pStateMethods);
}

struct PACKAGE_DATA {
    unsigned int iPackFlags;
    char cPackType;
    char cInterruptOverrideType;
    unsigned char ucMaxSpeed;
    unsigned short iFOBehaviorFlags;
    unsigned short iPackageSpecificFlags;
};

class TESPackage : public TESForm {
  public:
    virtual bool IsActorAtLocation(Actor *apActor, bool abIgnoreDistance, float afExtraRadius,
                                   bool abInFurniture);
    unsigned int GetLocationRadius(Actor *apActor);
    const NiPoint3 GetLocationCoord(Actor *apActor);
    PACKAGE_DATA PackData;
    char pad2c[0xc];
    PackageLocation *pPackLoc;
    char pad40[0x80];
    int ePROCEDURE_TYPE;
};

struct MiddleHighProcessData {
    char pad000[0x3a4];
    ObjectRefHandle hCurrentFurniture; // 0x3a4
    char pad3a8[0xd0];
    unsigned int iCurrentFurnitureMarkerId; // 0x478
};

struct HighProcessData {
    char pad000[0x398];
    float fDelayTimer; // 0x398
    char pad39c[0x8];
    float fEvaluateAcquireTimer; // 0x3a4
    char pad3a8[0x1c8];
    bool bGreetingFlag; // 0x570
};

extern TESPackage *FUN_140e2a710(AIProcess *self);                      // AIProcess::GetPackageThatIsRunning
extern void FUN_140e2a800(AIProcess *self, Actor *apActor, int ainumb); // AIProcess::AddToProcedureIndexRunning
extern TESBoundObject *FUN_140d8e180(const Actor *self);                // Actor::GetBestFoodItem
extern void FUN_140e2a1f0(AIProcess *self, bool abValue);               // AIProcess::SetCurrentActionComplete
extern TESObjectREFR *FUN_140726700(const PackageLocation *self);       // PackageLocation::GetLocReference
extern TESObjectCELL *FUN_1407270d0(const PackageLocation *self,
                                    Actor &arActor); // PackageLocation::GetAsInteriorCell
extern TESPackage *FUN_140e72bb0(AIProcess *self);   // AIProcess::GetRunOncePackage
extern bool FUN_140daea10(Actor *self, float afTargetAngle, float afAngleTolerance); // Actor::RequestRotate
extern bool FUN_140daf7c0(const Actor *self);                                        // Actor::IsPathingComplete
extern void FUN_140e3bc40(AIProcess *self, Actor *apActor, int emovemode,
                          bool abCheckAlwaysRun);       // AIProcess::SetActorsAnimation
extern bool FUN_140f209f0(const ActorMover *self);      // ActorMover::IsPathingComplete
extern void FUN_140e2a770(AIProcess *self, int ainumb); // AIProcess::SetProcedureIndexRunning
extern float FUN_14040f5b0(const TESObjectREFR *self,
                           const NiPoint3 &aPt); // TESObjectREFR::GetDistanceSqFromPoint
extern void FUN_140768e70(Pathing *self, const BSTSmartPointer<PathingRequestClosePoint> &aspRequest,
                          NiPoint3 *apRetPt);                   // Pathing::FindClosePoint
extern TESWorldSpace *FUN_14040f290(const TESObjectREFR *self); // TESObjectREFR::GetWorldSpace
extern TESObjectCELL *FUN_140113420(TESDataHandler *self, float afX, float afY, TESWorldSpace *apWorldSpace,
                                    bool abCreateCell);      // TESDataHandler::GetCellFromWorldCoord
extern bool FUN_140d79b00(Actor *self, bool abIncludeMount); // Actor::IsInSittingSleepingState
extern bool FUN_140dae3f0(Actor *self, const NiPoint3 &aGoalLocation, TESObjectCELL *apCell,
                          TESWorldSpace *apWorldSpace, float afTargetRadius,
                          BSPathingAvoidNodeArray *apAvoidNodes); // Actor::SetPathfindingGoal
extern int FUN_140d7a580(Actor *self);                            // Actor::GetActorBaseEnergyLevel
extern float FUN_14065d510(int aiEngergyLevel);                   // AiFormulas::ComputeTimeTillNextWander
extern bool FUN_14047bc70(TESObjectREFR *self, unsigned int aiMarkerIndex,
                          bool abIgnoreReservations); // TESObjectREFR::GetMarkerUsed
extern void FUN_140e6fbc0(AIProcess *self, Actor &arActor,
                          SIT_SLEEP_STATE aNewState); // AIProcess::ClearFurniture

// MakePathingLocation takes the return buffer after the receiver. OwnedLocation
// releases that buffer's contents immediately after SetLocation copies them.
extern BSPathingLocation *FUN_140768690(Pathing *self, BSPathingLocation *out, const NiPoint3 &arLocation,
                                        TESObjectCELL *apCell);

extern Pathing *DAT_1458cd038;        // Pathing singleton
extern TESDataHandler *DAT_1458cf080; // TESDataHandler singleton
extern float DAT_145b5b6d0;           // seconds since the last frame
extern float DAT_14371c2c0;           // rotate tolerance in degrees

static inline float GetDistance(const NiPoint3 &arA, const NiPoint3 &arB) {
    float fx = arA.x - arB.x;
    float fy = arA.y - arB.y;
    float fz = arA.z - arB.z;
    return sqrtf(fy * fy + fx * fx + fz * fz);
}

static __forceinline void FindWanderPoint(TESObjectCELL *apCell, const NiPoint3 &arCenter, float afRadius,
                                          NiPoint3 &arPoint) {
    BSPathfindingTemporary<PathingRequestClosePoint> closePointRequest;
    {
        OwnedLocation location;
        closePointRequest.Start.SetLocation(*FUN_140768690(DAT_1458cd038, &location, arCenter, apCell));
    }

    float fMinDistance = 32.0f;
    float fScaledRadius = afRadius * 0.75f;
    if (!(fScaledRadius > fMinDistance))
        fMinDistance = fScaledRadius;
    closePointRequest.fMinDistance = fMinDistance;
    closePointRequest.fMaxDistance = afRadius;
    FUN_140768e70(DAT_1458cd038, BSTSmartPointer<PathingRequestClosePoint>(&closePointRequest), &arPoint);
}

// AIProcess::ProcessWander_High receives the process first. The shared class declares only fields.
// src: PC_PDB_2019 0x140e5ef50
void ProcessWander_High(AIProcess *self, Actor *apActor, const NiPoint3 *apCenter, float afRadius) {
    if (self->pHigh->bGreetingFlag)
        return;

    bool bCheckLocation = true;
    bool bInteriorCell = false;
    TESPackage *pPackage = FUN_140e2a710(self);
    float fRadius = afRadius > 0.0f ? afRadius : static_cast<float>(pPackage->GetLocationRadius(apActor));

    bool bWandering = true;
    SIT_SLEEP_STATE iSitSleepState = GetSitSleepState(apActor);
    if (pPackage->ePROCEDURE_TYPE != 1) {
        bWandering = false;
        switch (pPackage->PackData.cPackType) {
        case 0:
        case 17:
            if (!pPackage->IsActorAtLocation(apActor, false, -1.0f, false)) {
                FUN_140e2a800(self, apActor, -2);
                return;
            }
            break;
        case 3: {
            TESBoundObject *pFood = FUN_140d8e180(apActor);
            if (!pPackage->IsActorAtLocation(apActor, false, -1.0f, false)) {
                FUN_140e2a800(self, apActor, -2);
                return;
            }
            if (pFood) {
                if (iSitSleepState == SIT_SLEEP_SITTING) {
                    self->pItemBeingUsed = pFood;
                    FUN_140e2a1f0(self, true);
                    FUN_140e2a800(self, apActor, -1);
                    return;
                }
                FUN_140e2a800(self, apActor, -1);
                return;
            }
            if (iSitSleepState == SIT_SLEEP_SITTING)
                return;
            break;
        }
        case 4:
            if (!pPackage->IsActorAtLocation(apActor, false, -1.0f, false)) {
                FUN_140e2a800(self, apActor, -2);
                return;
            }
            if (iSitSleepState == SIT_SLEEP_WAITING_FOR_GETUP) {
                FUN_140e2a800(self, apActor, -1);
                return;
            }
            break;
        case 12:
        case 14:
            bWandering = true;
            bCheckLocation = false;
            break;
        }
    }

    TESObjectREFR *pTarget = 0;
    NiPoint3 pPackPoint = pPackage->GetLocationCoord(apActor);
    PackageLocation *pLocation = pPackage->pPackLoc;
    NiPointer<TESObjectREFR> spcurrentFurniture;
    FUN_14000ab60(self->hGenericLocation, spcurrentFurniture);
    if (pLocation) {
        pTarget = FUN_140726700(pLocation);
        if (!pTarget) {
            if (FUN_1407270d0(pLocation, *apActor)) {
                bInteriorCell = true;
                pPackPoint = apActor->data.Location;
            }
            pTarget = spcurrentFurniture;
        }
    }
    TESObjectREFR *pFurniture = spcurrentFurniture;
    if (pFurniture) {
        if (!FUN_140e72bb0(self))
            pTarget = pFurniture;
    }
    if (apCenter)
        pPackPoint = *apCenter;

    if (fRadius < 60.0f && bWandering && !bInteriorCell && bCheckLocation) {
        if (!pPackage->IsActorAtLocation(apActor, false, -1.0f, false)) {
            FUN_140e2a800(self, apActor, -1);
        } else if (pTarget && pTarget->data.pObjectReference->IsHeadingMarker()) {
            FUN_140daea10(apActor, pTarget->data.Angle.z,
                          DAT_14371c2c0 * 0.017453292f); // Convert degrees to radians.
        }
        return;
    }
    if (!bWandering && bCheckLocation) {
        if (self->pHigh->fEvaluateAcquireTimer <= 0.0f && FUN_140daf7c0(apActor)) {
            FUN_140e2a800(self, apActor, -1);
            self->pHigh->fEvaluateAcquireTimer = 20.0f;
            return;
        }
        self->pHigh->fEvaluateAcquireTimer -= DAT_145b5b6d0;
    }

    if (!FUN_140daf7c0(apActor)) {
        FUN_140e3bc40(self, apActor, 0x41, true);
        return;
    }

    if (FUN_140f209f0(apActor->pActorMover) &&
        (iSitSleepState == SIT_SLEEP_NONE || iSitSleepState == SIT_SLEEP_SITTING ||
         iSitSleepState == SIT_SLEEP_WAITING_FOR_GETUP)) {
        TESObjectCELL *pCell = apActor->pParentCell;
        NiPoint3 pointB = apActor->data.Location;
        float fDistance = GetDistance(pPackPoint, pointB);
        if (!(fDistance > 1e-06f))
            fDistance = 0.0f;
        if (fRadius + 250.0f < fDistance && bCheckLocation) {
            FUN_140e2a770(self, 0);
            return;
        }
        if (pCell->IsInterior()) {
            if (bInteriorCell)
                fRadius = 800.0f;
            if (!(FUN_14040f5b0(apActor, pointB) > 400.0f)) {
                FindWanderPoint(pCell, pPackPoint, fRadius, pointB);
            }
        } else {
            TESDataHandler *pDataHandler = DAT_1458cf080;
            TESObjectCELL *pCenterCell =
                FUN_140113420(pDataHandler, pPackPoint.x, pPackPoint.y, FUN_14040f290(apActor), false);
            if (pCenterCell) {
                FindWanderPoint(pCenterCell, pPackPoint, fRadius, pointB);
            }
        }

        if (!(FUN_14040f5b0(apActor, pointB) > 25.0f))
            self->pHigh->fDelayTimer = 0.0f;
        if (self->pHigh->fDelayTimer > 10.0f) {
            self->pHigh->fDelayTimer -= DAT_145b5b6d0;
            return;
        }
        if (!apActor->pParentCell->IsInterior()) {
            if ((pointB - pPackPoint).Length() > fRadius) {
                BSPathfindingTemporary<PathingRequestClosePoint> closePointRequest;
                {
                    OwnedLocation location;
                    closePointRequest.Start.SetLocation(
                        *FUN_140768690(DAT_1458cd038, &location, pPackPoint, apActor->pParentCell));
                }
                closePointRequest.fMinDistance = fRadius * 0.5f;
                closePointRequest.fMaxDistance = fRadius;
                FUN_140768e70(DAT_1458cd038, BSTSmartPointer<PathingRequestClosePoint>(&closePointRequest),
                              &pointB);
            }
            // The exterior branch goes straight to the goal for a standing actor.
            // The interior branch always checks the sitting or sleeping state.
            if (iSitSleepState == SIT_SLEEP_NONE)
                goto setGoal;
        }
        if (!FUN_140d79b00(apActor, false))
            return;
        (*reinterpret_cast<ActorMethods **>(apActor))->InitiateGetUpPackage(apActor);
    setGoal:
        TESObjectCELL *pGoalCell = apActor->pParentCell;
        if (FUN_140dae3f0(apActor, pointB, pGoalCell, FUN_14040f290(apActor), 50.0f, 0)) {
            if (FUN_14040f5b0(apActor, pointB) < 2500.0f)
                self->pHigh->fDelayTimer = 0.0f;
            else
                self->pHigh->fDelayTimer = FUN_14065d510(FUN_140d7a580(apActor));
        }
        return;
    }

    if (!FUN_140daf7c0(apActor)) {
        NiPointer<TESObjectREFR> spgeneric;
        FUN_14000ab60(self->pMiddleHigh->hCurrentFurniture, spgeneric);
        if (spgeneric && FUN_14047bc70(spgeneric, self->pMiddleHigh->iCurrentFurnitureMarkerId, true)) {
            self->pHigh->fDelayTimer = 0.0f;
            FUN_140e6fbc0(self, *apActor, SIT_SLEEP_COUNT);
        } else {
            FUN_140e3bc40(self, apActor, 0x41, true);
        }
    }
}
