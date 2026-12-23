#include "f4_common.h"

class BSPathing;
class BSPathingAvoidNodeArray;
class BSPathingLocation;
class NiPoint3;
bool FUN_1407860f0(uint8_t *self,uint8_t *a1);
class BSPathing {
public:
    bool CheckSphere(::BSPathingLocation &, float, unsigned char) const;
    bool CheckSphereNoWater(::BSPathingLocation &, float, unsigned char) const;
};
class BSPathingAvoidNodeArray {
public:
    float GetCostForPoint(::NiPoint3 const &) const;
};

extern uint8_t * DAT_1458ceb18;
uint8_t FUN_142488e90(uint8_t *, uint8_t *);
void FUN_1424891c0(uint8_t *);

bool FUN_1407860f0(uint8_t *self,uint8_t *a1)
{
    bool v1;
    float v2;
    uint8_t s38[48];

    FUN_142488e90(s38,(uint8_t *)(a1 + 8));
    v1 = false;
    if (*(uint8_t **)(self + 0x198) != (uint8_t *)0x0) {
        v2 = ((::BSPathingAvoidNodeArray *)(*(uint8_t **)(self + 0x198)))->GetCostForPoint(*(::NiPoint3 const *)((uint8_t *)s38));
        if (0.0f < v2) goto LAB_1407861aa;
    }
    if (self[0x1a0] != (uint8_t)0x0) {
        v1 = ((::BSPathing *)(DAT_1458ceb18))->CheckSphere(*(::BSPathingLocation *)(s38), *(float *)(self + 0x178), (uint8_t)self[0x1a1]);
    }
    else {
        if ((*(uint8_t *)(*(int64_t *)(*(int64_t *)(a1 + 8) + 0x28) + 0x14 + (uint64_t)*(uint16_t *)(a1 + 0x10) * 0x18) & 4) == 0) {
            v1 = ((::BSPathing *)(DAT_1458ceb18))->CheckSphereNoWater(*(::BSPathingLocation *)(s38), *(float *)(self + 0x178), (uint8_t)self[0x1a1]) ;
            if (v1) {
                v1 = true;
                goto LAB_1407861aa;
            }
        }
        v1 = false;
    }
LAB_1407861aa:
    FUN_1424891c0(s38);
    return v1;
}
