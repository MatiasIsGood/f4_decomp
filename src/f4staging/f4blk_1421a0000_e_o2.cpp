// src/f4staging/f4blk_1421a0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <string.h>

// @f4 0x1421ae1e0
namespace f4m_1421ae1e0 {
extern unsigned char DAT_142ec3e18[];
void FUN_1421ae270(void*, void*, void*, void*);

void FUN_1421ae1e0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_1421ae270(apArg1, apArg2, apArg3, DAT_142ec3e18);
}
}   // namespace f4m_1421ae1e0

// @f4 0x1421ae1f0
namespace f4m_1421ae1f0 {
extern unsigned char DAT_142ec3e28[];
void FUN_1421ae270(void*, void*, void*, void*);

void FUN_1421ae1f0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_1421ae270(apArg1, apArg2, apArg3, DAT_142ec3e28);
}
}   // namespace f4m_1421ae1f0

// @f4 0x1421ae3c0
namespace f4m_1421ae3c0 {
namespace Scaleform
{

class String
{
public:
    void AppendString(const char* str, __int64 length);
};

namespace UTF8Util
{
unsigned long DecodeNextChar_Advance0(const char** pstr);
}

namespace GFx { namespace ASUtils { namespace AS3 {

class Formatter
{
    char Buf[512];
    char* Endp;
    char* pBuf;

    void WriteHexWord(unsigned short value);

    inline void WriteHexDigit(unsigned char digit)
    {
        if (digit < 10)
            *pBuf++ = (char)(digit + '0');
        else
            *pBuf++ = (char)(digit + 'A' - 10);
    }

    inline void WriteHexByte(unsigned char byte)
    {
        WriteHexDigit(byte >> 4);
        WriteHexDigit(byte & 0xF);
    }

public:
    // src: PC_PDB_2019 0x1421ae3c0
    void EscapeWithMask(const char* psrc, unsigned __int64 length, Scaleform::String& escapedStr,
                        const unsigned int* escapeMask, bool useUtf8);
};

} } } } // namespace Scaleform::GFx::ASUtils::AS3

void Scaleform::GFx::ASUtils::AS3::Formatter::EscapeWithMask(const char* psrc, unsigned __int64 length,
                                                             Scaleform::String& escapedStr,
                                                             const unsigned int* escapeMask, bool useUtf8)
{
    const char* pend = psrc + length;
    pBuf = Buf;

    while (psrc < pend)
    {
        const char* pstart = psrc;
        int c = (int)Scaleform::UTF8Util::DecodeNextChar_Advance0(&psrc);

        if (pBuf + 7 >= Endp)
        {
            *pBuf = 0;
            escapedStr.AppendString(Buf, -1);
            pBuf = Buf;
        }

        if (c < 0x80 && (escapeMask[c / 32] & (1 << (c % 32))))
        {
            *pBuf++ = (char)c;
        }
        else if (c & 0xFF00)
        {
            if (!useUtf8)
            {
                *pBuf++ = '%';
                *pBuf++ = 'u';
                WriteHexWord((unsigned short)c);
            }
            else
            {
                while (pstart < psrc)
                {
                    *pBuf++ = '%';
                    WriteHexByte((unsigned char)*pstart);
                    ++pstart;
                }
            }
        }
        else
        {
            *pBuf++ = '%';
            WriteHexByte((unsigned char)c);
        }
    }

    *pBuf = 0;
    escapedStr.AppendString(Buf, -1);
}
}   // namespace f4m_1421ae3c0

// @f4 0x1421ae600
namespace f4m_1421ae600 {
// src: PC_PDB_2019 0x1421ae600
char const* FUN_1421ae600(long value, char* destStr, unsigned __int64 destStrSize)
{
    unsigned __int64 last = destStrSize - 1;
    char* result = destStr + last;
    *result = '\0';
    unsigned int count = 0;
    unsigned int magnitude = (unsigned int)abs((int)value);

    for (; count < last; ++count)
    {
        unsigned int quotient = magnitude / 10;
        *--result = (char)('0' + (magnitude - quotient * 10));
        magnitude = quotient;
        if (magnitude == 0) break;
    }

    if (count < last && value < 0)
    {
        *--result = '-';
        return result;
    }
    return result;
}
}   // namespace f4m_1421ae600

