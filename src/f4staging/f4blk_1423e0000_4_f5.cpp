// src/f4staging/f4blk_1423e0000_4_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <ctype.h>

// @f4 0x1423e47e0
namespace f4m_1423e47e0 {
// Scaleform::Render::Text::SGMLParser<wchar_t>::ParseFloat
// src: PDB 1.10.155

bool FUN_1423e47e0(float* pvalue, const wchar_t* pstr, size_t len)
{
    if (!len)
        return false;

    const wchar_t* p = pstr;
    const wchar_t* end;
    end = pstr + len;

    double frac = 0.0;
    double value = 0.0;
    double sign = 1.;

    if (*p == L'-')
    {
        sign = -1.;
        p += 1u;
    }
    else if (*p == L'+')
    {
        ++p;
    }

    while (p < end)
    {
        if ((unsigned short)(*p - 0x2c) & 0xfffd)
        {
            if (!isdigit((unsigned short)*p))
                return false;
            value = value * 10. + (double)(*p - L'0');
            p += 1;
        }
        else
            break;
    }

    if (p < end && (*p == L',' || *p == L'.'))
    {
        p += 1;
        while (p < end)
        {
            if (!isdigit((unsigned short)*p))
                return false;
            frac = (frac + (*p - L'0')) * 0.1;
            ++p;
        }
        value += frac;
    }

    *pvalue = (float)(value * sign);
    return true;
}
}   // namespace f4m_1423e47e0
