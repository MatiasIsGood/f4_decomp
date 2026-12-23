// src/f4staging/f4blk_140b60000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x140b611a0
namespace f4m_140b611a0 {
// stb_image Huffman table (9-bit fast lookup).  src: stb_image by Sean Barrett (public domain / MIT licence)
struct stbi__zhuffman
{
    uint16_t fast[1 << 9];
    uint16_t firstcode[16];    // 0x400
    int maxcode[17];           // 0x420
    uint16_t firstsymbol[16];  // 0x464
    uint8_t size[288];         // 0x484
    uint16_t value[288];       // 0x5a4
};

// stb_image zlib decoder state.  src: stb_image

extern const char* DAT_145a67c08;  // stbi__g_failure_reason

// stbi__bitreverse16 (stbi_inline)
static inline int BitReverse16(int n)
{
    n = ((n & 0xAAAA) >> 1) | ((n & 0x5555) << 1);
    n = ((n & 0xCCCC) >> 2) | ((n & 0x3333) << 2);
    n = ((n & 0xF0F0) >> 4) | ((n & 0x0F0F) << 4);
    n = ((n & 0xFF00) >> 8) | ((n & 0x00FF) << 8);
    return n;
}

// stbi__bit_reverse (stbi_inline)
static inline int BitReverse(int v, int bits)
{
    return BitReverse16(v) >> (16 - bits);
}

// Records why decoding failed and returns 0.
inline int Fail(const char* reason)
{
    DAT_145a67c08 = reason;
    return 0;
}

// stbi__zbuild_huffman: builds the canonical Huffman table (and the 9-bit fast table) from code lengths.
int FUN_140b611a0(stbi__zhuffman* z, uint8_t* sizelist, int num)
{
    int i, k = 0;
    int code, next_code[16], sizes[17];

    // memset(sizes, 0, sizeof(sizes)) in stb; split in two so it is expanded inline here.
    memset(sizes, 0, 32);
    memset(sizes + 8, 0, 36);
    memset(z->fast, 0, sizeof(z->fast));
    for (i = 0; i < num; ++i)
        ++sizes[sizelist[i]];
    sizes[0] = 0;
    for (i = 1; i < 16; ++i)
        if (sizes[i] > (1 << i))
            return Fail("bad sizes");
    code = 0;
    for (i = 1; i < 16; ++i)
    {
        next_code[i] = code;
        z->firstcode[i] = (uint16_t)code;
        z->firstsymbol[i] = (uint16_t)k;
        code = (code + sizes[i]);
        if (sizes[i])
            if (code - 1 >= (1 << i))
                return Fail("bad codelengths");
        z->maxcode[i] = code << (16 - i);
        code <<= 1;
        k += sizes[i];
    }
    z->maxcode[16] = 0x10000;
    for (i = 0; i < num; ++i)
    {
        int s = sizelist[i];
        if (s)
        {
            int c = next_code[s] - z->firstcode[s] + z->firstsymbol[s];
            uint16_t fastv = (uint16_t)((s << 9) | i);
            z->size[c] = (uint8_t)s;
            z->value[c] = (uint16_t)i;
            if (s <= 9)
            {
                int j = BitReverse(next_code[s], s);
                while (j < (1 << 9))
                {
                    z->fast[j] = fastv;
                    j += (1 << s);
                }
            }
            ++next_code[s];
        }
    }
    return 1;
}
}   // namespace f4m_140b611a0

