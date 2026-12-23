// src/f4staging/f4blk_142b50000_b_o2_mnirefobjectdecref.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x142b5b2b0
#pragma push_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")
namespace f4m_142b5b2b0 {
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS

extern NiRefObject* DAT_1458def88;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void FUN_142b5b2b0()
{
    if (DAT_1458def88)
        DAT_1458def88->DecRefCount();
}
}   // namespace f4m_142b5b2b0
#pragma pop_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")
