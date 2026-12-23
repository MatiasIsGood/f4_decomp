// src/f4staging/f4blk_141d50000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>
#include <algorithm>

// @f4 0x141d5d0c0
namespace f4m_141d5d0c0 {
// src: PC_PDB_2019 0x141d5d0c0

namespace DirectX {

typedef unsigned int UINT;

struct INTColor {
    int r;
    int g;
    int b;
};

struct INTEndPntPair {
    INTColor A;
    INTColor B;
};

struct D3DX_BC6H {
    struct EncodeParams {
        float fBestErr;
        bool bSigned;
        unsigned char uMode;
        unsigned char uShape;
    };

    static void SwapIndices(EncodeParams const* pEP, INTEndPntPair* const aEndPts,
                            unsigned __int64* const aIndices);
};

struct ModeInfo {
    unsigned char uMode;
    unsigned char uPartitions;
    unsigned char uPartitionBits;
    unsigned char uIndexPrec;
    unsigned char uReserved[16];
};

}

extern unsigned char DAT_140000000[];

void DirectX::D3DX_BC6H::SwapIndices(EncodeParams const* pEP,
                                      INTEndPntPair* const aEndPts,
                                      unsigned __int64* const aIndices)
{
    unsigned char const* imageBase = DAT_140000000;
    size_t partitions = reinterpret_cast<DirectX::ModeInfo const*>(imageBase + 0x3851c90)[pEP->uMode].uPartitions;
    __int64 numIndices = (int)(1u << reinterpret_cast<DirectX::ModeInfo const*>(imageBase + 0x3851c90)[pEP->uMode].uIndexPrec);
    unsigned __int64 highIndexBit = (unsigned __int64)numIndices >> 1;

    for (size_t p = 0; p <= partitions; ++p) {
        size_t i = reinterpret_cast<unsigned char const (*)[64][3]>(imageBase + 0x2e3c1a0)[partitions][pEP->uShape][p];
        if (aIndices[i] & highIndexBit) {
            INTColor* pb = &aEndPts[p].B; std::swap(pb[-1], *pb);
            for (size_t j = 0; j < 16; ++j) {
                if (reinterpret_cast<unsigned char const (*)[64][16]>(imageBase + 0x2e3b5a0)[partitions][pEP->uShape][j] == p)
                    aIndices[j] = numIndices - 1 - aIndices[j];
            }
        }
    }
}
}   // namespace f4m_141d5d0c0

// @f4 0x141d5d400
namespace f4m_141d5d400 {
// src: DirectXTex BC6HBC7.cpp, D3DX_BC6H::QuantizeEndPts.
struct BC6HColor {
    int red;
    int green;
    int blue;
};

struct BC6HEndpoints {
    BC6HColor first;
    BC6HColor second;
};

struct BC6HEncoder;
struct BC6HParams {
    float bestError;
    bool signedFormat;
    uint8_t mode;
    uint8_t shape;
    const void* pixels;
    BC6HEndpoints unquantized[32][2];
};

struct BC6HMode {
    uint8_t encodedMode;
    uint8_t partitions;
    bool transformed;
    uint8_t indexPrecision;
    uint8_t channelPrecision[2][2][4];
};

extern const BC6HMode DAT_143851c90[];

static inline int Quantize(int value, int precision, bool signedFormat)
{
    const int scale = 0x7c00;
    int result;
    int negative = 0;
    if (signedFormat) {
        if (value < 0) {
            negative = 1;
            value = -value;
        }
        result = precision >= 16 ? value : (value << (precision - 1)) / scale;
        if (negative)
            result = -result;
    } else {
        result = precision >= 15 ? value : (value << precision) / scale;
    }
    return result;
}

void FUN_141d5d400(const BC6HEncoder*, const BC6HParams* params, BC6HEndpoints* output) throw()
{
    const BC6HEndpoints* endpoints = params->unquantized[params->shape];
    const uint8_t* precision = DAT_143851c90[params->mode].channelPrecision[0][0];
    const uint8_t partitions = DAT_143851c90[params->mode].partitions;
    for (size_t i = 0; i <= partitions; ++i) {
        output[i].first.red = Quantize(endpoints[i].first.red, precision[0], params->signedFormat);
        output[i].first.green = Quantize(endpoints[i].first.green, precision[1], params->signedFormat);
        output[i].first.blue = Quantize(endpoints[i].first.blue, precision[2], params->signedFormat);
        output[i].second.red = Quantize(endpoints[i].second.red, precision[0], params->signedFormat);
        output[i].second.green = Quantize(endpoints[i].second.green, precision[1], params->signedFormat);
        output[i].second.blue = Quantize(endpoints[i].second.blue, precision[2], params->signedFormat);
    }
}
}   // namespace f4m_141d5d400

