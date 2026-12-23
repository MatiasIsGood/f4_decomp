// src/f4staging/f4blk_141b00000_5_f6.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141b05910
namespace f4m_141b05910 {


// src: PC_PDB_2019 and the Microsoft XAPO SDK mixer parameter layout.
// src: PC_PDB_2019 0x141b05910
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


void MatrixMixFromInt16DiagonalSafe(const SMatrixMixParameters* __restrict parameters)
{
    const short* src = static_cast<const short*>(parameters->pvSrc);
    float* dst = parameters->pfl32Dst;
    const unsigned __int64 samples = parameters->uSrcSampleCount;
    unsigned __int64 channels = parameters->uSrcChannelCount;
    if (parameters->fScalarMatrix) channels = 1;
    float gain[8];
    float step[8];

    switch (channels) {
    case 1:
        gain[0] = parameters->pfl32MatrixCoefficients[0] * (1.0f / 32768.0f);
        if (parameters->pfl32RampCoefficients) {
            step[0] = parameters->pfl32RampCoefficients[0] * (1.0f / 32768.0f);
        }
        break;
    case 2:
        gain[0] = parameters->pfl32MatrixCoefficients[0] * (1.0f / 32768.0f);
        gain[1] = parameters->pfl32MatrixCoefficients[3] * (1.0f / 32768.0f);
        if (parameters->pfl32RampCoefficients) {
            step[0] = parameters->pfl32RampCoefficients[0] * (1.0f / 32768.0f);
            step[1] = parameters->pfl32RampCoefficients[3] * (1.0f / 32768.0f);
        }
        break;
    case 3:
        gain[0] = parameters->pfl32MatrixCoefficients[0] * (1.0f / 32768.0f);
        gain[1] = parameters->pfl32MatrixCoefficients[4] * (1.0f / 32768.0f);
        gain[2] = parameters->pfl32MatrixCoefficients[8] * (1.0f / 32768.0f);
        if (parameters->pfl32RampCoefficients) {
            step[0] = parameters->pfl32RampCoefficients[0] * (1.0f / 32768.0f);
            step[1] = parameters->pfl32RampCoefficients[4] * (1.0f / 32768.0f);
            step[2] = parameters->pfl32RampCoefficients[8] * (1.0f / 32768.0f);
        }
        break;
    case 4:
        gain[0] = parameters->pfl32MatrixCoefficients[0] * (1.0f / 32768.0f);
        gain[1] = parameters->pfl32MatrixCoefficients[5] * (1.0f / 32768.0f);
        gain[2] = parameters->pfl32MatrixCoefficients[10] * (1.0f / 32768.0f);
        gain[3] = parameters->pfl32MatrixCoefficients[15] * (1.0f / 32768.0f);
        if (parameters->pfl32RampCoefficients) {
            step[0] = parameters->pfl32RampCoefficients[0] * (1.0f / 32768.0f);
            step[1] = parameters->pfl32RampCoefficients[5] * (1.0f / 32768.0f);
            step[2] = parameters->pfl32RampCoefficients[10] * (1.0f / 32768.0f);
            step[3] = parameters->pfl32RampCoefficients[15] * (1.0f / 32768.0f);
        }
        break;
    case 5:
        gain[0] = parameters->pfl32MatrixCoefficients[0] * (1.0f / 32768.0f);
        gain[1] = parameters->pfl32MatrixCoefficients[6] * (1.0f / 32768.0f);
        gain[2] = parameters->pfl32MatrixCoefficients[12] * (1.0f / 32768.0f);
        gain[3] = parameters->pfl32MatrixCoefficients[18] * (1.0f / 32768.0f);
        gain[4] = parameters->pfl32MatrixCoefficients[24] * (1.0f / 32768.0f);
        if (parameters->pfl32RampCoefficients) {
            step[0] = parameters->pfl32RampCoefficients[0] * (1.0f / 32768.0f);
            step[1] = parameters->pfl32RampCoefficients[6] * (1.0f / 32768.0f);
            step[2] = parameters->pfl32RampCoefficients[12] * (1.0f / 32768.0f);
            step[3] = parameters->pfl32RampCoefficients[18] * (1.0f / 32768.0f);
            step[4] = parameters->pfl32RampCoefficients[24] * (1.0f / 32768.0f);
        }
        break;
    case 6:
        gain[0] = parameters->pfl32MatrixCoefficients[0] * (1.0f / 32768.0f);
        gain[1] = parameters->pfl32MatrixCoefficients[7] * (1.0f / 32768.0f);
        gain[2] = parameters->pfl32MatrixCoefficients[14] * (1.0f / 32768.0f);
        gain[3] = parameters->pfl32MatrixCoefficients[21] * (1.0f / 32768.0f);
        gain[4] = parameters->pfl32MatrixCoefficients[28] * (1.0f / 32768.0f);
        gain[5] = parameters->pfl32MatrixCoefficients[35] * (1.0f / 32768.0f);
        if (parameters->pfl32RampCoefficients) {
            step[0] = parameters->pfl32RampCoefficients[0] * (1.0f / 32768.0f);
            step[1] = parameters->pfl32RampCoefficients[7] * (1.0f / 32768.0f);
            step[2] = parameters->pfl32RampCoefficients[14] * (1.0f / 32768.0f);
            step[3] = parameters->pfl32RampCoefficients[21] * (1.0f / 32768.0f);
            step[4] = parameters->pfl32RampCoefficients[28] * (1.0f / 32768.0f);
            step[5] = parameters->pfl32RampCoefficients[35] * (1.0f / 32768.0f);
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
}   // namespace f4m_141b05910

// @f4 0x141b05f90
namespace f4m_141b05f90 {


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


// src: PC_PDB_2019 0x141b05f90
void MatrixMixFromInt16QuadTo5Point1Safe(const SMatrixMixParameters* __restrict parameters)
{
    const short* src = static_cast<const short*>(parameters->pvSrc);
    float* dst = parameters->pfl32Dst;
    const float* matrix = parameters->pfl32MatrixCoefficients;
    const unsigned __int64 samples = parameters->uSrcSampleCount;
    const __int64 mix = parameters->fMixWithDestination;
    const float scale = 1.0f / 32768.0f;
    float frontLeftToFrontLeft = matrix[0] * scale;
    float frontRightToFrontLeft = matrix[1] * scale;
    float rearLeftToFrontLeft = matrix[2] * scale;
    float rearRightToFrontLeft = matrix[3] * scale;
    float frontLeftToFrontRight = matrix[4] * scale;
    float frontRightToFrontRight = matrix[5] * scale;
    float rearLeftToFrontRight = matrix[6] * scale;
    float rearRightToFrontRight = matrix[7] * scale;
    float frontLeftToCenter = matrix[8] * scale;
    float frontRightToCenter = matrix[9] * scale;
    float rearLeftToCenter = matrix[10] * scale;
    float rearRightToCenter = matrix[11] * scale;
    float frontLeftToLowFrequency = matrix[12] * scale;
    float frontRightToLowFrequency = matrix[13] * scale;
    float rearLeftToLowFrequency = matrix[14] * scale;
    float rearRightToLowFrequency = matrix[15] * scale;
    float frontLeftToRearLeft = matrix[16] * scale;
    float frontRightToRearLeft = matrix[17] * scale;
    float rearLeftToRearLeft = matrix[18] * scale;
    float rearRightToRearLeft = matrix[19] * scale;
    float frontLeftToRearRight = matrix[20] * scale;
    float frontRightToRearRight = matrix[21] * scale;
    float rearLeftToRearRight = matrix[22] * scale;
    float rearRightToRearRight = matrix[23] * scale;

    if (!parameters->pfl32RampCoefficients) {
        for (unsigned __int64 sample = 0; sample < samples; sample += 4) {
            const float FrontLeft = static_cast<float>(*src++);
            const float FrontRight = static_cast<float>(*src++);
            const float RearLeft = static_cast<float>(*src++);
            const float RearRight = static_cast<float>(*src++);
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
        const float frontLeftToFrontLeftStep = ramp[0] * scale;
        const float frontRightToFrontLeftStep = ramp[1] * scale;
        const float rearLeftToFrontLeftStep = ramp[2] * scale;
        const float rearRightToFrontLeftStep = ramp[3] * scale;
        const float frontLeftToFrontRightStep = ramp[4] * scale;
        const float frontRightToFrontRightStep = ramp[5] * scale;
        const float rearLeftToFrontRightStep = ramp[6] * scale;
        const float rearRightToFrontRightStep = ramp[7] * scale;
        const float frontLeftToCenterStep = ramp[8] * scale;
        const float frontRightToCenterStep = ramp[9] * scale;
        const float rearLeftToCenterStep = ramp[10] * scale;
        const float rearRightToCenterStep = ramp[11] * scale;
        const float frontLeftToLowFrequencyStep = ramp[12] * scale;
        const float frontRightToLowFrequencyStep = ramp[13] * scale;
        const float rearLeftToLowFrequencyStep = ramp[14] * scale;
        const float rearRightToLowFrequencyStep = ramp[15] * scale;
        const float frontLeftToRearLeftStep = ramp[16] * scale;
        const float frontRightToRearLeftStep = ramp[17] * scale;
        const float rearLeftToRearLeftStep = ramp[18] * scale;
        const float rearRightToRearLeftStep = ramp[19] * scale;
        const float frontLeftToRearRightStep = ramp[20] * scale;
        const float frontRightToRearRightStep = ramp[21] * scale;
        const float rearLeftToRearRightStep = ramp[22] * scale;
        const float rearRightToRearRightStep = ramp[23] * scale;
        for (unsigned __int64 sample = 0; sample < samples; sample += 4) {
            const float FrontLeft = static_cast<float>(*src++);
            const float FrontRight = static_cast<float>(*src++);
            const float RearLeft = static_cast<float>(*src++);
            const float RearRight = static_cast<float>(*src++);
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
}   // namespace f4m_141b05f90
