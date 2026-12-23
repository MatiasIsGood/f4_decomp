// src/f4staging/f4blk_1424f0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <DirectXMath.h>
#include "NiPoint3.h"
#include "IMovementInterface.h"
#include "NiPoint3A.h"

// @f4 0x1424f3eb0
namespace f4m_1424f3eb0 {
class __declspec(align(16)) NiPoint4
{
public:
    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 entry[3];
};

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

struct IdleMovementData
{
    IdleMovementData();
    __declspec(align(16)) NiPoint3A kUnknown00;    // meaning unknown; a position offset
    __declspec(align(16)) NiPoint3A kUnknown10;    // meaning unknown; euler angles
    NiPoint4 kUnknown20;    // meaning unknown
    NiPoint4 kUnknown30;    // meaning unknown
    NiPoint4 kUnknown40;    // meaning unknown
    NiPoint4 kUnknown50;    // meaning unknown
    NiPoint4 kUnknown60;    // meaning unknown
    NiPoint4 kUnknown70;    // meaning unknown
    NiPoint4 kUnknown80;    // meaning unknown
    NiPoint4 kUnknown90;    // meaning unknown
    uint64_t uiUnknownA0;    // meaning unknown
    uint64_t uiUnknownA8;    // meaning unknown
    uint32_t uiUnknownB0;    // meaning unknown
    float fUnknownB4[4];    // meaning unknown
    bool bUnknownC4;    // meaning unknown
};

struct IdleResultMovementData : IdleMovementData
{
    IdleResultMovementData() : uiUnknownD8(0) {}
    BSFixedString UnknownD0;    // meaning unknown
    uint32_t uiUnknownD8;    // meaning unknown
};

class MovementCorrection
{
public:
    MovementCorrection();
    ~MovementCorrection();
    void SetupCorrectionFixedDelta(const IdleResultMovementData& arIdleData, const NiPoint3& arDelta, const NiPoint3& arAngleDelta);
    void SetupCorrectionUpdateToFaceTarget(const IdleResultMovementData& arIdleData, const NiPoint3& arTargetPos, const NiPoint3& arTargetAngle, const NiPoint3& arVelocity, const NiPoint3& arAngularVelocity);
    NiPoint4 kUnknown00;    // meaning unknown; size from the stack frame
    NiPoint4 kUnknown10;
    NiPoint4 kUnknown20;
    NiPoint4 kUnknown30;
    NiPoint4 kUnknown40;
    NiPoint4 kUnknown50;
    NiPoint4 kUnknown60;
    NiPoint4 kUnknown70;
    NiPoint4 kUnknown80;
};

struct IMovementState : IMovementInterface
{
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void GetLocation(NiPoint3A& arLocation) const;   // name is a guess
    void GetCCRotation(NiMatrix3& arRotation) const;
};

class IMovementSelectIdle : public IMovementInterface
{
public:
    enum MOVEMENT_IDLE_TYPE {};
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual bool PlayIdle(uint32_t auiIdle, const BSFixedString& arIdleName, const MovementCorrection& arCorrection, void* apMovementData);   // name is a guess
};

class IMovementQueryPathFollowing : public IMovementInterface
{
public:
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual bool GetPointAlongPath(float afDistance, NiPoint3& arPoint) const;   // name is a guess
};

class IMovementQueryState : public IMovementInterface
{
public:
    virtual void UnknownVirtual08();
    virtual bool IsMoving() const;   // name is a guess
};

struct CurrentMovementData
{
    __declspec(align(16)) NiPoint3A kUnknown00;
    __declspec(align(16)) NiPoint3A kUnknown10;
};

struct DesiredMovementData
{
    __declspec(align(16)) NiPoint3A kUnknown00;
    __declspec(align(16)) NiPoint3A Rotation;    // name is a guess
    __declspec(align(16)) NiPoint3A Velocity;    // name is a guess
    __declspec(align(16)) NiPoint3A kUnknown30;
};

struct IdleSelectionMovementData
{
    IMovementSelectIdle::MOVEMENT_IDLE_TYPE eType;
    CurrentMovementData CurrentMovement;
    DesiredMovementData DesiredMovement;
};

class MovementManager
{
public:
    virtual ~MovementManager();
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;    // its address is passed on as the movement data


};

namespace MovementUtils
{
void WrapEulerAngleVector(NiPoint3A& arAngles);
void ComputeRotationFromEulerAngles(float afX, float afY, float afZ, NiMatrix3& arRotation);
}

extern const DirectX::XMVECTORI32 DAT_142c4a520;   // DirectX::g_XMInfinity
extern const float DAT_142c52e94;
extern const NiPoint3 DAT_145c08da0;               // NiPoint3::ZERO
extern MovementManager* DAT_146593dc0;             // MovementManager::pInstanceS
extern const float DAT_1438a48c4;                  // fMinMoveSpeedSqrS
extern const NiPoint3 DAT_1438a48d8;               // WorldForwardS

namespace MovementSelectIdleUtils
{
    bool PickLargeDeltaWithPathIdle(const IMovementState& arStateC, IMovementSelectIdle& arSelectIdleInterface, const IMovementQueryPathFollowing& arPathFollowingInterfaceC, const IdleSelectionMovementData& arMovementDataC, float afDeceleration, float afDistanceToGoal, float afSpeedAtGoal, bool abCheckFinalHeadingC, bool abAllowTurn, IdleResultMovementData& arResultData);
    bool PickAndPlayLargeDeltaWithPathIdle(IMovementState const& arStateC, IMovementSelectIdle& arSelectIdleInterface, IMovementQueryPathFollowing const& arPathFollowingInterfaceC, IdleSelectionMovementData const& arMovementDataC, IMovementQueryState const& arQueryState, float afDeceleration, float afDistanceToGoal, float afSpeedAtGoal, bool abCheckFinalHeadingC);
}

inline DirectX::XMVECTOR LoadPoint(const NiPoint3A& arPoint)
{
    return _mm_load_ps(&arPoint.x);
}

inline void StorePoint(NiPoint3A& arPoint, DirectX::FXMVECTOR aValue)
{
    _mm_store_ps(&arPoint.x, aValue);
}

// x * row0 + y * row1 + z * row2
inline DirectX::XMVECTOR RotateVector(const NiMatrix3& arMatrix, DirectX::FXMVECTOR aVector)
{
    using namespace DirectX;
    XMVECTOR result = XMVectorMultiply(XMVectorSplatX(aVector), _mm_load_ps(&arMatrix.entry[0].x));
    result = XMVectorAdd(result, XMVectorMultiply(XMVectorSplatY(aVector), _mm_load_ps(&arMatrix.entry[1].x)));
    return XMVectorAdd(result, XMVectorMultiply(XMVectorSplatZ(aVector), _mm_load_ps(&arMatrix.entry[2].x)));
}

// Length, or zero when it is infinite.
inline float VectorLength(DirectX::FXMVECTOR aVector)
{
    using namespace DirectX;
    XMVECTOR length = XMVector3Length(aVector);
    return XMVectorGetX(XMVectorAndInt(length, XMVectorNotEqual(DAT_142c4a520, length)));
}

// Unit vector, or zero when the length is zero or infinite.
inline DirectX::XMVECTOR SafeNormalize3(DirectX::FXMVECTOR aVector)
{
    using namespace DirectX;
    XMVECTOR length = XMVectorSqrt(XMVector3Dot(aVector, aVector));
    XMVECTOR result = XMVectorAndInt(XMVectorDivide(aVector, length), XMVectorNotEqual(length, XMVectorZero()));
    return XMVectorAndInt(result, XMVectorNotEqual(length, DAT_142c4a520));
}

// src: PC_PDB_2019 0x1424f3eb0
bool MovementSelectIdleUtils::PickAndPlayLargeDeltaWithPathIdle(IMovementState const& arStateC, IMovementSelectIdle& arSelectIdleInterface, IMovementQueryPathFollowing const& arPathFollowingInterfaceC, IdleSelectionMovementData const& arMovementDataC, IMovementQueryState const& arQueryState, float afDeceleration, float afDistanceToGoal, float afSpeedAtGoal, bool abCheckFinalHeadingC)
{
    using namespace DirectX;
    IdleResultMovementData resultData;
    bool bPlayed = false;
    if (PickLargeDeltaWithPathIdle(arStateC, arSelectIdleInterface, arPathFollowingInterfaceC, arMovementDataC, afDeceleration, afDistanceToGoal, afSpeedAtGoal, abCheckFinalHeadingC, !abCheckFinalHeadingC, resultData))
    {
        NiMatrix3 actorCCRot;
        arStateC.GetCCRotation(actorCCRot);
        __declspec(align(16)) NiPoint3A idleEndLoc;
        arStateC.GetLocation(idleEndLoc);
        StorePoint(idleEndLoc, XMVectorAdd(RotateVector(actorCCRot, LoadPoint(resultData.kUnknown00)), LoadPoint(idleEndLoc)));

        XMVECTOR length = XMVector3Length(LoadPoint(resultData.kUnknown00));
        float fDistance = XMVectorGetX(XMVectorAndInt(length, XMVectorNotEqual(DAT_142c4a520, length)));
        __declspec(align(16)) NiPoint3A closestPointOnPath;
        closestPointOnPath.x = DAT_145c08da0.x;
        closestPointOnPath.y = DAT_145c08da0.y;
        closestPointOnPath.z = DAT_145c08da0.z;
        if (!(fDistance > DAT_142c52e94) || arPathFollowingInterfaceC.GetPointAlongPath(fDistance, closestPointOnPath))
        {
            bPlayed = true;
            __declspec(align(16)) NiPoint3A orientationAngleCorrection;
            StorePoint(orientationAngleCorrection, XMVectorSubtract(LoadPoint(arMovementDataC.DesiredMovement.Rotation), LoadPoint(resultData.kUnknown10)));
            MovementUtils::WrapEulerAngleVector(orientationAngleCorrection);
            orientationAngleCorrection.y = 0.0f;

            NiMatrix3 desiredOrientationChange;
            MovementUtils::ComputeRotationFromEulerAngles(resultData.kUnknown10.z, resultData.kUnknown10.x, resultData.kUnknown10.y, desiredOrientationChange);
            const NiPoint3& direction = XMVectorGetX(XMVector3LengthSq(LoadPoint(arMovementDataC.DesiredMovement.Velocity))) >= DAT_1438a48c4 ? arMovementDataC.DesiredMovement.Velocity : DAT_1438a48d8;
            __declspec(align(16)) NiPoint3A desiredMovementVector;
            desiredMovementVector.x = desiredOrientationChange.entry[0].x * direction.x + desiredOrientationChange.entry[1].x * direction.y + desiredOrientationChange.entry[2].x * direction.z;
            desiredMovementVector.y = desiredOrientationChange.entry[0].y * direction.x + desiredOrientationChange.entry[1].y * direction.y + desiredOrientationChange.entry[2].y * direction.z;
            desiredMovementVector.z = desiredOrientationChange.entry[0].z * direction.x + desiredOrientationChange.entry[1].z * direction.y + desiredOrientationChange.entry[2].z * direction.z;
            __declspec(align(16)) NiPoint3A unitMovement;
            StorePoint(unitMovement, SafeNormalize3(LoadPoint(desiredMovementVector)));
            __declspec(align(16)) NiPoint3A movement;
            StorePoint(movement, XMVectorScale(LoadPoint(unitMovement), VectorLength(LoadPoint(resultData.kUnknown00))));

            MovementCorrection correction;
            if (!arQueryState.IsMoving())
            {
                correction.SetupCorrectionUpdateToFaceTarget(resultData, idleEndLoc, orientationAngleCorrection, DAT_145c08da0, DAT_145c08da0);
            }
            else
            {
                StorePoint(desiredMovementVector, RotateVector(actorCCRot, XMVectorSubtract(LoadPoint(movement), LoadPoint(resultData.kUnknown00))));
                correction.SetupCorrectionFixedDelta(resultData, desiredMovementVector, orientationAngleCorrection);
            }
            arSelectIdleInterface.PlayIdle(resultData.uiUnknownD8, resultData.UnknownD0, correction, &DAT_146593dc0->uiUnknown28);
        }
    }
    return bPlayed;
}
}   // namespace f4m_1424f3eb0
