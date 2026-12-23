// src/f4staging/f4blk_142540000_7_f2_mnipoint3copy-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <DirectXMath.h>

// @f4 0x142547090
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_142547090 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    float w;
};

class __declspec(align(16)) NiPoint4
{
public:
    float x, y, z, w;
};

class NiMatrix3
{
public:
    bool ToEulerAnglesZXY(float& arfZAngle, float& arfXAngle, float& arfYAngle) const;

    NiPoint4 m_pEntry[3];
};

class NiQuaternion
{
public:
    void FromRotation(const NiMatrix3& arRotation);
    void ToRotation(NiMatrix3& arRotation) const;

    float m_fW, m_fX, m_fY, m_fZ;
};

namespace Movement
{
    struct MaxSpeeds
    {
        enum { DIRECTION_FORWARD = 2 };   // name is a guess
        enum { SPEED_RUN = 2 };           // name is a guess (ModifyRunTranslationSpeeds scales column 2)

        MaxSpeeds()
        {
            for (int i = 0; i < 7; ++i)
                for (int j = 0; j < 4; ++j)
                    fSpeeds[i][j] = 0.0f;
        }

        float fSpeeds[7][4];   // name is a guess
    };
}

namespace MovementUtils
{
    void ComputeRotationFromEulerAngles(float afZAngle, float afXAngle, float afYAngle, NiMatrix3& arRotation);
    float CalcTimeDeltaAdjustedGain(float afGain, float afTimeDelta);
    void WrapEulerAngleVector(NiPoint3A& arAngles);
    void InterpolateVector(const NiPoint3& arFrom, const NiPoint3& arTo, float afGain, NiPoint3& arResult);
}

namespace
{
    void Interpolate(const NiQuaternion& arFrom, const NiQuaternion& arTo, float afGain, NiQuaternion& arResult);
    void WrapAngles(float& arfFrom, float& arfTo);
}

class IMovementState
{
public:
    virtual ~IMovementState();

    float GetMovementSpeed() const { return DoGetMovementSpeed(); }   // 0x140023570
    float GetMinSpeed() const;
    bool IsHovering() const { return DoIsHovering(); }                // 0x1406e6da0

    virtual unsigned int DoGetNumericID() const;
    virtual void UnknownVirtual10() const;
    virtual void DoGetLocation(NiPoint3& arLocation) const;
    virtual void DoGetEulerAngles(NiPoint3& arAngles) const;
    virtual float DoGetMovementSpeed() const;
    virtual void UnknownVirtual30() const;
    virtual void UnknownVirtual38() const;
    virtual void DoGetRotationSpeed(NiPoint3& arSpeed) const;   // name is a guess (slot before DoGetMovementRotation)
    virtual void DoGetMovementRotation(NiPoint3& arRotation) const;
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds& arSpeeds) const;
    virtual float DoGetMovementRadius() const;
    virtual float DoGetMovementWidth() const;
    virtual float DoGetMovementLength() const;
    virtual float DoGetMovementHeight() const;
    virtual void UnknownVirtual78() const;
    virtual float DoGetLookingHeight() const;
    virtual float DoGetPathingRadius() const;
    virtual void UnknownVirtual90() const;
    virtual void UnknownVirtual98() const;
    virtual float DoGetFlightAngleGain() const;
    virtual void UnknownVirtualA8() const;
    virtual void UnknownVirtualB0() const;
    virtual void UnknownVirtualB8() const;
    virtual bool DoCanRotate() const;
    virtual void UnknownVirtualC8() const;
    virtual void DoGetFaceTargetSource(NiPoint3& arSource, NiPoint3& arTarget) const;
    virtual void UnknownVirtualD8() const;
    virtual bool DoShouldDecelerateToStop(float afSpeed, float& arfDistance) const;
    virtual void DoGetMaxAngles(NiPoint3& arAngles) const;
    virtual void UnknownVirtualF0() const;
    virtual void UnknownVirtualF8() const;
    virtual bool DoIsHovering() const;   // name from IMovementState::IsHovering
};

struct MovementHandlerUpdateDataSmallDelta
{
    unsigned char pad_0000[0xa0];
    NiPoint3 TargetAngles;     // 0xa0 (name is a guess)
    unsigned char pad_00ac[0x18];
    float fTimeDelta;          // 0xc4
};

struct MovementHandlerOutputDataSmallDelta
{
    NiPoint3A Angle;           // 0x00
    NiPoint3A RotationSpeed;   // 0x10
};

struct MovementHandlerAgentUpdateDataSmallDelta
{
    MovementHandlerUpdateDataSmallDelta& rUpdateData;       // 0x00
    MovementHandlerOutputDataSmallDelta& rOutputDataSoFar;  // 0x08
};

class MovementAgent
{
public:
    virtual ~MovementAgent();

    unsigned int uiUnknown08;          // meaning unknown
    IMovementState* pMovementState;    // 0x10
};

struct IMovementHandlerAgent
{
    virtual ~IMovementHandlerAgent();
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData) = 0;
};

