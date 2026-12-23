// src/f4staging/f4blk_141d50000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141d5a7b0
namespace f4m_141d5a7b0 {
// FUN_141d5a7b0: applies the same operation to two targets, each with its own pair of
// arguments.

void* FUN_141d598e0(void* a_target, void* a_first, void* a_second);

void* FUN_141d5a7b0(void* a_targetA, void* a_targetB, void* a_firstA, void* a_secondA, void* a_firstB,
                    void* a_secondB)
{
    FUN_141d598e0(a_targetA, a_firstA, a_secondA);
    return FUN_141d598e0(a_targetB, a_firstB, a_secondB);
}
}   // namespace f4m_141d5a7b0

// @f4 0x141d5a7f0
namespace f4m_141d5a7f0 {
void FUN_141d59fa0(unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_141d5a7f0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5)
{
	FUN_141d59fa0(auiArg0, auiArg2, auiArg3);
	FUN_141d59fa0(auiArg1, auiArg4, auiArg5);
}
}   // namespace f4m_141d5a7f0
