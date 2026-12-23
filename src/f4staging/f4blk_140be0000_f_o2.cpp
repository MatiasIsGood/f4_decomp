// src/f4staging/f4blk_140be0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140befce0
namespace f4m_140befce0 {
struct Object;

struct Object
{
    uint8_t pad0[0x1b0];
    unsigned char m8; // +0x8
};

void FUN_14128a520(void*);

void FUN_140befce0(Object* apArg1)
{
    FUN_14128a520(&apArg1->m8);
}
}   // namespace f4m_140befce0

// @f4 0x140befe30
namespace f4m_140befe30 {
void FUN_14020a7b0();

void FUN_140befe30(void)
{
    FUN_14020a7b0();
    return;
}
}   // namespace f4m_140befe30

// @f4 0x140befe40
namespace f4m_140befe40 {
struct Manager_140befe40
{
    char pad00[0x1e0];
    uint32_t count;                   // 0x1e0
};

extern Manager_140befe40* DAT_1458d0898;

void* FUN_14204c9f0();
bool FUN_142042160(Manager_140befe40* self, void* arg);

bool FUN_140befe40()
{
    Manager_140befe40* mgr = DAT_1458d0898;
    if (!(mgr->count > 0))
    {
        if (!FUN_142042160(mgr, FUN_14204c9f0()))
            return true;
    }
    return false;
}
}   // namespace f4m_140befe40
