// src/f4staging/f4blk_141b00000_9_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141b0937c
namespace f4m_141b0937c {
namespace OAPIPELINE {

enum EAudioFormat {};

#pragma pack(push, 4)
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

// src: PC_PDB_2019 0x141b0937c; Skyrim TESV.map (xapobase:oapmatrixmix.obj)
void MatrixMixFromFl32GeneralSafe(const SMatrixMixParameters* __restrict pMatrixMixParameters)
{
    const float* __restrict pfl32Src = static_cast<const float*>(pMatrixMixParameters->pvSrc);
    float* __restrict pfl32Dst = pMatrixMixParameters->pfl32Dst;
    const unsigned __int64 uSrcSampleCount = pMatrixMixParameters->uSrcSampleCount;
    unsigned __int64 uSrcChannelCount = pMatrixMixParameters->uSrcChannelCount;
    unsigned __int64 uDstChannelCount = pMatrixMixParameters->uDstChannelCount;
    if (pMatrixMixParameters->fScalarMatrix)
    {
        uDstChannelCount = 1;
        uSrcChannelCount = 1;
    }
    const float* pfl32Ramp = pMatrixMixParameters->pfl32RampCoefficients;
    const int fMixWithDestination = pMatrixMixParameters->fMixWithDestination;

    if (pfl32Ramp == 0)
    {
        for (unsigned __int64 frame = 0; frame < uSrcSampleCount / uSrcChannelCount; frame++)
        {
            const float* pfl32Matrix = pMatrixMixParameters->pfl32MatrixCoefficients;
            for (unsigned __int64 out = 0; out < uDstChannelCount; out++)
            {
                float sum = pfl32Src[0] * *pfl32Matrix++;
                for (unsigned __int64 in = 1; in < uSrcChannelCount; in++)
                {
                    sum += pfl32Src[in] * *pfl32Matrix++;
                }
                if (fMixWithDestination)
                {
                    pfl32Dst[out] += sum;
                }
                else
                {
                    pfl32Dst[out] = sum;
                }
            }
            pfl32Src += uSrcChannelCount;
            pfl32Dst += uDstChannelCount;
        }
    }
    else
    {
        for (unsigned __int64 frame = 0; frame < uSrcSampleCount / uSrcChannelCount; frame++)
        {
            const float* pfl32Matrix = pMatrixMixParameters->pfl32MatrixCoefficients;
            const float* pfl32Step = pfl32Ramp;
            for (unsigned __int64 out = 0; out < uDstChannelCount; out++)
            {
                float coeff = (float)frame * *pfl32Step++;
                float sum = (coeff + *pfl32Matrix++) * pfl32Src[0];
                for (unsigned __int64 in = 1; in < uSrcChannelCount; in++)
                {
                    sum += ((float)frame * *pfl32Step++ + *pfl32Matrix++) * pfl32Src[in];
                }
                if (fMixWithDestination)
                {
                    pfl32Dst[out] += sum;
                }
                else
                {
                    pfl32Dst[out] = sum;
                }
            }
            pfl32Src += uSrcChannelCount;
            pfl32Dst += uDstChannelCount;
        }
    }
}

} // namespace OAPIPELINE
}   // namespace f4m_141b0937c

// @f4 0x141b09a54
namespace f4m_141b09a54 {
namespace OAPIPELINE
{
    struct SMatrixMixParameters;

