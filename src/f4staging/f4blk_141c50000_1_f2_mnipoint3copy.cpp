// src/f4staging/f4blk_141c50000_1_f2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141c518b0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_141c518b0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiAnimationKey
{
protected:
    float time;         // 0x00
};
class NiPosKey : public NiAnimationKey
{
protected:
    NiPoint3 position;  // 0x04
};
class NiStepPosKey : public NiPosKey
{
protected:
    static void Interpolate(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result);
};

// src: TABLE (Interpolate slot of the interpolation table of the animation keys; the other functions of the class are in the same row)
void NiStepPosKey::Interpolate(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result)
{
    if (fraction < 1.0f)
        *static_cast<NiPoint3*>(result) = static_cast<const NiStepPosKey*>(startKey)->position;
    else
        *static_cast<NiPoint3*>(result) = static_cast<const NiStepPosKey*>(endKey)->position;
}
}   // namespace f4m_141c518b0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
