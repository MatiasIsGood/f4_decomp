// src/f4staging/f4blk_142440000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142440140
namespace f4m_142440140 {
// Reverses the byte order of a 16-bit value when size is 2, and of a 32-bit value otherwise.  src: reasoned name
unsigned int SwapByteOrder(unsigned int value, int size)
{
    if (size == 2) {
        return (value >> 8 & 0xFF) | (value & 0xFF) << 8;
    }
    return ((value & 0xFF0000 | value >> 16) >> 8) | ((value & 0xFF00 | value << 16) << 8);
}
}   // namespace f4m_142440140

// @f4 0x1424402d0
namespace f4m_1424402d0 {
// Reports that no special handling is requested.
int FUN_1424402d0()
{
    return 0;
}
}   // namespace f4m_1424402d0

// @f4 0x1424402e0
namespace f4m_1424402e0 {
struct GlobalDataTable
{
    uint8_t unknown000[0x3027960];
    uint32_t unknown3027960[0x180];
    uint8_t unknown3027f60[8];
};

extern GlobalDataTable DAT_140000000;

uint32_t FUN_1424402e0(void* object, const uint8_t* source)
{
    GlobalDataTable* table = &DAT_140000000;
    uint64_t first = source[0];
    uint32_t second = source[1];
    uint32_t shift = second & 0x1f;
    uint64_t low = first & 3;
    uint64_t group = (uint32_t)(first >> 2) & 7;
    uint64_t mapped = table->unknown3027f60[group];
    uint64_t row = low + mapped * 4;
    int high = (second >> 5) & 1;
    uint64_t index = (int64_t)high + row * 2;
    uint32_t value = table->unknown3027960[index];
    return value & (1u << shift);
}
}   // namespace f4m_1424402e0

// @f4 0x142440330
namespace f4m_142440330 {
// src: expat 2.1.0 xmltok.c (the version string "expat_2.1.0" is in the executable).
// The UTF-8 name tables live at fixed addresses in the image:
// DAT_143027f60 is namePages (256 bytes of page indices) and DAT_143027960 is namingBitmap.

extern const unsigned char DAT_143027f60[];
extern const int DAT_143027960[];

struct ENCODING;

int utf8_isName3(const ENCODING *enc, const char *p)
{
  const unsigned char *byte = (const unsigned char *)p;
  return DAT_143027960[(DAT_143027f60[((byte[0] & 0xF) << 4) + ((byte[1] >> 2) & 0xF)] << 3) + ((byte[1] & 3) << 1) + ((byte[2] >> 5) & 1)] & (1 << (byte[2] & 0x1F));
}
}   // namespace f4m_142440330

// @f4 0x1424403a0
namespace f4m_1424403a0 {
extern "C" uint8_t DAT_140000000;

uint32_t FUN_1424403a0(const void* unused, const uint8_t* input)
{
    const uint8_t* image = &DAT_140000000;
    uint64_t low = input[0];
    uint32_t high = input[1];
    uint32_t lowBits = static_cast<uint32_t>(low) & 3;
    uint32_t lookup = image[((low >> 2) & 7) + 0x3027e60];
    uint64_t base = lowBits + static_cast<uint64_t>(lookup) * 4;
    uint32_t bitIndex = high & 0x1f;
    int64_t extra = static_cast<int64_t>(static_cast<int32_t>(high >> 5) & 1);
    uint64_t index = static_cast<uint64_t>(extra) + base * 2;
    uint32_t flags = *reinterpret_cast<const uint32_t*>(image + 0x3027960 + index * 4);
    uint32_t mask = 1u << bitIndex;
    return flags & mask;
}
}   // namespace f4m_1424403a0

