// src/f4staging/f4blk_142450000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14245e660
namespace f4m_14245e660 {
uint8_t FUN_14245f8e0(int64_t, char *);

void FUN_14245e660(int64_t a1,int a2)
{
    char *v1;

    if (a1 == 0) {
        return;
    }
    if (!(a2 <= 0xf)) {
        v1 = "Only compression windows <= 32k supported by PNG";
    }
    else {
        if (8 <= a2) goto LAB_14245e693;
        v1 = "Only compression windows >= 256 supported by PNG";
    }
    FUN_14245f8e0(a1,v1);
LAB_14245e693:
    if (a2 == 8) {
        FUN_14245f8e0(a1,"Compression window is being reset to 512");
        a2 = 9;
    }
    *(uint32_t *)(a1 + 0x158) = *(uint32_t *)(a1 + 0x158) | 8;
    *(int *)(a1 + 0x1d0) = a2;
    return;
}
}   // namespace f4m_14245e660

// @f4 0x14245e6d0
namespace f4m_14245e6d0 {
extern "C" void FUN_14245f8e0(void* self, const char* message);

extern "C" void FUN_14245e6d0(void* self, uint32_t method)
{
    if (self == nullptr) {
        return;
    }
    if (method != 8) {
        FUN_14245f8e0(self, "Only compression method 8 is supported by PNG");
    }
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x158) |= 0x10;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x1CC) = method;
}
}   // namespace f4m_14245e6d0

// @f4 0x14245e770
namespace f4m_14245e770 {
uint8_t FUN_14245f8e0(int64_t, char *);

void FUN_14245e770(int64_t a1,int a2)
{
    char *v1;

    if (a1 == 0) {
        return;
    }
    if (!(a2 <= 0xf)) {
        v1 = "Only compression windows <= 32k supported by PNG";
    }
    else {
        if (8 <= a2) goto LAB_14245e7a3;
        v1 = "Only compression windows >= 256 supported by PNG";
    }
    FUN_14245f8e0(a1,v1);
LAB_14245e7a3:
    if (a2 == 8) {
        FUN_14245f8e0(a1,"Text compression window is being reset to 512");
        a2 = 9;
    }
    *(uint32_t *)(a1 + 0x158) = *(uint32_t *)(a1 + 0x158) | 0x8000000;
    *(int *)(a1 + 0x1e4) = a2;
    return;
}
}   // namespace f4m_14245e770

// @f4 0x14245e7e0
namespace f4m_14245e7e0 {
typedef struct png_struct png_struct;

// png_warning(stream, message) // src: HINTS.txt call graph
extern void FUN_14245f8e0(png_struct *png_ptr, const char *message);
extern const char DAT_14302aa98[];  // "Only compression method 8 is supported by PNG"

// FUN_14245e7e0: sets the compression method on a PNG stream. Only method 8
// (deflate) is valid; anything else goes through png_warning first.
// src: reasoned
void FUN_14245e7e0(png_struct *png_ptr, int compression_method)
{
    if (png_ptr == nullptr) {
        return;
    }

    if (compression_method != 8) {
        FUN_14245f8e0(png_ptr, DAT_14302aa98);
    }

    *(uint32_t *)((uint8_t *)png_ptr + 0x158) |= 0x10000000u;
    *(uint32_t *)((uint8_t *)png_ptr + 0x1e0) = (uint32_t)compression_method;
}
}   // namespace f4m_14245e7e0
