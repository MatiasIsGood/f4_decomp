// src/f4staging/f4blk_141b00000_8_f6.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141b08820
namespace f4m_141b08820 {
namespace OAPIPELINE {

enum EAudioFormat {};

#pragma pack(push, 1)
struct SMatrixMixParameters
{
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

// src: PC_PDB_2019 0x141b08820
void MatrixMixFromFl325Point1ToStereoSafe(const SMatrixMixParameters* __restrict pMatrixMixParameters)
{
    const float* pfl32Src = static_cast<const float*>(pMatrixMixParameters->pvSrc);
    float* __restrict pfl32Dst = pMatrixMixParameters->pfl32Dst;
    const float* pfl32Matrix = pMatrixMixParameters->pfl32MatrixCoefficients;
    const float* pfl32Ramp = pMatrixMixParameters->pfl32RampCoefficients;
    unsigned __int64 uSrcSampleCount = pMatrixMixParameters->uSrcSampleCount;
    int fMixWithDestination = pMatrixMixParameters->fMixWithDestination;

    float c0 = pfl32Matrix[0];
    float c1 = pfl32Matrix[1];
    float c2 = pfl32Matrix[2];
    float c3 = pfl32Matrix[3];
    float c4 = pfl32Matrix[4];
    float c5 = pfl32Matrix[5];
    float c6 = pfl32Matrix[6];
    float c7 = pfl32Matrix[7];
    float c8 = pfl32Matrix[8];
    float c9 = pfl32Matrix[9];
    float c10 = pfl32Matrix[10];
    float c11 = pfl32Matrix[11];

    if (!pfl32Ramp) {
        for (unsigned __int64 u = 0; u < uSrcSampleCount; u += 6) {
            float x0 = *pfl32Src++;
            float x1 = *pfl32Src++;
            float x2 = *pfl32Src++;
            float x3 = *pfl32Src++;
            float x4 = *pfl32Src++;
            float x5 = *pfl32Src++;

            if (fMixWithDestination) {
                *pfl32Dst++ += x5 * c5 + x4 * c4 + x3 * c3 + x2 * c2 + x1 * c1 + x0 * c0;
                *pfl32Dst++ += x5 * c11 + x4 * c10 + x3 * c9 + x2 * c8 + x1 * c7 + x0 * c6;
            } else {
                *pfl32Dst++ = x5 * c5 + x4 * c4 + x3 * c3 + x2 * c2 + x1 * c1 + x0 * c0;
                *pfl32Dst++ = x5 * c11 + x4 * c10 + x3 * c9 + x2 * c8 + x1 * c7 + x0 * c6;
            }
        }
    } else {
        float r7 = pfl32Ramp[7];
        float r8 = pfl32Ramp[8];
        float r9 = pfl32Ramp[9];
        float r10 = pfl32Ramp[10];
        float r11 = pfl32Ramp[11];

        for (unsigned __int64 u = 0; u < uSrcSampleCount; u += 6) {
            float x0 = *pfl32Src++;
            float x1 = *pfl32Src++;
            float x2 = *pfl32Src++;
            float x3 = *pfl32Src++;
            float x4 = *pfl32Src++;
            float x5 = *pfl32Src++;

            if (fMixWithDestination) {
                *pfl32Dst++ += x5 * c5 + x4 * c4 + x3 * c3 + x2 * c2 + x1 * c1 + x0 * c0;
                *pfl32Dst++ += x5 * c11 + x4 * c10 + x3 * c9 + x2 * c8 + x1 * c7 + x0 * c6;
            } else {
                *pfl32Dst++ = x5 * c5 + x4 * c4 + x3 * c3 + x2 * c2 + x1 * c1 + x0 * c0;
                *pfl32Dst++ = x5 * c11 + x4 * c10 + x3 * c9 + x2 * c8 + x1 * c7 + x0 * c6;
            }
            c0 += pfl32Ramp[0];
            c1 += pfl32Ramp[1];
            c2 += pfl32Ramp[2];
            c3 += pfl32Ramp[3];
            c4 += pfl32Ramp[4];
            c5 += pfl32Ramp[5];
            c6 += pfl32Ramp[6];
            c7 += r7;
            c8 += r8;
            c9 += r9;
            c10 += r10;
            c11 += r11;
        }
    }
}

} // namespace OAPIPELINE
}   // namespace f4m_141b08820

// @f4 0x141b08be0
namespace f4m_141b08be0 {
namespace OAPIPELINE {

// OAPIPELINE::EAudioFormat: a four-byte enumeration whose values this code does not read.
typedef int32_t EAudioFormat;

#pragma pack(push, 1)

// Parameters of the matrix mixes.  src: PC_PDB_2019 (OAPIPELINE::SMatrixMixParameters)
struct SMatrixMixParameters {
    const void* pvSrc;
    float* pfl32Dst;
    const float* pfl32MatrixCoefficients;
    const float* pfl32RampCoefficients;
    EAudioFormat nSrcFormatType;
    size_t uSrcSampleCount;
    size_t uSrcChannelCount;
    size_t uDstChannelCount;
    int fMixWithDestination;
    int fScalarMatrix;
};

#pragma pack(pop)

// The gains of one output channel over a stereo input frame.
struct StereoGain {
    float left, right;
};

// One row of the mixing matrix for each of the six output channels.
struct MixGains {
    StereoGain channel[6];
};

// Mixes interleaved stereo float samples to 5.1: every output sample is the left and right input sample scaled by
// that channel's two matrix coefficients, added to the destination when fMixWithDestination is set.  With ramp
// coefficients every coefficient advances by its ramp step after each frame.
// src: PC_PDB_2019 0x141b08be0
void MatrixMixFromFl32StereoTo5Point1Safe(const SMatrixMixParameters* pMatrixMixParameters)
{
    const float* __restrict input = static_cast<const float*>(pMatrixMixParameters->pvSrc);
    float* __restrict output = pMatrixMixParameters->pfl32Dst;
    const MixGains* __restrict matrix = reinterpret_cast<const MixGains*>(pMatrixMixParameters->pfl32MatrixCoefficients);
    const MixGains* __restrict step = reinterpret_cast<const MixGains*>(pMatrixMixParameters->pfl32RampCoefficients);

    const size_t sampleCount = pMatrixMixParameters->uSrcSampleCount;
    const intptr_t fMixWithDestination = pMatrixMixParameters->fMixWithDestination;

    float frontLeftL = matrix->channel[0].left;
    float frontLeftR = matrix->channel[0].right;
    float frontRightL = matrix->channel[1].left;
    float frontRightR = matrix->channel[1].right;
    float centerL = matrix->channel[2].left;
    float centerR = matrix->channel[2].right;
    float lfeL = matrix->channel[3].left;
    float lfeR = matrix->channel[3].right;
    float backLeftL = matrix->channel[4].left;
    float backLeftR = matrix->channel[4].right;
    float backRightL = matrix->channel[5].left;
    float backRightR = matrix->channel[5].right;

    if (!step) {
        for (size_t i = 0; i < sampleCount; i += 2) {
            const float left = *input++;
            const float right = *input++;

            if (fMixWithDestination) {
                *output++ += left * frontLeftL + right * frontLeftR;
                *output++ += left * frontRightL + right * frontRightR;
                *output++ += left * centerL + right * centerR;
                *output++ += left * lfeL + right * lfeR;
                *output++ += left * backLeftL + right * backLeftR;
                *output++ += left * backRightL + right * backRightR;
            } else {
                *output++ = left * frontLeftL + right * frontLeftR;
                *output++ = left * frontRightL + right * frontRightR;
                *output++ = left * centerL + right * centerR;
                *output++ = left * lfeL + right * lfeR;
                *output++ = left * backLeftL + right * backLeftR;
                *output++ = left * backRightL + right * backRightR;
            }
        }
    } else {
        const float frontLeftLStep = step->channel[0].left;
        const float frontLeftRStep = step->channel[0].right;
        const float frontRightLStep = step->channel[1].left;
        const float frontRightRStep = step->channel[1].right;
        const float centerLStep = step->channel[2].left;
        const float centerRStep = step->channel[2].right;
        const float lfeLStep = step->channel[3].left;
        const float lfeRStep = step->channel[3].right;
        const float backLeftLStep = step->channel[4].left;
        const float backLeftRStep = step->channel[4].right;
        const float backRightLStep = step->channel[5].left;
        const float backRightRStep = step->channel[5].right;

        for (size_t i = 0; i < sampleCount; i += 2) {
            const float left = *input++;
            const float right = *input++;

            if (fMixWithDestination) {
                *output++ += left * frontLeftL + right * frontLeftR;
                *output++ += left * frontRightL + right * frontRightR;
                *output++ += left * centerL + right * centerR;
                *output++ += left * lfeL + right * lfeR;
                *output++ += left * backLeftL + right * backLeftR;
                *output++ += left * backRightL + right * backRightR;
            } else {
                *output++ = left * frontLeftL + right * frontLeftR;
                *output++ = left * frontRightL + right * frontRightR;
                *output++ = left * centerL + right * centerR;
                *output++ = left * lfeL + right * lfeR;
                *output++ = left * backLeftL + right * backLeftR;
                *output++ = left * backRightL + right * backRightR;
            }

            frontLeftL += frontLeftLStep;
            frontLeftR += frontLeftRStep;
            frontRightL += frontRightLStep;
            frontRightR += frontRightRStep;
            centerL += centerLStep;
            centerR += centerRStep;
            lfeL += lfeLStep;
            lfeR += lfeRStep;
            backLeftL += backLeftLStep;
            backLeftR += backLeftRStep;
            backRightL += backRightLStep;
            backRightR += backRightRStep;
        }
    }
}

}
}   // namespace f4m_141b08be0

// @f4 0x141b08fe0
namespace f4m_141b08fe0 {
// src: PC_PDB_2019 0x141b08fe0 OAPIPELINE::MatrixMixFromFl32MonoTo5Point1Safe
// DirectX SDK XAPO code (oapmatrixmix), Visual C++ 2005 SP1 /O2 /MD. Stand-in parameter layout.

namespace OAPIPELINE {

#pragma pack(push, 1)
struct SMatrixMixParameters {
    const float* pSrc;      // +0x00
    float* pDst;            // +0x08
    const float* pMatrix;   // +0x10
    const float* pDelta;    // +0x18
    uint32_t reserved;      // +0x20
    uint64_t cSamples;      // +0x24
    uint64_t cInChannels;   // +0x2c
    uint64_t cOutChannels;  // +0x34
    int32_t bAccumulate;    // +0x3c
    int32_t bMono;          // +0x40
};
#pragma pack(pop)

void MatrixMixFromFl32MonoTo5Point1Safe(const SMatrixMixParameters* __restrict p)
{
    const float* src = p->pSrc;
    float* dst = p->pDst;
    size_t frames = p->cSamples;
    size_t acc = p->bAccumulate;
    const float* m = p->pMatrix;
    float m0 = m[0], m1 = m[1], m2 = m[2], m3 = m[3], m4 = m[4], m5 = m[5];
    const float* d = p->pDelta;   // Q14: read after the coefficients, as the original loads it
    if (d == 0) {
        while (frames) {
            float s = *src++;
            frames--;
            if (acc) {
                *dst++ += s * m0;
                *dst++ += s * m1;
                *dst++ += s * m2;
                *dst++ += s * m3;
                *dst++ += s * m4;
                *dst++ += s * m5;
            } else {
                *dst++ = s * m0;
                *dst++ = s * m1;
                *dst++ = s * m2;
                *dst++ = s * m3;
                *dst++ = s * m4;
                *dst++ = s * m5;
            }
        }
    } else {
        float d0 = d[0], d1 = d[1], d2 = d[2], d3 = d[3], d4 = d[4], d5 = d[5];
        while (frames) {
            float s = *src++;
            frames--;
            if (acc) {
                *dst++ += s * m0;
                *dst++ += s * m1;
                *dst++ += s * m2;
                *dst++ += s * m3;
                *dst++ += s * m4;
                *dst++ += s * m5;
            } else {
                *dst++ = s * m0;
                *dst++ = s * m1;
                *dst++ = s * m2;
                *dst++ = s * m3;
                *dst++ = s * m4;
                *dst++ = s * m5;
            }

            m0 += d0; m1 += d1; m2 += d2; m3 += d3; m4 += d4; m5 += d5;
        }
    }
}

}
}   // namespace f4m_141b08fe0
