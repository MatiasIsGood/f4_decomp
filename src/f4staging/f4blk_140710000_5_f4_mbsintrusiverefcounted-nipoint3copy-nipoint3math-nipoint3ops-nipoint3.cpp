// src/f4staging/f4blk_140710000_5_f4_mbsintrusiverefcounted-nipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "Actor.h"
#include "AIProcess.h"
#include "BSPathingLocation.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <math.h>

// @f4 0x140715650
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("VF1")
namespace f4m_140715650 {
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

#define VF1(n) virtual void vf##n();

class TESWorldSpace;
class BSPathingAvoidNodeArray;

template <class T, template <class> class Policy> class BSTSmartPointer {
  public:
    T *pPtr;
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T *apObject) : pPtr(apObject) {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long *>(&pPtr->uiRefCount));
    }
    template <class U> BSTSmartPointer(const BSTSmartPointer<U, Policy> &other) : pPtr(other.pPtr) {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long *>(&pPtr->uiRefCount));
    }
    ~BSTSmartPointer() {
        T *old = pPtr;
        if (old && old->DecRef() == 0)
            delete old;
    }
    void Reset() {
        T *old = pPtr;
        if (old) {
            pPtr = 0;
            if (old->DecRef() == 0)
                delete old;
        }
    }
    template <class U> BSTSmartPointer &operator=(const BSTSmartPointer<U, Policy> &other) {
        T *old = pPtr;
        if (other.pPtr)
            _InterlockedIncrement(reinterpret_cast<long *>(&other.pPtr->uiRefCount));
        pPtr = other.pPtr;
        if (old && old->DecRef() == 0)
            delete old;
        return *this;
    }
    const BSTSmartPointer &operator=(T *apRhs);
    T *operator->() const { return pPtr; }
};

extern BSPathingLocation &FUN_1424891f0(BSPathingLocation *self, const BSPathingLocation &arLoc);
extern void FUN_1424891c0(BSPathingLocation *self);

class BSPathingGoal {
  public:
    void SetPointToFace(const NiPoint3 &arPoint, float afTolerance);
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
};
struct BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
    void SetLocation(const BSPathingLocation &arLocation) {
        unsigned char clientData = Location.uiClientData;
        FUN_1424891f0(&Location, arLocation);
        Location.uiClientData = clientData;
    }
};
struct BSPathingActorAttributes {
    char pad00[0x1c];
    unsigned char ucTraversalFlags;
    char pad1D[3];
};
class BSPathingRequest : public BSIntrusiveRefCounted {
  public:
    virtual ~BSPathingRequest();
    virtual unsigned GetType() const;
    BSPathingStart Start;
    BSPathingGoal Goal;
    char pad98[0xc0 - 0x98];
    BSPathingActorAttributes ActorAttributes;
    char padE0[0x140 - 0xe0];
    void SetRadiusMode(bool soft) {
        unsigned char &flags = Goal.Location.uiClientData;
        if (soft) {
            flags &= 0xfd;
            flags |= 1;
        } else {
            flags &= 0xfe;
            flags |= 2;
        }
    }
};

void *AllocateDefaultAlignedBytes(size_t size);

static_assert(offsetof(BSPathingRequest, Start) == 0x10, "start");
static_assert(offsetof(BSPathingRequest, Goal) == 0x48, "goal");
class PathingRequest : public BSPathingRequest {
  public:
    PathingRequest();
    virtual ~PathingRequest();
    static void *operator new(size_t bytes) { return AllocateDefaultAlignedBytes(bytes); }
};
static_assert(sizeof(PathingRequest) == 0x140, "request size");
class PathingRequestClosePoint : public PathingRequest {
  public:
    PathingRequestClosePoint();
    char pad140[8];
    BSPathingLocation MinDistLoc;
    float fMinDistance;
    float fMaxDistance;
    bool bPreferredTrisOnly;
    bool NonPreferredTrisOnly;
    bool bStochastic;
    bool bSucceeded;
    char pad184[4];
};
static_assert(sizeof(PathingRequestClosePoint) == 0x188, "close point size");
extern unsigned FUN_14078e840();
extern bool FUN_140daf800(const Actor *self);
// The returned pointer is compared with the current request and released through its virtual destructor.
extern bool FUN_140dae8e0(const Actor *self,
                          BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> &aspRetPathingRequest);

class IAIWorldLocation {
  public:
    virtual ~IAIWorldLocation();
    VF1(1) VF1(2) virtual bool IsWithin(Actor *apActor) const;
    VF1(4) VF1(5) VF1(6) virtual const NiPoint3 &GetLocation() const;
    virtual TESObjectCELL *GetCell() const;
    virtual TESWorldSpace *GetWorldSpace() const;
    virtual float GetMaxRadius() const;
    virtual float GetRadius() const;
    VF1(12) VF1(13) VF1(14) VF1(15) VF1(16) VF1(17) VF1(18) virtual bool IsValid() const;
};

