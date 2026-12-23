// src/f4staging/f4blk_1426c0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <algorithm>
#include <cstring>
#include <stdlib.h>

// @f4 0x1426cd000
namespace f4m_1426cd000 {
// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

void FUN_142684270(Url* url, const char* text);

namespace bnet
{
namespace Entitlements
{
class SearchParameters;
}
}

void FUN_1426ccba0(Url* url, const bnet::Entitlements::SearchParameters& parameters);

class FUN_14260c320
{
public:
    FUN_14260c320(const char* text) { FUN_142684270(this, text); }
    ~FUN_14260c320();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
namespace Entitlements
{
namespace EntitlementsUtil
{
// src: PDB 1.10.155 0x1426cd000
Url BuildSearchUrl(const char* basePath, const SearchParameters& parameters)
{
    Url url(basePath);
    FUN_1426ccba0(&url, parameters);
    return url;
}
}
}
}
}   // namespace f4m_1426cd000

// @f4 0x1426cd060
namespace f4m_1426cd060 {
struct Source
{
    uint8_t pad0[8];
    int value; // +0x8
    uint8_t valid; // +0xc
};

struct Dest
{
    int value; // +0x0
    uint8_t flag; // +0x4
};

struct DeadLocal
{
    volatile int value; // +0x0
    uint64_t other; // +0x8
};

Dest* FUN_1426cd060(Source* src, Dest* dst)
{
    DeadLocal dead;
    dead.value = 0;
    dst->flag = src->valid;
    if (src->valid != 0)
    {
        dst->value = src->value;
    }
    return dst;
}
}   // namespace f4m_1426cd060

// @f4 0x1426cd0c0
namespace f4m_1426cd0c0 {
class Src
{
public:
    uint8_t pad0[0x10];
    int value;
    uint8_t flag;
};

class Dst
{
public:
    int value;
    uint8_t flag;
};

struct Local
{
    volatile int value; // +0x0
    int f4; // +0x4
    int f8; // +0x8
    int fc; // +0xc
};

Dst* FUN_1426cd0c0(Src* src, Dst* dst)
{
    uint8_t flag = src->flag;
    Local local;
    local.value = 0;
    dst->flag = flag;
    if (src->flag != 0)
    {
        dst->value = src->value;
    }
    return dst;
}
}   // namespace f4m_1426cd0c0

// @f4 0x1426cd120
namespace f4m_1426cd120 {
// src: PDB 1.10.155 0x1426cd120
struct Src { char pad[0x260]; uint32_t value; uint8_t has; };

struct Opt { volatile uint32_t value; uint8_t has; };
Opt* FUN_1426cd120(Src* src, Opt* out) {
    Opt tmp[2]; tmp[0].value = 0;
    out->has = src->has;
    if (src->has) out->value = src->value;
    return out;
}
}   // namespace f4m_1426cd120

// @f4 0x1426cd150
namespace f4m_1426cd150 {
// src: PDB 1.10.155 0x1426cd150
struct Src { char pad[0x268]; uint32_t value; uint8_t has; };

struct Opt { volatile uint32_t value; uint8_t has; };
Opt* FUN_1426cd150(Src* src, Opt* out) {
    Opt tmp[2]; tmp[0].value = 0;
    out->has = src->has;
    if (src->has) out->value = src->value;
    return out;
}
}   // namespace f4m_1426cd150

// @f4 0x1426cd180
namespace f4m_1426cd180 {
struct OptionalValue {
  volatile int value;
  uint64_t reserved1;
  OptionalValue() : value(0) {}
};

uint32_t * FUN_1426cd180(int64_t argument1,uint32_t *argument2)
{
  OptionalValue result;
  *(uint8_t *)(argument2 + 1) = *(uint8_t *)(argument1 + 0x1c);
  if (*(char *)(argument1 + 0x1c) != '\0') {
    *argument2 = *(uint32_t *)(argument1 + 0x18);
  }
  return argument2;
}
}   // namespace f4m_1426cd180

// @f4 0x1426cd1b0
namespace f4m_1426cd1b0 {
class Optional
{
public:
    int value;
    uint8_t has;
};

struct ZeroCell
{
    volatile int value;
    int a;
    int b;
};

Optional* FUN_1426cd1b0(Optional* source, Optional* target)
{
    uint8_t flag = source->has;
    ZeroCell cell;
    cell.value = 0;
    target->has = flag;
    if (source->has != 0)
    {
        target->value = source->value;
    }
    return target;
}
}   // namespace f4m_1426cd1b0