// @f4 0x140b61500
namespace f4m_140b61500 {
// stb_image zlib decoder state.  src: stb_image (public domain library)
struct stbi__zbuf
{
    uint8_t* zbuffer;
    uint8_t* zbuffer_end;   // 0x08
    int num_bits;           // 0x10
    uint32_t code_buffer;   // 0x14
    char* zout;             // 0x18
    char* zout_start;       // 0x20
    char* zout_end;         // 0x28
    int z_expandable;       // 0x30
};

// stb_image Huffman table (9-bit fast lookup).  src: stb_image
struct stbi__zhuffman
{
    uint16_t fast[1 << 9];
    uint16_t firstcode[16];    // 0x400
    int maxcode[17];           // 0x420
    uint16_t firstsymbol[16];  // 0x464
    uint8_t size[288];         // 0x484
    uint16_t value[288];       // 0x5a4
};

// stbi__bitreverse16 (stbi_inline)
__forceinline int BitReverse16(int n)
{
    n = ((n & 0xAAAA) >> 1) | ((n & 0x5555) << 1);
    n = ((n & 0xCCCC) >> 2) | ((n & 0x3333) << 2);
    n = ((n & 0xF0F0) >> 4) | ((n & 0x0F0F) << 4);
    n = ((n & 0xFF00) >> 8) | ((n & 0x00FF) << 8);
    return n;
}

// stbi__bit_reverse (stbi_inline)
__forceinline int BitReverse(int v, int bits)
{
    return BitReverse16(v) >> (16 - bits);
}

// stbi__zhuffman_decode_slowpath: decodes a code longer than the fast table covers.
int FUN_140b61500(stbi__zbuf* a, stbi__zhuffman* z)
{
    int b, s, k;
    k = BitReverse(a->code_buffer, 16);
    for (s = 9 + 1;; ++s)
        if (k < z->maxcode[s])
            break;
    if (s == 16)
        return -1;
    b = (k >> (16 - s)) - z->firstcode[s] + z->firstsymbol[s];
    a->code_buffer >>= s;
    a->num_bits -= s;
    return z->value[b];
}
}   // namespace f4m_140b61500

// @f4 0x140b61670
namespace f4m_140b61670 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern const char* DAT_145a67c08;  // stbi__g_failure_reason

void FUN_141b0f450(MemoryManager* manager, int* state);
void* FUN_141b0f230(MemoryManager* manager, void* memory, size_t size, uint32_t alignment, bool aligned);

// Resizes a game-heap block, setting the heap up first if needed (STBI_REALLOC).
inline void* GameHeapRealloc(void* memory, size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0f230(&DAT_1438cc980, memory, size, 0, false);
}

// stb_image zlib decoder state.  src: stb_image (public domain library)
struct stbi__zbuf
{
    uint8_t* zbuffer;
    uint8_t* zbuffer_end;   // 0x08
    int num_bits;           // 0x10
    uint32_t code_buffer;   // 0x14
    char* zout;             // 0x18
    char* zout_start;       // 0x20
    char* zout_end;         // 0x28
    int z_expandable;       // 0x30
};

// stbi__zexpand: makes room for n more output bytes, doubling the buffer as needed.
int FUN_140b61670(stbi__zbuf* z, char* zout, int n)
{
    char* q;
    int cur, limit;
    z->zout = zout;
    if (!z->z_expandable)
    {
        DAT_145a67c08 = "output buffer limit";
        return 0;
    }
    cur = (int)(z->zout - z->zout_start);
    limit = (int)(z->zout_end - z->zout_start);
    while (cur + n > limit)
        limit *= 2;
    q = (char*)GameHeapRealloc(z->zout_start, limit);
    if (q == 0)
    {
        DAT_145a67c08 = "outofmem";
        return 0;
    }
    z->zout_start = q;
    z->zout = q + cur;
    z->zout_end = q + limit;
    return 1;
}
}   // namespace f4m_140b61670

