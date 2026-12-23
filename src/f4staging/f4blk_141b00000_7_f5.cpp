// src/f4staging/f4blk_141b00000_7_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141b077cc
namespace f4m_141b077cc {
// OAPIPELINE::MatrixMixFromInt16GeneralSafe (xapobase:oapmatrixmix.obj)
// src: Skyrim TESV.map (name); kit symbol map (decorated name); layout inferred from the listing.
typedef unsigned __int64 UINT64;
typedef unsigned int UINT32;
typedef int BOOL;

namespace OAPIPELINE
{
#pragma pack(push, 4)
    struct SMatrixMixParameters
    {
        const void* pInput;          // 0x00
        float* pOutput;              // 0x08
        const float* pLevelMatrix;   // 0x10
        const float* pDeltaMatrix;   // 0x18
        UINT32 uReserved;            // 0x20
        UINT64 uInputSampleCount;    // 0x24
        UINT64 uInputChannelCount;   // 0x2c
        UINT64 uOutputChannelCount;  // 0x34
        BOOL bAccumulate;            // 0x3c
        BOOL bSingleChannel;         // 0x40
    };
#pragma pack(pop)

    void MatrixMixFromInt16GeneralSafe(const SMatrixMixParameters* __restrict pParams)
    {
        const short* __restrict pInput = (const short*)pParams->pInput;
        float* __restrict pOutput = pParams->pOutput;
        const UINT64 sampleCount = pParams->uInputSampleCount;
        UINT64 inChannels = pParams->uInputChannelCount;
        UINT64 outChannels = pParams->uOutputChannelCount;
        if (pParams->bSingleChannel)
        {
            outChannels = 1;
            inChannels = 1;
        }
        const float* pDelta = pParams->pDeltaMatrix;
        const BOOL bAccumulate = pParams->bAccumulate;

        if (pDelta == 0)
        {
            for (UINT64 frame = 0; frame < sampleCount / inChannels; frame++)
            {
                const float* pLevel = pParams->pLevelMatrix;
                for (UINT64 out = 0; out < outChannels; out++)
                {
                    float sum = (float)pInput[0] * *pLevel++ * (1.0f / 32768.0f);
                    for (UINT64 in = 1; in < inChannels; in++)
                    {
                        sum += (float)pInput[in] * *pLevel++ * (1.0f / 32768.0f);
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
                pInput += inChannels;
                pOutput += outChannels;
            }
        }
        else
        {
            for (UINT64 frame = 0; frame < sampleCount / inChannels; frame++)
            {
                const float* pLevel = pParams->pLevelMatrix;
                const float* pStep = pDelta;
                for (UINT64 out = 0; out < outChannels; out++)
                {
                    float sum = ((float)frame * *pStep++ + *pLevel++) * (float)pInput[0] * (1.0f / 32768.0f);
                    for (UINT64 in = 1; in < inChannels; in++)
                    {
                        sum += ((float)frame * *pStep++ + *pLevel++) * (float)pInput[in] * (1.0f / 32768.0f);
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
                pInput += inChannels;
                pOutput += outChannels;
            }
        }
    }
}
}   // namespace f4m_141b077cc
