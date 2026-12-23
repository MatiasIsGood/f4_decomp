// src/f4staging/f4blk_142350000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14235c0c0
namespace f4m_14235c0c0 {
char FUN_1423561d0(int64_t);
int FUN_14235b510(int64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, bool);

int FUN_14235c0c0(int64_t a1,uint64_t a2,uint64_t a3,uint64_t a4)
{
    char v1;
    struct { int v; } w_v2;

    w_v2.v = FUN_14235b510(a1,0,*(uint64_t *)(a1 + 0x120),a2,a3,a4, *(char *)(a1 + 900) == '\0');
    if ((w_v2.v == 0) && (v1 = FUN_1423561d0(a1), v1 == '\0')) {
        return 1;
    }
    return w_v2.v;
}
}   // namespace f4m_14235c0c0
