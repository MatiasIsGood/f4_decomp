// src/f4staging/f4blk_1427b0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1427b6750
namespace f4m_1427b6750 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct Scope1427b6750 {
    Scope1427b6750(uint32_t a_type) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_type; }
    ~Scope1427b6750() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

struct EntryDB1427b6750 {
    void* vtbl;
    uint8_t pad8[0xf8];
    void* root;
};

extern EntryDB1427b6750* DAT_145975e20;
extern uint32_t DAT_14671ed74;
extern char DAT_14671ed80[];
EntryDB1427b6750* FUN_1427b7bb0(void*);
void FUN_141b7d160(void** out, bool flag);
void FUN_141b7d350(uint32_t id, EntryDB1427b6750* db);

static inline void Help_1()
{
    if (!DAT_145975e20)
        DAT_145975e20 = FUN_1427b7bb0(DAT_14671ed80);
}

void FUN_1427b6750()
{
    Scope1427b6750 scope(9);
    void* root = 0;
    Help_1();
    FUN_141b7d160(&root, false);
    DAT_145975e20->root = root;
    FUN_141b7d350(DAT_14671ed74, DAT_145975e20);
}
}   // namespace f4m_1427b6750
