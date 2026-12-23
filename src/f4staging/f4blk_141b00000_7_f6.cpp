// src/f4staging/f4blk_141b00000_7_f6.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141b073d0
#pragma push_macro("OAPIPELINE_INT16_SCALE")
namespace f4m_141b073d0 {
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

// A 16-bit sample is scaled into the float range of the mixes (the compiler keeps it as its literal 0x38000000).
// src: reasoned from the constant the code loads
#define OAPIPELINE_INT16_SCALE (1.0f / 32768.0f)

// Mixes 16-bit mono samples to 5.1 float output: every output sample is the source sample scaled by the channel's
// matrix coefficient, added to the destination when fMixWithDestination is set.  With ramp coefficients every
// coefficient advances by its ramp step after each frame.
// src: PC_PDB_2019 0x141b073d0
void MatrixMixFromInt16MonoTo5Point1Safe(const SMatrixMixParameters* __restrict pMatrixMixParameters)
{
    const int16_t* pn16Src = static_cast<const int16_t*>(pMatrixMixParameters->pvSrc);
    float* pfl32Dst = pMatrixMixParameters->pfl32Dst;
    size_t uFrameCount = pMatrixMixParameters->uSrcSampleCount;
    const intptr_t fMixWithDestination = pMatrixMixParameters->fMixWithDestination;
    const float* pfl32MatrixCoefficients = pMatrixMixParameters->pfl32MatrixCoefficients;
    float fl32Coefficient0 = pfl32MatrixCoefficients[0] * OAPIPELINE_INT16_SCALE;
    float fl32Coefficient1 = pfl32MatrixCoefficients[1] * OAPIPELINE_INT16_SCALE;
    float fl32Coefficient2 = pfl32MatrixCoefficients[2] * OAPIPELINE_INT16_SCALE;
    float fl32Coefficient3 = pfl32MatrixCoefficients[3] * OAPIPELINE_INT16_SCALE;
    float fl32Coefficient4 = pfl32MatrixCoefficients[4] * OAPIPELINE_INT16_SCALE;
    float fl32Coefficient5 = pfl32MatrixCoefficients[5] * OAPIPELINE_INT16_SCALE;
    const float* pfl32RampCoefficients = pMatrixMixParameters->pfl32RampCoefficients;

    if (pfl32RampCoefficients == 0) {
        while (uFrameCount) {
            uFrameCount--;
            float fl32Sample = (float)*pn16Src++;
            if (fMixWithDestination) {
                *pfl32Dst++ += fl32Sample * fl32Coefficient0;
                *pfl32Dst++ += fl32Sample * fl32Coefficient1;
                *pfl32Dst++ += fl32Sample * fl32Coefficient2;
                *pfl32Dst++ += fl32Sample * fl32Coefficient3;
                *pfl32Dst++ += fl32Sample * fl32Coefficient4;
                *pfl32Dst++ += fl32Sample * fl32Coefficient5;
            } else {
                *pfl32Dst++ = fl32Sample * fl32Coefficient0;
                *pfl32Dst++ = fl32Sample * fl32Coefficient1;
                *pfl32Dst++ = fl32Sample * fl32Coefficient2;
                *pfl32Dst++ = fl32Sample * fl32Coefficient3;
                *pfl32Dst++ = fl32Sample * fl32Coefficient4;
                *pfl32Dst++ = fl32Sample * fl32Coefficient5;
            }
        }
    } else {
        float fl32Ramp0 = pfl32RampCoefficients[0] * OAPIPELINE_INT16_SCALE;
        float fl32Ramp1 = pfl32RampCoefficients[1] * OAPIPELINE_INT16_SCALE;
        float fl32Ramp2 = pfl32RampCoefficients[2] * OAPIPELINE_INT16_SCALE;
        float fl32Ramp3 = pfl32RampCoefficients[3] * OAPIPELINE_INT16_SCALE;
        float fl32Ramp4 = pfl32RampCoefficients[4] * OAPIPELINE_INT16_SCALE;
        float fl32Ramp5 = pfl32RampCoefficients[5] * OAPIPELINE_INT16_SCALE;
        while (uFrameCount) {
            uFrameCount--;
            float fl32Sample = (float)*pn16Src++;
            if (fMixWithDestination) {
                *pfl32Dst++ += fl32Sample * fl32Coefficient0;
                *pfl32Dst++ += fl32Sample * fl32Coefficient1;
                *pfl32Dst++ += fl32Sample * fl32Coefficient2;
                *pfl32Dst++ += fl32Sample * fl32Coefficient3;
                *pfl32Dst++ += fl32Sample * fl32Coefficient4;
                *pfl32Dst++ += fl32Sample * fl32Coefficient5;
            } else {
                *pfl32Dst++ = fl32Sample * fl32Coefficient0;
                *pfl32Dst++ = fl32Sample * fl32Coefficient1;
                *pfl32Dst++ = fl32Sample * fl32Coefficient2;
                *pfl32Dst++ = fl32Sample * fl32Coefficient3;
                *pfl32Dst++ = fl32Sample * fl32Coefficient4;
                *pfl32Dst++ = fl32Sample * fl32Coefficient5;
            }

            fl32Coefficient0 += fl32Ramp0; fl32Coefficient1 += fl32Ramp1; fl32Coefficient2 += fl32Ramp2;
            fl32Coefficient3 += fl32Ramp3; fl32Coefficient4 += fl32Ramp4; fl32Coefficient5 += fl32Ramp5;
        }
    }
}

}
}   // namespace f4m_141b073d0
#pragma pop_macro("OAPIPELINE_INT16_SCALE")

