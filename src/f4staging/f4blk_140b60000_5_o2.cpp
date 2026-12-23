// src/f4staging/f4blk_140b60000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b65730
namespace f4m_140b65730 {

extern uint32_t DAT_145a67a2c;

void FUN_140b65330(const char*);

void FUN_140b65730()
{
    FUN_140b65330("$Waiting for data...");
    DAT_145a67a2c |= 2;
}
}   // namespace f4m_140b65730

// @f4 0x140b65b40
namespace f4m_140b65b40 {

extern uint32_t DAT_145a67a2c;

void FUN_140b65330(const char*);

void FUN_140b65b40()
{
    FUN_140b65330("$Waiting for data...");
    DAT_145a67a2c |= 2;
}
}   // namespace f4m_140b65b40