// @f4 0x140b61770
namespace f4m_140b61770 {
// stb_image Huffman table (9-bit fast lookup).  src: stb_image (public domain library)
struct stbi__zhuffman
{
    uint16_t fast[1 << 9];
    uint16_t firstcode[16];    // 0x400
    int maxcode[17];           // 0x420
    uint16_t firstsymbol[16];  // 0x464
    uint8_t size[288];         // 0x484
    uint16_t value[288];       // 0x5a4
};

// stb_image zlib decoder state.  src: stb_image
struct stbi__zbuf
{
    uint8_t* zbuffer;
    uint8_t* zbuffer_end;   // 0x08
    int num_bits;           // 0x10
    uint32_t code_buffer;   // 0x14
    char* zout;             // 0x18
    char* zout_start;       // 0x20
    char* zout_end;         // 0x28
    int z_expandable;       // 0x30
    stbi__zhuffman z_length;    // 0x34
    stbi__zhuffman z_distance;
};

extern const char* DAT_145a67c08;  // stbi__g_failure_reason
extern int DAT_14377fc40[31];      // stbi__zlength_base
extern int DAT_14377fcc0[31];      // stbi__zlength_extra
extern int DAT_14377fd40[32];      // stbi__zdist_base
extern int DAT_14377fdc0[32];      // stbi__zdist_extra

int FUN_140b61500(stbi__zbuf* a, stbi__zhuffman* z);   // stbi__zhuffman_decode_slowpath
int FUN_140b61670(stbi__zbuf* z, char* zout, int n);  // stbi__zexpand

// stbi__zget8 (stbi_inline)
__forceinline uint8_t ZGet8(stbi__zbuf* z)
{
    if (z->zbuffer >= z->zbuffer_end)
        return 0;
    return *z->zbuffer++;
}

// stbi__fill_bits
static void FillBits(stbi__zbuf* z)
{
    do
    {
        z->code_buffer |= (uint32_t)ZGet8(z) << z->num_bits;
        z->num_bits += 8;
    } while (z->num_bits <= 24);
}

// stbi__zreceive (stbi_inline)
__forceinline uint32_t ZReceive(stbi__zbuf* z, int n)
{
    uint32_t k;
    if (z->num_bits < n)
        FillBits(z);
    k = z->code_buffer & ((1 << n) - 1);
    z->code_buffer >>= n;
    z->num_bits -= n;
    return k;
}

// stbi__zhuffman_decode (stbi_inline)
__forceinline int ZHuffmanDecode(stbi__zbuf* a, stbi__zhuffman* z)
{
    int b, s;
    if (a->num_bits < 16)
        FillBits(a);
    b = z->fast[a->code_buffer & ((1 << 9) - 1)];
    if (b)
    {
        s = b >> 9;
        a->code_buffer >>= s;
        a->num_bits -= s;
        return b & 511;
    }
    return FUN_140b61500(a, z);
}

// Records why decoding failed and returns 0.
inline int Fail(const char* reason)
{
    DAT_145a67c08 = reason;
    return 0;
}

// stbi__parse_huffman_block: decodes one Huffman-coded deflate block into the output.
int FUN_140b61770(stbi__zbuf* a)
{
    char* zout = a->zout;
    for (;;)
    {
        int z = ZHuffmanDecode(a, &a->z_length);
        if (z < 256)
        {
            if (z < 0)
                return Fail("bad huffman code");
            if (zout >= a->zout_end)
            {
                if (!FUN_140b61670(a, zout, 1))
                    return 0;
                zout = a->zout;
            }
            *zout++ = (char)z;
        }
        else
        {
            uint8_t* p;
            int len, dist;
            if (z == 256)
            {
                a->zout = zout;
                return 1;
            }
            z -= 257;
            len = DAT_14377fc40[z];
            if (DAT_14377fcc0[z])
                len += ZReceive(a, DAT_14377fcc0[z]);
            z = ZHuffmanDecode(a, &a->z_distance);
            if (z < 0)
                return Fail("bad huffman code");
            dist = DAT_14377fd40[z];
            if (DAT_14377fdc0[z])
                dist += ZReceive(a, DAT_14377fdc0[z]);
            if (zout - a->zout_start < dist)
                return Fail("bad dist");
            if (zout + len > a->zout_end)
            {
                if (!FUN_140b61670(a, zout, len))
                    return 0;
                zout = a->zout;
            }
            p = (uint8_t*)(zout - dist);
            if (dist == 1)
            {
                uint8_t v = *p;
                if (len)
                {
                    do
                        *zout++ = v;
                    while (--len);
                }
            }
            else
            {
                if (len)
                {
                    do
                        *zout++ = *p++;
                    while (--len);
                }
            }
        }
    }
}
}   // namespace f4m_140b61770

