// src/f4staging/f4blk_142440000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1424440e0
namespace f4m_1424440e0 {
void FUN_1424440e0(void* a1, const unsigned char** a2, const unsigned char* a3, unsigned char** a4, unsigned char* a5)
{
	const unsigned char* src = *a2;
	__int64 dstAvail = (a5 - *a4) & ~1LL;
	if (a3 - src > dstAvail)
	{
		if ((a3[-2] & 0xF8) == 0xD8)
		{
			a3 -= 2;
		}
	}

	while (src != a3)
	{
		unsigned char* dst = *a4;
		if (dst == a5)
		{
			break;
		}
		const unsigned char* p = *a2;
		unsigned short v = static_cast<unsigned short>((static_cast<unsigned short>(p[0]) << 8) | p[1]);
		*reinterpret_cast<unsigned short*>(dst) = v;
		*a4 += 2;
		*a2 += 2;
		src = *a2;
	}
}
}   // namespace f4m_1424440e0

// @f4 0x142444820
namespace f4m_142444820 {
extern "C" int FUN_142444820(const char* begin, const char* end, const char** out)
{
    if (end - begin < 0xC) {
        return -1;
    }

    const char* p = begin;
    const char* lit = "CDATA[";
    int i = 0;
    while (i < 6) {
        if (p[1] != 0) {
            *out = p;
            return 0;
        }
        if (p[0] != lit[i]) {
            *out = p;
            return 0;
        }
        ++i;
        p += 2;
    }

    *out = p;
    return 8;
}
}   // namespace f4m_142444820
