// src/f4staging/f4blk_141d60000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x141d64ea0
namespace f4m_141d64ea0 {
// src: PC_PDB_2019 0x141d64ea0
// src: DirectXTex jan2013 BC6HBC7.cpp, ComputeError (MIT licence, Microsoft Corporation)

namespace DirectX
{

struct LDRColorA
{
    uint8_t r, g, b, a;
};

inline static float ErrorMetricRGB(const LDRColorA& a, const LDRColorA& b)
{
    float er = float(a.r) - float(b.r);
    float eg = float(a.g) - float(b.g);
    float eb = float(a.b) - float(b.b);
    return er*er + eg*eg + eb*eb;
}

inline static float ErrorMetricAlpha(const LDRColorA& a, const LDRColorA& b)
{
    float ea = float(a.a) - float(b.a);
    return ea*ea;
}

inline static float ErrorMetric(const LDRColorA& a, const LDRColorA& b)
{
    return ErrorMetricRGB(a, b) + ErrorMetricAlpha(a, b);
}

float ComputeError(const LDRColorA& pixel, const LDRColorA aPalette[], uint8_t uIndexPrec, uint8_t uIndexPrec2, size_t* pBestIndex, size_t* pBestIndex2)
{
    const size_t uNumIndices = 1 << uIndexPrec;
    const size_t uNumIndices2 = 1 << uIndexPrec2;
    float fTotalErr = 0;
    float fBestErr = FLT_MAX;

    if(pBestIndex)
        *pBestIndex = 0;
    if(pBestIndex2)
        *pBestIndex2 = 0;

    if(uIndexPrec2 == 0)
    {
        for(size_t i = 0; i < uNumIndices && fBestErr > 0; i++)
        {
            float fErr = ErrorMetric(pixel, aPalette[i]);
            if(fErr > fBestErr)
                break;
            if(fErr < fBestErr)
            {
                fBestErr = fErr;
                if(pBestIndex)
                    *pBestIndex = i;
            }
        }
        fTotalErr += fBestErr;
    }
    else
    {
        for(size_t i = 0; i < uNumIndices && fBestErr > 0; i++)
        {
            float fErr = ErrorMetricRGB(pixel, aPalette[i]);
            if(fErr > fBestErr)
                break;
            if(fErr < fBestErr)
            {
                fBestErr = fErr;
                if(pBestIndex)
                    *pBestIndex = i;
            }
        }
        fTotalErr += fBestErr;
        fBestErr = FLT_MAX;
        for(size_t i = 0; i < uNumIndices2 && fBestErr > 0; i++)
        {
            float fErr = ErrorMetricAlpha(pixel, aPalette[i]);
            if(fErr > fBestErr)
                break;
            if(fErr < fBestErr)
            {
                fBestErr = fErr;
                if(pBestIndex2)
                    *pBestIndex2 = i;
            }
        }
        fTotalErr += fBestErr;
    }

    return fTotalErr;
}

}
}   // namespace f4m_141d64ea0
