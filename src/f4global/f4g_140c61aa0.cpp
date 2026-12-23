#include "f4_common.h"

class ActiveEffect;
class EffectSetting;
uint32_t FUN_140c61aa0(uint8_t *self, uint8_t *a1);
class ActiveEffect {
public:
    ::EffectSetting * QEffectSetting() const;
    float GetMagnitude() const;
};

extern uint8_t DAT_143786290;
extern uint8_t DAT_143786f28;

void FUN_140c61d70(uint8_t *);
uint64_t FUN_142936c62(int64_t, uint64_t, uint8_t * *, uint8_t * *, uint32_t);

inline bool bit_0x12(uint32_t f) { return (f >> 0x12) & 1; }

uint32_t FUN_140c61aa0(uint8_t *self, uint8_t *a1)
{
    uint8_t *v1;
    uint8_t *this_00;
    float v2;
    float v3;

    if (*(uint8_t **)a1 != (uint8_t *)0x0) {
        v1 = ((uint8_t *)(((::ActiveEffect *)(*(uint8_t **)a1))->QEffectSetting()));
        if ((*(int *)(v1 + 0xd0) == 0xc) && (!bit_0x12(*(uint32_t *)(*(int64_t *)a1 + 0x84)))) {
            this_00 = (uint8_t *) FUN_142936c62(*(int64_t *)a1,0,(uint8_t **)(&DAT_143786290), (uint8_t **)(&DAT_143786f28),0);
            if (*(uint8_t **)(self + 8) != (uint8_t *)0x0) {
                v2 = ((::ActiveEffect *)(*(uint8_t **)(self + 8)))->GetMagnitude();
                v3 = ((::ActiveEffect *)(this_00))->GetMagnitude();
                if (v3 <= v2) {
                    FUN_140c61d70((uint8_t *)this_00);
                    return 1;
                }
            }
            if (*(uint8_t **)(self + 8) != (uint8_t *)0x0) {
                FUN_140c61d70(*(uint8_t **)(self + 8));
            }
            *(uint8_t **)(self + 8) = this_00;
        }
    }
    return 1;
}
