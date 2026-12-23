// src/f4staging/f4blk_141d60000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>
#include <float.h>

// @f4 0x141d60a20
namespace f4m_141d60a20 {
namespace DirectX {

class LDRColorA {
public:
    uint8_t r, g, b, a;
    LDRColorA() {}
};

struct LDREndPntPair {
    LDRColorA A;
    LDRColorA B;
};

struct BC7ModeInfo {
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

extern "C" {
    extern const BC7ModeInfo DAT_143851db0[8];
    extern const uint8_t DAT_142e3b5a0[3][64][16];
    extern const uint8_t DAT_142e3c1a0[3][64][3];
    float FUN_141d64ea0(const LDRColorA& pixel, const LDRColorA aPalette[], uint8_t uIndexPrec, uint8_t uIndexPrec2, size_t* pBestIndex, size_t* pBestIndex2);
}

// src: PC_PDB_2019 0x141d60a20
class D3DX_BC7 {
public:
    struct EncodeParams {
        uint8_t uMode;
        uint8_t m_hdrData[0x600];
        LDRColorA aLDRPixels[16];
    };

private:
    void GeneratePaletteQuantized(const EncodeParams* pEP, size_t uIndexMode, const LDREndPntPair& endPts, LDRColorA aPalette[]) const;
    void AssignIndices(const EncodeParams* pEP, size_t uShape, size_t uIndexMode, LDREndPntPair endPts[], size_t aIndices[], size_t aIndices2[], float afTotErr[]) const;
};

// src: PC_PDB_2019 0x141d60a20
void D3DX_BC7::AssignIndices(const EncodeParams* pEP, size_t uShape, size_t uIndexMode, LDREndPntPair endPts[], size_t aIndices[], size_t aIndices2[], float afTotErr[]) const {
    const size_t uMode = pEP->uMode;
    uint8_t uPartitions = DAT_143851db0[uMode].uPartitions;
    uint8_t uIndexPrec = uIndexMode ? DAT_143851db0[uMode].uIndexPrec2 : DAT_143851db0[uMode].uIndexPrec;
    uint8_t uIndexPrec2 = uIndexMode ? DAT_143851db0[uMode].uIndexPrec : DAT_143851db0[uMode].uIndexPrec2;
    uint8_t uNumIndices = static_cast<uint8_t>(1 << uIndexPrec);
    uint8_t uNumIndices2 = static_cast<uint8_t>(1 << uIndexPrec2);
    uint8_t uMostSignificantBit = uNumIndices >> 1;
    uint8_t uMostSignificantBit2 = uNumIndices2 >> 1;

    LDRColorA aPalette[3][16];
    for (size_t p = 0; p <= uPartitions; ++p) {
        GeneratePaletteQuantized(pEP, uIndexMode, endPts[p], aPalette[p]);
        afTotErr[p] = 0.0f;
    }

    for (size_t i = 0; i < 16; ++i) {
        size_t p = DAT_142e3b5a0[uPartitions][uShape][i];
        afTotErr[p] += FUN_141d64ea0(pEP->aLDRPixels[i], aPalette[p], uIndexPrec, uIndexPrec2, &aIndices[i], &aIndices2[i]);
    }

    if (uIndexPrec2 == 0) {
        for (size_t p = 0; p <= uPartitions; ++p) {
            if (aIndices[DAT_142e3c1a0[uPartitions][uShape][p]] & uMostSignificantBit) {
                std::swap(endPts[p].A, endPts[p].B);
                for (size_t i = 0; i < 16; ++i) {
                    if (DAT_142e3b5a0[uPartitions][uShape][i] == p) {
                        aIndices[i] = static_cast<size_t>(uNumIndices - 1) - aIndices[i];
                    }
                }
            }
        }
    } else {
        for (size_t p = 0; p <= uPartitions; ++p) {
            if (aIndices[DAT_142e3c1a0[uPartitions][uShape][p]] & uMostSignificantBit) {
                std::swap(endPts[p].A.r, endPts[p].B.r);
                std::swap(endPts[p].A.g, endPts[p].B.g);
                std::swap(endPts[p].A.b, endPts[p].B.b);
                for (size_t i = 0; i < 16; ++i) {
                    if (DAT_142e3b5a0[uPartitions][uShape][i] == p) {
                        aIndices[i] = static_cast<size_t>(uNumIndices - 1) - aIndices[i];
                    }
                }
            }
            if (aIndices2[0] & uMostSignificantBit2) {
                std::swap(endPts[p].A.a, endPts[p].B.a);
                for (size_t i = 0; i < 16; ++i) {
                    aIndices2[i] = static_cast<size_t>(uNumIndices2 - 1) - aIndices2[i];
                }
            }
        }
    }
}

} // namespace DirectX
}   // namespace f4m_141d60a20

// @f4 0x141d60d80
namespace f4m_141d60d80 {
extern const int DAT_142e3c3e0[4];                 // g_aWeights2
extern const int DAT_142e3c3f0[8];                 // g_aWeights3
extern const int DAT_142e3c410[16];                // g_aWeights4
extern const uint8_t DAT_142e3c1a0[3][64][3];      // g_aFixUp
extern const uint8_t DAT_142e3b5a0[3][64][16];     // g_aPartitionTable

// src: PC_PDB_2019 0x141d60d80
// src: DirectXTex jan2013 BC6HBC7.cpp / BC.h (MIT licence, Microsoft Corporation)

namespace DirectX
{

const size_t BC7_NUM_CHANNELS = 4;
const uint32_t BC67_WEIGHT_MAX = 64;
const uint32_t BC67_WEIGHT_SHIFT = 6;
const uint32_t BC67_WEIGHT_ROUND = 32;

class HDRColorA;

class LDRColorA
{
public:
    uint8_t r, g, b, a;

