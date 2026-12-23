// src/f4staging/f4blk_141a10000_3_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a13290
namespace f4m_141a13290 {
namespace hkbInternal
{
namespace hks
{
// hkbInternal::hks::as_lower (0x141a13270)
static char FUN_141a13270(char c)
{
    if (c >= 'A' && c <= 'Z')
        return c + ('a' - 'A');
    return c;
}

// src: PC_PDB_2019 0x141a13290
int same_char(char a, char b)
{
    if (FUN_141a13270(a) == FUN_141a13270(b))
        return 1;
    if (a == '\\' && b == '/')
        return 1;
    if (a == '/' && b == '\\')
        return 1;
    return 0;
}
}
}
}   // namespace f4m_141a13290
