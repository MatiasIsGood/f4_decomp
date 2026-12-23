// src/f4staging/f4blk_1421a0000_e_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421ae020
namespace f4m_1421ae020 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern unsigned int const DAT_14386c7c0[];

namespace Scaleform {

class String;

namespace GFx {
namespace ASUtils {
namespace AS3 {

class Formatter
{
    uint8_t unknown000[0x200];
    uint8_t * unknown200;
    Formatter * unknown208;
public:
    Formatter() : unknown200(unknown000 + 0x1FF), unknown208(this) {}
    void EscapeWithMask(char const * source, uint64_t length, String & output, unsigned int const * mask, bool encodeReserved);
};

void FUN_1421ae020(char const * source, uint64_t length, String & output, bool encodeReserved)
{
    Formatter formatter;
    formatter.EscapeWithMask(source, length, output, DAT_14386c7c0, encodeReserved);
}

}
}
}

}
}   // namespace f4m_1421ae020

// @f4 0x1421ae090
namespace f4m_1421ae090 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern unsigned int const DAT_14386c7d0[];

namespace Scaleform {

class String;

namespace GFx {
namespace ASUtils {
namespace AS3 {

class Formatter
{
    uint8_t unknown000[0x200];
    uint8_t * unknown200;
    Formatter * unknown208;
public:
    Formatter() : unknown200(unknown000 + 0x1FF), unknown208(this) {}
    void EscapeWithMask(char const * source, uint64_t length, String & output, unsigned int const * mask, bool encodeReserved);
};

void FUN_1421ae090(char const * source, uint64_t length, String & output, bool encodeReserved)
{
    Formatter formatter;
    formatter.EscapeWithMask(source, length, output, DAT_14386c7d0, encodeReserved);
}

}
}
}

}
}   // namespace f4m_1421ae090

// @f4 0x1421ae100
namespace f4m_1421ae100 {
// src: PC_PDB_2019 0x1421ae100

namespace Scaleform
{

class String;

namespace GFx
{
namespace ASUtils
{
namespace AS3
{

// Builds the escaped run in its own buffer before handing it over.
class Formatter
{
public:
    Formatter() : m_pEnd(m_buffer + sizeof(m_buffer) - 1), m_pBase(m_buffer) {}

    void EscapeWithMask(const char* psrc, unsigned __int64 length, Scaleform::String& escapedStr,
                        const unsigned int* mask, bool useUtf8);

    char m_buffer[0x200];  // 0x000: the escaped run is built here
    char* m_pEnd;          // 0x200: last byte of the buffer
    char* m_pBase;         // 0x208: first byte of the buffer
};

// The escape mask table the ASCII formatter uses.
extern const unsigned int DAT_14386c7b0[];

void EncodeVar(const char* psrc, unsigned __int64 length, Scaleform::String& escapedStr, bool useUtf8)
{
    Formatter f;
    f.EscapeWithMask(psrc, length, escapedStr, DAT_14386c7b0, useUtf8);
}

}  // namespace AS3
}  // namespace ASUtils
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1421ae100

// @f4 0x1421ae170
namespace f4m_1421ae170 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern unsigned int const DAT_14386c7a0[];

namespace Scaleform {

class String;

namespace GFx {
namespace ASUtils {
namespace AS3 {

class Formatter
{
    uint8_t unknown000[0x200];
    uint8_t * unknown200;
    Formatter * unknown208;
public:
    Formatter() : unknown200(unknown000 + 0x1FF), unknown208(this) {}
    void EscapeWithMask(char const * source, uint64_t length, String & output, unsigned int const * mask, bool encodeReserved);
};

void FUN_1421ae170(char const * source, uint64_t length, String & output, bool encodeReserved)
{
    Formatter formatter;
    formatter.EscapeWithMask(source, length, output, DAT_14386c7a0, encodeReserved);
}

}
}
}

}
}   // namespace f4m_1421ae170

// @f4 0x1421ae200
namespace f4m_1421ae200 {
// src: PC_PDB_2019 0x1421ae200
namespace Scaleform {
class String;
namespace GFx { namespace ASUtils { namespace AS3 {

class Formatter
{
public:
    Formatter() : pEnd(Buffer + sizeof(Buffer) - 1), pCur(Buffer) {}
    void EscapeWithMask(const char* psrc, unsigned __int64 length, String& escapedStr, const unsigned int* escapeMask, bool useUtf8);
    char Buffer[0x200];
    char* pEnd;
    char* pCur;
};

void EscapeWithMask(const char* psrc, unsigned __int64 length, String& escapedStr, const unsigned int* escapeMask, bool useUtf8)
{
    Formatter f;
    f.EscapeWithMask(psrc, length, escapedStr, escapeMask, useUtf8);
}

} } } }
}   // namespace f4m_1421ae200

// @f4 0x1421ae270
namespace f4m_1421ae270 {
namespace Scaleform {
struct String {
    void* pData;
    void AppendString(const char* pstr, int64_t len);
};

namespace GFx {
namespace ASUtils {

// src: PC_PDB_2019 0x1421ae270
void EscapeWithMask(const char* psrc, uint64_t length, String* pescapedStr, const uint32_t* escapeMask)
{
    char buf[256];
    char* pbuf = buf;
    for (uint32_t i = 0; i < length; i++) {
        int c = (uint8_t)psrc[i];
        if (pbuf + 4 >= buf + sizeof(buf) - 1) {
            *pbuf = 0;
            pescapedStr->AppendString(buf, -1);
            pbuf = buf;
        }
        if (c < 128 && (escapeMask[c / 32] & (1u << (c % 32)))) {
            *pbuf++ = (char)c;
        } else {
            int hi = c / 16;
            int lo = c % 16;
            *pbuf++ = '%';
            *pbuf++ = (char)(hi + (hi <= 9 ? '0' : 'A' - 10));
            *pbuf++ = (char)(lo + (lo <= 9 ? '0' : 'A' - 10));
        }
    }
    *pbuf = 0;
    pescapedStr->AppendString(buf, -1);
}

}
}
}
}   // namespace f4m_1421ae270
