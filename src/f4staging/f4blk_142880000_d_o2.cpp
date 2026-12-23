// src/f4staging/f4blk_142880000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14288d0f0
namespace f4m_14288d0f0 {
class BSShaderMaterial;

class BSWaterShader {
public:
    virtual void RestoreMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSWaterShader::RestoreMaterial(const BSShaderMaterial* material)
{
}
}   // namespace f4m_14288d0f0