// The sitting branch calls the primary virtual slot at 0x7c8.
struct ActorDispatch {
    void (*other[249])();
    void (*onSitting)(Actor *);
};
extern bool FUN_140d79b00(Actor *self, bool abIncludeMount);
// The request argument points to the converted smart pointer in the caller.
extern void FUN_140daf050(Actor *self,
                          const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &aspRequest,
                          class NiPoint3 const &aGoalLocation, class TESObjectCELL *apCell,
                          class TESWorldSpace *apWorldSpace, float afTargetRadius,
                          class BSPathingAvoidNodeArray *apAvoidNodes, bool bWalkingExitsOnly);
// The goal call likewise takes the address of a temporary smart pointer.
extern bool
FUN_140dae310(Actor *self,
              const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &aspPathingRequest);
extern int FUN_140d7a580(Actor *self);
extern float FUN_140410b80(TESObjectREFR const *self);
extern bool FUN_140d719a0(Actor const *self);
extern class TESWorldSpace *FUN_14040f290(TESObjectREFR const *self);
extern unsigned char FUN_140d71b70(Actor const *self);
extern bool FUN_140d71b30(Actor const *self);
extern void FUN_140e3bc40(AIProcess *self, class Actor *apActor, int emovemode, bool abCheckAlwaysRun);

class AiFormulas {
  public:
    static float ComputeTimeTillNextWander(int aiEngergyLevel);
};
namespace BSRandom {
float Float(float aMin, float aMax);
float FloatNeg1To1();
float Float0To1();
} // namespace BSRandom
class BGSAIOperationsMeter {
  public:
    bool CheckAndLogPermissionForPathing();
};
class TES {
  public:
    float GetWaterHeight(const NiPoint3 &arPos);
};
class Pathing;
// Both calls pass the return buffer after the object. The location assignment consumes its returned address.
extern BSPathingLocation *FUN_140768700(Pathing *self, BSPathingLocation *result, const NiPoint3 &arLocation,
                                        TESObjectREFR *apRef);
// This overload also forwards the address returned in the result register.
extern BSPathingLocation *FUN_140768570(Pathing *self, BSPathingLocation *result, const Actor *apActor);

struct BGSProcessParams {
    Actor &rProcessingActor;
};
class BGSProcessContext {
  public:
    BGSProcessParams &rParams;
};

class BGSProcedureBase {
  public:
    static bool MountOrDismountHorse(BGSProcessContext &arContext, bool abMount);
};

class BGSProcedureWanderExecState {
  protected:
    virtual ~BGSProcedureWanderExecState();
    void ProcessHigh(BGSProcessContext &arContext, bool abRideHorse);
    const IAIWorldLocation *pLocation;
    AITimeStamp fDelayTimer;
    float fMinDist;
    int FramesWaitedForSuccess;
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;
    bool bPreferredOnly;
};

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct ScopedMemoryTag {
    unsigned saved;
    ScopedMemoryTag() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x4a; }
    ~ScopedMemoryTag() { DAT_146a8c9c0 = saved; }
};
static inline float NiMax(float afA, float afB) {
    return afA > afB ? afA : afB;
}
extern float DAT_14371b438;
extern float DAT_145ac7a08;
extern int DAT_143742998;
extern BGSAIOperationsMeter *DAT_145a01710;
extern TES *DAT_145aa4288;
extern Pathing *DAT_1458cd038;

