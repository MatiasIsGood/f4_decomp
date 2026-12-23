// src/f4staging/f4blk_140b60000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b63250
namespace f4m_140b63250 {
struct ImageHeader {
    unsigned int width;
    unsigned int height;
    int bitsPerPixel;
};

struct Image {
    ImageHeader* header;
    uint8_t field_08[16];
    uint8_t* pixels;
};

struct HeapManager;

extern int DAT_1438cce00;
extern HeapManager DAT_1438cc980;

void FUN_141b0f450(HeapManager* heap, int* initState);
void* FUN_141b0efd0(HeapManager* heap, size_t size, unsigned int alignment, bool flag);
void FUN_141b0f2e0(HeapManager* heap, void* memory, int alignment);
int FUN_140b62510(Image* image, uint8_t* source, int remaining, int elementSize, int columns, int rows, int param5, int param6);

static inline void* AllocMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

static inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Interlaced image: decode seven passes and scatter each into the full-size buffer.
int FUN_140b63250(Image* image, uint8_t* source, int remaining, int elementSize, int param5, int param6, int interlaced)
{
    if (interlaced == 0)
        return FUN_140b62510(image, source, remaining, elementSize, image->header->width, image->header->height, param5, param6);

    size_t totalSize = image->header->height * image->header->width * elementSize;
    uint8_t* buffer = static_cast<uint8_t*>(AllocMemory(totalSize));

    for (int pass = 0; pass < 7; ++pass) {
        const int startColumn[7] = { 0, 4, 0, 2, 0, 1, 0 };
        const int startRow[7] = { 0, 0, 4, 0, 2, 0, 1 };
        const int columnStep[7] = { 8, 8, 4, 4, 2, 2, 1 };
        const int rowStep[7] = { 8, 8, 8, 4, 4, 2, 2 };

        int columns = (image->header->width - startColumn[pass] + columnStep[pass] - 1) / columnStep[pass];
        int rows = (image->header->height - startRow[pass] + rowStep[pass] - 1) / rowStep[pass];
        if (columns && rows) {
            unsigned int passSize = (((image->header->bitsPerPixel * columns * param5 + 7) >> 3) + 1) * rows;
            if (!FUN_140b62510(image, source, remaining, elementSize, columns, rows, param5, param6)) {
                FreeMemory(buffer);
                return 0;
            }

            for (int row = 0; row < rows; ++row) {
                for (int column = 0; column < columns; ++column) {
                    memcpy(
                        buffer + (row * rowStep[pass] + startRow[pass]) * image->header->width * elementSize + (column * columnStep[pass] + startColumn[pass]) * elementSize,
                        image->pixels + (row * columns + column) * elementSize,
                        elementSize);
                }
            }

            FreeMemory(image->pixels);
            source += passSize;
            remaining -= passSize;
        }
    }
    image->pixels = buffer;
    return 1;
}
}   // namespace f4m_140b63250

// @f4 0x140b63600
namespace f4m_140b63600 {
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
    uint8_t* img_buffer_original;  // 0xc8
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

// stbi__compute_transparency: clears alpha where the pixel equals the tRNS colour tc.
int FUN_140b63600(stbi__png* z, uint8_t tc[3], int out_n)
{
    stbi__context* s = z->s;
    uint32_t i, pixel_count = s->img_x * s->img_y;
    uint8_t* p = z->out;

    if (out_n == 2)
    {
        for (i = 0; i < pixel_count; ++i)
        {
            p[1] = (p[0] == tc[0] ? 0 : 255);
            p += 2;
        }
    }
    else
    {
        for (i = 0; i < pixel_count; ++i)
        {
            if (p[0] == tc[0] && p[1] == tc[1] && p[2] == tc[2])
                p[3] = 0;
            p += 4;
        }
    }
    return 1;
}
}   // namespace f4m_140b63600

// @f4 0x140b63680
namespace f4m_140b63680 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern const char* DAT_145a67c08;  // stbi__g_failure_reason

