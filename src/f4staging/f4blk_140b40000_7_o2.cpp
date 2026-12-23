// src/f4staging/f4blk_140b40000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>

// @f4 0x140b47030
namespace f4m_140b47030 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* initState);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: reasoned (stb_image zbuf layout)
struct stbi__zbuf {
    unsigned char* zbuffer;
    unsigned char* zbuffer_end;
    int num_bits;
    unsigned int code_buffer;
    char* zout;
    char* zout_start;
    char* zout_end;
    int z_expandable;
    char huff[0x1000 - 0x38];
};

int FUN_140b48c70(stbi__zbuf* a, int parse_header);

// src: reasoned
char* FUN_140b47030(const char* buffer, int len, int initial_size, int* outlen, int parse_header)
{
    stbi__zbuf a;
    char* p = (char*)GetMemoryManager().Allocate((size_t)initial_size, 0, false);
    if (p == 0) return 0;
    a.zbuffer = (unsigned char*)buffer;
    a.zbuffer_end = (unsigned char*)buffer + len;
    a.zout_start = p;
    a.zout = p;
    a.zout_end = p + initial_size;
    a.z_expandable = 1;
    if (FUN_140b48c70(&a, parse_header)) {
        if (outlen) *outlen = (int)(a.zout - a.zout_start);
        return a.zout_start;
    }
    GetMemoryManager().Deallocate(a.zout_start, false);
    return 0;
}
}   // namespace f4m_140b47030

// @f4 0x140b47140
namespace f4m_140b47140 {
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

// stbi__refill_buffer: reads the next block from the callbacks; at end of input, supplies a single zero byte.
void FUN_140b47140(stbi__context* s)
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
}   // namespace f4m_140b47140

// @f4 0x140b47200
namespace f4m_140b47200 {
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

int FUN_140b48e60(stbi__context* s);  // stbi__check_png_header

// stbi__rewind: back to the start of the input.
inline void Rewind(stbi__context* s)
{
    s->img_buffer = s->img_buffer_original;
}

// stbi__png_test: whether the input starts with a PNG signature (the input is rewound either way).
int FUN_140b47200(stbi__context* s)
{
    int r = FUN_140b48e60(s);
    Rewind(s);
    return r;
}
}   // namespace f4m_140b47200

// @f4 0x140b47230
namespace f4m_140b47230 {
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

uint8_t* FUN_140b4ad90(stbi__png* p, int* x, int* y, int* comp, int req_comp);  // stbi__do_png

// stbi__png_load
uint8_t* FUN_140b47230(stbi__context* s, int* x, int* y, int* comp, int req_comp)
{
    stbi__png p;
    p.s = s;
    return FUN_140b4ad90(&p, x, y, comp, req_comp);
}
}   // namespace f4m_140b47230

// @f4 0x140b47270
namespace f4m_140b47270 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// stbi__malloc: allocates from the game heap (STBI_MALLOC).  src: stb_image (public domain library)
void* FUN_140b47270(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}
}   // namespace f4m_140b47270

// @f4 0x140b472c0
namespace f4m_140b472c0 {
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

extern const char* DAT_145a678a8;  // stbi__g_failure_reason

int FUN_140b48e60(stbi__context* s);                                                       // stbi__check_png_header
uint8_t* FUN_140b4ad90(stbi__png* p, int* x, int* y, int* comp, int req_comp);             // stbi__do_png

// stbi__rewind: back to the start of the input.
inline void Rewind(stbi__context* s)
{
    s->img_buffer = s->img_buffer_original;
}

// stbi__png_test: whether the input starts with a PNG signature (the input is rewound either way).
inline int PngTest(stbi__context* s)
{
    int r = FUN_140b48e60(s);
    Rewind(s);
    return r;
}

// stbi__png_load
inline uint8_t* PngLoad(stbi__context* s, int* x, int* y, int* comp, int req_comp)
{
    stbi__png p;
    p.s = s;
    return FUN_140b4ad90(&p, x, y, comp, req_comp);
}

// stbi__load_main (PNG only): decodes the image, or fails with "unknown image type".
uint8_t* FUN_140b472c0(stbi__context* s, int* x, int* y, int* comp, int req_comp)
{
    if (PngTest(s))
        return PngLoad(s, x, y, comp, req_comp);
    DAT_145a678a8 = "unknown image type";
    return 0;
}
}   // namespace f4m_140b472c0

