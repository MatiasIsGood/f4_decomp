// src/f4staging/f4blk_142480000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14248ddb0
namespace f4m_14248ddb0 {
void FUN_14248d2e0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_14248ddb0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_14248d2e0(auiArg0, auiArg1, auiArg2, auiArg3, 0, 0);
}
}   // namespace f4m_14248ddb0

// @f4 0x14248ddd0
namespace f4m_14248ddd0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14248de30(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_14248ddd0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	unsigned int v0 = DAT_146a8c9c0;
	DAT_146a8c9c0 = 0x47;
	FUN_14248de30(auiArg0, auiArg1, auiArg2, auiArg3, auiArg4);
	DAT_146a8c9c0 = v0;
}
}   // namespace f4m_14248ddd0
