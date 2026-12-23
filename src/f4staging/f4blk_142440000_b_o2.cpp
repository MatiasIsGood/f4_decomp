// src/f4staging/f4blk_142440000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14244b0c0
namespace f4m_14244b0c0 {
int FUN_14244b0c0(void* unused, const uint8_t* cur, const uint8_t* end, const char* text)
{
    while (*text) {
        if (cur == end || cur[0] != 0 || cur[1] != (uint8_t)*text)
            return 0;
        ++text;
        cur += 2;
    }
    return cur == end;
}
}   // namespace f4m_14244b0c0

// @f4 0x14244b300
namespace f4m_14244b300 {
extern uint8_t DAT_143028250;
void* FUN_1424439d0(void*);

void* FUN_14244b300(void) {
    return FUN_1424439d0(&DAT_143028250);
}
}   // namespace f4m_14244b300

// @f4 0x14244b360
namespace f4m_14244b360 {
// Returns 1 for tab, line feed, carriage return and space, and 0 otherwise.  src: reasoned name
int IsWhitespaceCharacter(int c)
{
    switch (c) {
    case 9:
    case 10:
        return 1;
    case 13:
    case 32:
        return 1;
    }
    return 0;
}
}   // namespace f4m_14244b360

// @f4 0x14244b8d0
namespace f4m_14244b8d0 {
// src: reasoned name unknown; kept as the placeholder.

// Byte types of the Latin-1 encoding (0 marks characters that are not allowed in XML).
extern const unsigned char DAT_143028a60[];

// Validates a character reference: surrogates, U+FFFE/U+FFFF and non-XML Latin-1 characters give -1.
int FUN_14244b8d0(int result)
{
    switch (result >> 8) {
    case 0xD8:
    case 0xD9:
    case 0xDA:
    case 0xDB:
    case 0xDC:
    case 0xDD:
    case 0xDE:
    case 0xDF:
        return -1;
    case 0:
        if (DAT_143028a60[result] == 0)
            return -1;
        break;
    case 0xFF:
        if (result == 0xFFFE)
            return -1;
        if (result == 0xFFFF)
            return -1;
        break;
    }
    return result;
}
}   // namespace f4m_14244b8d0

// @f4 0x14244b920
namespace f4m_14244b920 {
uint32_t FUN_14244b920(int codePoint, uint8_t* buffer)
{
    if (codePoint < 0)
        return 0;

    if (codePoint < 0x80) {
        buffer[0] = (uint8_t)codePoint;
        return 1;
    }

    if (codePoint < 0x800) {
        buffer[0] = (uint8_t)((codePoint >> 6) | 0xC0);
        buffer[1] = (uint8_t)((codePoint & 0x3F) | 0x80);
        return 2;
    }

    if (codePoint < 0x10000) {
        buffer[0] = (uint8_t)((codePoint >> 12) | 0xE0);
        buffer[1] = (uint8_t)(((codePoint >> 6) & 0x3F) | 0x80);
        buffer[2] = (uint8_t)((codePoint & 0x3F) | 0x80);
        return 3;
    }

    if (codePoint < 0x110000) {
        buffer[0] = (uint8_t)((codePoint >> 18) | 0xF0);
        buffer[1] = (uint8_t)(((codePoint >> 12) & 0x3F) | 0x80);
        buffer[2] = (uint8_t)(((codePoint >> 6) & 0x3F) | 0x80);
        buffer[3] = (uint8_t)((codePoint & 0x3F) | 0x80);
        return 4;
    }

    return 0;
}
}   // namespace f4m_14244b920

// @f4 0x14244b9c0
namespace f4m_14244b9c0 {
// Encodes one Unicode scalar value as UTF-16 into out, returning the number
// of 16-bit code units written (0 for an invalid scalar).  src: reasoned name
int Utf16_EncodeScalar(int codePoint, uint16_t* out)
{
    if (codePoint < 0)
        return 0;

    if (codePoint < 0x10000)
    {
        *out = (uint16_t)codePoint;
        return 1;
    }

    if (codePoint < 0x110000)
    {
        codePoint -= 0x10000;
        *out = (uint16_t)(0xD800 + (codePoint >> 10));
        out[1] = (uint16_t)(0xDC00 + (codePoint & 0x3FF));
        return 2;
    }

    return 0;
}
}   // namespace f4m_14244b9c0

// @f4 0x14244ba20
namespace f4m_14244ba20 {
// Returns the fixed value 0x7e8; what the value means is not known yet.
int FUN_14244ba20()
{
    return 0x7e8;
}
}   // namespace f4m_14244ba20

// @f4 0x14244bb10
namespace f4m_14244bb10 {
int32_t FUN_14244b8d0(uint32_t code); // looks the code up

struct Object_14244bb10
{
    uint32_t FUN_14244bb10();

    uint8_t  unk000[0x1D8];
    uint32_t (*query)(void* context); // 0x1D8
    void*    context;                 // 0x1E0
};

// 1 when the queried code is out of range or unknown, otherwise 0.
uint32_t Object_14244bb10::FUN_14244bb10()
{
    uint32_t code = query(context);
    if ((code & 0xFFFF0000) == 0 && FUN_14244b8d0(code) >= 0)
    {
        return 0;
    }
    return 1;
}
}   // namespace f4m_14244bb10
