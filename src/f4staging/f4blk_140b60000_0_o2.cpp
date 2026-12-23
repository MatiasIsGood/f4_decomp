// src/f4staging/f4blk_140b60000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"

// @f4 0x140b60360
namespace f4m_140b60360 {
struct Value_140b60360;
void FUN_1420b9c30(void* interface, Value_140b60360* value, void* data) throw();

struct Value_140b60360 {
    bool Managed() const throw() { return (type >> 6) & 1; }
    Value_140b60360(const Value_140b60360& other) throw() : interface(0), type(other.type), data(other.data), auxiliary(other.auxiliary)
    {
        if (Managed()) {
            interface = other.interface;
            FUN_1420b9c30(interface, this, data);
        }
    }
    void* interface;
    uint32_t type;
    void* data;
    void* auxiliary;
};

struct Menu_140b60360 {
    char pad00[0x20];
    Value_140b60360 root;

    void FUN_140b60360();
};

extern uint32_t DAT_145a67a48;
extern bool DAT_145a67a1b;
extern uint64_t DAT_145b5b6d8;
extern float DAT_142c4b194;
extern float DAT_14377fec0;
extern float DAT_145a67a28;

void FUN_140b70390() throw();
void FUN_140b73eb0(Value_140b60360* value) throw();
void FUN_140b65760(uint32_t a, uint32_t b) throw();

void Menu_140b60360::FUN_140b60360()
{
    if ((DAT_145a67a48 & 0x8f) != 10)
        return;
    FUN_140b70390();
    {
        Value_140b60360 copy(root);
        FUN_140b73eb0(&copy);
    }
    if (!DAT_145a67a1b)
        return;
    float elapsed = (float)DAT_145b5b6d8 * DAT_142c4b194 - DAT_145a67a28;
    if (elapsed >= DAT_14377fec0) {
        DAT_145a67a1b = false;
        DAT_145a67a28 = 0.0f;
        FUN_140b65760(12, 0x15);
    }
}
}   // namespace f4m_140b60360

// @f4 0x140b60440
namespace f4m_140b60440 {
// src: reasoned name

void FUN_140b6db30();
void* FUN_140b6dc10();

void* FUN_140b60440()
{
    FUN_140b6db30();
    return FUN_140b6dc10();
}
}   // namespace f4m_140b60440

// @f4 0x140b60460
namespace f4m_140b60460 {
extern uint32_t DAT_145a67a48;

bool FUN_140b60460()
{
    return (DAT_145a67a48 & 143) == 10;
}
}   // namespace f4m_140b60460

// @f4 0x140b60480
namespace f4m_140b60480 {
void FUN_140b6dd10(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b60480(char* arg0)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x28));
    uint32_t value2 = value1 & 0x8f;
    if (value2 == 0xA) {
        FUN_140b6dd10((arg0 + 0x20));
    }
}
}   // namespace f4m_140b60480

// @f4 0x140b604a0
namespace f4m_140b604a0 {
extern uint8_t DAT_145a67a14;

int FUN_140b604a0() { return DAT_145a67a14; }
}   // namespace f4m_140b604a0

// @f4 0x140b604b0
namespace f4m_140b604b0 {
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

uint8_t* FUN_140b60890(stbi__context* s, int* x, int* y, int* comp, int req_comp);  // stbi__load_flip

// stbi__start_mem: reads from a memory buffer.
inline void StartMem(stbi__context* s, const uint8_t* buffer, int len)
{
    s->io.read = 0;
    s->read_from_callbacks = 0;
    s->img_buffer = s->img_buffer_original = (uint8_t*)buffer;
    s->img_buffer_end = (uint8_t*)buffer + len;
}

// stbi_load_from_memory
uint8_t* FUN_140b604b0(const uint8_t* buffer, int len, int* x, int* y, int* comp, int req_comp)
{
    stbi__context s;
    StartMem(&s, buffer, len);
    return FUN_140b60890(&s, x, y, comp, req_comp);
}
}   // namespace f4m_140b604b0