// @f4 0x1421ae690
namespace f4m_1421ae690 {
// src: PC_PDB_2019 0x1421ae690

extern char* FUN_1421ae600(unsigned int val, char* buf, unsigned long long size, int radix);

char* fn_1421ae690(unsigned int val, char* buf, unsigned long long size, int radix) {
    unsigned long long max_digits = size - 1;
    char* p = buf + max_digits;
    *p = 0;
    switch (radix) {
    case 2: {
        char* first_one = 0;
        unsigned int mask = 1;
        unsigned int bit = 0;
        do {
            if ((unsigned long long)bit >= max_digits) {
                break;
            }
            --p;
            if (val & mask) {
                *p = '1';
                first_one = p;
            } else {
                *p = '0';
            }
            mask += mask;
            if (mask == 0) {
                mask = 1;
            }
            ++bit;
        } while (bit < 32);
        if (first_one == 0) {
            return buf + size - 2;
        }
        return first_one;
    }
    case 8: {
        unsigned int i = 0;
        if (max_digits != 0) {
            do {
                unsigned char c = (unsigned char)val & 7;
                --p;
                val >>= 3;
                *p = (char)(c + '0');
                if (val == 0) {
                    return p;
                }
                ++i;
            } while ((unsigned long long)i < max_digits);
        }
        return p;
    }
    case 16: {
        unsigned int i = 0;
        if (max_digits != 0) {
            do {
                unsigned char c = (unsigned char)val & 0xf;
                --p;
                *p = (char)(c <= 9 ? c + '0' : c + 0x57);
                val >>= 4;
                if (val == 0) {
                    return p;
                }
                ++i;
            } while ((unsigned long long)i < max_digits);
        }
        return p;
    }
    default:
        return FUN_1421ae600(val, buf, size, radix);
    }
}
}   // namespace f4m_1421ae690

// @f4 0x1421ae800
namespace f4m_1421ae800 {
// src: reasoned: same bit-exact zero test as IsPOSITIVE_ZERO, against GFxNEGATIVE_ZERO_Bytes

namespace Scaleform { namespace GFx { namespace NumberUtil {
bool IsNEGATIVE_ZERO(double v);
}}}

extern const unsigned __int64 DAT_142ec3e08;

bool Scaleform::GFx::NumberUtil::IsNEGATIVE_ZERO(double v)
{
    return memcmp(&v, &DAT_142ec3e08, 8) == 0;
}
}   // namespace f4m_1421ae800

// @f4 0x1421ae820
namespace f4m_1421ae820 {
// src: PC_PDB_2019 0x1421ae820

namespace Scaleform { namespace GFx { namespace NumberUtil {
bool IsPOSITIVE_ZERO(double v);
}}}

extern const unsigned __int64 DAT_142ec3e10;

bool Scaleform::GFx::NumberUtil::IsPOSITIVE_ZERO(double v)
{
    return memcmp(&v, &DAT_142ec3e10, 8) == 0;
}
}   // namespace f4m_1421ae820

// @f4 0x1421ae840
namespace f4m_1421ae840 {
namespace Scaleform { namespace GFx { namespace ASUtils
{
    typedef unsigned long UInt32;

    // ECMAScript white space and line terminators, plus the Unicode space separators.
    // src: PC_PDB_2019 0x1421ae840
    bool IsWhiteSpace(UInt32 c)
    {
        return c == 0x0020
            || (c >= 0x0009 && c <= 0x000D)
            || (c >= 0x2000 && c <= 0x200B)
            || c == 0x2028
            || c == 0x2029
            || c == 0x205F
            || c == 0x3000;
    }
} } }
}   // namespace f4m_1421ae840

