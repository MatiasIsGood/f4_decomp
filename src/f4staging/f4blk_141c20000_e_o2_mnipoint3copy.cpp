// src/f4staging/f4blk_141c20000_e_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141c2ed70
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_141c2ed70 {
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
    static void Interpolate(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result);
};

// src: TABLE (Interpolate slot of the interpolation table of the animation keys; the other functions of the class are in the same row)
void NiPosKey::Interpolate(float /*fraction*/, const NiAnimationKey* /*startKey*/, const NiAnimationKey* /*endKey*/, void* result)
{
    *static_cast<NiPoint3*>(result) = NiPoint3::ZERO;
}
}   // namespace f4m_141c2ed70
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x141c2eda0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_141c2eda0 {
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
    static void InterpolateD1(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result);
};

// src: TABLE (InterpolateD1 slot of the interpolation table of the animation keys; the other functions of the class are in the same row)
void NiPosKey::InterpolateD1(float /*fraction*/, const NiAnimationKey* /*startKey*/, const NiAnimationKey* /*endKey*/, void* result)
{
    *static_cast<NiPoint3*>(result) = NiPoint3::ZERO;
}
}   // namespace f4m_141c2eda0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x141c2edd0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_141c2edd0 {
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
    static void InterpolateD2(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result);
};

// src: TABLE (InterpolateD2 slot of the interpolation table of the animation keys; the other functions of the class are in the same row)
void NiPosKey::InterpolateD2(float /*fraction*/, const NiAnimationKey* /*startKey*/, const NiAnimationKey* /*endKey*/, void* result)
{
    *static_cast<NiPoint3*>(result) = NiPoint3::ZERO;
}
}   // namespace f4m_141c2edd0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
