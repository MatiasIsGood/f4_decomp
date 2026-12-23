// src/f4staging/f4blk_142070000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142073a70
namespace f4m_142073a70 {
// The flag word and the low tag byte share their first bytes.
union Flags {
    uint64_t m_uAll;    // +0x00
    uint8_t m_ucLow;    // +0x00
};

// The object holding the flags and the validity mask.  src: reasoned name
struct Self {
    Flags m_kFlags;            // +0x00
    uint8_t m_pad08[8];
    uint8_t m_ucField10;       // +0x10
};

// Tells whether the flags describe a valid state.  src: reasoned name
//
// The early-false layout comes from returning true inside the nested checks
// and false at the end; the shared-byte union keeps the byte test, the qword
// test, and the shifted bit test in the game's order.
bool FUN_142073a70(Self* self)
{
    if ((self->m_ucField10 & 0x1f) != 0) {
        if (!(self->m_kFlags.m_ucLow & 1) ||
            (self->m_kFlags.m_uAll & ~1ULL) != 0) {
            uint8_t ucBit = (uint8_t)(self->m_kFlags.m_uAll >> 1) & 1;
            if (!ucBit || (self->m_kFlags.m_uAll & ~2ULL) != 0)
                return true;
        }
    }

    return false;
}
}   // namespace f4m_142073a70

// @f4 0x142073aa0
namespace f4m_142073aa0 {
extern char DAT_142c4bb83;

struct Holder_141b567d0 {
    const char* text;  // 00
};

// src: reasoned; the held text, or the shared empty string when it is null. Name unknown.
const char* FUN_142073aa0(const Holder_141b567d0* holder)
{
    const char* text = holder->text;
    return text ? text : &DAT_142c4bb83;
}
}   // namespace f4m_142073aa0

// @f4 0x142073ac0
namespace f4m_142073ac0 {
void FUN_1421b0770(void*, void*);

void* FUN_142073ac0(void* apArg1, void* apArg2)
{
    FUN_1421b0770(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142073ac0
