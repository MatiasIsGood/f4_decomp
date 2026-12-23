// src/f4staging/f4blk_1414e0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1414e8050
namespace f4m_1414e8050 {
struct hkVector4f { __m128 m_quad; };
struct hkVector4fComparison { __m128 m_mask; };

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
};

extern const unsigned int DAT_142dbc310[];

inline void setMask(hkVector4fComparison& c, int mask)
{
    c.m_mask = *(const __m128*)&DAT_142dbc310[mask << 2];
}

// src: PC_PDB_2019 0x1414e8050
void createRotationMasks(const hkcdRay& ray, int& rotOffsetOut, hkVector4fComparison& mask0Out,
                         hkVector4fComparison& mask1Out, hkVector4fComparison& mask2Out,
                         hkVector4fComparison& mask3Out)
{
    int minMasks[4] = { 0, 1, 5, 4 };
    int signs = _mm_movemask_ps(_mm_cmplt_ps(ray.m_direction.m_quad, _mm_setzero_ps())) & 5;
    rotOffsetOut = 0;
    switch (signs)
    {
    case 1: rotOffsetOut = 1; break;
    case 5: rotOffsetOut = 2; break;
    case 4: rotOffsetOut = 3; break;
    case 0: rotOffsetOut = 0; break;
    }
    setMask(mask0Out, minMasks[rotOffsetOut]);
    setMask(mask1Out, minMasks[(rotOffsetOut + 1) & 3]);
    setMask(mask2Out, minMasks[(rotOffsetOut - 2) & 3]);
    setMask(mask3Out, minMasks[(rotOffsetOut - 1) & 3]);
}
}   // namespace f4m_1414e8050