// @f4 0x140b60520
namespace f4m_140b60520 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// stbi_image_free: releases an image returned by the loader (STBI_FREE is the game heap).  src: stb_image (public domain library)
void FUN_140b60520(void* retval_from_stbi_load)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, retval_from_stbi_load, false);
}
}   // namespace f4m_140b60520

// @f4 0x140b60570
namespace f4m_140b60570 {
// src: PC_PDB_2019 0x140b60570

extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980;
}

class MemoryManager {
    friend char* stbi_zlib_decode_malloc_guesssize_headerflag(const char* buffer, int len, int initial_size, int* outlen, int parse_header);
protected:
    static void UpdateInitState(char* mgr, uint32_t* state);
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* ptr, bool aligned);
};

struct stbi_zbuf_140b60570 {
    const char* zbuffer;     // +0x00
    const char* zbuffer_end; // +0x08
    uint64_t unk10;          // +0x10
    char* zout;              // +0x18
    char* zout_start;        // +0x20
    char* zout_end;          // +0x28
    int z_expandable;        // +0x30
    uint8_t unk34[0xfcc];    // total 0x1000
};

extern int FUN_140b621b0(stbi_zbuf_140b60570* a, int parse_header);

char* stbi_zlib_decode_malloc_guesssize_headerflag(const char* buffer, int len, int initial_size, int* outlen, int parse_header)
{
    stbi_zbuf_140b60570 a;
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    char* p = static_cast<char*>(reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Allocate(initial_size, 0, false));
    if (!p) {
        return 0;
    }
    a.zbuffer = buffer;
    a.zbuffer_end = buffer + len;
    a.zout_start = p;
    a.zout = p;
    a.zout_end = p + initial_size;
    a.z_expandable = 1;
    if (FUN_140b621b0(&a, parse_header)) {
        if (outlen) {
            *outlen = static_cast<int>(a.zout - a.zout_start);
        }
        return a.zout_start;
    }
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Deallocate(a.zout_start, false);
    return 0;
}
}   // namespace f4m_140b60570

// @f4 0x140b60680
namespace f4m_140b60680 {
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
void FUN_140b60680(stbi__context* s)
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
}   // namespace f4m_140b60680

// @f4 0x140b60740
namespace f4m_140b60740 {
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

int FUN_140b623a0(stbi__context* s);  // stbi__check_png_header

// stbi__rewind: back to the start of the input.
inline void Rewind(stbi__context* s)
{
    s->img_buffer = s->img_buffer_original;
}

// stbi__png_test: whether the input starts with a PNG signature (the input is rewound either way).
int FUN_140b60740(stbi__context* s)
{
    int r = FUN_140b623a0(s);
    Rewind(s);
    return r;
}
}   // namespace f4m_140b60740

// @f4 0x140b60770
namespace f4m_140b60770 {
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

uint8_t* FUN_140b642d0(stbi__png* p, int* x, int* y, int* comp, int req_comp);  // stbi__do_png

// stbi__png_load
uint8_t* FUN_140b60770(stbi__context* s, int* x, int* y, int* comp, int req_comp)
{
    stbi__png p;
    p.s = s;
    return FUN_140b642d0(&p, x, y, comp, req_comp);
}
}   // namespace f4m_140b60770

// @f4 0x140b607b0
namespace f4m_140b607b0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// stbi__malloc: allocates from the game heap (STBI_MALLOC).  src: stb_image (public domain library)
void* FUN_140b607b0(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}
}   // namespace f4m_140b607b0

// @f4 0x140b60800
namespace f4m_140b60800 {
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

extern const char* DAT_145a67c08;  // stbi__g_failure_reason

int FUN_140b623a0(stbi__context* s);                                                       // stbi__check_png_header
uint8_t* FUN_140b642d0(stbi__png* p, int* x, int* y, int* comp, int req_comp);             // stbi__do_png

// stbi__rewind: back to the start of the input.
inline void Rewind(stbi__context* s)
{
    s->img_buffer = s->img_buffer_original;
}

// stbi__png_test: whether the input starts with a PNG signature (the input is rewound either way).
inline int PngTest(stbi__context* s)
{
    int r = FUN_140b623a0(s);
    Rewind(s);
    return r;
}

// stbi__png_load
inline uint8_t* PngLoad(stbi__context* s, int* x, int* y, int* comp, int req_comp)
{
    stbi__png p;
    p.s = s;
    return FUN_140b642d0(&p, x, y, comp, req_comp);
}

// stbi__load_main (PNG only): decodes the image, or fails with "unknown image type".
uint8_t* FUN_140b60800(stbi__context* s, int* x, int* y, int* comp, int req_comp)
{
    if (PngTest(s))
        return PngLoad(s, x, y, comp, req_comp);
    DAT_145a67c08 = "unknown image type";
    return 0;
}
}   // namespace f4m_140b60800

