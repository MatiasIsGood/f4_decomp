// src/f4staging/f4blk_141d60000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>

// @f4 0x141d61f70
namespace f4m_141d61f70 {

// src: PC_PDB_2019 0x141d61f70
// src: DirectXTex apr2014 BC6HBC7.cpp, D3DX_BC7::RoughMSE; BC.h LDRColorA / HDRColorA (MIT licence, Copyright (c) Microsoft Corporation)

namespace DirectX
{

class HDRColorA;

class LDRColorA
{
public:
    uint8_t r, g, b, a;

    LDRColorA() {}
    LDRColorA(uint8_t _r, uint8_t _g, uint8_t _b, uint8_t _a) : r(_r), g(_g), b(_b), a(_a) {}

    static void InterpolateRGB(const LDRColorA& c0, const LDRColorA& c1, size_t wc, size_t wcprec, LDRColorA& out);
};

extern const int DAT_142e3c3e0[4];    // g_aWeights2
extern const int DAT_142e3c3f0[8];    // g_aWeights3
extern const int DAT_142e3c410[16];   // g_aWeights4

inline void LDRColorA_InterpolateA(const LDRColorA& c0, const LDRColorA& c1, size_t wa, size_t waprec, LDRColorA& out)
{
    const int* aWeights = 0;
    switch (waprec)
    {
    case 2: aWeights = DAT_142e3c3e0; break;
    case 3: aWeights = DAT_142e3c3f0; break;
    case 4: aWeights = DAT_142e3c410; break;
    default: out.a = 0; return;
    }
    out.a = uint8_t((uint32_t(c0.a) * uint32_t(64 - aWeights[wa]) + uint32_t(c1.a) * uint32_t(aWeights[wa]) + 32) >> 6);
}

inline void LDRColorA_Interpolate(const LDRColorA& c0, const LDRColorA& c1, size_t wc, size_t wa, size_t wcprec, size_t waprec, LDRColorA& out)
{
    LDRColorA::InterpolateRGB(c0, c1, wc, wcprec, out);
    LDRColorA_InterpolateA(c0, c1, wa, waprec, out);
}

class HDRColorA
{
public:
    float r, g, b, a;

    HDRColorA() {}

    HDRColorA& operator*=(float f)
    {
        r *= f;
        g *= f;
        b *= f;
        a *= f;
        return *this;
    }

    HDRColorA& Clamp(float fMin, float fMax)
    {
        r = std::min<float>(fMax, std::max<float>(fMin, r));
        g = std::min<float>(fMax, std::max<float>(fMin, g));
        b = std::min<float>(fMax, std::max<float>(fMin, b));
        a = std::min<float>(fMax, std::max<float>(fMin, a));
        return *this;
    }

    LDRColorA ToLDRColorA() const
    {
        return LDRColorA((uint8_t)(r + 0.01f), (uint8_t)(g + 0.01f), (uint8_t)(b + 0.01f), (uint8_t)(a + 0.01f));
    }
};

struct LDREndPntPair
{
    LDRColorA A;
    LDRColorA B;
};

struct ModeInfo
{
    uint8_t uPartitions;
    uint8_t uPartitionBits;
    uint8_t uPBits;
    uint8_t uRotationBits;
    uint8_t uIndexModeBits;
    uint8_t uIndexPrec;
    uint8_t uIndexPrec2;
    LDRColorA RGBAPrec;
    LDRColorA RGBAPrecWithP;
};

extern const ModeInfo DAT_143851db0[];       // D3DX_BC7::ms_aInfo
extern const uint8_t DAT_142e3b5a0[3][64][16];   // g_aPartitionTable

float OptimizeRGBA(const HDRColorA* const pPoints, HDRColorA* pX, HDRColorA* pY, size_t cSteps, size_t cPixels, const size_t* pIndex);
float FUN_141d62d70(const HDRColorA* const pPoints, HDRColorA* pX, HDRColorA* pY, size_t cSteps, size_t cPixels, const size_t* pIndex);   // OptimizeRGB
float FUN_141d64ea0(const LDRColorA& pixel, const LDRColorA aPalette[], uint8_t uIndexPrec, uint8_t uIndexPrec2, size_t* pBestIndex, size_t* pBestIndex2);

class D3DX_BC7
{
public:
    struct EncodeParams
    {
        uint8_t uMode;
        LDREndPntPair aEndPts[64][3];
        LDRColorA aLDRPixels[16];
        const HDRColorA* const aHDRPixels;
    };

