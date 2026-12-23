// src/f4staging/f4blk_141ed0000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141ede320
namespace f4m_141ede320 {
extern "C" {
const void* FUN_1419b65e0(const void*, const char*);
void* FUN_1414b01e0(void*, const char*);
extern __m128 DAT_143828470;
}

struct GetUpMod {
    uint8_t pad0[0x10];
    const void* bindingSet;
    uint8_t pad18[0x48];
    __m128 groundNormal;
    uint32_t pad70;
    float alignWithGroundDuration;
    int16_t rootBoneIndex;
    int16_t otherBoneIndex;
    int16_t anotherBoneIndex;
};

extern "C" bool FUN_141ede320(const GetUpMod* self, const void* character, void* errorOut) {
    const void* bs = self->bindingSet;
    bool hasRoot = (self->rootBoneIndex >= 0) || (bs && FUN_1419b65e0(bs, "rootBoneIndex") != 0);
    bool hasOther = (self->otherBoneIndex >= 0) || (bs && FUN_1419b65e0(bs, "otherBoneIndex") != 0);
    bool hasAnother = (self->anotherBoneIndex >= 0) || (bs && FUN_1419b65e0(bs, "anotherBoneIndex") != 0);

    if ((int)hasAnother + (int)hasOther + (int)hasRoot < 3) {
        FUN_1414b01e0(errorOut, "You must specify all three bone indices.");
        return false;
    }

    if (self->rootBoneIndex >= 0 && self->otherBoneIndex >= 0 && self->anotherBoneIndex >= 0) {
        if (self->rootBoneIndex == self->otherBoneIndex ||
            self->rootBoneIndex == self->anotherBoneIndex ||
            self->otherBoneIndex == self->anotherBoneIndex) {
            FUN_1414b01e0(errorOut, "You must specify unique bone indices for the pose matching bones.");
            return false;
        }
    }

    bool hasDur = (self->alignWithGroundDuration > 0.0f) || (bs && FUN_1419b65e0(bs, "alignWithGroundDuration") != 0);

    __m128 diff = _mm_sub_ps(self->groundNormal, DAT_143828470);
    __m128 absDiff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
    bool isZero = (_mm_movemask_ps(_mm_cmple_ps(absDiff, _mm_set1_ps(0.001f))) == 0xf);
    bool hasNormal = !isZero || (bs && FUN_1419b65e0(bs, "groundNormal") != 0);

    if (hasDur && !hasNormal) {
        FUN_1414b01e0(errorOut, "If m_alignWithGroundDuration is non-zero you should set m_groundNormal.");
        return false;
    }
    return true;
}
}   // namespace f4m_141ede320