// @f4 0x141b076e0
namespace f4m_141b076e0 {
namespace OAPIPELINE
{
#pragma pack(push, 4)
    struct SMatrixMixParameters
    {
        const void* input;            // 00 interleaved input samples
        float* output;                // 08 interleaved output samples
        const float* coefficients;    // 10 level matrix, one entry per output and input channel
        const float* coefficientDeltas; // 18 change of each level per frame, null for constant levels
        int inputFormat;              // 20
        size_t frameCount;            // 24
        size_t inputChannels;         // 2C
        size_t outputChannels;        // 34
        int accumulate;               // 3C add to the output instead of overwriting it
    };
#pragma pack(pop)

    // src: reasoned name (one input channel to two output channels, next to MatrixMixFromInt16MonoTo5Point1Safe)
    void MatrixMixFromInt16MonoToStereoSafe(const SMatrixMixParameters* __restrict params)
    {
        const float kInt16Scale = 3.0517578125e-05f;
        const short* input = static_cast<const short*>(params->input);
        float* output = params->output;
        size_t framesLeft = params->frameCount;
        const ptrdiff_t accumulate = params->accumulate;
        float left = params->coefficients[0] * kInt16Scale;
        float right = params->coefficients[1] * kInt16Scale;
        if (params->coefficientDeltas == 0)
        {
            while (framesLeft != 0)
            {
                const float sample = static_cast<float>(*input);
                --framesLeft;
                ++input;
                if (accumulate)
                {
                    *output++ += sample * left;
                    *output++ += sample * right;
                }
                else
                {
                    *output++ = sample * left;
                    *output++ = sample * right;
                }
            }
        }
        else
        {
            const float leftDelta = params->coefficientDeltas[0] * kInt16Scale;
            const float rightDelta = params->coefficientDeltas[1] * kInt16Scale;
            while (framesLeft != 0)
            {
                const float sample = static_cast<float>(*input);
                --framesLeft;
                ++input;
                if (accumulate)
                {
                    *output++ += sample * left;
                    *output++ += sample * right;
                }
                else
                {
                    *output++ = sample * left;
                    *output++ = sample * right;
                }
                left += leftDelta;
                right += rightDelta;
            }
        }
    }
}
}   // namespace f4m_141b076e0

