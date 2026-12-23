// src/f4staging/f4blk_142550000_2_o2_mnipoint3a.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "IMovementInterface.h"
#include "BSFixedString.h"

// @f4 0x1425528f0
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace f4m_1425528f0 {
#define NIPOINT3A_SPECIAL_MEMBERS

extern const BSFixedString DAT_146594690;  // IMovementSelectIdle::TypeString
extern const BSFixedString DAT_146594890;  // IMovementQueryState::TypeString
extern const BSFixedString DAT_1465948e0;  // IMovementQueryPathFollowing::TypeString

namespace Movement
{
    struct MaxSpeeds // src: PDB 1.10.155
    {
        float Speeds[7][4];
    };
}

struct CurrentMovementData // src: PDB 1.10.155
{
    NiPoint3A MovementSpeed;
    NiPoint3A RotationSpeed;
};

struct DesiredMovementData // src: PDB 1.10.155
{
    NiPoint3A Position;
    NiPoint3A Orientation;
    NiPoint3A MovementSpeed;
    NiPoint3A RotationSpeed;
};

class IMovementSelectIdle : public IMovementInterface // src: PDB 1.10.155
{
public:
    enum MOVEMENT_IDLE_TYPE // src: PDB 1.10.155
    {
        MOVEMENT_IDLE_LARGE_DELTA = 2
    };

    virtual void unresolved_vfunc_1();     // slot 1 (+0x8)  SelectIdle
    virtual void unresolved_vfunc_2();     // slot 2 (+0x10) RetrieveIdleData
    virtual void unresolved_vfunc_3();     // slot 3 (+0x18) PlayIdle
    virtual void unresolved_vfunc_4();     // slot 4 (+0x20) StopIdle
    virtual void unresolved_vfunc_5();     // slot 5 (+0x28) FlushIdle
    virtual bool IsWaitingForIdle() const; // slot 6 (+0x30)

    static const BSFixedString& QClassType() { return DAT_146594690; }
};

struct IdleSelectionMovementData // src: PDB 1.10.155
{
    IdleSelectionMovementData();

    IMovementSelectIdle::MOVEMENT_IDLE_TYPE eType;
    __declspec(align(16)) CurrentMovementData CurrentMovement;
    DesiredMovementData DesiredMovement;
    Movement::MaxSpeeds Speeds;
    bool bRequestQuickTurn;
};

struct __declspec(align(16)) MovementVector // src: PDB 1.10.155
{
    NiPoint3A EulerAngles;
    float fSpeed;
};

struct MovementHandlerUpdateDataSmallDelta // src: PDB 1.10.155
{
    unsigned char MovingSphereObstacles[64];
    unsigned char PolygonObstacles[64];
    MovementVector Translation;
    NiPoint3 Angle;
    bool bValidGoalData;
    float fPredictedGoalPathingDistance;
    float fPredictedGoalSpeedAtGoal;
    bool bPredictedGoalSoftGoalRadius;
    bool bValidActionData;
    float fDistanceUntilAction;
    float fRequestedSpeedAtAction;
    float fTimeDelta;
    float fMaxAcceleration;
    float fMaxDeceleration;
    NiPoint3 MaxRotationSpeed;
    float fAngleAcceleration;
};

class BSPathingLocation;

// src: PDB 1.10.155 (IMovementState: the interface's first pure virtuals in slot order; the public non-virtual
// accessors call the Do* virtuals)
struct IMovementState : public IMovementInterface
{
    virtual unsigned int DoGetNumericID() const = 0;                          // slot 1
    virtual void DoGetPathingLocation(BSPathingLocation&) const = 0;          // slot 2
    virtual void DoGetLocation(NiPoint3&) const = 0;                          // slot 3
    virtual void DoGetEulerAngles(NiPoint3&) const = 0;                       // slot 4
    virtual float DoGetMovementSpeed() const = 0;                             // slot 5
    virtual float DoGetAnimationSpeed() const = 0;                            // slot 6
    virtual float DoGetCurrentSpeed() const = 0;                              // slot 7
    virtual void DoGetRotationSpeed(NiPoint3&) const = 0;                     // slot 8
    virtual void DoGetMovementRotation(NiPoint3&) const = 0;                  // slot 9
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds&) const = 0;       // slot 10 (+0x50)

    bool GetCurrentMaxSpeeds(Movement::MaxSpeeds& arSpeeds) const { return DoGetCurrentMaxSpeeds(arSpeeds); }
};

