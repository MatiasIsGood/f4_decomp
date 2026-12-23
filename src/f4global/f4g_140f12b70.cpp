#include "f4_common.h"
#include <intrin.h>
typedef uint64_t vfunc_t(...);

class ChunkedQueue140d52f40;
uint64_t FUN_140f12b70(uint64_t *a1,int64_t *a2);
class ChunkedQueue140d52f40 {
public:
    unsigned int * AddEntry_140d52f40();
};

extern uint32_t DAT_145aa4390;

uint64_t FUN_140f12b70(uint64_t *a1,int64_t *a2)
{
    int *v1;
    struct { uint32_t v; } w_v2;
    uint64_t *v3;
    uint32_t *v4;

    w_v2.v = *(uint32_t *)(*a2 + 0x10);
    if (w_v2.v != DAT_145aa4390) {
        v4 = ((::ChunkedQueue140d52f40 *)((uint8_t *)*a1))->AddEntry_140d52f40();
        if (v4 != (uint32_t *)0x0) {
            *v4 = w_v2.v;
        }
    }
    v3 = (uint64_t *)*a2;
    if (v3 != (uint64_t *)0x0) {
        v1 = (int *)(v3 + 1);
        if (_InterlockedDecrement((long *)&*v1) == 0) {
            (*(vfunc_t *)(*(vfunc_t **)*v3))(v3,1);
        }
    }
    return 1;
}
