// src/f4staging/f4blk_141d50000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141d5a830
namespace f4m_141d5a830 {
namespace DirectX
{
    const uint16_t NUM_PIXELS_PER_BLOCK = 16;

    struct BC4_UNORM
    {
        float DecodeFromIndex(size_t uIndex) const;
        void SetIndex(size_t uOffset, size_t uIndex)
        {
            data &= ~((uint64_t) 0x07 << (3*uOffset + 16));
            data |= ((uint64_t) uIndex << (3*uOffset + 16));
        }

        union
        {
            struct
            {
                uint8_t red_0;
                uint8_t red_1;
                uint8_t indices[6];
            };
            uint64_t data;
        };
    };
}

void FUN_141d5a830(DirectX::BC4_UNORM* pBC, const float theTexelsU[])
{
    float rGradient[8];
    for (int i = 0; i < 8; ++i)
    {
        rGradient[i] = pBC->DecodeFromIndex(i);
    }
    for (int i = 0; i < DirectX::NUM_PIXELS_PER_BLOCK; ++i)
    {
        size_t uBestIndex = 0;
        float fBestDelta = 100000;
        for (size_t uIndex = 0; uIndex < 8; uIndex++)
        {
            float fCurrentDelta = fabsf(rGradient[uIndex]-theTexelsU[i]);
            if (fCurrentDelta < fBestDelta)
            {
                uBestIndex = uIndex;
                fBestDelta = fCurrentDelta;
            }
        }
        pBC->SetIndex(i, uBestIndex);
    }
}
}   // namespace f4m_141d5a830

// @f4 0x141d5aa20
#pragma push_macro("NDEBUG")
namespace f4m_141d5aa20 {
#define NDEBUG
namespace DirectX {
const uint16_t NUM_PIXELS_PER_BLOCK = 16;
struct BC4_SNORM
{
    float DecodeFromIndex(size_t uIndex) const;
    void SetIndex(size_t uOffset, size_t uIndex)
    {
        data &= ~((uint64_t) 0x07 << (3*uOffset + 16));
        data |= ((uint64_t) uIndex << (3*uOffset + 16));
    }

    union
    {
        struct
        {
            int8_t red_0;
            int8_t red_1;
            uint8_t indices[6];
        };
        uint64_t data;
    };
};
void FindClosestSNORM(BC4_SNORM* pBC, const float theTexelsU[]);
// src: PC_PDB_2019 0x141d5aa20
void FindClosestSNORM(BC4_SNORM* pBC, const float theTexelsU[])
{
    float rGradient[8];
    for (int i = 0; i < 8; ++i)
    {
        rGradient[i] = pBC->DecodeFromIndex(i);
    }
    for (int i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
    {
        size_t uBestIndex = 0;
        float fBestDelta = 100000;
        for (size_t uIndex = 0; uIndex < 8; uIndex++)
        {
            float fCurrentDelta = fabsf(rGradient[uIndex]-theTexelsU[i]);
            if (fCurrentDelta < fBestDelta)
            {
                uBestIndex = uIndex;
                fBestDelta = fCurrentDelta;
            }
        }
        pBC->SetIndex(i, uBestIndex);
    }
}
}
}   // namespace f4m_141d5aa20
#pragma pop_macro("NDEBUG")

// @f4 0x141d5ac10
namespace f4m_141d5ac10 {
// src: PC_PDB_2019 0x141d5ac10

namespace DirectX {

extern "C" {
    extern const float DAT_142e3b4e0[6];
    extern const float DAT_142e3b4f8[6];
    extern const float DAT_142e3b510[8];
    extern const float DAT_142e3b530[8];
}

// src: PC_PDB_2019 0x141d5ac10
template <bool bRange>
void OptimizeAlpha(float* pX, float* pY, const float* pPoints, size_t cSteps) {
    const float* pC = (6 == cSteps) ? DAT_142e3b4e0 : DAT_142e3b510;
    const float* pD = (6 == cSteps) ? DAT_142e3b4f8 : DAT_142e3b530;

    const float MAX_VALUE = 1.0f;
    const float MIN_VALUE = bRange ? -1.0f : 0.0f;

    float fX = MAX_VALUE;
    float fY = MIN_VALUE;

    if (8 == cSteps) {
        for (size_t iPoint = 0; iPoint < 16; ++iPoint) {
            if (pPoints[iPoint] < fX) {
                fX = pPoints[iPoint];
            }
            if (pPoints[iPoint] > fY) {
                fY = pPoints[iPoint];
            }
        }
    } else {
        for (size_t iPoint = 0; iPoint < 16; ++iPoint) {
            if (pPoints[iPoint] < fX && pPoints[iPoint] > MIN_VALUE) {
                fX = pPoints[iPoint];
            }
            if (pPoints[iPoint] > fY && pPoints[iPoint] < MAX_VALUE) {
                fY = pPoints[iPoint];
            }
        }

        if (fX == fY) {
            fY = MAX_VALUE;
        }
    }

    const float fSteps = static_cast<float>(cSteps - 1);

    for (size_t iIteration = 0; iIteration < 8; ++iIteration) {
        if ((fY - fX) < (1.0f / 256.0f)) {
            break;
        }

        float fScale = fSteps / (fY - fX);

        float pSteps[8];
        for (size_t iStep = 0; iStep < cSteps; ++iStep) {
            pSteps[iStep] = pC[iStep] * fX + pD[iStep] * fY;
        }

        if (6 == cSteps) {
            pSteps[6] = MIN_VALUE;
            pSteps[7] = MAX_VALUE;
        }

        float dX = 0.0f;
        float dY = 0.0f;
        float d2X = 0.0f;
        float d2Y = 0.0f;

        for (size_t iPoint = 0; iPoint < 16; ++iPoint) {
            float fDot = (pPoints[iPoint] - fX) * fScale;

            size_t iStep;
            if (fDot <= 0.0f) {
                iStep = ((6 == cSteps) && (pPoints[iPoint] <= fX * 0.5f)) ? 6 : 0;
            } else if (fDot >= fSteps) {
                iStep = ((6 == cSteps) && (pPoints[iPoint] >= (fY + MAX_VALUE) * 0.5f)) ? 7 : (cSteps - 1);
            } else {
                iStep = static_cast<int>(fDot + 0.5f);
            }

            if (iStep < cSteps) {
                float fDiff = pSteps[iStep] - pPoints[iPoint];

                dX += pC[iStep] * fDiff;
                d2X += pC[iStep] * pC[iStep];

                dY += pD[iStep] * fDiff;
                d2Y += pD[iStep] * pD[iStep];
            }
        }

        if (d2X > 0.0f) {
            fX -= dX / d2X;
        }

        if (d2Y > 0.0f) {
            fY -= dY / d2Y;
        }

        if (fX > fY) {
            float f = fX;
            fX = fY;
            fY = f;
        }

        if ((dX * dX < (1.0f / 64.0f)) && (dY * dY < (1.0f / 64.0f))) {
            break;
        }
    }

    *pX = (fX < MIN_VALUE) ? MIN_VALUE : ((fX > MAX_VALUE) ? MAX_VALUE : fX);
    *pY = (fY < MIN_VALUE) ? MIN_VALUE : ((fY > MAX_VALUE) ? MAX_VALUE : fY);
}

template void OptimizeAlpha<true>(float* pX, float* pY, const float* pPoints, size_t cSteps);

} // namespace DirectX
}   // namespace f4m_141d5ac10
