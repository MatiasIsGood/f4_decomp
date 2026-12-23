// src/f4staging/f4blk_140d80000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140d8dd00
namespace f4m_140d8dd00 {
// A temporary description built from the source object, then applied to the target.
struct BuildData140d8dd00 {
    uint64_t storage[0x1c];
};

void FUN_140fbde20(BuildData140d8dd00* data);
void FUN_140fbe1d0(BuildData140d8dd00* data, void* source, void* target);
void FUN_140e006c0(void* target, BuildData140d8dd00* data);
void FUN_140fbdef0(BuildData140d8dd00* data);

// src: reasoned name (fills a temporary from the source and applies it to the target)
void ApplyBuildData(void* target, void* source)
{
    BuildData140d8dd00 data;
    FUN_140fbde20(&data);
    FUN_140fbe1d0(&data, source, target);
    FUN_140e006c0(target, &data);
    FUN_140fbdef0(&data);
}
}   // namespace f4m_140d8dd00
