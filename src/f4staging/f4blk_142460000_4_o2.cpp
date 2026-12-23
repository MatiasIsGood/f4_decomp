// src/f4staging/f4blk_142460000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142464d60
namespace f4m_142464d60 {
struct PngRowInfo
{
    uint32_t width;
    size_t rowBytes;
    uint8_t colorType;
    uint8_t bitDepth;
    uint8_t channels;
    uint8_t pixelDepth;
};

void FUN_142464d60(PngRowInfo* info, uint8_t* row)
{
    const uint8_t paletteColorType = 3;
    if (info->bitDepth == 8 && info->colorType != paletteColorType) {
        uint8_t* source = row + info->rowBytes;
        row = source + info->rowBytes;
        while (row > source) {
            row[-2] = row[-1] = *--source;
            row -= 2;
        }
        info->rowBytes *= 2;
        info->bitDepth = 16;
        info->pixelDepth = info->channels * 16;
    }
}
}   // namespace f4m_142464d60
