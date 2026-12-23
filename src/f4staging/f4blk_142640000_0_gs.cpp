// src/f4staging/f4blk_142640000_0_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdlib.h>

// @f4 0x142640190
namespace f4m_142640190 {
// src: reasoned  (SHA-256 self test over two known vectors)
union hash_state {
    struct {
        unsigned __int64 length;
        unsigned int state[8];
        unsigned int curlen;
        unsigned char buf[0x40];
    } sha256;
    unsigned char pad[0x110];
};
struct Sha256Vec {
    const char* in;
    unsigned char digest[32];
};
extern Sha256Vec DAT_1430576b0[2];
void FUN_14263fe60(hash_state* c, const char* data, unsigned __int64 len);
int sha256_done(hash_state* c, unsigned char* out);

int FUN_142640190()
{
    for (int i = 0; i < 2; ++i) {
        hash_state ctx;
        unsigned char out[32];
        ctx.sha256.curlen = 0;
        ctx.sha256.length = 0;
        ctx.sha256.state[0] = 0x6a09e667;
        ctx.sha256.state[1] = 0xbb67ae85;
        ctx.sha256.state[2] = 0x3c6ef372;
        ctx.sha256.state[3] = 0xa54ff53a;
        ctx.sha256.state[4] = 0x510e527f;
        ctx.sha256.state[5] = 0x9b05688c;
        ctx.sha256.state[6] = 0x1f83d9ab;
        ctx.sha256.state[7] = 0x5be0cd19;
        FUN_14263fe60(&ctx, DAT_1430576b0[i].in, strlen(DAT_1430576b0[i].in));
        sha256_done(&ctx, out);
        if (memcmp(out, DAT_1430576b0[i].digest, 32) != 0)
            return 5;
    }
    return 0;
}
}   // namespace f4m_142640190

