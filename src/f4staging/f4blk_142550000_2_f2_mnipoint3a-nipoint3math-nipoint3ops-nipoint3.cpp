// src/f4staging/f4blk_142550000_2_f2_mnipoint3a-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include <math.h>

// @f4 0x142552fc0
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_142552fc0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142552fc0 (function, parameter and local names, class layouts)

extern float DAT_1438ac600;     // angle epsilon in degrees
extern float DAT_1438ac5a8;     // DEG_TO_RAD
// Q14: the right angle is a zero-initialized global (DAT_146594f84) set by a dynamic initializer; here a unit-local copy
static const float DAT_146594f84 = 90.0f * DAT_1438ac5a8;
extern float DAT_1438ac618;     // forward snap angle in degrees
extern float DAT_146594f80;     // fMaxAngleToConsiderForwardC
extern float DAT_146594f90;     // DEG_180
extern unsigned int DAT_146594890;

// gamebryo/corelibs/nimain/nimath.h
static const float NI_PI = 3.1415927f;

// the speed below which an actor counts as standing still
static const float fMinMovingSpeed = 5.0f;

class MovementVector;

namespace MovementUtils
{
    void ComputeDirectionFromEulerAngles(const NiPoint3& arAngles, NiPoint3& arDirection);
    void DampenMovementVector(const MovementVector& arCurrent, const MovementVector& arDesired, float afMaxAcceleration, float afMaxDeceleration, const NiPoint3& arMaxRotationalVelocity, float afTimeDelta, MovementVector& arResult);
}

// src: PC_PDB_2019 (MovementVector: euler angles and speed, 0x20 bytes; the aligned angle makes it 16-byte aligned)
class __declspec(align(16)) MovementVector
{
public:
    MovementVector() {}
    MovementVector(const NiPoint3& arEulerAngles, float afSpeed) { fSpeed = afSpeed; EulerAngles = arEulerAngles; }
    // Q14: the angles are copied with the aligned load and store intrinsics (the game's copy keeps the 16-byte store
    // ahead of the speed load); stands in for the aligned 16-byte copy the shared NiPoint3A header does not give
    MovementVector& operator=(const MovementVector& arOther)
    {
        _mm_store_ps(&EulerAngles.x, _mm_load_ps(&arOther.EulerAngles.x));
        fSpeed = arOther.fSpeed;
        return *this;
    }

    // Q14: the direction scaled by the speed, zero when not moving
    void GetVector(NiPoint3& arVector) const
    {
        if (fSpeed > 0.0f)
        {
            MovementUtils::ComputeDirectionFromEulerAngles(EulerAngles, arVector);
            arVector *= fSpeed;
        }
        else
        {
            arVector = NiPoint3::ZERO;
        }
    }

    NiPoint3A EulerAngles;
    float fSpeed;
};

// Q14: the engine's inline wrap of an angle into minus pi to pi, then its magnitude
inline float BSAngleWrapAndAbs(float afAngle)
{
    if (afAngle > NI_PI)
        afAngle = fmodf(afAngle - -NI_PI, 2.0f * NI_PI) - NI_PI;
    else if (afAngle < -NI_PI)
        afAngle = fmodf(afAngle - -NI_PI, 2.0f * NI_PI) + NI_PI;
    return fabsf(afAngle);
}

// src: PC_PDB_2019 `anonymous namespace'::DampenFacingVelocity
void FUN_142553f60(float afCurrentVelocity, float afAngleToTarget, float afTimeDelta, float afMinVelocity, float afMaxVelocity, float afAcceleration, float& arfResult);

// src: PC_PDB_2019 (0xe0 bytes; the obstacle arenas, translation and goal data are not touched here)
struct MovementHandlerUpdateDataSmallDelta
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint32_t unkC0;
    float fTimeDelta;          // 0xc4
    float fMaxAcceleration;    // 0xc8
    float fMaxDeceleration;    // 0xcc
    NiPoint3 MaxRotationSpeed; // 0xd0
    float fAngleAcceleration;  // 0xdc
};