// src: PC_PDB_2019 0x140715650
void BGSProcedureWanderExecState::ProcessHigh(BGSProcessContext &arContext, bool abRideHorse) {
    Actor *pActor = &arContext.rParams.rProcessingActor;
    AIProcess *pProcess = pActor->pCurrentProcess;
    if (!pProcess || !pLocation || !pLocation->IsValid())
        return;
    float fRadius = NiMax(pLocation->GetRadius(), DAT_14371b438);
    const NiPoint3 &center = pLocation->GetLocation();
    bool bSitting = FUN_140d79b00(pActor, false);
    bool bClosePoint = spPathRequest.pPtr && spPathRequest->GetType() == FUN_14078e840();
    bool bPathing = !bClosePoint && FUN_140daf800(pActor);
    if (bPathing) {
        BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spactorCurrentRequest;
        FUN_140dae8e0(pActor, spactorCurrentRequest);
        if (spPathRequest.pPtr != spactorCurrentRequest.pPtr) {
            spPathRequest.Reset();
            bPathing = false;
            bClosePoint = false;
        }
    }
    if (bSitting) {
        (*reinterpret_cast<const ActorDispatch *const *>(pActor))->onSitting(pActor);
        return;
    }
    if (!bPathing) {
        if (!pLocation->IsWithin(pActor)) {
            if (BGSProcedureBase::MountOrDismountHorse(arContext, abRideHorse))
                return;
            ScopedMemoryTag tag;
            spPathRequest = new PathingRequest;
            {
                BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> request(spPathRequest);
                FUN_140daf050(pActor, request, pLocation->GetLocation(), pLocation->GetCell(),
                              pLocation->GetWorldSpace(), pLocation->GetRadius(), 0, false);
            }
            spPathRequest->SetRadiusMode(false);
            if (FUN_140dae310(pActor, spPathRequest))
                fDelayTimer.fTimeStamp =
                    AiFormulas::ComputeTimeTillNextWander(FUN_140d7a580(pActor)) + DAT_145ac7a08;
            return;
        }
        if (bClosePoint) {
            PathingRequestClosePoint *pClosePoint = static_cast<PathingRequestClosePoint *>(spPathRequest.pPtr);
            if (pClosePoint->bSucceeded) {
                FramesWaitedForSuccess = 0;
                NiPoint3 pointB(pClosePoint->Goal.Location.Location);
                bool bSwim = FUN_140410b80(pActor) > pActor->data.Location.z && FUN_140d719a0(pActor);
                if (BGSProcedureBase::MountOrDismountHorse(arContext, abRideHorse))
                    return;
                if (fDelayTimer.fTimeStamp - DAT_145ac7a08 > 0.0f)
                    return;
                if (!DAT_145a01710->CheckAndLogPermissionForPathing())
                    return;
                if (bSwim)
                    pointB.z = BSRandom::Float(DAT_145aa4288->GetWaterHeight(pointB), pointB.z);
                ScopedMemoryTag tag;
                spPathRequest = new PathingRequest;
                {
                    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> request(spPathRequest);
                    TESObjectCELL *pCell = pActor->pParentCell;
                    TESWorldSpace *pWorldSpace = FUN_14040f290(pActor);
                    FUN_140daf050(pActor, request, pointB, pCell, pWorldSpace, DAT_14371b438, 0, false);
                }
                spPathRequest->SetRadiusMode(true);
                NiPoint3 flatUnitToCenter = center - pointB;
                flatUnitToCenter.z = 0.0f;
                flatUnitToCenter.Unitize();
                NiPoint3 right(flatUnitToCenter.y, -flatUnitToCenter.x, 0.0f);
                float fAngle = BSRandom::FloatNeg1To1() * 0.25f * 3.1415927f;
                NiPoint3 rotated = flatUnitToCenter * cosf(fAngle) + right * sinf(fAngle);
                NiPoint3 goalPointToFace = rotated * BSRandom::Float0To1() * fRadius + center;
                spPathRequest->Goal.SetPointToFace(goalPointToFace, 1.17549435e-38f);
                if (FUN_140dae310(pActor, spPathRequest))
                    fDelayTimer.fTimeStamp =
                        (bSwim ? 1.0f : AiFormulas::ComputeTimeTillNextWander(FUN_140d7a580(pActor))) +
                        DAT_145ac7a08;
                return;
            }
            if (++FramesWaitedForSuccess <= DAT_143742998)
                return;
            PathingRequest *old = spPathRequest.pPtr;
            if (old) {
                spPathRequest.pPtr = 0;
                if (old->DecRef() == 0)
                    delete old;
            }
        }
        BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount> spRequest(
            new PathingRequestClosePoint);
        spRequest->ActorAttributes.ucTraversalFlags = FUN_140d71b70(pActor);
        {
            BSPathingLocation start;
            spRequest->Start.SetLocation(*FUN_140768700(DAT_1458cd038, &start, center, pActor));
            FUN_1424891c0(&start);
        }
        spRequest->Goal.Location.uiFlags |= 2;
        spRequest->fMinDistance = BSRandom::Float(fMinDist, fRadius * 2.0f);
        {
            BSPathingLocation location;
            FUN_1424891f0(&spRequest->MinDistLoc, *FUN_140768570(DAT_1458cd038, &location, pActor));
            FUN_1424891c0(&location);
        }
        spRequest->fMaxDistance = pLocation->GetMaxRadius();
        if (FramesWaitedForSuccess > DAT_143742998) {
            if (FUN_140d71b30(pActor)) {
                spRequest->bPreferredTrisOnly = false;
                spRequest->NonPreferredTrisOnly = true;
            } else {
                spRequest->bPreferredTrisOnly = bPreferredOnly;
                if (spRequest->bPreferredTrisOnly)
                    spRequest->NonPreferredTrisOnly = false;
            }
        }
        spRequest->bStochastic = true;
        FUN_140dae310(pActor, spRequest);
        spPathRequest = spRequest;
        FramesWaitedForSuccess = 0;
    } else {
        FUN_140e3bc40(pProcess, pActor, 0x41, true);
    }
}
}   // namespace f4m_140715650
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("VF1")