// @f4 0x1426402c0
#pragma push_macro("Ch")
#pragma push_macro("Gamma0")
#pragma push_macro("Gamma1")
#pragma push_macro("Maj")
#pragma push_macro("RND")
#pragma push_macro("Sigma0")
#pragma push_macro("Sigma1")
namespace f4m_1426402c0 {
extern "C" {

struct sha256_state {
    uint64_t length;
    uint32_t state[8];
    uint32_t curlen;
    unsigned char buf[64];
};

union hash_state {
    struct sha256_state sha256;
};

static __forceinline uint32_t ror32(uint32_t word, int i) {
    return _lrotr(word, i);
}

#define Ch(x,y,z) ((z) ^ ((x) & ((y) ^ (z))))

#define Maj(x,y,z) ((((x) | (y)) & (z)) | ((x) & (y)))

#define Sigma0(x) (_lrotr(x, 2) ^ _lrotr(x, 13) ^ _lrotr(x, 22))

#define Sigma1(x) (_lrotr(x, 6) ^ _lrotr(x, 11) ^ _lrotr(x, 25))

#define Gamma0(x) (_lrotr(x, 7) ^ _lrotr(x, 18) ^ ((x) >> 3))

#define Gamma1(x) (_lrotr(x, 17) ^ _lrotr(x, 19) ^ ((x) >> 10))

#define RND(a,b,c,d,e,f,g,h,i,ki) do { t0 = (h) + Sigma1(e) + Ch(e,f,g) + (ki) + W[i]; t1 = Sigma0(a) + Maj(a,b,c); (d) += t0; (h) = t0 + t1; } while (0)

// src: LibTomCrypt sha256_compress 0x1426402c0
int sha256_compress(hash_state* md, unsigned char* buf) {
    uint32_t S[8], W[64], t0, t1;
    int i;

    for (i = 0; i < 8; i++) {
        S[i] = md->sha256.state[i];
    }

    for (i = 0; i < 16; i++) {
        const unsigned char* p = buf + (4 * i);
        W[i] = (static_cast<uint32_t>(p[0]) << 24) |
               (static_cast<uint32_t>(p[1]) << 16) |
               (static_cast<uint32_t>(p[2]) << 8) |
               static_cast<uint32_t>(p[3]);
    }

    for (i = 16; i < 64; i++) {
        W[i] = Gamma1(W[i - 2]) + Gamma0(W[i - 15]) + W[i - 16] + W[i - 7];
    }

    RND(S[0], S[1], S[2], S[3], S[4], S[5], S[6], S[7], 0, 0x428a2f98u);
    RND(S[7], S[0], S[1], S[2], S[3], S[4], S[5], S[6], 1, 0x71374491u);
    RND(S[6], S[7], S[0], S[1], S[2], S[3], S[4], S[5], 2, 0xb5c0fbcfu);
    RND(S[5], S[6], S[7], S[0], S[1], S[2], S[3], S[4], 3, 0xe9b5dba5u);
    RND(S[4], S[5], S[6], S[7], S[0], S[1], S[2], S[3], 4, 0x3956c25bu);
    RND(S[3], S[4], S[5], S[6], S[7], S[0], S[1], S[2], 5, 0x59f111f1u);
    RND(S[2], S[3], S[4], S[5], S[6], S[7], S[0], S[1], 6, 0x923f82a4u);
    RND(S[1], S[2], S[3], S[4], S[5], S[6], S[7], S[0], 7, 0xab1c5ed5u);
    RND(S[0], S[1], S[2], S[3], S[4], S[5], S[6], S[7], 8, 0xd807aa98u);
    RND(S[7], S[0], S[1], S[2], S[3], S[4], S[5], S[6], 9, 0x12835b01u);
    RND(S[6], S[7], S[0], S[1], S[2], S[3], S[4], S[5], 10, 0x243185beu);
    RND(S[5], S[6], S[7], S[0], S[1], S[2], S[3], S[4], 11, 0x550c7dc3u);
    RND(S[4], S[5], S[6], S[7], S[0], S[1], S[2], S[3], 12, 0x72be5d74u);
    RND(S[3], S[4], S[5], S[6], S[7], S[0], S[1], S[2], 13, 0x80deb1feu);
    RND(S[2], S[3], S[4], S[5], S[6], S[7], S[0], S[1], 14, 0x9bdc06a7u);
    RND(S[1], S[2], S[3], S[4], S[5], S[6], S[7], S[0], 15, 0xc19bf174u);
    RND(S[0], S[1], S[2], S[3], S[4], S[5], S[6], S[7], 16, 0xe49b69c1u);
    RND(S[7], S[0], S[1], S[2], S[3], S[4], S[5], S[6], 17, 0xefbe4786u);
    RND(S[6], S[7], S[0], S[1], S[2], S[3], S[4], S[5], 18, 0x0fc19dc6u);
    RND(S[5], S[6], S[7], S[0], S[1], S[2], S[3], S[4], 19, 0x240ca1ccu);
    RND(S[4], S[5], S[6], S[7], S[0], S[1], S[2], S[3], 20, 0x2de92c6fu);
    RND(S[3], S[4], S[5], S[6], S[7], S[0], S[1], S[2], 21, 0x4a7484aau);
    RND(S[2], S[3], S[4], S[5], S[6], S[7], S[0], S[1], 22, 0x5cb0a9dcu);
    RND(S[1], S[2], S[3], S[4], S[5], S[6], S[7], S[0], 23, 0x76f988dau);
    RND(S[0], S[1], S[2], S[3], S[4], S[5], S[6], S[7], 24, 0x983e5152u);
    RND(S[7], S[0], S[1], S[2], S[3], S[4], S[5], S[6], 25, 0xa831c66du);
    RND(S[6], S[7], S[0], S[1], S[2], S[3], S[4], S[5], 26, 0xb00327c8u);
    RND(S[5], S[6], S[7], S[0], S[1], S[2], S[3], S[4], 27, 0xbf597fc7u);
    RND(S[4], S[5], S[6], S[7], S[0], S[1], S[2], S[3], 28, 0xc6e00bf3u);
    RND(S[3], S[4], S[5], S[6], S[7], S[0], S[1], S[2], 29, 0xd5a79147u);
    RND(S[2], S[3], S[4], S[5], S[6], S[7], S[0], S[1], 30, 0x06ca6351u);
    RND(S[1], S[2], S[3], S[4], S[5], S[6], S[7], S[0], 31, 0x14292967u);
    RND(S[0], S[1], S[2], S[3], S[4], S[5], S[6], S[7], 32, 0x27b70a85u);
    RND(S[7], S[0], S[1], S[2], S[3], S[4], S[5], S[6], 33, 0x2e1b2138u);
    RND(S[6], S[7], S[0], S[1], S[2], S[3], S[4], S[5], 34, 0x4d2c6dfcu);
    RND(S[5], S[6], S[7], S[0], S[1], S[2], S[3], S[4], 35, 0x53380d13u);
    RND(S[4], S[5], S[6], S[7], S[0], S[1], S[2], S[3], 36, 0x650a7354u);
    RND(S[3], S[4], S[5], S[6], S[7], S[0], S[1], S[2], 37, 0x766a0abbu);
    RND(S[2], S[3], S[4], S[5], S[6], S[7], S[0], S[1], 38, 0x81c2c92eu);
    RND(S[1], S[2], S[3], S[4], S[5], S[6], S[7], S[0], 39, 0x92722c85u);
    RND(S[0], S[1], S[2], S[3], S[4], S[5], S[6], S[7], 40, 0xa2bfe8a1u);
    RND(S[7], S[0], S[1], S[2], S[3], S[4], S[5], S[6], 41, 0xa81a664bu);
    RND(S[6], S[7], S[0], S[1], S[2], S[3], S[4], S[5], 42, 0xc24b8b70u);
    RND(S[5], S[6], S[7], S[0], S[1], S[2], S[3], S[4], 43, 0xc76c51a3u);
    RND(S[4], S[5], S[6], S[7], S[0], S[1], S[2], S[3], 44, 0xd192e819u);
    RND(S[3], S[4], S[5], S[6], S[7], S[0], S[1], S[2], 45, 0xd6990624u);
    RND(S[2], S[3], S[4], S[5], S[6], S[7], S[0], S[1], 46, 0xf40e3585u);
    RND(S[1], S[2], S[3], S[4], S[5], S[6], S[7], S[0], 47, 0x106aa070u);
    RND(S[0], S[1], S[2], S[3], S[4], S[5], S[6], S[7], 48, 0x19a4c116u);
    RND(S[7], S[0], S[1], S[2], S[3], S[4], S[5], S[6], 49, 0x1e376c08u);
    RND(S[6], S[7], S[0], S[1], S[2], S[3], S[4], S[5], 50, 0x2748774cu);
    RND(S[5], S[6], S[7], S[0], S[1], S[2], S[3], S[4], 51, 0x34b0bcb5u);
    RND(S[4], S[5], S[6], S[7], S[0], S[1], S[2], S[3], 52, 0x391c0cb3u);
    RND(S[3], S[4], S[5], S[6], S[7], S[0], S[1], S[2], 53, 0x4ed8aa4au);
    RND(S[2], S[3], S[4], S[5], S[6], S[7], S[0], S[1], 54, 0x5b9cca4fu);
    RND(S[1], S[2], S[3], S[4], S[5], S[6], S[7], S[0], 55, 0x682e6ff3u);
    RND(S[0], S[1], S[2], S[3], S[4], S[5], S[6], S[7], 56, 0x748f82eeu);
    RND(S[7], S[0], S[1], S[2], S[3], S[4], S[5], S[6], 57, 0x78a5636fu);
    RND(S[6], S[7], S[0], S[1], S[2], S[3], S[4], S[5], 58, 0x84c87814u);
    RND(S[5], S[6], S[7], S[0], S[1], S[2], S[3], S[4], 59, 0x8cc70208u);
    RND(S[4], S[5], S[6], S[7], S[0], S[1], S[2], S[3], 60, 0x90befffau);
    RND(S[3], S[4], S[5], S[6], S[7], S[0], S[1], S[2], 61, 0xa4506cebu);
    RND(S[2], S[3], S[4], S[5], S[6], S[7], S[0], S[1], 62, 0xbef9a3f7u);
    RND(S[1], S[2], S[3], S[4], S[5], S[6], S[7], S[0], 63, 0xc67178f2u);

    for (i = 0; i < 8; i++) {
        md->sha256.state[i] = md->sha256.state[i] + S[i];
    }

    return 0;
}

}
}   // namespace f4m_1426402c0
#pragma pop_macro("Ch")
#pragma pop_macro("Gamma0")
#pragma pop_macro("Gamma1")
#pragma pop_macro("Maj")
#pragma pop_macro("RND")
#pragma pop_macro("Sigma0")
#pragma pop_macro("Sigma1")
