// src/f4staging/f4blk_142500000_8_f5_mbsfixedstring-nipoint3a-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"
#include "BSTArray_inst.h"
#include "IMovementState.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include <float.h>
#include <intrin.h>
#include <math.h>
#include <xmmintrin.h>

// @f4 0x142508bc0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_142508bc0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

extern const BSFixedString DAT_146594690;
extern const BSFixedString DAT_146594890;
extern const BSFixedString DAT_1465948e0;
extern bool DAT_1438a6120;
extern float DAT_1438a60f0;
extern float DAT_1465948c4;
extern const NiPoint3 DAT_1438487e0;
extern const __m128 DAT_142c4a520;

// Our wrapper name: 16-byte aligned wrapper over kit NiPoint3A (kit NiPoint3A lacks align(16) and a 16-byte copy ctor).
// Q14: _mm_load_ps/_mm_store_ps on &x reproduces the game's 16-byte stack spills and non-merged stack slots.
struct __declspec(align(16)) AlignedPoint : public NiPoint3A {
    AlignedPoint() {}
    AlignedPoint(const NiPoint3 &pt) : NiPoint3A(pt) {}
    AlignedPoint(const NiPoint3A &pt) { _mm_store_ps(&x, _mm_load_ps(&pt.x)); }
    AlignedPoint(const AlignedPoint &pt) { _mm_store_ps(&x, _mm_load_ps(&pt.x)); }
    AlignedPoint(const __m128 &v) { _mm_store_ps(&x, v); }
    __m128 Load() const { return _mm_load_ps(&x); }
    AlignedPoint operator-(const AlignedPoint &pt) const { return AlignedPoint(_mm_sub_ps(Load(), pt.Load())); }
    const AlignedPoint &operator=(const NiPoint3 &pt) {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }
    const AlignedPoint &operator=(const AlignedPoint &pt) {
        _mm_store_ps(&x, _mm_load_ps(&pt.x));
        return *this;
    }
};

class BSPathingNode;
class IMovementSelectIdle;
class IMovementQueryPathFollowing;
class MovementAgentPathFollowerStandard;

namespace Movement {
struct MaxSpeeds {
    float Speeds[7][4];
};
} // namespace Movement

class IMovementParameters : public BSIntrusiveRefCounted {
public:
    virtual ~IMovementParameters();
    virtual float GetSpeed() const;
    virtual float GetAcceleration() const;
    virtual float GetDeceleration() const;
};

// Our name for the IMovementState vtable view (kit IMovementState.h has unresolved_vfunc placeholders).
struct MovementStateVTable {
    virtual ~MovementStateVTable();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void GetMaxSpeeds(Movement::MaxSpeeds &arSpeeds) const; // +0x50
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual const IMovementParameters *GetDefaultParameters() const; // +0x98
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual bool IsSprinting() const; // +0xf8
};

struct BSPathingFaceTarget {
    int eType;
    NiPoint3 Point;
    float fAngle;
    float fAngleToleranceCCW;
    float fAngleToleranceCW;

    BSPathingFaceTarget()
        : eType(0), Point(DAT_1438487e0), fAngle(0.0f), fAngleToleranceCCW(FLT_MAX), fAngleToleranceCW(FLT_MAX) {}

    bool HasFaceTarget() const;
    void ComputeTargetAngle(const NiPoint3A &arSourceLocationC, const NiPoint3A &arSourceOrientationC,
                            const NiPoint3A &arActorLocationC, const NiPoint3A &arActorEulerC, NiPoint3 &arRetAngle,
                            bool abAllowRoll) const;
};

// Our name for the face-target query interface returned for DAT_146594890.
struct IMovementFaceTargetInterface {
    virtual ~IMovementFaceTargetInterface();
    virtual const BSPathingFaceTarget *GetFaceTarget() const; // +0x08
    virtual bool IsFaceTargetDone() const;                    // +0x10
};

struct IMovementControllerRegisterInterface {
    virtual ~IMovementControllerRegisterInterface();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void *GetInterface(const BSFixedString &arName) const; // +0x18
};

struct __declspec(align(16)) CurrentMovementData {
    AlignedPoint MovementSpeed;
    AlignedPoint RotationSpeed;
};

