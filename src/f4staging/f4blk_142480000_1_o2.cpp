// src/f4staging/f4blk_142480000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142481d50
namespace f4m_142481d50 {
// src: reasoned (libpng png_compress_IDAT, unnamed in the pack)
struct png_struct_def {
    char pad0[0x160];
    const unsigned char* next_in;
    unsigned int avail_in;
    char pad1[0x178 - 0x16c];
    unsigned int avail_out;
    char pad2[0x180 - 0x17c];
    const char* msg;
    char pad3[0x1b8 - 0x188];
    unsigned char* zbuf;
    unsigned int zbuf_size;
    char pad4[0x218 - 0x1c4];
    void* a;
    void* b;
    char pad5[0x2a8 - 0x228];
    unsigned int flush_dist;
    unsigned int flush_rows;
};
extern "C" {
int deflate(void* strm, int flush);
void FUN_14247fd40(png_struct_def* png_ptr, unsigned char* data, unsigned int len);
void FUN_142481850(png_struct_def* png_ptr);
void FUN_14245dbc0(png_struct_def* png_ptr);
__declspec(noreturn) void FUN_14245fc40(png_struct_def* png_ptr, const char* message);

void FUN_142481d50(png_struct_def* png_ptr, const unsigned char* data, unsigned __int64 length)
{
    png_ptr->next_in = data;
    png_ptr->avail_in = 0;
    do {
        if (png_ptr->avail_in == 0) {
            unsigned int avail = 0xffffffffu;
            if (length > avail) {
                png_ptr->avail_in = avail;
                length -= avail;
            } else {
                png_ptr->avail_in = (unsigned int)length;
                length = 0;
            }
        }
        int ret = deflate(&png_ptr->next_in, 0);
        if (ret != 0) {
            if (png_ptr->msg) FUN_14245fc40(png_ptr, png_ptr->msg);
            else FUN_14245fc40(png_ptr, "zlib error");
        }
        if (png_ptr->avail_out == 0)
            FUN_14247fd40(png_ptr, png_ptr->zbuf, png_ptr->zbuf_size);
    } while (length != 0 || png_ptr->avail_in > 0);
    if (png_ptr->a) {
        void* t = png_ptr->b;
        png_ptr->b = png_ptr->a;
        png_ptr->a = t;
    }
    FUN_142481850(png_ptr);
    unsigned int fd = png_ptr->flush_dist;
    png_ptr->flush_rows++;
    if (fd != 0 && png_ptr->flush_rows >= fd)
        FUN_14245dbc0(png_ptr);
}
}
}   // namespace f4m_142481d50
