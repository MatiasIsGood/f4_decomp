// src/f4staging/f4blk_141c40000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c47d90
namespace f4m_141c47d90 {
bool FUN_141b94a90(void* self, void* other);

struct BSAnimNote_141c47d90
{
    char pad[0x10];
    int type;
    float time;

    bool FUN_141c47d90(BSAnimNote_141c47d90* other);
};

bool BSAnimNote_141c47d90::FUN_141c47d90(BSAnimNote_141c47d90* other)
{
    if (FUN_141b94a90(this, other) && type == other->type && time == other->time)
        return true;
    return false;
}
}   // namespace f4m_141c47d90