// stand-in: the movement controller object the agent points at
class MovementControllerStandIn
{
public:
    virtual ~MovementControllerStandIn();
    virtual void Slot08();  virtual void Slot10();  virtual void Slot18();  virtual void Slot20();
    virtual void Slot28();  virtual void Slot30();  virtual void Slot38();  virtual void Slot40();
    virtual void Slot48();  virtual void Slot50();  virtual void Slot58();  virtual void Slot60();
    virtual void Slot68();  virtual void Slot70();  virtual void Slot78();  virtual void Slot80();
    virtual void Slot88();  virtual void Slot90();  virtual void Slot98();  virtual void SlotA0();
    virtual void SlotA8();  virtual void SlotB0();  virtual void SlotB8();
    virtual bool SlotC0();
};

class RegisteredInterfaceStandIn
{
public:
    virtual ~RegisteredInterfaceStandIn();
    virtual void Slot08();
    virtual bool Slot10();
};

class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void Slot08();
    virtual void Slot10();
    virtual RegisteredInterfaceStandIn* Slot18(const unsigned int& arType);
};

class MovementAgent
{
public:
    virtual ~MovementAgent();
    uint64_t unk08;
    MovementControllerStandIn* pController; // 0x10
};

class IMovementHandlerAgent
{
public:
    virtual ~IMovementHandlerAgent();
};

class IMovementTweenerAgent
{
public:
    virtual ~IMovementTweenerAgent();
    uint64_t unk08;
};

class MovementHandlerAgentStandard : public MovementAgent, public IMovementHandlerAgent, public IMovementTweenerAgent
{
public:
    struct StateData
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint32_t unk40;
        bool bLastFrameNonAnimatedNoSpeedRotateTowardsDesired; // 0x44
        uint64_t unk48;
    };

private:
    void PerformVectorDampening(bool abCanStrafeSidewaysC, bool abCanStrafeBackwardsC, bool abCanMoveVerticalC, const MovementHandlerUpdateDataSmallDelta& arUpdateData, const NiPoint3A& arLastFrameMovement_WSC, const NiPoint3A& arLastFrameOrientation_WSC, const float& arLastFrameSpeedC, const NiPoint3A& arLastFrameMomentumVectorRotationVelocityC, const NiPoint3A& arLastFrameAngularVelocity, const NiPoint3A& arDesiredMovement_WSC, const NiPoint3A& arDesiredOrientation_WSC, const float& arDesiredSpeedC, MovementVector& arOutMovementVector_WS, NiPoint3A& arOutOrientation_WS);

    StateData State;                                          // 0x30
    IMovementControllerRegisterInterface* pRegisterInterface; // 0x80
    uint64_t unk88;
};

// Q14: a 16-byte aligned point for the direction vectors and the orientation temporary; it stands in for the
// 16-byte alignment the shared NiPoint3A header does not declare (the game moves these values with aligned
// 16-byte loads and stores and gives them 16-byte aligned stack slots)
struct __declspec(align(16)) AlignedPoint3A : public NiPoint3A
{
    AlignedPoint3A() {}
    AlignedPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
};

// Q14: the horizontal speed, zero when the movement points straight up or down
inline float GetXYSpeed(bool abCanMoveVertical, const NiPoint3& arEulerAngles, const NiPoint3& arVector, float afAngleEpsilon)
{
    if (abCanMoveVertical && DAT_146594f84 - fabsf(arEulerAngles.x) < afAngleEpsilon)
        return 0.0f;
    return arVector.XYLength();
}

// Q14: limit a change to plus or minus a maximum
inline float LimitChange(float afChange, float afMaxChange)
{
    if (afChange >= 0.0f)
    {
        if (afChange < afMaxChange)
            return afChange;
        return afMaxChange;
    }
    if (afChange > -afMaxChange)
        return afChange;
    return -afMaxChange;
}

// Q14: clamp into a range
inline float Clamp(float afValue, float afMin, float afMax)
{
    if (afValue > afMax)
        return afMax;
    if (afValue < afMin)
        return afMin;
    return afValue;
}

