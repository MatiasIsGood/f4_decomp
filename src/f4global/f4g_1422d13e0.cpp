#include "f4_common.h"
typedef uint64_t vfunc_t(...);

namespace Scaleform {
class Lock;
namespace Render {
class DICommandQueue;
}
}
bool FUN_1422d13e0(uint8_t *self,uint8_t *a1);
namespace Scaleform {
namespace Render {
class DICommandQueue {
    friend bool ::FUN_1422d13e0(uint8_t *self,uint8_t *a1);
protected:
    void * allocCommandFromPage(unsigned int, ::Scaleform::Lock *);
};
}
}

extern uint8_t DAT_142ee70c0;
uint8_t FUN_1422d56e0(uint8_t *, uint8_t *);

bool FUN_1422d13e0(uint8_t *self,uint8_t *a1)
{
    struct { uint8_t *v; } w_this_00;

    w_this_00.v = ((uint8_t *)(((::Scaleform::Render::DICommandQueue *)(self))->allocCommandFromPage(0x38, (::Scaleform::Lock *)((uint8_t *)(self + 0x70)))));
    if (w_this_00.v != (uint8_t *)0x0) {
        FUN_1422d56e0(w_this_00.v,(uint8_t *)a1);
        *(uint8_t ***)w_this_00.v = (uint8_t **)(&DAT_142ee70c0);
        if (*(int64_t **)(a1 + 0x30) != (int64_t *)0x0) {
            (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(a1 + 0x30) + 8)))(*(int64_t **)(a1 + 0x30));
        }
        *(uint64_t *)(w_this_00.v + 0x30) = *(uint64_t *)(a1 + 0x30);
        return true;
    }
    return false;
}
