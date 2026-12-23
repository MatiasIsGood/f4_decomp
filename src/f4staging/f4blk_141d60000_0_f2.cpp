// src/f4staging/f4blk_141d60000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>

// @f4 0x141d600b0
namespace f4m_141d600b0 {
namespace DirectX
{
    struct HDRColorA;

    template<size_t N>
    class CBits
    {
    public:
        unsigned char m_aBits[N];
    };

    class LDRColorA
    {
    public:
        unsigned char r, g, b, a;

        unsigned char& operator[](size_t uElement)
        {
            switch (uElement)
            {
            case 0: return r;
            case 1: return g;
            case 2: return b;
            case 3: return a;
            default: return r;
            }
        }

        const unsigned char& operator[](size_t uElement) const
        {
            switch (uElement)
            {
            case 0: return r;
            case 1: return g;
            case 2: return b;
            case 3: return a;
            default: return r;
            }
        }
    };

    struct LDREndPntPair
    {
        LDRColorA A;
        LDRColorA B;
    };

    struct BC7ModeInfo
    {
        unsigned char uPartitions;
        unsigned char uPartitionBits;
        unsigned char uPBits;
        unsigned char uRotationBits;
        unsigned char uIndexModeBits;
        unsigned char uIndexPrec;
        unsigned char uIndexPrec2;
        LDRColorA rgbaPrec;
        LDRColorA rgbaPrecWithP;
    };

    class D3DX_BC7 : public CBits<16>
    {
    public:
        struct EncodeParams
        {
            unsigned char uMode;
            LDREndPntPair aEndPts[64][3];
            LDRColorA aLDRPixels[16];
            const HDRColorA* aHDRPixels;
        };

    private:
        float MapColors(const EncodeParams* pEP, const LDRColorA aColors[], size_t np, size_t uIndexMode, const LDREndPntPair& endPts, float fMinErr) const;
        void Exhaustive(const EncodeParams* pEP, const LDRColorA aColors[], size_t np, size_t uIndexMode, size_t ch, float& fOrgErr, LDREndPntPair& optEndPt) const;
    };
}

extern "C" const DirectX::BC7ModeInfo DAT_143851db4[];
extern "C" unsigned char& FUN_141d65a00(DirectX::LDRColorA*, size_t);

// src: PC_PDB_2019 0x141d600b0
void DirectX::D3DX_BC7::Exhaustive(
    const EncodeParams* pEP,
    const LDRColorA aColors[],
    size_t np,
    size_t uIndexMode,
    size_t ch,
    float& fOrgErr,
    LDREndPntPair& optEndPt) const
{
    unsigned char uPrec = DAT_143851db4[pEP->uMode].rgbaPrec[ch];
    float fBestErr = fOrgErr;
    if (fBestErr == 0.0f)
        return;

    LDREndPntPair tmpEndPt = optEndPt;
    int alow = (std::max<int>)(0, optEndPt.A[ch] - 5);
    int ahigh = (std::min<int>)((1 << uPrec) - 1, optEndPt.A[ch] + 5);
    int blow = (std::max<int>)(0, optEndPt.B[ch] - 5);
    int bhigh = (std::min<int>)((1 << uPrec) - 1, optEndPt.B[ch] + 5);

    int aopt = 0;
    int bopt = 0;
    if (optEndPt.A[ch] <= optEndPt.B[ch])
    {
        for (int a = alow; a <= ahigh; ++a)
        {
            int b = (std::max)(a, blow);
            if (b < bhigh)
            {
                unsigned char& rA = FUN_141d65a00(&tmpEndPt.A, ch);
                unsigned char& rB = FUN_141d65a00(&tmpEndPt.B, ch);
                do
                {
                    rA = static_cast<unsigned char>(a);
                    rB = static_cast<unsigned char>(b);
                    float fErr = MapColors(pEP, aColors, np, uIndexMode, tmpEndPt, fBestErr);
                    if (fErr < fBestErr)
                    {
                        aopt = a;
                        bopt = b;
                        fBestErr = fErr;
                    }
                    ++b;
                } while (b < bhigh);
            }
        }
    }
    else
    {
        for (int b = blow; b < bhigh; ++b)
        {
            int a = (std::max)(b, alow);
            if (a <= ahigh)
            {
                unsigned char& rA = FUN_141d65a00(&tmpEndPt.A, ch);
                unsigned char& rB = FUN_141d65a00(&tmpEndPt.B, ch);
                do
                {
                    rA = static_cast<unsigned char>(a);
                    rB = static_cast<unsigned char>(b);
                    float fErr = MapColors(pEP, aColors, np, uIndexMode, tmpEndPt, fBestErr);
                    if (fErr < fBestErr)
                    {
                        aopt = a;
                        bopt = b;
                        fBestErr = fErr;
                    }
                    ++a;
                } while (a <= ahigh);
            }
        }
    }

    if (fBestErr < fOrgErr)
    {
        optEndPt.A[ch] = static_cast<unsigned char>(aopt);
        optEndPt.B[ch] = static_cast<unsigned char>(bopt);
        fOrgErr = fBestErr;
    }
}
}   // namespace f4m_141d600b0