struct __declspec(align(16)) DesiredMovementData {
    AlignedPoint Position;
    AlignedPoint Orientation;
    AlignedPoint MovementSpeed;
    AlignedPoint RotationSpeed;
};

struct __declspec(align(16)) IdleSelectionMovementData {
    int eType;
    CurrentMovementData CurrentMovement;
    DesiredMovementData DesiredMovement;
    Movement::MaxSpeeds Speeds;
    bool bRequestQuickTurn;

    IdleSelectionMovementData();
};

struct __declspec(align(16)) IdleMovementData {
    AlignedPoint Translation;
    AlignedPoint Rotation;
    AlignedPoint StartVelocity;
    AlignedPoint EndVelocity;
    AlignedPoint StartRotSpeed;
    AlignedPoint EndRotSpeed;
    AlignedPoint AverageRotSpeed;
    AlignedPoint TranslationUntilAllowRotation;
    AlignedPoint VelocityAtAllowRotation;
    AlignedPoint RotSpeedAtAllowRotation;
    float fDuration;
    float fTweenStart;
    float fTweenEnd;
    float fRotationTweenStart;
    float fRotationTweenEnd;
    float SyncAnimTimes[4];
    bool bUsesAllowRotation;

    IdleMovementData();
    IdleMovementData &operator=(const IdleMovementData &rhs);
};

struct __declspec(align(16)) IdleResultMovementData {
    IdleMovementData MovementData;
    BSFixedString DynamicAnimationFilename;
    unsigned int IdleFormID;

    IdleResultMovementData() : IdleFormID(0) {}
    IdleResultMovementData &operator=(const IdleResultMovementData &rhs) {
        MovementData = rhs.MovementData;
        DynamicAnimationFilename = rhs.DynamicAnimationFilename;
        IdleFormID = rhs.IdleFormID;
        return *this;
    }
};

class MovementCorrection {
public:
    int eCorrectionType;
    NiPoint3 Parameters[10];
    float fCorrectionStartTime;
    float fCorrectionEndTime;
    float fCorrectionStartRotateTime;
    float fCorrectionEndRotateTime;
    float fTotalTime;
};

class PathIdleData : public BSIntrusiveRefCounted {
public:
    MovementCorrection Correction;
    IdleResultMovementData IdleData;
    float StrafingZAngle;
    bool UsingGoalAngle;
    bool StrafingIdle;

    PathIdleData();
};

template <class T> struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T *apPtr);
};

// Our name for the intrusive smart pointer wrapper (BSTSmartPointer is already forward-declared via BSPathingLocation.h).
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSPathSmartPointer {
public:
    T *pPtr;
    T *operator->() const { return pPtr; }
    operator T *() const { return pPtr; }
    BSPathSmartPointer &operator=(T *apNew) {
        T *pOld = pPtr;
        if (apNew != pOld) {
            if (apNew)
                _InterlockedIncrement(reinterpret_cast<long *>(&apNew->uiRefCount));
            pPtr = apNew;
            RefCountPolicy<T>::Release(pOld);
        }
        return *this;
    }
};

class BSPathingGoal {
public:
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    BSIntrusiveRefCounted RefCount;
    char Start[56];
    BSPathingGoal Goal;
    char Middle[104];
    BSPathSmartPointer<IMovementParameters> spDefaultParameters;
    char Tail[48];
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    char VirtualNodes[136];
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;

    bool FindPointOnPath(float afCurrentParameter, float afDist, bool abForward, float &arfNewSplineT,
                         NiPoint3A &arNewPoint, float afTolerance) const;
    bool FindTangentOnPath(float afCurrentParameter, NiPoint3 &arReturnTangent) const;
    bool ComputeLocationFromParameter(float afCurrentSplineParameter, NiPoint3A &arOutLoc) const;
    float ComputeDistanceBetweenParameters(float afStartParameter, float afGoalParameter) const;
};

class __declspec(align(16)) MovementVector {
public:
    AlignedPoint EulerAngles;
    float fSpeed;

    // Q14: assigning fSpeed before EulerAngles in the body matches the game's store order in the retry block (+0x0a26..+0x0a37).
    MovementVector(const NiPoint3 &arEulerAngles, float afSpeed) {
        fSpeed = afSpeed;
        EulerAngles = arEulerAngles;
    }
};