void FUN_141b0f450(MemoryManager* manager, int* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Allocates from the game heap, setting the heap up first if needed (STBI_MALLOC).
inline void* GameHeapAlloc(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Returns memory to the game heap, setting the heap up first if needed (STBI_FREE).
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// stb_image decoder input state; only the image size is used here.  src: stb_image (public domain library)
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

// stbi__expand_png_palette: replaces the palette indices in out with 3- or 4-byte palette colours.
int FUN_140b63680(stbi__png* a, uint8_t* palette, int len, int pal_img_n)
{
    uint32_t i, pixel_count = a->s->img_x * a->s->img_y;
    uint8_t *p, *temp_out, *orig = a->out;

    p = (uint8_t*)GameHeapAlloc(pixel_count * pal_img_n);
    if (p == 0)
    {
        DAT_145a67c08 = "outofmem";
        return 0;
    }

    temp_out = p;

    if (pal_img_n == 3)
    {
        for (i = 0; i < pixel_count; ++i)
        {
            int n = orig[i] * 4;
            p[0] = palette[n];
            p[1] = palette[n + 1];
            p[2] = palette[n + 2];
            p += 3;
        }
    }
    else
    {
        for (i = 0; i < pixel_count; ++i)
        {
            int n = orig[i] * 4;
            p[0] = palette[n];
            p[1] = palette[n + 1];
            p[2] = palette[n + 2];
            p[3] = palette[n + 3];
            p += 4;
        }
    }
    GameHeapFree(a->out);
    a->out = temp_out;

    (void)len;

    return 1;
}
}   // namespace f4m_140b63680

// @f4 0x140b637f0
namespace f4m_140b637f0 {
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
    uint8_t* img_buffer_original;  // 0xc8
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

extern int DAT_145a67a08;  // stbi__unpremultiply_on_load

// stbi__de_iphone: turns Apple's BGR(A) PNGs into RGB(A), unpremultiplying alpha when asked.
void FUN_140b637f0(stbi__png* z)
{
    stbi__context* s = z->s;
    uint32_t i, pixel_count = s->img_x * s->img_y;
    uint8_t* p = z->out;

    if (s->img_out_n == 3)
    {
        for (i = 0; i < pixel_count; ++i)
        {
            uint8_t t = p[0];
            p[0] = p[2];
            p[2] = t;
            p += 3;
        }
    }
    else
    {
        if (DAT_145a67a08)
        {
            for (i = 0; i < pixel_count; ++i)
            {
                uint8_t a = p[3];
                uint8_t t = p[0];
                if (a)
                {
                    p[0] = p[2] * 255 / a;
                    p[1] = p[1] * 255 / a;
                    p[2] = t * 255 / a;
                }
                else
                {
                    p[0] = p[2];
                    p[2] = t;
                }
                p += 4;
            }
        }
        else
        {
            for (i = 0; i < pixel_count; ++i)
            {
                uint8_t t = p[0];
                p[0] = p[2];
                p[2] = t;
                p += 4;
            }
        }
    }
}
}   // namespace f4m_140b637f0

// @f4 0x140b638c0
namespace f4m_140b638c0 {
// PNG header and chunk parser from the image loader.
// src: stb_image (public domain), stbi__parse_png_file

typedef unsigned char stbi_uc;
typedef unsigned int stbi__uint32;

struct stbi__context {
    stbi__uint32 img_x, img_y;
    int img_n, img_out_n;
    struct {
        void *read;
        void *skip;
        void *eof;
    } io;
    void *io_user_data;
    int read_from_callbacks;
    int buflen;
    stbi_uc buffer_start[128];
    stbi_uc *img_buffer, *img_buffer_end;
    stbi_uc *img_buffer_original, *img_buffer_original_end;
};

struct stbi__png {
    stbi__context *s;
    stbi_uc *idata, *expanded, *out;
};

struct stbi__pngchunk {
    stbi__uint32 length;
    stbi__uint32 type;
};

extern const char *DAT_145a67c08;
extern int DAT_145a67a0c;
extern const unsigned char DAT_14377fbc8[9];
extern char DAT_14377ff38[];

void FUN_140b60680(stbi__context *s);
unsigned int FUN_140b60b10(stbi__context *s);
int FUN_140b60a40(stbi__context *s, stbi_uc *out, int len);
void FUN_140b609e0(stbi__context *s, int n);
int FUN_140b623a0(stbi__context *s);
void *FUN_140b60570(void *data, int len, int raw_len, int *out_len, int flag);
int FUN_140b63250(stbi__png *z, stbi_uc *expanded, stbi__uint32 raw_len, int out_n, int depth, int color, int interlace);
int FUN_140b63600(stbi__png *z, stbi_uc *tc, int out_n);
int FUN_140b637f0(stbi__png *z);
int FUN_140b63680(stbi__png *z, stbi_uc *palette, stbi__uint32 pal_len, int out_n);
void *FUN_140137230(void *p, unsigned int size);
void FUN_140027330(void *p);

static inline stbi__uint32 stbi__get16be(stbi__context *s)
{
    return FUN_140b60b10(s);
}

static inline stbi__uint32 stbi__get32be(stbi__context *s)
{
    stbi__uint32 z = stbi__get16be(s);
    return (z << 16) + stbi__get16be(s);
}

static inline stbi__pngchunk stbi__get_chunk_header(stbi__context *s)
{
    stbi__pngchunk c;
    c.length = stbi__get32be(s);
    c.type = stbi__get32be(s);
    return c;
}

static inline void stbi__skip_local(stbi__context *s, int n)
{
    if (n < 0) {
        s->img_buffer = s->img_buffer_end;
        return;
    }
    if (s->io.read) {
        int blen = (int)(s->img_buffer_end - s->img_buffer);
        if (blen < n) {
            s->img_buffer = s->img_buffer_end;
            ((void (*)(void *, int))s->io.skip)(s->io_user_data, n - blen);
            return;
        }
    }
    s->img_buffer += n;
}

static inline int stbi__err(const char *str, const char *detail)
{
    DAT_145a67c08 = str;
    return 0;
}

int FUN_140b638c0(stbi__png *z, int scan, int req_comp)
{
    stbi_uc palette[1024], pal_img_n = 0;
    stbi_uc has_trans = 0, tc[3];
    stbi__uint32 ioff = 0, idata_limit = 0, i, pal_len = 0;
    int first = 1, k, interlace = 0, color = 0, depth = 0, is_iphone = 0;
    stbi__context *s = z->s;

    z->expanded = 0;
    z->idata = 0;
    z->out = 0;

    if (!FUN_140b623a0(s)) return 0;

    if (scan == 1) return 1;

    for (;;) {
        stbi__pngchunk c = stbi__get_chunk_header(s);
        switch (c.type) {
        case 0x43674249u: // CgBI
            is_iphone = 1;
            stbi__skip_local(s, c.length);
            break;
        case 0x49484452u: { // IHDR
            int comp, filter;
            if (!first) return stbi__err("multiple IHDR", "Corrupt PNG");
            first = 0;
            if (c.length != 13) return stbi__err("bad IHDR len", "Corrupt PNG");
            s->img_x = stbi__get32be(s);
            if (s->img_x > (1u << 24)) return stbi__err("too large", "Very large image (corrupt?)");
            s->img_y = stbi__get32be(s);
            if (s->img_y > (1u << 24)) return stbi__err("too large", "Very large image (corrupt?)");
            {
                stbi_uc value;
                if (s->img_buffer < s->img_buffer_end) {
                    value = *s->img_buffer++;
                } else if (s->read_from_callbacks) {
                    FUN_140b60680(s);
                    value = *s->img_buffer++;
                } else {
                    value = 0;
                }
                depth = value;
            }
            if (depth != 1 && depth != 2 && depth != 4 && depth != 8)
                return stbi__err("1/2/4/8-bit only", "PNG not supported: 1/2/4/8-bit only");
            {
                stbi_uc value;
                if (s->img_buffer < s->img_buffer_end) {
                    value = *s->img_buffer++;
                } else if (s->read_from_callbacks) {
                    FUN_140b60680(s);
                    value = *s->img_buffer++;
                } else {
                    value = 0;
                }
                color = value;
            }
            if (color > 6) return stbi__err("bad ctype", "Corrupt PNG");
            if (color == 3) pal_img_n = 3;
            else if (color & 1) return stbi__err("bad ctype", "Corrupt PNG");
            {
                stbi_uc value;
                if (s->img_buffer < s->img_buffer_end) {
                    value = *s->img_buffer++;
                } else if (s->read_from_callbacks) {
                    FUN_140b60680(s);
                    value = *s->img_buffer++;
                } else {
                    value = 0;
                }
                comp = value;
            }
            if (comp) return stbi__err("bad comp method", "Corrupt PNG");
            {
                stbi_uc value;
                if (s->img_buffer < s->img_buffer_end) {
                    value = *s->img_buffer++;
                } else if (s->read_from_callbacks) {
                    FUN_140b60680(s);
                    value = *s->img_buffer++;
                } else {
                    value = 0;
                }
                filter = value;
            }
            if (filter) return stbi__err("bad filter method", "Corrupt PNG");
            {
                stbi_uc value;
                if (s->img_buffer < s->img_buffer_end) {
                    value = *s->img_buffer++;
                } else if (s->read_from_callbacks) {
                    FUN_140b60680(s);
                    value = *s->img_buffer++;
                } else {
                    value = 0;
                }
                interlace = value;
            }
            if (interlace > 1) return stbi__err("bad interlace method", "Corrupt PNG");
            if (!s->img_x || !s->img_y) return stbi__err("0-pixel image", "Corrupt PNG");
            if (!pal_img_n) {
                s->img_n = (color & 2 ? 3 : 1) + (color & 4 ? 1 : 0);
                if ((1u << 30) / s->img_x / s->img_n < s->img_y)
                    return stbi__err("too large", "Image too large to decode");
                if (scan == 2) return 1;
            } else {
                s->img_n = 1;
                if ((1u << 30) / s->img_x / 4 < s->img_y)
                    return stbi__err("too large", "Corrupt PNG");
            }
            break;
        }
        case 0x504c5445u: { // PLTE
            if (first) return stbi__err("first not IHDR", "Corrupt PNG");
            if (c.length > 256 * 3) return stbi__err("invalid PLTE", "Corrupt PNG");
            pal_len = c.length / 3;
            if (pal_len * 3 != c.length) return stbi__err("invalid PLTE", "Corrupt PNG");
            for (i = 0; i < pal_len; ++i) {
                stbi_uc *p = palette + i * 4;
                stbi_uc *greenInput, *blueInput;
                {
                    stbi_uc value;
                    if (s->img_buffer < s->img_buffer_end) {
                        value = *s->img_buffer++;
                    } else if (s->read_from_callbacks) {
                        FUN_140b60680(s);
                        value = *s->img_buffer++;
                    } else {
                        value = 0;
                    }
                    greenInput = s->img_buffer;
                    p[0] = value;
                }
                {
                    stbi_uc value;
                    if (greenInput < s->img_buffer_end) {
                        value = *greenInput;
                        s->img_buffer = greenInput + 1;
                    } else if (s->read_from_callbacks) {
                        FUN_140b60680(s);
                        value = *s->img_buffer++;
                    } else {
                        value = 0;
                    }
                    blueInput = s->img_buffer;
                    p[1] = value;
                }
                {
                    stbi_uc value;
                    if (blueInput < s->img_buffer_end) {
                        value = *blueInput;
                        s->img_buffer = blueInput + 1;
                    } else if (s->read_from_callbacks) {
                        FUN_140b60680(s);
                        value = *s->img_buffer++;
                    } else {
                        value = 0;
                    }
                    p[2] = value;
                }
                p[3] = 255;
            }
            break;
        }
        case 0x74524e53u: { // tRNS
            if (first) return stbi__err("first not IHDR", "Corrupt PNG");
            if (z->idata) return stbi__err("tRNS after IDAT", "Corrupt PNG");
            if (pal_img_n) {
                if (scan == 2) { s->img_n = 4; return 1; }
                if (pal_len == 0) return stbi__err("tRNS before PLTE", "Corrupt PNG");
                if (c.length > pal_len) return stbi__err("bad tRNS len", "Corrupt PNG");
                pal_img_n = 4;
                for (i = 0; i < c.length; ++i)
                    {
                        stbi_uc value;
                        if (s->img_buffer < s->img_buffer_end) {
                            value = *s->img_buffer++;
                        } else if (s->read_from_callbacks) {
                            FUN_140b60680(s);
                            value = *s->img_buffer++;
                        } else {
                            value = 0;
                        }
                        palette[i * 4 + 3] = value;
                    }
            } else {
                if (!(s->img_n & 1)) return stbi__err("tRNS with alpha", "Corrupt PNG");
                if (c.length != (stbi__uint32)s->img_n * 2)
                    return stbi__err("bad tRNS len", "Corrupt PNG");
                has_trans = 1;
                for (k = 0; k < s->img_n; ++k)
                    tc[k] = (stbi_uc)(FUN_140b60b10(s) & 255) * DAT_14377fbc8[depth];
            }
            break;
        }
        case 0x49444154u: { // IDAT
            if (first) return stbi__err("first not IHDR", "Corrupt PNG");
            if (pal_img_n && !pal_len) return stbi__err("no PLTE", "Corrupt PNG");
            if (scan == 2) { s->img_n = pal_img_n; return 1; }
            if ((int)(ioff + c.length) < (int)ioff) return 0;
            if (ioff + c.length > idata_limit) {
                stbi_uc *p;
                if (idata_limit == 0) idata_limit = c.length > 4096 ? c.length : 4096;
                while (ioff + c.length > idata_limit)
                    idata_limit *= 2;
                p = (stbi_uc *)FUN_140137230(z->idata, idata_limit);
                if (p == 0) return stbi__err("outofmem", "Out of memory");
                z->idata = p;
            }
            if (!FUN_140b60a40(s, z->idata + ioff, c.length))
                return stbi__err("outofdata", "Corrupt PNG");
            ioff += c.length;
            break;
        }
        case 0x49454e44u: { // IEND
            stbi__uint32 raw_len, bpl;
            if (first) return stbi__err("first not IHDR", "Corrupt PNG");
            if (scan != 0) return 1;
            if (z->idata == 0) return stbi__err("no IDAT", "Corrupt PNG");
            bpl = (s->img_x * depth + 7) / 8;
            raw_len = bpl * s->img_y * s->img_n + s->img_y;
            z->expanded = (stbi_uc *)FUN_140b60570(z->idata, ioff, raw_len, (int *)&raw_len, !is_iphone);
            if (z->expanded == 0) return 0;
            FUN_140027330(z->idata);
            z->idata = 0;
            if ((req_comp == s->img_n + 1 && req_comp != 3 && !pal_img_n) || has_trans)
                s->img_out_n = s->img_n + 1;
            else
                s->img_out_n = s->img_n;
            if (!FUN_140b63250(z, z->expanded, raw_len, s->img_out_n, depth, color, interlace))
                return 0;
            if (has_trans)
                if (!FUN_140b63600(z, tc, s->img_out_n)) return 0;
            if (is_iphone && DAT_145a67a0c && s->img_out_n > 2)
                FUN_140b637f0(z);
            if (pal_img_n) {
                s->img_n = pal_img_n;
                s->img_out_n = pal_img_n;
                if (req_comp >= 3) s->img_out_n = req_comp;
                if (!FUN_140b63680(z, palette, pal_len, s->img_out_n))
                    return 0;
            }
            FUN_140027330(z->expanded);
            z->expanded = 0;
            return 1;
        }
        default:
            if (first) return stbi__err("first not IHDR", "Corrupt PNG");
            if ((c.type & (1u << 29)) == 0) {
                DAT_14377ff38[0] = (char)(c.type >> 24);
                DAT_14377ff38[1] = (char)(c.type >> 16);
                DAT_14377ff38[2] = (char)(c.type >> 8);
                DAT_14377ff38[3] = (char)(c.type >> 0);
                return stbi__err(DAT_14377ff38, "PNG not supported: unknown PNG chunk type");
            }
            FUN_140b609e0(s, c.length);
            break;
        }
        stbi__get32be(s);
    }
}
}   // namespace f4m_140b638c0
