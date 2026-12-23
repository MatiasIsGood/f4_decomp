// src/f4staging/f4blk_140b40000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdlib.h>
#include "MemoryManager.h"

// @f4 0x140b48130
namespace f4m_140b48130 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern const char* DAT_145a678a8;  // stbi__g_failure_reason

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
int FUN_140b48130(stbi__zbuf* z, char* zout, int n)
{
    char* q;
    int cur, limit;
    z->zout = zout;
    if (!z->z_expandable)
    {
        DAT_145a678a8 = "output buffer limit";
        return 0;
    }
    cur = (int)(z->zout - z->zout_start);
    limit = (int)(z->zout_end - z->zout_start);
    while (cur + n > limit)
        limit *= 2;
    q = (char*)GameHeapRealloc(z->zout_start, limit);
    if (q == 0)
    {
        DAT_145a678a8 = "outofmem";
        return 0;
    }
    z->zout_start = q;
    z->zout = q + cur;
    z->zout_end = q + limit;
    return 1;
}
}   // namespace f4m_140b48130

// @f4 0x140b48230
namespace f4m_140b48230 {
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

extern const char* DAT_145a678a8;  // stbi__g_failure_reason
extern int DAT_14377e5e0[31];      // stbi__zlength_base
extern int DAT_14377e660[31];      // stbi__zlength_extra
extern int DAT_14377e6e0[32];      // stbi__zdist_base
extern int DAT_14377e760[32];      // stbi__zdist_extra

int FUN_140b47fc0(stbi__zbuf* a, stbi__zhuffman* z);   // stbi__zhuffman_decode_slowpath
int FUN_140b48130(stbi__zbuf* z, char* zout, int n);  // stbi__zexpand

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
    return FUN_140b47fc0(a, z);
}

// Records why decoding failed and returns 0.
inline int Fail(const char* reason)
{
    DAT_145a678a8 = reason;
    return 0;
}

// stbi__parse_huffman_block: decodes one Huffman-coded deflate block into the output.
int FUN_140b48230(stbi__zbuf* a)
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
                if (!FUN_140b48130(a, zout, 1))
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
            len = DAT_14377e5e0[z];
            if (DAT_14377e660[z])
                len += ZReceive(a, DAT_14377e660[z]);
            z = ZHuffmanDecode(a, &a->z_distance);
            if (z < 0)
                return Fail("bad huffman code");
            dist = DAT_14377e6e0[z];
            if (DAT_14377e760[z])
                dist += ZReceive(a, DAT_14377e760[z]);
            if (zout - a->zout_start < dist)
                return Fail("bad dist");
            if (zout + len > a->zout_end)
            {
                if (!FUN_140b48130(a, zout, len))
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
}   // namespace f4m_140b48230

// @f4 0x140b48550
#pragma push_macro("STBI__ZFAST_BITS")
#pragma push_macro("STBI__ZFAST_MASK")
#pragma push_macro("stbi__err")
namespace f4m_140b48550 {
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

extern const char* DAT_145a678a8;  // stbi__g_failure_reason
// length_dezigzag: { 16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15 }
extern stbi_uc DAT_14377e908[19];

int FUN_140b47c60(stbi__zhuffman* z, stbi_uc* sizelist, int num);  // stbi__zbuild_huffman
int FUN_140b47fc0(stbi__zbuf* a, stbi__zhuffman* z);               // stbi__zhuffman_decode_slowpath

static int stbi__err(const char* str)
{
    DAT_145a678a8 = str;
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
    return FUN_140b47fc0(a, z);
}

int FUN_140b48550(stbi__zbuf* a)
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
        codelength_sizes[DAT_14377e908[i]] = (stbi_uc)s;
    }
    if (!FUN_140b47c60(&z_codelength, codelength_sizes, 19)) return 0;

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
    if (!FUN_140b47c60(&a->z_length, lencodes, hlit)) return 0;
    if (!FUN_140b47c60(&a->z_distance, lencodes + hlit, hdist)) return 0;
    return 1;
}
}   // namespace f4m_140b48550
#pragma pop_macro("STBI__ZFAST_BITS")
#pragma pop_macro("STBI__ZFAST_MASK")
#pragma pop_macro("stbi__err")

