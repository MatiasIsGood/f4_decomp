// src/f4staging/f4blk_1403b0000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1403b58e0
namespace f4m_1403b58e0 {
struct NiPoint3A : NiPoint3
{
};

class TESObjectCELL
{
public:
    enum QUAD_HIDE_STATE
    {
        QUAD_HIDE_NONE = 0
    };

    QUAD_HIDE_STATE GetHideLand(unsigned int aiQuad) const;
    QUAD_HIDE_STATE GetHideLand(NiPoint3A const& arPos) const;
};
// src: PC_PDB_2019 0x1403b58e0
TESObjectCELL::QUAD_HIDE_STATE TESObjectCELL::GetHideLand(NiPoint3A const& arPos) const
{
    float x = fmodf(arPos.x, 4096.0f);
    float y = fmodf(arPos.y, 4096.0f);
    if (!(x > 0.0f)) {
        x += 4096.0f;
    }
    x = fabsf(x);
    if (!(y > 0.0f)) {
        y += 4096.0f;
    }
    y = fabsf(y);
    unsigned int quad = !(y >= 2048.0f) ? 0 : 2;
    quad += (x >= 2048.0f);
    return GetHideLand(quad);
}
}   // namespace f4m_1403b58e0
