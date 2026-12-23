// src/f4staging/f4blk_141d50000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x141d5c0f0
namespace f4m_141d5c0f0 {
namespace DirectX {
class D3DX_BC6H {
private:
    static int Unquantize(int comp, uint8_t uBitsPerComp, bool bSigned);
};
// src: PC_PDB_2019 0x141d5c0f0
int D3DX_BC6H::Unquantize(int comp, uint8_t uBitsPerComp, bool bSigned)
{
    int unq = 0, s = 0;
    if(bSigned)
    {
        if(uBitsPerComp >= 16)
        {
            unq = comp;
        }
        else
        {
            if(comp < 0)
            {
                s = 1;
                comp = -comp;
            }

            if(comp == 0) unq = 0;
            else if(comp >= ((1 << (uBitsPerComp - 1)) - 1)) unq = 0x7FFF;
            else unq = ((comp << 15) + 0x4000) >> (uBitsPerComp-1);

            if(s) unq = -unq;
        }
    }
    else
    {
        if(uBitsPerComp >= 15) unq = comp;
        else if(comp == 0) unq = 0;
        else if(comp == ((1 << uBitsPerComp) - 1)) unq = 0xFFFF;
        else unq = ((comp << 16) + 0x8000) >> uBitsPerComp;
    }

    return unq;
}
}
}   // namespace f4m_141d5c0f0

// @f4 0x141d5c180
namespace f4m_141d5c180 {
// Reasoned: scales a value by 31/32 (rounded toward zero when signed), or by 31/64 when not.
int32_t FUN_141d5c180(int32_t value, bool signedScale)
{
    if (signedScale)
    {
        if (value < 0)
            return -((-value * 31) >> 5);
        return (value * 31) >> 5;
    }
    return (value * 31) >> 6;
}
}   // namespace f4m_141d5c180

// @f4 0x141d5c1b0
namespace f4m_141d5c1b0 {
// src: DirectXTex apr2014 BC6HBC7.cpp, D3DX_BC6H::EndPointsFit and NBits (MIT licence, Microsoft Corporation)
// src: PC_PDB_2019 0x141d5c1b0

namespace DirectX
{

class HDRColorA;

struct LDRColorA
{
    uint8_t r, g, b, a;
};

struct INTColor
{
    int r, g, b;
};

struct INTEndPntPair
{
    INTColor A;
    INTColor B;
};

class D3DX_BC6H
{
public:
    struct ModeInfo
    {
        uint8_t uMode;
        uint8_t uPartitions;
        bool bTransformed;
        uint8_t uIndexPrec;
        LDRColorA RGBAPrec[2][2];
    };

    struct EncodeParams
    {
        float fBestErr;
        const bool bSigned;
        uint8_t uMode;
        uint8_t uShape;
        const HDRColorA* aHDRPixels;
        INTEndPntPair aUnqEndPts[32][2];
        INTColor aIPixels[16];
    };

