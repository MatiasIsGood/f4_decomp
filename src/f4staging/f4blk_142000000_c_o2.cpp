// src/f4staging/f4blk_142000000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x14200c5f0
namespace f4m_14200c5f0 {
namespace BSLookAtModifierUtils
{
struct TargetAngles
{
    float ForwardPlane;
    float VerticalPlane;
};
}

struct BoneData // src: PDB 1.10.155
{
    unsigned char padding00[0x34];
    float m_limitAngleDegrees;
    float m_limitAngleDegreesLeft;
    float m_limitAngleDegreesRight;
    float m_limitAngleDegreesUp;
    float m_limitAngleDegreesDown;
    unsigned char padding48[0x11];
    bool m_enabled;
    unsigned char padding5a[0x1b6];
};

class BSLookAtModifier // src: PDB 1.10.155
{
public:
    unsigned char padding00[0x280];
    hkArray<BoneData> m_eyeBones;
    bool m_useIndividualLimitAngles;
    unsigned char padding291[0x19f];
};

namespace
{
// src: PC_PDB_2019 0x14200c5f0
void GetEyeTargetAngles(BSLookAtModifier const& arModifierC,
                        BSLookAtModifierUtils::TargetAngles arTargetAnglesTotalC,
                        BSLookAtModifierUtils::TargetAngles* arTargetAnglesA)
{
    int index = 0;
    if (arModifierC.m_eyeBones.getSize() > 0)
    {
        float const verticalTotal = arTargetAnglesTotalC.VerticalPlane;
        float const forwardTotal = arTargetAnglesTotalC.ForwardPlane;
        float const degreesToRadians = 0.017453292f;
        do
        {
            BoneData const& bone = arModifierC.m_eyeBones[index];
            if (bone.m_enabled)
            {
                if (arModifierC.m_useIndividualLimitAngles)
                {
                    float const forwardPlane = forwardTotal > 0.0f
                        ? bone.m_limitAngleDegreesRight : bone.m_limitAngleDegreesLeft;
                    arTargetAnglesA->ForwardPlane = forwardPlane * degreesToRadians;
                    float const verticalPlane = verticalTotal > 0.0f
                        ? bone.m_limitAngleDegreesDown : bone.m_limitAngleDegreesUp;
                    arTargetAnglesA->VerticalPlane = verticalPlane * degreesToRadians;
                }
                else
                {
                    float const limit = bone.m_limitAngleDegrees;
                    arTargetAnglesA->ForwardPlane = limit * degreesToRadians;
                }
            }
            ++index;
            ++arTargetAnglesA;
        }
        while (index < arModifierC.m_eyeBones.getSize());
    }
}
}
}   // namespace f4m_14200c5f0

// @f4 0x14200c6b0
namespace f4m_14200c6b0 {
namespace hkMath
{
    inline float max2(float x, float y) { return _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&x), _mm_load_ss(&y))); }
    inline float min2(float x, float y) { return _mm_cvtss_f32(_mm_min_ss(_mm_load_ss(&x), _mm_load_ss(&y))); }
    inline float clamp(float x, float mi, float ma)
    {
        return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_load_ss(&x), _mm_load_ss(&mi)), _mm_load_ss(&ma)));
    }
}

// src: PC_PDB_2019 0x14200c6b0 (`anonymous namespace'::ValidateBoneTargetRotationAngle)
void FUN_14200c6b0(float aTargetAngle, float& arActualAngle)
{
    const float upper = hkMath::max2(aTargetAngle, 0.0f);
    const float lower = hkMath::min2(aTargetAngle, 0.0f);
    arActualAngle = hkMath::clamp(arActualAngle, lower, upper);
}
}   // namespace f4m_14200c6b0
