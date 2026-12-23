// src/f4staging/f4blk_141890000_6_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141896790
namespace f4m_141896790 {
// src: PC_PDB_2019 0x141896790
// src: Havok 2014.1.0 (Source/Common/Base/Container/String/hkUtf8.h:13-124)

typedef unsigned char hkUint8;
typedef unsigned int hkUint32;

namespace hkUtf8
{
    typedef hkUint32 CodePoint;

    class Iterator
    {
    public:
        Iterator(const char* s)
            : m_utf8(reinterpret_cast<const hkUint8*>(s))
            , m_current(CodePoint(-1))
        {
        }

        CodePoint current() { return m_current; }
        bool advance(int* lenOut = 0);

    private:
        const hkUint8* m_utf8;
        CodePoint m_current;
    };
}

static inline bool isSingleByte(hkUint8 c)
{
    return (c & 0x80) == 0;
}

static bool FUN_1418968f0(hkUint8 c, hkUtf8::CodePoint& out)
{
    if ((c & 0xe0) == 0xc0)
    {
        out = c & ~0xe0;
        return true;
    }
    return false;
}

static bool FUN_141896910(hkUint8 c, hkUtf8::CodePoint& out)
{
    if ((c & 0xf0) == 0xe0)
    {
        out = c & ~0xf0;
        return true;
    }
    return false;
}

static bool FUN_141896930(hkUint8 c, hkUtf8::CodePoint& out)
{
    if ((c & 0xf8) == 0xf0)
    {
        out = c & ~0xf8;
        return true;
    }
    return false;
}

static bool FUN_141896950(hkUint8 c, hkUtf8::CodePoint& out)
{
    if ((c & 0xfc) == 0xf8)
    {
        out = c & ~0xfc;
        return true;
    }
    return false;
}

static bool FUN_141896970(hkUint8 c, hkUtf8::CodePoint& out)
{
    if ((c & 0xfe) == 0xfc)
    {
        out = c & ~0xfe;
        return true;
    }
    return false;
}

bool hkUtf8::Iterator::advance(int* lenOut)
{
    if (m_utf8 == 0 || *m_utf8 == 0)
    {
        m_current = CodePoint(-1);
        return false;
    }

    hkUint8 c = *m_utf8;
    CodePoint cp = 0xfffd;
    int len = 1;

    if (isSingleByte(c))
    {
        cp = c;
    }
    else if ((c & 0xc0) == 0xc0)
    {
        if (FUN_1418968f0(c, cp))
        {
            len = 2;
        }
        else if (FUN_141896910(c, cp))
        {
            len = 3;
        }
        else if (FUN_141896930(c, cp))
        {
            len = 4;
        }
        else if (FUN_141896950(c, cp))
        {
            len = 5;
        }
        else if (FUN_141896970(c, cp))
        {
            len = 6;
        }

        for (int i = 1; i < len; ++i)
        {
            hkUint8 ci = m_utf8[i];
            if ((ci & 0xc0) == 0x80)
            {
                cp = (cp << 6) | (ci & 0x3f);
            }
            else
            {
                cp = 0xfffd;
                len = i;
                break;
            }
        }
    }

    if (lenOut != 0)
    {
        *lenOut = len;
    }
    m_current = cp;
    m_utf8 += len;
    return true;
}
}   // namespace f4m_141896790
