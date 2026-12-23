// src/f4staging/f4blk_1425e0000_6_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1425e6e10
namespace f4m_1425e6e10 {
// FUN_1425e6e10: SHA-256 helper. The caller must provide at least 32 bytes
// of space for the digest; otherwise no hashing is performed.
extern "C" void FUN_14263fdf0(void* state);
extern "C" void FUN_14263fe60(void* state, const void* data, unsigned int length);
extern "C" int  FUN_14263ff90(void* state, unsigned char* out);

struct Sha256State {
    unsigned char bytes[264];
};

bool FUN_1425e6e10(const void* data, unsigned int length, unsigned char* out, size_t outSize)
{
    if (outSize < 0x20)
        return false;
    Sha256State state;
    FUN_14263fdf0(&state);
    FUN_14263fe60(&state, data, length);
    FUN_14263ff90(&state, out);
    return true;
}
}   // namespace f4m_1425e6e10

// @f4 0x1425e6e90
namespace f4m_1425e6e90 {
// Callees: the local object is constructed, then told about the two inputs.
void FUN_142641e00(void* obj);
void FUN_142641e60(void* obj, void* source, uint32_t count);
void FUN_142641f90(void* obj, void* text);

struct LocalBuffer {
    char bytes[0x110];
};

bool FUN_1425e6e90(void* source, uint32_t count, void* text, uint64_t size)
{
    if (size < 0x14)
        return false;

    LocalBuffer local;
    FUN_142641e00(&local);
    FUN_142641e60(&local, source, count);
    FUN_142641f90(&local, text);
    return true;
}
}   // namespace f4m_1425e6e90

// @f4 0x1425e6f10
namespace f4m_1425e6f10 {
struct sha256_state {
    uint64_t length;
    uint32_t state[8];
    uint32_t curlen;
    uint8_t buf[64];
};

struct sha512_state {
    uint64_t length;
    uint64_t state[8];
    uint64_t curlen;
    uint8_t buf[128];
};

// Working state shared by the hash implementations.
union hash_state {
    sha256_state sha256;
    sha512_state sha512;
    uint8_t whirlpool[0x110];
};

void fn_142641bb0(sha256_state* md);
void FUN_14263fe60(hash_state* md, const unsigned char* in, unsigned int inlen);
void FUN_142641c20(hash_state* md, unsigned char* out);

// Hashes the input with SHA-224; the output buffer must hold the 28-byte digest.
bool FUN_1425e6f10(const unsigned char* in, unsigned int inlen, unsigned char* out, size_t outlen) {
    if (outlen < 28) {
        return false;
    }
    hash_state md;
    fn_142641bb0(&md.sha256);
    FUN_14263fe60(&md, in, inlen);
    FUN_142641c20(&md, out);
    return true;
}
}   // namespace f4m_1425e6f10

// @f4 0x1425e6f90
namespace f4m_1425e6f90 {

struct sha256_state
{
    unsigned __int64 length;     // 0x00
    unsigned int state[8];       // 0x08
    unsigned int curlen;         // 0x28
    unsigned char buf[64];       // 0x2C
};

union hash_state
{
    sha256_state sha256;
    unsigned char storage[0x110];  // Space for the largest supported hash state.
};

void fn_14263fdf0(sha256_state* md);
int FUN_14263fe60(hash_state* md, const unsigned char* in, unsigned int inlen);
int sha256_done(hash_state* md, unsigned char* out);
void FUN_1426426e0(const char* apFormat, ...);

extern const char DAT_14304b090[];

inline bool FormatDigestHex(const unsigned char* digest, char* text, size_t capacity)
{
    const size_t digestSize = 32;
    if (capacity < 2 * digestSize + 1) {
        FUN_1426426e0(DAT_14304b090);
        return false;
    }

    // Q14: initialize the input index before the number of characters written.
    size_t i = 0;
    size_t written = 0;
    // Q14: address each output pair from the second digit.
    char* secondDigitBase = text + 1;
    for (; i < digestSize; ++i) {
        unsigned char low = digest[i];
        unsigned char high = low;
        low &= 0x0F;
        high >>= 4;
        if (high < 10)
            high += '0';
        else
            high += 'A' - 10;
        secondDigitBase[written - 1] = static_cast<char>(high);

        // Q14: advance the output index within each low-digit branch.
        if (low < 10) {
            ++written;
            secondDigitBase[written - 1] = static_cast<char>(low + '0');
            ++written;
        } else {
            ++written;
            secondDigitBase[written - 1] = static_cast<char>(low + 'A' - 10);
            ++written;
        }
    }
    text[written] = '\0';
    return true;
}

// src: inferred from SHA-256 initialization, finalization and hex formatting.
bool ComputeSha256Hex(const unsigned char* apData, unsigned int auiSize, char* apOut, unsigned __int64 auiOutSize)
{
    if (65 > auiOutSize)
        return false;
    hash_state kState;
    unsigned char aucDigest[32];
    fn_14263fdf0(&kState.sha256);
    FUN_14263fe60(&kState, apData, auiSize);
    sha256_done(&kState, aucDigest);
    return FormatDigestHex(aucDigest, apOut, auiOutSize);
}
}   // namespace f4m_1425e6f90
