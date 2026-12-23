// src/f4staging/f4blk_1426d0000_5_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1426d5970
namespace f4m_1426d5970 {
struct RijndaelTestVector  // src: reasoned
{
    int keylen;
    unsigned char key[32];
    unsigned char pt[16];
    unsigned char ct[16];
};

struct SymmetricKey  // src: reasoned
{
    unsigned char bytes[4256];
};

extern const RijndaelTestVector DAT_143077da0[];

extern "C" void zeromem(void* buffer, size_t size);
extern "C" int FUN_1426d4550(const unsigned char* key, int keylen, int numRounds, SymmetricKey* skey);
extern "C" void FUN_1426d4d00(const unsigned char* pt, unsigned char* ct, SymmetricKey* skey);
extern "C" void rijndael_ecb_decrypt(const unsigned char* ct, unsigned char* pt, SymmetricKey* skey);

int rijndael_test()  // src: PDB 1.10.155
{
    unsigned char tmp[2][16];
    SymmetricKey key;
    int err;
    __int64 y;
    for (int i = 0; i < 3; ++i)
    {
        zeromem(&key, sizeof(key));
        if ((err = FUN_1426d4550(DAT_143077da0[i].key, DAT_143077da0[i].keylen, 0, &key)) != 0)
            return err;

        FUN_1426d4d00(DAT_143077da0[i].pt, tmp[0], &key);
        rijndael_ecb_decrypt(tmp[0], tmp[1], &key);
        if (memcmp(tmp[0], DAT_143077da0[i].ct, 16) || memcmp(tmp[1], DAT_143077da0[i].pt, 16))
            return 5;

        for (y = 0; y < 16; ++y)
            tmp[0][y] = 0;
        for (y = 0; y < 1000; ++y)
            FUN_1426d4d00(tmp[0], tmp[0], &key);
        for (y = 0; y < 1000; ++y)
            rijndael_ecb_decrypt(tmp[0], tmp[0], &key);
        for (y = 0; y < 16; ++y)
            if (tmp[0][y] != 0)
                return 5;
    }
    return 0;
}
}   // namespace f4m_1426d5970

// @f4 0x1426d5c00
namespace f4m_1426d5c00 {
extern "C" {
    extern void (*DAT_1465a34c0)(void* ptr) throw();
    void FUN_1426104d0(void* ring, const void* item) throw(...);
    void FUN_14260cf40(void* dst, const void* src) throw(...);
    void FUN_14260d1c0(void* dst, const void* src) throw(...);
}

struct BNetBuf_1426d5c00 {
    void* ptr;
    void* cur;
    uint64_t cap;
    uint64_t len;
    uint16_t flags;
    uint8_t pad22[0x5e];

    BNetBuf_1426d5c00() : ptr(0), cap(0), len(0), flags(0) { cur = ptr; }
    ~BNetBuf_1426d5c00() throw() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct Entry2040_1426d5c00 {
    BNetBuf_1426d5c00 s0;
    BNetBuf_1426d5c00 s1;
    uint8_t pad100[0x1f40];
};

struct Ring_1426d5c00 {
    Entry2040_1426d5c00* end;
    Entry2040_1426d5c00* begin;
    uint64_t pad10;
    uint64_t cap;

    Entry2040_1426d5c00* Back() {
        Entry2040_1426d5c00* e = end;
        uint64_t c = cap;
        if (e != begin) {
            return (e - 1) + c;
        }
        return reinterpret_cast<Entry2040_1426d5c00*>(reinterpret_cast<uint8_t*>(this) - 0x2020) + c;
    }
};

struct Container_1426d5c00 {
    uint8_t pad00[0x1198];
    Ring_1426d5c00 ring;
};

// Appends a key-value entry to the BNet ring buffer and populates both buffer fields.
// src: reasoned name
void AppendKV_1426d5c00(Container_1426d5c00* self, const void* pKey, const void* pVal) {
    {
        Entry2040_1426d5c00 tmp;
        FUN_1426104d0(&self->ring, &tmp);
    }
    BNetBuf_1426d5c00* s0 = &self->ring.Back()->s0;
    s0->len = 0;
    s0->flags = 0;
    s0->cur = s0->ptr;
    FUN_14260cf40(s0, pKey);

    BNetBuf_1426d5c00* s1 = &self->ring.Back()->s1;
    s1->len = 0;
    s1->flags = 0;
    s1->cur = s1->ptr;
    FUN_14260d1c0(s1, pVal);
}
}   // namespace f4m_1426d5c00

// @f4 0x1426d5d60
namespace f4m_1426d5d60 {
extern "C" {
    extern void (*DAT_1465a34c0)(void* ptr) throw();
    void FUN_1426104d0(void* ring, const void* item) throw(...);
    void FUN_14260cf40(void* dst, const void* src) throw(...);
    void FUN_14260d1c0(void* dst, const void* src) throw(...);
}

struct BNetBuf_1426d5d60 {
    void* ptr;
    void* cur;
    uint64_t cap;
    uint64_t len;
    uint16_t flags;
    uint8_t pad22[0x5e];