class IMovementQueryPathFollowing : public IMovementInterface // src: PDB 1.10.155
{
public:
    virtual void unresolved_vfunc_1();     // slot 1 (+0x8)  QLastGoalReached
    virtual void unresolved_vfunc_2();     // slot 2 (+0x10) QLastPathInterrupted
    virtual void unresolved_vfunc_3();     // slot 3 (+0x18) QCurrentPathParameter
    virtual void unresolved_vfunc_4();     // slot 4 (+0x20) IsPathing
    virtual void unresolved_vfunc_5();     // slot 5 (+0x28) IsMoving
    virtual void unresolved_vfunc_6();     // slot 6 (+0x30) GetCurrentRequest
    virtual void unresolved_vfunc_7();     // slot 7 (+0x38) GetCurrentPath
    virtual void unresolved_vfunc_8();     // slot 8 (+0x40) GetCurrentGoalAndRadius
    virtual void unresolved_vfunc_9();     // slot 9 (+0x48) GetDistanceToCurrentGoal

    static const BSFixedString& QClassType() { return DAT_1465948e0; }
};

struct BSPathingFaceTarget;

class IMovementQueryState : public IMovementInterface // src: PDB 1.10.155
{
public:
    virtual const BSPathingFaceTarget& QFaceTarget() const = 0;   // slot 1 (+0x8)
    virtual bool CanIgnoreFaceTarget() const = 0;                 // slot 2 (+0x10)

    static const BSFixedString& QClassType() { return DAT_146594890; }
};

// src: PDB 1.10.155 (virtual slots 0 to 4; the GetInterface member template; VS2012 lays the overloaded pair out in
// reverse order, so the non-const lookup is slot 3, +0x18)
class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface&) = 0;
    virtual IMovementInterface* GetInterface(const BSFixedString&) = 0;
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const = 0;
    virtual void UnregisterInterface(const BSFixedString&) = 0;

    template <class T>
    T* GetInterface()
    {
        return static_cast<T*>(GetInterface(T::QClassType()));
    }
};

namespace MovementLargeDelta // src: PDB 1.10.155
{
    enum SPEED // src: PDB 1.10.155
    {
        STANDING = 0,
        WALKING = 1,
        SPEED_COUNT = 3,
    };

    enum FROM_DIRECTION // src: PDB 1.10.155
    {
        FROM_FACING_FORWARD = 0,
        FROM_STRAFING_RIGHT = 1,
        FROM_STRAFING_BACKWARD = 2,
        FROM_STRAFING_LEFT = 3,
        FROM_DIRECTION_COUNT = 4,
    };

    enum TO_DIRECTION // src: PDB 1.10.155
    {
        TO_FACING_FORWARD = 0,
        TO_STRAFING_RIGHT = 1,
        TO_STRAFING_BACKWARD = 2,
        TO_STRAFING_LEFT = 3,
        TO_FACING_RIGHT = 4,
        TO_FACING_BACKWARD = 5,
        TO_FACING_LEFT = 6,
        TO_DIRECTION_COUNT = 7,
    };

    struct CurrentState // src: PDB 1.10.155
    {
        SPEED eFromSpeed;
        FROM_DIRECTION eFromDirection;
    };

    struct DesiredState // src: PDB 1.10.155
    {
        SPEED eToSpeed;
        TO_DIRECTION eToDirection;
    };

    struct IdleSelectionData // src: PDB 1.10.155
    {
        CurrentState FromState;
        DesiredState ToState;
    };

    void GenerateIdleSelectionEnums(const IdleSelectionMovementData& arMovementDataC, IdleSelectionData& arIdleData);
}

