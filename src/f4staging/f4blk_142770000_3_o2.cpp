// src/f4staging/f4blk_142770000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1427735b0
namespace f4m_1427735b0 {
struct Descriptor_1427735b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk30;
    uint64_t unk28;
    uint32_t unk38;
    uint8_t bitCount;
    uint8_t unk3d;
    uint16_t unk3e;
    uint64_t unk40;
    uint64_t* table;
};

struct BitCursor_1427735b0
{
    uint64_t* words;
    uint64_t bitPos;
};

// src: PC_PDB_2019 0x1427735b0
void FUN_1427735b0(Descriptor_1427735b0* descriptor, BitCursor_1427735b0* cursor)
{
    uint64_t bitCount = (&descriptor->bitCount)[0];
    uint64_t bitPos = cursor->bitPos;
    uint64_t* words;
    words = (&cursor->words)[0];
    uint64_t end = bitPos + bitCount;
    uint64_t value = *(words + 0) >> bitPos;

    if (end > 0x40)
    {
        uint64_t highShift = 0x40 - bitPos;
        value += words[1] << highShift;
    }

    cursor->bitPos = end & 0x3f;
    cursor->words = words + (end >> 6);

    uint64_t mask = (1ULL << bitCount) - 1;
    uint64_t selected = value & mask;
    uint64_t* __restrict entry = (descriptor->table) + (selected >> 6);
    BitCursor_1427735b0 result;
    result.words = entry;
    result.bitPos = 0x3f & selected;
    *cursor = result;
}
}   // namespace f4m_1427735b0