    BNetBuf_1426d5d60() : ptr(0), cap(0), len(0), flags(0) { cur = ptr; }
    ~BNetBuf_1426d5d60() throw() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct Entry2040_1426d5d60 {
    BNetBuf_1426d5d60 s0;
    BNetBuf_1426d5d60 s1;
    uint8_t pad100[0x1f40];
};

struct Ring_1426d5d60 {
    Entry2040_1426d5d60* end;
    Entry2040_1426d5d60* begin;
    uint64_t pad10;
    uint64_t cap;

    Entry2040_1426d5d60* Back() {
        Entry2040_1426d5d60* e = end;
        uint64_t c = cap;
        if (e != begin) {
            return (e - 1) + c;
        }
        return reinterpret_cast<Entry2040_1426d5d60*>(reinterpret_cast<uint8_t*>(this) - 0x2020) + c;
    }
};

struct Container_1426d5d60 {
    uint8_t pad00[0x1198];
    Ring_1426d5d60 ring;
};

// Appends a key-value entry to the BNet ring buffer and populates both buffer fields.
// src: reasoned name
void AppendKV_1426d5d60(Container_1426d5d60* self, const void* pKey, const void* pVal) {
    {
        Entry2040_1426d5d60 tmp;
        FUN_1426104d0(&self->ring, &tmp);
    }
    BNetBuf_1426d5d60* s0 = &self->ring.Back()->s0;
    s0->len = 0;
    s0->flags = 0;
    s0->cur = s0->ptr;
    FUN_14260cf40(s0, pKey);

    BNetBuf_1426d5d60* s1 = &self->ring.Back()->s1;
    s1->len = 0;
    s1->flags = 0;
    s1->cur = s1->ptr;
    FUN_14260d1c0(s1, pVal);
}
}   // namespace f4m_1426d5d60

// @f4 0x1426d5ec0
namespace f4m_1426d5ec0 {
extern "C" {
    extern void (*DAT_1465a34c0)(void* ptr) throw();
    void FUN_1426104d0(void* ring, const void* item) throw(...);
    void FUN_14260cf40(void* dst, const void* src) throw(...);
    void FUN_14260d1c0(void* dst, const void* src) throw(...);
}

struct BNetBuf_1426d5ec0 {
    void* ptr;
    void* cur;
    uint64_t cap;
    uint64_t len;
    uint16_t flags;
    uint8_t pad22[0x5e];

    BNetBuf_1426d5ec0() : ptr(0), cap(0), len(0), flags(0) { cur = ptr; }
    ~BNetBuf_1426d5ec0() throw() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct Entry2040_1426d5ec0 {
    BNetBuf_1426d5ec0 s0;
    BNetBuf_1426d5ec0 s1;
    uint8_t pad100[0x1f40];
};

struct Ring_1426d5ec0 {
    Entry2040_1426d5ec0* end;
    Entry2040_1426d5ec0* begin;
    uint64_t pad10;
    uint64_t cap;

    Entry2040_1426d5ec0* Back() {
        Entry2040_1426d5ec0* e = end;
        uint64_t c = cap;
        if (e != begin) {
            return (e - 1) + c;
        }
        return reinterpret_cast<Entry2040_1426d5ec0*>(reinterpret_cast<uint8_t*>(this) - 0x2020) + c;
    }
};

struct Container_1426d5ec0 {
    uint8_t pad00[0x1198];
    Ring_1426d5ec0 ring;
};

// Appends a key-value entry to the BNet ring buffer and populates both buffer fields.
// src: reasoned name
void AppendKV_1426d5ec0(Container_1426d5ec0* self, const void* pKey, const void* pVal) {
    {
        Entry2040_1426d5ec0 tmp;
        FUN_1426104d0(&self->ring, &tmp);
    }
    BNetBuf_1426d5ec0* s0 = &self->ring.Back()->s0;
    s0->len = 0;
    s0->flags = 0;
    s0->cur = s0->ptr;
    FUN_14260cf40(s0, pKey);

    BNetBuf_1426d5ec0* s1 = &self->ring.Back()->s1;
    s1->len = 0;
    s1->flags = 0;
    s1->cur = s1->ptr;
    FUN_14260d1c0(s1, pVal);
}
}   // namespace f4m_1426d5ec0
