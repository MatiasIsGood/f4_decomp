// src/f4staging/f4blk_1410b0000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include <cmath>

// @f4 0x1410b8640
namespace f4m_1410b8640 {
struct NiPoint2 {
    float x;
    float y;

    NiPoint2(float x, float y) : x(x), y(y) {}
    NiPoint2 operator-(const NiPoint2& other) const { return NiPoint2(x - other.x, y - other.y); }
    float Dot(const NiPoint2& other) const { return x * other.x + y * other.y; }
    float Length() const { return sqrtf(x * x + y * y); }
    void Unitize()
    {
        float length = Length();
        if (length > 1e-06f) {
            float inverse = 1.0f / length;
            x *= inverse;
            y *= inverse;
        } else {
            x = 0.0f;
            y = 0.0f;
        }
    }
};

// src: reasoned name (angle at origin between the directions to the two points, in radians)
float AngleBetween2D(const NiPoint2& origin, const NiPoint2& first, const NiPoint2& second)
{
    NiPoint2 b = second - origin;
    NiPoint2 a = first - origin;
    a.Unitize();
    b.Unitize();
    float cosine = a.Dot(b);
    float clamped;
    if (cosine > 1.0f) {
        clamped = 1.0f;
    } else if (!(cosine >= -1.0f)) {
        clamped = -1.0f;
    } else {
        clamped = cosine;
    }
    return acosf(clamped);
}
}   // namespace f4m_1410b8640

// @f4 0x1410b8770
namespace f4m_1410b8770 {
extern "C" {
    extern float DAT_145ad87fc;
    extern float DAT_142c49dd8;
}

extern "C" bool FUN_1410b8770(float val1, float val2)
{
    float v0 = val1;
    if (v0 <= DAT_145ad87fc)
    {
        if (val2 > v0)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    else
    {
        float pi = DAT_142c49dd8;
        float diff = pi - val2;
        if (v0 > diff)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
}
}   // namespace f4m_1410b8770

// @f4 0x1410b8990
namespace f4m_1410b8990 {
// addr: 0x1410b8990
// src: reasoned layout from PC_PDB_2019 0x1410b8990, CombatUtilities GetAimAnglesFromVector

extern const float DAT_1437cd124;
extern const float DAT_142c49ddc;
extern const float DAT_142c4b1f0;
extern const float DAT_142c48d60;
extern const float DAT_142c54430;

struct NiPoint3_1410b8990
{
    float x;
    float y;
    float z;
};

float FUN_141b8f7d0(const NiPoint3_1410b8990& arVector);

void FUN_1410b8990(const NiPoint3_1410b8990& arVector, float& arfHorizontalAngle, float& arfVerticalAngle)
{
    float fHorizontal = 0.0f;
    if (arVector.x != 0.0f || arVector.y != 0.0f)
        fHorizontal = FUN_141b8f7d0(arVector);
    arfHorizontalAngle = fHorizontal;

    const float fZ = arVector.z;
    const float fSin = fZ / sqrtf(arVector.x * arVector.x + arVector.y * arVector.y + fZ * fZ);

    float fPitch;
    if (fSin > DAT_142c4b1f0)
    {
        if (fSin < DAT_142c48d60)
            fPitch = asinf(fSin);
        else
            fPitch = DAT_1437cd124;
    }
    else
    {
        fPitch = -DAT_1437cd124;
    }
    arfVerticalAngle = -fPitch;

    if (arfHorizontalAngle > 3.14159265f)
        arfHorizontalAngle = fmodf(arfHorizontalAngle - DAT_142c49ddc, DAT_142c54430) - 3.14159265f;
    else if (arfHorizontalAngle < DAT_142c49ddc)
        arfHorizontalAngle = fmodf(arfHorizontalAngle - DAT_142c49ddc, DAT_142c54430) + 3.14159265f;
}
}   // namespace f4m_1410b8990

// @f4 0x1410b8b10
namespace f4m_1410b8b10 {
extern "C" {
    float fmodf(float, float);
    extern float DAT_1437cd118;
    extern float DAT_145ad87e8;
    extern const float DAT_142c49dd8;
    extern const float DAT_142c49ddc;
    extern const float DAT_142c4b1a0;
}

void FUN_1410af070(NiPoint3* result, const NiPoint3& a, const NiPoint3& b);

class CombatUtilities
{
public:
    static bool CheckFiringArc(const NiPoint3& arFireLocation, const NiPoint3& arTargetLocation,
                               float afHeading, float afMaxHorizontalAngle);
};

bool CombatUtilities::CheckFiringArc(const NiPoint3& arFireLocation, const NiPoint3& arTargetLocation,
                                     float afHeading, float afMaxHorizontalAngle) // src: PC_PDB_2019 0x1410b8b10
{
    bool result = true;
    if (afMaxHorizontalAngle < DAT_1437cd118)
    {
        NiPoint3 v14;
        v14.x = arTargetLocation.x;
        v14.y = arTargetLocation.y;
        v14.z = arTargetLocation.z;
        NiPoint3 v15;
        v15.x = arFireLocation.x;
        v15.y = arFireLocation.y;
        v15.z = arFireLocation.z;
        NiPoint3 rot;
        FUN_1410af070(&rot, v15, v14);

        float angle = fmodf(rot.z, DAT_145ad87e8);
        if (angle < 0.0f)
            angle += DAT_145ad87e8;

        float diff = angle - afHeading;
        if (diff != 0.0f)
        {
            if (diff < 0.0f)
            {
                if (diff > DAT_142c49ddc)
                    diff = -diff;
                else
                    diff += DAT_1437cd118;
            }
            else
            {
                if (diff > DAT_142c49dd8)
                    diff = DAT_1437cd118 - diff;
            }
        }

        float absDiff = fabsf(diff);
        afMaxHorizontalAngle *= 0.5f;
        if (absDiff > afMaxHorizontalAngle)
            result = false;
    }
    return result;
}
}   // namespace f4m_1410b8b10
