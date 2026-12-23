#include "f4_common.h"
typedef uint64_t vfunc_t(...);

class BSGameSound;
class BSISoundOutputModel;
void FUN_141ad3560(int64_t a1,uint8_t *a2);
class BSGameSound {
public:
    void SetVolume(float);
    void CalcInitialFrequency();
    void SetOutputModel(::BSISoundOutputModel const *);
};

bool FUN_1402cedc0(uint8_t *, uint8_t *);

inline bool bit_7(uint32_t f) { return (f >> 7) & 1; }

void FUN_141ad3560(int64_t a1,uint8_t *a2)
{
    uint32_t v1;
    float v2;
    float v3;

    v1 = *(uint32_t *)(a1 + 0x94);
    *(uint32_t *)(a2 + 0x98) = *(uint32_t *)(a2 + 0x98) & 0xfffffbff;
    *(uint32_t *)(a2 + 0x94) = v1;
    ((::BSGameSound *)(a2))->SetVolume(1.0f);
    *(uint64_t *)(a2 + 0x70) = *(uint64_t *)(a1 + 0x70);
    ((::BSGameSound *)(a2))->SetOutputModel((::BSISoundOutputModel const *)(*(uint8_t **)(a1 + 0x78)));
    if (*(int64_t *)(a2 + 0x80) != *(int64_t *)(a1 + 0x80)) {
        *(int64_t *)(a2 + 0x80) = *(int64_t *)(a1 + 0x80);
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)a2 + 200)))(a2);
    }
    *(uint16_t *)(a2 + 0xb4) = *(uint16_t *)(a1 + 0xb4);
    ((::BSGameSound *)(a2))->SetVolume(*(float *)(a2 + 0xa4));
    *(uint16_t *)(a2 + 0xb6) = *(uint16_t *)(a1 + 0xb6);
    ((::BSGameSound *)(a2))->SetVolume(*(float *)(a2 + 0xa4));
    *(uint16_t *)(a2 + 0xb8) = 10000;
    ((::BSGameSound *)(a2))->SetVolume(*(float *)(a2 + 0xa4));
    v3 = (float)*(uint8_t *)(a1 + 0xbc) * 0.01f;
    v2 = 2.0f;
    if ((v3 <= 2.0f) && (v2 = 0.1f, 0.1f <= v3)) {
        v2 = v3;
    }
    a2[0xbc] = ((uint8_t)((int64_t)(v2 * 100.0f)));
    if (bit_7(*(uint32_t *)(a2 + 0x98))) {
        ((::BSGameSound *)(a2))->CalcInitialFrequency();
        *(uint32_t *)(a2 + 0x98) = *(uint32_t *)(a2 + 0x98) | 0x8000;
    }
    a2[0xbd] = *(uint8_t *)(a1 + 0xbd);
    a2[0xbe] = *(uint8_t *)(a1 + 0xbe);
    FUN_1402cedc0 ((uint8_t *)(a1 + 8), (uint8_t *)(a2 + 8));
    if (((uint64_t)(uint32_t)(*(uint32_t *)(a2 + 0x50)) << 32 | (uint64_t)(uint32_t)(*(uint32_t *)(a2 + 0x48))) == ((uint64_t)(uint32_t)(*(uint32_t *)(a1 + 0x50)) << 32 | (uint64_t)(uint32_t)(*(uint32_t *)(a1 + 0x48)))) {
        *(uint32_t *)(a2 + 0x9c) = *(uint32_t *)(a1 + 0x9c);
        *(uint32_t *)(a2 + 0xa0) = *(uint32_t *)(a1 + 0xa0);
    }
    return;
}
