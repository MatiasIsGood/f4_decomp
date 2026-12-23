// src/f4staging/f4blk_141180000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14118f010
namespace f4m_14118f010 {

typedef bool (*FUN_14118f010_Test)(unsigned char* item, unsigned char* other);

extern FUN_14118f010_Test** DAT_145a5cf50;

int FUN_14118f010(unsigned char** owner, unsigned char* item)
{
    if (item[3] & 0x80)
    {
        unsigned char* other = *owner;
        bool result = DAT_145a5cf50[item[2]][other[2]](item, other);
        if (result != (unsigned char)(item[3] & 1))
            return 0;
    }
    return 1;
}
}   // namespace f4m_14118f010
