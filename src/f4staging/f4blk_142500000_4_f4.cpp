// src/f4staging/f4blk_142500000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142504a60
namespace f4m_142504a60 {
// MovementAgentPathFollowerStandard::UpdateSmallDelta: per-frame path following update.
// Locks the agent, projects the actor onto the path, then steps the path follower
// state machine until the current state stays active or a terminal state is reached.

class NiPoint3 {
public:
    float x;
    float y;
    float z;
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

class NiPoint3A {
public:
    __m128 v;
    NiPoint3A& operator=(const NiPoint3A& o) { v = o.v; return *this; }
};

extern NiPoint3 DAT_145c08da0;
extern bool DAT_1438a6108;
extern float DAT_142c48d68;
extern float DAT_1438a6060;
extern uint32_t DAT_1438a60c0;

class BSReadWriteLock {
public:
    uint32_t uiWriterThread;
    uint32_t uiLock;
    void LockForWrite();
    void UnlockWrite();
};

class BSAutoWriteLock {
public:
    BSReadWriteLock* pLock;
    BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* pObject;
    const BSTSmartPointer& operator=(T* apObject);
    T* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }
    void Reset()
    {
        T* p = pObject;
        if (p) {
            pObject = 0;
            if (_InterlockedDecrement((long*)&p->uiRefCount) == 0) {
                delete p;
            }
        }
    }
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    uint32_t uiRefCount;
    uint32_t unk0c;
    uint64_t unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    float fSpeed;
    uint32_t unkc4;
    uint64_t unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118, unk120, unk128, unk130;
    bool unk138;
    bool bPathInterrupted;
};

class BSPathingSolution {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint32_t uiSegmentCount;
    uint32_t unk84;
    uint32_t unk88;
    uint32_t uiCurrentSegment;
    uint64_t unk90, unk98;
    uint32_t uiNodeCount;
    uint32_t unka4;
    uint32_t unka8;
    bool bInterrupted;
    void FUN_14249e380(const NiPoint3A& arLocation, float afStart, float& arParameter, NiPoint3A& arPoint) const;
    void FUN_14249e350(const NiPoint3A& arLocation, float afStart, float& arParameter, NiPoint3A& arPoint) const;
};

typedef BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> BSPathingRequestPtr;
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> BSPathingSolutionPtr;

struct IMovementState {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void GetLocation(NiPoint3A& arLocation) const;
    bool IsCharacterStateGroundBased() const;
    bool CanStrafe() const;
    bool FUN_1424cbac0() const;
};

class IMovementControllerRegisterInterface;

struct PathFollowerStateUpdateData {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    PathFollowerStateUpdateData(const BSPathingRequestPtr& arRequest, const BSPathingSolutionPtr& arPath,
        const IMovementState& arState, IMovementControllerRegisterInterface* apRegister,
        const NiPoint3A& arPointOnPath, float afParameter, float afDistanceToStoppingPoint, float afTimeDelta);
    ~PathFollowerStateUpdateData();
};

struct MovementTweenerAgentOutputData {
    NiPoint3 Translation;
    NiPoint3 Rotation;
    uint64_t unk18;
    void Reset() { Translation = DAT_145c08da0; Rotation = DAT_145c08da0; }
};

struct MovementPlannerUpdateDataSmallDelta {
    float fTimeDelta;
};

class MovementPlannerAgentReturnDataSmallDelta {
public:
    float fTranslationWeight;
    uint32_t unk04;
    uint64_t unk08;
    NiPoint3A TranslationAngle;
};

class IPathFollowerState {
public:
    virtual void Unk00();
    virtual int Update(const PathFollowerStateUpdateData& arData, MovementPlannerAgentReturnDataSmallDelta& arRetData,
        MovementTweenerAgentOutputData& arTweenerOutput);
};

class PathFollowerStatePlayIdle : public IPathFollowerState {
public:
    uint64_t unk08, unk10;
};

class PathFollowerStateTurnToAngle : public IPathFollowerState {
public:
    uint64_t unk08, unk10, unk18, unk20;
};

class PathFollowerStateFollowPathToParameter : public IPathFollowerState {
public:
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38;
};

class PathFollowerStateKeepLastDirection : public IPathFollowerState {
public:
    uint64_t unk08, unk10, unk18, unk20, unk28;
};

class PathFollowerStateShortcut : public IPathFollowerState {
public:
    uint64_t unk08, unk10, unk18, unk20;
    bool UpdateCanShortcut(const PathFollowerStateUpdateData& arData);
};

class CheckParameterReachedFunctor {
public:
    virtual void Unk00();
    virtual bool Check(const PathFollowerStateUpdateData& arData);
    float fParameter;
};

class CheckGoalReachedFunctor {
public:
    virtual void Unk00();
    virtual bool Check(const PathFollowerStateUpdateData& arData);
    float fParameter;
};

class MovementAgent {
public:
    virtual ~MovementAgent();
    uint64_t unk08;
    IMovementState* pState;
};

class IMovementPlannerAgent {
public:
    virtual ~IMovementPlannerAgent();
    virtual void Unk01();
    virtual void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta& arUpdateData,
        MovementPlannerAgentReturnDataSmallDelta& arRetData) = 0;
};

