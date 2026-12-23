// src/f4staging/f4blk_1425e0000_7_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1425e7080
namespace f4m_1425e7080 {
struct sha1_state
{
    unsigned __int64 length;     // 0x00
    unsigned int state[5];       // 0x08
    unsigned int curlen;         // 0x28
    unsigned char buf[64];       // 0x2C
};

union hash_state
{
    sha1_state sha1;
    unsigned char storage[0x110];  // Space for the largest supported hash state.
};

void FUN_142641e00(sha1_state* md);
int FUN_142641e60(hash_state* md, const unsigned char* in, unsigned int inlen);
int FUN_142641f90(hash_state* md, unsigned char* out);
void FUN_1426426e0(const char* apFormat, ...);

extern const char DAT_14304b090[];

static inline bool FormatDigestHex(const unsigned char* digest, char* text, size_t capacity)
{
    const size_t digestSize = 20;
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

// src: inferred from SHA-1 initialization, finalization and hex formatting.
bool ComputeSha1Hex(const unsigned char* apData, unsigned int auiSize, char* apOut, unsigned __int64 auiOutSize)
{
    if (41 > auiOutSize)
        return false;
    hash_state kState;
    unsigned char aucDigest[20];
    FUN_142641e00(&kState.sha1);
    FUN_142641e60(&kState, apData, auiSize);
    FUN_142641f90(&kState, aucDigest);
    return FormatDigestHex(aucDigest, apOut, auiOutSize);
}
}   // namespace f4m_1425e7080

// @f4 0x1425e7170
namespace f4m_1425e7170 {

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

void fn_142641bb0(sha256_state* md);
int FUN_14263fe60(hash_state* md, const unsigned char* in, unsigned int inlen);
int FUN_142641c20(hash_state* md, unsigned char* out);
void FUN_1426426e0(const char* apFormat, ...);

extern const char DAT_14304b090[];

static inline bool FormatDigestHex(const unsigned char* digest, char* text, size_t capacity)
{
    const size_t digestSize = 28;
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

// src: inferred from SHA-224 initialization, finalization and hex formatting.
bool ComputeSha224Hex(const unsigned char* apData, unsigned int auiSize, char* apOut, unsigned __int64 auiOutSize)
{
    if (57 > auiOutSize)
        return false;
    hash_state kState;
    unsigned char aucDigest[28];
    fn_142641bb0(&kState.sha256);
    FUN_14263fe60(&kState, apData, auiSize);
    FUN_142641c20(&kState, aucDigest);
    return FormatDigestHex(aucDigest, apOut, auiOutSize);
}
}   // namespace f4m_1425e7170
