// src/f4staging/f4blk_141d50000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <algorithm>
#include <float.h>

// @f4 0x141d5b3b0
namespace f4m_141d5b3b0 {
// src: PC_PDB_2019 0x141d5b3b0

namespace DirectX
{
    class BC4_UNORM
    {
    public:
        float DecodeFromIndex(unsigned long long index) const;

        unsigned char m_data[8];
    };
}

float DirectX::BC4_UNORM::DecodeFromIndex(unsigned long long index) const
{
    if (index == 0)
        return static_cast<float>(m_data[0]) * (1.0f / 255.0f);

    if (index == 1)
        return static_cast<float>(m_data[1]) * (1.0f / 255.0f);

    float const value0 = static_cast<float>(m_data[0]) * (1.0f / 255.0f);
    float const value1 = static_cast<float>(m_data[1]) * (1.0f / 255.0f);

    if (m_data[0] > m_data[1])
    {
        unsigned long long const step = index - 1;
        return (static_cast<float>(7 - step) * value0 + static_cast<float>(step) * value1) * (1.0f / 7.0f);
    }

    if (index == 6)
        return 0.0f;

    if (index == 7)
        return 1.0f;

    unsigned long long const step = index - 1;
    return (static_cast<float>(5 - step) * value0 + static_cast<float>(step) * value1) * (1.0f / 5.0f);
}
}   // namespace f4m_141d5b3b0

// @f4 0x141d5b4c0
namespace f4m_141d5b4c0 {
uint32_t FUN_141d5b4c0(uint64_t* bits, uint8_t index)
{
    uint8_t scaled = (uint8_t)(index * 3);
    uint8_t shift = (uint8_t)(scaled + 0x10);
    return (uint32_t)(*bits >> shift) & 7;
}
}   // namespace f4m_141d5b4c0

// @f4 0x141d5b4e0
namespace f4m_141d5b4e0 {
uint32_t FUN_141d5b4e0(uint64_t* bits, uint8_t index)
{
    uint8_t doubled = (uint8_t)(index + index);
    index = (uint8_t)(index + doubled);
    uint32_t shift = (uint8_t)(index + 16);
    return (uint32_t)((*bits >> shift) & 7);
}
}   // namespace f4m_141d5b4e0

// @f4 0x141d5b500
namespace f4m_141d5b500 {
class BitPacked;

uint32_t FUN_141d5b280(BitPacked* self, uint32_t bits);

class BitPacked {
public:
    uint64_t words;

    uint32_t ExtractField(uint8_t value);
};

uint32_t BitPacked::ExtractField(uint8_t value)
{
    uint8_t doubled = value + value;
    uint8_t shift = value + doubled + 0x10;
    uint32_t bits = (uint32_t)((words >> shift) & 7);
    return FUN_141d5b280(this, bits);
}
}   // namespace f4m_141d5b500

// @f4 0x141d5b520
namespace f4m_141d5b520 {
void FUN_141d5b3b0(void *object, uint32_t value);

void FUN_141d5b520(void *object, unsigned char index) {
  unsigned char doubled = index + index;
  index += doubled;
  unsigned char shift = index + 0x10;
  uint64_t bits = *static_cast<uint64_t *>(object);
  FUN_141d5b3b0(object, static_cast<uint32_t>((bits >> shift) & 7));
}
}   // namespace f4m_141d5b520

// @f4 0x141d5b540
namespace f4m_141d5b540 {
void FUN_141d5b540(uint64_t* value, uint64_t bitOffset, uint64_t bits)
{
    uint64_t mask = ~(7ULL << (bitOffset * 3 + 16));
    *value = (*value & mask) | (bits << (bitOffset * 3 + 16));
}
}   // namespace f4m_141d5b540

// @f4 0x141d5b570
namespace f4m_141d5b570 {
void FUN_141d5b570(uint64_t* value, uint64_t bitOffset, uint64_t bits)
{
    uint64_t mask = ~(7ULL << (bitOffset * 3 + 16));
    *value = (*value & mask) | (bits << (bitOffset * 3 + 16));
}
}   // namespace f4m_141d5b570

