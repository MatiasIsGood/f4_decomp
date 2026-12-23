// src/f4staging/f4blk_1426d0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>

// @f4 0x1426d4090
namespace f4m_1426d4090 {
// src: reasoned (LibTomCrypt 1.17, src/modes/ctr/ctr_encrypt.c; the strings in the function name the file)

// src: reasoned (LibTomCrypt symmetric_key: a union of the cipher key schedules, used here only by address)
union symmetric_key {
    unsigned char data[0x10];
    unsigned long long align;
};

// src: reasoned (LibTomCrypt 1.17 symmetric_CTR, MAXBLOCKSIZE 128)
struct symmetric_CTR {
    int cipher;
    int blocklen;
    int padlen;
    int mode;
    int ctrlen;
    unsigned char ctr[128];
    unsigned char pad[128];
    symmetric_key key;
};

// src: reasoned (LibTomCrypt 1.17 ltc_cipher_descriptor; 0xc0 bytes per entry)
struct ltc_cipher_descriptor {
    char* name;
    unsigned char ID;
    int min_key_length;
    int max_key_length;
    int block_length;
    int default_rounds;
    int (*setup)(const unsigned char* key, int keylen, int num_rounds, symmetric_key* skey);
    int (*ecb_encrypt)(const unsigned char* pt, unsigned char* ct, symmetric_key* skey);
    int (*ecb_decrypt)(const unsigned char* ct, unsigned char* pt, symmetric_key* skey);
    int (*test)(void);
    void (*done)(symmetric_key* skey);
    int (*keysize)(int* keysize);
    void* accel_ecb_encrypt;
    void* accel_ecb_decrypt;
    void* accel_cbc_encrypt;
    void* accel_cbc_decrypt;
    int (*accel_ctr_encrypt)(const unsigned char* pt, unsigned char* ct, unsigned long blocks, unsigned char* IV, int mode, symmetric_key* skey);
    void* accel_lrw_encrypt;
    void* accel_lrw_decrypt;
    void* accel_ccm_memory;
    void* accel_gcm_memory;
    void* omac_memory;
    void* xcbc_memory;
    void* f9_memory;
    void* reserved_b0;
    void* reserved_b8;
};

extern ltc_cipher_descriptor DAT_14671cd50[];                 // src: reasoned (cipher_descriptor)
void FUN_1426b57b0(const char* v, const char* s, int d);       // src: reasoned (crypt_argchk)
int FUN_1426e2110(int idx);                                    // src: reasoned (cipher_is_valid)

// src: reasoned (ctr_encrypt)
int FUN_1426d4090(const unsigned char* pt, unsigned char* ct, unsigned long len, symmetric_CTR* ctr)
{
    int x, err;

    if (!(pt != 0)) { FUN_1426b57b0("pt != NULL", "src\\modes\\ctr\\ctr_encrypt.c", 33); }
    if (!(ct != 0)) { FUN_1426b57b0("ct != NULL", "src\\modes\\ctr\\ctr_encrypt.c", 34); }
    if (!(ctr != 0)) { FUN_1426b57b0("ctr != NULL", "src\\modes\\ctr\\ctr_encrypt.c", 35); }

    if ((err = FUN_1426e2110(ctr->cipher)) != 0) {
        return err;
    }

    /* is blocklen/padlen valid? */
    if (ctr->blocklen < 1 || ctr->blocklen > (int)sizeof(ctr->ctr) ||
        ctr->padlen < 0 || ctr->padlen > (int)sizeof(ctr->pad)) {
        return 16;
    }

    /* handle acceleration only if pad is empty, accelerator is present and length is >= a block size */
    if ((ctr->padlen == ctr->blocklen) && DAT_14671cd50[ctr->cipher].accel_ctr_encrypt != 0 && (len >= (unsigned long)ctr->blocklen)) {
        if ((err = DAT_14671cd50[ctr->cipher].accel_ctr_encrypt(pt, ct, len / ctr->blocklen, ctr->ctr, ctr->mode, &ctr->key)) != 0) {
            return err;
        }
        len %= ctr->blocklen;
    }

    while (len) {
        /* is the pad empty? */
        if (ctr->padlen == ctr->blocklen) {
            /* increment counter */
            if (ctr->mode == 0) {
                /* little-endian */
                for (x = 0; x < ctr->ctrlen; x++) {
                    ctr->ctr[x] = (ctr->ctr[x] + (unsigned char)1) & (unsigned char)255;
                    if (ctr->ctr[x] != (unsigned char)0) {
                        break;
                    }
                }
            } else {
                /* big-endian */
                for (x = ctr->blocklen - 1; x >= ctr->ctrlen; x--) {
                    ctr->ctr[x] = (ctr->ctr[x] + (unsigned char)1) & (unsigned char)255;
                    if (ctr->ctr[x] != (unsigned char)0) {
                        break;
                    }
                }
            }

            /* encrypt it */
            if ((err = DAT_14671cd50[ctr->cipher].ecb_encrypt(ctr->ctr, ctr->pad, &ctr->key)) != 0) {
                return err;
            }
            ctr->padlen = 0;
        }
        *ct++ = *pt++ ^ ctr->pad[ctr->padlen++];
        --len;
    }
    return 0;
}
}   // namespace f4m_1426d4090

