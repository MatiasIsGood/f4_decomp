// src/f4staging/f4blk_1421a0000_f_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421af3e0
namespace f4m_1421af3e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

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
    bool Unescape(char const * source, uint64_t length, String & output, bool decodeReserved);
};

bool FUN_1421af3e0(char const * source, uint64_t length, String & output, bool decodeReserved)
{
    Formatter formatter;
    return formatter.Unescape(source, length, output, decodeReserved);
}

}
}
}

}
}   // namespace f4m_1421af3e0

// @f4 0x1421af440
namespace f4m_1421af440 {
// src: PC_PDB_2019 0x1421af440
namespace Scaleform {
class String { public: void AppendString(char const* text, __int64 length); };
namespace GFx {
namespace ASUtils {

void Unescape(char const* psrc, unsigned __int64 length, String* punescapedStr)
{
    char buffer[255];
    char* write = buffer;
    char const* end = psrc + length;

    while (psrc < end) {
        int current = (unsigned char)*psrc++;
        if (write + 1 >= buffer + sizeof(buffer)) {
            *write = 0;
            punescapedStr->AppendString(buffer, -1);
            write = buffer;
        }
        if (current == '%') {
            unsigned int high = (unsigned char)psrc[0];
            if (high >= 'a' && high <= 'z') high -= 0x20;
            unsigned int low = (unsigned char)psrc[1];
            if (low >= 'a' && low <= 'z') low -= 0x20;
            psrc += 2;
            int ecx = (int)high - '0';
            if (ecx > 9) { int s = (int)high; s -= 0x37; high = (unsigned int)s; } else high = (unsigned int)ecx;
            int edx = (int)low - '0';
            if (edx > 9) { int s = (int)low; s -= 0x37; low = (unsigned int)s; } else low = (unsigned int)edx;
            if ((int)high >= 0x10 || (int)low >= 0x10) continue;
            *write = (char)(((int)high << 4) + (int)low);
        } else {
            *write = (char)current;
        }
        ++write;
    }
    *write = 0;
    punescapedStr->AppendString(buffer, -1);
}

} } }
}   // namespace f4m_1421af440
