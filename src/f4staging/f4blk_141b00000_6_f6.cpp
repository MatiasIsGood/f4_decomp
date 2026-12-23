// src/f4staging/f4blk_141b00000_6_f6.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141b069f0
namespace f4m_141b069f0 {
// src: PC_PDB_2019 and the Microsoft XAPO SDK mixer parameter layout.
// The matrix is stored in destination-channel order, six source gains per output.
namespace OAPIPELINE {
// src: PC_PDB_2019 OAPIPELINE::EAudioFormat (values unknown; only the field size is used)
enum EAudioFormat { };
// src: PC_PDB_2019 OAPIPELINE::SMatrixMixParameters layout: size 68, uSrcSampleCount at offset 36 (4-byte packing)
#pragma pack(push, 4)
// src: PC_PDB_2019 OAPIPELINE::SMatrixMixParameters
struct SMatrixMixParameters {
    const void* pvSrc;
    float* pfl32Dst;
    const float* pfl32MatrixCoefficients;
    const float* pfl32RampCoefficients;
    EAudioFormat nSrcFormatType;
    unsigned __int64 uSrcSampleCount;
    unsigned __int64 uSrcChannelCount;
    unsigned __int64 uDstChannelCount;
    int fMixWithDestination;
    int fScalarMatrix;
};
#pragma pack(pop)


// src: PC_PDB_2019 0x141b069f0
void MatrixMixFromInt165Point1ToStereoSafe(const SMatrixMixParameters* __restrict parameters)
{
    const short* src = static_cast<const short*>(parameters->pvSrc);
    float* dst = parameters->pfl32Dst;
    const float* matrix = parameters->pfl32MatrixCoefficients;
    const unsigned __int64 samples = parameters->uSrcSampleCount;
    const __int64 mix = parameters->fMixWithDestination;
    const float scale = 1.0f / 32768.0f;
    float w0 = matrix[0] * scale;
    float w1 = matrix[1] * scale;
    float w2 = matrix[2] * scale;
    float w3 = matrix[3] * scale;
    float w4 = matrix[4] * scale;
    float w5 = matrix[5] * scale;
    float w6 = matrix[6] * scale;
    float w7 = matrix[7] * scale;
    float w8 = matrix[8] * scale;
    float w9 = matrix[9] * scale;
    float w10 = matrix[10] * scale;
    float w11 = matrix[11] * scale;
    if (!parameters->pfl32RampCoefficients) {
        for (unsigned __int64 i = 0; i < samples; i += 6) {
            float frontLeft = static_cast<float>(*src++);
            float frontRight = static_cast<float>(*src++);
            float center = static_cast<float>(*src++);
            float lowFrequency = static_cast<float>(*src++);
            float sideLeft = static_cast<float>(*src++);
            float sideRight = static_cast<float>(*src++);
            if (mix) {
                *dst++ += sideRight * w5 + sideLeft * w4 + lowFrequency * w3 + center * w2 + frontRight * w1 + frontLeft * w0;
                *dst++ += sideRight * w11 + sideLeft * w10 + lowFrequency * w9 + center * w8 + frontRight * w7 + frontLeft * w6;
            } else {
                *dst++ = sideRight * w5 + sideLeft * w4 + lowFrequency * w3 + center * w2 + frontRight * w1 + frontLeft * w0;
                *dst++ = sideRight * w11 + sideLeft * w10 + lowFrequency * w9 + center * w8 + frontRight * w7 + frontLeft * w6;
            }
        }
    } else {
        const float* ramp = parameters->pfl32RampCoefficients;
        float step0 = ramp[0] * scale;
        float step1 = ramp[1] * scale;
        float step2 = ramp[2] * scale;
        float step3 = ramp[3] * scale;
        float step4 = ramp[4] * scale;
        float step5 = ramp[5] * scale;
        float step6 = ramp[6] * scale;
        float step7 = ramp[7] * scale;
        float step8 = ramp[8] * scale;
        float step9 = ramp[9] * scale;
        float step10 = ramp[10] * scale;
        float step11 = ramp[11] * scale;
        for (unsigned __int64 i = 0; i < samples; i += 6) {
            float frontLeft = static_cast<float>(*src++);
            float frontRight = static_cast<float>(*src++);
            float center = static_cast<float>(*src++);
            float lowFrequency = static_cast<float>(*src++);
            float sideLeft = static_cast<float>(*src++);
            float sideRight = static_cast<float>(*src++);
            if (mix) {
                *dst++ += sideRight * w5 + sideLeft * w4 + lowFrequency * w3 + center * w2 + frontRight * w1 + frontLeft * w0;
                *dst++ += sideRight * w11 + sideLeft * w10 + lowFrequency * w9 + center * w8 + frontRight * w7 + frontLeft * w6;
            } else {
                *dst++ = sideRight * w5 + sideLeft * w4 + lowFrequency * w3 + center * w2 + frontRight * w1 + frontLeft * w0;
                *dst++ = sideRight * w11 + sideLeft * w10 + lowFrequency * w9 + center * w8 + frontRight * w7 + frontLeft * w6;
            }
            w0 += step0;
            w1 += step1;
            w2 += step2;
            w3 += step3;
            w4 += step4;
            w5 += step5;
            w6 += step6;
            w7 += step7;
            w8 += step8;
            w9 += step9;
            w10 += step10;
            w11 += step11;
        }
    }
}
}
}   // namespace f4m_141b069f0