    static bool EndPointsFit(const EncodeParams* pEP, const INTEndPntPair aEndPts[]);
};

extern const D3DX_BC6H::ModeInfo DAT_143851c90[];

inline static int NBits(int n, bool bIsSigned)
{
    int nb;
    if(n == 0)
    {
        return 0;
    }
    else if(n > 0)
    {
        for(nb = 0; n; ++nb, n >>= 1);
        return nb + (bIsSigned ? 1 : 0);
    }
    else
    {
        for(nb = 0; n < -1; ++nb, n >>= 1) ;
        return nb + 1;
    }
}

bool D3DX_BC6H::EndPointsFit(const EncodeParams* pEP, const INTEndPntPair aEndPts[])
{
    const bool bTransformed = DAT_143851c90[pEP->uMode].bTransformed;
    const bool bIsSigned = pEP->bSigned;
    const LDRColorA& Prec0 = DAT_143851c90[pEP->uMode].RGBAPrec[0][0];
    const LDRColorA& Prec1 = DAT_143851c90[pEP->uMode].RGBAPrec[0][1];
    const LDRColorA& Prec2 = DAT_143851c90[pEP->uMode].RGBAPrec[1][0];
    const LDRColorA& Prec3 = DAT_143851c90[pEP->uMode].RGBAPrec[1][1];

    INTColor aBits[4];
    aBits[0].r = NBits(aEndPts[0].A.r, bIsSigned);
    aBits[0].g = NBits(aEndPts[0].A.g, bIsSigned);
    aBits[0].b = NBits(aEndPts[0].A.b, bIsSigned);
    aBits[1].r = NBits(aEndPts[0].B.r, bTransformed || bIsSigned);
    aBits[1].g = NBits(aEndPts[0].B.g, bTransformed || bIsSigned);
    aBits[1].b = NBits(aEndPts[0].B.b, bTransformed || bIsSigned);
    if(aBits[0].r > Prec0.r || aBits[1].r > Prec1.r ||
       aBits[0].g > Prec0.g || aBits[1].g > Prec1.g ||
       aBits[0].b > Prec0.b || aBits[1].b > Prec1.b)
        return false;

    if(DAT_143851c90[pEP->uMode].uPartitions)
    {
        aBits[2].r = NBits(aEndPts[1].A.r, bTransformed || bIsSigned);
        aBits[2].g = NBits(aEndPts[1].A.g, bTransformed || bIsSigned);
        aBits[2].b = NBits(aEndPts[1].A.b, bTransformed || bIsSigned);
        aBits[3].r = NBits(aEndPts[1].B.r, bTransformed || bIsSigned);
        aBits[3].g = NBits(aEndPts[1].B.g, bTransformed || bIsSigned);
        aBits[3].b = NBits(aEndPts[1].B.b, bTransformed || bIsSigned);

        if(aBits[2].r > Prec2.r || aBits[3].r > Prec3.r ||
           aBits[2].g > Prec2.g || aBits[3].g > Prec3.g ||
           aBits[2].b > Prec2.b || aBits[3].b > Prec3.b)
            return false;
    }

    return true;
}

}
}   // namespace f4m_141d5c1b0

// @f4 0x141d5c500
namespace f4m_141d5c500 {
// src: PC_PDB_2019 0x141d5c500
// src: DirectXTex (MIT, Microsoft) BC6HBC7.cpp, 2012 release: D3DX_BC6H::GeneratePaletteQuantized

namespace DirectX {

const uint32_t BC67_WEIGHT_MAX = 64;
const uint32_t BC67_WEIGHT_SHIFT = 6;
const uint32_t BC67_WEIGHT_ROUND = 32;

class LDRColorA {
public:
  uint8_t r, g, b, a;
};

class INTColor {
public:
  int r, g, b;
  INTColor() {}
  INTColor(int nr, int ng, int nb) : r(nr), g(ng), b(nb) {}
};

struct INTEndPntPair {
  INTColor A;
  INTColor B;
};

class D3DX_BC6H {
public:
  struct EncodeParams {
    float fBestErr;
    bool bSigned;
    uint8_t uMode;
  };

