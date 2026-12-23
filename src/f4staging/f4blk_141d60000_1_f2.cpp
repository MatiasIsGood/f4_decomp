// src/f4staging/f4blk_141d60000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>

// @f4 0x141d61ad0
namespace f4m_141d61ad0 {
// src: PC_PDB_2019 0x141d61ad0
// src: DirectXTex (MIT, Microsoft) BC6HBC7.cpp, 2012 release: D3DX_BC7::Refine

namespace DirectX {

class HDRColorA;

class LDRColorA {
public:
  uint8_t r, g, b, a;
  LDRColorA() {}
  LDRColorA(uint8_t _r, uint8_t _g, uint8_t _b, uint8_t _a) : r(_r), g(_g), b(_b), a(_a) {}
  const uint8_t& operator[](size_t uElement) const {
    switch (uElement) {
    case 0: return r;
    case 1: return g;
    case 2: return b;
    case 3: return a;
    default: return r;
    }
  }
  uint8_t& operator[](size_t uElement) {
    switch (uElement) {
    case 0: return r;
    case 1: return g;
    case 2: return b;
    case 3: return a;
    default: return r;
    }
  }
};

struct LDREndPntPair {
  LDRColorA A;
  LDRColorA B;
};

extern const uint8_t DAT_142e3b5a0[3][64][16];

class D3DX_BC7 {
public:
  struct ModeInfo {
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

  struct EncodeParams {
    uint8_t uMode;
    LDREndPntPair aEndPts[64][3];
    LDRColorA aLDRPixels[16];
    const HDRColorA* aHDRPixels;
  };

private:
  static uint8_t Quantize(uint8_t comp, uint8_t uPrec) {
    uint8_t rnd = (uint8_t)std::min<uint16_t>(255, uint16_t(comp) + (1 << (7 - uPrec)));
    return rnd >> (8 - uPrec);
  }
  static LDRColorA Quantize(const LDRColorA& c, const LDRColorA& RGBAPrec) {
    LDRColorA q;
    q.r = Quantize(c.r, RGBAPrec.r);
    q.g = Quantize(c.g, RGBAPrec.g);
    q.b = Quantize(c.b, RGBAPrec.b);
    if (RGBAPrec.a)
      q.a = Quantize(c.a, RGBAPrec.a);
    else
      q.a = 255;
    return q;
  }
  float PerturbOne(const EncodeParams* pEP, const LDRColorA aColors[], size_t np, size_t uIndexMode, size_t ch,
                   const LDREndPntPair& old_endpts, LDREndPntPair& new_endpts, float old_err, uint8_t do_b) const;
  void Exhaustive(const EncodeParams* pEP, const LDRColorA aColors[], size_t np, size_t uIndexMode, size_t ch,
                  float& fOrgErr, LDREndPntPair& optEndPt) const;
  void OptimizeOne(const EncodeParams* pEP, const LDRColorA aColors[], size_t np, size_t uIndexMode, float fOrgErr,
                   const LDREndPntPair& org, LDREndPntPair& opt) const;
  void OptimizeEndPoints(const EncodeParams* pEP, size_t uShape, size_t uIndexMode, const float afOrgErr[],
                         const LDREndPntPair aOrgEndPts[], LDREndPntPair aOptEndPts[]) const;
  float Refine(const EncodeParams* pEP, size_t uShape, size_t uRotation, size_t uIndexMode);
  void AssignIndices(const EncodeParams* pEP, size_t uShape, size_t uIndexMode, LDREndPntPair aEndPts[],
                     size_t aIndices[], size_t aIndices2[], float afTotErr[]) const;
  void EmitBlock(const EncodeParams* pEP, size_t uShape, size_t uRotation, size_t uIndexMode,
                 const LDREndPntPair aEndPts[], const size_t aIndex[], const size_t aIndex2[]);
};

extern D3DX_BC7::ModeInfo DAT_143851db0[];

inline void D3DX_BC7::OptimizeEndPoints(const EncodeParams* pEP, size_t uShape, size_t uIndexMode, const float afOrgErr[],
                                 const LDREndPntPair aOrgEndPts[], LDREndPntPair aOptEndPts[]) const
{
    const uint8_t uPartitions = DAT_143851db0[pEP->uMode].uPartitions;

    LDRColorA aPixels[16];

    for(size_t p = 0; p <= uPartitions; ++p)
    {
        // collect the pixels in the region
        size_t np = 0;
        for(size_t i = 0; i < 16; ++i)
            if(DAT_142e3b5a0[uPartitions][uShape][i] == p)
                aPixels[np++] = pEP->aLDRPixels[i];

        OptimizeOne(pEP, aPixels, np, uIndexMode, afOrgErr[p], aOrgEndPts[p], aOptEndPts[p]);
    }
}

float D3DX_BC7::Refine(const EncodeParams* pEP, size_t uShape, size_t uRotation, size_t uIndexMode)
{
    const LDREndPntPair* aEndPts = pEP->aEndPts[uShape];

    const size_t uPartitions = DAT_143851db0[pEP->uMode].uPartitions;

    LDREndPntPair aOrgEndPts[3];
    LDREndPntPair aOptEndPts[3];
    size_t aOrgIdx[16];
    size_t aOrgIdx2[16];
    float aOrgErr[3];
    float aOptErr[3];

    for(size_t p = 0; p <= uPartitions; p++)
    {
        aOrgEndPts[p].A = Quantize(aEndPts[p].A, DAT_143851db0[pEP->uMode].RGBAPrecWithP);
        aOrgEndPts[p].B = Quantize(aEndPts[p].B, DAT_143851db0[pEP->uMode].RGBAPrecWithP);
    }

    AssignIndices(pEP, uShape, uIndexMode, aOrgEndPts, aOrgIdx, aOrgIdx2, aOrgErr);
    OptimizeEndPoints(pEP, uShape, uIndexMode, aOrgErr, aOrgEndPts, aOptEndPts);
    {
    size_t aOptIdx[16];
    size_t aOptIdx2[16];
    AssignIndices(pEP, uShape, uIndexMode, aOptEndPts, aOptIdx, aOptIdx2, aOptErr);

    float fOrgTotErr = 0, fOptTotErr = 0;
    for(size_t p = 0; p <= uPartitions; p++)
    {
        fOrgTotErr += aOrgErr[p];
        fOptTotErr += aOptErr[p];
    }
    if(fOptTotErr < fOrgTotErr)
    {
        EmitBlock(pEP, uShape, uRotation, uIndexMode, aOptEndPts, aOptIdx, aOptIdx2);
        return fOptTotErr;
    }
    else
    {
        EmitBlock(pEP, uShape, uRotation, uIndexMode, aOrgEndPts, aOrgIdx, aOrgIdx2);
        return fOrgTotErr;
    }
    }
}

}
}   // namespace f4m_141d61ad0