// @f4 0x141b079c0
namespace f4m_141b079c0 {
// src: PC_PDB_2019 and the Microsoft XAPO SDK mixer parameter layout.
// src: PC_PDB_2019 0x141b079c0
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


void MatrixMixFromFl32DiagonalSafe(const SMatrixMixParameters* __restrict parameters)
{
    const float* src = static_cast<const float*>(parameters->pvSrc);
    float* dst = parameters->pfl32Dst;
    const unsigned __int64 samples = parameters->uSrcSampleCount;
    unsigned __int64 channels = parameters->uSrcChannelCount;
    if (parameters->fScalarMatrix) channels = 1;
    float gain[8];
    float step[8];

    switch (channels) {
    case 1:
        gain[0] = parameters->pfl32MatrixCoefficients[0];
        if (parameters->pfl32RampCoefficients) {
            step[0] = parameters->pfl32RampCoefficients[0];
        }
        break;
    case 2:
        gain[0] = parameters->pfl32MatrixCoefficients[0];
        gain[1] = parameters->pfl32MatrixCoefficients[3];
        if (parameters->pfl32RampCoefficients) {
            step[0] = parameters->pfl32RampCoefficients[0];
            step[1] = parameters->pfl32RampCoefficients[3];
        }
        break;
    case 3:
        gain[0] = parameters->pfl32MatrixCoefficients[0];
        gain[1] = parameters->pfl32MatrixCoefficients[4];
        gain[2] = parameters->pfl32MatrixCoefficients[8];
        if (parameters->pfl32RampCoefficients) {
            step[0] = parameters->pfl32RampCoefficients[0];
            step[1] = parameters->pfl32RampCoefficients[4];
            step[2] = parameters->pfl32RampCoefficients[8];
        }
        break;
    case 4:
        gain[0] = parameters->pfl32MatrixCoefficients[0];
        gain[1] = parameters->pfl32MatrixCoefficients[5];
        gain[2] = parameters->pfl32MatrixCoefficients[10];
        gain[3] = parameters->pfl32MatrixCoefficients[15];
        if (parameters->pfl32RampCoefficients) {
            step[0] = parameters->pfl32RampCoefficients[0];
            step[1] = parameters->pfl32RampCoefficients[5];
            step[2] = parameters->pfl32RampCoefficients[10];
            step[3] = parameters->pfl32RampCoefficients[15];
        }
        break;
    case 5:
        gain[0] = parameters->pfl32MatrixCoefficients[0];
        gain[1] = parameters->pfl32MatrixCoefficients[6];
        gain[2] = parameters->pfl32MatrixCoefficients[12];
        gain[3] = parameters->pfl32MatrixCoefficients[18];
        gain[4] = parameters->pfl32MatrixCoefficients[24];
        if (parameters->pfl32RampCoefficients) {
            step[0] = parameters->pfl32RampCoefficients[0];
            step[1] = parameters->pfl32RampCoefficients[6];
            step[2] = parameters->pfl32RampCoefficients[12];
            step[3] = parameters->pfl32RampCoefficients[18];
            step[4] = parameters->pfl32RampCoefficients[24];
        }
        break;
    case 6:
        gain[0] = parameters->pfl32MatrixCoefficients[0];
        gain[1] = parameters->pfl32MatrixCoefficients[7];
        gain[2] = parameters->pfl32MatrixCoefficients[14];
        gain[3] = parameters->pfl32MatrixCoefficients[21];
        gain[4] = parameters->pfl32MatrixCoefficients[28];
        gain[5] = parameters->pfl32MatrixCoefficients[35];
        if (parameters->pfl32RampCoefficients) {
            step[0] = parameters->pfl32RampCoefficients[0];
            step[1] = parameters->pfl32RampCoefficients[7];
            step[2] = parameters->pfl32RampCoefficients[14];
            step[3] = parameters->pfl32RampCoefficients[21];
            step[4] = parameters->pfl32RampCoefficients[28];
            step[5] = parameters->pfl32RampCoefficients[35];
        }
        break;
    }
    const __int64 mix = parameters->fMixWithDestination;
    unsigned __int64 channel = 0;
    if (!parameters->pfl32RampCoefficients) {
        for (unsigned __int64 sample = 0; sample < samples; ++sample) {
            const float factor = gain[channel];
            const float value = factor * src[sample];
            if (mix)
                dst[sample] += value;
            else
                dst[sample] = value;
            if (++channel >= channels)
                channel = 0;
        }
    } else {
        for (unsigned __int64 sample = 0; sample < samples; ++sample) {
            const float factor = gain[channel];
            const float value = factor * src[sample];
            gain[channel] += step[channel];
            if (mix)
                dst[sample] += value;
            else
                dst[sample] = value;
            if (++channel >= channels)
                channel = 0;
        }
    }
}
}
}   // namespace f4m_141b079c0

