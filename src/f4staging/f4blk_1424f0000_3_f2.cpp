// src/f4staging/f4blk_1424f0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include "NiPoint3.h"

// @f4 0x1424f34f0
#pragma push_macro("NI_TWO_PI")
namespace f4m_1424f34f0 {
extern const __m128 DAT_142c4a520;  // positive infinity in every lane
extern const float DAT_1465946e4;   // fMaxAngleToConsiderForwardC
extern const float DAT_1465946e8;   // fMaxForwardAngleSC
extern const float DAT_1465946ec;   // DEG_135

// The 16-byte aligned vector, with Gamebryo NiPoint3::Length in SIMD form. // src: reasoned
class NiPoint3A : public NiPoint3
{
public:
    float Length() const
    {
        __m128 v = _mm_load_ps(&x);
        __m128 sq = _mm_mul_ps(v, v);
        __m128 t = _mm_shuffle_ps(sq, sq, 0x66);
        sq = _mm_add_ss(sq, t);
        t = _mm_shuffle_ps(t, t, 0x55);
        sq = _mm_add_ss(sq, t);
        sq = _mm_shuffle_ps(sq, sq, 0);
        __m128 root = _mm_sqrt_ps(sq);
        return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(DAT_142c4a520, root), root));
    }

    unsigned char pad_000c[0x4];
};

const float NI_PI = 3.1415927f;
#define NI_TWO_PI 6.2831855f

namespace IMovementSelectIdle
{
    enum MOVEMENT_IDLE_TYPE
    {
    };
}

namespace Movement
{
    // Speeds per direction row; each row holds the speeds of one direction. // src: reasoned
    struct MaxSpeeds
    {
        float fSpeeds[7][4];  // 0x00
    };
}

struct CurrentMovementData
{
    NiPoint3A Speed;          // 0x00 // src: reasoned
    NiPoint3A RotationSpeed;  // 0x10 // src: reasoned
};

struct DesiredMovementData
{
    NiPoint3A Position;     // 0x00 // src: reasoned
    NiPoint3A Orientation;  // 0x10 // src: reasoned
    NiPoint3A Speed;        // 0x20 // src: reasoned
    NiPoint3A RotationSpeed;  // 0x30 // src: reasoned
};

struct IdleSelectionMovementData
{
    IMovementSelectIdle::MOVEMENT_IDLE_TYPE eType;  // 0x00
    __declspec(align(16)) CurrentMovementData CurrentMovement;  // 0x10
    DesiredMovementData DesiredMovement;  // 0x30
    Movement::MaxSpeeds Speeds;           // 0x70
    bool bRequestQuickTurn;               // 0xe0
};

namespace MovementLargeDelta
{
    enum SPEED { STANDING, WALKING, RUNNING };
    enum FROM_DIRECTION { FROM_FORWARD, FROM_RIGHT, FROM_BACKWARD, FROM_LEFT };
    enum TO_DIRECTION { TO_FORWARD, TO_RIGHT, TO_BACKWARD, TO_LEFT, TO_TURN_RIGHT, TO_TURN_BACKWARD, TO_TURN_LEFT };

    struct CurrentState
    {
        SPEED eSpeed;              // 0x00
        FROM_DIRECTION eDirection;  // 0x04
    };

    struct DesiredState
    {
        SPEED eSpeed;            // 0x00
        TO_DIRECTION eDirection;  // 0x04
    };

    struct IdleSelectionData
    {
        CurrentState FromState;  // 0x00
        DesiredState ToState;    // 0x08
    };

    void GenerateIdleSelectionEnums(const IdleSelectionMovementData& arSelectionData, IdleSelectionData& arOutIdleEnums);
}

// NiPoint3::GetZAngleFromVector (not declared by NiPoint3.h, so called as a free function on the vector)
float FUN_141b8f780(const NiPoint3* apVector);

