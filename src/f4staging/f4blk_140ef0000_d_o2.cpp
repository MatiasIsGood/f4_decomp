// src/f4staging/f4blk_140ef0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140efd190
namespace f4m_140efd190 {
struct Obj {
    char m_pad_0x0[0xc78];
    char* m_value;
};

int FUN_140efd190(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x18) : 0; }
}   // namespace f4m_140efd190
