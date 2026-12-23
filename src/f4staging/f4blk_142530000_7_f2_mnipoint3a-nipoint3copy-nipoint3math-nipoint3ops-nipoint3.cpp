// src/f4staging/f4blk_142530000_7_f2_mnipoint3a-nipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "IMovementInterface.h"
#include "Setting.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x142537360
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_142537360 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

// Inline point operations use the three matrix entries as columns.
inline NiPoint3 Rotate(const NiMatrix3& rot, const NiPoint3& pt)
{
    const float fY = pt.y;
    const float fX = pt.x;
    const float fZ = pt.z;
    NiPoint3 kResult;
    kResult.x = rot.m_pEntry[0].v.x * fX + rot.m_pEntry[1].v.x * fY + rot.m_pEntry[2].v.x * fZ;
    kResult.y = rot.m_pEntry[0].v.y * fX + rot.m_pEntry[1].v.y * fY + rot.m_pEntry[2].v.y * fZ;
    kResult.z = rot.m_pEntry[0].v.z * fX + rot.m_pEntry[1].v.z * fY + rot.m_pEntry[2].v.z * fZ;
    return kResult;
}

// The transform scales and translates three coordinates using aligned SIMD loads.
class __declspec(align(16)) AlignedPoint : public NiPoint3A
{
public:
    using NiPoint3A::operator=;
};

inline AlignedPoint Transform(const NiTransform& t, const NiPoint3& kPoint)
{
    AlignedPoint kTranslate;
    kTranslate.x = t.m_Translate.x;
    kTranslate.y = t.m_Translate.y;
    kTranslate.z = t.m_Translate.z;
    const float fY = kPoint.y;
    const float fX = kPoint.x;
    const float fZ = kPoint.z;
    AlignedPoint kResult;
    kResult.x = t.m_Rotate.m_pEntry[0].v.x * fX + t.m_Rotate.m_pEntry[1].v.x * fY + t.m_Rotate.m_pEntry[2].v.x * fZ;
    kResult.y = t.m_Rotate.m_pEntry[0].v.y * fX + t.m_Rotate.m_pEntry[1].v.y * fY + t.m_Rotate.m_pEntry[2].v.y * fZ;
    kResult.z = t.m_Rotate.m_pEntry[0].v.z * fX + t.m_Rotate.m_pEntry[1].v.z * fY + t.m_Rotate.m_pEntry[2].v.z * fZ;
    kResult = _mm_mul_ps(_mm_load_ps(&kResult.x), _mm_set1_ps(t.m_fScale));
    kResult = _mm_add_ps(_mm_load_ps(&kTranslate.x), _mm_load_ps(&kResult.x));
    return kResult;
}

class BSPathingLocation;

// src: PC_PDB_2019 (bspathfinding/imovementstate.h; slot names as in the verified 0x1425528f0)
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

    void GetEulerAngles(NiPoint3& arAngles) const { DoGetEulerAngles(arAngles); }
    float GetMovementSpeed() const { return DoGetMovementSpeed(); }
    void GetRotationSpeed(NiPoint3& arSpeed) const { DoGetRotationSpeed(arSpeed); }
    void GetDirectionVector(NiPoint3& arDirection, bool abFlag) const;        // 0x1424cb200
    void GetCCTransform(NiTransform& arTransform) const;                      // 0x1424cb6d0
    ~IMovementState() throw() {}
};

// src: PC_PDB_2019 (MovementCorrectionData, 116 bytes)
struct MovementCorrectionData
{
    NiPoint3 TargetLocation;
    NiPoint3 TargetRotation;
    NiPoint3 TranslationCorrection;
    NiPoint3 RotationCorrection;
    NiPoint3 StartVelocity;
    NiPoint3 EndVelocity;
    NiPoint3 StartRotSpeed;
    NiPoint3 EndRotSpeed;
    float fCorrectionStartTime;
    float fCorrectionEndTime;
    float fCorrectionStartRotateTime;
    float fCorrectionEndRotateTime;
    float fTotalTime;
};

extern SettingT<INISettingCollection> fTweeningMaxPercentSpeedDeltaSC;

// src: PC_PDB_2019 (MovementCorrection, 144 bytes)
class MovementCorrection
{
public:
    enum CORRECTION_TYPE
    {
    };

private:
    bool ComputeCorrectionTargetPosVelAndIdle(const IMovementState& arState, MovementCorrectionData& arOutCorrection) const;

    CORRECTION_TYPE eCorrectionType;
    NiPoint3 Parameters[10];
    float fCorrectionStartTime;
    float fCorrectionEndTime;
    float fCorrectionStartRotateTime;
    float fCorrectionEndRotateTime;
    float fTotalTime;
};