// @f4 0x140b61a90
#pragma push_macro("STBI__ZFAST_BITS")
#pragma push_macro("STBI__ZFAST_MASK")
#pragma push_macro("stbi__err")
namespace f4m_140b61a90 {
// stb_image's zlib decoder: reads the dynamic Huffman code lengths of a deflate block.
// src: the "bad codelengths" string in the executable; this is stb_image's stbi__compute_huffman_codes.

typedef unsigned char stbi_uc;
typedef unsigned short stbi__uint16;

#define STBI__ZFAST_BITS 9
#define STBI__ZFAST_MASK ((1 << STBI__ZFAST_BITS) - 1)

struct stbi__zhuffman
{
    stbi__uint16 fast[1 << STBI__ZFAST_BITS];  // 000
    stbi__uint16 firstcode[16];                // 400
    int maxcode[17];                           // 420
    stbi__uint16 firstsymbol[16];              // 464
    stbi_uc size[288];                         // 484
    stbi__uint16 value[288];                   // 5A4
};

struct stbi__zbuf
{
    stbi_uc* zbuffer;          // 00
    stbi_uc* zbuffer_end;      // 08
    int num_bits;              // 10
    unsigned int code_buffer;  // 14
    char* zout;                // 18
    char* zout_start;          // 20
    char* zout_end;            // 28
    int z_expandable;          // 30
    stbi__zhuffman z_length;   // 34
    stbi__zhuffman z_distance; // 818
};

extern const char* DAT_145a67c08;  // stbi__g_failure_reason
// length_dezigzag: { 16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15 }
extern stbi_uc DAT_14377ff18[19];

int FUN_140b611a0(stbi__zhuffman* z, stbi_uc* sizelist, int num);  // stbi__zbuild_huffman
int FUN_140b61500(stbi__zbuf* a, stbi__zhuffman* z);               // stbi__zhuffman_decode_slowpath

static int stbi__err(const char* str)
{
    DAT_145a67c08 = str;
    return 0;
}

#define stbi__err(x, y) stbi__err(x)

__forceinline static stbi_uc stbi__zget8(stbi__zbuf* z)
{
    if (z->zbuffer >= z->zbuffer_end) return 0;
    return *z->zbuffer++;
}

static void stbi__fill_bits(stbi__zbuf* z)
{
    do {
        z->code_buffer |= (unsigned int)stbi__zget8(z) << z->num_bits;
        z->num_bits += 8;
    } while (z->num_bits <= 24);
}

__forceinline static unsigned int stbi__zreceive(stbi__zbuf* z, int n)
{
    unsigned int k;
    if (z->num_bits < n) stbi__fill_bits(z);
    k = z->code_buffer & ((1 << n) - 1);
    z->code_buffer >>= n;
    z->num_bits -= n;
    return k;
}

__forceinline static int stbi__zhuffman_decode(stbi__zbuf* a, stbi__zhuffman* z)
{
    int b, s;
    if (a->num_bits < 16) stbi__fill_bits(a);
    b = z->fast[a->code_buffer & STBI__ZFAST_MASK];
    if (b) {
        s = b >> 9;
        a->code_buffer >>= s;
        a->num_bits -= s;
        return b & 511;
    }
    return FUN_140b61500(a, z);
}

int FUN_140b61a90(stbi__zbuf* a)
{
    stbi__zhuffman z_codelength;
    stbi_uc lencodes[286 + 32 + 137];  // padding for maximum single op
    stbi_uc codelength_sizes[19];
    int i, n;

    int hlit = stbi__zreceive(a, 5) + 257;
    int hdist = stbi__zreceive(a, 5) + 1;
    int hclen = stbi__zreceive(a, 4) + 4;

    memset(codelength_sizes, 0, sizeof(codelength_sizes));
    for (i = 0; i < hclen; ++i) {
        int s = stbi__zreceive(a, 3);
        codelength_sizes[DAT_14377ff18[i]] = (stbi_uc)s;
    }
    if (!FUN_140b611a0(&z_codelength, codelength_sizes, 19)) return 0;

    n = 0;
    while (n < hlit + hdist) {
        int c = stbi__zhuffman_decode(a, &z_codelength);
        if (c >= 19 || c < 0) return stbi__err("bad codelengths", "Corrupt PNG");
        if (c < 16)
            lencodes[n++] = (stbi_uc)c;
        else if (c == 16) {
            c = stbi__zreceive(a, 2) + 3;
            memset(lencodes + n, lencodes[n - 1], c);
            n += c;
        } else if (c == 17) {
            c = stbi__zreceive(a, 3) + 3;
            memset(lencodes + n, 0, c);
            n += c;
        } else {
            c = stbi__zreceive(a, 7) + 11;
            memset(lencodes + n, 0, c);
            n += c;
        }
    }
    if (n != hlit + hdist) return stbi__err("bad codelengths", "Corrupt PNG");
    if (!FUN_140b611a0(&a->z_length, lencodes, hlit)) return 0;
    if (!FUN_140b611a0(&a->z_distance, lencodes + hlit, hdist)) return 0;
    return 1;
}
}   // namespace f4m_140b61a90
#pragma pop_macro("STBI__ZFAST_BITS")
#pragma pop_macro("STBI__ZFAST_MASK")
#pragma pop_macro("stbi__err")