// @f4 0x140b48980
namespace f4m_140b48980 {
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

extern const char* DAT_145a678a8;  // stbi__g_failure_reason

int FUN_140b48130(stbi__zbuf* z, char* zout, int n);  // stbi__zexpand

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
    DAT_145a678a8 = reason;
    return 0;
}

// stbi__parse_uncompressed_block: copies a stored deflate block to the output.
int FUN_140b48980(stbi__zbuf* a)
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
        if (!FUN_140b48130(a, a->zout, len))
            return 0;
    memcpy(a->zout, a->zbuffer, len);
    a->zbuffer += len;
    a->zout += len;
    return 1;
}
}   // namespace f4m_140b48980

// @f4 0x140b48b00
namespace f4m_140b48b00 {
// stb_image zlib input state; only the input window is used here.  src: stb_image (public domain library)
struct stbi__zbuf
{
    uint8_t* zbuffer;
    uint8_t* zbuffer_end;  // 0x08
};

extern const char* DAT_145a678a8;  // stbi__g_failure_reason

// stbi__zget8: the next compressed byte, or 0 past the end.
inline uint8_t ZGet8(stbi__zbuf* z)
{
    if (z->zbuffer >= z->zbuffer_end)
        return 0;
    return *z->zbuffer++;
}

// Records why decoding failed and returns 0.
inline int Fail(const char* reason)
{
    DAT_145a678a8 = reason;
    return 0;
}

// stbi__parse_zlib_header: checks the CMF/FLG pair of a zlib stream.
int FUN_140b48b00(stbi__zbuf* a)
{
    int cmf = ZGet8(a);
    int cm = cmf & 15;
    int flg = ZGet8(a);
    if ((cmf * 256 + flg) % 31 != 0)
        return Fail("bad zlib header");
    if (flg & 32)
        return Fail("no preset dict");
    if (cm != 8)
        return Fail("bad compression");
    return 1;
}
}   // namespace f4m_140b48b00

// @f4 0x140b48bb0
namespace f4m_140b48bb0 {
extern uint8_t DAT_145a678b0[288];  // stbi__zdefault_length
extern uint8_t DAT_145a679d0[32];   // stbi__zdefault_distance

// stbi__init_zdefaults: code lengths of the fixed deflate Huffman tables.  src: stb_image (public domain library)
void FUN_140b48bb0()
{
    int i;
    for (i = 0; i <= 143; ++i) DAT_145a678b0[i] = 8;
    for (; i <= 255; ++i) DAT_145a678b0[i] = 9;
    for (; i <= 279; ++i) DAT_145a678b0[i] = 7;
    for (; i <= 287; ++i) DAT_145a678b0[i] = 8;

    for (i = 0; i <= 31; ++i) DAT_145a679d0[i] = 5;
}
}   // namespace f4m_140b48bb0

