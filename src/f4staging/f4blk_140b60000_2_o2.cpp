// src/f4staging/f4blk_140b60000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include "MemoryManager.h"
#include <string.h>

// @f4 0x140b62040
namespace f4m_140b62040 {
// stb_image zlib input state; only the input window is used here.  src: stb_image (public domain library)
struct stbi__zbuf
{
    uint8_t* zbuffer;
    uint8_t* zbuffer_end;  // 0x08
};

extern const char* DAT_145a67c08;  // stbi__g_failure_reason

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
    DAT_145a67c08 = reason;
    return 0;
}

// stbi__parse_zlib_header: checks the CMF/FLG pair of a zlib stream.
int FUN_140b62040(stbi__zbuf* a)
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
}   // namespace f4m_140b62040

// @f4 0x140b620f0
namespace f4m_140b620f0 {
extern uint8_t DAT_145a67c10[288];  // stbi__zdefault_length
extern uint8_t DAT_145a67d30[32];   // stbi__zdefault_distance

// stbi__init_zdefaults: code lengths of the fixed deflate Huffman tables.  src: stb_image (public domain library)
void FUN_140b620f0()
{
    int i;
    for (i = 0; i <= 143; ++i) DAT_145a67c10[i] = 8;
    for (; i <= 255; ++i) DAT_145a67c10[i] = 9;
    for (; i <= 279; ++i) DAT_145a67c10[i] = 7;
    for (; i <= 287; ++i) DAT_145a67c10[i] = 8;

    for (i = 0; i <= 31; ++i) DAT_145a67d30[i] = 5;
}
}   // namespace f4m_140b620f0

// @f4 0x140b621b0
namespace f4m_140b621b0 {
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

extern uint8_t DAT_145a67c10[288];  // stbi__zdefault_length
extern uint8_t DAT_145a67d30[32];   // stbi__zdefault_distance

int FUN_140b62040(stbi__zbuf* a);                                         // stbi__parse_zlib_header
int FUN_140b61ec0(stbi__zbuf* a);                                         // stbi__parse_uncompressed_block
void FUN_140b620f0();                                                     // stbi__init_zdefaults
int FUN_140b611a0(stbi__zhuffman* z, uint8_t* sizelist, int num);        // stbi__zbuild_huffman
int FUN_140b61a90(stbi__zbuf* a);                                         // stbi__compute_huffman_codes
int FUN_140b61770(stbi__zbuf* a);                                         // stbi__parse_huffman_block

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
int FUN_140b621b0(stbi__zbuf* a, int parse_header)
{
    int final, type;
    if (parse_header)
        if (!FUN_140b62040(a))
            return 0;
    a->num_bits = 0;
    a->code_buffer = 0;
    do
    {
        final = ZReceive(a, 1);
        type = ZReceive(a, 2);
        if (type == 0)
        {
            if (!FUN_140b61ec0(a))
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
                if (!DAT_145a67d30[31])
                    FUN_140b620f0();
                if (!FUN_140b611a0(&a->z_length, DAT_145a67c10, 288))
                    return 0;
                if (!FUN_140b611a0(&a->z_distance, DAT_145a67d30, 32))
                    return 0;
            }
            else
            {
                if (!FUN_140b61a90(a))
                    return 0;
            }
            if (!FUN_140b61770(a))
                return 0;
        }
    } while (!final);
    return 1;
}
}   // namespace f4m_140b621b0

// @f4 0x140b62340
namespace f4m_140b62340 {
struct stbi__context;

// PNG chunk header.  src: stb_image (public domain library)
struct stbi__pngchunk
{
    uint32_t length;
    uint32_t type;
};

int FUN_140b60b10(stbi__context* s);  // stbi__get16be

// stbi__get32be: a big-endian 32-bit value.
static uint32_t Get32be(stbi__context* s)
{
    uint32_t z = FUN_140b60b10(s);
    return (z << 16) + FUN_140b60b10(s);
}

// stbi__get_chunk_header: reads a chunk's length and type.
stbi__pngchunk FUN_140b62340(stbi__context* s)
{
    stbi__pngchunk c;
    c.length = Get32be(s);
    c.type = Get32be(s);
    return c;
}
}   // namespace f4m_140b62340

