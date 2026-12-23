// src/f4staging/f4blk_141d70000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141d728a0
namespace f4m_141d728a0 {
// A four-float SIMD vector.  src: modding community (hkVector4)
class hkVector4 {
public:
    void set(float a, float b, float c, float d)
    {
        m_quad = _mm_setr_ps(a, b, c, d);
    }

    __m128 m_quad;
};

struct Unknown141d728a0Settings {
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
    float unk10;
};

struct Unknown141d728a0Entry {
    uint64_t unk00;
    uint64_t unk08;
    hkVector4 unk10;
    float unk20;
    float unk24;
    float unk28;
};

extern Unknown141d728a0Settings DAT_146542c00;
extern uint32_t DAT_146542bec;
extern Unknown141d728a0Entry** DAT_146542cb8;
extern float DAT_143851f30;

class Unknown141d728a0 {
public:
    void FUN_141d728a0(const Unknown141d728a0Settings* settings);
};

// Applies changed settings to every registered entry and remembers them.
void Unknown141d728a0::FUN_141d728a0(const Unknown141d728a0Settings* settings)
{
    if (DAT_146542c00.unk00 == settings->unk00 && DAT_146542c00.unk04 == settings->unk04 && DAT_146542c00.unk08 == settings->unk08 &&
        DAT_146542c00.unk0C == settings->unk0C && DAT_146542c00.unk10 == settings->unk10) {
        return;
    }
    for (uint32_t i = 0; i < DAT_146542bec; ++i) {
        if (DAT_146542cb8[i]) {
            DAT_146542cb8[i]->unk10.set(settings->unk00, settings->unk04, 0.0f, 0.0f);
            DAT_146542cb8[i]->unk20 = DAT_143851f30 * settings->unk08;
            DAT_146542cb8[i]->unk24 = DAT_143851f30 * settings->unk0C;
            DAT_146542cb8[i]->unk28 = settings->unk10;
        }
    }
    DAT_146542c00.unk00 = settings->unk00;
    DAT_146542c00.unk04 = settings->unk04;
    DAT_146542c00.unk08 = settings->unk08;
    DAT_146542c00.unk0C = settings->unk0C;
    DAT_146542c00.unk10 = settings->unk10;
}
}   // namespace f4m_141d728a0