// @f4 0x1426cd230
namespace f4m_1426cd230 {
// The value of one base64 digit. Both alphabets are accepted: '+' and '/' of the standard one and '-' and '_' of the
// URL-safe one. A character outside them clears *valid and comes back unchanged.
static inline unsigned char DecodeDigit(unsigned char digit, int* valid)
{
    if (digit >= 'A' && digit <= 'Z')
        digit = digit - 'A';
    else if (digit >= 'a' && digit <= 'z')
        digit = digit - 'a' + 26;
    else if (digit >= '0' && digit <= '9')
        digit = digit - '0' + 52;
    else if (digit == '+' || digit == '-')
        digit = 62;
    else if (digit == '/' || digit == '_')
        digit = 63;
    else
        *valid = 0;
    return digit;
}

// src: PDB 1.10.155 (function name)
// Decodes length base64 characters from text into out and returns the number of bytes written; with no output
// buffer, returns the size the decoded data needs. A newline may stand before any group of four digits (the text is
// broken into lines of 76). *valid is cleared when a character is not a base64 digit.
extern "C" size_t base64_decode_bhvr(const char* text, unsigned char* out, size_t length, int* valid)
{
    *valid = 1;
    if (text[length - 1] == '=')
    {
        --length;
        if (text[length - 1] == '=')
            --length;
    }

    size_t groups = length / 4;
    size_t tail = length % 4;

    if (out == NULL)
    {
        if (length >= 77 && text[76] == '\n')
            length -= length / 77;
        size_t lastGroup = length % 4;
        size_t size = length / 4 * 3;
        if (lastGroup == 2)
            size += 1;
        else if (lastGroup == 3)
            size += 2;
        return size;
    }

    size_t written = 0;
    size_t read;
    for (read = 0; read < groups * 4; read += 4)
    {
        if (text[read] == '\n')
            ++read;
        out[written] = (DecodeDigit(text[read], valid) << 2) | ((DecodeDigit(text[read + 1], valid) >> 4) & 3);
        out[written + 1] = (DecodeDigit(text[read + 1], valid) << 4) | (DecodeDigit(text[read + 2], valid) >> 2);
        out[written + 2] = (DecodeDigit(text[read + 2], valid) << 6) | DecodeDigit(text[read + 3], valid);
        written += 3;
    }

    if (tail == 2)
    {
        out[written++] = (DecodeDigit(text[read], valid) << 2) | ((DecodeDigit(text[read + 1], valid) >> 4) & 3);
        return written;
    }
    if (tail == 3)
    {
        out[written++] = (DecodeDigit(text[read], valid) << 2) | ((DecodeDigit(text[read + 1], valid) >> 4) & 3);
        out[written++] = (DecodeDigit(text[read + 1], valid) << 4) | (DecodeDigit(text[read + 2], valid) >> 2);
        return written;
    }
    return written;
}
}   // namespace f4m_1426cd230

