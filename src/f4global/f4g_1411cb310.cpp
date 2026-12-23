#include "f4_common.h"

class CombatEventSource;
class CombatPtr;
void FUN_1411cb310(uint8_t *self);
class CombatEventSource {
    friend void ::FUN_1411cb310(uint8_t *self);
protected:
    void Unregister(unsigned int, ::CombatPtr const &);
};

extern uint32_t DAT_145a594e4;
extern __declspec(thread) int64_t DAT_146a8c8f0;

uint64_t FUN_1409b3c00(uint8_t *, int64_t, uint8_t *);

void FUN_1411cb310(uint8_t *self)
{
    int64_t v1;
    uint8_t *this_00;
    uint8_t *v2;
    uint8_t *v3;
    uint8_t s18 [16];

    v1 = DAT_146a8c8f0;
    if (self != (uint8_t *) 0x0) {
        v3 = self + -2;
    }
    else {
        v3 = (uint8_t *) 0x0;
    }
    this_00 = *(uint8_t **)(*(int64_t *)(v1 + 0x158) + 0x68);
    v2 = (uint8_t *)FUN_1409b3c00(s18,v1,v3);
    ((::CombatEventSource *)(this_00))->Unregister(DAT_145a594e4, *(::CombatPtr const *)(v2));
    return;
}
