// src/f4staging/f4blk_140dc0000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x140dc94a0
namespace f4m_140dc94a0 {
// src: PC_PDB_2019 0x140dc94a0
// A lambda in Game/AI/Actor.cpp: does the direction toward the requested speed, wrapped into the range of the
// direction it is compared with, lie within the tolerance of that direction?

extern float DAT_145ac670c;   // direction value whose range is [0, DAT_1437925d0] instead of [-pi, pi]
extern float DAT_1437925d0;   // 2 pi
extern float DAT_145ac66e4;   // tolerance

// Wraps a value into [afMin, afMax].
inline float WrapToRange(float afValue, float afMin, float afMax)
{
    if (afMax >= afMin)
    {
        if (afValue > afMax)
            afValue = fmodf(afValue - afMin, afMax - afMin) + afMin;
        else if (afValue < afMin)
            afValue = fmodf(afValue - afMin, afMax - afMin) + afMax;
    }
    return afValue;
}

struct DirectionMatchesFunctor
{
    bool operator()(const float& arDirectionToRequestedSpeed, float afDirectionC) const;
};

bool DirectionMatchesFunctor::operator()(const float& arDirectionToRequestedSpeed, float afDirectionC) const
{
    float fDirection;
    if (afDirectionC == DAT_145ac670c)
        fDirection = WrapToRange(arDirectionToRequestedSpeed, 0.0f, DAT_1437925d0);
    else
        fDirection = WrapToRange(arDirectionToRequestedSpeed, -3.1415927f, 3.1415927f);
    return fabsf(fDirection - afDirectionC) < DAT_145ac66e4;
}
}   // namespace f4m_140dc94a0