// @f4 0x1426cd6e0
namespace f4m_1426cd6e0 {
// src: table of Base64 encoding characters
extern "C" const char DAT_143072830[64];

// src: reasoned from the Base64 encoding and adjacent base64_decode_bhvr
extern "C" size_t base64_encode_bhvr(const unsigned char* input, char* output, size_t inputSize, int wrapLines)
{
    // Each 76-character line encodes 57 input bytes.
    const size_t groups = inputSize / 3;
    const size_t fullBytes = groups * 3;
    const size_t remaining = inputSize - fullBytes;
    size_t lineBreaks = 0;

    if (output == NULL) {
        size_t outputSize = groups * 4;
        if (remaining != 0) {
            outputSize += 4;
        }
        const size_t lineBreakCount = wrapLines ? inputSize / 57 : 0;
        if (wrapLines) {
            return outputSize + lineBreakCount;
        }
        return outputSize;
    }

    size_t inputOffset = 0;
    size_t outputSize = 0;
    for (; inputOffset < fullBytes; inputOffset += 3, outputSize += 4) {
        output[outputSize] = DAT_143072830[input[inputOffset] >> 2];
        output[outputSize + 1] =
            DAT_143072830[((input[inputOffset] & 3) << 4) | (static_cast<size_t>(input[inputOffset + 1]) >> 4)];
        output[outputSize + 2] =
            DAT_143072830[((input[inputOffset + 1] & 15) << 2) | (input[inputOffset + 2] >> 6)];
        output[outputSize + 3] = DAT_143072830[input[inputOffset + 2] & 63];

        if ((outputSize + 4 - lineBreaks) % 76 == 0 && wrapLines) {
            output[outputSize + 4] = '\n';
            ++outputSize;
            ++lineBreaks;
        }
    }

    if (remaining == 1) {
        output[outputSize] = DAT_143072830[input[inputOffset] >> 2];
        output[outputSize + 1] = DAT_143072830[(input[inputOffset] & 3) << 4];
        output[outputSize + 2] = '=';
        output[outputSize + 3] = '=';
        return outputSize + 4;
    }
    if (remaining == 2) {
        output[outputSize] = DAT_143072830[input[inputOffset] >> 2];
        output[outputSize + 1] =
            DAT_143072830[((input[inputOffset] & 3) << 4) | (static_cast<size_t>(input[inputOffset + 1]) >> 4)];
        output[outputSize + 2] = DAT_143072830[(input[inputOffset + 1] & 15) << 2];
        output[outputSize + 3] = '=';
        return outputSize + 4;
    }
    return outputSize;
}
}   // namespace f4m_1426cd6e0

// @f4 0x1426cd970
namespace f4m_1426cd970 {
// src: PC_PDB_2019 0x1426cd970
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1426cd970 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1426cd970();
};

void FUN_1426cdaa0(void* apThis);

FixedVectorImpl2_1426cd970::FixedVectorImpl2_1426cd970()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_1426cdaa0(this);
}
}   // namespace f4m_1426cd970

// @f4 0x1426cd9b0
namespace f4m_1426cd9b0 {
// src: PC_PDB_2019 0x1426cd9b0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1426cd9b0 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1426cd9b0();
};

void FUN_1426cdaa0(void* apThis);

FixedVectorImpl2_1426cd9b0::FixedVectorImpl2_1426cd9b0()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_1426cdaa0(this);
}
}   // namespace f4m_1426cd9b0

// @f4 0x1426cd9f0
namespace f4m_1426cd9f0 {
// src: reasoned name. Builds a request record: its text (a fixed 6000-byte string that moves to the heap when it
// grows past it), a count set to 1 and a zeroed parameter block whose last pointer is taken from the caller.

// src: shared symbol map (DynFixedString_1426cdaa0: a fixed 6000-byte buffer that moves to a heap vector when it
// grows past it)
class DynFixedString_1426cdaa0
{
public:
    DynFixedString_1426cdaa0(const char* str, size_t len) : uiLength(0)
    {
        cBuffer[0] = 0;
        kHeap.clear();
        Append(str, len);
    }
    ~DynFixedString_1426cdaa0() {}

    void Append(const char* str, size_t len);

    std::vector<char> kHeap;   // +000
    size_t uiLength;           // +018
    char cBuffer[6000];        // +020
};

// The zeroed parameter block of the record.
struct RequestParams_1426cd9f0
{
    RequestParams_1426cd9f0() : pUnk00(0), pUnk08(0), pUnk10(0), pUnk18(0), pUnk20(0), pUnk28(0), pUnk30(0), pContext(0), bDone(false) {}

    void* pUnk00;
    void* pUnk08;
    void* pUnk10;
    void* pUnk18;
    void* pUnk20;
    void* pUnk28;
    void* pUnk30;
    void* pContext;   // +38
    bool bDone;       // +40
};

class Request_1426cd9f0
{
public:
    Request_1426cd9f0(const char* str, size_t len, void* const& arContext);

    DynFixedString_1426cdaa0 kText;     // +0000
    int32_t iCount;                     // +1790
    RequestParams_1426cd9f0 kParams;    // +1798
};

Request_1426cd9f0::Request_1426cd9f0(const char* str, size_t len, void* const& arContext) :
    kText(str, len),
    iCount(1)
{
    kParams.pContext = arContext;
}
}   // namespace f4m_1426cd9f0

