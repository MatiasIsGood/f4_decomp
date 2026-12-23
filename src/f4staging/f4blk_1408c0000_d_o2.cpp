// src/f4staging/f4blk_1408c0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1408cd250
namespace f4m_1408cd250 {
// Same code as 0x14123bb80 (matched). Original name unknown.

struct UnkObject_1408cd250 {
    uint16_t unk00;
};

bool FUN_1408cd250(UnkObject_1408cd250* obj, uint16_t candidate)
{
    return obj->unk00 == candidate;
}
}   // namespace f4m_1408cd250