// @f4 0x140b48c70
namespace f4m_140b48c70 {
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

extern uint8_t DAT_145a678b0[288];  // stbi__zdefault_length
extern uint8_t DAT_145a679d0[32];   // stbi__zdefault_distance

int FUN_140b48b00(stbi__zbuf* a);                                         // stbi__parse_zlib_header
int FUN_140b48980(stbi__zbuf* a);                                         // stbi__parse_uncompressed_block
void FUN_140b48bb0();                                                     // stbi__init_zdefaults
int FUN_140b47c60(stbi__zhuffman* z, uint8_t* sizelist, int num);        // stbi__zbuild_huffman
int FUN_140b48550(stbi__zbuf* a);                                         // stbi__compute_huffman_codes
int FUN_140b48230(stbi__zbuf* a);                                         // stbi__parse_huffman_block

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

// stbi__parse_zlib: inflates every deflate block of the stream.
int FUN_140b48c70(stbi__zbuf* a, int parse_header)
{
    int final, type;
    if (parse_header)
        if (!FUN_140b48b00(a))
            return 0;
    a->num_bits = 0;
    a->code_buffer = 0;
    do
    {
        final = ZReceive(a, 1);
        type = ZReceive(a, 2);
        if (type == 0)
        {
            if (!FUN_140b48980(a))
                return 0;
        }
        else if (type == 3)
        {
            return 0;
        }
        else
        {
            if (type == 1)
            {
                if (!DAT_145a679d0[31])
                    FUN_140b48bb0();
                if (!FUN_140b47c60(&a->z_length, DAT_145a678b0, 288))
                    return 0;
                if (!FUN_140b47c60(&a->z_distance, DAT_145a679d0, 32))
                    return 0;
            }
            else
            {
                if (!FUN_140b48550(a))
                    return 0;
            }
            if (!FUN_140b48230(a))
                return 0;
        }
    } while (!final);
    return 1;
}
}   // namespace f4m_140b48c70

// @f4 0x140b48e00
namespace f4m_140b48e00 {
struct stbi__context;

// PNG chunk header.  src: stb_image (public domain library)
struct stbi__pngchunk
{
    uint32_t length;
    uint32_t type;
};

int FUN_140b475d0(stbi__context* s);  // stbi__get16be

// stbi__get32be: a big-endian 32-bit value.
static uint32_t Get32be(stbi__context* s)
{
    uint32_t z = FUN_140b475d0(s);
    return (z << 16) + FUN_140b475d0(s);
}

// stbi__get_chunk_header: reads a chunk's length and type.
stbi__pngchunk FUN_140b48e00(stbi__context* s)
{
    stbi__pngchunk c;
    c.length = Get32be(s);
    c.type = Get32be(s);
    return c;
}
}   // namespace f4m_140b48e00

// @f4 0x140b48e60
namespace f4m_140b48e60 {
// stb_image read callbacks.  src: stb_image (public domain library)
struct stbi_io_callbacks
{
    int (*read)(void* user, char* data, int size);
    void (*skip)(void* user, int n);
    int (*eof)(void* user);
};

// stb_image decoder input state.  src: stb_image
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
    int img_n;
    int img_out_n;
    stbi_io_callbacks io;          // 0x10
    void* io_user_data;            // 0x28
    int read_from_callbacks;       // 0x30
    int buflen;                    // 0x34
    uint8_t buffer_start[128];     // 0x38
    uint8_t* img_buffer;           // 0xb8
    uint8_t* img_buffer_end;       // 0xc0
};

extern const char* DAT_145a678a8;          // stbi__g_failure_reason
extern const uint8_t DAT_14377e920[8];     // png_sig: 137 80 78 71 13 10 26 10

// stbi__refill_buffer: reads the next block from the callbacks; at end of input, supplies a single zero byte.
static void RefillBuffer(stbi__context* s)
{
    int n = (s->io.read)(s->io_user_data, (char*)s->buffer_start, s->buflen);
    if (n == 0)
    {
        s->read_from_callbacks = 0;
        s->img_buffer = s->buffer_start;
        s->img_buffer_end = s->buffer_start + 1;
        *s->img_buffer = 0;
    }
    else
    {
        s->img_buffer = s->buffer_start;
        s->img_buffer_end = s->buffer_start + n;
    }
}

// stbi__get8: the next input byte, or 0 past the end.
inline uint8_t Get8(stbi__context* s)
{
    if (s->img_buffer < s->img_buffer_end)
        return *s->img_buffer++;
    if (s->read_from_callbacks)
    {
        RefillBuffer(s);
        return *s->img_buffer++;
    }
    return 0;
}