// @f4 0x1426cdaa0
namespace f4m_1426cdaa0 {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern char DAT_1430383c0[];
extern void FUN_142577820(int32_t level, const char* tag, const char* msg);

struct DynFixedString_1426cdaa0 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x1770];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x176f);
    }

    // src: reasoned name (append character range to inline-or-heap fixed string)
    void Append(const char* src, size_t count);
};

extern void FUN_14259b0e0(DynFixedString_1426cdaa0* self, size_t needed);

void DynFixedString_1426cdaa0::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        bool isHeap = (m_heapEnd - m_heapStart) != 0;
        size_t newLen = m_length + count;
        if (isHeap || newLen > Capacity()) {
            FUN_14259b0e0(this, newLen + 1);
            if (!isHeap) {
                memcpy(m_heapStart, m_inlineBuf, m_length + 1);
                m_inlineBuf[0] = '\0';
            }
            memcpy(m_heapStart + m_length, src, count);
            m_heapStart[newLen] = '\0';
            m_length = newLen;
        } else {
            size_t copyLen = std::min(Capacity() - m_length, count);
            memcpy(m_inlineBuf + m_length, src, copyLen);
            m_length += copyLen;
            m_inlineBuf[m_length] = '\0';
        }
    } else if (count != 0) {
        if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace f4m_1426cdaa0

// @f4 0x1426cdc20
namespace f4m_1426cdc20 {
// src: PC_PDB_2019 0x1426cdc20 (declaration types; jRead callee name from the PDB)

struct jReadElement
{
    int dataType;
    int elements;
    int bytelen;
    void* pValue;
};

namespace bnet
{
    struct ElementNode;
}

__int64 jRead(char* pJson, char* pQuery, jReadElement* pResult, bnet::ElementNode* pNode);

struct DynFixedString1426cdc20
{
    char* m_begin;
    char* m_end;
    char* m_capacityEnd;
    size_t m_size;
    char m_buffer[6000];

    size_t capacity() const { return m_capacityEnd - m_begin; }
    bool dynamic() const { return capacity() != 0; }
    char* c_str() { return dynamic() ? m_begin : m_buffer; }
};

struct ElementNode1426cdc20
{
    int type;
    uint64_t data[8];
};

struct FUN_1426cdc20
{
    DynFixedString1426cdc20 m_body;
    ElementNode1426cdc20 m_root;
    bool m_parsed;

    void Parse();
};

void FUN_1426cdc20::Parse()
{
    if (!m_parsed) {
        m_parsed = true;
        char query = 0;
        jReadElement element;
        jRead(m_body.c_str(), &query, &element, (bnet::ElementNode*)&m_root);
    }
}
}   // namespace f4m_1426cdc20

// @f4 0x1426cdcf0
namespace f4m_1426cdcf0 {
struct Slot_1426cdcf0 {
    void* handler;
    char pad08[0x78];
};
extern Slot_1426cdcf0 DAT_1466a3c30[32];

// 0 when slot index (0-31) of the table at 0x1466a3c30 has a handler, otherwise 11.
uint32_t FUN_1426cdcf0(int32_t index)
{
    if (static_cast<uint32_t>(index) <= 31 && DAT_1466a3c30[index].handler) {
        return 0;
    }
    return 11;
}
}   // namespace f4m_1426cdcf0

// @f4 0x1426cdd20
namespace f4m_1426cdd20 {
void FUN_1426b57b0(const char* expression, const char* file, uint32_t line);
int FUN_1426cdcf0(int hash);
int FUN_1426e1220(int hash, const uint8_t* in, uint32_t inlen, uint8_t* out, uint32_t* outlen);
extern "C" void zeromem(void* out, size_t outlen);

extern "C" __declspec(dllimport) void* malloc(size_t size);
extern "C" __declspec(dllimport) void free(void* ptr);

// src: LibTomCrypt src/mac/hmac/hmac_init.c (string in function)
struct hmac_state
{
    uint8_t md[0x110];
    int hash;
    uint8_t hashStatePadding[0x114];
    uint8_t* key;
};

// src: LibTomCrypt hash_descriptor table layout
struct ltc_hash_descriptor
{
    const char* name;
    uint8_t id;
    uint8_t pad09[3];
    uint32_t hashsize;
    uint32_t blocksize;
    uint8_t oidAndReserved[0x44];
    int (*init)(hmac_state* md);
    int (*process)(hmac_state* md, const uint8_t* in, uint32_t inlen);
    int (*done)(hmac_state* md, uint8_t* out);
    int (*test)(void);
    int (*hmac_block)(const uint8_t* key, uint32_t keylen, const uint8_t* in, uint32_t inlen,
                      uint8_t* out, uint32_t* outlen);
};

extern "C" ltc_hash_descriptor DAT_1466a3c30[];

// src: LibTomCrypt src/mac/hmac/hmac_init.c
extern "C" int hmac_init(hmac_state* hmac, int hash, const uint8_t* key, uint32_t keylen)
{
    if (!hmac)
        FUN_1426b57b0("hmac != NULL", "src\\mac\\hmac\\hmac_init.c", 37);
    if (!key)
        FUN_1426b57b0("key != NULL", "src\\mac\\hmac\\hmac_init.c", 38);

    int err = FUN_1426cdcf0(hash);
    if (err != 0)
        return err;

    hmac->hash = hash;
    uint32_t hashsize = DAT_1466a3c30[hash].hashsize;
    if (keylen == 0)
        return 3;

    uint32_t blocksize = DAT_1466a3c30[hash].blocksize;
    uint8_t* buf = (uint8_t*)malloc(blocksize);
    if (!buf)
        return 13;

    hmac->key = (uint8_t*)malloc(blocksize);
    if (!hmac->key)
    {
        free(buf);
        return 13;
    }

    if (keylen > DAT_1466a3c30[hash].blocksize)
    {
        uint32_t z = DAT_1466a3c30[hash].blocksize;
        err = FUN_1426e1220(hash, key, keylen, hmac->key, &z);
        if (err != 0)
            goto LBL_ERR;
        if (hashsize < DAT_1466a3c30[hash].blocksize)
        {
            uint32_t zeroCount = DAT_1466a3c30[hash].blocksize - hashsize;
            zeromem(hmac->key + hashsize, zeroCount);
        }
    }
    else
    {
        memcpy(hmac->key, key, keylen);
        if (keylen < DAT_1466a3c30[hash].blocksize)
        {
            uint32_t zeroCount = DAT_1466a3c30[hash].blocksize - keylen;
            zeromem(hmac->key + keylen, zeroCount);
        }
    }

    for (uint32_t i = 0; i < DAT_1466a3c30[hash].blocksize; ++i)
        buf[i] = hmac->key[i] ^ 0x36;

    err = DAT_1466a3c30[hash].init(hmac);
    if (err != 0)
        goto LBL_ERR;

    err = DAT_1466a3c30[hash].process(hmac, buf, DAT_1466a3c30[hash].blocksize);
    if (err == 0)
        goto done;

LBL_ERR:
    free(hmac->key);
done:
    free(buf);
    return err;
}
}   // namespace f4m_1426cdd20

// @f4 0x1426cdf00
namespace f4m_1426cdf00 {
// src: LibTomCrypt (hmac_process.c)
struct hash_state_1426cdf00
{
    uint8_t data[0x110];
};

struct hmac_state_1426cdf00
{
    hash_state_1426cdf00 md;   // 0x000
    int                  hash; // 0x110
};

// The part of a hash descriptor from its process function on; descriptors are 0x80 bytes each.
struct hash_descriptor_tail_1426cdf00
{
    int (*process)(hash_state_1426cdf00* md, const unsigned char* in, unsigned long inlen);
    void* rest[15];
};

extern hash_descriptor_tail_1426cdf00 DAT_1466a3c90[];

void FUN_1426b57b0(const char* expression, const char* file, int line); // crypt_argchk
int  FUN_1426cdcf0(int index);                                          // hash_is_valid

// hmac_process: feeds data to the HMAC's hash.
int FUN_1426cdf00(hmac_state_1426cdf00* hmac, const unsigned char* in, unsigned long inlen)
{
    int err;
    if (!(hmac != NULL))
    {
        FUN_1426b57b0("hmac != NULL", "src\\mac\\hmac\\hmac_process.c", 30);
    }
    if (!(in != NULL))
    {
        FUN_1426b57b0("in != NULL", "src\\mac\\hmac\\hmac_process.c", 31);
    }
    if ((err = FUN_1426cdcf0(hmac->hash)) != 0)
    {
        return err;
    }
    return DAT_1466a3c90[hmac->hash].process(&hmac->md, in, inlen);
}
}   // namespace f4m_1426cdf00

// @f4 0x1426cdf90
namespace f4m_1426cdf90 {
// Return codes of the hash helpers.
enum { CRYPT_OK = 0, CRYPT_MEM = 13 };

struct hash_state;
struct hash_descriptor;

// One entry per hash algorithm; the table itself is DAT_1466a3c30.
struct hash_descriptor {
    const char *name;                                                            // +0x00
    unsigned long hashsize;                                                      // +0x08
    unsigned long macsize;                                                       // +0x0c
    unsigned long blocksize;                                                     // +0x10
    unsigned long statesize;                                                     // +0x14
    unsigned char reserved[0x40];                                                // +0x18
    int (*init)(hash_state *md);                                                 // +0x58
    int (*process)(hash_state *md, const unsigned char *in, unsigned long len);   // +0x60
    int (*done)(hash_state *md, unsigned char *out);                             // +0x68
    unsigned char tail[0x10];                                                    // +0x70
};

// Opaque hash state; the biggest algorithm needs 0x110 bytes.
struct hash_state {
    unsigned char opaque[0x110];
};

// The HMAC object; hmac_init fills it.
struct hmac_state {
    hash_state md;              // +0x000
    int hash;                   // +0x110
    hash_state hashinner;       // +0x118
    unsigned char *key;         // +0x228
};

extern "C" {
extern hash_descriptor DAT_1466a3c30[];
extern const char DAT_143057788[];   // "out != NULL"
extern const char DAT_143072910[];   // "hmac != NULL"
extern const char DAT_143072940[];   // name of the file the assertions live in

void FUN_1426b57b0(const char *msg, const char *file, int line);   // crypt_argchk
int FUN_1426cdcf0(int hash);                                       // hash_is_valid
}

// src: PDB 1.10.155
int hmac_done(hmac_state *hmac, unsigned char *out, unsigned long *outlen)
{
    unsigned char *buf;
    unsigned char *hmacbuf;
    unsigned long macsize;
    unsigned long x;
    int hash;
    int err;

    if (hmac == NULL)
        FUN_1426b57b0(DAT_143072910, DAT_143072940, 35);
    if (out == NULL)
        FUN_1426b57b0(DAT_143057788, DAT_143072940, 36);

    hash = hmac->hash;
    if ((err = FUN_1426cdcf0(hash)) != CRYPT_OK)
        return err;

    macsize = DAT_1466a3c30[hash].macsize;
    buf = (unsigned char *)malloc(DAT_1466a3c30[hash].blocksize);
    hmacbuf = (unsigned char *)malloc(macsize);
    if (buf == NULL || hmacbuf == NULL) {
        if (buf != NULL)
            free(buf);
        if (hmacbuf != NULL)
            free(hmacbuf);
        return CRYPT_MEM;
    }

    if ((err = DAT_1466a3c30[hash].done(&hmac->md, hmacbuf)) != CRYPT_OK)
        goto cleanup;

    for (x = 0; x < DAT_1466a3c30[hash].blocksize; x++)
        buf[x] = hmac->key[x] ^ 0x5C;

    if ((err = DAT_1466a3c30[hash].init(&hmac->md)) != CRYPT_OK)
        goto cleanup;
    if ((err = DAT_1466a3c30[hash].process(&hmac->md, buf,
                                          DAT_1466a3c30[hash].blocksize)) != CRYPT_OK)
        goto cleanup;
    if ((err = DAT_1466a3c30[hash].process(&hmac->md, hmacbuf, macsize)) != CRYPT_OK)
        goto cleanup;
    if ((err = DAT_1466a3c30[hash].done(&hmac->md, buf)) != CRYPT_OK)
        goto cleanup;

    x = 0;
    while (x < macsize) {
        if (x >= *outlen)
            break;
        out[x] = buf[x];
        x++;
    }
    *outlen = x;
    err = CRYPT_OK;

cleanup:
    free(hmac->key);
    free(hmacbuf);
    free(buf);
    return err;
}
}   // namespace f4m_1426cdf90