class MovementHandlerAgent : public MovementAgent, public IMovementHandlerAgent {};

struct MovementHandlerAgentAngleGain : public MovementHandlerAgent
{
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData);
};

extern const NiPoint3 DAT_145c08da0;   // NiPoint3::ZERO
extern float DAT_1438aa6e8;   // 0.75: lowest speed scale of the gain (name unknown)
extern float DAT_1438aa700;   // 0.5: gain scale for the rotation speed (name unknown)

// src: PC_PDB_2019 0x142547090
void MovementHandlerAgentAngleGain::UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData)
{
    using namespace DirectX;

    if (arUpdateData.rUpdateData.fTimeDelta != 0.0f)
    {
        NiPoint3A anglesCurrent;
        pMovementState->DoGetEulerAngles(anglesCurrent);
        NiMatrix3 rotCurrent;
        MovementUtils::ComputeRotationFromEulerAngles(anglesCurrent.z, anglesCurrent.x, anglesCurrent.y, rotCurrent);
        NiQuaternion quatCurrent;
        quatCurrent.FromRotation(rotCurrent);

        const NiPoint3& targetAngles = arUpdateData.rUpdateData.TargetAngles;
        NiMatrix3 rotTarget;
        MovementUtils::ComputeRotationFromEulerAngles(targetAngles.z, targetAngles.x, targetAngles.y, rotTarget);
        NiQuaternion quatTarget;
        quatTarget.FromRotation(rotTarget);

        Movement::MaxSpeeds maxSpeeds;
        pMovementState->DoGetCurrentMaxSpeeds(maxSpeeds);
        float fMaxSpeed = maxSpeeds.fSpeeds[Movement::MaxSpeeds::DIRECTION_FORWARD][Movement::MaxSpeeds::SPEED_RUN];
        float fGain = pMovementState->DoGetFlightAngleGain();
        fGain = MovementUtils::CalcTimeDeltaAdjustedGain(fGain, arUpdateData.rUpdateData.fTimeDelta);
        float fSpeedScale = pMovementState->GetMovementSpeed();
        fSpeedScale = fMaxSpeed > 0.0f ? fSpeedScale / fMaxSpeed : DAT_1438aa6e8;
        if (fSpeedScale > 1.0f)
            fSpeedScale = 1.0f;
        else if (fSpeedScale < DAT_1438aa6e8)
            fSpeedScale = DAT_1438aa6e8;
        fGain *= fSpeedScale;

        NiMatrix3 rotResult;
        {
            NiQuaternion quatResult;
            Interpolate(quatCurrent, quatTarget, fGain, quatResult);
            quatResult.ToRotation(rotResult);
        }
        NiPoint3A anglesResult;
        rotResult.ToEulerAnglesZXY(anglesResult.z, anglesResult.x, anglesResult.y);
        MovementUtils::WrapEulerAngleVector(anglesResult);
        MovementUtils::WrapEulerAngleVector(anglesCurrent);

        bool bTooSlow = pMovementState->GetMovementSpeed() < pMovementState->GetMinSpeed();
        if (pMovementState->IsHovering() || bTooSlow)
        {
            WrapAngles(anglesCurrent.x, anglesResult.x);
            WrapAngles(anglesCurrent.y, anglesResult.y);
            WrapAngles(anglesCurrent.z, anglesResult.z);
            XMVECTOR angleDelta = XMVectorSubtract(_mm_load_ps(&anglesResult.x), _mm_load_ps(&anglesCurrent.x));
            NiPoint3 targetRotationSpeed;
            targetRotationSpeed.x = XMVectorGetX(angleDelta);
            targetRotationSpeed.y = XMVectorGetY(angleDelta);
            targetRotationSpeed.z = XMVectorGetZ(angleDelta);
            targetRotationSpeed *= 1.0f / arUpdateData.rUpdateData.fTimeDelta;
            NiPoint3 rotationSpeed;
            pMovementState->DoGetRotationSpeed(rotationSpeed);
            MovementUtils::InterpolateVector(rotationSpeed, targetRotationSpeed, DAT_1438aa700 * fGain, arUpdateData.rOutputDataSoFar.RotationSpeed);
        }
        else
        {
            _mm_store_ps(&arUpdateData.rOutputDataSoFar.RotationSpeed.x, XMVectorSubtract(_mm_load_ps(&anglesResult.x), _mm_load_ps(&anglesCurrent.x)));
            MovementUtils::WrapEulerAngleVector(arUpdateData.rOutputDataSoFar.RotationSpeed);
            _mm_store_ps(&arUpdateData.rOutputDataSoFar.RotationSpeed.x, XMVectorMultiply(XMVectorReciprocal(XMVectorReplicate(arUpdateData.rUpdateData.fTimeDelta)), _mm_load_ps(&arUpdateData.rOutputDataSoFar.RotationSpeed.x)));
        }
    }
    else
    {
        static_cast<NiPoint3&>(arUpdateData.rOutputDataSoFar.RotationSpeed) = DAT_145c08da0;
    }
}
}   // namespace f4m_142547090
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
