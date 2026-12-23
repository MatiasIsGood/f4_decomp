// src/f4staging/f4blk_142640000_2_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdlib.h>

// @f4 0x142642140
namespace f4m_142642140 {
// src: reasoned  (SHA-1 self test over two known vectors)
struct Sha1Ctx {
    unsigned __int64 count;
    unsigned int h[5];
    unsigned int pos;
    unsigned char buf[0xf0];
};
struct Sha1Vec {
    const char* in;
    unsigned char digest[20];
    unsigned char pad[4];
};
extern Sha1Vec DAT_143057920[2];
void FUN_142641e60(Sha1Ctx* c, const char* data, unsigned __int64 len);
void FUN_142641f90(Sha1Ctx* c, unsigned char* out);

int FUN_142642140()
{
    for (int i = 0; i < 2; ++i) {
        Sha1Ctx ctx;
        unsigned char out[20];
        ctx.h[0] = 0x67452301;
        ctx.h[1] = 0xefcdab89;
        ctx.h[2] = 0x98badcfe;
        ctx.h[3] = 0x10325476;
        ctx.h[4] = 0xc3d2e1f0;
        ctx.pos = 0;
        ctx.count = 0;
        FUN_142641e60(&ctx, DAT_143057920[i].in, strlen(DAT_143057920[i].in));
        FUN_142641f90(&ctx, out);
        if (memcmp(out, DAT_143057920[i].digest, 20) != 0)
            return 5;
    }
    return 0;
}
}   // namespace f4m_142642140

// @f4 0x142642260
namespace f4m_142642260 {
extern "C" {

struct sha1_state {
    uint64_t length;
    uint32_t state[5];
    uint32_t curlen;
    unsigned char buf[64];
};

union hash_state {
    struct sha1_state sha1;
};

static __forceinline uint32_t rol32(uint32_t word, int i) {
    return _lrotl(word, i);
}

static __forceinline uint32_t F0(uint32_t x, uint32_t y, uint32_t z) {
    return z ^ (x & (y ^ z));
}

static __forceinline uint32_t F1(uint32_t x, uint32_t y, uint32_t z) {
    return x ^ y ^ z;
}

static __forceinline uint32_t F2(uint32_t x, uint32_t y, uint32_t z) {
    return (x & y) | (z & (x | y));
}

static __forceinline uint32_t F3(uint32_t x, uint32_t y, uint32_t z) {
    return x ^ y ^ z;
}

static __forceinline void FF0(uint32_t a, uint32_t& b, uint32_t c, uint32_t d, uint32_t& e, uint32_t wi) {
    e = rol32(a, 5) + F0(b, c, d) + e + wi + 0x5a827999u;
    b = rol32(b, 30);
}

static __forceinline void FF1(uint32_t a, uint32_t& b, uint32_t c, uint32_t d, uint32_t& e, uint32_t wi) {
    e = rol32(a, 5) + F1(b, c, d) + e + wi + 0x6ed9eba1u;
    b = rol32(b, 30);
}

static __forceinline void FF2(uint32_t a, uint32_t& b, uint32_t c, uint32_t d, uint32_t& e, uint32_t wi) {
    e = rol32(a, 5) + F2(b, c, d) + e + wi + 0x8f1bbcdcu;
    b = rol32(b, 30);
}

static __forceinline void FF3(uint32_t a, uint32_t& b, uint32_t c, uint32_t d, uint32_t& e, uint32_t wi) {
    e = rol32(a, 5) + F3(b, c, d) + e + wi + 0xca62c1d6u;
    b = rol32(b, 30);
}

// src: LibTomCrypt sha1_compress 0x142642260
int sha1_compress(hash_state* md, unsigned char* buf) {
    uint32_t a, b, c, d, e;
    uint32_t W[80];
    uint32_t i;

    for (i = 0; i < 16; i++) {
        const unsigned char* p = buf + (4 * i);
        W[i] = (static_cast<uint32_t>(p[0]) << 24) |
               (static_cast<uint32_t>(p[1]) << 16) |
               (static_cast<uint32_t>(p[2]) << 8) |
               static_cast<uint32_t>(p[3]);
    }

    a = md->sha1.state[0];
    b = md->sha1.state[1];
    c = md->sha1.state[2];
    d = md->sha1.state[3];
    e = md->sha1.state[4];

    for (i = 16; i < 80; i++) {
        W[i] = rol32(W[i - 3] ^ W[i - 8] ^ W[i - 14] ^ W[i - 16], 1);
    }

    for (i = 0; i < 20; ) {
        FF0(a, b, c, d, e, W[i++]);
        FF0(e, a, b, c, d, W[i++]);
        FF0(d, e, a, b, c, W[i++]);
        FF0(c, d, e, a, b, W[i++]);
        FF0(b, c, d, e, a, W[i++]);
    }

    for (; i < 40; ) {
        FF1(a, b, c, d, e, W[i++]);
        FF1(e, a, b, c, d, W[i++]);
        FF1(d, e, a, b, c, W[i++]);
        FF1(c, d, e, a, b, W[i++]);
        FF1(b, c, d, e, a, W[i++]);
    }

    for (; i < 60; ) {
        FF2(a, b, c, d, e, W[i++]);
        FF2(e, a, b, c, d, W[i++]);
        FF2(d, e, a, b, c, W[i++]);
        FF2(c, d, e, a, b, W[i++]);
        FF2(b, c, d, e, a, W[i++]);
    }

    for (; i < 80; ) {
        FF3(a, b, c, d, e, W[i++]);
        FF3(e, a, b, c, d, W[i++]);
        FF3(d, e, a, b, c, W[i++]);
        FF3(c, d, e, a, b, W[i++]);
        FF3(b, c, d, e, a, W[i++]);
    }

    md->sha1.state[0] = md->sha1.state[0] + a;
    md->sha1.state[1] = md->sha1.state[1] + b;
    md->sha1.state[2] = md->sha1.state[2] + c;
    md->sha1.state[3] = md->sha1.state[3] + d;
    md->sha1.state[4] = md->sha1.state[4] + e;

    return 0;
}

}
}   // namespace f4m_142642260

// @f4 0x1426426e0
namespace f4m_1426426e0 {
typedef void (*LogSink)(const char* text);
typedef int (*VsprintfSink)(char* buffer, size_t sizeInBytes, size_t count, const char* format, va_list argptr);

extern VsprintfSink DAT_142c17c98;
extern LogSink DAT_1466a3ac0;

extern "C" void FUN_1429377c0(void);

// src: PC_PDB_2019 0x1426426e0
void FUN_1426426e0(const char* format, ...)
{
    char buffer[0x400];

    if (DAT_1466a3ac0 != nullptr) {
        DAT_142c17c98(buffer, 0x400, 0x400, format, (va_list)((uint8_t*)&format + 8));
        DAT_1466a3ac0(buffer);
    }
}
}   // namespace f4m_1426426e0