class IMovementPathManagerAgent {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void ClearPath();
};

class IMovementQueryPathFollowing {
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Unk04(); virtual void Unk05(); virtual void Unk06(); virtual void Unk07();
    virtual void Unk08(); virtual void Unk09(); virtual void Unk10(); virtual void Unk11();
    virtual void Unk12(); virtual void Unk13(); virtual void Unk14(); virtual void Unk15();
    virtual void Unk16(); virtual void Unk17();
    virtual bool GetDistanceToStoppingPoint(float& arDistance) const;
};

class IMovementSetPathFollowing { public: virtual void Unk00(); };
class IMovementPlayIdleResult { public: virtual void Unk00(); };
class IMovementHandlerAgent { public: virtual void Unk00(); };
class IMovementTweenerAgent { public: virtual void Unk00(); };

class MovementAgentPathFollowerStandard : public MovementAgent, public IMovementPlannerAgent,
    public IMovementPathManagerAgent, public IMovementQueryPathFollowing, public IMovementSetPathFollowing,
    public IMovementPlayIdleResult, public IMovementHandlerAgent, public IMovementTweenerAgent {
public:
    enum PATH_FOLLOWER_STATE {
        kState0, kState1, kState2, kState3, kState4, kState5, kState6, kState7, kState8, kState9,
        kState10, kState11, kState12, kState13, kState14, kState15, kState16, kState17
    };
    enum CANNED_TURN_STATE { kCannedTurnNone };

    PathFollowerStatePlayIdle PlayIdleState;
    PathFollowerStateTurnToAngle TurnToAngleState;
    PathFollowerStateFollowPathToParameter FollowPathToParameterState;
    PathFollowerStateKeepLastDirection KeepLastDirectionState;
    PathFollowerStateShortcut ShortcutState;
    CheckParameterReachedFunctor ParameterReachedFunctor;
    CheckGoalReachedFunctor GoalReachedFunctor;
    uint64_t StoppedMovingFunctor;
    MovementTweenerAgentOutputData TweenerOutput;
    NiPoint3A LastMovementEuler;
    NiPoint3A LastPointOnPath;
    float fLastParameter;
    uint32_t MyID;
    IMovementControllerRegisterInterface* pRegisterInterface;
    BSReadWriteLock Lock;
    PATH_FOLLOWER_STATE eState;
    BSPathingRequestPtr spRequest;
    BSPathingSolutionPtr spPath;
    void* spStoredIdle;
    void* spPathDebugGeometry;
    void* spCurrentStateDebugGeometry;
    IPathFollowerState* pCurrentState;
    float fPointOnRadiusParameter;
    float fNextActionParameter;
    float fNextActionSpeed;
    uint32_t uiNextNodeWithAction;
    uint32_t uiPathWaitForUpdateFrameCount;
    CANNED_TURN_STATE eCannedTurnState;
    bool bNextActionNormalized;

    virtual void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta& arUpdateData,
        MovementPlannerAgentReturnDataSmallDelta& arRetData);