// @f4 0x1426d4270
namespace f4m_1426d4270 {
extern "C" void FUN_1426b57b0(const char* cond, const char* file, int line);
extern "C" void FUN_1426d4090(void* ct, const void* pt, uint32_t len, void* ctr);

extern "C" void FUN_1426d4270(void* ct, const void* pt, uint32_t len, void* ctr)
{
    if (pt == nullptr) {
        FUN_1426b57b0("pt != NULL", "src\\modes\\ctr\\ctr_decrypt.c", 0x1e);
    }
    if (ct == nullptr) {
        FUN_1426b57b0("ct != NULL", "src\\modes\\ctr\\ctr_decrypt.c", 0x1f);
    }
    if (ctr == nullptr) {
        FUN_1426b57b0("ctr != NULL", "src\\modes\\ctr\\ctr_decrypt.c", 0x20);
    }
    FUN_1426d4090(ct, pt, len, ctr);
}
}   // namespace f4m_1426d4270

// @f4 0x1426d4310
namespace f4m_1426d4310 {
struct Cipher_1426d4310 {
    void (*done)(void* key);  // 00
    char pad08[0xb8];
};
extern Cipher_1426d4310 DAT_14671cd90[];
struct Counter_1426d4310 {
    int32_t cipher;   // 000
    char pad004[0x114];
    char key[8];      // 118
};
void FUN_1426b57b0(const char* file, const char* text, int line);
int FUN_1426e2110(int cipher);

// Finishes the CTR state (libtomcrypt ctr_done): checks the cipher, then runs its done hook on the key.
int FUN_1426d4310(Counter_1426d4310* ctr)
{
    if (!ctr) {
        FUN_1426b57b0("ctr != NULL", "src\x5cmodes\x5c" "ctr\x5c" "ctr_done.c", 27);
    }
    int error = FUN_1426e2110(ctr->cipher);
    if (error) {
        return error;
    }
    DAT_14671cd90[ctr->cipher].done(ctr->key);
    return 0;
}
}   // namespace f4m_1426d4310