// @f4 0x1424403f0
namespace f4m_1424403f0 {
struct encoding;
extern const unsigned char DAT_143027e60[]; /* nmstrtPages */
extern const unsigned DAT_143027960[];      /* namingBitmap */

/* src: Expat 2.1.0 xmltok.c, UTF8_GET_NAMING3 */
int utf8_isNmstrt3(const struct encoding* enc, const char* p)
{
    const unsigned char* bytes = (const unsigned char*)p;
    return DAT_143027960[(DAT_143027e60[((bytes[0] & 0xF) << 4)
                                       + ((bytes[1] >> 2) & 0xF)] << 3)
                         + ((bytes[1] & 3) << 1) + ((bytes[2] >> 5) & 1)]
           & (1 << (bytes[2] & 0x1F));
}
}   // namespace f4m_1424403f0

// @f4 0x142440460
namespace f4m_142440460 {
// Reasoned: 0 for the start of a valid two-byte UTF-8 sequence, else 1 (the decoder itself is not used).
struct FUN_142440460_Decoder
{
    int32_t FUN_142440460(const uint8_t* text) const;
};

int32_t FUN_142440460_Decoder::FUN_142440460(const uint8_t* text) const
{
    if (text[0] < 0xc2 || (int8_t)text[1] >= 0 || (text[1] & 0xc0) == 0xc0)
        return 1;
    return 0;
}
}   // namespace f4m_142440460

// @f4 0x142440500
namespace f4m_142440500 {
// Validates the three trail bytes of a four-byte UTF-8 character.
// Returns 1 when the four bytes are a malformed sequence, 0 when they are well formed.
int FUN_142440500(void* owner, const unsigned char* text)
{
    if ((text[3] & 0x80) == 0 || (text[3] & 0xC0) == 0xC0)
        return 1;
    if ((text[2] & 0x80) == 0 || (text[2] & 0xC0) == 0xC0)
        return 1;

    if (text[0] == 0xF0)
    {
        if (text[1] < 0x90 || (text[1] & 0xC0) == 0xC0)
            return 1;
    }
    else
    {
        if ((text[1] & 0x80) == 0)
            return 1;

        int invalid;
        if (text[0] == 0xF4)
            invalid = text[1] > 0x8F;
        else
            invalid = (text[1] & 0xC0) == 0xC0;

        if (invalid)
            return 1;
    }
    return 0;
}
}   // namespace f4m_142440500

// @f4 0x142440800
#pragma push_macro("XML_TOK_PI")
#pragma push_macro("XML_TOK_XML_DECL")
namespace f4m_142440800 {
#define XML_TOK_PI 11
#define XML_TOK_XML_DECL 12

// src: expat xmltok_impl.c PREFIX(checkPiTarget)
int checkPiTarget(const char *ptr, const char *end, int *tokPtr)
{
    int upper = 0;
    *tokPtr = XML_TOK_PI;
    if (end - ptr != 3)
        return 1;
    switch (*ptr) {
    case 'x':
        break;
    case 'X':
        upper = 1;
        break;
    default:
        return 1;
    }
    ptr++;
    switch (*ptr) {
    case 'm':
        break;
    case 'M':
        upper = 1;
        break;
    default:
        return 1;
    }
    ptr++;
    switch (*ptr) {
    case 'l':
        break;
    case 'L':
        upper = 1;
        break;
    default:
        return 1;
    }
    if (upper)
        return 0;
    *tokPtr = XML_TOK_XML_DECL;
    return 1;
}
}   // namespace f4m_142440800
#pragma pop_macro("XML_TOK_PI")
#pragma pop_macro("XML_TOK_XML_DECL")

// @f4 0x142440c50
namespace f4m_142440c50 {
int FUN_142440c50(const char* rcx, const char* __restrict rdx, const char** r8)
{
    int ret_p2;
    {
      if ((rdx - rcx) < 0x6) {
          { ret_p2 = -1; goto exit_p2; }
      }
    }

    const char* start;
    start = rcx;
    for (int i = 0; 6 > i; ++i) {
        if (*start != ("CDATA[")[i]) {
            *r8 = start;
            { ret_p2 = 0; goto exit_p2; }
        } else {
          ++start;
        }
    }

    *r8 = start;
    ret_p2 = 8;
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_142440c50
