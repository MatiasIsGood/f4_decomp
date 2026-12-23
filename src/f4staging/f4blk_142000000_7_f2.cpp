// src/f4staging/f4blk_142000000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1420078c0
namespace f4m_1420078c0 {
float FUN_1420078c0(float value, float limit)
{
    if (limit > 0.0f)
    {
        if (value < 0.0f)
            return 0.0f;
        if (value > limit)
            return limit;
        return value;
    }
    if (value < limit)
        return limit;
    if (value > 0.0f)
        return 0.0f;
    return value;
}
}   // namespace f4m_1420078c0

// @f4 0x1420078f0
namespace f4m_1420078f0 {
float FUN_1420078f0(float value, int minValue, float maxValue)
{
    float minFloat = (float)minValue;
    if (value < minFloat)
        return minFloat;
    if (value > maxValue)
        return maxValue;
    return value;
}
}   // namespace f4m_1420078f0

// @f4 0x142007910
namespace f4m_142007910 {
float FUN_142007910(float x, float mi, int ma)
{
    if (x < mi)
        return mi;
    float limit = static_cast<float>(ma);
    if (x > limit)
        return limit;
    return x;
}
}   // namespace f4m_142007910

// @f4 0x142007e20
namespace f4m_142007e20 {
class BSDirectAtModifier {
public:
    char modifierState[0xc4];
    float m_headingOffset;
};

extern hkBool FUN_142007930(const BSDirectAtModifier& arMod);
namespace BSCustomUtils { void Wrap(float& arVal, float aMinC, float aMaxC); }

// External linkage retains the standalone definition of the unit-local function.
// src: PC_PDB_2019 0x142007e20
hkBool WrapForNoYawLimit(BSDirectAtModifier& arMod, float& aYawTargetOffset)
{
    const float pi = 3.14159265358979323846f;
    hkBool adjusted = false;
    if (!FUN_142007930(arMod) &&
        (hkMath::fabs(aYawTargetOffset) > pi / 2 || hkMath::fabs(arMod.m_headingOffset) > pi / 2)) {
        float wrappedHeading = aYawTargetOffset;
        float wrappedOffset = arMod.m_headingOffset;
        BSCustomUtils::Wrap(wrappedHeading, 0.0f, 2 * pi);
        BSCustomUtils::Wrap(wrappedOffset, 0.0f, 2 * pi);
        if (hkMath::fabs(wrappedHeading - wrappedOffset) < pi) {
            aYawTargetOffset = wrappedHeading;
            adjusted = true;
            arMod.m_headingOffset = wrappedOffset;
        }
    }
    return adjusted;
}
}   // namespace f4m_142007e20
