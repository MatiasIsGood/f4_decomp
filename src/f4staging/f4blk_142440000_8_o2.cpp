// src/f4staging/f4blk_142440000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1424480f0
namespace f4m_1424480f0 {
enum
{
    XML_TOK_PARTIAL = -1,
    XML_TOK_INVALID = 0,
    XML_TOK_CDATA_SECT_OPEN = 8
};

// src: expat 2.1.0 xmltok_impl.c (scanCdataSection for big-endian UTF-16, two bytes per character)
extern "C" int big2_scanCdataSection(const char* ptr, const char* end, const char** nextTokPtr)
{
    static const char CDATA_LSQB[] = { 'C', 'D', 'A', 'T', 'A', '[' };
    int i;
    // CDATA[
    if (end - ptr < 6 * 2)
        return XML_TOK_PARTIAL;
    for (i = 0; i < 6; i++, ptr += 2) {
        if (!(ptr[0] == 0 && ptr[1] == CDATA_LSQB[i])) {
            *nextTokPtr = ptr;
            return XML_TOK_INVALID;
        }
    }
    *nextTokPtr = ptr;
    return XML_TOK_CDATA_SECT_OPEN;
}
}   // namespace f4m_1424480f0
