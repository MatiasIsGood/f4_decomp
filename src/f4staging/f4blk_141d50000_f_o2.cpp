// src/f4staging/f4blk_141d50000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141d5fa70
namespace f4m_141d5fa70 {
namespace DirectX {

extern "C" {
    extern const int DAT_142e3c3e0[4];
    extern const int DAT_142e3c3f0[8];
    extern const int DAT_142e3c410[16];
}

class LDRColorA {
public:
    uint8_t r, g, b, a;

    LDRColorA() {}

    static __forceinline void InterpolateRGB(const LDRColorA& c0, const LDRColorA& c1, size_t wc, size_t wcprec, LDRColorA& out) {
        const int* aWeights = 0;
        switch (wcprec) {
        case 2: aWeights = DAT_142e3c3e0; break;
        case 3: aWeights = DAT_142e3c3f0; break;
        case 4: aWeights = DAT_142e3c410; break;
        default:
            out.r = out.g = out.b = 0;
            return;
        }
        out.r = static_cast<uint8_t>((static_cast<uint32_t>(c0.r) * static_cast<uint32_t>(64 - aWeights[wc]) + static_cast<uint32_t>(c1.r) * static_cast<uint32_t>(aWeights[wc]) + 32) >> 6);
        out.g = static_cast<uint8_t>((static_cast<uint32_t>(c0.g) * static_cast<uint32_t>(64 - aWeights[wc]) + static_cast<uint32_t>(c1.g) * static_cast<uint32_t>(aWeights[wc]) + 32) >> 6);
        out.b = static_cast<uint8_t>((static_cast<uint32_t>(c0.b) * static_cast<uint32_t>(64 - aWeights[wc]) + static_cast<uint32_t>(c1.b) * static_cast<uint32_t>(aWeights[wc]) + 32) >> 6);
    }

    static __forceinline void InterpolateA(const LDRColorA& c0, const LDRColorA& c1, size_t wa, size_t waprec, LDRColorA& out) {
        const int* aWeights = 0;
        switch (waprec) {
        case 2: aWeights = DAT_142e3c3e0; break;
        case 3: aWeights = DAT_142e3c3f0; break;
        case 4: aWeights = DAT_142e3c410; break;
        default:
            out.a = 0;
            return;
        }
        out.a = static_cast<uint8_t>((static_cast<uint32_t>(c0.a) * static_cast<uint32_t>(64 - aWeights[wa]) + static_cast<uint32_t>(c1.a) * static_cast<uint32_t>(aWeights[wa]) + 32) >> 6);
    }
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
}

// src: PC_PDB_2019 0x141d5fa70
class D3DX_BC7 {
public:
    struct EncodeParams {
        uint8_t uMode;
    };

private:
    static LDRColorA Unquantize(const LDRColorA& c, const LDRColorA& RGBAPrec);
    void GeneratePaletteQuantized(const EncodeParams* pEP, size_t uIndexMode, const LDREndPntPair& endPts, LDRColorA aPalette[]) const;
};

// src: PC_PDB_2019 0x141d5fa70
void D3DX_BC7::GeneratePaletteQuantized(const EncodeParams* pEP, size_t uIndexMode, const LDREndPntPair& endPts, LDRColorA aPalette[]) const {
    const size_t uMode = pEP->uMode;
    size_t uIndexPrec = uIndexMode ? DAT_143851db0[uMode].uIndexPrec2 : DAT_143851db0[uMode].uIndexPrec;
    size_t uIndexPrec2 = uIndexMode ? DAT_143851db0[uMode].uIndexPrec : DAT_143851db0[uMode].uIndexPrec2;
    size_t uNumIndices = static_cast<size_t>(1 << uIndexPrec);
    size_t uNumIndices2 = static_cast<size_t>(1 << uIndexPrec2);

    LDRColorA a = Unquantize(endPts.A, DAT_143851db0[uMode].RGBAPrecWithP);
    LDRColorA b = Unquantize(endPts.B, DAT_143851db0[uMode].RGBAPrecWithP);

    if (uIndexPrec2 == 0) {
        for (size_t i = 0; i < uNumIndices; ++i) {
            LDRColorA::InterpolateRGB(a, b, i, uIndexPrec, aPalette[i]);
            LDRColorA::InterpolateA(a, b, i, uIndexPrec, aPalette[i]);
        }
    } else {
        for (size_t i = 0; i < uNumIndices; ++i) {
            LDRColorA::InterpolateRGB(a, b, i, uIndexPrec, aPalette[i]);
        }
        for (size_t i = 0; i < uNumIndices2; ++i) {
            LDRColorA::InterpolateA(a, b, i, uIndexPrec2, aPalette[i]);
        }
    }
}

} // namespace DirectX
}   // namespace f4m_141d5fa70

// @f4 0x141d5fe30
namespace f4m_141d5fe30 {
// src: DirectXTex BC6HBC7.cpp, D3DX_BC7::PerturbOne.
struct BC7Color {
    uint8_t r, g, b, a;

    const uint8_t& operator[](size_t channel) const {
        switch (channel) {
        case 0: return r;
        case 1: return g;
        case 2: return b;
        case 3: return a;
        default: return r;
        }
    }

    uint8_t& operator[](size_t channel) {
        switch (channel) {
        case 0: return r;
        case 1: return g;
        case 2: return b;
        case 3: return a;
        default: return r;
        }
    }
};
struct BC7EndpointPair {
    BC7Color a, b;
};
struct BC7EncodeParams {
    uint8_t mode;
};
struct BC7ModePrecision {
    BC7Color withParity;
    uint8_t otherModeFields[11];
};
struct BC7Encoder;

extern const BC7ModePrecision DAT_143851dbb[];
float FUN_141d61e60(const BC7Encoder*, const BC7EncodeParams*, const BC7Color*,
                    size_t, size_t, const BC7EndpointPair&, float) throw();

float FUN_141d5fe30(const BC7Encoder* encoder, const BC7EncodeParams* parameters,
                    const BC7Color* pixels, size_t pixelCount, size_t indexMode, size_t channel,
                    const BC7EndpointPair& original, BC7EndpointPair& result,
                    float originalError, uint8_t endpoint) throw()
{
    const int precision = DAT_143851dbb[parameters->mode].withParity[channel];
    result = original;
    BC7EndpointPair trial(result);
    float minimumError = originalError;
    uint8_t* const resultChannel = endpoint ? &result.b[channel] : &result.a[channel];
    uint8_t* const trialChannel = endpoint ? &trial.b[channel] : &trial.a[channel];

    for (int step = 1 << (precision - 1); step; step >>= 1) {
        bool improved = false;
        int bestStep = 0;
        for (int sign = -1; sign <= 1; sign += 2) {
            const int updated = int(*resultChannel) + sign * step;
            if (updated < 0 || updated >= (1 << precision))
                continue;
            *trialChannel = static_cast<uint8_t>(updated);
            const float error = FUN_141d61e60(encoder, parameters, pixels, pixelCount,
                                               indexMode, trial, minimumError);
            if (!(error >= minimumError)) {
                improved = true;
                minimumError = error;
                bestStep = sign * step;
            }
        }
        if (improved)
            *resultChannel = static_cast<uint8_t>(int(*resultChannel) + bestStep);
    }
    return minimumError;
}
}   // namespace f4m_141d5fe30
