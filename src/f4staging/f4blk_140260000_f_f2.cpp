// src/f4staging/f4blk_140260000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14026fea0
namespace f4m_14026fea0 {
// Single-precision absolute value.  Going through fabsf would take the double
// path on this compiler, while the engine clears the sign bit in place.
// src: reasoned name
inline float Abs(float value)
{
    return value < 0.0f ? -value : value;
}

// Tells whether two 12-float records agree component by component within the
// given tolerance.  src: reasoned name
bool WithinTolerance(const float* first, const float* second, float tolerance)
{
    return Abs(first[0] - second[0]) < tolerance
        && Abs(first[1] - second[1]) < tolerance
        && Abs(first[2] - second[2]) < tolerance
        && Abs(first[3] - second[3]) < tolerance
        && Abs(first[4] - second[4]) < tolerance
        && Abs(first[5] - second[5]) < tolerance
        && Abs(first[6] - second[6]) < tolerance
        && Abs(first[7] - second[7]) < tolerance
        && Abs(first[8] - second[8]) < tolerance
        && Abs(first[9] - second[9]) < tolerance
        && Abs(first[10] - second[10]) < tolerance
        && Abs(first[11] - second[11]) < tolerance;
}
}   // namespace f4m_14026fea0

// @f4 0x14026ffa0
namespace f4m_14026ffa0 {
// The four-component point.  src: PC_PDB_2019
class NiPoint4
{
public:
    float v[4];

    bool CloseEnough(NiPoint4 const& aptOther, float afDelta) const;
};

// src: PC_PDB_2019 0x14026ffa0
bool NiPoint4::CloseEnough(NiPoint4 const& aptOther, float afDelta) const
{
    return fabsf(v[0] - aptOther.v[0]) < afDelta
        && fabsf(v[1] - aptOther.v[1]) < afDelta
        && fabsf(v[2] - aptOther.v[2]) < afDelta
        && fabsf(v[3] - aptOther.v[3]) < afDelta;
}
}   // namespace f4m_14026ffa0