// @f4 0x141d5d6d0
namespace f4m_141d5d6d0 {
// src: PC_PDB_2019 0x141d5d6d0
// src: DirectXTex (MIT, Microsoft) BC6HBC7.cpp, 2012 release: D3DX_BC6H::EmitBlock

namespace DirectX {

class LDRColorA {
public:
  uint8_t r, g, b, a;
};

class INTColor {
public:
  int r, g, b;
};

struct INTEndPntPair {
  INTColor A;
  INTColor B;
};

template <size_t SizeInBytes>
class CBits {
public:
  void SetBit(size_t& uStartBit, uint8_t uValue) {
    size_t uIndex = uStartBit >> 3;
    size_t uBase = uStartBit - (uIndex << 3);
    m_uBits[uIndex] &= ~(1 << uBase);
    m_uBits[uIndex] |= uValue << uBase;
    uStartBit++;
  }
  void SetBits(size_t& uStartBit, size_t uNumBits, uint8_t uValue);

private:
  uint8_t m_uBits[SizeInBytes];
};

class D3DX_BC6H : private CBits<16> {
public:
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

  struct EncodeParams {
    float fBestErr;
    bool bSigned;
    uint8_t uMode;
    uint8_t uShape;
  };

private:
  void EmitBlock(const EncodeParams* pEP, const INTEndPntPair aEndPts[], const size_t aIndices[]);
};

extern const D3DX_BC6H::ModeDescriptor DAT_142e3c450[][82];
extern D3DX_BC6H::ModeInfo DAT_143851c90[];
extern const uint8_t DAT_142e3c1a0[3][64][3];

inline bool IsFixUpOffset(size_t uPartitions, size_t uShape, size_t uOffset) {
  for (size_t p = 0; p <= uPartitions; p++)
    if (uOffset == DAT_142e3c1a0[uPartitions][uShape][p])
      return true;
  return false;
}

void D3DX_BC6H::EmitBlock(const EncodeParams* pEP, const INTEndPntPair aEndPts[], const size_t aIndices[]) {
  const uint8_t uRealMode = DAT_143851c90[pEP->uMode].uMode;
  const uint8_t uPartitions = DAT_143851c90[pEP->uMode].uPartitions;
  const uint8_t uIndexPrec = DAT_143851c90[pEP->uMode].uIndexPrec;
  const size_t uHeaderBits = uPartitions > 0 ? 82 : 65;
  const ModeDescriptor* desc = DAT_142e3c450[pEP->uMode];
  size_t uStartBit = 0;

  while (uStartBit < uHeaderBits) {
    switch (desc[uStartBit].m_eField) {
    case M: SetBit(uStartBit, uint8_t(uRealMode >> desc[uStartBit].m_uBit) & 0x01); break;
    case D: SetBit(uStartBit, uint8_t(pEP->uShape >> desc[uStartBit].m_uBit) & 0x01); break;
    case RW: SetBit(uStartBit, uint8_t(aEndPts[0].A.r >> desc[uStartBit].m_uBit) & 0x01); break;
    case RX: SetBit(uStartBit, uint8_t(aEndPts[0].B.r >> desc[uStartBit].m_uBit) & 0x01); break;
    case RY: SetBit(uStartBit, uint8_t(aEndPts[1].A.r >> desc[uStartBit].m_uBit) & 0x01); break;
    case RZ: SetBit(uStartBit, uint8_t(aEndPts[1].B.r >> desc[uStartBit].m_uBit) & 0x01); break;
    case GW: SetBit(uStartBit, uint8_t(aEndPts[0].A.g >> desc[uStartBit].m_uBit) & 0x01); break;
    case GX: SetBit(uStartBit, uint8_t(aEndPts[0].B.g >> desc[uStartBit].m_uBit) & 0x01); break;
    case GY: SetBit(uStartBit, uint8_t(aEndPts[1].A.g >> desc[uStartBit].m_uBit) & 0x01); break;
    case GZ: SetBit(uStartBit, uint8_t(aEndPts[1].B.g >> desc[uStartBit].m_uBit) & 0x01); break;
    case BW: SetBit(uStartBit, uint8_t(aEndPts[0].A.b >> desc[uStartBit].m_uBit) & 0x01); break;
    case BX: SetBit(uStartBit, uint8_t(aEndPts[0].B.b >> desc[uStartBit].m_uBit) & 0x01); break;
    case BY: SetBit(uStartBit, uint8_t(aEndPts[1].A.b >> desc[uStartBit].m_uBit) & 0x01); break;
    case BZ: SetBit(uStartBit, uint8_t(aEndPts[1].B.b >> desc[uStartBit].m_uBit) & 0x01); break;
    }
  }

  for (size_t i = 0; i < 16; ++i) {
    if (IsFixUpOffset(DAT_143851c90[pEP->uMode].uPartitions, pEP->uShape, i))
      SetBits(uStartBit, uIndexPrec - 1, static_cast<uint8_t>(aIndices[i]));
    else
      SetBits(uStartBit, uIndexPrec, static_cast<uint8_t>(aIndices[i]));
  }
}

}
}   // namespace f4m_141d5d6d0