    LDRColorA() {}
    LDRColorA(uint8_t _r, uint8_t _g, uint8_t _b, uint8_t _a) : r(_r), g(_g), b(_b), a(_a) {}

    const uint8_t& operator [] (size_t uElement) const
    {
        switch(uElement)
        {
        case 0: return r;
        case 1: return g;
        case 2: return b;
        case 3: return a;
        default: return r;
        }
    }

    uint8_t& operator [] (size_t uElement)
    {
        switch(uElement)
        {
        case 0: return r;
        case 1: return g;
        case 2: return b;
        case 3: return a;
        default: return r;
        }
    }

    static void InterpolateRGB(const LDRColorA& c0, const LDRColorA& c1, size_t wc, size_t wcprec, LDRColorA& out)
    {
        const int* aWeights = nullptr;
        switch(wcprec)
        {
        case 2: aWeights = DAT_142e3c3e0; break;
        case 3: aWeights = DAT_142e3c3f0; break;
        case 4: aWeights = DAT_142e3c410; break;
        default: out.r = out.g = out.b = 0; return;
        }
        out.r = uint8_t((uint32_t(c0.r) * uint32_t(BC67_WEIGHT_MAX - aWeights[wc]) + uint32_t(c1.r) * uint32_t(aWeights[wc]) + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT);
        out.g = uint8_t((uint32_t(c0.g) * uint32_t(BC67_WEIGHT_MAX - aWeights[wc]) + uint32_t(c1.g) * uint32_t(aWeights[wc]) + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT);
        out.b = uint8_t((uint32_t(c0.b) * uint32_t(BC67_WEIGHT_MAX - aWeights[wc]) + uint32_t(c1.b) * uint32_t(aWeights[wc]) + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT);
    }

    static void InterpolateA(const LDRColorA& c0, const LDRColorA& c1, size_t wa, size_t waprec, LDRColorA& out)
    {
        const int* aWeights = nullptr;
        switch(waprec)
        {
        case 2: aWeights = DAT_142e3c3e0; break;
        case 3: aWeights = DAT_142e3c3f0; break;
        case 4: aWeights = DAT_142e3c410; break;
        default: out.a = 0; return;
        }
        out.a = uint8_t((uint32_t(c0.a) * uint32_t(BC67_WEIGHT_MAX - aWeights[wa]) + uint32_t(c1.a) * uint32_t(aWeights[wa]) + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT);
    }

    static void Interpolate(const LDRColorA& c0, const LDRColorA& c1, size_t wc, size_t wa, size_t wcprec, size_t waprec, LDRColorA& out)
    {
        InterpolateRGB(c0, c1, wc, wcprec, out);
        InterpolateA(c0, c1, wa, waprec, out);
    }
};

class HDRColorA
{
public:
    float r, g, b, a;

    HDRColorA() {}
    HDRColorA(float _r, float _g, float _b, float _a) : r(_r), g(_g), b(_b), a(_a) {}
    HDRColorA(const HDRColorA& c) : r(c.r), g(c.g), b(c.b), a(c.a) {}
    HDRColorA(const LDRColorA& c)
    {
        r = float(c.r) * (1.0f/255.0f);
        g = float(c.g) * (1.0f/255.0f);
        b = float(c.b) * (1.0f/255.0f);
        a = float(c.a) * (1.0f/255.0f);
    }
};

struct LDREndPntPair
{
    LDRColorA A;
    LDRColorA B;
};

struct BC7ModeInfo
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

template< size_t SizeInBytes >
class CBits
{
public:
    uint8_t GetBit(size_t& uStartBit) const
    {
        size_t uIndex = uStartBit >> 3;
        uint8_t ret = (m_uBits[uIndex] >> (uStartBit - (uIndex << 3))) & 0x01;
        uStartBit++;
        return ret;
    }

    uint8_t GetBits(size_t& uStartBit, size_t uNumBits) const
    {
        if(uNumBits == 0) return 0;
        uint8_t ret;
        size_t uIndex = uStartBit >> 3;
        size_t uBase = uStartBit - (uIndex << 3);
        if(uBase + uNumBits > 8)
        {
            size_t uFirstIndexBits = 8 - uBase;
            size_t uNextIndexBits = uNumBits - uFirstIndexBits;
            ret = (m_uBits[uIndex] >> uBase) | ((m_uBits[uIndex+1] & ((1 << uNextIndexBits) - 1)) << uFirstIndexBits);
        }
        else
        {
            ret = (m_uBits[uIndex] >> uBase) & ((1 << uNumBits) - 1);
        }
        uStartBit += uNumBits;
        return ret;
    }

    void SetBit(size_t& uStartBit, uint8_t uValue)
    {
        size_t uIndex = uStartBit >> 3;
        size_t uBase = uStartBit - (uIndex << 3);
        m_uBits[uIndex] &= ~(1 << uBase);
        m_uBits[uIndex] |= uValue << uBase;
        uStartBit++;
    }

    void SetBits(size_t& uStartBit, size_t uNumBits, uint8_t uValue)
    {
        if(uNumBits == 0)
            return;
        size_t uIndex = uStartBit >> 3;
        size_t uBase = uStartBit - (uIndex << 3);
        if(uBase + uNumBits > 8)
        {
            size_t uFirstIndexBits = 8 - uBase;
            size_t uNextIndexBits = uNumBits - uFirstIndexBits;
            m_uBits[uIndex] &= ~(((1 << uFirstIndexBits) - 1) << uBase);
            m_uBits[uIndex] |= uValue << uBase;
            m_uBits[uIndex+1] &= ~((1 << uNextIndexBits) - 1);
            m_uBits[uIndex+1] |= uValue >> uFirstIndexBits;
        }
        else
        {
            m_uBits[uIndex] &= ~(((1 << uNumBits) - 1) << uBase);
            m_uBits[uIndex] |= uValue << uBase;
        }
        uStartBit += uNumBits;
    }

private:
    uint8_t m_uBits[ SizeInBytes ];
};

template< class T >
inline static void Swap( T& a, T& b )
{
    T temp = a;
    a = b;
    b = temp;
}

inline static bool IsFixUpOffset(size_t uPartitions, size_t uShape, size_t uOffset)
{
    for(size_t p = 0; p <= uPartitions; p++)
    {
        if(uOffset == DAT_142e3c1a0[uPartitions][uShape][p])
        {
            return true;
        }
    }
    return false;
}

inline static void FillWithErrorColors( HDRColorA* pOut )
{
    for(size_t i = 0; i < 16; ++i)
    {
        pOut[i] = HDRColorA(0.0f, 0.0f, 0.0f, 1.0f);
    }
}

class D3DX_BC7 : private CBits< 16 >
{
public:
    void Decode(HDRColorA* pOut) const;

private:
    struct EncodeParams
    {
        uint8_t uMode;
        LDREndPntPair aEndPts[64][3];
        LDRColorA aLDRPixels[16];
        const HDRColorA* const aHDRPixels;
    };

    static uint8_t Unquantize(uint8_t comp, size_t uPrec)
    {
        comp = comp << (8 - uPrec);
        return comp | (comp >> uPrec);
    }

    static LDRColorA Unquantize(const LDRColorA& c, const LDRColorA& RGBAPrec)
    {
        LDRColorA q;
        q.r = Unquantize(c.r, RGBAPrec.r);
        q.g = Unquantize(c.g, RGBAPrec.g);
        q.b = Unquantize(c.b, RGBAPrec.b);
        q.a = RGBAPrec.a > 0 ? Unquantize(c.a, RGBAPrec.a) : 255;
        return q;
    }

    void EmitBlock(const EncodeParams* pEP, size_t uShape, size_t uRotation, size_t uIndexMode, const LDREndPntPair aEndPts[], const size_t aIndex[], const size_t aIndex2[]);
};

}

extern const DirectX::BC7ModeInfo DAT_143851db0[];   // ms_aInfo

namespace DirectX
{
void D3DX_BC7::EmitBlock(const EncodeParams* pEP, size_t uShape, size_t uRotation, size_t uIndexMode, const LDREndPntPair aEndPts[], const size_t aIndex[], const size_t aIndex2[])
{
    const uint8_t uPartitions = DAT_143851db0[pEP->uMode].uPartitions;

    const size_t uPBits = DAT_143851db0[pEP->uMode].uPBits;
    const size_t uIndexPrec = DAT_143851db0[pEP->uMode].uIndexPrec;
    const size_t uIndexPrec2 = DAT_143851db0[pEP->uMode].uIndexPrec2;
    const LDRColorA RGBAPrec = DAT_143851db0[pEP->uMode].RGBAPrec;
    const LDRColorA RGBAPrecWithP = DAT_143851db0[pEP->uMode].RGBAPrecWithP;
    size_t i;
    size_t uStartBit = 0;
    SetBits(uStartBit, pEP->uMode, 0);
    SetBits(uStartBit, 1, 1);
    SetBits(uStartBit, DAT_143851db0[pEP->uMode].uRotationBits, static_cast<uint8_t>( uRotation ));
    SetBits(uStartBit, DAT_143851db0[pEP->uMode].uIndexModeBits, static_cast<uint8_t>( uIndexMode ));
    SetBits(uStartBit, DAT_143851db0[pEP->uMode].uPartitionBits, static_cast<uint8_t>( uShape ));

    if(uPBits)
    {
        const size_t uNumEP = (1 + uPartitions) << 1;
        uint8_t aPVote[3 << 1] = {0,0,0,0,0,0};
        uint8_t aCount[3 << 1] = {0,0,0,0,0,0};
        for(uint8_t ch = 0; ch < BC7_NUM_CHANNELS; ch++)
        {
            uint8_t ep = 0;
            for(i = 0; i <= uPartitions; i++)
            {
                if(RGBAPrec[ch] == RGBAPrecWithP[ch])
                {
                    SetBits(uStartBit, RGBAPrec[ch], aEndPts[i].A[ch]);
                    SetBits(uStartBit, RGBAPrec[ch], aEndPts[i].B[ch]);
                }
                else
                {
                    SetBits(uStartBit, RGBAPrec[ch], aEndPts[i].A[ch] >> 1);
                    SetBits(uStartBit, RGBAPrec[ch], aEndPts[i].B[ch] >> 1);
                    size_t idx = ep++ * uPBits / uNumEP;
                    aPVote[idx] += aEndPts[i].A[ch] & 0x01;
                    aCount[idx]++;
                    idx = ep++ * uPBits / uNumEP;
                    aPVote[idx] += aEndPts[i].B[ch] & 0x01;
                    aCount[idx]++;
                }
            }
        }

        for(i = 0; i < uPBits; i++)
        {
            SetBits(uStartBit, 1, aPVote[i] > (aCount[i] >> 1) ? 1 : 0);
        }
    }
    else
    {
        for(size_t ch = 0; ch < BC7_NUM_CHANNELS; ch++)
        {
            for(i = 0; i <= uPartitions; i++)
            {
                SetBits(uStartBit, RGBAPrec[ch], aEndPts[i].A[ch] );
                SetBits(uStartBit, RGBAPrec[ch], aEndPts[i].B[ch] );
            }
        }
    }

    const size_t* aI1 = uIndexMode ? aIndex2 : aIndex;
    const size_t* aI2 = uIndexMode ? aIndex : aIndex2;
    for(i = 0; i < 16; i++)
    {
        if(IsFixUpOffset(DAT_143851db0[pEP->uMode].uPartitions, uShape, i))
            SetBits(uStartBit, uIndexPrec - 1, static_cast<uint8_t>( aI1[i] ));
        else
            SetBits(uStartBit, uIndexPrec, static_cast<uint8_t>( aI1[i] ));
    }
    if(uIndexPrec2)
        for(i = 0; i < 16; i++)
            SetBits(uStartBit, i ? uIndexPrec2 : uIndexPrec2 - 1, static_cast<uint8_t>( aI2[i] ));
}
}
}   // namespace f4m_141d60d80
