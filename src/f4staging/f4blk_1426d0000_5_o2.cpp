// src/f4staging/f4blk_1426d0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1426d5310
#pragma push_macro("LOAD32H")
#pragma push_macro("LTC_BYTE")
#pragma push_macro("STORE32H")
namespace f4m_1426d5310 {
extern "C" {

void FUN_1426b57b0(const char* v, const char* s, int d);

extern const uint32_t DAT_143073d70[256];
extern const uint32_t DAT_143074170[256];
extern const uint32_t DAT_143076170[256];
extern const uint32_t DAT_143076570[256];
extern const uint32_t DAT_143076970[256];

struct rijndael_key {
    uint32_t eK[60];
    uint32_t dK[60];
    int Nr;
};

union symmetric_key {
    struct rijndael_key rijndael;
};

#define LTC_BYTE(x, n) ((unsigned char)(((x) >> (8 * (n))) & 255))
#define LOAD32H(x, y) ((x) = (((uint32_t)((y)[0] & 255) << 24) | ((uint32_t)((y)[1] & 255) << 16) | ((uint32_t)((y)[2] & 255) << 8) | ((uint32_t)((y)[3] & 255))))
#define STORE32H(x, y) do { (y)[0] = (unsigned char)(((x) >> 24) & 255); (y)[1] = (unsigned char)(((x) >> 16) & 255); (y)[2] = (unsigned char)(((x) >> 8) & 255); (y)[3] = (unsigned char)((x) & 255); } while (0)

// src: PDB 1.10.155
int rijndael_ecb_decrypt(const unsigned char* ct, unsigned char* pt, symmetric_key* skey) {
    uint32_t s0, s1, s2, s3, t0, t1, t2, t3;
    const uint32_t* rk;
    int r;

    if (!(pt != 0)) {
        FUN_1426b57b0("pt != NULL", "src\\ciphers\\aes\\aes.c", 473);
    }
    if (!(ct != 0)) {
        FUN_1426b57b0("ct != NULL", "src\\ciphers\\aes\\aes.c", 474);
    }
    if (!(skey != 0)) {
        FUN_1426b57b0("skey != NULL", "src\\ciphers\\aes\\aes.c", 475);
    }

    rk = skey->rijndael.dK;

    LOAD32H(s0, ct);      s0 ^= rk[0];
    LOAD32H(s1, ct + 4);  s1 ^= rk[1];
    LOAD32H(s2, ct + 8);  s2 ^= rk[2];
    LOAD32H(s3, ct + 12); s3 ^= rk[3];

    r = skey->rijndael.Nr >> 1;
    for (;;) {
        t0 = DAT_143073d70[LTC_BYTE(s0, 3)] ^
             DAT_143076170[LTC_BYTE(s3, 2)] ^
             DAT_143076570[LTC_BYTE(s2, 1)] ^
             DAT_143076970[LTC_BYTE(s1, 0)] ^ rk[4];
        t1 = DAT_143073d70[LTC_BYTE(s1, 3)] ^
             DAT_143076170[LTC_BYTE(s0, 2)] ^
             DAT_143076570[LTC_BYTE(s3, 1)] ^
             DAT_143076970[LTC_BYTE(s2, 0)] ^ rk[5];
        t2 = DAT_143073d70[LTC_BYTE(s2, 3)] ^
             DAT_143076170[LTC_BYTE(s1, 2)] ^
             DAT_143076570[LTC_BYTE(s0, 1)] ^
             DAT_143076970[LTC_BYTE(s3, 0)] ^ rk[6];
        t3 = DAT_143073d70[LTC_BYTE(s3, 3)] ^
             DAT_143076170[LTC_BYTE(s2, 2)] ^
             DAT_143076570[LTC_BYTE(s1, 1)] ^
             DAT_143076970[LTC_BYTE(s0, 0)] ^ rk[7];

        rk += 8;
        if (--r == 0) {
            break;
        }

        s0 = DAT_143073d70[LTC_BYTE(t0, 3)] ^
             DAT_143076170[LTC_BYTE(t3, 2)] ^
             DAT_143076570[LTC_BYTE(t2, 1)] ^
             DAT_143076970[LTC_BYTE(t1, 0)] ^ rk[0];
        s1 = DAT_143073d70[LTC_BYTE(t1, 3)] ^
             DAT_143076170[LTC_BYTE(t0, 2)] ^
             DAT_143076570[LTC_BYTE(t3, 1)] ^
             DAT_143076970[LTC_BYTE(t2, 0)] ^ rk[1];
        s2 = DAT_143073d70[LTC_BYTE(t2, 3)] ^
             DAT_143076170[LTC_BYTE(t1, 2)] ^
             DAT_143076570[LTC_BYTE(t0, 1)] ^
             DAT_143076970[LTC_BYTE(t3, 0)] ^ rk[2];
        s3 = DAT_143073d70[LTC_BYTE(t3, 3)] ^
             DAT_143076170[LTC_BYTE(t2, 2)] ^
             DAT_143076570[LTC_BYTE(t1, 1)] ^
             DAT_143076970[LTC_BYTE(t0, 0)] ^ rk[3];
    }

    s0 = (DAT_143074170[LTC_BYTE(t0, 3)] & 0xff000000U) ^
         (DAT_143074170[LTC_BYTE(t3, 2)] & 0x00ff0000U) ^
         (DAT_143074170[LTC_BYTE(t2, 1)] & 0x0000ff00U) ^
         (DAT_143074170[LTC_BYTE(t1, 0)] & 0x000000ffU) ^ rk[0];
    STORE32H(s0, pt);

    s1 = (DAT_143074170[LTC_BYTE(t1, 3)] & 0xff000000U) ^
         (DAT_143074170[LTC_BYTE(t0, 2)] & 0x00ff0000U) ^
         (DAT_143074170[LTC_BYTE(t3, 1)] & 0x0000ff00U) ^
         (DAT_143074170[LTC_BYTE(t2, 0)] & 0x000000ffU) ^ rk[1];
    STORE32H(s1, pt + 4);

    s2 = (DAT_143074170[LTC_BYTE(t2, 3)] & 0xff000000U) ^
         (DAT_143074170[LTC_BYTE(t1, 2)] & 0x00ff0000U) ^
         (DAT_143074170[LTC_BYTE(t0, 1)] & 0x0000ff00U) ^
         (DAT_143074170[LTC_BYTE(t3, 0)] & 0x000000ffU) ^ rk[2];
    STORE32H(s2, pt + 8);

    s3 = (DAT_143074170[LTC_BYTE(t3, 3)] & 0xff000000U) ^
         (DAT_143074170[LTC_BYTE(t2, 2)] & 0x00ff0000U) ^
         (DAT_143074170[LTC_BYTE(t1, 1)] & 0x0000ff00U) ^
         (DAT_143074170[LTC_BYTE(t0, 0)] & 0x000000ffU) ^ rk[3];
    STORE32H(s3, pt + 12);

    return 0;
}

}
}   // namespace f4m_1426d5310
#pragma pop_macro("LOAD32H")
#pragma pop_macro("LTC_BYTE")
#pragma pop_macro("STORE32H")

// @f4 0x1426d5b30
namespace f4m_1426d5b30 {
// Does nothing (an empty override or callback).
void FUN_1426d5b30()
{
}
}   // namespace f4m_1426d5b30

// @f4 0x1426d5b40
namespace f4m_1426d5b40 {
extern "C" void FUN_1426b57b0(const char* msg, const char* file, int line);

extern "C" int FUN_1426d5b40(int* keysize)
{
    if (keysize == nullptr) {
        FUN_1426b57b0("keysize != NULL", "src\\ciphers\\aes\\aes.c", 0x2e3);
    }
    int eax = *keysize;
    if (eax < 0x10) {
        return 3;
    }
    if (eax < 0x18) {
        *keysize = 0x10;
        return 0;
    }
    if (eax < 0x20) {
        *keysize = 0x18;
        return 0;
    }
    *keysize = 0x20;
    return 0;
}
}   // namespace f4m_1426d5b40