// @f4 0x140b623a0
namespace f4m_140b623a0 {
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

extern const char* DAT_145a67c08;          // stbi__g_failure_reason
extern const uint8_t DAT_14377ff30[8];     // png_sig: 137 80 78 71 13 10 26 10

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
int FUN_140b623a0(stbi__context* s)
{
    for (int i = 0; i < 8; ++i)
    {
        if (Get8(s) != DAT_14377ff30[i])
        {
            DAT_145a67c08 = "bad png sig";
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_140b623a0

// @f4 0x140b624a0
namespace f4m_140b624a0 {
// stbi__paeth: the PNG Paeth predictor.  src: stb_image (public domain library)
int FUN_140b624a0(int a, int b, int c)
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
}   // namespace f4m_140b624a0

// @f4 0x140b62510
namespace f4m_140b62510 {
// src: PC_PDB_2019 0x140b62510 (stb_image, included by Game/Interface/Menus/MainMenu_ModManager.cpp)
typedef unsigned char stbi_uc;
typedef unsigned int stbi__uint32;

extern const char* DAT_145a67c08;   // stbi__g_failure_reason

// src: reasoned (stb_image stbi__context, leading fields)
struct stbi__context {
    stbi__uint32 img_x;
    stbi__uint32 img_y;
    int img_n;
    int img_out_n;
};

// src: reasoned (stb_image stbi__png)
struct stbi__png {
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
    STBI__F_avg_first,
    STBI__F_paeth_first
};

extern stbi_uc DAT_14377fbc0[5];   // src: reasoned (stb_image first_row_filter)
extern stbi_uc DAT_14377fbc8[9];   // src: reasoned (stb_image stbi__depth_scale_table)

static inline int stbi__err(const char* str)
{
    DAT_145a67c08 = str;
    return 0;
}

static inline void* stbi__malloc(size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

static int stbi__paeth(int a, int b, int c)
{
    int p = a + b - c;
    int pa = abs(p - a);
    int pb = abs(p - b);
    int pc = abs(p - c);
    if (pa <= pb && pa <= pc) return a;
    if (pb <= pc) return b;
    return c;
}

int FUN_140b62510(stbi__png* a, stbi_uc* raw, stbi__uint32 raw_len, int out_n, stbi__uint32 x, stbi__uint32 y, int depth, int color)
{
    stbi__context* s = a->s;
    stbi__uint32 i, j, stride = x * out_n;
    stbi__uint32 img_len, img_width_bytes;
    int k;
    int img_n = s->img_n;

    a->out = (stbi_uc*)stbi__malloc(x * y * out_n);
    if (!a->out) return stbi__err("outofmem");

    img_width_bytes = (((img_n * x * depth) + 7) >> 3);
    img_len = (img_width_bytes + 1) * y;
    if (s->img_x == x && s->img_y == y) {
        if (raw_len != img_len) return stbi__err("not enough pixels");
    } else {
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
            cur += x * out_n - img_width_bytes;
            filter_bytes = 1;
            width = img_width_bytes;
        }

        if (j == 0) filter = DAT_14377fbc0[filter];

        for (k = 0; k < filter_bytes; ++k) {
            switch (filter) {
            case STBI__F_none: cur[k] = raw[k]; break;
            case STBI__F_sub: cur[k] = raw[k]; break;
            case STBI__F_up: cur[k] = (stbi_uc)((raw[k] + prior[k]) & 255); break;
            case STBI__F_avg: cur[k] = (stbi_uc)((raw[k] + (prior[k] >> 1)) & 255); break;
            case STBI__F_paeth: cur[k] = (stbi_uc)((raw[k] + stbi__paeth(0, prior[k], 0)) & 255); break;
            case STBI__F_avg_first: cur[k] = raw[k]; break;
            case STBI__F_paeth_first: cur[k] = raw[k]; break;
            }
        }

        if (depth == 8) {
            if (img_n != out_n)
                cur[img_n] = 255;
            raw += img_n;
            cur += out_n;
            prior += out_n;
        } else {
            raw += 1;
            cur += 1;
            prior += 1;
        }

        if (depth < 8 || img_n == out_n) {
            int nk = (width - 1) * img_n;
            switch (filter) {
            case STBI__F_none: memcpy(cur, raw, nk); break;
            case STBI__F_sub:
                for (k = 0; k < nk; ++k)
                    cur[k] = (stbi_uc)((raw[k] + cur[k - filter_bytes]) & 255);
                break;
            case STBI__F_up:
                for (k = 0; k < nk; ++k)
                    cur[k] = (stbi_uc)((raw[k] + prior[k]) & 255);
                break;
            case STBI__F_avg:
                for (k = 0; k < nk; ++k)
                    cur[k] = (stbi_uc)((raw[k] + ((prior[k] + cur[k - filter_bytes]) >> 1)) & 255);
                break;
            case STBI__F_paeth:
                for (k = 0; k < nk; ++k)
                    cur[k] = (stbi_uc)((raw[k] + stbi__paeth(cur[k - filter_bytes], prior[k], prior[k - filter_bytes])) & 255);
                break;
            case STBI__F_avg_first:
                for (k = 0; k < nk; ++k)
                    cur[k] = (stbi_uc)((raw[k] + (cur[k - filter_bytes] >> 1)) & 255);
                break;
            case STBI__F_paeth_first:
                for (k = 0; k < nk; ++k)
                    cur[k] = (stbi_uc)((raw[k] + stbi__paeth(cur[k - filter_bytes], 0, 0)) & 255);
                break;
            }
            raw += nk;
        } else {
            switch (filter) {
            case STBI__F_none:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k)
                        cur[k] = raw[k];
                break;
            case STBI__F_sub:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k)
                        cur[k] = (stbi_uc)((raw[k] + cur[k - out_n]) & 255);
                break;
            case STBI__F_up:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k)
                        cur[k] = (stbi_uc)((raw[k] + prior[k]) & 255);
                break;
            case STBI__F_avg:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k)
                        cur[k] = (stbi_uc)((raw[k] + ((prior[k] + cur[k - out_n]) >> 1)) & 255);
                break;
            case STBI__F_paeth:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k)
                        cur[k] = (stbi_uc)((raw[k] + stbi__paeth(cur[k - out_n], prior[k], prior[k - out_n])) & 255);
                break;
            case STBI__F_avg_first:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k)
                        cur[k] = (stbi_uc)((raw[k] + (cur[k - out_n] >> 1)) & 255);
                break;
            case STBI__F_paeth_first:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k)
                        cur[k] = (stbi_uc)((raw[k] + stbi__paeth(cur[k - out_n], 0, 0)) & 255);
                break;
            }
        }
    }

    if (depth < 8) {
        for (j = 0; j < y; ++j) {
            stbi_uc* cur = a->out + stride * j;
            stbi_uc* in = a->out + stride * j + x * out_n - img_width_bytes;
            stbi_uc scale = (color == 0) ? DAT_14377fbc8[depth] : 1;

            if (depth == 4) {
                for (k = x * img_n; k >= 2; k -= 2, ++in) {
                    *cur++ = scale * ((*in >> 4));
                    *cur++ = scale * ((*in) & 0x0f);
                }
                if (k > 0) *cur++ = scale * ((*in >> 4));
            } else if (depth == 2) {
                for (k = x * img_n; k >= 4; k -= 4, ++in) {
                    *cur++ = scale * ((*in >> 6));
                    *cur++ = scale * ((*in >> 4) & 0x03);
                    *cur++ = scale * ((*in >> 2) & 0x03);
                    *cur++ = scale * ((*in) & 0x03);
                }
                if (k > 0) *cur++ = scale * ((*in >> 6));
                if (k > 1) *cur++ = scale * ((*in >> 4) & 0x03);
                if (k > 2) *cur++ = scale * ((*in >> 2) & 0x03);
            } else if (depth == 1) {
                for (k = x * img_n; k >= 8; k -= 8, ++in) {
                    *cur++ = scale * ((*in >> 7));
                    *cur++ = scale * ((*in >> 6) & 0x01);
                    *cur++ = scale * ((*in >> 5) & 0x01);
                    *cur++ = scale * ((*in >> 4) & 0x01);
                    *cur++ = scale * ((*in >> 3) & 0x01);
                    *cur++ = scale * ((*in >> 2) & 0x01);
                    *cur++ = scale * ((*in >> 1) & 0x01);
                    *cur++ = scale * ((*in) & 0x01);
                }
                if (k > 0) *cur++ = scale * ((*in >> 7));
                if (k > 1) *cur++ = scale * ((*in >> 6) & 0x01);
                if (k > 2) *cur++ = scale * ((*in >> 5) & 0x01);
                if (k > 3) *cur++ = scale * ((*in >> 4) & 0x01);
                if (k > 4) *cur++ = scale * ((*in >> 3) & 0x01);
                if (k > 5) *cur++ = scale * ((*in >> 2) & 0x01);
                if (k > 6) *cur++ = scale * ((*in >> 1) & 0x01);
            }
            if (img_n != out_n) {
                int q;
                cur = a->out + stride * j;
                if (img_n == 1) {
                    for (q = x - 1; q >= 0; --q) {
                        cur[q * 2 + 1] = 255;
                        cur[q * 2 + 0] = cur[q];
                    }
                } else {
                    for (q = x - 1; q >= 0; --q) {
                        cur[q * 4 + 3] = 255;
                        cur[q * 4 + 2] = cur[q * 3 + 2];
                        cur[q * 4 + 1] = cur[q * 3 + 1];
                        cur[q * 4 + 0] = cur[q * 3 + 0];
                    }
                }
            }
        }
    }

    return 1;
}
}   // namespace f4m_140b62510
