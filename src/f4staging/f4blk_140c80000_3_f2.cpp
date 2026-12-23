// src/f4staging/f4blk_140c80000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140c835e0
namespace f4m_140c835e0 {
extern "C" void* DAT_1458e2a30;
extern "C" int DAT_143787740;
extern "C" char DAT_140c83450;
extern "C" int FUN_14007bb40(const char* name);

extern "C" bool FUN_140c835e0(void* a, void* b, void* c, int* out)
{
    void* p = DAT_1458e2a30;
    if (0.0f == *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(p) + 0x84)) {
        return true;
    }
    int id = DAT_143787740;
    if (id == -1) {
        id = FUN_14007bb40(&DAT_140c83450);
        DAT_143787740 = id;
    }
    *out = id;
    return false;
}
}   // namespace f4m_140c835e0