// Wraps an angle into [-pi, pi]. // src: symbol map 0x14070b4d0
// @f4-second-body 0x14070b4d0
__forceinline float BSAngleWrap(float afAngle)
{
    if (afAngle > NI_PI)
        return fmodf(afAngle - -NI_PI, NI_TWO_PI) - NI_PI;
    else if (afAngle < -NI_PI)
        return fmodf(afAngle - -NI_PI, NI_TWO_PI) + NI_PI;
    return afAngle;
}


// src: PC_PDB_2019 0x1424f34f0
void MovementLargeDelta::GenerateIdleSelectionEnums(const IdleSelectionMovementData& arSelectionData, IdleSelectionData& arOutIdleEnums)
{
    const NiPoint3A& rDesiredSpeed = arSelectionData.DesiredMovement.Speed;
    float fCurrentSpeed = arSelectionData.CurrentMovement.Speed.Length();
    float fDesiredSpeed = rDesiredSpeed.Length();

    int iSideRow = rDesiredSpeed.x >= 0.0f;
    int iForwardRow = (rDesiredSpeed.y < 0.0f) + 2;
    int iRow = fabsf(rDesiredSpeed.x) > fabsf(rDesiredSpeed.y) ? iSideRow : iForwardRow;
    float fRunThreshold = (arSelectionData.Speeds.fSpeeds[iRow][2] + arSelectionData.Speeds.fSpeeds[iRow][1]) * 0.5f;

    if (fCurrentSpeed < 5.0f)
    {
        arOutIdleEnums.FromState.eSpeed = STANDING;
        arOutIdleEnums.FromState.eDirection = FROM_FORWARD;
    }
    else
    {
        arOutIdleEnums.FromState.eSpeed = fCurrentSpeed < fRunThreshold ? WALKING : RUNNING;

        float fHeading;
        if (arSelectionData.CurrentMovement.Speed.x == 0.0f && arSelectionData.CurrentMovement.Speed.y == 0.0f)
            fHeading = 0.0f;
        else
            fHeading = BSAngleWrap(FUN_141b8f780(&arSelectionData.CurrentMovement.Speed));

        float fAbsHeading = fabsf(fHeading);
        if (fAbsHeading < DAT_1465946e4)
            arOutIdleEnums.FromState.eDirection = FROM_FORWARD;
        else if (fAbsHeading >= DAT_1465946ec)
            arOutIdleEnums.FromState.eDirection = FROM_BACKWARD;
        else
            arOutIdleEnums.FromState.eDirection = fHeading > 0.0f ? FROM_RIGHT : FROM_LEFT;
    }

    if (fDesiredSpeed < 5.0f)
        arOutIdleEnums.ToState.eSpeed = STANDING;
    else
        arOutIdleEnums.ToState.eSpeed = fRunThreshold - fDesiredSpeed <= -0.0001f ? RUNNING : WALKING;

    float fOrientation = BSAngleWrap(arSelectionData.DesiredMovement.Orientation.z);

    if (fabsf(fOrientation) < DAT_1465946e8)
    {
        float fHeading;
        if (rDesiredSpeed.x == 0.0f && rDesiredSpeed.y == 0.0f)
            fHeading = 0.0f;
        else
            fHeading = BSAngleWrap(FUN_141b8f780(&rDesiredSpeed));

        float fAbsHeading = fabsf(fHeading);
        if (fAbsHeading < DAT_1465946e4)
            arOutIdleEnums.ToState.eDirection = TO_FORWARD;
        else if (fAbsHeading >= DAT_1465946ec)
            arOutIdleEnums.ToState.eDirection = TO_BACKWARD;
        else
            arOutIdleEnums.ToState.eDirection = fHeading > 0.0f ? TO_RIGHT : TO_LEFT;
    }
    else if (fOrientation > 0.0f)
        arOutIdleEnums.ToState.eDirection = fOrientation < DAT_1465946ec ? TO_TURN_RIGHT : TO_TURN_BACKWARD;
    else
        arOutIdleEnums.ToState.eDirection = fOrientation > -DAT_1465946ec ? TO_TURN_LEFT : TO_TURN_BACKWARD;
}
}   // namespace f4m_1424f34f0
#pragma pop_macro("NI_TWO_PI")