static_assert(sizeof(MovementCorrection) == 144, "MovementCorrection layout");
static_assert(sizeof(MovementCorrectionData) == 116, "MovementCorrectionData layout");

// src: PC_PDB_2019 0x142537360
bool MovementCorrection::ComputeCorrectionTargetPosVelAndIdle(const IMovementState& arState, MovementCorrectionData& arOutCorrection) const
{
    NiPoint3 currentEuler;
    NiTransform currentCCXForm;
    NiPoint3 currentRotSpeed;
    NiPoint3 movementVector;
    currentCCXForm.m_fScale = 1.0f;
    arState.GetCCTransform(currentCCXForm);
    arState.GetEulerAngles(currentEuler);
    arState.GetRotationSpeed(currentRotSpeed);

    arOutCorrection.TargetRotation = Parameters[1];
    arOutCorrection.RotationCorrection = Parameters[1] - (currentEuler + Parameters[4]);
    // Use the shorter angular correction on each axis.
    const float fPi = 3.14159265358979323846f;
    const float fMinusPi = -fPi;
    const float fTwoPi = fPi - fMinusPi;
    if (arOutCorrection.RotationCorrection.x > fPi)
        arOutCorrection.RotationCorrection.x = fmodf(arOutCorrection.RotationCorrection.x - fMinusPi, fTwoPi) + fMinusPi;
    else if (arOutCorrection.RotationCorrection.x < fMinusPi)
        arOutCorrection.RotationCorrection.x = fmodf(arOutCorrection.RotationCorrection.x - fMinusPi, fTwoPi) + fPi;
    if (arOutCorrection.RotationCorrection.y > fPi)
        arOutCorrection.RotationCorrection.y = fmodf(arOutCorrection.RotationCorrection.y - fMinusPi, fTwoPi) + fMinusPi;
    else if (arOutCorrection.RotationCorrection.y < fMinusPi)
        arOutCorrection.RotationCorrection.y = fmodf(arOutCorrection.RotationCorrection.y - fMinusPi, fTwoPi) + fPi;
    if (arOutCorrection.RotationCorrection.z > fPi)
        arOutCorrection.RotationCorrection.z = fmodf(arOutCorrection.RotationCorrection.z - fMinusPi, fTwoPi) + fMinusPi;
    else if (arOutCorrection.RotationCorrection.z < fMinusPi)
        arOutCorrection.RotationCorrection.z = fmodf(arOutCorrection.RotationCorrection.z - fMinusPi, fTwoPi) + fPi;

    arOutCorrection.TargetLocation = Parameters[0];
    arOutCorrection.TranslationCorrection = Parameters[0] - Transform(currentCCXForm, Parameters[3]);

    // When the speed differs too far, keep the direction if it is well defined.
    arState.GetDirectionVector(movementVector, true);
    movementVector *= arState.GetMovementSpeed();
    const NiPoint3& expected = Parameters[5];
    const float fSpeed = movementVector.Length();
    const float fExpectedSpeed = expected.Length();
    if (fabsf(fSpeed - fExpectedSpeed) > fTweeningMaxPercentSpeedDeltaSC.Float() * fExpectedSpeed)
    {
        if (fSpeed > 0.1f)
            movementVector = movementVector * (fExpectedSpeed / fSpeed);
        else
            movementVector = Rotate(currentCCXForm.m_Rotate, expected);
    }
    arOutCorrection.StartVelocity = movementVector - Rotate(currentCCXForm.m_Rotate, expected);

    const float endSpeed = Parameters[2].Length();
    const float expectedEndSpeed = Parameters[6].Length();
    NiPoint3 kEndVelocity = Parameters[2];
    if (fabsf(endSpeed - expectedEndSpeed) > fTweeningMaxPercentSpeedDeltaSC.Float() * expectedEndSpeed)
    {
        if (endSpeed > 0.1f)
            kEndVelocity *= expectedEndSpeed / endSpeed;
        else
            kEndVelocity = currentCCXForm.m_Rotate * Parameters[6];
    }
    const NiPoint3 kEndExpected = currentCCXForm.m_Rotate * Parameters[6];
    arOutCorrection.EndVelocity = kEndVelocity - kEndExpected;
    arOutCorrection.StartRotSpeed = currentRotSpeed - Parameters[8];
    arOutCorrection.EndRotSpeed = Parameters[7] - Parameters[9];
    arOutCorrection.fCorrectionStartTime = fCorrectionStartTime;
    arOutCorrection.fCorrectionEndTime = fCorrectionEndTime;
    arOutCorrection.fCorrectionStartRotateTime = fCorrectionStartRotateTime;
    arOutCorrection.fCorrectionEndRotateTime = fCorrectionEndRotateTime;
    arOutCorrection.fTotalTime = fTotalTime;
    return true;
}
}   // namespace f4m_142537360
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