// @f4 0x1426d4370
namespace f4m_1426d4370 {
struct CipherEntry_1426d4370
{
    const char* name;     
    uint64_t unk08;       
    uint64_t unk10;       
    uint64_t unk18;       
    uint64_t unk20;       
    uint64_t unk28;       
    uint64_t unk30;       
    uint64_t unk38;       
    uint64_t unk40;       
    uint64_t unk48;       
    uint64_t unk50;       
    uint64_t unk58;       
    uint64_t unk60;       
    uint64_t unk68;       
    uint64_t unk70;       
    uint64_t unk78;       
    uint64_t unk80;       
    uint64_t unk88;       
    uint64_t unk90;       
    uint64_t unk98;       
    uint64_t unka0;       
    uint64_t unka8;       
    uint64_t unkb0;       
    uint64_t unkb8;       
};

extern CipherEntry_1426d4370 DAT_14671cd50[];
extern char DAT_143073380[];
extern char DAT_1430733a8[];

void FUN_1426b57b0(const char*, const char*, int);

int FUN_1426d4370(const char* name)
{
    if (name == 0)
        FUN_1426b57b0(DAT_1430733a8, DAT_143073380, 26);

    int i = 0;
    CipherEntry_1426d4370* entry = DAT_14671cd50;
    for (; i < 32; ++i)
    {
        const char* candidate = entry->name;
        if (candidate != 0 && strcmp(candidate, name) == 0)
            return i;
        ++entry;
    }

    return -1;
}
}   // namespace f4m_1426d4370

// @f4 0x1426d43f0
namespace f4m_1426d43f0 {
struct CipherDescriptor {
    const char* name;
    uint8_t id;
    uint8_t unk09[7];
    void* functions[22];
};

extern CipherDescriptor DAT_14671cd50[32];

void FUN_1426b57b0(const char* expression, const char* file, int line);

// Adds a cipher to the descriptor table unless one with the same id is already registered; returns its slot or -1
// when the table is full.
int FUN_1426d43f0(const CipherDescriptor* cipher)
{
    if (cipher == NULL)
        FUN_1426b57b0("cipher != NULL", "src\\misc\\crypt\\crypt_register_cipher.c", 27);
    for (int x = 0; x < 32; x++) {
        if (DAT_14671cd50[x].name != NULL && DAT_14671cd50[x].id == cipher->id)
            return x;
    }
    for (int x = 0; x < 32; x++) {
        if (DAT_14671cd50[x].name == NULL) {
            memcpy(&DAT_14671cd50[x], cipher, sizeof(CipherDescriptor));
            return x;
        }
    }
    return -1;
}
}   // namespace f4m_1426d43f0

