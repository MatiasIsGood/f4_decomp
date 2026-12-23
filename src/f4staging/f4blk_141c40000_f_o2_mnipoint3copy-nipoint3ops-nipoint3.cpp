// src/f4staging/f4blk_141c40000_f_o2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141c4f5b0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141c4f5b0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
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
class NiLinPosKey : public NiPosKey
{
protected:
    static void Interpolate(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result);
};

// src: TABLE (Interpolate slot of the interpolation table of the animation keys; the other functions of the class are in the same row)
void NiLinPosKey::Interpolate(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result)
{
    const NiPoint3& start = static_cast<const NiLinPosKey*>(startKey)->position;
    const NiPoint3& end = static_cast<const NiLinPosKey*>(endKey)->position;
    *static_cast<NiPoint3*>(result) = end * fraction + start * (1.0f - fraction);
}
}   // namespace f4m_141c4f5b0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
