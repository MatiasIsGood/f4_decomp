// src/f4staging/f4blk_1404e0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1404eae70
namespace f4m_1404eae70 {
void FUN_1404eaed0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char, unsigned char);

void FUN_1404eae70(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_1404eaed0(auiArg0, auiArg1, auiArg2, auiArg3, 1, 0);
}
}   // namespace f4m_1404eae70

// @f4 0x1404eae90
namespace f4m_1404eae90 {
void FUN_1404eaed0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char, unsigned char);

void FUN_1404eae90(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_1404eaed0(auiArg0, auiArg1, auiArg2, auiArg3, 0, 0);
}
}   // namespace f4m_1404eae90

// @f4 0x1404eaeb0
namespace f4m_1404eaeb0 {
void FUN_1404eaed0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char, unsigned char);

void FUN_1404eaeb0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_1404eaed0(auiArg0, auiArg1, auiArg2, auiArg3, 0, 1);
}
}   // namespace f4m_1404eaeb0
