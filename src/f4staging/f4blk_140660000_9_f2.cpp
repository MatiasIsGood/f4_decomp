// src/f4staging/f4blk_140660000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x140669840
namespace f4m_140669840 {
// src: PC_PDB_2019 0x140669840
namespace
{
    bool BlendOutLipFile(float afBlendOutTime, float afCurrentTimeAfterBlendOutStarts, float* apModify, unsigned int auiNumValues)
    {
        if (afCurrentTimeAfterBlendOutStarts < afBlendOutTime)
        {
            float scale = 1.0f - afCurrentTimeAfterBlendOutStarts / afBlendOutTime;
            for (unsigned int i = 0; i < auiNumValues; i++)
                apModify[i] *= scale;
        }
        else
        {
            memset(apModify, 0, auiNumValues * sizeof(float));
        }
        return true;
    }
}
}   // namespace f4m_140669840