// @f4 0x1426d4550
#pragma push_macro("LOAD32H")
#pragma push_macro("RORc")
#pragma push_macro("byte")
namespace f4m_1426d4550 {
// LibTomCrypt (public domain) rijndael_setup, src/ciphers/aes/aes.c

typedef unsigned long ulong32;

extern "C" void FUN_1426b57b0(const char* v, const char* s, int d);

extern const char DAT_143067b80[];
extern const char DAT_143077e80[];
extern const char DAT_143077e98[];

extern const ulong32 DAT_143075170[256];
extern const ulong32 DAT_143075570[256];
extern const ulong32 DAT_143075970[256];
extern const ulong32 DAT_143075d70[256];

extern const ulong32 DAT_143076d70[256];
extern const ulong32 DAT_143077170[256];
extern const ulong32 DAT_143077570[256];
extern const ulong32 DAT_143077970[256];


struct rijndael_key {
    ulong32 eK[60], dK[60];
    int Nr;
};

union symmetric_key {
    rijndael_key rijndael;
};

enum {
    CRYPT_OK = 0,
    CRYPT_ERROR = 1,
    CRYPT_INVALID_KEYSIZE = 3,
    CRYPT_INVALID_ROUNDS = 4
};

#define byte(x, n) ((unsigned char)((x) >> (8 * (n))))

#define LOAD32H(x, y) { x = ((ulong32)((y)[0] & 255) << 24) | ((ulong32)((y)[1] & 255) << 16) | ((ulong32)((y)[2] & 255) << 8) | ((ulong32)((y)[3] & 255)); }

#define RORc(x, n) _lrotr(x, n)

static ulong32 setup_mix(ulong32 temp)
{
    return (DAT_143075d70[byte(temp, 2)]) ^
           (DAT_143075970[byte(temp, 1)]) ^
           (DAT_143075570[byte(temp, 0)]) ^
           (DAT_143075170[byte(temp, 3)]);
}

// src: PC_PDB_2019 0x1426d4550
int FUN_1426d4550(const unsigned char* key, int keylen, int num_rounds, symmetric_key* skey)
{
    static const ulong32 rcon[] = {
        0x01000000UL, 0x02000000UL, 0x04000000UL, 0x08000000UL, 0x10000000UL,
        0x20000000UL, 0x40000000UL, 0x80000000UL, 0x1B000000UL, 0x36000000UL
    };

    int i;
    ulong32 temp, *rk;
    ulong32 *rrk;

    if (!(key != 0)) FUN_1426b57b0(DAT_143067b80, DAT_143077e80, 129);
    if (!(skey != 0)) FUN_1426b57b0(DAT_143077e98, DAT_143077e80, 130);

    if (keylen != 16 && keylen != 24 && keylen != 32) {
        return CRYPT_INVALID_KEYSIZE;
    }

    if (num_rounds != 0 && num_rounds != (10 + ((keylen / 8) - 2) * 2)) {
        return CRYPT_INVALID_ROUNDS;
    }

    skey->rijndael.Nr = 10 + ((keylen / 8) - 2) * 2;

    i = 0;
    rk = skey->rijndael.eK;
    LOAD32H(rk[0], key);
    LOAD32H(rk[1], key + 4);
    LOAD32H(rk[2], key + 8);
    LOAD32H(rk[3], key + 12);
    if (keylen == 16) {
        for (;;) {
            temp = rk[3];
            rk[4] = rk[0] ^ setup_mix(temp) ^ rcon[i];
            rk[5] = rk[1] ^ rk[4];
            rk[6] = rk[2] ^ rk[5];
            rk[7] = rk[3] ^ rk[6];
            if (++i == 10) {
                break;
            }
            rk += 4;
        }
    } else if (keylen == 24) {
        LOAD32H(rk[4], key + 16);
        LOAD32H(rk[5], key + 20);
        for (;;) {
            temp = skey->rijndael.eK[rk - skey->rijndael.eK + 5];
            rk[6] = rk[0] ^ setup_mix(temp) ^ rcon[i];
            rk[7] = rk[1] ^ rk[6];
            rk[8] = rk[2] ^ rk[7];
            rk[9] = rk[3] ^ rk[8];
            if (++i == 8) {
                break;
            }
            rk[10] = rk[4] ^ rk[9];
            rk[11] = rk[5] ^ rk[10];
            rk += 6;
        }
    } else if (keylen == 32) {
        LOAD32H(rk[4], key + 16);
        LOAD32H(rk[5], key + 20);
        LOAD32H(rk[6], key + 24);
        LOAD32H(rk[7], key + 28);
        for (;;) {
            temp = skey->rijndael.eK[rk - skey->rijndael.eK + 7];
            rk[8] = rk[0] ^ setup_mix(temp) ^ rcon[i];
            rk[9] = rk[1] ^ rk[8];
            rk[10] = rk[2] ^ rk[9];
            rk[11] = rk[3] ^ rk[10];
            if (++i == 7) {
                break;
            }
            temp = rk[11];
            rk[12] = rk[4] ^ setup_mix(RORc(temp, 8));
            rk[13] = rk[5] ^ rk[12];
            rk[14] = rk[6] ^ rk[13];
            rk[15] = rk[7] ^ rk[14];
            rk += 8;
        }
    } else {
        return CRYPT_ERROR;
    }

    rk = skey->rijndael.dK;
    rrk = skey->rijndael.eK + (28 + keylen) - 4;

    *rk++ = *rrk++;
    *rk++ = *rrk++;
    *rk++ = *rrk++;
    *rk = *rrk;
    rk -= 3;
    rrk -= 3;

    for (i = 1; i < skey->rijndael.Nr; i++) {
        rrk -= 4;
        rk += 4;
        temp = rrk[0];
        rk[0] =
            DAT_143076d70[byte(temp, 3)] ^
            DAT_143077170[byte(temp, 2)] ^
            DAT_143077570[byte(temp, 1)] ^
            DAT_143077970[byte(temp, 0)];
        temp = rrk[1];
        rk[1] =
            DAT_143076d70[byte(temp, 3)] ^
            DAT_143077170[byte(temp, 2)] ^
            DAT_143077570[byte(temp, 1)] ^
            DAT_143077970[byte(temp, 0)];
        temp = rrk[2];
        rk[2] =
            DAT_143076d70[byte(temp, 3)] ^
            DAT_143077170[byte(temp, 2)] ^
            DAT_143077570[byte(temp, 1)] ^
            DAT_143077970[byte(temp, 0)];
        temp = rrk[3];
        rk[3] =
            DAT_143076d70[byte(temp, 3)] ^
            DAT_143077170[byte(temp, 2)] ^
            DAT_143077570[byte(temp, 1)] ^
            DAT_143077970[byte(temp, 0)];
    }

    rrk -= 4;
    rk += 4;
    *rk++ = *rrk++;
    *rk++ = *rrk++;
    *rk++ = *rrk++;
    *rk = *rrk;

    return CRYPT_OK;
}
}   // namespace f4m_1426d4550
#pragma pop_macro("LOAD32H")
#pragma pop_macro("RORc")
#pragma pop_macro("byte")