// @f4 0x141d60540
namespace f4m_141d60540 {
// src: PC_PDB_2019 0x141d60540
// src: DirectXTex (MIT, Microsoft) BC6HBC7.cpp, 2012 release: D3DX_BC7::OptimizeOne

namespace DirectX {

class HDRColorA;

class LDRColorA {
public:
  uint8_t r, g, b, a;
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
  static LDRColorA Quantize(const LDRColorA& c, const LDRColorA& RGBAPrec);
  // Q14: noalias keeps the best error in a register across the PerturbOne calls, as the game does
  __declspec(noalias) float PerturbOne(const EncodeParams* pEP, const LDRColorA aColors[], size_t np, size_t uIndexMode, size_t ch,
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

void D3DX_BC7::OptimizeOne(const EncodeParams* pEP, const LDRColorA aColors[], size_t np, size_t uIndexMode,
                           float fOrgErr, const LDREndPntPair& org, LDREndPntPair& opt) const
{

    float fOptErr = fOrgErr;
    opt = org;

    LDREndPntPair new_a, new_b;
    LDREndPntPair newEndPts;
    uint8_t do_b;

    // now optimize each channel separately
    for(size_t ch = 0; ch < 4; ++ch)
    {
        if(DAT_143851db0[pEP->uMode].RGBAPrecWithP[ch] == 0)
            continue;

        // figure out which endpoint when perturbed gives the most improvement and start there
        // if we just alternate, we can easily end up in a local minima
        float fErr0 = PerturbOne(pEP, aColors, np, uIndexMode, ch, opt, new_a, fOptErr, 0);	// perturb endpt A
        float fErr1 = PerturbOne(pEP, aColors, np, uIndexMode, ch, opt, new_b, fOptErr, 1);	// perturb endpt B

        uint8_t& copt_a = opt.A[ch];
        uint8_t& copt_b = opt.B[ch];
        uint8_t& cnew_a = new_a.A[ch];
        uint8_t& cnew_b = new_a.B[ch];

        if(fErr0 < fErr1)
        {
            if(fErr0 >= fOptErr)
                continue;
            copt_a = cnew_a;
            fOptErr = fErr0;
            do_b = 1;		// do B next
        }
        else
        {
            if(fErr1 >= fOptErr)
                continue;
            copt_b = cnew_b;
            fOptErr = fErr1;
            do_b = 0;		// do A next
        }

        // now alternate endpoints and keep trying until there is no improvement
        for( ; ; )
        {
            float fErr = PerturbOne(pEP, aColors, np, uIndexMode, ch, opt, newEndPts, fOptErr, do_b);
            if(fErr >= fOptErr)
                break;
            if(do_b == 0)
                copt_a = cnew_a;
            else
                copt_b = cnew_b;
            fOptErr = fErr;
            do_b = 1 - do_b;	// now move the other endpoint
        }
    }

    // finally, do a small exhaustive search around what we think is the global minima to be sure
    for(size_t ch = 0; ch < 4; ch++)
        Exhaustive(pEP, aColors, np, uIndexMode, ch, fOptErr, opt);
}

}
}   // namespace f4m_141d60540
