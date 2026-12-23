// src/f4staging/f4blk_142280000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142286170
namespace f4m_142286170 {
struct Object_142289840;

struct FlagsObject_142286170
{
    uint8_t unk000[0x14b];   
    uint8_t flags;           
};
void FUN_1422861a0(Object_142289840*);

bool FUN_142286170(FlagsObject_142286170* object)
{
    if ((object->flags & 3) != 0)
    {
        FUN_1422861a0((Object_142289840*)object);
        object->flags &= 0xfc;
        return true;
    }
    return false;
}
}   // namespace f4m_142286170
