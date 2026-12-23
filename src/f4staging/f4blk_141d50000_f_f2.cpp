// src/f4staging/f4blk_141d50000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>
#include <float.h>

// @f4 0x141d5f110
namespace f4m_141d5f110 {
// src: PC_PDB_2019 0x141d5f110

namespace DirectX {

class HDRColorA {
public:
    float r, g, b, a;
};

class LDRColorA {
public:
    uint8_t r, g, b, a;

    LDRColorA() {}
    LDRColorA(uint8_t _r, uint8_t _g, uint8_t _b, uint8_t _a) : r(_r), g(_g), b(_b), a(_a) {}

    static uint8_t FloatToByte(float f) {
        return static_cast<uint8_t>(std::max<float>(0.0f, std::min<float>(255.0f, f * 255.0f + 0.5f)));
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

// src: PC_PDB_2019 0x141d5f110
class D3DX_BC7 {
public:
    uint8_t m_aData[16];

    struct EncodeParams {
        uint8_t uMode;
        LDREndPntPair aEndPts[64][3];
        LDRColorA aLDRPixels[16];
        const HDRColorA* const aHDRPixels;

        explicit EncodeParams(const HDRColorA* aOriginal) : aHDRPixels(aOriginal) {}
    };

    void Encode(const HDRColorA* const pIn);

private:
    static float RoughMSE(EncodeParams* pEP, size_t uShape, size_t uIndexMode);
    float Refine(const EncodeParams* pEP, size_t uShape, size_t uRotation, size_t uIndexMode);
};

// src: PC_PDB_2019 0x141d5f110
void D3DX_BC7::Encode(const HDRColorA* const pIn) {
    D3DX_BC7 Best = *this;
    float fBestErr = FLT_MAX;

    EncodeParams EP(pIn);
    for (size_t i = 0; i < 16; ++i) {
        EP.aLDRPixels[i].r = static_cast<uint8_t>(std::max<float>(0.0f, std::min<float>(255.0f, pIn[i].r * 255.0f + 0.01f)));
        EP.aLDRPixels[i].g = static_cast<uint8_t>(std::max<float>(0.0f, std::min<float>(255.0f, pIn[i].g * 255.0f + 0.01f)));
        EP.aLDRPixels[i].b = static_cast<uint8_t>(std::max<float>(0.0f, std::min<float>(255.0f, pIn[i].b * 255.0f + 0.01f)));
        EP.aLDRPixels[i].a = static_cast<uint8_t>(std::max<float>(0.0f, std::min<float>(255.0f, pIn[i].a * 255.0f + 0.01f)));
    }

    for (EP.uMode = 0; EP.uMode < 8 && fBestErr > 0.0f; ++EP.uMode) {
        size_t uShapes = static_cast<size_t>(1 << DAT_143851db0[EP.uMode].uPartitionBits);
        size_t uRotations = static_cast<size_t>(1 << DAT_143851db0[EP.uMode].uRotationBits);
        size_t uIndexModes = static_cast<size_t>(1 << DAT_143851db0[EP.uMode].uIndexModeBits);
        size_t uBest = std::max<size_t>(1, uShapes >> 2);

        for (size_t uRot = 0; uRot < uRotations && fBestErr > 0.0f; ++uRot) {
            switch (uRot) {
            case 1:
                for (size_t i = 0; i < 16; ++i) std::swap(EP.aLDRPixels[i].r, EP.aLDRPixels[i].a);
                break;
            case 2:
                for (size_t i = 0; i < 16; ++i) std::swap(EP.aLDRPixels[i].g, EP.aLDRPixels[i].a);
                break;
            case 3:
                for (size_t i = 0; i < 16; ++i) std::swap(EP.aLDRPixels[i].b, EP.aLDRPixels[i].a);
                break;
            }

            for (size_t uIndexMode = 0; uIndexMode < uIndexModes && fBestErr > 0.0f; ++uIndexMode) {
                float afRoughMSE[64];
                size_t auShape[64];
                for (size_t uShape = 0; uShape < uShapes; ++uShape) {
                    afRoughMSE[uShape] = RoughMSE(&EP, uShape, uIndexMode);
                    auShape[uShape] = uShape;
                }

                for (size_t i = 0; i < uBest; ++i) {
                    for (size_t j = i + 1; j < uShapes; ++j) {
                        if (afRoughMSE[i] > afRoughMSE[j]) {
                            std::swap(afRoughMSE[i], afRoughMSE[j]);
                            std::swap(auShape[i], auShape[j]);
                        }
                    }
                }

                for (size_t i = 0; i < uBest && fBestErr > 0.0f; ++i) {
                    float fErr = Refine(&EP, auShape[i], uRot, uIndexMode);
                    if (fErr < fBestErr) {
                        fBestErr = fErr;
                        Best = *this;
                    }
                }
            }

            switch (uRot) {
            case 1:
                for (size_t i = 0; i < 16; ++i) std::swap(EP.aLDRPixels[i].r, EP.aLDRPixels[i].a);
                break;
            case 2:
                for (size_t i = 0; i < 16; ++i) std::swap(EP.aLDRPixels[i].g, EP.aLDRPixels[i].a);
                break;
            case 3:
                for (size_t i = 0; i < 16; ++i) std::swap(EP.aLDRPixels[i].b, EP.aLDRPixels[i].a);
                break;
            }
        }
    }

    *this = Best;
}

} // namespace DirectX
}   // namespace f4m_141d5f110
