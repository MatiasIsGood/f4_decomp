// src/f4staging/f4blk_140e40000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140e4a000
namespace f4m_140e4a000 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void FUN_140e4a000(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x578] = v; }
}   // namespace f4m_140e4a000
