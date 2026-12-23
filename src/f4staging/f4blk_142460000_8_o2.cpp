// src/f4staging/f4blk_142460000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1424684b0
namespace f4m_1424684b0 {
uint64_t FUN_142458cf0(uint64_t, uint64_t, uint32_t, uint32_t);

void FUN_1424684b0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg1 == 0)) {
        if (!(arg2 == 0)) {
            const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg2 + 0x130);
            if (!(value261 == 0)) {
                if (!(value261 == arg3)) {
                    FUN_142458cf0(arg1, arg2, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x40), 0);
                }
            }
            *reinterpret_cast<uint64_t*>(arg2 + 0x130) = arg3;
            if (!(arg3 == 0)) {
                *reinterpret_cast<uint32_t*>(arg2 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x8) | 0x8000);
            }
        }
    }
}
}   // namespace f4m_1424684b0

// @f4 0x142468510
namespace f4m_142468510 {
// FUN_142468510: png_set_compression_buffer_size (libpng): replaces the compression buffer,
// clamping the size to 0xFFFFFFFF with a warning, and resets the output stream state.
// src: libpng (string "Attempt to set buffer size beyond max ignored")

struct png_struct_def;

void FUN_1424796f0(png_struct_def* a_png, void* a_ptr);
void* FUN_142479690(png_struct_def* a_png, unsigned long long a_size);
void FUN_14245f8e0(png_struct_def* a_png, const char* a_message);

struct png_struct_def
{
    unsigned char pad000[0x168];
    unsigned int avail_in;
    unsigned char pad16c[0x4];
    unsigned char* next_out;
    unsigned int avail_out;
    unsigned char pad17c[0x3c];
    unsigned char* zbuf;
    unsigned int zbuf_size;
};

void FUN_142468510(png_struct_def* a_png, unsigned long long a_size)
{
    if (a_png == 0) {
        return;
    }
    FUN_1424796f0(a_png, a_png->zbuf);
    if (a_size > 0xffffffff) {
        FUN_14245f8e0(a_png, "Attempt to set buffer size beyond max ignored");
        a_png->zbuf_size = 0xffffffff;
        a_size = 0xffffffff;
    } else {
        a_png->zbuf_size = static_cast<unsigned int>(a_size);
    }
    a_png->zbuf = static_cast<unsigned char*>(FUN_142479690(a_png, a_size));
    a_png->next_out = a_png->zbuf;
    a_png->avail_out = 0;
    a_png->avail_in = 0;
}
}   // namespace f4m_142468510

// @f4 0x142468630
namespace f4m_142468630 {
extern "C" void FUN_14245fc40(void* self, const char* message);
extern "C" int  FUN_142467b00(void* self, void* a, void* b, uint32_t c);

// src: reasoned name
struct Self;

// src: reasoned name — reports when the store failed.
void FUN_142468630(Self* self, void* a, void* b, uint32_t c)
{
    if (FUN_142467b00(self, a, b, c))
    {
        FUN_14245fc40(self, "Insufficient memory to store text");
        __debugbreak();
    }
}
}   // namespace f4m_142468630

// @f4 0x1424688e0
namespace f4m_1424688e0 {
// addr: 0x1424688e0
// src: reasoned name

extern "C" void FUN_142468900(void* object, int zero, void* extra, void* value);

void FUN_1424688e0(void* object, void* value)
{
    void* extra = *reinterpret_cast<void**>(static_cast<char*>(object) + 8);
    FUN_142468900(object, 0, extra, value);
    goto done;
done:;
}
}   // namespace f4m_1424688e0

// @f4 0x142468fc0
namespace f4m_142468fc0 {
struct Block_142468fc0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

void FUN_142468fc0(Block_142468fc0* a, Block_142468fc0* b)
{
    Block_142468fc0 temp = *a;
    *a = *b;
    *b = temp;
}
}   // namespace f4m_142468fc0