namespace MovementUtils
{
    void ComputeDirectionFromEulerAngles(const NiPoint3& arEulerAnglesC, NiPoint3& arDirection);
}

namespace MovementSelectIdleUtils
{
    bool PickAndPlayLargeDeltaWithPathIdle(const IMovementState& arMovementStateC,
                                          IMovementSelectIdle& arSelectIdle,
                                          const IMovementQueryPathFollowing& arPathFollowingInterfaceC,
                                          const IdleSelectionMovementData& arIdleSelectionDataC,
                                          const IMovementQueryState& arQueryStateC,
                                          float afMaxDeceleration,
                                          float afPredictedGoalPathingDistance,
                                          float afPredictedGoalSpeedAtGoal,
                                          bool abCanIgnoreFaceTarget);

    bool PickAndPlayLargeDeltaWithoutPathIdle(const IMovementState& arMovementStateC,
                                             IMovementSelectIdle& arSelectIdle,
                                             const IdleSelectionMovementData& arIdleSelectionDataC);
}

class MovementHandlerAgentStandard // src: PDB 1.10.155
{
public:
    struct StateData // src: PDB 1.10.155
    {
        MovementLargeDelta::IdleSelectionData IdleEnums;
        unsigned char pad_0010[64];
    };

private:
    unsigned char pad_0000[16];                               // MovementAgent base
    const IMovementState* pMovementState;                     // 0x10
    // src: reasoned name (the agent's movement state as a reference). Q14: the state is read through this inline accessor
    // at its uses; with direct *pMovementState reads the PickAndPlayLargeDeltaWithPathIdle arguments load rdx before rcx
    // and the face-target bool lands in cl (4 rows)
    const IMovementState& QMovementState() const { return *pMovementState; }
    unsigned char pad_0018[24];
    StateData State;                                          // 0x30
    IMovementControllerRegisterInterface* pRegisterInterface; // 0x80

    bool SelectIdleForMovementParameters(const MovementHandlerUpdateDataSmallDelta& arUpdateDataC,
                                        const NiPoint3& arLastFrameMovementVectorC,
                                        const NiPoint3& arLastFrameRotationSpeedC,
                                        const NiPoint3& arDesiredOrientationDeltaC,
                                        const NiPoint3& arDesiredMovementAngleC,
                                        const float& arDesiredSpeedC,
                                        bool abRequestQuickTurnC,
                                        MovementLargeDelta::IdleSelectionData& arCalculatedIdleEnum);
};

