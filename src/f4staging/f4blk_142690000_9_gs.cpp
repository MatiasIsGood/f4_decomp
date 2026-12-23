// src/f4staging/f4blk_142690000_9_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142699000
namespace f4m_142699000 {
// src: reasoned name (SHA-256 style update (eight 32-bit state words, 64-bit byte count,
// 64-byte block buffer packed big-endian into sixteen words before the transform).
struct Sha256Context
{
    unsigned int     state[8];   // 00
    unsigned __int64 count;      // 20
    unsigned char    buffer[64]; // 28
};

void FUN_142698dd0(Sha256Context* ctx, const unsigned int* block);

void Sha256Update(Sha256Context* ctx, const unsigned char* data, unsigned __int64 len)
{
    unsigned int words[16];
    unsigned int index = (unsigned int)ctx->count & 0x3f;
    while (len--) {
        ctx->buffer[index] = *data++;
        ++ctx->count;
        if (++index == 64) {
            index = 0;
            unsigned int* w = words;
            for (unsigned int i = 0; i < 16; ++i) {
                unsigned int x = ctx->buffer[i * 4];
                x = (x << 8) + ctx->buffer[i * 4 + 1];
                x = (x << 8) + ctx->buffer[i * 4 + 2];
                x = (x << 8) + ctx->buffer[i * 4 + 3];
                *w++ = x;
            }
            FUN_142698dd0(ctx, words);
        }
    }
}
}   // namespace f4m_142699000

// @f4 0x1426990e0
namespace f4m_1426990e0 {
extern const unsigned char DAT_14306afa0[];

struct Sha256Ctx
{
    unsigned int state[8];
    unsigned int count[2];
    unsigned char buffer[64];
};

// SHA-256 block compression, public-domain algorithm. // src: PDB 1.10.155 (sub_1426990E0)
unsigned int FUN_1426990e0(Sha256Ctx* ctx)
{
    unsigned int W[16];
    unsigned int data32[16];
    unsigned int T[8];
    unsigned int j;
    unsigned int i;
    unsigned int k;
    const unsigned int* K = (const unsigned int*)DAT_14306afa0;

    for (k = 0; k < 16; ++k)
        data32[k] = ((unsigned int)ctx->buffer[k * 4] << 24)
                  + ((unsigned int)ctx->buffer[k * 4 + 1] << 16)
                  + ((unsigned int)ctx->buffer[k * 4 + 2] << 8)
                  + ((unsigned int)ctx->buffer[k * 4 + 3]);

    for (j = 0; j < 8; ++j)
        T[j] = ctx->state[j];

    for (j = 0; j < 64; j += 16)
    {
        for (i = 0; i < 16; ++i)
        {
            unsigned int kIndex = i + j;
            T[(7 - i) & 7] += (_rotr(T[(4 - i) & 7], 6) ^ _rotr(T[(4 - i) & 7], 11) ^ _rotr(T[(4 - i) & 7], 25))
                            + (T[(6 - i) & 7] ^ (T[(4 - i) & 7] & (T[(5 - i) & 7] ^ T[(6 - i) & 7])))
                            + K[kIndex]
                            + (j ? (W[i & 15] += (_rotr(W[(i + 1) & 15], 7) ^ _rotr(W[(i + 1) & 15], 18) ^ (W[(i + 1) & 15] >> 3))
                                                 + (_rotr(W[(i - 2) & 15], 17) ^ _rotr(W[(i - 2) & 15], 19) ^ (W[(i - 2) & 15] >> 10))
                                                 + W[(i - 7) & 15])
                                 : (W[i] = data32[i]));
            T[(3 - i) & 7] += T[(7 - i) & 7];
            T[(7 - i) & 7] += (_rotr(T[(0 - i) & 7], 2) ^ _rotr(T[(0 - i) & 7], 13) ^ _rotr(T[(0 - i) & 7], 22))
                            + ((T[(0 - i) & 7] & T[(1 - i) & 7]) | (T[(2 - i) & 7] & (T[(0 - i) & 7] | T[(1 - i) & 7])));
        }
    }

    for (j = 0; j < 8; ++j)
        ctx->state[j] += T[j];
    return T[7];
}
}   // namespace f4m_1426990e0

// @f4 0x142699360
namespace f4m_142699360 {
extern uint8_t DAT_1430734b0;
extern uint8_t DAT_14306b0a0;

extern "C" void FUN_1426d43f0(void* data);
extern "C" int FUN_1426d4370(void* data);
extern "C" int FUN_1426d3eb0(int handle, void* source, void* context, int option, uint32_t flags, uint32_t length, uint8_t* output);
int FUN_1426d4270(void* target, void* target2, uint32_t value, uint8_t* output);
extern "C" void FUN_1426d4310(uint8_t* output);

int FUN_142699360(void* arg1, uint64_t arg2, void* arg3, uint64_t arg4, void* arg5)
{
    uint8_t buffer[0x11c0];
    if (arg1 == 0 || arg2 == 0)
        return 1;

    FUN_1426d43f0(&DAT_1430734b0);

    if (FUN_1426d3eb0(FUN_1426d4370(&DAT_14306b0a0), arg5, arg3, (int)arg4, 0, 0x1000, buffer) != 0)
        return 2;

    if (FUN_1426d4270(arg1, arg1, (uint32_t)arg2, buffer) != 0)
        return 2;

    FUN_1426d4310(buffer);
    return 0;
}
}   // namespace f4m_142699360