// @f4 0x141d5b5a0
namespace f4m_141d5b5a0 {
// src: PC_PDB_2019 0x141d5b5a0
// src: DirectXTex (MIT, Microsoft) BC6HBC7.cpp, 2012 release: D3DX_BC6H::Decode

namespace DirectX {

typedef uint16_t HALF;

namespace PackedVector {
float XMConvertHalfToFloat(HALF Value);
}

class HDRColorA {
public:
  float r, g, b, a;
  HDRColorA() {}
  HDRColorA(float _r, float _g, float _b, float _a) : r(_r), g(_g), b(_b), a(_a) {}
};

class LDRColorA {
public:
  uint8_t r, g, b, a;
};

class INTColor {
public:
  int r, g, b;
  INTColor() {}
  INTColor& SignExtend(const LDRColorA& Prec) {
    r = ((((r) & (1 << ((Prec.r) - 1))) ? ((~0) << (Prec.r)) : 0) | (r));
    g = ((((g) & (1 << ((Prec.g) - 1))) ? ((~0) << (Prec.g)) : 0) | (g));
    b = ((((b) & (1 << ((Prec.b) - 1))) ? ((~0) << (Prec.b)) : 0) | (b));
    return *this;
  }
  void ToF16(HALF aF16[3], bool bSigned) const {
    aF16[0] = INT2F16(r, bSigned);
    aF16[1] = INT2F16(g, bSigned);
    aF16[2] = INT2F16(b, bSigned);
  }

private:
  static HALF INT2F16(int input, bool bSigned) {
    HALF h;
    uint16_t out;
    if (bSigned) {
      int s = 0;
      if (input < 0) {
        s = 0x8000;
        input = -input;
      }
      out = uint16_t(s | input);
    } else {
      out = (uint16_t)input;
    }
    *((uint16_t*)&h) = out;
    return h;
  }
};

__declspec(align(8)) struct INTEndPntPair {
  INTColor A;
  INTColor B;
};

void TransformInverse(INTEndPntPair aEndPts[], const LDRColorA& Prec, bool bSigned);

template< size_t SizeInBytes >
class CBits
{
public:
    uint8_t GetBit(_Inout_ size_t& uStartBit) const
    {
        size_t uIndex = uStartBit >> 3;
        uint8_t ret = (m_uBits[uIndex] >> (uStartBit - (uIndex << 3))) & 0x01;
        uStartBit++;
        return ret;
    }

    uint8_t GetBits(_Inout_ size_t& uStartBit, _In_ size_t uNumBits) const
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

    private:
    uint8_t m_uBits[ SizeInBytes ];
};

class D3DX_BC6H : private CBits<16> {
public:
  void Decode(bool bSigned, HDRColorA* pOut) const;

  enum EField : uint8_t { NA, M, D, RW, RX, RY, RZ, GW, GX, GY, GZ, BW, BX, BY, BZ };

  struct ModeDescriptor {
    EField m_eField;
    uint8_t m_uBit;
  };

