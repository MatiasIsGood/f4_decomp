// src/f4staging/f4blk_142350000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142359d30
namespace f4m_142359d30 {
extern "C" int FUN_142355a60(void* self);
extern "C" bool FUN_142359910(void* self, const char* name);

extern "C" bool FUN_142359d30(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (*reinterpret_cast<int*>(p + 0x390) == 0) {
        *reinterpret_cast<int*>(p + 0x390) = FUN_142355a60(self);
    }
    if (p[0x1D0] != 0) {
        return FUN_142359910(self, "xml=http://www.w3.org/XML/1998/namespace");
    }
    return true;
}
}   // namespace f4m_142359d30