// stbi__check_png_header: verifies the eight-byte PNG signature.
int FUN_140b48e60(stbi__context* s)
{
    for (int i = 0; i < 8; ++i)
    {
        if (Get8(s) != DAT_14377e920[i])
        {
            DAT_145a678a8 = "bad png sig";
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_140b48e60

// @f4 0x140b48f60
namespace f4m_140b48f60 {
// stbi__paeth: the PNG Paeth predictor.  src: stb_image (public domain library)
int FUN_140b48f60(int a, int b, int c)
{
    int p = a + b - c;
    int pa = abs(p - a);
    int pb = abs(p - b);
    int pc = abs(p - c);
    if (pa <= pb && pa <= pc)
        return a;
    if (pb <= pc)
        return b;
    return c;
}
}   // namespace f4m_140b48f60

// @f4 0x140b48fd0
namespace f4m_140b48fd0 {
// src: stb_image by Sean Barrett (public domain / MIT licence), stbi__create_png_image_raw:
// undoes the PNG row filters into the output image, then expands 1/2/4-bit rows to bytes.
// The allocation goes through the game's memory manager.

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern const char* DAT_145a678a8;                 // stbi__g_failure_reason
extern unsigned char DAT_14377e7e8[5];            // first_row_filter
extern unsigned char DAT_14377e7f0[9];            // stbi__depth_scale_table
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

typedef unsigned char stbi_uc;
typedef unsigned int stbi__uint32;

static inline void* stbi__malloc(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

static inline int stbi__err(const char* str)
{
    DAT_145a678a8 = str;
    return 0;
}

struct stbi__context
{
    stbi__uint32 img_x, img_y;
    int img_n, img_out_n;
};

struct stbi__png
{
    stbi__context* s;
    stbi_uc* idata;
    stbi_uc* expanded;
    stbi_uc* out;
};

enum {
    STBI__F_none = 0,
    STBI__F_sub = 1,
    STBI__F_up = 2,
    STBI__F_avg = 3,
    STBI__F_paeth = 4,
    // synthetic filters used for first scanline to avoid needing a dummy row of 0s
    STBI__F_avg_first,
    STBI__F_paeth_first
};

static inline int stbi__paeth(int a, int b, int c)
{
    int p = a + b - c;
    int pa = abs(p - a);
    int pb = abs(p - b);
    int pc = abs(p - c);
    if (pa <= pb && pa <= pc) return a;
    if (pb <= pc) return b;
    return c;
}

static inline stbi_uc STBI__BYTECAST(int x) { return (stbi_uc) (x & 255); } // truncate int to byte without warnings

// src: PC_PDB_2019 0x140b48fd0
int stbi__create_png_image_raw(stbi__png* a, stbi_uc* raw, stbi__uint32 raw_len, int out_n, stbi__uint32 x, stbi__uint32 y, int depth, int color)
{
    stbi__context* s = a->s;
    stbi__uint32 i, j, stride = x * out_n;
    stbi__uint32 img_len, img_width_bytes;
    int k;
    int img_n = s->img_n; // copy it into a local for later

    a->out = (stbi_uc*) stbi__malloc(x * y * out_n); // extra bytes to write off the end into
    if (!a->out) return stbi__err("outofmem");

    img_width_bytes = (((img_n * x * depth) + 7) >> 3);
    img_len = (img_width_bytes + 1) * y;
    if (s->img_x == x && s->img_y == y) {
        if (raw_len != img_len) return stbi__err("not enough pixels");
    } else { // interlaced:
        if (raw_len < img_len) return stbi__err("not enough pixels");
    }

    for (j = 0; j < y; ++j) {
        stbi_uc* cur = a->out + stride * j;
        stbi_uc* prior = cur - stride;
        int filter = *raw++;
        int filter_bytes = img_n;
        int width = x;
        if (filter > 4)
            return stbi__err("invalid filter");

        if (depth < 8) {
            cur += x * out_n - img_width_bytes; // store output to the rightmost img_len bytes, so we can decode in place
            filter_bytes = 1;
            width = img_width_bytes;
        }

        // if first row, use special filter that doesn't sample previous row
        if (j == 0) filter = DAT_14377e7e8[filter];

        // handle first byte explicitly
        for (k = 0; k < filter_bytes; ++k) {
            switch (filter) {
            case STBI__F_none       : cur[k] = raw[k]; break;
            case STBI__F_sub        : cur[k] = raw[k]; break;
            case STBI__F_up         : cur[k] = STBI__BYTECAST(raw[k] + prior[k]); break;
            case STBI__F_avg        : cur[k] = STBI__BYTECAST(raw[k] + (prior[k] >> 1)); break;
            case STBI__F_paeth      : cur[k] = STBI__BYTECAST(raw[k] + stbi__paeth(0, prior[k], 0)); break;
            case STBI__F_avg_first  : cur[k] = raw[k]; break;
            case STBI__F_paeth_first: cur[k] = raw[k]; break;
            }
        }

        if (depth == 8) {
            if (img_n != out_n)
                cur[img_n] = 255; // first pixel
            raw += img_n;
            cur += out_n;
            prior += out_n;
        } else {
            raw += 1;
            cur += 1;
            prior += 1;
        }

        // this is a little gross, so that we don't switch per-pixel or per-component
        if (depth < 8 || img_n == out_n) {
            int nk = (width - 1) * img_n;
            switch (filter) {
            // "none" filter turns into a memcpy here; make that explicit.
            case STBI__F_none:         memcpy(cur, raw, nk); break;
            case STBI__F_sub: for (k = 0; k < nk; ++k) cur[k] = STBI__BYTECAST(raw[k] + cur[k - filter_bytes]); break;
            case STBI__F_up: for (k = 0; k < nk; ++k) cur[k] = STBI__BYTECAST(raw[k] + prior[k]); break;
            case STBI__F_avg: for (k = 0; k < nk; ++k) cur[k] = STBI__BYTECAST(raw[k] + ((prior[k] + cur[k - filter_bytes]) >> 1)); break;
            case STBI__F_paeth: for (k = 0; k < nk; ++k) cur[k] = STBI__BYTECAST(raw[k] + stbi__paeth(cur[k - filter_bytes], prior[k], prior[k - filter_bytes])); break;
            case STBI__F_avg_first: for (k = 0; k < nk; ++k) cur[k] = STBI__BYTECAST(raw[k] + (cur[k - filter_bytes] >> 1)); break;
            case STBI__F_paeth_first: for (k = 0; k < nk; ++k) cur[k] = STBI__BYTECAST(raw[k] + stbi__paeth(cur[k - filter_bytes], 0, 0)); break;
            }
            raw += nk;
        } else {
            switch (filter) {
            case STBI__F_none:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k) cur[k] = raw[k]; break;
            case STBI__F_sub:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k) cur[k] = STBI__BYTECAST(raw[k] + cur[k - out_n]); break;
            case STBI__F_up:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k) cur[k] = STBI__BYTECAST(raw[k] + prior[k]); break;
            case STBI__F_avg:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k) cur[k] = STBI__BYTECAST(raw[k] + ((prior[k] + cur[k - out_n]) >> 1)); break;
            case STBI__F_paeth:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k) cur[k] = STBI__BYTECAST(raw[k] + stbi__paeth(cur[k - out_n], prior[k], prior[k - out_n])); break;
            case STBI__F_avg_first:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k) cur[k] = STBI__BYTECAST(raw[k] + (cur[k - out_n] >> 1)); break;
            case STBI__F_paeth_first:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k) cur[k] = STBI__BYTECAST(raw[k] + stbi__paeth(cur[k - out_n], 0, 0)); break;
            }
        }
    }

    // we make a separate pass to expand bits to pixels; for performance,
    // this could run two scanlines behind the above code, so it won't
    // intefere with filtering but will still be in the cache.
    if (depth < 8) {
        for (j = 0; j < y; ++j) {
            stbi_uc* cur = a->out + stride * j;
            stbi_uc* in  = a->out + stride * j + x * out_n - img_width_bytes;
            // unpack 1/2/4-bit into a 8-bit buffer. allows us to keep the common 8-bit path optimal at minimal cost for 1/2/4-bit
            // png guarante byte alignment, if width is not multiple of 8/4/2 we'll decode dummy trailing data that will be skipped in the later loop
            stbi_uc scale = (color == 0) ? DAT_14377e7f0[depth] : 1; // scale grayscale values to 0..255 range

            // note that the final byte might overshoot and write more data than desired.
            // we can allocate enough data that this never writes out of memory, but it
            // could also overwrite the next scanline. can it overwrite non-empty data
            // on the next scanline? yes, consider 1-pixel-wide scanlines with 1-bit-per-pixel.
            // so we need to explicitly clamp the final ones

            if (depth == 4) {
                for (k = x * img_n; k >= 2; k -= 2, ++in) {
                    *cur++ = scale * ((*in >> 4)       );
                    *cur++ = scale * ((*in     ) & 0x0f);
                }
                if (k > 0) *cur++ = scale * ((*in >> 4)       );
            } else if (depth == 2) {
                for (k = x * img_n; k >= 4; k -= 4, ++in) {
                    *cur++ = scale * ((*in >> 6)       );
                    *cur++ = scale * ((*in >> 4) & 0x03);
                    *cur++ = scale * ((*in >> 2) & 0x03);
                    *cur++ = scale * ((*in     ) & 0x03);
                }
                if (k > 0) *cur++ = scale * ((*in >> 6)       );
                if (k > 1) *cur++ = scale * ((*in >> 4) & 0x03);
                if (k > 2) *cur++ = scale * ((*in >> 2) & 0x03);
            } else if (depth == 1) {
                for (k = x * img_n; k >= 8; k -= 8, ++in) {
                    *cur++ = scale * ((*in >> 7)       );
                    *cur++ = scale * ((*in >> 6) & 0x01);
                    *cur++ = scale * ((*in >> 5) & 0x01);
                    *cur++ = scale * ((*in >> 4) & 0x01);
                    *cur++ = scale * ((*in >> 3) & 0x01);
                    *cur++ = scale * ((*in >> 2) & 0x01);
                    *cur++ = scale * ((*in >> 1) & 0x01);
                    *cur++ = scale * ((*in     ) & 0x01);
                }
                if (k > 0) *cur++ = scale * ((*in >> 7)       );
                if (k > 1) *cur++ = scale * ((*in >> 6) & 0x01);
                if (k > 2) *cur++ = scale * ((*in >> 5) & 0x01);
                if (k > 3) *cur++ = scale * ((*in >> 4) & 0x01);
                if (k > 4) *cur++ = scale * ((*in >> 3) & 0x01);
                if (k > 5) *cur++ = scale * ((*in >> 2) & 0x01);
                if (k > 6) *cur++ = scale * ((*in >> 1) & 0x01);
            }
            if (img_n != out_n) {
                // insert alpha = 255
                stbi_uc* cur = a->out + stride * j;
                int i;
                if (img_n == 1) {
                    for (i = x - 1; i >= 0; --i) {
                        cur[i * 2 + 1] = 255;
                        cur[i * 2 + 0] = cur[i];
                    }
                } else {
                    for (i = x - 1; i >= 0; --i) {
                        cur[i * 4 + 3] = 255;
                        cur[i * 4 + 2] = cur[i * 3 + 2];
                        cur[i * 4 + 1] = cur[i * 3 + 1];
                        cur[i * 4 + 0] = cur[i * 3 + 0];
                    }
                }
            }
        }
    }

    return 1;
}
}   // namespace f4m_140b48fd0