// @f4 0x141b07f60
namespace f4m_141b07f60 {
// src: PC_PDB_2019 and the Microsoft XAPO SDK mixer parameter layout.
// Matrix coefficients are grouped by output speaker.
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


// src: PC_PDB_2019 0x141b07f60
void MatrixMixFromFl32QuadTo5Point1Safe(const SMatrixMixParameters* __restrict parameters)
{
    const float* src = static_cast<const float*>(parameters->pvSrc);
    float* __restrict dst = parameters->pfl32Dst;
    const float* matrix = parameters->pfl32MatrixCoefficients;
    const unsigned __int64 samples = parameters->uSrcSampleCount;
    const __int64 mix = parameters->fMixWithDestination;
    float frontLeftToFrontLeft = matrix[0];
    float frontRightToFrontLeft = matrix[1];
    float rearLeftToFrontLeft = matrix[2];
    float rearRightToFrontLeft = matrix[3];
    float frontLeftToFrontRight = matrix[4];
    float frontRightToFrontRight = matrix[5];
    float rearLeftToFrontRight = matrix[6];
    float rearRightToFrontRight = matrix[7];
    float frontLeftToCenter = matrix[8];
    float frontRightToCenter = matrix[9];
    float rearLeftToCenter = matrix[10];
    float rearRightToCenter = matrix[11];
    float frontLeftToLowFrequency = matrix[12];
    float frontRightToLowFrequency = matrix[13];
    float rearLeftToLowFrequency = matrix[14];
    float rearRightToLowFrequency = matrix[15];
    float frontLeftToRearLeft = matrix[16];
    float frontRightToRearLeft = matrix[17];
    float rearLeftToRearLeft = matrix[18];
    float rearRightToRearLeft = matrix[19];
    float frontLeftToRearRight = matrix[20];
    float frontRightToRearRight = matrix[21];
    float rearLeftToRearRight = matrix[22];
    float rearRightToRearRight = matrix[23];

    if (!parameters->pfl32RampCoefficients) {
        for (unsigned __int64 sample = 0; sample < samples; sample += 4) {
            const float FrontLeft = *src++;
            const float FrontRight = *src++;
            const float RearLeft = *src++;
            const float RearRight = *src++;
            if (mix) {
                *dst++ += RearRight * rearRightToFrontLeft + RearLeft * rearLeftToFrontLeft + FrontRight * frontRightToFrontLeft + FrontLeft * frontLeftToFrontLeft;
                *dst++ += RearRight * rearRightToFrontRight + RearLeft * rearLeftToFrontRight + FrontRight * frontRightToFrontRight + FrontLeft * frontLeftToFrontRight;
                *dst++ += RearRight * rearRightToCenter + RearLeft * rearLeftToCenter + FrontRight * frontRightToCenter + FrontLeft * frontLeftToCenter;
                *dst++ += RearRight * rearRightToLowFrequency + RearLeft * rearLeftToLowFrequency + FrontRight * frontRightToLowFrequency + FrontLeft * frontLeftToLowFrequency;
                *dst++ += RearRight * rearRightToRearLeft + RearLeft * rearLeftToRearLeft + FrontRight * frontRightToRearLeft + FrontLeft * frontLeftToRearLeft;
                *dst++ += RearRight * rearRightToRearRight + RearLeft * rearLeftToRearRight + FrontRight * frontRightToRearRight + FrontLeft * frontLeftToRearRight;
            } else {
                *dst++ = RearRight * rearRightToFrontLeft + RearLeft * rearLeftToFrontLeft + FrontRight * frontRightToFrontLeft + FrontLeft * frontLeftToFrontLeft;
                *dst++ = RearRight * rearRightToFrontRight + RearLeft * rearLeftToFrontRight + FrontRight * frontRightToFrontRight + FrontLeft * frontLeftToFrontRight;
                *dst++ = RearRight * rearRightToCenter + RearLeft * rearLeftToCenter + FrontRight * frontRightToCenter + FrontLeft * frontLeftToCenter;
                *dst++ = RearRight * rearRightToLowFrequency + RearLeft * rearLeftToLowFrequency + FrontRight * frontRightToLowFrequency + FrontLeft * frontLeftToLowFrequency;
                *dst++ = RearRight * rearRightToRearLeft + RearLeft * rearLeftToRearLeft + FrontRight * frontRightToRearLeft + FrontLeft * frontLeftToRearLeft;
                *dst++ = RearRight * rearRightToRearRight + RearLeft * rearLeftToRearRight + FrontRight * frontRightToRearRight + FrontLeft * frontLeftToRearRight;
            }
        }
    } else {
        const float* ramp = parameters->pfl32RampCoefficients;
        const float frontLeftToFrontLeftStep = ramp[0];
        const float frontRightToFrontLeftStep = ramp[1];
        const float rearLeftToFrontLeftStep = ramp[2];
        const float rearRightToFrontLeftStep = ramp[3];
        const float frontLeftToFrontRightStep = ramp[4];
        const float frontRightToFrontRightStep = ramp[5];
        const float rearLeftToFrontRightStep = ramp[6];
        const float rearRightToFrontRightStep = ramp[7];
        const float frontLeftToCenterStep = ramp[8];
        const float frontRightToCenterStep = ramp[9];
        const float rearLeftToCenterStep = ramp[10];
        const float rearRightToCenterStep = ramp[11];
        const float frontLeftToLowFrequencyStep = ramp[12];
        const float frontRightToLowFrequencyStep = ramp[13];
        const float rearLeftToLowFrequencyStep = ramp[14];
        const float rearRightToLowFrequencyStep = ramp[15];
        const float frontLeftToRearLeftStep = ramp[16];
        const float frontRightToRearLeftStep = ramp[17];
        const float rearLeftToRearLeftStep = ramp[18];
        const float rearRightToRearLeftStep = ramp[19];
        const float frontLeftToRearRightStep = ramp[20];
        const float frontRightToRearRightStep = ramp[21];
        const float rearLeftToRearRightStep = ramp[22];
        const float rearRightToRearRightStep = ramp[23];
        for (unsigned __int64 sample = 0; sample < samples; sample += 4) {
            const float FrontLeft = *src++;
            const float FrontRight = *src++;
            const float RearLeft = *src++;
            const float RearRight = *src++;
            if (mix) {
                *dst++ += RearRight * rearRightToFrontLeft + RearLeft * rearLeftToFrontLeft + FrontRight * frontRightToFrontLeft + FrontLeft * frontLeftToFrontLeft;
                *dst++ += RearRight * rearRightToFrontRight + RearLeft * rearLeftToFrontRight + FrontRight * frontRightToFrontRight + FrontLeft * frontLeftToFrontRight;
                *dst++ += RearRight * rearRightToCenter + RearLeft * rearLeftToCenter + FrontRight * frontRightToCenter + FrontLeft * frontLeftToCenter;
                *dst++ += RearRight * rearRightToLowFrequency + RearLeft * rearLeftToLowFrequency + FrontRight * frontRightToLowFrequency + FrontLeft * frontLeftToLowFrequency;
                *dst++ += RearRight * rearRightToRearLeft + RearLeft * rearLeftToRearLeft + FrontRight * frontRightToRearLeft + FrontLeft * frontLeftToRearLeft;
                *dst++ += RearRight * rearRightToRearRight + RearLeft * rearLeftToRearRight + FrontRight * frontRightToRearRight + FrontLeft * frontLeftToRearRight;
            } else {
                *dst++ = RearRight * rearRightToFrontLeft + RearLeft * rearLeftToFrontLeft + FrontRight * frontRightToFrontLeft + FrontLeft * frontLeftToFrontLeft;
                *dst++ = RearRight * rearRightToFrontRight + RearLeft * rearLeftToFrontRight + FrontRight * frontRightToFrontRight + FrontLeft * frontLeftToFrontRight;
                *dst++ = RearRight * rearRightToCenter + RearLeft * rearLeftToCenter + FrontRight * frontRightToCenter + FrontLeft * frontLeftToCenter;
                *dst++ = RearRight * rearRightToLowFrequency + RearLeft * rearLeftToLowFrequency + FrontRight * frontRightToLowFrequency + FrontLeft * frontLeftToLowFrequency;
                *dst++ = RearRight * rearRightToRearLeft + RearLeft * rearLeftToRearLeft + FrontRight * frontRightToRearLeft + FrontLeft * frontLeftToRearLeft;
                *dst++ = RearRight * rearRightToRearRight + RearLeft * rearLeftToRearRight + FrontRight * frontRightToRearRight + FrontLeft * frontLeftToRearRight;
            }
            frontLeftToFrontLeft += frontLeftToFrontLeftStep;
            frontRightToFrontLeft += frontRightToFrontLeftStep;
            rearLeftToFrontLeft += rearLeftToFrontLeftStep;
            rearRightToFrontLeft += rearRightToFrontLeftStep;
            frontLeftToFrontRight += frontLeftToFrontRightStep;
            frontRightToFrontRight += frontRightToFrontRightStep;
            rearLeftToFrontRight += rearLeftToFrontRightStep;
            rearRightToFrontRight += rearRightToFrontRightStep;
            frontLeftToCenter += frontLeftToCenterStep;
            frontRightToCenter += frontRightToCenterStep;
            rearLeftToCenter += rearLeftToCenterStep;
            rearRightToCenter += rearRightToCenterStep;
            frontLeftToLowFrequency += frontLeftToLowFrequencyStep;
            frontRightToLowFrequency += frontRightToLowFrequencyStep;
            rearLeftToLowFrequency += rearLeftToLowFrequencyStep;
            rearRightToLowFrequency += rearRightToLowFrequencyStep;
            frontLeftToRearLeft += frontLeftToRearLeftStep;
            frontRightToRearLeft += frontRightToRearLeftStep;
            rearLeftToRearLeft += rearLeftToRearLeftStep;
            rearRightToRearLeft += rearRightToRearLeftStep;
            frontLeftToRearRight += frontLeftToRearRightStep;
            frontRightToRearRight += frontRightToRearRightStep;
            rearLeftToRearRight += rearLeftToRearRightStep;
            rearRightToRearRight += rearRightToRearRightStep;
        }
    }
}
}
}   // namespace f4m_141b07f60