// @f4 0x140b47350
namespace f4m_140b47350 {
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

extern int DAT_145a675e4;  // stbi__vertically_flip_on_load

uint8_t* FUN_140b472c0(stbi__context* s, int* x, int* y, int* comp, int req_comp);  // stbi__load_main

// stbi__load_flip: loads the image, flipping it vertically when that option is set.
uint8_t* FUN_140b47350(stbi__context* s, int* x, int* y, int* comp, int req_comp)
{
    uint8_t* result = FUN_140b472c0(s, x, y, comp, req_comp);

    if (DAT_145a675e4 && result != 0)
    {
        int w = *x, h = *y;
        int depth = req_comp ? req_comp : *comp;
        int row, col, z;
        uint8_t temp;

        for (row = 0; row < (h >> 1); row++)
        {
            for (col = 0; col < w; col++)
            {
                for (z = 0; z < depth; z++)
                {
                    temp = result[(row * w + col) * depth + z];
                    result[(row * w + col) * depth + z] = result[((h - row - 1) * w + col) * depth + z];
                    result[((h - row - 1) * w + col) * depth + z] = temp;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140b47350

// @f4 0x140b47440
namespace f4m_140b47440 {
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

void FUN_140b47140(stbi__context* s);  // stbi__refill_buffer

// stbi__get8: the next input byte, or 0 past the end.
uint8_t FUN_140b47440(stbi__context* s)
{
    if (s->img_buffer < s->img_buffer_end)
        return *s->img_buffer++;
    if (s->read_from_callbacks)
    {
        FUN_140b47140(s);
        return *s->img_buffer++;
    }
    return 0;
}
}   // namespace f4m_140b47440

// @f4 0x140b474a0
namespace f4m_140b474a0 {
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

// stbi__skip: skips n input bytes (to the end when n is negative).
void FUN_140b474a0(stbi__context* s, int n)
{
    if (n < 0)
    {
        s->img_buffer = s->img_buffer_end;
        return;
    }
    if (s->io.read)
    {
        int blen = (int)(s->img_buffer_end - s->img_buffer);
        if (blen < n)
        {
            s->img_buffer = s->img_buffer_end;
            (s->io.skip)(s->io_user_data, n - blen);
            return;
        }
    }
    s->img_buffer += n;
}
}   // namespace f4m_140b474a0

// @f4 0x140b47500
namespace f4m_140b47500 {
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

// stbi__getn: reads n bytes into buffer; returns whether all of them were available.
int FUN_140b47500(stbi__context* s, uint8_t* buffer, int n)
{
    if (s->io.read)
    {
        int blen = (int)(s->img_buffer_end - s->img_buffer);
        if (blen < n)
        {
            int res, count;
            memcpy(buffer, s->img_buffer, blen);
            count = (s->io.read)(s->io_user_data, (char*)buffer + blen, n - blen);
            res = (count == (n - blen));
            s->img_buffer = s->img_buffer_end;
            return res;
        }
    }
    if (s->img_buffer + n <= s->img_buffer_end)
    {
        memcpy(buffer, s->img_buffer, n);
        s->img_buffer += n;
        return 1;
    }
    else
        return 0;
}
}   // namespace f4m_140b47500

// @f4 0x140b475d0
namespace f4m_140b475d0 {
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

void FUN_140b47140(stbi__context* s);  // stbi__refill_buffer

// stbi__get8 (stbi_inline): the next input byte, or 0 past the end.
__forceinline uint8_t Get8(stbi__context* s)
{
    if (s->img_buffer < s->img_buffer_end)
        return *s->img_buffer++;
    if (s->read_from_callbacks)
    {
        FUN_140b47140(s);
        return *s->img_buffer++;
    }
    return 0;
}

// stbi__get16be: a big-endian 16-bit value.
int FUN_140b475d0(stbi__context* s)
{
    int z = Get8(s);
    return (z << 8) + Get8(s);
}
}   // namespace f4m_140b475d0

// @f4 0x140b47690
namespace f4m_140b47690 {
struct stbi__context;

int FUN_140b475d0(stbi__context* s);  // stbi__get16be

// stbi__get32be: a big-endian 32-bit value.  src: stb_image (public domain library)
uint32_t FUN_140b47690(stbi__context* s)
{
    uint32_t z = FUN_140b475d0(s);
    return (z << 16) + FUN_140b475d0(s);
}
}   // namespace f4m_140b47690

// @f4 0x140b476f0
namespace f4m_140b476f0 {
// src: stb_image (public domain / MIT, Sean Barrett), FUN_140b476f0: converts
// an 8-bit image between 1-4 channels, using the game's memory manager.

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern const char* DAT_145a678a8;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

static inline void* stbi_malloc(uint64_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

static inline void stbi_free(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}

static inline uint8_t compute_y(int r, int g, int b)
{
    return (uint8_t)(((r * 77) + (g * 150) + (29 * b)) >> 8);
}

uint8_t* FUN_140b476f0(uint8_t* data, int img_n, int req_comp, unsigned int x, unsigned int y)
{
    int i, j;
    uint8_t* good;

    if (req_comp == img_n)
        return data;

    good = (uint8_t*)stbi_malloc(req_comp * x * y);
    if (good == 0) {
        stbi_free(data);
        DAT_145a678a8 = "outofmem";
        return 0;
    }

    for (j = 0; j < (int)y; ++j) {
        uint8_t* src = data + j * x * img_n;
        uint8_t* dest = good + j * x * req_comp;

        switch (img_n * 8 + req_comp) {
        case 1 * 8 + 2:
            for (i = x - 1; i >= 0; --i, src += 1, dest += 2) dest[0] = src[0], dest[1] = 255;
            break;
        case 1 * 8 + 3:
            for (i = x - 1; i >= 0; --i, src += 1, dest += 3) dest[0] = dest[1] = dest[2] = src[0];
            break;
        case 1 * 8 + 4:
            for (i = x - 1; i >= 0; --i, src += 1, dest += 4) dest[0] = dest[1] = dest[2] = src[0], dest[3] = 255;
            break;
        case 2 * 8 + 1:
            for (i = x - 1; i >= 0; --i, src += 2, dest += 1) dest[0] = src[0];
            break;
        case 2 * 8 + 3:
            for (i = x - 1; i >= 0; --i, src += 2, dest += 3) dest[0] = dest[1] = dest[2] = src[0];
            break;
        case 2 * 8 + 4:
            for (i = x - 1; i >= 0; --i, src += 2, dest += 4) dest[0] = dest[1] = dest[2] = src[0], dest[3] = src[1];
            break;
        case 3 * 8 + 4:
            for (i = x - 1; i >= 0; --i, src += 3, dest += 4) dest[0] = src[0], dest[1] = src[1], dest[2] = src[2], dest[3] = 255;
            break;
        case 3 * 8 + 1:
            for (i = x - 1; i >= 0; --i, src += 3, dest += 1) dest[0] = compute_y(src[0], src[1], src[2]);
            break;
        case 3 * 8 + 2:
            for (i = x - 1; i >= 0; --i, src += 3, dest += 2) dest[0] = compute_y(src[0], src[1], src[2]), dest[1] = 255;
            break;
        case 4 * 8 + 1:
            for (i = x - 1; i >= 0; --i, src += 4, dest += 1) dest[0] = compute_y(src[0], src[1], src[2]);
            break;
        case 4 * 8 + 2:
            for (i = x - 1; i >= 0; --i, src += 4, dest += 2) dest[0] = compute_y(src[0], src[1], src[2]), dest[1] = src[3];
            break;
        case 4 * 8 + 3:
            for (i = x - 1; i >= 0; --i, src += 4, dest += 3) dest[0] = src[0], dest[1] = src[1], dest[2] = src[2];
            break;
        default:
            break;
        }
    }

    stbi_free(data);
    return good;
}
}   // namespace f4m_140b476f0

// @f4 0x140b47c60
namespace f4m_140b47c60 {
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

extern const char* DAT_145a678a8;  // stbi__g_failure_reason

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
    DAT_145a678a8 = reason;
    return 0;
}

// stbi__zbuild_huffman: builds the canonical Huffman table (and the 9-bit fast table) from code lengths.
int FUN_140b47c60(stbi__zhuffman* z, uint8_t* sizelist, int num)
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
}   // namespace f4m_140b47c60

// @f4 0x140b47fc0
namespace f4m_140b47fc0 {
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
int FUN_140b47fc0(stbi__zbuf* a, stbi__zhuffman* z)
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
}   // namespace f4m_140b47fc0
