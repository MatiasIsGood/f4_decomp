// src/f4staging/f4blk_140fe0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140fe3670
namespace f4m_140fe3670 {
extern float DAT_1438487e0;
extern float DAT_1438487e4;
extern float DAT_1438487e8;

struct Object2_140fe3670 {
    float x;
    float y;
    float z;
};

struct Reference_140fe3670 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* source;
};

struct Effect_140fe3670 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    __m128 offset;
};

struct Object_140fe3670 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    Reference_140fe3670* reference;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    Effect_140fe3670* effect;
};

Object2_140fe3670* FUN_1404a51e0(void* source, Object2_140fe3670* temp);
extern "C" float FUN_140d896e0(Effect_140fe3670* effect);

void FUN_140fe3670(Object_140fe3670* object, Object2_140fe3670* out)
{
    Reference_140fe3670* reference = object->reference;
    out->x = DAT_1438487e0;
    out->y = DAT_1438487e4;
    out->z = DAT_1438487e8;

    if (reference->source != 0) {
        Object2_140fe3670 temp;
        Object2_140fe3670* result = FUN_1404a51e0(reference->source, &temp);
        *out = *result;
    }

    if (DAT_1438487e0 != out->x || DAT_1438487e4 != out->y || DAT_1438487e8 != out->z)
        return;

    if (object->effect != 0) {
        float offsetDelta = FUN_140d896e0(object->effect);
        Effect_140fe3670* effect = object->effect;
        __m128 addend;
        addend.m128_f32[0] = 0.0f;
        addend.m128_f32[1] = 0.0f;
        addend.m128_f32[2] = offsetDelta;
        __m128 sum = _mm_add_ps(effect->offset, addend);
        out->x = sum.m128_f32[0];
        out->y = sum.m128_f32[1];
        out->z = sum.m128_f32[2];
    }
}
}   // namespace f4m_140fe3670

// @f4 0x140fe39f0
namespace f4m_140fe39f0 {
class BSTimer
{
public:
    void SetGlobalTimeMultiplier(float afMult, bool abReset);
};

extern BSTimer DAT_145b5b6c0;

struct VATS
{
    uint8_t padding[0x84];
    float magicTimeSlowdown;
    float magicPlayerSlowdown;

    void SetMagicTimeSlowdown(float afTimeMult, float afPlayerMult);
};

extern float DAT_142c48d60;

// src: PC_PDB_2019 0x140fe39f0
void VATS::SetMagicTimeSlowdown(float afTimeMult, float afPlayerMult)
{
    if (afTimeMult > 0.0f)
    {
        DAT_145b5b6c0.SetGlobalTimeMultiplier(afTimeMult, false);
        magicTimeSlowdown = afTimeMult;
        magicPlayerSlowdown = afPlayerMult;
        return;
    }

    if (magicTimeSlowdown > 0.0f)
    {
        DAT_145b5b6c0.SetGlobalTimeMultiplier(DAT_142c48d60, false);
        magicTimeSlowdown = afTimeMult;
        magicPlayerSlowdown = afPlayerMult;
        return;
    }

    magicTimeSlowdown = afTimeMult;
    magicPlayerSlowdown = afPlayerMult;
}
}   // namespace f4m_140fe39f0