// @f4 0x140b60890
namespace f4m_140b60890 {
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

extern int DAT_145a67a10;  // stbi__vertically_flip_on_load

uint8_t* FUN_140b60800(stbi__context* s, int* x, int* y, int* comp, int req_comp);  // stbi__load_main

// stbi__load_flip: loads the image, flipping it vertically when that option is set.
uint8_t* FUN_140b60890(stbi__context* s, int* x, int* y, int* comp, int req_comp)
{
    uint8_t* result = FUN_140b60800(s, x, y, comp, req_comp);

    if (DAT_145a67a10 && result != 0)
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
}   // namespace f4m_140b60890

// @f4 0x140b60980
namespace f4m_140b60980 {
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

void FUN_140b60680(stbi__context* s);  // stbi__refill_buffer

// stbi__get8: the next input byte, or 0 past the end.
uint8_t FUN_140b60980(stbi__context* s)
{
    if (s->img_buffer < s->img_buffer_end)
        return *s->img_buffer++;
    if (s->read_from_callbacks)
    {
        FUN_140b60680(s);
        return *s->img_buffer++;
    }
    return 0;
}
}   // namespace f4m_140b60980

// @f4 0x140b609e0
namespace f4m_140b609e0 {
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
void FUN_140b609e0(stbi__context* s, int n)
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
}   // namespace f4m_140b609e0

// @f4 0x140b60a40
namespace f4m_140b60a40 {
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
int FUN_140b60a40(stbi__context* s, uint8_t* buffer, int n)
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
}   // namespace f4m_140b60a40

// @f4 0x140b60b10
namespace f4m_140b60b10 {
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

void FUN_140b60680(stbi__context* s);  // stbi__refill_buffer

// stbi__get8 (stbi_inline): the next input byte, or 0 past the end.
__forceinline uint8_t Get8(stbi__context* s)
{
    if (s->img_buffer < s->img_buffer_end)
        return *s->img_buffer++;
    if (s->read_from_callbacks)
    {
        FUN_140b60680(s);
        return *s->img_buffer++;
    }
    return 0;
}

// stbi__get16be: a big-endian 16-bit value.
int FUN_140b60b10(stbi__context* s)
{
    int z = Get8(s);
    return (z << 8) + Get8(s);
}
}   // namespace f4m_140b60b10

// @f4 0x140b60bd0
namespace f4m_140b60bd0 {
struct stbi__context;

int FUN_140b60b10(stbi__context* s);  // stbi__get16be

// stbi__get32be: a big-endian 32-bit value.  src: stb_image (public domain library)
uint32_t FUN_140b60bd0(stbi__context* s)
{
    uint32_t z = FUN_140b60b10(s);
    return (z << 16) + FUN_140b60b10(s);
}
}   // namespace f4m_140b60bd0

// @f4 0x140b60c30
namespace f4m_140b60c30 {
// src: stb_image (public domain / MIT, Sean Barrett), convert_format: converts
// an 8-bit image between 1-4 channels, using the game's memory manager.

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern const char* DAT_145a67c08;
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

uint8_t* convert_format(uint8_t* data, int img_n, int req_comp, unsigned int x, unsigned int y)
{
    int i, j;
    uint8_t* good;

    if (req_comp == img_n)
        return data;

    good = (uint8_t*)stbi_malloc(req_comp * x * y);
    if (good == 0) {
        stbi_free(data);
        DAT_145a67c08 = "outofmem";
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
}   // namespace f4m_140b60c30
