// src/f4staging/f4blk_141250000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x1412556a0
namespace f4m_1412556a0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }


    float Length() const { return sqrtf(x * x + y * y + z * z); }
    float Dot(const NiPoint3& rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
    float Unitize();
};

extern const NiPoint3 DAT_145c08da0;
extern const float DAT_142c48d60;
extern const float DAT_142c4b190;
extern const float DAT_142c494e8;
extern const float DAT_142c79a00;

inline float NiPoint3::Unitize()
{
    float fLength = Length();

    if (fLength > DAT_142c4b190) {
        float fRecip = DAT_142c48d60 / fLength;
        x *= fRecip;
        y *= fRecip;
        z *= fRecip;
    } else {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
        fLength = 0.0f;
    }
    return fLength;
}

class BSNavmeshMath {
public:
    static float DistanceFromSegment(const NiPoint3& aPoint, const NiPoint3& aSegmentStart, const NiPoint3& aSegmentEnd, bool* apRetInSegment, NiPoint3* apPointOnSegment);
};

// src: PC_PDB_2019 0x1412556a0
float CalcCameraDistanceFromSearchHitPoint(const NiPoint3& arCasterOrigin, const NiPoint3& arCasterEnd, const NiPoint3& arPlayerToCameraDir, float aCameraDist, const NiPoint3& arHitPoint)
{
    NiPoint3 pointOnLine = DAT_145c08da0;
    float fDistFromLine = BSNavmeshMath::DistanceFromSegment(arHitPoint, arCasterOrigin, arCasterEnd, 0, &pointOnLine);
    NiPoint3 hitDir = arHitPoint - arCasterOrigin;
    hitDir.Unitize();

    float fDot = hitDir.Dot(arPlayerToCameraDir);
    float fLineDist = (pointOnLine - arCasterOrigin).Length();
    if (fDot < 0.0f)
        fDot = 0.0f;
    float fOffLine = 0.0f;
    if (fDistFromLine >= DAT_142c494e8)
        fOffLine = fDistFromLine - DAT_142c494e8;
    return (fLineDist - DAT_142c494e8) * fDot + (DAT_142c48d60 - fDot) * aCameraDist + fOffLine * 1.7f;
}
}   // namespace f4m_1412556a0

// @f4 0x141255fc0
namespace f4m_141255fc0 {
// src: PC_PDB_2019 0x141255fc0

class NiMatrix3;

class NiQuaternion
{
public:
    void ToRotation(NiMatrix3& akRotation) const;

    float m_fX;
    float m_fY;
    float m_fZ;
    float m_fW;
};

class NiMatrix3
{
public:
    float m_pEntry[3][3];
};

struct NiPoint2
{
    float x;
    float y;
};

class TESCameraState
{
public:
    char m_auBase[0x28];
};

extern float DAT_143805420;
extern const float DAT_145adb11c;

class TweenMenuCameraState : public TESCameraState
{
public:
    enum TWEEN_CAMERA_POSITION
    {
        kTween_None = 0,
        kTween_Left = 1,
        kTween_Right = 2,
        kTween_Up = 3,
        kTween_Down = 4,
        kTween_Initial = 5
    };

    void SetCameraPosition(TWEEN_CAMERA_POSITION aeNewPosition);

    NiQuaternion InitialRotation;
    float fInitialFOV;
    NiPoint2 CurrentAddedRot;
    NiPoint2 TargetAddedRot;
    float fCurrentAddedFOV;
    float fTargetAddedFOV;
    bool bEndingState;
};

void TweenMenuCameraState::SetCameraPosition(TWEEN_CAMERA_POSITION aeNewPosition)
{
    switch (aeNewPosition)
    {
    case kTween_None:
        TargetAddedRot.x = 0.0f;
        TargetAddedRot.y = 0.0f;
        break;
    case kTween_Left:
        TargetAddedRot.x = -DAT_143805420;
        TargetAddedRot.y = 0.0f;
        break;
    case kTween_Down:
        TargetAddedRot.x = DAT_143805420;
        TargetAddedRot.y = 0.0f;
        break;
    case kTween_Right:
        TargetAddedRot.x = 0.0f;
        TargetAddedRot.y = -DAT_143805420;
        break;
    case kTween_Up:
        TargetAddedRot.x = 0.0f;
        TargetAddedRot.y = DAT_143805420;
        break;
    case kTween_Initial:
    {
        NiMatrix3 initialRot;
        InitialRotation.ToRotation(initialRot);

        float fValue = initialRot.m_pEntry[2][0];
        float fAngle;
        if (fValue > -1.0f)
        {
            if (fValue < 1.0f)
                fAngle = asinf(fValue);
            else
                fAngle = 1.5707964f;
        }
        else
            fAngle = -1.5707964f;

        float fLimit = DAT_145adb11c - fAngle;
        if (fAngle < fLimit)
            TargetAddedRot.x = -fLimit;
        else
            { __m128 vcopy = _mm_load_ss(&CurrentAddedRot.x); _mm_store_ss(&TargetAddedRot.x, vcopy); }
        TargetAddedRot.y = 0.0f;
        break;
    }
    }
}
}   // namespace f4m_141255fc0
