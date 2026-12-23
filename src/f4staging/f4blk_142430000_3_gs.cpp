// src/f4staging/f4blk_142430000_3_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142433730
namespace f4m_142433730 {
extern "C" float FUN_142936e34(float);

void* FUN_1421ad690(void* obj, const void* matrix);

namespace Scaleform
{
namespace Render
{

class Matrix2x4Float
{
public:
    Matrix2x4Float& AppendShearing(float sh, float sv);
};

}
}

// src: PC_PDB_2019 0x142433730
Scaleform::Render::Matrix2x4Float& Scaleform::Render::Matrix2x4Float::AppendShearing(float sh, float sv)
{
    float shear[8];
    shear[0] = 1.0f;
    shear[1] = FUN_142936e34(sv);
    shear[2] = 0.0f;
    shear[3] = 0.0f;
    shear[4] = FUN_142936e34(sh);
    shear[5] = 1.0f;
    shear[6] = 0.0f;
    shear[7] = 0.0f;
    return *(Scaleform::Render::Matrix2x4Float*)FUN_1421ad690(this, shear);
}
}   // namespace f4m_142433730