// @f4 0x141b06ec0
namespace f4m_141b06ec0 {
// src: PC_PDB_2019 0x141b06ec0
namespace OAPIPELINE {
// src: PC_PDB_2019 OAPIPELINE::EAudioFormat (values unknown; only the field size is used)
enum EAudioFormat { };
// src: PC_PDB_2019 OAPIPELINE::SMatrixMixParameters layout: size 68, uSrcSampleCount at offset 36 (4-byte packing)
#pragma pack(push, 4)
// src: PC_PDB_2019 OAPIPELINE::SMatrixMixParameters
struct SMatrixMixParameters {
    const void* pvSrc;
    float* pfl32Dst;
    const float* pfl32MatrixCoefficients;
    const float* pfl32RampCoefficients;
    EAudioFormat nSrcFormatType;
    unsigned __int64 uSrcSampleCount;
    unsigned __int64 uSrcChannelCount;
    unsigned __int64 uDstChannelCount;
    int fMixWithDestination;
    int fScalarMatrix;
};
#pragma pack(pop)

void MatrixMixFromInt16StereoTo5Point1Safe(const SMatrixMixParameters* __restrict pMatrixMixParameters)
{
    const short* pSrc = (const short*)pMatrixMixParameters->pvSrc; // src: reasoned (int16 stereo source samples, from the function name)
    float* pDst = pMatrixMixParameters->pfl32Dst; // src: reasoned (destination frames, from pfl32Dst)
    const float* m = pMatrixMixParameters->pfl32MatrixCoefficients; // src: reasoned (matrix coefficients; m0..m11 are the scaled copies)
    unsigned __int64 n = pMatrixMixParameters->uSrcSampleCount; // src: reasoned (sample count)
    __int64 mix = pMatrixMixParameters->fMixWithDestination; // src: reasoned (mix flag; the game widens it to 64 bits, movsxd)
    const float s = 1.0f / 32768.0f; // src: reasoned (int16 to float scale, DAT_142e0a4e8)
    float m0 = m[0] * s, m1 = m[1] * s, m2 = m[2] * s, m3 = m[3] * s, m4 = m[4] * s, m5 = m[5] * s;
    float m6 = m[6] * s, m7 = m[7] * s, m8 = m[8] * s, m9 = m[9] * s, m10 = m[10] * s, m11 = m[11] * s;
    if (pMatrixMixParameters->pfl32RampCoefficients == 0) {
        for (unsigned __int64 i = 0; i < n; i += 2) { // src: reasoned (i counts samples, two per stereo frame)
            float L = (float)pSrc[0]; // src: reasoned (left and right samples)
            float R = (float)pSrc[1];
            pSrc += 2;
            if (mix) {
                *pDst++ += L * m0 + R * m1;
                *pDst++ += L * m2 + R * m3;
                *pDst++ += L * m4 + R * m5;
                *pDst++ += L * m6 + R * m7;
                *pDst++ += L * m8 + R * m9;
                *pDst++ += L * m10 + R * m11;
            } else {
                *pDst++ = L * m0 + R * m1;
                *pDst++ = L * m2 + R * m3;
                *pDst++ = L * m4 + R * m5;
                *pDst++ = L * m6 + R * m7;
                *pDst++ = L * m8 + R * m9;
                *pDst++ = L * m10 + R * m11;
            }
        }
    } else {
        const float* r = pMatrixMixParameters->pfl32RampCoefficients; // src: reasoned (ramp steps; d0..d11 are the scaled copies)
        float d0 = r[0] * s, d1 = r[1] * s, d2 = r[2] * s, d3 = r[3] * s, d4 = r[4] * s, d5 = r[5] * s;
        float d6 = r[6] * s, d7 = r[7] * s, d8 = r[8] * s, d9 = r[9] * s, d10 = r[10] * s, d11 = r[11] * s;
        for (unsigned __int64 i = 0; i < n; i += 2) {
            float L = (float)pSrc[0];
            float R = (float)pSrc[1];
            pSrc += 2;
            if (mix) {
                *pDst++ += L * m0 + R * m1;
                *pDst++ += L * m2 + R * m3;
                *pDst++ += L * m4 + R * m5;
                *pDst++ += L * m6 + R * m7;
                *pDst++ += L * m8 + R * m9;
                *pDst++ += L * m10 + R * m11;
            } else {
                *pDst++ = L * m0 + R * m1;
                *pDst++ = L * m2 + R * m3;
                *pDst++ = L * m4 + R * m5;
                *pDst++ = L * m6 + R * m7;
                *pDst++ = L * m8 + R * m9;
                *pDst++ = L * m10 + R * m11;
            }
            m0 += d0; m1 += d1; m2 += d2; m3 += d3; m4 += d4; m5 += d5;
            m6 += d6; m7 += d7; m8 += d8; m9 += d9; m10 += d10; m11 += d11;
        }
    }
}
}
}   // namespace f4m_141b06ec0
