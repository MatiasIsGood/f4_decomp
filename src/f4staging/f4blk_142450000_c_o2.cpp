// src/f4staging/f4blk_142450000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14245c1a0
namespace f4m_14245c1a0 {
void FUN_142461d90(void*, void*);
void FUN_14247ac50(void*);

void FUN_14245c1a0(void* object, void* object2)
{
    if (object != 0) {
        FUN_14247ac50(object);
        FUN_142461d90(object, object2);
    }
}
}   // namespace f4m_14245c1a0

// @f4 0x14245c1e0
namespace f4m_14245c1e0 {
struct Dummy
{
    int x;
};

void FUN_14247ac50(void*, Dummy);

void FUN_14245c1e0(void* obj, Dummy d)
{
    if (obj != 0)
    {
        FUN_14247ac50(obj, d);
    }
}
}   // namespace f4m_14245c1e0

// @f4 0x14245cfc0
namespace f4m_14245cfc0 {
void FUN_14245bc60(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_14245cfc0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_14245bc60(auiArg0, auiArg1, auiArg2, auiArg3, 0, 0, 0);
}
}   // namespace f4m_14245cfc0
