// src/f4staging/f4blk_142470000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14247a8f0
namespace f4m_14247a8f0 {
typedef unsigned char png_byte;
typedef png_byte* png_bytep;
typedef const png_byte* png_const_bytep;
typedef uint32_t png_uint_32;
typedef size_t png_size_t;

typedef struct png_row_info_struct
{
    png_uint_32 width;
    png_size_t rowbytes;
    png_byte color_type;
    png_byte bit_depth;
    png_byte channels;
    png_byte pixel_depth;   // +0x13
} png_row_info, *png_row_infop;

// src: libpng 1.5.13 pngrutil.c
extern "C" void png_read_filter_row_up(png_row_infop row_info, png_bytep row, png_const_bytep prev_row)
{
    png_size_t i;
    png_size_t istop = row_info->rowbytes;
    png_bytep rp = row;
    png_const_bytep pp = prev_row;

    for (i = 0; i < istop; i++) {
        *rp = (png_byte)(((int)(*rp) + (int)(*pp++)) & 0xff);
        rp++;
    }
}
}   // namespace f4m_14247a8f0

// @f4 0x14247aba0
namespace f4m_14247aba0 {
extern uint8_t DAT_14247a8a0;
extern uint8_t DAT_14247a8f0;
extern uint8_t DAT_14247a930;
void FUN_14247aa60();
void FUN_14247a9a0();

struct Handler_14247aba0 {
    uint8_t unk000[0x272];
    uint8_t mode;
    uint8_t unk273[0x4c0 - 0x273];
    void* handler1;
    void* handler2;
    void* handler3;
    void* handler4;
};

void FUN_14247aba0(Handler_14247aba0* self, void* arg2, void* arg3, void* arg4, int index)
{
    if (self->handler1 == 0)
    {
        uint32_t aligned = (self->mode + 7) & 0xfffffff8;
        self->handler1 = &DAT_14247a8a0;
        self->handler2 = &DAT_14247a8f0;
        self->handler3 = &DAT_14247a930;
        self->handler4 = (aligned == 8) ? (void*)&FUN_14247a9a0 : (void*)&FUN_14247aa60;
    }

    int slot = index;
    uint32_t check = (uint32_t)(slot - 1);
    if (check <= 3)
    {
        void** handlers = &self->handler1;
        typedef void (*HandlerFn_14247aba0)(void*, void*, void*);
        ((HandlerFn_14247aba0)handlers[slot - 1])(arg2, arg3, arg4);
    }
}
}   // namespace f4m_14247aba0