// src: PC_PDB_2019 0x1425528f0
bool MovementHandlerAgentStandard::SelectIdleForMovementParameters(const MovementHandlerUpdateDataSmallDelta& arUpdateDataC,
                                                                  const NiPoint3& arLastFrameMovementVectorC,
                                                                  const NiPoint3& arLastFrameRotationSpeedC,
                                                                  const NiPoint3& arDesiredOrientationDeltaC,
                                                                  const NiPoint3& arDesiredMovementAngleC,
                                                                  const float& arDesiredSpeedC,
                                                                  bool abRequestQuickTurnC,
                                                                  MovementLargeDelta::IdleSelectionData& arCalculatedIdleEnum)
{
    IMovementQueryPathFollowing* pPathFollowing = nullptr;
    IMovementQueryState* pQueryState = nullptr;
    IMovementSelectIdle* pSelectIdle = pRegisterInterface != nullptr ? pRegisterInterface->GetInterface<IMovementSelectIdle>() : nullptr;

    bool bSelected = false;

    if (pSelectIdle != nullptr && !pSelectIdle->IsWaitingForIdle())
    {
        IdleSelectionMovementData idleSelectionData;
        QMovementState().GetCurrentMaxSpeeds(idleSelectionData.Speeds);

        idleSelectionData.eType = IMovementSelectIdle::MOVEMENT_IDLE_LARGE_DELTA;
        idleSelectionData.CurrentMovement.MovementSpeed = arLastFrameMovementVectorC;
        idleSelectionData.CurrentMovement.RotationSpeed = arLastFrameRotationSpeedC;
        idleSelectionData.DesiredMovement.Orientation = arDesiredOrientationDeltaC;
        idleSelectionData.DesiredMovement.Position = NiPoint3::ZERO;
        idleSelectionData.bRequestQuickTurn = abRequestQuickTurnC;
        idleSelectionData.DesiredMovement.RotationSpeed = NiPoint3::ZERO;

        MovementVector desiredMovementVector;
        desiredMovementVector.fSpeed = arDesiredSpeedC;
        desiredMovementVector.EulerAngles = arDesiredMovementAngleC;

        if (desiredMovementVector.fSpeed > 0.0f)
        {
            MovementUtils::ComputeDirectionFromEulerAngles(desiredMovementVector.EulerAngles, idleSelectionData.DesiredMovement.MovementSpeed);
            idleSelectionData.DesiredMovement.MovementSpeed.x *= desiredMovementVector.fSpeed;
            idleSelectionData.DesiredMovement.MovementSpeed.y *= desiredMovementVector.fSpeed;
            idleSelectionData.DesiredMovement.MovementSpeed.z *= desiredMovementVector.fSpeed;
        }
        else
        {
            idleSelectionData.DesiredMovement.MovementSpeed = NiPoint3::ZERO;
        }

        MovementLargeDelta::GenerateIdleSelectionEnums(idleSelectionData, arCalculatedIdleEnum);

        if ((arCalculatedIdleEnum.FromState.eFromSpeed != arCalculatedIdleEnum.ToState.eToSpeed
             || arCalculatedIdleEnum.FromState.eFromDirection != arCalculatedIdleEnum.ToState.eToDirection)
            && (arCalculatedIdleEnum.FromState.eFromSpeed != State.IdleEnums.FromState.eFromSpeed
                || arCalculatedIdleEnum.FromState.eFromDirection != State.IdleEnums.FromState.eFromDirection
                || arCalculatedIdleEnum.ToState.eToSpeed != State.IdleEnums.ToState.eToSpeed
                || arCalculatedIdleEnum.ToState.eToDirection != State.IdleEnums.ToState.eToDirection)
            && (arCalculatedIdleEnum.FromState.eFromSpeed <= MovementLargeDelta::STANDING
                || arCalculatedIdleEnum.ToState.eToSpeed != MovementLargeDelta::STANDING))
        {
            pPathFollowing = pRegisterInterface != nullptr ? pRegisterInterface->GetInterface<IMovementQueryPathFollowing>() : nullptr;
            pQueryState = pRegisterInterface != nullptr ? pRegisterInterface->GetInterface<IMovementQueryState>() : nullptr;
            if (pQueryState != nullptr)
            {
                if (pPathFollowing != nullptr)
                {
                    // Q14: the result is compared with false into a named bool; a plain copy reorders the argument setup
                    const bool bIgnoreFaceTarget = pQueryState->CanIgnoreFaceTarget() != false;
                    bSelected = MovementSelectIdleUtils::PickAndPlayLargeDeltaWithPathIdle(QMovementState(), *pSelectIdle, *pPathFollowing, idleSelectionData, *pQueryState, arUpdateDataC.fMaxDeceleration, arUpdateDataC.fPredictedGoalPathingDistance, arUpdateDataC.fPredictedGoalSpeedAtGoal, bIgnoreFaceTarget);
                }
                else
                    bSelected = MovementSelectIdleUtils::PickAndPlayLargeDeltaWithoutPathIdle(QMovementState(), *pSelectIdle, idleSelectionData);
            }
        }
    }

    if (!bSelected && abRequestQuickTurnC)
        bSelected = SelectIdleForMovementParameters(arUpdateDataC,
                                                    arLastFrameMovementVectorC,
                                                    arLastFrameRotationSpeedC,
                                                    arDesiredOrientationDeltaC,
                                                    arDesiredMovementAngleC,
                                                    arDesiredSpeedC,
                                                    false,
                                                    arCalculatedIdleEnum);

    return bSelected;
}
}   // namespace f4m_1425528f0
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
