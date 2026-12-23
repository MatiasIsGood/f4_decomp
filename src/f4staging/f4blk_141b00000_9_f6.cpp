// src/f4staging/f4blk_141b00000_9_f6.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141b092b0
namespace f4m_141b092b0 {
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

    // src: reasoned name (one input channel to two output channels, next to MatrixMixFromFl32MonoTo5Point1Safe)
    void MatrixMixFromFl32MonoToStereoSafe(const SMatrixMixParameters* __restrict params)
    {
        const float* input = static_cast<const float*>(params->input);
        float* output = params->output;
        size_t framesLeft = params->frameCount;
        float left = params->coefficients[0];
        float right = params->coefficients[1];
        const ptrdiff_t accumulate = params->accumulate;
        if (params->coefficientDeltas == 0)
        {
            while (framesLeft != 0)
            {
                const float sample = *input;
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
            const float leftDelta = params->coefficientDeltas[0];
            const float rightDelta = params->coefficientDeltas[1];
            while (framesLeft != 0)
            {
                const float sample = *input;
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
}   // namespace f4m_141b092b0

// @f4 0x141b09530
namespace f4m_141b09530 {
// OAPIPELINE::MatrixMixFromIntGeneralSafe (xapobase:oapmatrixmix.obj)
// src: Skyrim TESV.map (names); kit symbol map (decorated name); layout as in the verified sister 0x141b077cc.
// The seven FUN_ placeholders are OAPIPELINE::ConvertFromInt8/16/20In24/24In24/20In32/24In32/32 (PDB 1.10.155);
// the kit map does not bind those names. Neither jump table in the game has a range check (both switches have no default path).
typedef unsigned __int64 UINT64;
typedef unsigned int UINT32;
typedef unsigned char BYTE;
typedef int BOOL;

float FUN_141b058f0(const BYTE* pSample);
float FUN_141b058e0(const BYTE* pSample);
float FUN_141b058b0(const BYTE* pSample);
float FUN_141b05880(const BYTE* pSample);
float FUN_141b05860(const BYTE* pSample);
float FUN_141b05840(const BYTE* pSample);
float FUN_141b05830(const BYTE* pSample);

namespace OAPIPELINE
{
#pragma pack(push, 4)
    struct SMatrixMixParameters
    {
        const void* pInput;          // 0x00
        float* pOutput;              // 0x08
        const float* pLevelMatrix;   // 0x10
        const float* pDeltaMatrix;   // 0x18
        UINT32 uInputFormat;         // 0x20
        UINT64 uInputSampleCount;    // 0x24
        UINT64 uInputChannelCount;   // 0x2c
        UINT64 uOutputChannelCount;  // 0x34
        BOOL bAccumulate;            // 0x3c
        BOOL bSingleChannel;         // 0x40
    };
#pragma pack(pop)

    typedef float (*PFNCONVERT)(const BYTE* pSample);

    void MatrixMixFromIntGeneralSafe(const SMatrixMixParameters* __restrict pParams)
    {
        const BYTE* pInput = (const BYTE*)pParams->pInput;
        float* pOutput = pParams->pOutput;
        const UINT64 sampleCount = pParams->uInputSampleCount;
        UINT64 inChannels = pParams->uInputChannelCount;
        UINT64 outChannels = pParams->uOutputChannelCount;
        UINT64 sampleSize = 1;
        PFNCONVERT pfnConvert;
        if (pParams->bSingleChannel)
        {
            outChannels = 1;
            inChannels = 1;
        }

        const int format = (int)pParams->uInputFormat;
        switch (format)
        {
        case 0:
            pfnConvert = FUN_141b058f0;
            break;
        case 1:
            sampleSize = 2;
            pfnConvert = FUN_141b058e0;
            break;
        case 2:
            sampleSize = 3;
            pfnConvert = FUN_141b058b0;
            break;
        case 4:
            sampleSize = 3;
            pfnConvert = FUN_141b05880;
            break;
        case 3:
            sampleSize = 4;
            pfnConvert = FUN_141b05860;
            break;
        case 5:
            sampleSize = 4;
            pfnConvert = FUN_141b05840;
            break;
        case 6:
            sampleSize = 4;
            pfnConvert = FUN_141b05830;
            break;
        default:
            __assume(0);
        }

        const BOOL bAccumulate = pParams->bAccumulate;

        if (pParams->pDeltaMatrix == 0)
        {
            for (UINT64 frame = 0; frame < sampleCount / inChannels; frame++)
            {
                const float* pLevel = pParams->pLevelMatrix;
                for (UINT64 out = 0; out < outChannels; out++)
                {
                    float sum = 0.0f;
                    for (UINT64 in = 0; in < inChannels; in++)
                    {
                        const UINT64 offset = in * 3;
                        switch (format)
                        {
                        case 0:
                            sum += ((float)pInput[in] - 128.0f) * *pLevel++ * (1.0f / 128.0f);
                            break;
                        case 1:
                            sum += (float)((const short*)pInput)[in] * *pLevel++ * (1.0f / 32768.0f);
                            break;
                        case 2:
                            sum += (float)(((((pInput[offset + 2] << 8) | pInput[offset + 1]) << 8 | pInput[offset]) << 8) >> 12) * *pLevel++ * (1.0f / 524288.0f);
                            break;
                        case 4:
                            sum += (float)(((((pInput[offset + 2] << 8) | pInput[offset + 1]) << 8 | pInput[offset]) << 8) >> 8) * *pLevel++ * (1.0f / 8388608.0f);
                            break;
                        case 3:
                            sum += (float)(((const int*)pInput)[in] >> 12) * *pLevel++ * (1.0f / 524288.0f);
                            break;
                        case 5:
                            sum += (float)(((const int*)pInput)[in] >> 8) * *pLevel++ * (1.0f / 8388608.0f);
                            break;
                        case 6:
                            sum += (float)((const int*)pInput)[in] * *pLevel++ * (1.0f / 2147483648.0f);
                            break;
                        default:
                            __assume(0);
                        }
                    }
                    if (bAccumulate)
                    {
                        pOutput[out] += sum;
                    }
                    else
                    {
                        pOutput[out] = sum;
                    }
                }
                pInput += sampleSize * inChannels;
                pOutput += outChannels;
            }
        }
        else
        {
            for (UINT64 frame = 0; frame < sampleCount / inChannels; frame++)
            {
                const float* pLevel = pParams->pLevelMatrix;
                const float* pStep = pParams->pDeltaMatrix;
                for (UINT64 out = 0; out < outChannels; out++)
                {
                    float sum = pfnConvert(pInput) * (*pLevel++ + (float)frame * *pStep++);
                    for (UINT64 in = 1; in < inChannels; in++)
                    {
                        sum += pfnConvert(pInput + in * sampleSize) * (*pLevel++ + (float)frame * *pStep++);
                    }
                    if (bAccumulate)
                    {
                        pOutput[out] += sum;
                    }
                    else
                    {
                        pOutput[out] = sum;
                    }
                }
                pInput += sampleSize * inChannels;
                pOutput += outChannels;
            }
        }
    }
}
}   // namespace f4m_141b09530