private:
    void PlayActionAtLastNode(const PathFollowerStateUpdateData& arData) { PlayActionAtNode(arData, spPath->uiNodeCount - 1); }
    void StartShortcutState() { eState = kState15; pCurrentState = &ShortcutState; }
    void SetState(PATH_FOLLOWER_STATE aeState, IPathFollowerState* apState) { eState = aeState; pCurrentState = apState; }
    bool HasActionNodeBeforeEnd() const { return spPath && uiNextNodeWithAction < spPath->uiNodeCount - 1; }
    void StartRotatingTowardsGoal();
    void StartMovingTowardsHalfwayPoint(const PathFollowerStateUpdateData& arData);
    void StartMovingTowardsIdlePoint(const PathFollowerStateUpdateData& arData, bool abEndIdle);
    void StartMovingTowardsGoal(const PathFollowerStateUpdateData& arData);
    void StartLoadedPathCompleteState();
    void StartWaitingForFullStopState();
    void StartPlayStartIdleState(const PathFollowerStateUpdateData& arData);
    bool EndIdleIsValid();
    void StartPlayEndIdleState(const PathFollowerStateUpdateData& arData);
    void StartRotateTowardsPathState(const PathFollowerStateUpdateData& arData);
    void StartRotateDuringPathState(const PathFollowerStateUpdateData& arData);
    void StartPathInterruptedState();
    void StartWaitForPathUpdateState();
    void StartMovingOnPathAfterRotation();
    bool PickPathEndIdle();
    bool PickPathStartIdle();
    bool ShouldRotateTowardsMovementVector(const PathFollowerStateUpdateData* apData, bool& arViaLocomotion, bool& arViaIdle) const;
    bool ShouldRotateAtGoal() const;
    float GetCurrentNormalizedSpeedAtGoal() const;
    void PrepareActionAtNode(const PathFollowerStateUpdateData& arData, unsigned int auiNode);
    void PlayActionAtNode(const PathFollowerStateUpdateData& arData, unsigned int auiNode);
    void SetNextActionParameter();
    void FlushStoredIdle();
};

