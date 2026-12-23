#include "f4_common.h"
typedef uint64_t vfunc_t(...);

namespace Scaleform {
namespace GFx {
class ASString;
namespace AS3 {
namespace Classes {
namespace fl_system {
class IME;
}
}
}
}
}
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Classes {
namespace fl_system {
class IME {
public:
    void conversionModeGet(::Scaleform::GFx::ASString & result);
};
}
}
}
}
}

uint8_t FUN_14210ec90(int64_t *);
void FUN_1421ab6f0(uint8_t *, char *);

// src: PC_PDB_2019 0x1422aaa30
void Scaleform::GFx::AS3::Classes::fl_system::IME::conversionModeGet(::Scaleform::GFx::ASString & result)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&result;
    int64_t v1;
    struct { int64_t *v; } w_v2;
    char *v3;

    v1 = *(int64_t *)(*(int64_t *)(*(int64_t *)(*(int64_t *)(self + 0x28) + 0x80) + 0x2d0) + 0x10);
    w_v2.v = (int64_t *)(*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)(v1 + 0x10) + 0x18)))(v1 + 0x10,0x1b);
    FUN_1421ab6f0(a1,"UNKNOWN");
    if (w_v2.v != (int64_t *)0x0) {
        v3 = (char *)(*(vfunc_t *)(*(vfunc_t **)(*w_v2.v + 0x38)))(w_v2.v);
        FUN_1421ab6f0(a1,v3);
        FUN_14210ec90(w_v2.v);
    }
    return;
}
