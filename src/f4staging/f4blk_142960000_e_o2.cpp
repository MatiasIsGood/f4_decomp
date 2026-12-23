// src/f4staging/f4blk_142960000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// @f4 0x14296e990
namespace f4m_14296e990 {
void FUN_14296e9b0(void* apThis);

void* FUN_14296e990(void* apThis)
{
	FUN_14296e9b0(apThis);
	return apThis;
}
}   // namespace f4m_14296e990

// @f4 0x14296e9b0
namespace f4m_14296e9b0 {
void FUN_14296e9b0(unsigned char *digest, const unsigned char *input, size_t length) {
    unsigned state[5] = {0x67452301, 0xefcdab89, 0x98badcfe, 0x10325476, 0xc3d2e1f0};
    unsigned __int64 bitLength = 0;
    unsigned padding = 0;
    unsigned writingLength = 0;
    while (padding || length) {
        unsigned schedule[80];
        for (unsigned i = 0; i < 64; ++i) {
            unsigned &word = schedule[size_t(i) / 4];
            unsigned octet = 0;
            if (length > i) {
                octet = *input++;
                bitLength += 8;
            } else if (!padding) {
                if (i == length) {
                    padding = 1;
                    octet = 0x80;
                }
            } else if (i < 56) {
                octet = 0;
            } else {
                if (i == 56)
                    writingLength = 1;
                if (writingLength) {
                    octet = (unsigned char)(bitLength >> ((8 - (i - 55)) * 8));
                    if (i == 63)
                        padding = 0;
                }
            }
            unsigned shift = (3 - (i & 3)) * 8;
            word = (word & ~(0xffu << shift)) | (octet << shift);
        }
        length -= length < 64 ? length : 64;
        for (unsigned i = 16; i < 80; ++i)
            schedule[i] =
                _rotl(schedule[i - 3] ^ schedule[i - 8] ^ schedule[i - 14] ^ schedule[i - 16], 1);
        unsigned work[5];
        memcpy(work, state, sizeof(work));
        for (unsigned i = 0; i < 80; ++i) {
            unsigned f, k;
            if (i < 20) {
                f = (work[1] & work[2]) | (~work[1] & work[3]);
                k = 0x5a827999;
            } else if (i < 40) {
                f = work[1] ^ work[2] ^ work[3];
                k = 0x6ed9eba1;
            } else if (i < 60) {
                f = (work[1] & work[3]) | ((work[1] | work[3]) & work[2]);
                k = 0x8f1bbcdc;
            } else {
                f = work[1] ^ work[2] ^ work[3];
                k = 0xca62c1d6;
            }
            unsigned next = _rotl(work[0], 5) + work[4] + f + k + schedule[i];
            work[4] = work[3];
            work[3] = work[2];
            work[2] = _rotr(work[1], 2);
            work[1] = work[0];
            work[0] = next;
        }
        for (unsigned j = 0; j < 5; ++j)
            state[j] += work[j];
    }
    for (unsigned j = 0; j < 5; ++j) {
        const unsigned &word = state[j];
        *digest++ = (unsigned char)(word >> 24);
        *digest++ = (unsigned char)(word >> 16);
        *digest++ = (unsigned char)(word >> 8);
        *digest++ = (unsigned char)word;
    }
}
}   // namespace f4m_14296e9b0

// @f4 0x14296ecf0
namespace f4m_14296ecf0 {
extern "C" void* FUN_141489d30(void* self, const char* str);
extern "C" void* FUN_14148b6d0(void* self, const char* str);
extern "C" void* FUN_14148aae0(void* self, void* token);
extern "C" void FUN_141489d80(void* self, int a);
extern "C" void FUN_1429706d0(void* self, void* token, float f, int i);
extern "C" void FUN_14148a8b0(void* self);
extern "C" void* DAT_1438cc6e8;
extern "C" void* DAT_1438cc790;

struct Cls_14296ecf0 {
    uint8_t unk00[0x20];
};

extern "C" Cls_14296ecf0* FUN_14296ecf0(Cls_14296ecf0* self, float f, int i)
{
    uint8_t token[0x30];
    void* t = FUN_141489d30(token, static_cast<const char*>(DAT_1438cc6e8));
    void* a = FUN_14148b6d0(self, static_cast<const char*>(DAT_1438cc790));
    FUN_14148aae0(a, t);
    FUN_141489d80(token, 0);
    FUN_1429706d0(self, token, f, i);
    FUN_14148a8b0(token);
    return self;
}
}   // namespace f4m_14296ecf0