// src: PC_PDB_2019 0x142504a60
void MovementAgentPathFollowerStandard::UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta& arUpdateData,
    MovementPlannerAgentReturnDataSmallDelta& arRetData)
{
    BSAutoWriteLock guard(Lock);
    TweenerOutput.Reset();
    if (spRequest && spPath && spPath->uiNodeCount) {
        NiPoint3A location;
        pState->GetLocation(location);
        if (pState->IsCharacterStateGroundBased()) {
            spPath->FUN_14249e380(location, fLastParameter, fLastParameter, LastPointOnPath);
        } else {
            spPath->FUN_14249e350(location, fLastParameter, fLastParameter, LastPointOnPath);
        }
        float maxParameter = (float)(spPath->uiNodeCount - 1);
        if (!(maxParameter >= fLastParameter)) {
            fLastParameter = maxParameter;
        }
        float distanceToStoppingPoint = DAT_142c48d68;
        GetDistanceToStoppingPoint(distanceToStoppingPoint);
        PathFollowerStateUpdateData stateUpdateData(spRequest, spPath, *pState, pRegisterInterface, LastPointOnPath,
            fLastParameter, distanceToStoppingPoint, arUpdateData.fTimeDelta);
        if (DAT_1438a6108 && (eState == kState4 || eState == kState13)) {
            bool ballowRotationViaLocomotion;
            bool bunusedAllowViaIdle;
            if (ShouldRotateTowardsMovementVector(&stateUpdateData, ballowRotationViaLocomotion, bunusedAllowViaIdle)
                && distanceToStoppingPoint >= DAT_1438a6060 * spRequest->fSpeed) {
                StartRotateDuringPathState(stateUpdateData);
            }
        }
        bool running = true;
        do {
            if (pCurrentState) {
                int result = pCurrentState->Update(stateUpdateData, arRetData, TweenerOutput);
                if (result == 0) {
                    if ((eState == kState4 || eState == kState13) && ShortcutState.UpdateCanShortcut(stateUpdateData)) {
                        StartShortcutState();
                    }
                    break;
                }
                if (result != 1) {
                    break;
                }
            }
            switch (eState) {
            case kState1:
                GoalReachedFunctor.fParameter = fPointOnRadiusParameter;
                if (GoalReachedFunctor.Check(stateUpdateData)) {
                    if (ShouldRotateAtGoal()) {
                        StartRotatingTowardsGoal();
                    } else {
                        StartLoadedPathCompleteState();
                    }
                } else {
                    float fdistanceToStoppingPoint = 0.0f;
                    if (pState->CanStrafe() && GetDistanceToStoppingPoint(fdistanceToStoppingPoint)
                        && !(fdistanceToStoppingPoint >= DAT_1438a6060 * spRequest->fSpeed)) {
                        if (PickPathEndIdle()) {
                            StartMovingTowardsIdlePoint(stateUpdateData, true);
                        } else {
                            StartMovingTowardsGoal(stateUpdateData);
                        }
                    } else {
                        bool ballowRotationViaLocomotion = true;
                        bool ballowRotationViaIdle = true;
                        if ((!pState->FUN_1424cbac0()
                                && ShouldRotateTowardsMovementVector(0, ballowRotationViaLocomotion, ballowRotationViaIdle))
                            || spRequest->bPathInterrupted) {
                            if ((ballowRotationViaIdle || spRequest->bPathInterrupted) && PickPathStartIdle()) {
                                if (eCannedTurnState == kCannedTurnNone) {
                                    StartPlayStartIdleState(stateUpdateData);
                                } else {
                                    SetState(kState14, 0);
                                }
                            } else if (spRequest->bPathInterrupted) {
                                eState = kState9;
                                spRequest.Reset();
                                spPath = 0;
                                fLastParameter = 0.0f;
                                FlushStoredIdle();
                            } else if (ballowRotationViaLocomotion) {
                                StartRotateTowardsPathState(stateUpdateData);
                            } else {
                                StartMovingTowardsHalfwayPoint(stateUpdateData);
                            }
                        } else {
                            StartMovingTowardsHalfwayPoint(stateUpdateData);
                        }
                    }
                }
                break;
            case kState14:
                if (eCannedTurnState != kCannedTurnNone) {
                    running = false;
                    break;
                }
                StartPlayStartIdleState(stateUpdateData);
                break;
            case kState2:
                FlushStoredIdle();
                if (spRequest->bPathInterrupted) {
                    spRequest->bPathInterrupted = false;
                    SetState(kState1, 0);
                    break;
                }
            case kState3:
                StartMovingTowardsHalfwayPoint(stateUpdateData);
                break;
            case kState4:
                PrepareActionAtNode(stateUpdateData, uiNextNodeWithAction);
                if (HasActionNodeBeforeEnd()) {
                    StartMovingTowardsIdlePoint(stateUpdateData, false);
                } else if (!PickPathEndIdle()) {
                    StartMovingTowardsGoal(stateUpdateData);
                } else {
                    StartMovingTowardsIdlePoint(stateUpdateData, true);
                }
                break;
            case kState16:
            case kState17:
                StartMovingOnPathAfterRotation();
                break;
            case kState6:
                FlushStoredIdle();
            case kState13:
            case kState15:
                if (HasActionNodeBeforeEnd()) {
                    PlayActionAtNode(stateUpdateData, uiNextNodeWithAction);
                    SetNextActionParameter();
                    StartMovingTowardsHalfwayPoint(stateUpdateData);
                } else if (EndIdleIsValid()) {
                    StartPlayEndIdleState(stateUpdateData);
                } else if (ShouldRotateAtGoal()) {
                    StartRotatingTowardsGoal();
                } else if (GetCurrentNormalizedSpeedAtGoal() > 0.0f) {
                    StartLoadedPathCompleteState();
                } else {
                    StartWaitingForFullStopState();
                }
                break;
            case kState8:
                StartLoadedPathCompleteState();
                break;
            case kState7:
                StartWaitingForFullStopState();
                break;
            case kState10:
                PlayActionAtLastNode(stateUpdateData);
                if (spPath->bInterrupted) {
                    StartPathInterruptedState();
                } else if (spPath->uiCurrentSegment == spPath->uiSegmentCount - 1) {
                    SetState(kState12, 0);
                } else {
                    StartWaitForPathUpdateState();
                }
                break;
            case kState0:
            case kState9:
            case kState11:
            case kState12:
                running = false;
                break;
            }
        } while (running);
        if (!(arRetData.fTranslationWeight <= 0.0f)) {
            LastMovementEuler = arRetData.TranslationAngle;
        }
        uiPathWaitForUpdateFrameCount = 0;
    } else if (spRequest && spPath && spPath->uiNodeCount == 0) {
        if (++uiPathWaitForUpdateFrameCount > DAT_1438a60c0) {
            uiPathWaitForUpdateFrameCount = 0;
            ClearPath();
        }
    }
}
}   // namespace f4m_142504a60