// @f4 0x140b61ec0
namespace f4m_140b61ec0 {
// stb_image zlib decoder state.  src: stb_image (public domain library)
struct stbi__zbuf
{
    uint8_t* zbuffer;
    uint8_t* zbuffer_end;   // 0x08
    int num_bits;           // 0x10
    uint32_t code_buffer;   // 0x14
    char* zout;             // 0x18
    char* zout_start;       // 0x20
    char* zout_end;         // 0x28
    int z_expandable;       // 0x30
};

extern const char* DAT_145a67c08;  // stbi__g_failure_reason

int FUN_140b61670(stbi__zbuf* z, char* zout, int n);  // stbi__zexpand

// stbi__zget8 (stbi_inline): the next compressed byte, or 0 past the end.
__forceinline uint8_t ZGet8(stbi__zbuf* z)
{
    if (z->zbuffer >= z->zbuffer_end)
        return 0;
    return *z->zbuffer++;
}

// stbi__fill_bits: tops the bit buffer up to more than 24 bits.
static void FillBits(stbi__zbuf* z)
{
    do
    {
        z->code_buffer |= (uint32_t)ZGet8(z) << z->num_bits;
        z->num_bits += 8;
    } while (z->num_bits <= 24);
}

// stbi__zreceive (stbi_inline): takes the next n bits.
__forceinline uint32_t ZReceive(stbi__zbuf* z, int n)
{
    uint32_t k;
    if (z->num_bits < n)
        FillBits(z);
    k = z->code_buffer & ((1 << n) - 1);
    z->code_buffer >>= n;
    z->num_bits -= n;
    return k;
}

// Records why decoding failed and returns 0.
inline int Fail(const char* reason)
{
    DAT_145a67c08 = reason;
    return 0;
}

// stbi__parse_uncompressed_block: copies a stored deflate block to the output.
int FUN_140b61ec0(stbi__zbuf* a)
{
    uint8_t header[4];
    int len, nlen, k;
    if (a->num_bits & 7)
        ZReceive(a, a->num_bits & 7);
    k = 0;
    while (a->num_bits > 0)
    {
        header[k++] = (uint8_t)(a->code_buffer & 255);
        a->code_buffer >>= 8;
        a->num_bits -= 8;
    }
    while (k < 4)
        header[k++] = ZGet8(a);
    len = header[1] * 256 + header[0];
    nlen = header[3] * 256 + header[2];
    if (nlen != (len ^ 0xffff))
        return Fail("zlib corrupt");
    if (a->zbuffer + len > a->zbuffer_end)
        return Fail("read past buffer");
    if (a->zout + len > a->zout_end)
        if (!FUN_140b61670(a, a->zout, len))
            return 0;
    memcpy(a->zout, a->zbuffer, len);
    a->zbuffer += len;
    a->zout += len;
    return 1;
}
}   // namespace f4m_140b61ec0
