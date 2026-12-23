// src/f4staging/f4blk_141620000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141620eb0
namespace f4m_141620eb0 {
struct Obj { char m_pad[1]; };
Obj* FUN_141620eb0(Obj* self) { return (Obj*)((char*)self + 0x360); }
}   // namespace f4m_141620eb0
