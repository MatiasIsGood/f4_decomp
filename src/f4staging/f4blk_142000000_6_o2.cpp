// src/f4staging/f4blk_142000000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x142006f30
namespace f4m_142006f30 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkQuaternionf
{
    uint8_t unknown000[0x10];
    unsigned int isOk(float tolerance) const;
};

struct hkQTransformf
{
    hkQuaternionf rotation;
    __m128 translation;
};

extern float DAT_142c4b194;

bool FUN_142006f30(hkQTransformf const* object)
{
    __m128 ordered = _mm_cmpord_ps(object->translation, object->translation);
    int mask = _mm_movemask_ps(ordered);
    if ((mask & 7) == 7 && object->rotation.isOk(DAT_142c4b194))
        return true;
    return false;
}
}   // namespace f4m_142006f30
