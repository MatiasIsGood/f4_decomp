// src/f4staging/f4blk_140190000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140192830
namespace f4m_140192830 {
namespace BSRandom { int Int(int aMin, int aMax); }

class BGSGrassManager
{
public:
    bool CheckCreateFromDensity(float fgrassSizeInv, const float* apfDensityA, float afX, float afY);
};

// src: PC_PDB_2019 0x140192830
bool BGSGrassManager::CheckCreateFromDensity(float fgrassSizeInv, const float* apfDensityA, float afX, float afY)
{
    float fx = afX * 2.0f * fgrassSizeInv;
    float fy = afY * 2.0f * fgrassSizeInv;
    int ix = (int)fx;
    int iy = (int)fy;
    fx -= (float)ix;
    fy -= (float)iy;
    float d00 = apfDensityA[iy * 3 + ix];
    float d01 = apfDensityA[iy * 3 + ix + 1];
    float d10 = apfDensityA[(iy + 1) * 3 + ix];
    float d11 = apfDensityA[(iy + 1) * 3 + ix + 1];
    float density = ((1.0f - fx) * d00 + fx * d01) * (1.0f - fy) + ((1.0f - fx) * d10 + fx * d11) * fy;
    int threshold = (int)(__int64)(density * 32768.0f);
    return threshold != 0 && BSRandom::Int(0, 0x7fff) < threshold;
}
}   // namespace f4m_140192830