// @f4 0x142699440
namespace f4m_142699440 {
struct ltc_cipher_descriptor;
extern const ltc_cipher_descriptor DAT_1430734b0;

// src: LibTomCrypt 1.17, tomcrypt_cipher.h (CTR layout and the largest built-in key schedule)
struct TwofishKeySchedule
{
    uint32_t sBoxes[4][256];
    uint32_t roundKeys[40];
};

union CtrKeySchedule
{
    TwofishKeySchedule twofish;
    void* opaqueKey;
};

struct symmetric_CTR
{
    int cipher;
    int blockLength;
    int padOffset;
    int counterMode;
    int counterLength;
    unsigned char counter[128];
    unsigned char pad[128];
    CtrKeySchedule key;
};

int FUN_1426d43f0(const ltc_cipher_descriptor* descriptor);
int FUN_1426d4370(const char* cipherName);
extern "C" int ctr_start(int cipher, const unsigned char* iv, const unsigned char* key,
                         int keyLength, int rounds, int mode, symmetric_CTR* state);
int FUN_1426d4090(const unsigned char* input, unsigned char* output, unsigned long length,
                  symmetric_CTR* state);
int FUN_1426d4310(symmetric_CTR* state);

// src: reasoned from the AES descriptor and the in-place CTR call
int TransformBufferWithAesCtr(unsigned char* buffer, size_t length, const unsigned char* key,
                              size_t keyLength, const unsigned char* iv)
{
    if (!buffer || !length)
        return 1;

    symmetric_CTR state;
    const int bigEndianCounter = 0x1000;
    FUN_1426d43f0(&DAT_1430734b0);
    if (ctr_start(FUN_1426d4370("aes"), iv, key, static_cast<int>(keyLength), 0,
                  bigEndianCounter, &state) != 0)
        return 2;

    if (FUN_1426d4090(buffer, buffer, static_cast<unsigned long>(length), &state) != 0)
        return 2;

    FUN_1426d4310(&state);
    return 0;
}
}   // namespace f4m_142699440

// @f4 0x1426995c0
namespace f4m_1426995c0 {
extern "C" {
    extern void (*DAT_1465a34c0)(void* ptr) throw();
    void FUN_1426104d0(void* ring, const void* item) throw(...);
    void FUN_14260cf40(void* dst, const void* src) throw(...);
    void FUN_14260c3c0(void* dst, const void* src) throw(...);
}

struct BNetBuf_1426995c0 {
    void* ptr;
    void* cur;
    uint64_t cap;
    uint64_t len;
    uint16_t flags;
    uint8_t pad22[0x5e];

    BNetBuf_1426995c0() : ptr(0), cap(0), len(0), flags(0) { cur = ptr; }
    ~BNetBuf_1426995c0() throw() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct Entry2040_1426995c0 {
    BNetBuf_1426995c0 s0;
    BNetBuf_1426995c0 s1;
    uint8_t pad100[0x1f40];
};

struct Ring_1426995c0 {
    Entry2040_1426995c0* end;
    Entry2040_1426995c0* begin;
    uint64_t pad10;
    uint64_t cap;

    Entry2040_1426995c0* Back() {
        Entry2040_1426995c0* e = end;
        uint64_t c = cap;
        if (e != begin) {
            return (e - 1) + c;
        }
        return reinterpret_cast<Entry2040_1426995c0*>(reinterpret_cast<uint8_t*>(this) - 0x2020) + c;
    }
};

struct Container_1426995c0 {
    uint8_t pad00[0x1198];
    Ring_1426995c0 ring;
};

// Appends a key-value entry to the BNet ring buffer and populates both buffer fields.
// src: reasoned name
void AppendKV_1426995c0(Container_1426995c0* self, const void* pKey, const void* pVal) {
    {
        Entry2040_1426995c0 tmp;
        FUN_1426104d0(&self->ring, &tmp);
    }
    Entry2040_1426995c0* b1 = self->ring.Back();
    b1->s0.len = 0;
    b1->s0.flags = 0;
    b1->s0.cur = b1->s0.ptr;
    FUN_14260cf40(&b1->s0, pKey);

    Entry2040_1426995c0* b2 = self->ring.Back();
    FUN_14260c3c0(&b2->s1, pVal);
}
}   // namespace f4m_1426995c0