  struct ModeInfo {
    uint8_t uMode;
    uint8_t uPartitions;
    bool bTransformed;
    uint8_t uIndexPrec;
    LDRColorA RGBAPrec[2][2];
  };

private:
  // Q14: Unquantize reads and writes no memory; the caller keeps values in registers across the calls
  __declspec(noalias) static int Unquantize(int comp, uint8_t uBitsPerComp, bool bSigned);
  static int FinishUnquantize(int comp, bool bSigned);
};

extern const D3DX_BC6H::ModeDescriptor DAT_142e3c450[][82];
extern D3DX_BC6H::ModeInfo DAT_143851c90[];
extern const int DAT_142e3cd50[];
extern const uint8_t DAT_142e3b5a0[3][64][16];
extern const uint8_t DAT_142e3c1a0[3][64][3];
extern const int DAT_142e3c3f0[];
extern const int DAT_142e3c410[];

const size_t NUM_PIXELS_PER_BLOCK = 16;
const uint32_t BC67_WEIGHT_MAX = 64;
const uint32_t BC67_WEIGHT_SHIFT = 6;
const uint32_t BC67_WEIGHT_ROUND = 32;
const int BC6H_MAX_REGIONS = 2;

inline static bool IsFixUpOffset(_In_range_(0,2) size_t uPartitions, _In_range_(0,63) size_t uShape, _In_range_(0,15) size_t uOffset)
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

inline static void FillWithErrorColors( _Out_cap_c_(NUM_PIXELS_PER_BLOCK) HDRColorA* pOut )
{
    for(size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
    {
        pOut[i] = HDRColorA(0.0f, 0.0f, 0.0f, 1.0f);
    }
}

inline int D3DX_BC6H::FinishUnquantize(int comp, bool bSigned)
{
    if(bSigned)
    {
        return (comp < 0) ? -(((-comp) * 31) >> 5) : (comp * 31) >> 5;  // scale the magnitude by 31/32
    }
    else
    {
        return (comp * 31) >> 6;                                        // scale the magnitude by 31/64
    }
}

void D3DX_BC6H::Decode(bool bSigned, HDRColorA* pOut) const
{

    size_t uStartBit = 0;
    uint8_t uMode = GetBits(uStartBit, 2);
    if(uMode != 0x00 && uMode != 0x01)
    {
        uMode = (GetBits(uStartBit, 3) << 2) | uMode;
    }


    if ( DAT_142e3cd50[uMode] >= 0 )
    {
        const D3DX_BC6H::ModeDescriptor* desc = DAT_142e3c450[DAT_142e3cd50[uMode]];

        const D3DX_BC6H::ModeInfo& info = DAT_143851c90[DAT_142e3cd50[uMode]];

        INTEndPntPair aEndPts[BC6H_MAX_REGIONS];
        memset(aEndPts, 0, BC6H_MAX_REGIONS * 2 * sizeof(INTColor));
        uint32_t uShape = 0;

        // Read header
        const size_t uHeaderBits = info.uPartitions != 0 ? 82 : 65;
        while(uStartBit < uHeaderBits)
        {
            size_t uCurBit = uStartBit;
            if(GetBit(uStartBit))
            {
                switch(desc[uCurBit].m_eField)
                {
                case D3DX_BC6H::D:  uShape |= 1 << uint32_t(desc[uCurBit].m_uBit); break;
                case D3DX_BC6H::RW: aEndPts[0].A.r |= 1 << uint32_t(desc[uCurBit].m_uBit); break;
                case D3DX_BC6H::RX: aEndPts[0].B.r |= 1 << uint32_t(desc[uCurBit].m_uBit); break;
                case D3DX_BC6H::RY: aEndPts[1].A.r |= 1 << uint32_t(desc[uCurBit].m_uBit); break;
                case D3DX_BC6H::RZ: aEndPts[1].B.r |= 1 << uint32_t(desc[uCurBit].m_uBit); break;
                case D3DX_BC6H::GW: aEndPts[0].A.g |= 1 << uint32_t(desc[uCurBit].m_uBit); break;
                case D3DX_BC6H::GX: aEndPts[0].B.g |= 1 << uint32_t(desc[uCurBit].m_uBit); break;
                case D3DX_BC6H::GY: aEndPts[1].A.g |= 1 << uint32_t(desc[uCurBit].m_uBit); break;
                case D3DX_BC6H::GZ: aEndPts[1].B.g |= 1 << uint32_t(desc[uCurBit].m_uBit); break;
                case D3DX_BC6H::BW: aEndPts[0].A.b |= 1 << uint32_t(desc[uCurBit].m_uBit); break;
                case D3DX_BC6H::BX: aEndPts[0].B.b |= 1 << uint32_t(desc[uCurBit].m_uBit); break;
                case D3DX_BC6H::BY: aEndPts[1].A.b |= 1 << uint32_t(desc[uCurBit].m_uBit); break;
                case D3DX_BC6H::BZ: aEndPts[1].B.b |= 1 << uint32_t(desc[uCurBit].m_uBit); break;
                default:
                    {
                        FillWithErrorColors( pOut );
                        return;
                    }
                }
            }
        }


        // Sign extend necessary end points
        if(bSigned)
        {
            aEndPts[0].A.SignExtend(info.RGBAPrec[0][0]);
        }
        if(bSigned || info.bTransformed)
        {
            for(size_t p = 0, n = info.uPartitions; p <= n; ++p)
            {
                if(p != 0)
                {
                    aEndPts[p].A.SignExtend(info.RGBAPrec[p][0]);
                }
                aEndPts[p].B.SignExtend(info.RGBAPrec[p][1]);
            }
        }

        // Inverse transform the end points
        if(info.bTransformed)
        {
            TransformInverse(aEndPts, info.RGBAPrec[0][0], bSigned);
        }

        // Read indices
        for(size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
        {
            size_t uNumBits = IsFixUpOffset(info.uPartitions, uShape, i) ? info.uIndexPrec-1 : info.uIndexPrec;
            if ( uStartBit + uNumBits > 128 )
            {
                FillWithErrorColors( pOut );
                return;
            }
            uint8_t uIndex = GetBits(uStartBit, uNumBits);

            if ( uIndex >= ((info.uPartitions != 0) ? 8 : 16) )
            {
                FillWithErrorColors( pOut );
                return;
            }

            size_t uRegion = DAT_142e3b5a0[info.uPartitions][uShape][i];

            // Unquantize endpoints and interpolate
            int r1 = Unquantize(aEndPts[uRegion].A.r, info.RGBAPrec[0][0].r, bSigned);
            int g1 = Unquantize(aEndPts[uRegion].A.g, info.RGBAPrec[0][0].g, bSigned);
            int b1 = Unquantize(aEndPts[uRegion].A.b, info.RGBAPrec[0][0].b, bSigned);
            int r2 = Unquantize(aEndPts[uRegion].B.r, info.RGBAPrec[0][0].r, bSigned);
            int g2 = Unquantize(aEndPts[uRegion].B.g, info.RGBAPrec[0][0].g, bSigned);
            int b2 = Unquantize(aEndPts[uRegion].B.b, info.RGBAPrec[0][0].b, bSigned);
            const int* aWeights = info.uPartitions != 0 ? DAT_142e3c3f0 : DAT_142e3c410;
            INTColor fc;
            fc.r = FinishUnquantize((r1 * (BC67_WEIGHT_MAX - aWeights[uIndex]) + r2 * aWeights[uIndex] + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT, bSigned);
            fc.g = FinishUnquantize((g1 * (BC67_WEIGHT_MAX - aWeights[uIndex]) + g2 * aWeights[uIndex] + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT, bSigned);
            fc.b = FinishUnquantize((b1 * (BC67_WEIGHT_MAX - aWeights[uIndex]) + b2 * aWeights[uIndex] + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT, bSigned);

            HALF rgb[3];
            fc.ToF16(rgb, bSigned);

            pOut[i].r = PackedVector::XMConvertHalfToFloat( rgb[0] );
            pOut[i].g = PackedVector::XMConvertHalfToFloat( rgb[1] );
            pOut[i].b = PackedVector::XMConvertHalfToFloat( rgb[2] );
            pOut[i].a = 1.0f;
        }
    }
    else
    {
        FillWithErrorColors( pOut );
    }
}

}
}   // namespace f4m_141d5b5a0

// @f4 0x141d5bd70
namespace f4m_141d5bd70 {
namespace DirectX {

class HDRColorA {
public:
    float r, g, b, a;
};

class INTColor {
public:
    int r, g, b;
    void Set(const HDRColorA& c, bool bSigned);
};

struct BC6HModeInfo {
    uint8_t uMode;
    uint8_t uPartitions;
    bool bTransformed;
    uint8_t uIndexPrec;
    uint8_t aRGBA[16];
};

extern "C" {
    extern const BC6HModeInfo DAT_143851c90[14];
}

// src: PC_PDB_2019 0x141d5bd70
class D3DX_BC6H {
public:
    struct EncodeParams {
        float fBestErr;
        const bool bSigned;
        uint8_t uMode;
        uint8_t uShape;
        const HDRColorA* const aHDRColors;
        float aWork[384];
        INTColor aUnqColors[16];

        EncodeParams(const HDRColorA* aOriginal, bool bSignedFormat)
            : fBestErr(FLT_MAX), bSigned(bSignedFormat), uShape(0), aHDRColors(aOriginal) {
            for (size_t i = 0; i < 16; ++i) {
                aUnqColors[i].Set(aOriginal[i], bSigned);
            }
        }
    };

    void Encode(bool bSigned, const HDRColorA* const pIn);

private:
    float RoughMSE(EncodeParams* pEP) const;
    void Refine(EncodeParams* pEP);
};

// src: PC_PDB_2019 0x141d5bd70
void D3DX_BC6H::Encode(bool bSigned, const HDRColorA* const pIn) {
    EncodeParams EP(pIn, bSigned);

    for (EP.uMode = 0; EP.uMode < 14 && EP.fBestErr > 0.0f; ++EP.uMode) {
        const uint8_t uShapes = DAT_143851c90[EP.uMode].uPartitions ? 32 : 1;

        size_t uBest = std::max<size_t>(1, static_cast<size_t>(uShapes) >> 2);
        uint8_t auShape[32];
        float afRoughMSE[32];

        for (EP.uShape = 0; EP.uShape < uShapes; ++EP.uShape) {
            size_t uShape = EP.uShape;
            afRoughMSE[uShape] = RoughMSE(&EP);
            auShape[uShape] = static_cast<uint8_t>(uShape);
        }

        for (size_t i = 0; i < uBest; ++i) {
            for (size_t j = i + 1; j < uShapes; ++j) {
                if (afRoughMSE[i] > afRoughMSE[j]) {
                    std::swap(afRoughMSE[i], afRoughMSE[j]);
                    std::swap(auShape[i], auShape[j]);
                }
            }
        }

        for (size_t i = 0; i < uBest && EP.fBestErr > 0.0f; ++i) {
            EP.uShape = auShape[i];
            Refine(&EP);
        }
    }
}

} // namespace DirectX
}   // namespace f4m_141d5bd70