// src: PC_PDB_2019 0x142552fc0
void MovementHandlerAgentStandard::PerformVectorDampening(bool abCanStrafeSidewaysC, bool abCanStrafeBackwardsC, bool abCanMoveVerticalC, const MovementHandlerUpdateDataSmallDelta& arUpdateData, const NiPoint3A& arLastFrameMovement_WSC, const NiPoint3A& arLastFrameOrientation_WSC, const float& arLastFrameSpeedC, const NiPoint3A& arLastFrameMomentumVectorRotationVelocityC, const NiPoint3A& arLastFrameAngularVelocity, const NiPoint3A& arDesiredMovement_WSC, const NiPoint3A& arDesiredOrientation_WSC, const float& arDesiredSpeedC, MovementVector& arOutMovementVector_WS, NiPoint3A& arOutOrientation_WS)
{
    // Q14: the factors written in this order load the epsilon degrees first
    const float fAngleEpsilon = DAT_1438ac5a8 * DAT_1438ac600;

    MovementVector lastFrameMovementVector_WS(arLastFrameMovement_WSC, arLastFrameSpeedC);
    // Q14: aligned stand-in type (see AlignedPoint3A)
    AlignedPoint3A lastframeVector_WS(NiPoint3::ZERO);
    lastFrameMovementVector_WS.GetVector(lastframeVector_WS);
    const float fLastFrameXYSpeed = GetXYSpeed(abCanMoveVerticalC, arLastFrameMovement_WSC, lastframeVector_WS, fAngleEpsilon);
    const bool bLastFrameMoving = fLastFrameXYSpeed >= fMinMovingSpeed;

    const bool bLastFrameRotateTowardsDesired = State.bLastFrameNonAnimatedNoSpeedRotateTowardsDesired;
    State.bLastFrameNonAnimatedNoSpeedRotateTowardsDesired = false;

    MovementVector desiredMovementVector_WS(arDesiredMovement_WSC, arDesiredSpeedC);
    // Q14: aligned stand-in type (see AlignedPoint3A)
    AlignedPoint3A desiredVector_WS(NiPoint3::ZERO);
    desiredMovementVector_WS.GetVector(desiredVector_WS);
    const float fDesiredXYSpeed = GetXYSpeed(abCanMoveVerticalC, arDesiredMovement_WSC, desiredVector_WS, fAngleEpsilon);
    const bool bDesiredMoving = fDesiredXYSpeed >= fMinMovingSpeed;

    MovementVector lastFrameXYMovementVector_WS(NiPoint3(0.0f, 0.0f, arLastFrameMovement_WSC.z), fLastFrameXYSpeed);
    MovementVector desiredXYMovementVector_WS(NiPoint3(0.0f, 0.0f, arDesiredMovement_WSC.z), fDesiredXYSpeed);

    bool bDampenOrientation = true;
    bool bUpdateOrientation = true;
    bool bDampenMovement = true;
    RegisteredInterfaceStandIn* pInterface = pRegisterInterface ? pRegisterInterface->Slot18(DAT_146594890) : 0;
    const bool bInterfaceControlled = pInterface && (!pInterface->Slot10() || !pController->SlotC0());

    // Q14: the branch without the interface is written first
    if (!bInterfaceControlled)
    {
        bDampenOrientation = false;
        if (bLastFrameMoving && BSAngleWrapAndAbs(arLastFrameMovement_WSC.z - arLastFrameOrientation_WSC.z) > fAngleEpsilon)
        {
            desiredXYMovementVector_WS.EulerAngles = static_cast<const NiPoint3&>(lastFrameMovementVector_WS.EulerAngles);
            desiredXYMovementVector_WS.fSpeed = 0.0f;
            bUpdateOrientation = false;
            arOutOrientation_WS.z = arLastFrameOrientation_WSC.z;
        }
        else
        {
            const bool bMovingVertically = !bLastFrameMoving && abCanMoveVerticalC && arLastFrameSpeedC >= fMinMovingSpeed
                && DAT_146594f84 - fabsf(arLastFrameMovement_WSC.x) < fAngleEpsilon;
            const float fFromYaw = bLastFrameMoving ? arLastFrameMovement_WSC.z : arLastFrameOrientation_WSC.z;
            // Q14: the angle wrap is written out here; the game inlines it at this spot, unlike the called BSAngleWrapAndAbs
            float fYawDifference = arDesiredMovement_WSC.z - fFromYaw;
            if (fYawDifference > NI_PI)
                fYawDifference = fmodf(fYawDifference - -NI_PI, 2.0f * NI_PI) - NI_PI;
            else if (fYawDifference < -NI_PI)
                fYawDifference = fmodf(fYawDifference - -NI_PI, 2.0f * NI_PI) + NI_PI;
            fYawDifference = fabsf(fYawDifference);
            if (!bLastFrameMoving)
            {
                if (fYawDifference > ((bDesiredMoving && !bLastFrameRotateTowardsDesired) ? DAT_146594f80 : fAngleEpsilon))
                {
                    bDampenOrientation = true;
                    State.bLastFrameNonAnimatedNoSpeedRotateTowardsDesired = true;
                    bDampenMovement = false;
                    if (bMovingVertically)
                        lastFrameXYMovementVector_WS.EulerAngles = NiPoint3(0.0f, 0.0f, arLastFrameOrientation_WSC.z);
                }
                else if (fYawDifference > fAngleEpsilon)
                {
                    // Q14: the larger speed is chosen into a local, then stored once
                    const float fAcceleratedSpeed = arUpdateData.fMaxAcceleration * arUpdateData.fTimeDelta;
                    const float fSpeed = fAcceleratedSpeed > fMinMovingSpeed ? fAcceleratedSpeed : fMinMovingSpeed;
                    lastFrameXYMovementVector_WS.fSpeed = fSpeed;
                }
            }
            // Q14: the two tests written as nested ifs
            else if (!bDesiredMoving)
            {
                if (fYawDifference > fAngleEpsilon)
                    desiredXYMovementVector_WS.EulerAngles = static_cast<const NiPoint3&>(lastFrameXYMovementVector_WS.EulerAngles);
            }
        }
    }
    else
    {
        if (!abCanStrafeSidewaysC)
        {
            const float fLastFrameYaw = arLastFrameOrientation_WSC.z;
            if (BSAngleWrapAndAbs(arDesiredOrientation_WSC.z - fLastFrameYaw) > fAngleEpsilon
                && BSAngleWrapAndAbs(DAT_146594f90 + arDesiredMovement_WSC.z - fLastFrameYaw) > fAngleEpsilon)
            {
                bDampenOrientation = !bLastFrameMoving;
                if (bLastFrameMoving)
                {
                    arOutOrientation_WS.z = fLastFrameYaw;
                    desiredXYMovementVector_WS.EulerAngles = static_cast<const NiPoint3&>(lastFrameXYMovementVector_WS.EulerAngles);
                    desiredXYMovementVector_WS.fSpeed = 0.0f;
                    bUpdateOrientation = false;
                }
                else
                {
                    bDampenMovement = false;
                    State.bLastFrameNonAnimatedNoSpeedRotateTowardsDesired = true;
                }
            }
        }
        else if (!bLastFrameMoving)
        {
            lastFrameXYMovementVector_WS.EulerAngles = static_cast<const NiPoint3&>(desiredXYMovementVector_WS.EulerAngles);
        }
    }

    arOutMovementVector_WS = lastFrameXYMovementVector_WS;

    if (bDampenMovement)
    {
        const float fMinRotationalAcceleration = fAngleEpsilon / arUpdateData.fTimeDelta;
        float fRotationalAcceleration = arUpdateData.fTimeDelta * arUpdateData.fAngleAcceleration;
        if (!(fRotationalAcceleration > fMinRotationalAcceleration))
            fRotationalAcceleration = fMinRotationalAcceleration;
        NiPoint3A maxRotationalVelocityThisFrame;
        maxRotationalVelocityThisFrame.x = fabsf(arLastFrameMomentumVectorRotationVelocityC.x) + fRotationalAcceleration;
        maxRotationalVelocityThisFrame.y = fabsf(arLastFrameMomentumVectorRotationVelocityC.y) + fRotationalAcceleration;
        maxRotationalVelocityThisFrame.z = fabsf(arLastFrameMomentumVectorRotationVelocityC.z) + fRotationalAcceleration;
        const NiPoint3& kMaxRotationSpeed = arUpdateData.MaxRotationSpeed;
        maxRotationalVelocityThisFrame.x = Clamp(maxRotationalVelocityThisFrame.x, -kMaxRotationSpeed.x, kMaxRotationSpeed.x);
        maxRotationalVelocityThisFrame.y = Clamp(maxRotationalVelocityThisFrame.y, -kMaxRotationSpeed.y, kMaxRotationSpeed.y);
        maxRotationalVelocityThisFrame.z = Clamp(maxRotationalVelocityThisFrame.z, -kMaxRotationSpeed.z, kMaxRotationSpeed.z);
        MovementUtils::DampenMovementVector(lastFrameXYMovementVector_WS, desiredXYMovementVector_WS, arUpdateData.fMaxAcceleration, arUpdateData.fMaxDeceleration, maxRotationalVelocityThisFrame, arUpdateData.fTimeDelta, arOutMovementVector_WS);

        if (bInterfaceControlled && bLastFrameMoving && bDesiredMoving)
        {
            const float fDesiredYaw = desiredXYMovementVector_WS.EulerAngles.z;
            if (BSAngleWrapAndAbs(fDesiredYaw - lastFrameXYMovementVector_WS.EulerAngles.z) >= DAT_1438ac618 * DAT_1438ac5a8
                && arOutMovementVector_WS.fSpeed < fMinMovingSpeed)
            {
                arOutMovementVector_WS.EulerAngles = static_cast<const NiPoint3&>(desiredXYMovementVector_WS.EulerAngles);
                arOutMovementVector_WS.fSpeed = fMinMovingSpeed;
            }
        }
    }

    if (bUpdateOrientation)
    {
        if (!bDampenOrientation)
        {
            arOutOrientation_WS = arOutMovementVector_WS.fSpeed >= fMinMovingSpeed ? arOutMovementVector_WS.EulerAngles : arLastFrameOrientation_WSC;
        }
        else
        {
            const float fTargetYaw = bInterfaceControlled ? arDesiredOrientation_WSC.z : desiredXYMovementVector_WS.EulerAngles.z;
            // Q14: the angle wrap is written out here as well
            float fYawDifference = fTargetYaw - arLastFrameOrientation_WSC.z;
            if (fYawDifference > NI_PI)
                fYawDifference = fmodf(fYawDifference - -NI_PI, 2.0f * NI_PI) - NI_PI;
            else if (fYawDifference < -NI_PI)
                fYawDifference = fmodf(fYawDifference - -NI_PI, 2.0f * NI_PI) + NI_PI;
            float dampedYawVelocity = arLastFrameAngularVelocity.z;
            FUN_142553f60(dampedYawVelocity, fYawDifference, arUpdateData.fTimeDelta, -arUpdateData.MaxRotationSpeed.z, arUpdateData.MaxRotationSpeed.z, arUpdateData.fAngleAcceleration, dampedYawVelocity);
            // Q14: aligned stand-in type for the temporary (see AlignedPoint3A)
            arOutOrientation_WS = AlignedPoint3A(NiPoint3(0.0f, 0.0f, dampedYawVelocity * arUpdateData.fTimeDelta + arLastFrameOrientation_WSC.z));
            if (!bInterfaceControlled)
                arOutMovementVector_WS.EulerAngles = static_cast<const NiPoint3&>(arOutOrientation_WS);
        }
    }

    if (abCanMoveVerticalC)
    {
        // Q14: the last frame's vertical component read once into a local
        const float fLastZ = lastframeVector_WS.z;
        const float fVertical = LimitChange(desiredVector_WS.z - fLastZ, arUpdateData.fMaxAcceleration * arUpdateData.fTimeDelta) + fLastZ;
        const float fVerticalSpeed = fabsf(fVertical);
        if (fVerticalSpeed >= fMinMovingSpeed)
        {
            const float fSpeed = sqrtf(fVerticalSpeed * fVerticalSpeed + arOutMovementVector_WS.fSpeed * arOutMovementVector_WS.fSpeed);
            const float fSine = fVerticalSpeed / fSpeed;
            arOutMovementVector_WS.fSpeed = fSpeed;
            // Q14: the sine clamped through the helper, then the sign chosen
            const float fClampedSine = Clamp(fSine, 0.0f, 1.0f);
            float fSign = 1.0f;
            if (fVertical > 0.0f)
                fSign = -1.0f;
            arOutMovementVector_WS.EulerAngles.x = asinf(fClampedSine) * fSign;
        }
    }
}
}   // namespace f4m_142552fc0
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