// @f4 0x1421ae880
namespace f4m_1421ae880 {
extern uint64_t DAT_142ec3e00;

double FUN_1421ae880()
{
    double result;
    memcpy(&result, &DAT_142ec3e00, sizeof(result));
    return result;
}
}   // namespace f4m_1421ae880

// @f4 0x1421ae8a0
namespace f4m_1421ae8a0 {
// The 8-byte word that holds the smallest finite number.
extern unsigned __int64 DAT_142ec3df8;

namespace Scaleform {
namespace GFx {
namespace NumberUtil {

double MIN_VALUE();

} // namespace NumberUtil
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1421ae8a0
double Scaleform::GFx::NumberUtil::MIN_VALUE()
{
    unsigned __int64 bits = DAT_142ec3df8;
    return *(double*)&bits;
}
}   // namespace f4m_1421ae8a0

// @f4 0x1421ae8c0
namespace f4m_1421ae8c0 {
namespace Scaleform
{
namespace GFx
{
// Number constants the script engine hands out.
class NumberUtil
{
public:
    static double FUN_1421ae8c0();
};
}
}

// Bit pattern of the constant.
extern const unsigned __int64 DAT_142ec3df0;

// src: PC_PDB_2019 0x1421ae8c0
double Scaleform::GFx::NumberUtil::FUN_1421ae8c0()
{
    union
    {
        unsigned __int64 bits;
        double value;
    } pun;
    pun.bits = DAT_142ec3df0;
    return pun.value;
}
}   // namespace f4m_1421ae8c0

// @f4 0x1421ae8e0
namespace f4m_1421ae8e0 {
// src: PC_PDB_2019 0x1421ae8e0

// The stored bit pattern of negative zero; going through the global keeps the sign bit from being
// folded away by the compiler.
extern unsigned __int64 DAT_142ec3e08;

namespace Scaleform
{
namespace GFx
{

class NumberUtil
{
public:
    static double NEGATIVE_ZERO();
};

}  // namespace GFx
}  // namespace Scaleform

double Scaleform::GFx::NumberUtil::NEGATIVE_ZERO()
{
    double v;
    memcpy(&v, &DAT_142ec3e08, sizeof(v));
    return v;
}
}   // namespace f4m_1421ae8e0

// @f4 0x1421ae900
namespace f4m_1421ae900 {
// The 8-byte word that holds positive infinity.
extern unsigned __int64 DAT_142ec3de0;

namespace Scaleform {
namespace GFx {
namespace NumberUtil {

double POSITIVE_INFINITY();

} // namespace NumberUtil
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1421ae900
double Scaleform::GFx::NumberUtil::POSITIVE_INFINITY()
{
    unsigned __int64 bits = DAT_142ec3de0;
    return *(double*)&bits;
}
}   // namespace f4m_1421ae900

// @f4 0x1421ae920
namespace f4m_1421ae920 {
namespace Scaleform
{
namespace GFx
{
// Number constants the script engine hands out.
class NumberUtil
{
public:
    static double POSITIVE_INFINITY();
};
}
}

// Bit pattern of the constant.
extern const unsigned __int64 DAT_142ec3de8;

// src: PC_PDB_2019 0x1421ae920
double Scaleform::GFx::NumberUtil::POSITIVE_INFINITY()
{
    union
    {
        unsigned __int64 bits;
        double value;
    } pun;
    pun.bits = DAT_142ec3de8;
    return pun.value;
}
}   // namespace f4m_1421ae920

// @f4 0x1421ae940
namespace f4m_1421ae940 {
// src: PC_PDB_2019 0x1421ae940

// The stored bit pattern of positive zero; going through the global keeps the compiler from folding
// the constant away.
extern unsigned __int64 DAT_142ec3e10;

namespace Scaleform
{
namespace GFx
{

class NumberUtil
{
public:
    static double POSITIVE_ZERO();
};

}  // namespace GFx
}  // namespace Scaleform

double Scaleform::GFx::NumberUtil::POSITIVE_ZERO()
{
    double v;
    memcpy(&v, &DAT_142ec3e10, sizeof(v));
    return v;
}
}   // namespace f4m_1421ae940

// @f4 0x1421ae960
namespace f4m_1421ae960 {
// src: PC_PDB_2019 0x1421ae960

namespace Scaleform
{
    namespace GFx
    {
        namespace ASUtils
        {
            namespace AS3
            {
                class Formatter
                {
                private:
                    unsigned short ReadHex(const char*& pStr, const char* end, unsigned char max_chars);
                };
            }
        }
    }
}

unsigned short Scaleform::GFx::ASUtils::AS3::Formatter::ReadHex(const char*& pStr, const char* end, unsigned char max_chars)
{
    const char* start = pStr;
    unsigned short value = 0;

    for (int i = 0; i < max_chars; ++i)
    {
        const char* p = pStr;
        if (p >= end)
            break;

        char c = *p;
        if (!((c >= '0' && c <= '9') || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f')))
            break;

        pStr = p + 1;

        unsigned char digit;
        if (c >= '0' && c <= '9')
            digit = c - '0';
        else if (c >= 'A' && c <= 'F')
            digit = c - 'A' + 10;
        else if (c >= 'a' && c <= 'f')
            digit = c - 'a' + 10;
        else
            digit = 0;

        value <<= 4;
        value |= digit;
    }

    if (pStr - start < max_chars)
        pStr = start;

    return value;
}
}   // namespace f4m_1421ae960

// @f4 0x1421aea50
namespace f4m_1421aea50 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{

int FUN_1421aea50(int c)
{
    return ((uint32_t)c - 0x61 <= 0x19) ? (c - 0x20) : c;
}

}
}   // namespace f4m_1421aea50

// @f4 0x1421aea60
namespace f4m_1421aea60 {
namespace Scaleform {

class String
{
public:
    struct DataDesc;
    DataDesc* pData;

