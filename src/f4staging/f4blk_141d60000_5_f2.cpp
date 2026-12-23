// src/f4staging/f4blk_141d60000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>

// @f4 0x141d65c60
namespace f4m_141d65c60 {
namespace DirectX {
class HDRColorA {
public:
    float r, g, b, a;
    HDRColorA& Clamp(float fMin, float fMax);
};
// src: PC_PDB_2019 0x141d65c60
HDRColorA& HDRColorA::Clamp(float fMin, float fMax)
{
    r = std::min<float>(fMax, std::max<float>(fMin, r));
    g = std::min<float>(fMax, std::max<float>(fMin, g));
    b = std::min<float>(fMax, std::max<float>(fMin, b));
    a = std::min<float>(fMax, std::max<float>(fMin, a));
    return *this;
}
}
}   // namespace f4m_141d65c60