    static float RoughMSE(EncodeParams* pEP, size_t uShape, size_t uIndexMode);
};

float D3DX_BC7::RoughMSE(EncodeParams* pEP, size_t uShape, size_t uIndexMode)
{
    LDREndPntPair* aEndPts = pEP->aEndPts[uShape];

    const uint8_t uPartitions = DAT_143851db0[pEP->uMode].uPartitions;

    const uint8_t uIndexPrec = uIndexMode ? DAT_143851db0[pEP->uMode].uIndexPrec2 : DAT_143851db0[pEP->uMode].uIndexPrec;
    const uint8_t uIndexPrec2 = uIndexMode ? DAT_143851db0[pEP->uMode].uIndexPrec : DAT_143851db0[pEP->uMode].uIndexPrec2;
    const uint8_t uNumIndices = 1 << uIndexPrec;
    const uint8_t uNumIndices2 = 1 << uIndexPrec2;
    {
    size_t auPixIdx[16];
    for (size_t p = 0; p <= uPartitions; p++)
    {
        size_t np = 0;
        for (size_t i = 0; i < 16; i++)
        {
            if (DAT_142e3b5a0[uPartitions][uShape][i] == p)
            {
                auPixIdx[np++] = i;
            }
        }

        if (np == 1)
        {
            aEndPts[p].A = pEP->aLDRPixels[auPixIdx[0]];
            aEndPts[p].B = pEP->aLDRPixels[auPixIdx[0]];
            continue;
        }
        else if (np == 2)
        {
            aEndPts[p].A = pEP->aLDRPixels[auPixIdx[0]];
            aEndPts[p].B = pEP->aLDRPixels[auPixIdx[1]];
            continue;
        }

        if (uIndexPrec2 == 0)
        {
            HDRColorA epA, epB;
            OptimizeRGBA(pEP->aHDRPixels, &epA, &epB, 4, np, auPixIdx);
            epA.Clamp(0.0f, 1.0f);
            epB.Clamp(0.0f, 1.0f);
            epA *= 255.0f;
            epB *= 255.0f;
            aEndPts[p].A = epA.ToLDRColorA();
            aEndPts[p].B = epB.ToLDRColorA();
        }
        else
        {
            uint8_t uMinAlpha = 255, uMaxAlpha = 0;
            for (size_t i = 0; i < 16; ++i)
            {
                uMinAlpha = std::min<uint8_t>(uMinAlpha, pEP->aLDRPixels[auPixIdx[i]].a);
                uMaxAlpha = std::max<uint8_t>(uMaxAlpha, pEP->aLDRPixels[auPixIdx[i]].a);
            }

            HDRColorA epA, epB;
            FUN_141d62d70(pEP->aHDRPixels, &epA, &epB, 4, np, auPixIdx);
            epA.Clamp(0.0f, 1.0f);
            epB.Clamp(0.0f, 1.0f);
            epA *= 255.0f;
            epB *= 255.0f;
            aEndPts[p].A = epA.ToLDRColorA();
            aEndPts[p].B = epB.ToLDRColorA();
            aEndPts[p].A.a = uMinAlpha;
            aEndPts[p].B.a = uMaxAlpha;
        }
    }

    }

    {
    LDRColorA aPalette[3][16];

    if (uIndexPrec2 == 0)
    {
        for (size_t p = 0; p <= uPartitions; p++)
            for (size_t i = 0; i < uNumIndices; i++)
            {
                LDRColorA_Interpolate(aEndPts[p].A, aEndPts[p].B, i, i, uIndexPrec, uIndexPrec, aPalette[p][i]);
            }
    }
    else
    {
        for (size_t p = 0; p <= uPartitions; p++)
        {
            for (size_t i = 0; i < uNumIndices; i++)
                LDRColorA::InterpolateRGB(aEndPts[p].A, aEndPts[p].B, i, uIndexPrec, aPalette[p][i]);
            for (size_t i = 0; i < uNumIndices2; i++)
                LDRColorA_InterpolateA(aEndPts[p].A, aEndPts[p].B, i, uIndexPrec2, aPalette[p][i]);
        }
    }

    float fTotalErr = 0;
    for (size_t i = 0; i < 16; i++)
    {
        uint8_t uRegion = DAT_142e3b5a0[uPartitions][uShape][i];
        fTotalErr += FUN_141d64ea0(pEP->aLDRPixels[i], aPalette[uRegion], uIndexPrec, uIndexPrec2, 0, 0);
    }

    return fTotalErr;
    }
}

}
}   // namespace f4m_141d61f70
