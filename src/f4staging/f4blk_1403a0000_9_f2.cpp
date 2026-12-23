// src/f4staging/f4blk_1403a0000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1403a9250
namespace f4m_1403a9250 {
// addr: 0x1403a9250
// src: reasoned, PC_PDB_2019 0x1403a9250
// TESLand height loading lambda, accumulates deltas into the height grid and tracks min and max

struct LoadedLandData_1403a9250
{
    char pad00[0x20];
    float fHeights[0x18e6];   // 0x20
    float fMinHeight;         // 0x63b8
    float fMaxHeight;         // 0x63bc
};

class TESLand_1403a9250
{
public:
    char pad00[0x40];
    LoadedLandData_1403a9250* pLoadedData;   // 0x40
};

struct HeightLambda_1403a9250
{
    TESLand_1403a9250* pThis;   // 0x00
    uint32_t* puiIndex;         // 0x08
    float* pfHeight;            // 0x10
    const char** ppData;        // 0x18
    float* pfValue;             // 0x20

    void FUN_1403a9250(uint32_t auiCount) const;
};

void HeightLambda_1403a9250::FUN_1403a9250(uint32_t auiCount) const
{
    float* pDest = &pThis->pLoadedData->fHeights[*puiIndex];
    for (uint32_t i = 0; i < auiCount; ++i)
    {
        *pfHeight += (float)**ppData;
        ++*ppData;
        modff(*pfHeight, pfValue);
        *pfValue *= 8.0f;
        if (*pfValue < pThis->pLoadedData->fMinHeight)
            pThis->pLoadedData->fMinHeight = *pfValue;
        else if (*pfValue > pThis->pLoadedData->fMaxHeight)
            pThis->pLoadedData->fMaxHeight = *pfValue;
        pDest[i] = *pfValue;
    }
}
}   // namespace f4m_1403a9250
