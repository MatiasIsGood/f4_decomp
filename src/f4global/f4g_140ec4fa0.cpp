#include "f4_common.h"
#include <intrin.h>
typedef uint64_t vfunc_t(...);

class Actor;
class MovementControllerNPC;
uint64_t FUN_140ec4fa0(uint64_t a1,uint8_t *a2);
class Actor {
public:
    bool MoveToSafePoint(bool);
};
class MovementControllerNPC {
public:
    bool GetControlsDriven() const;
};

uint8_t * FUN_140dadbf0(uint8_t *);

uint64_t FUN_140ec4fa0(uint64_t a1,uint8_t *a2)
{
    uint8_t *v1;
    uint8_t *self;
    bool v2;
    uint8_t *v3;

    v3 = FUN_140dadbf0(a2);
    self = *(uint8_t **)v3;
    if (self != (uint8_t *)0x0) {
        _InterlockedIncrement((long *)&*(int *)(self + 8));
        if (self > 0) {
            v2 = ((::MovementControllerNPC *)(self))->GetControlsDriven();
            if (v2) goto LAB_140ec4fdc;
        }
    }
    ((::Actor *)(a2))->MoveToSafePoint(false);
LAB_140ec4fdc:
    if (self != (uint8_t *)0x0) {
        v1 = self + 8;
        if (_InterlockedDecrement((long *)&*(int *)v1) == 0) {
            (*(vfunc_t *)**(uint64_t **)self)(self,1);
        }
    }
    return 1;
}
