// src/f4staging/f4blk_141c70000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c7fe60
namespace f4m_141c7fe60 {
// One entry of the particle data array of a NiPSysData object: six floats followed by two
// 16-bit values, laid out as the save/load code for the same array writes them.
// src: RTTI (the only caller is a NiPSysData virtual, which walks this array)
struct NiParticleInfo {
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    uint16_t unk18;
    uint16_t unk1a;
};

bool FUN_141c7fe60(const NiParticleInfo& lhs, const NiParticleInfo& rhs)
{
    return lhs.unk00 == rhs.unk00 && lhs.unk04 == rhs.unk04 && lhs.unk08 == rhs.unk08 &&
           lhs.unk0c == rhs.unk0c && lhs.unk10 == rhs.unk10 && lhs.unk14 == rhs.unk14 &&
           lhs.unk18 == rhs.unk18 && lhs.unk1a == rhs.unk1a;
}
}   // namespace f4m_141c7fe60
