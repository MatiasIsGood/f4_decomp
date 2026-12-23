// src/f4staging/f4blk_142480000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1424800a0
namespace f4m_1424800a0 {
// Stand-ins for the PNG writer's opaque state and per-channel sample depths.
struct png_struct_def
{
    unsigned char reserved[0x271];  // state before the user's image bit depth
    unsigned char usr_bit_depth;    // 0x271
};

struct png_color_8
{
    unsigned char red;    // 0x0
    unsigned char green;  // 0x1
    unsigned char blue;   // 0x2
    unsigned char gray;   // 0x3
    unsigned char alpha;  // 0x4
};

void FUN_14245f8e0(png_struct_def* png_ptr, const char* message);
void FUN_14247ee70(png_struct_def* png_ptr, unsigned int chunk_name,
                   const unsigned char* data, size_t size);

// Writes the sBIT chunk describing the significant bits of each sample.
// src: reasoned name, writes the PNG sBIT chunk (warning string "Invalid sBIT depth specified")
void png_write_sBIT(png_struct_def* png_ptr, const png_color_8* sbit, int color_type)
{
    unsigned char buf[4];
    size_t size;

    if ((color_type & 2) != 0)
    {
        unsigned char maxbits = color_type == 3 ? 8 : png_ptr->usr_bit_depth;

        if (sbit->red == 0 || sbit->red > maxbits ||
            sbit->green == 0 || sbit->green > maxbits ||
            sbit->blue == 0 || sbit->blue > maxbits)
        {
            FUN_14245f8e0(png_ptr, "Invalid sBIT depth specified");
            return;
        }

        buf[0] = sbit->red;
        buf[1] = sbit->green;
        buf[2] = sbit->blue;
        size = 3;
    }
    else
    {
        if (sbit->gray == 0 || sbit->gray > png_ptr->usr_bit_depth)
        {
            FUN_14245f8e0(png_ptr, "Invalid sBIT depth specified");
            return;
        }

        buf[0] = sbit->gray;
        size = 1;
    }

    if ((color_type & 4) != 0)
    {
        if (sbit->alpha == 0 || sbit->alpha > png_ptr->usr_bit_depth)
        {
            FUN_14245f8e0(png_ptr, "Invalid sBIT depth specified");
            return;
        }

        buf[size++] = sbit->alpha;
    }

    FUN_14247ee70(png_ptr, 0x73424954, buf, size);
}
}   // namespace f4m_1424800a0