namespace MovementUtils {
float DenormalizeSpeed(float afSpeedC, const Movement::MaxSpeeds &arCurrentMaxSpeedsC, bool abSprintingC);
float DenormalizeAcceleration(float afAcceleration, const Movement::MaxSpeeds &arCurrentMaxSpeeds);
bool ComputeTimeAndDistanceToStop(float afCurrentSpeed, float afDeceleration, float &arfOutTime,
                                  float &arfOutDistance);
void WrapEulerAngleVector(NiPoint3A &arAngleVector);
void ComputeDirectionFromEulerAngles(const NiPoint3 &aAngles, NiPoint3 &arOutDirection);
} // namespace MovementUtils

namespace MovementSelectIdleUtils {
bool PickLargeDeltaWithPathIdle(const IMovementState &arStateC, IMovementSelectIdle &arSelectIdleInterface,
                                const IMovementQueryPathFollowing &arPathFollowingInterfaceC,
                                const IdleSelectionMovementData &arMovementDataC, float afDeceleration,
                                float afDistanceToGoal, float afSpeedAtGoal, bool abCheckFinalHeadingC,
                                bool abCheckFinalMovementRotationC, IdleResultMovementData &arResultData);
}

class MovementAgent {
public:
    virtual ~MovementAgent();
    void *pMovementController;
    IMovementState *pMovementState;
    const MovementStateVTable &GetState() const {
        return *reinterpret_cast<const MovementStateVTable *>(pMovementState);
    }
};

class IMovementPlannerAgent {
public:
    virtual ~IMovementPlannerAgent();
};
class IMovementPathManagerAgent {
public:
    virtual ~IMovementPathManagerAgent();
};
class IMovementQueryPathFollowing {
public:
    virtual ~IMovementQueryPathFollowing();
};
class IMovementSetPathFollowing {
public:
    virtual ~IMovementSetPathFollowing();
};
class IMovementPlayIdleResult {
public:
    virtual ~IMovementPlayIdleResult();
};
class IMovementHandlerAgent {
public:
    virtual ~IMovementHandlerAgent();
};
class IMovementTweenerAgent {
public:
    virtual ~IMovementTweenerAgent();
};

class MovementAgentPathFollowerStandard : public MovementAgent,
                                          public IMovementPlannerAgent,
                                          public IMovementPathManagerAgent,
                                          public IMovementQueryPathFollowing,
                                          public IMovementSetPathFollowing,
                                          public IMovementPlayIdleResult,
                                          public IMovementHandlerAgent,
                                          public IMovementTweenerAgent {
    char StateFields[0x190 - 0x50];
    float fLastParameter;
    unsigned int MyID;
    IMovementControllerRegisterInterface *pRegisterInterface;
    char LockAndState[0x10];
    BSPathSmartPointer<BSPathingRequest> spRequest;
    BSPathSmartPointer<BSPathingSolution> spPath;
    BSPathSmartPointer<PathIdleData> spStoredIdle;
    char DebugAndCurrentState[0x18];
    float fPointOnRadiusParameter;
    float fNextActionParameter;
    float fNextActionSpeed;
    unsigned int uiNextNodeWithAction;
    unsigned int uiPathWaitForUpdateFrameCount;
    int eCannedTurnState;
    bool bNextActionNormalized;

    bool GetCurrentGoalFaceTarget(BSPathingFaceTarget &arOutFaceTarget) const;
    bool PickPathEndIdle();
};

// Our helper names: engine inline idioms for zero-safe Z angle, MovementVector velocity, DirectXMath 3D dot/length, and angle wrapping.
static __forceinline float GetSafeZAngle(const NiPoint3 &arVec) {
    return (arVec.x == 0.0f && arVec.y == 0.0f) ? 0.0f : arVec.GetZAngleFromVector();
}

static __forceinline void ComputeVelocity(const MovementVector &arMoveVec, NiPoint3A &arOutVel) {
    if (arMoveVec.fSpeed > 0.0f) {
        MovementUtils::ComputeDirectionFromEulerAngles(arMoveVec.EulerAngles, arOutVel);
        arOutVel *= arMoveVec.fSpeed;
    } else {
        arOutVel = NiPoint3::ZERO;
    }
}