    void MatrixMixFromFl32MonoTo5Point1Safe(const SMatrixMixParameters* __restrict params);
    void MatrixMixFromFl32StereoTo5Point1Safe(const SMatrixMixParameters* __restrict params);
    void MatrixMixFromFl325Point1ToStereoSafe(const SMatrixMixParameters* __restrict params);
    void MatrixMixFromFl32QuadTo5Point1Safe(const SMatrixMixParameters* __restrict params);
    void MatrixMixFromFl32GeneralSafe(const SMatrixMixParameters* __restrict params);
    void MatrixMixFromFl32DiagonalSafe(const SMatrixMixParameters* __restrict params);
    void MatrixMixFromInt16MonoTo5Point1Safe(const SMatrixMixParameters* __restrict params);
    void MatrixMixFromInt16StereoTo5Point1Safe(const SMatrixMixParameters* __restrict params);
    void MatrixMixFromInt165Point1ToStereoSafe(const SMatrixMixParameters* __restrict params);
    void MatrixMixFromInt16QuadTo5Point1Safe(const SMatrixMixParameters* __restrict params);
    void MatrixMixFromInt16GeneralSafe(const SMatrixMixParameters* __restrict params);
    void MatrixMixFromInt16DiagonalSafe(const SMatrixMixParameters* __restrict params);
    void MatrixMixFromIntGeneralSafe(const SMatrixMixParameters* __restrict params);
}

typedef void (*MatrixMixFunction)(const OAPIPELINE::SMatrixMixParameters* __restrict params);

// Mix of one input channel into two output channels, for float and for 16 bit input.
void FUN_141b092b0(const OAPIPELINE::SMatrixMixParameters* __restrict params);
void FUN_141b076e0(const OAPIPELINE::SMatrixMixParameters* __restrict params);

// Sample formats of the matrix mixer input.
enum MatrixMixInputFormat
{
    kInputUnsigned8 = 0,
    kInputInt16 = 1,
    kInputInt20Packed = 2,
    kInputInt24Packed = 3,
    kInputInt20In32 = 4,
    kInputInt24In32 = 5,
    kInputInt32 = 6,
    kInputFloat32 = 7
};

// Chooses the mixing function for an input format and a pair of channel counts, null for an unknown format.
// Bit 1 of the flags asks for the diagonal mix, which exists for up to six channels.
MatrixMixFunction FUN_141b09a54(MatrixMixInputFormat inputFormat, size_t inputChannels, size_t outputChannels, unsigned int flags)
{
    MatrixMixFunction mixFunction = 0;
    switch (inputFormat)
    {
    case kInputFloat32:
        if (inputChannels == 1 && outputChannels == 2)
        {
            mixFunction = FUN_141b092b0;
        }
        else if (inputChannels == 1 && outputChannels == 6)
        {
            mixFunction = OAPIPELINE::MatrixMixFromFl32MonoTo5Point1Safe;
        }
        else if (inputChannels == 2 && outputChannels == 6)
        {
            mixFunction = OAPIPELINE::MatrixMixFromFl32StereoTo5Point1Safe;
        }
        else if (inputChannels == 6 && outputChannels == 2)
        {
            mixFunction = OAPIPELINE::MatrixMixFromFl325Point1ToStereoSafe;
        }
        else if (inputChannels == 4 && outputChannels == 6)
        {
            mixFunction = OAPIPELINE::MatrixMixFromFl32QuadTo5Point1Safe;
        }
        else if ((flags & 2) != 0)
        {
            mixFunction = inputChannels <= 6 ? OAPIPELINE::MatrixMixFromFl32DiagonalSafe : OAPIPELINE::MatrixMixFromFl32GeneralSafe;
        }
        else
        {
            mixFunction = OAPIPELINE::MatrixMixFromFl32GeneralSafe;
        }
        break;
    case kInputInt16:
        if (inputChannels == 1 && outputChannels == 2)
        {
            mixFunction = FUN_141b076e0;
        }
        else if (inputChannels == 1 && outputChannels == 6)
        {
            mixFunction = OAPIPELINE::MatrixMixFromInt16MonoTo5Point1Safe;
        }
        else if (inputChannels == 2 && outputChannels == 6)
        {
            mixFunction = OAPIPELINE::MatrixMixFromInt16StereoTo5Point1Safe;
        }
        else if (inputChannels == 6 && outputChannels == 2)
        {
            mixFunction = OAPIPELINE::MatrixMixFromInt165Point1ToStereoSafe;
        }
        else if (inputChannels == 4 && outputChannels == 6)
        {
            mixFunction = OAPIPELINE::MatrixMixFromInt16QuadTo5Point1Safe;
        }
        else if ((flags & 2) != 0)
        {
            mixFunction = inputChannels <= 6 ? OAPIPELINE::MatrixMixFromInt16DiagonalSafe : OAPIPELINE::MatrixMixFromInt16GeneralSafe;
        }
        else
        {
            mixFunction = OAPIPELINE::MatrixMixFromInt16GeneralSafe;
        }
        break;
    case kInputUnsigned8:
    case kInputInt20Packed:
    case kInputInt24Packed:
    case kInputInt20In32:
    case kInputInt24In32:
    case kInputInt32:
        mixFunction = OAPIPELINE::MatrixMixFromIntGeneralSafe;
        break;
    }
    return mixFunction;
}
}   // namespace f4m_141b09a54
