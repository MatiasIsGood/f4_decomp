// src/f4staging/f4blk_140680000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x140689040
namespace f4m_140689040 {
// addr: 0x140689040
// src: reasoned; PC_PDB_2019 0x140689040 (BSFaceGenUtils::ClampCoord)

struct FloatVector_140689040
{
    float* first;
    float* last;
    float* end;
};

struct FR2MatrixVTC_140689040
{
    float FUN_140694af0() const;

    FloatVector_140689040 data;
    uint32_t nrows;
    uint32_t ncols;
};

void FUN_140689040(FR2MatrixVTC_140689040 (&arCoord)[2][2], float clampVal)
{
    for (uint32_t i = 0; i < 2; ++i)
    {
        for (uint32_t j = 0; j < 2; ++j)
        {
            uint32_t count = arCoord[i][j].nrows;
            if (count != 0)
            {
                float len = sqrtf(arCoord[i][j].FUN_140694af0() / static_cast<float>(count));
                if (len > clampVal)
                {
                    float* it = arCoord[i][j].data.first;
                    float* end = arCoord[i][j].data.last;
                    if (it != end)
                    {
                        float scale = clampVal / len;
                        do
                        {
                            *it *= scale;
                            ++it;
                        } while (it != end);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_140689040