  struct ModeInfo {
    uint8_t uMode;
    uint8_t uPartitions;
    bool bTransformed;
    uint8_t uIndexPrec;
    LDRColorA RGBAPrec[2][2];
  };

private:
  void GeneratePaletteQuantized(const EncodeParams* pEP, const INTEndPntPair& endPts, INTColor aPalette[]) const;
  // Q14: Unquantize reads and writes no memory; the caller keeps the endpoint precisions in registers across the calls
  __declspec(noalias) static int Unquantize(int comp, uint8_t uBitsPerComp, bool bSigned);
  static int FinishUnquantize(int comp, bool bSigned) {
    if (bSigned)
      return (comp < 0) ? -(((-comp) * 31) >> 5) : (comp * 31) >> 5;
    else
      return (comp * 31) >> 6;
  }
};

extern D3DX_BC6H::ModeInfo DAT_143851c90[];
extern const int DAT_142e3c3f0[];
extern const int DAT_142e3c410[];

void D3DX_BC6H::GeneratePaletteQuantized(const EncodeParams* pEP, const INTEndPntPair& endPts, INTColor aPalette[]) const {
  const size_t uIndexPrec = DAT_143851c90[pEP->uMode].uIndexPrec;
  const size_t uNumIndices = 1 << uIndexPrec;
  const LDRColorA& Prec = DAT_143851c90[pEP->uMode].RGBAPrec[0][0];

  INTEndPntPair unqEndPts;
  unqEndPts.A.r = Unquantize(endPts.A.r, Prec.r, pEP->bSigned);
  unqEndPts.A.g = Unquantize(endPts.A.g, Prec.g, pEP->bSigned);
  unqEndPts.A.b = Unquantize(endPts.A.b, Prec.b, pEP->bSigned);
  unqEndPts.B.r = Unquantize(endPts.B.r, Prec.r, pEP->bSigned);
  unqEndPts.B.g = Unquantize(endPts.B.g, Prec.g, pEP->bSigned);
  unqEndPts.B.b = Unquantize(endPts.B.b, Prec.b, pEP->bSigned);

  const int* aWeights = nullptr;
  switch (uIndexPrec) {
  case 3: aWeights = DAT_142e3c3f0; break;
  case 4: aWeights = DAT_142e3c410; break;
  default:
    for (size_t i = 0; i < uNumIndices; ++i)
      aPalette[i] = INTColor(0, 0, 0);
    return;
  }

  for (size_t i = 0; i < uNumIndices; ++i) {
    aPalette[i].r = FinishUnquantize(
        (unqEndPts.A.r * (BC67_WEIGHT_MAX - aWeights[i]) + unqEndPts.B.r * aWeights[i] + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT,
        pEP->bSigned);
    aPalette[i].g = FinishUnquantize(
        (unqEndPts.A.g * (BC67_WEIGHT_MAX - aWeights[i]) + unqEndPts.B.g * aWeights[i] + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT,
        pEP->bSigned);
    aPalette[i].b = FinishUnquantize(
        (unqEndPts.A.b * (BC67_WEIGHT_MAX - aWeights[i]) + unqEndPts.B.b * aWeights[i] + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT,
        pEP->bSigned);
  }
}

}
}   // namespace f4m_141d5c500

// @f4 0x141d5cac0
namespace f4m_141d5cac0 {
// src: DirectXTex BC6HBC7.cpp, D3DX_BC6H::PerturbOne.
// BC6H uses a logarithmic endpoint search in quantized RGB space.
struct BC6HIntegerColor {
    int channels[3];
};
struct BC6HEndpointPair {
    BC6HIntegerColor a;
    BC6HIntegerColor b;
};
struct BC6HEncodeParams {
    float bestError;
    bool isSigned;
    uint8_t mode;
};
struct BC6HModeInfo {
    uint8_t tag;
    uint8_t partitions;
    bool transformed;
    uint8_t indexPrecision;
    uint8_t colorPrecisions[2][2][4];
};
struct BC6HEncoder;

extern const BC6HModeInfo DAT_143851c90[];
float FUN_141d5c740(const BC6HEncoder*, const BC6HEncodeParams*, const BC6HIntegerColor*,
                    size_t, const BC6HEndpointPair&) throw();

float FUN_141d5cac0(const BC6HEncoder* encoder, const BC6HEncodeParams* parameters,
                    const BC6HIntegerColor* pixels, size_t pixelCount, uint8_t channel,
                    const BC6HEndpointPair& original, BC6HEndpointPair& result,
                    float originalError, int endpoint) throw()
{
    uint8_t precision;
    switch (channel) {
    case 0: precision = DAT_143851c90[parameters->mode].colorPrecisions[0][0][0]; break;
    case 1: precision = DAT_143851c90[parameters->mode].colorPrecisions[0][0][1]; break;
    case 2: precision = DAT_143851c90[parameters->mode].colorPrecisions[0][0][2]; break;
    default:
        result = original;
        return FLT_MAX;
    }
    result = original;
    BC6HEndpointPair candidate(original);
    int bestStep = 0;
    float minimumError = originalError;

    for (int step = 1 << (precision - 1); step; step >>= 1) {
        bool improved = false;
        for (int sign = -1; sign <= 1; sign += 2) {
            if (endpoint == 0) {
                candidate.a.channels[channel] = result.a.channels[channel] + sign * step;
                if (candidate.a.channels[channel] < 0 ||
                    candidate.a.channels[channel] >= (1 << precision))
                    continue;
            } else {
                candidate.b.channels[channel] = result.b.channels[channel] + sign * step;
                if (candidate.b.channels[channel] < 0 ||
                    candidate.b.channels[channel] >= (1 << precision))
                    continue;
            }
            const float error = FUN_141d5c740(encoder, parameters, pixels, pixelCount, candidate);
            if (!(error >= minimumError)) {
                improved = true;
                minimumError = error;
                bestStep = sign * step;
            }
        }
        if (improved) {
            if (endpoint == 0)
                result.a.channels[channel] += bestStep;
            else
                result.b.channels[channel] += bestStep;
        }
    }
    return minimumError;
}
}   // namespace f4m_141d5cac0