static __forceinline float Dot3A(const AlignedPoint &a, const AlignedPoint &b) {
    __m128 prod = _mm_mul_ps(a.Load(), b.Load());
    __m128 yz = _mm_shuffle_ps(prod, prod, 0x99);
    prod = _mm_add_ss(prod, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    prod = _mm_add_ss(prod, yz);
    return _mm_cvtss_f32(prod);
}

static __forceinline float Length3A(const AlignedPoint &v) {
    __m128 lv = v.Load();
    __m128 sq = _mm_mul_ps(lv, lv);
    __m128 zy = _mm_shuffle_ps(sq, sq, 0x66);
    sq = _mm_add_ss(sq, zy);
    zy = _mm_shuffle_ps(zy, zy, 0x55);
    sq = _mm_add_ss(sq, zy);
    __m128 len = _mm_sqrt_ps(_mm_shuffle_ps(sq, sq, 0));
    return _mm_cvtss_f32(_mm_and_ps(len, _mm_cmpneq_ps(len, DAT_142c4a520)));
}

static __forceinline float WrapAngleDiff(float afDiff) {
    const float fPi = 3.1415927f;
    const float fNegPi = -3.1415927f;
    const float fTwoPi = 6.2831855f;
    if (afDiff > fPi)
        return fmodf(afDiff - fNegPi, fTwoPi) - fPi;
    if (afDiff < fNegPi)
        return fmodf(afDiff - fNegPi, fTwoPi) + fPi;
    return afDiff;
}

// src: PC_PDB_2019 0x142508bc0
bool MovementAgentPathFollowerStandard::PickPathEndIdle() {
    bool bResult = false;
    IMovementSelectIdle *pSelectIdle =
        pRegisterInterface ? static_cast<IMovementSelectIdle *>(pRegisterInterface->GetInterface(DAT_146594690)) : 0;

    if (spPath && spRequest && pSelectIdle && !spRequest->bDisablePathEndIdle && DAT_1438a6120) {
        float fEndParameter = fPointOnRadiusParameter;
        if ((spRequest->Goal.Location.uiClientData & 3) == 1 && uiNextNodeWithAction == 0xffffffffu) {
            fEndParameter = static_cast<float>(spPath->CurrentPathingNodes.size - 1u);
        }

        IdleSelectionMovementData idleSelectionData;
        GetState().GetMaxSpeeds(idleSelectionData.Speeds);

        const IMovementParameters *pParams =
            spRequest->spDefaultParameters ? static_cast<const IMovementParameters *>(spRequest->spDefaultParameters)
                                           : GetState().GetDefaultParameters();
        float fCurrentSpeed = MovementUtils::DenormalizeSpeed(pParams->GetSpeed(), idleSelectionData.Speeds,
                                                              GetState().IsSprinting());
        // Q14: direct .pPtr avoids hoisting the smart-pointer operator->() call ahead of GetState().IsSprinting().
        float fSpeedAtGoal = MovementUtils::DenormalizeSpeed(spRequest.pPtr->Goal.fNormalizedSpeedAtGoal,
                                                             idleSelectionData.Speeds, GetState().IsSprinting());
        const IMovementParameters *pAccelParams =
            spRequest->spDefaultParameters ? static_cast<const IMovementParameters *>(spRequest->spDefaultParameters)
                                           : GetState().GetDefaultParameters();
        float fDeceleration =
            MovementUtils::DenormalizeAcceleration(pAccelParams->GetAcceleration(), idleSelectionData.Speeds);

        float ftimeUnused = 0.0f;
        float fdistanceToStop = 0.0f;
        if (fCurrentSpeed >= 5.0f && fDeceleration > 0.0f) {
            MovementUtils::ComputeTimeAndDistanceToStop(fCurrentSpeed, fDeceleration, ftimeUnused, fdistanceToStop);
        }
        fdistanceToStop *= DAT_1438a60f0;

        float fstopAnimParameter = 0.0f;
        AlignedPoint potentialIdleStartPoint(NiPoint3::ZERO);
        AlignedPoint potentialIdleStartTangent(NiPoint3::ZERO);
        AlignedPoint stoppingPoint(NiPoint3::ZERO);
        AlignedPoint tangentAtStoppingPoint(NiPoint3::ZERO);

        if (fEndParameter > fLastParameter &&
            spPath->FindPointOnPath(fEndParameter, fdistanceToStop, false, fstopAnimParameter,
                                    potentialIdleStartPoint, 1.0f) &&
            spPath->FindTangentOnPath(fstopAnimParameter, potentialIdleStartTangent) &&
            fEndParameter > fstopAnimParameter &&
            spPath->ComputeLocationFromParameter(fEndParameter, stoppingPoint) &&
            spPath->FindTangentOnPath(fEndParameter, tangentAtStoppingPoint)) {
            idleSelectionData.eType = 2;
            idleSelectionData.CurrentMovement.RotationSpeed = NiPoint3::ZERO;
            idleSelectionData.DesiredMovement.Position = NiPoint3::ZERO;
            idleSelectionData.DesiredMovement.RotationSpeed = NiPoint3::ZERO;

            float fStoppingAngleZ = GetSafeZAngle(tangentAtStoppingPoint);
            float fStartingAngleZ = GetSafeZAngle(potentialIdleStartTangent);

            AlignedPoint movementDirectionAtStoppingPointWS(NiPoint3(0.0f, 0.0f, fStoppingAngleZ));
            AlignedPoint movementDirectionAtStartingPointWS(NiPoint3(0.0f, 0.0f, fStartingAngleZ));
            NiPoint3 faceTargetStartingAngleWS(0.0f, 0.0f, fStartingAngleZ);
            NiPoint3 faceTargetStoppingAngleWS(0.0f, 0.0f, fStoppingAngleZ);

            bool bNeedRetry = false;
            IMovementFaceTargetInterface *pFaceTarget =
                pRegisterInterface
                    ? static_cast<IMovementFaceTargetInterface *>(pRegisterInterface->GetInterface(DAT_146594890))
                    : 0;
            bool bUsingGoalAngle = false;
            bool bStrafingIdle = false;

            if (pFaceTarget && !pFaceTarget->IsFaceTargetDone()) {
                bStrafingIdle = true;
                const BSPathingFaceTarget *pTarget = pFaceTarget->GetFaceTarget();
                pTarget->ComputeTargetAngle(potentialIdleStartPoint, AlignedPoint(NiPoint3::ZERO),
                                            potentialIdleStartPoint, AlignedPoint(NiPoint3::ZERO),
                                            faceTargetStartingAngleWS, false);
                faceTargetStartingAngleWS.x = 0.0f;
                faceTargetStartingAngleWS.y = 0.0f;
                pTarget->ComputeTargetAngle(stoppingPoint, AlignedPoint(NiPoint3::ZERO), stoppingPoint,
                                            AlignedPoint(NiPoint3::ZERO), faceTargetStoppingAngleWS, false);
                faceTargetStoppingAngleWS.x = 0.0f;
                faceTargetStoppingAngleWS.y = 0.0f;
                idleSelectionData.DesiredMovement.Orientation.x = 0.0f;
                idleSelectionData.DesiredMovement.Orientation.y = 0.0f;
                idleSelectionData.DesiredMovement.Orientation.z =
                    faceTargetStoppingAngleWS.z - faceTargetStartingAngleWS.z;
                movementDirectionAtStoppingPointWS.z = GetSafeZAngle(potentialIdleStartTangent);
            } else {
                AlignedPoint wantedIdleEndOrientation(movementDirectionAtStoppingPointWS);
                BSPathingFaceTarget targetAtGoal;
                if (GetCurrentGoalFaceTarget(targetAtGoal) && targetAtGoal.HasFaceTarget()) {
                    targetAtGoal.ComputeTargetAngle(stoppingPoint, AlignedPoint(faceTargetStoppingAngleWS),
                                                    stoppingPoint, AlignedPoint(faceTargetStoppingAngleWS),
                                                    wantedIdleEndOrientation, false);
                    bUsingGoalAngle = true;
                }
                float fWrappedDiff = WrapAngleDiff(wantedIdleEndOrientation.z - fStoppingAngleZ);
                bNeedRetry = fabsf(fWrappedDiff) >= DAT_1465948c4;

                float fDeltaZ =
                    (potentialIdleStartTangent.x == 0.0f && potentialIdleStartTangent.y == 0.0f)
                        ? 0.0f
                        : (wantedIdleEndOrientation.z - potentialIdleStartTangent.GetZAngleFromVector());
                idleSelectionData.DesiredMovement.Orientation = AlignedPoint(NiPoint3(0.0f, 0.0f, fDeltaZ));
            }
            MovementUtils::WrapEulerAngleVector(idleSelectionData.DesiredMovement.Orientation);

            MovementVector currentMovementVector_BS(
                movementDirectionAtStartingPointWS - AlignedPoint(faceTargetStartingAngleWS), fCurrentSpeed);
            ComputeVelocity(currentMovementVector_BS, idleSelectionData.CurrentMovement.MovementSpeed);

            MovementVector desiredMovementVector_BS(
                movementDirectionAtStoppingPointWS - AlignedPoint(faceTargetStoppingAngleWS), fSpeedAtGoal);
            ComputeVelocity(desiredMovementVector_BS, idleSelectionData.DesiredMovement.MovementSpeed);

            IMovementQueryPathFollowing *pQueryPath =
                pRegisterInterface
                    ? static_cast<IMovementQueryPathFollowing *>(pRegisterInterface->GetInterface(DAT_1465948e0))
                    : 0;
            IdleResultMovementData resultData;
            if (pQueryPath) {
                float fDistToGoal = spPath->ComputeDistanceBetweenParameters(fLastParameter, fEndParameter);
                bool bPicked = MovementSelectIdleUtils::PickLargeDeltaWithPathIdle(
                    *pMovementState, *pSelectIdle, *pQueryPath, idleSelectionData, fDeceleration, fDistToGoal,
                    fSpeedAtGoal, false, false, resultData);
                if (!bPicked && bNeedRetry) {
                    float fRetryZ =
                        (potentialIdleStartTangent.x == 0.0f && potentialIdleStartTangent.y == 0.0f)
                            ? 0.0f
                            : (fStoppingAngleZ - potentialIdleStartTangent.GetZAngleFromVector());
                    idleSelectionData.DesiredMovement.Orientation = AlignedPoint(NiPoint3(0.0f, 0.0f, fRetryZ));
                    MovementUtils::WrapEulerAngleVector(idleSelectionData.DesiredMovement.Orientation);
                    ComputeVelocity(MovementVector(idleSelectionData.DesiredMovement.Orientation, fSpeedAtGoal),
                                    idleSelectionData.DesiredMovement.MovementSpeed);
                    bPicked = MovementSelectIdleUtils::PickLargeDeltaWithPathIdle(
                        *pMovementState, *pSelectIdle, *pQueryPath, idleSelectionData, fDeceleration, fDistToGoal,
                        fSpeedAtGoal, false, false, resultData);
                    bUsingGoalAngle = false;
                }

                const AlignedPoint translationToCheckC(resultData.MovementData.bUsesAllowRotation
                                                           ? resultData.MovementData.TranslationUntilAllowRotation
                                                           : resultData.MovementData.Translation);
                if (bPicked && Dot3A(idleSelectionData.CurrentMovement.MovementSpeed, translationToCheckC) >= 0.0f) {
                    AlignedPoint unusedFutureIdleStartPoint;
                    if (spPath->FindPointOnPath(fEndParameter, Length3A(translationToCheckC), false,
                                                fNextActionParameter, unusedFutureIdleStartPoint, 1.0f)) {
                        spStoredIdle = new PathIdleData();
                        spStoredIdle->IdleData = resultData;
                        spStoredIdle->UsingGoalAngle = bUsingGoalAngle;
                        spStoredIdle->StrafingIdle = bStrafingIdle;
                        spStoredIdle->StrafingZAngle = faceTargetStartingAngleWS.z;
                        fNextActionSpeed = fCurrentSpeed;
                        bNextActionNormalized = false;
                        bResult = true;
                    }
                }
            }
        }
    }

    return bResult;
}
}   // namespace f4m_142508bc0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