// @f4 0x1426d4d00
#pragma push_macro("LOAD32H")
#pragma push_macro("LTC_ARGCHK")
#pragma push_macro("STORE32H")
#pragma push_macro("Te0")
#pragma push_macro("Te1")
#pragma push_macro("Te2")
#pragma push_macro("Te3")
#pragma push_macro("byte")
namespace f4m_1426d4d00 {
// LibTomCrypt AES (Rijndael): encrypts one 16-byte block with an expanded key.
// src: strings in the executable ("src\ciphers\aes\aes.c", "pt != NULL", "ct != NULL", "skey != NULL");
// this is LibTomCrypt's rijndael_ecb_encrypt (table-driven build, LTC_SMALL_CODE off).

typedef unsigned int ulong32;

struct rijndael_key
{
    ulong32 eK[60];  // 000 encryption round keys
    ulong32 dK[60];  // 0F0 decryption round keys
    int Nr;          // 1E0 number of rounds
};

union symmetric_key
{
    rijndael_key rijndael;
};

enum
{
    CRYPT_OK = 0
};

void FUN_1426b57b0(const char* expression, const char* file, int line);  // crypt_argchk

// The original passes __LINE__ of aes.c; the line numbers are written out here.
#define LTC_ARGCHK(x, line) if (!(x)) { FUN_1426b57b0(#x, "src\\ciphers\\aes\\aes.c", line); }

extern const ulong32 DAT_143073570[256];  // TE0
extern const ulong32 DAT_143074570[256];  // TE1
extern const ulong32 DAT_143074970[256];  // TE2
extern const ulong32 DAT_143074d70[256];  // TE3
extern const ulong32 DAT_143075170[256];  // Te4_0
extern const ulong32 DAT_143075570[256];  // Te4_1
extern const ulong32 DAT_143075970[256];  // Te4_2
extern const ulong32 DAT_143075d70[256];  // Te4_3

#define Te0(x) DAT_143073570[x]
#define Te1(x) DAT_143074570[x]
#define Te2(x) DAT_143074970[x]
#define Te3(x) DAT_143074d70[x]

#define byte(x, n) ((unsigned char)((x) >> (8 * (n))))

#define LOAD32H(x, y) do { x = ((ulong32)((y)[0] & 255) << 24) | ((ulong32)((y)[1] & 255) << 16) | ((ulong32)((y)[2] & 255) << 8) | ((ulong32)((y)[3] & 255)); } while (0)
#define STORE32H(x, y) do { (y)[0] = (unsigned char)(((x) >> 24) & 255); (y)[1] = (unsigned char)(((x) >> 16) & 255); (y)[2] = (unsigned char)(((x) >> 8) & 255); (y)[3] = (unsigned char)((x) & 255); } while (0)

int FUN_1426d4d00(const unsigned char* pt, unsigned char* ct, symmetric_key* skey)
{
    ulong32 s0, s1, s2, s3, t0, t1, t2, t3, *rk;
    int Nr, r;

    LTC_ARGCHK(pt != NULL, 294);
    LTC_ARGCHK(ct != NULL, 295);
    LTC_ARGCHK(skey != NULL, 296);

    Nr = skey->rijndael.Nr;
    rk = skey->rijndael.eK;

    // map byte array block to cipher state and add initial round key
    LOAD32H(s0, pt); s0 ^= rk[0];
    LOAD32H(s1, pt + 4); s1 ^= rk[1];
    LOAD32H(s2, pt + 8); s2 ^= rk[2];
    LOAD32H(s3, pt + 12); s3 ^= rk[3];

    // Nr - 1 full rounds
    r = Nr >> 1;
    for (;;) {
        t0 = Te0(byte(s0, 3)) ^ Te1(byte(s1, 2)) ^ Te2(byte(s2, 1)) ^ Te3(byte(s3, 0)) ^ rk[4];
        t1 = Te0(byte(s1, 3)) ^ Te1(byte(s2, 2)) ^ Te2(byte(s3, 1)) ^ Te3(byte(s0, 0)) ^ rk[5];
        t2 = Te0(byte(s2, 3)) ^ Te1(byte(s3, 2)) ^ Te2(byte(s0, 1)) ^ Te3(byte(s1, 0)) ^ rk[6];
        t3 = Te0(byte(s3, 3)) ^ Te1(byte(s0, 2)) ^ Te2(byte(s1, 1)) ^ Te3(byte(s2, 0)) ^ rk[7];

        rk += 8;
        if (--r == 0) {
            break;
        }

        s0 = Te0(byte(t0, 3)) ^ Te1(byte(t1, 2)) ^ Te2(byte(t2, 1)) ^ Te3(byte(t3, 0)) ^ rk[0];
        s1 = Te0(byte(t1, 3)) ^ Te1(byte(t2, 2)) ^ Te2(byte(t3, 1)) ^ Te3(byte(t0, 0)) ^ rk[1];
        s2 = Te0(byte(t2, 3)) ^ Te1(byte(t3, 2)) ^ Te2(byte(t0, 1)) ^ Te3(byte(t1, 0)) ^ rk[2];
        s3 = Te0(byte(t3, 3)) ^ Te1(byte(t0, 2)) ^ Te2(byte(t1, 1)) ^ Te3(byte(t2, 0)) ^ rk[3];
    }

    // apply last round and map cipher state to byte array block
    s0 = (DAT_143075d70[byte(t0, 3)]) ^ (DAT_143075970[byte(t1, 2)]) ^ (DAT_143075570[byte(t2, 1)]) ^ (DAT_143075170[byte(t3, 0)]) ^ rk[0];
    STORE32H(s0, ct);
    s1 = (DAT_143075d70[byte(t1, 3)]) ^ (DAT_143075970[byte(t2, 2)]) ^ (DAT_143075570[byte(t3, 1)]) ^ (DAT_143075170[byte(t0, 0)]) ^ rk[1];
    STORE32H(s1, ct + 4);
    s2 = (DAT_143075d70[byte(t2, 3)]) ^ (DAT_143075970[byte(t3, 2)]) ^ (DAT_143075570[byte(t0, 1)]) ^ (DAT_143075170[byte(t1, 0)]) ^ rk[2];
    STORE32H(s2, ct + 8);
    s3 = (DAT_143075d70[byte(t3, 3)]) ^ (DAT_143075970[byte(t0, 2)]) ^ (DAT_143075570[byte(t1, 1)]) ^ (DAT_143075170[byte(t2, 0)]) ^ rk[3];
    STORE32H(s3, ct + 12);

    return CRYPT_OK;
}
}   // namespace f4m_1426d4d00
#pragma pop_macro("LOAD32H")
#pragma pop_macro("LTC_ARGCHK")
#pragma pop_macro("STORE32H")
#pragma pop_macro("Te0")
#pragma pop_macro("Te1")
#pragma pop_macro("Te2")
#pragma pop_macro("Te3")
#pragma pop_macro("byte")
