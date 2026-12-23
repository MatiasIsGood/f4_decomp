// src/f4staging/f4blk_141c50000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c50b40
namespace f4m_141c50b40 {
struct NiColorA
{
    NiColorA& operator=(const NiColorA& color) { r = color.r; g = color.g; b = color.b; a = color.a; return *this; }

    float r, g, b, a;
};

class NiAnimationKey
{
protected:
    float time;         // 0x00
};
class NiColorKey : public NiAnimationKey
{
protected:
    NiColorA color;     // 0x04
};
class NiStepColorKey : public NiColorKey
{
protected:
    static void Interpolate(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result);
};

// src: TABLE (Interpolate slot of the interpolation table of the animation keys; the other functions of the class are in the same row)
void NiStepColorKey::Interpolate(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result)
{
    if (fraction < 1.0f)
        *static_cast<NiColorA*>(result) = static_cast<const NiStepColorKey*>(startKey)->color;
    else
        *static_cast<NiColorA*>(result) = static_cast<const NiStepColorKey*>(endKey)->color;
}
}   // namespace f4m_141c50b40