    unsigned __int64 GetLength() const;
    unsigned long GetCharAt(unsigned __int64 index) const;
};

namespace GFx {
namespace ASUtils {

// src: PC_PDB_2019 0x1421aea60
unsigned long SkipWhiteSpace(String const& str)
{
    unsigned long i = 0;
    unsigned int len = (unsigned int)str.GetLength();
    if (len > 0)
    {
        unsigned __int64 const mask = 0x30000000fffULL;
        while (i < len)
        {
            unsigned long c = str.GetCharAt(i);
            if (c == 0x20 || (unsigned long)(c - 9) <= 4) ;
            else {
                unsigned long idx = c - 0x2000;
                if (idx <= 0x29 && (mask & (1ULL << idx))) ;
                else if (c == 0x205f) ;
                else if (c != 0x3000) break;
            }
            ++i;
        }
    }
    return i;
}

} // namespace ASUtils
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421aea60

// @f4 0x1421aeb00
namespace f4m_1421aeb00 {
// ?DecodeNextChar_Advance0@UTF8Util@Scaleform@@YAKPEAPEBD@Z
extern "C" unsigned long FUN_14211cf90(char const** p);

namespace Scaleform {
namespace GFx {
namespace ASUtils {

// src: PC_PDB_2019 0x1421aeb00
char const* SkipWhiteSpace(char const* str, unsigned __int64 len)
{
    char const* end = str + len;
    char const* result = str;
    while (str < end)
    {
        unsigned long c = FUN_14211cf90(&str);
        if (c == 0x20 || (unsigned long)(c - 9) <= 4) ;
        else {
            unsigned long idx = c - 0x2000;
            if (idx <= 0x29 && (0x30000000fffULL & (1ULL << idx))) ;
            else if (c == 0x205f) ;
            else if (c != 0x3000) break;
        }
        result = str;
    }
    return result;
}

} // namespace ASUtils
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421aeb00