// @f4 0x141d5dff0
namespace f4m_141d5dff0 {
// src: DirectXTex BC6HBC7.cpp, D3DX_BC6H::RoughMSE.
struct BC6HHdrColor {
    float red, green, blue, alpha;
};
struct BC6HIntegerColor {
    int channels[3];

    void Clamp(int minimum, int maximum) {
        channels[0] = (std::min)(maximum, (std::max)(minimum, channels[0]));
        channels[1] = (std::min)(maximum, (std::max)(minimum, channels[1]));
        channels[2] = (std::min)(maximum, (std::max)(minimum, channels[2]));
    }
};
struct BC6HEndpointPair {
    BC6HIntegerColor a;
    BC6HIntegerColor b;
};
struct BC6HEncodeParams {
    float bestError;
    bool isSigned;
    uint8_t mode;
    uint8_t shape;
    const BC6HHdrColor* hdrPixels;
    BC6HEndpointPair unquantizedEndpoints[32][2];
    BC6HIntegerColor pixels[16];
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
extern const uint8_t DAT_142e3b5a0[3][64][16];
extern void FUN_141d62d70(const BC6HHdrColor*, BC6HHdrColor*, BC6HHdrColor*,
                         uint32_t, size_t, const size_t*) throw();
extern void FUN_141d66270(BC6HIntegerColor*, const BC6HHdrColor&, bool) throw();
extern float FUN_141d5de10(const BC6HEncoder*, const BC6HEncodeParams*, size_t,
                         size_t, const size_t*) throw();

float FUN_141d5dff0(const BC6HEncoder* encoder, BC6HEncodeParams* parameters) throw()
{
    BC6HEndpointPair* endpoints = parameters->unquantizedEndpoints[parameters->shape];
    const uint8_t partitions = DAT_143851c90[parameters->mode].partitions;
    size_t pixelIndices[16];
    float error = 0.0f;

    for (size_t partition = 0; partition <= partitions; ++partition) {
        size_t count = 0;
        for (size_t i = 0; i < 16; ++i) {
            if (DAT_142e3b5a0[partitions][parameters->shape][i] == partition)
                pixelIndices[count++] = i;
        }

        if (count == 1) {
            const BC6HIntegerColor& pixel = parameters->pixels[pixelIndices[0]];
            endpoints[partition].a = pixel;
            endpoints[partition].b = pixel;
            continue;
        }
        if (count == 2) {
            endpoints[partition].a = parameters->pixels[pixelIndices[0]];
            endpoints[partition].b = parameters->pixels[pixelIndices[1]];
            continue;
        }
        BC6HHdrColor a, b;
        FUN_141d62d70(parameters->hdrPixels, &a, &b, 4, count, pixelIndices);
        FUN_141d66270(&endpoints[partition].a, a, parameters->isSigned);
        FUN_141d66270(&endpoints[partition].b, b, parameters->isSigned);
        const int maxColor = 31743;
        if (parameters->isSigned) {
            endpoints[partition].a.Clamp(-maxColor, maxColor);
            endpoints[partition].b.Clamp(-maxColor, maxColor);
        } else {
            endpoints[partition].a.Clamp(0, maxColor);
            endpoints[partition].b.Clamp(0, maxColor);
        }

        error += FUN_141d5de10(encoder, parameters, partition, count, pixelIndices);
    }
    return error;
}
}   // namespace f4m_141d5dff0