// @f4 0x14296ed90
namespace f4m_14296ed90 {
struct StringToken141489d30 {
    StringToken141489d30* InitFromString(const char* text);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern const char* DAT_1438cc6e8;
extern const char* DAT_1438cc790;

struct ShaderNode;
struct ShaderParam;
ShaderParam* FUN_14148b6d0(ShaderNode* node, const char* name);
void FUN_14148aae0(ShaderParam* param, StringToken141489d30* token);
void FUN_141489d80(StringToken141489d30* token, void* value);
void FUN_142970790(ShaderNode* node, StringToken141489d30* token, float a, float b, int32_t c);
void FUN_14148a8b0(StringToken141489d30* token);

// Binds the default parameter token and forwards the values.
ShaderNode* FUN_14296ed90(ShaderNode* node, float a, float b, int32_t c) {
    StringToken141489d30 token;
    StringToken141489d30* initialized = token.InitFromString(DAT_1438cc6e8);
    FUN_14148aae0(FUN_14148b6d0(node, DAT_1438cc790), initialized);
    FUN_141489d80(&token, 0);
    FUN_142970790(node, &token, a, b, c);
    FUN_14148a8b0(&token);
    return node;
}
}   // namespace f4m_14296ed90

// @f4 0x14296ee40
namespace f4m_14296ee40 {
struct StringToken141489d30
{
    StringToken141489d30* InitFromString(const char* text);

    char data[0x30];
};

struct Table_14296ee40;
struct Entry_14296ee40;

extern const char* DAT_1438cc6f8;
extern void* DAT_1438cc790;

void FUN_141489d80(StringToken141489d30* token, int flag);
void FUN_14148a8b0(StringToken141489d30* token);
Entry_14296ee40* FUN_14148b6d0(Table_14296ee40* table, void* key);
void* FUN_14148aae0(Entry_14296ee40* entry, StringToken141489d30* token);
void FUN_1429704e0(Table_14296ee40* table, StringToken141489d30* token, uint32_t flag, uint32_t value);

Table_14296ee40* FUN_14296ee40(Table_14296ee40* table, uint8_t flag, uint32_t value)
{
    StringToken141489d30 token;
    StringToken141489d30* name = token.InitFromString(DAT_1438cc6f8);
    FUN_14148aae0(FUN_14148b6d0(table, DAT_1438cc790), name);
    FUN_141489d80(&token, 0);
    FUN_1429704e0(table, &token, flag, value);
    FUN_14148a8b0(&token);
    return table;
}
}   // namespace f4m_14296ee40

// @f4 0x14296eee0
namespace f4m_14296eee0 {
extern "C" void* FUN_141489d30(void* self, const char* str);
extern "C" void* FUN_14148b6d0(void* self, const char* str);
extern "C" void* FUN_14148aae0(void* self, void* token);
extern "C" void FUN_141489d80(void* self, int a);
extern "C" void FUN_1429705a0(void* self, void* token, uint32_t a, uint32_t b, uint32_t c);
extern "C" void FUN_14148a8b0(void* self);
extern "C" const char* DAT_1438cc6f8;
extern "C" const char* DAT_1438cc790;

struct Token_14296eee0 {
    uint8_t unk00[0x30];
};

extern "C" void* FUN_14296eee0(void* self, uint8_t b, uint8_t a, uint32_t c)
{
    Token_14296eee0 token;
    uint8_t edi = a;
    uint32_t ebp = c;
    uint8_t esi = b;
    void* rbx = FUN_141489d30(&token, DAT_1438cc6f8);
    void* r = FUN_14148b6d0(self, DAT_1438cc790);
    void* r2 = FUN_14148aae0(r, rbx);
    FUN_141489d80(&token, 0);
    FUN_1429705a0(self, &token, (uint32_t)esi, (uint32_t)edi, ebp);
    FUN_14148a8b0(&token);
    return self;
}
}   // namespace f4m_14296eee0

// @f4 0x14296ef90
namespace f4m_14296ef90 {
extern uint64_t DAT_1438cc710;
extern uint64_t DAT_1438cc790;
uint64_t FUN_141489d30(uint64_t, uint64_t);
uint64_t FUN_14148b6d0(uint64_t, uint64_t);
void FUN_14148aae0(uint64_t, uint64_t);
void FUN_141489d80(uint64_t, uint64_t);
void FUN_1429704e0(uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_14148a8b0(uint64_t);

uint64_t FUN_14296ef90(uint64_t argument1,uint32_t argument2,uint32_t argument3)

{
  uint64_t value1;
  uint64_t value2;
  uint8_t value3 [48];
  
  value1 = FUN_141489d30((uint64_t)(value3),(uint64_t)(DAT_1438cc710));
  value2 = FUN_14148b6d0((uint64_t)(argument1),(uint64_t)(DAT_1438cc790));
  FUN_14148aae0((uint64_t)(value2),(uint64_t)(value1));
  FUN_141489d80((uint64_t)(value3),(uint64_t)(0));
  FUN_1429704e0((uint64_t)(argument1),(uint64_t)(value3),(uint64_t)(argument2),(uint64_t)(argument3));
  FUN_14148a8b0((uint64_t)(value3));
  return argument1;
}
}   // namespace f4m_14296ef90
