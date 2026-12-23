// src/f4staging/f4blk_142470000_c_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14247ce20
namespace f4m_14247ce20 {
// src: reasoned (libpng pngrutil.c png_handle_pHYs, unnamed in the pack)
struct png_info_def {
    char pad0[8];
    unsigned int valid;
};
struct png_struct_def {
    char pad0[0x154];
    unsigned int mode;
};
static unsigned int png_get_uint_32(const unsigned char* buf)
{
    return ((unsigned int)buf[0] << 24) + ((unsigned int)buf[1] << 16) + ((unsigned int)buf[2] << 8) + (unsigned int)buf[3];
}
extern "C" {
void FUN_14245fc40(png_struct_def* png_ptr, const char* message);
void FUN_14245f8e0(png_struct_def* png_ptr, const char* message);
int FUN_14247b070(png_struct_def* png_ptr, unsigned int skip);
void FUN_1424655e0(png_struct_def* png_ptr, unsigned char* data, unsigned int length);
void FUN_142458ba0(png_struct_def* png_ptr, const unsigned char* data, unsigned int length);
void FUN_142467830(png_struct_def* png_ptr, png_info_def* info_ptr, unsigned int res_x, unsigned int res_y, int unit_type);

void FUN_14247ce20(png_struct_def* png_ptr, png_info_def* info_ptr, unsigned int length)
{
    unsigned char buf[9];
    if ((png_ptr->mode & 1) == 0) { FUN_14245fc40(png_ptr, "Missing IHDR before pHYs"); __assume(0); }
    else if (png_ptr->mode & 4) {
        FUN_14245f8e0(png_ptr, "Invalid pHYs after IDAT");
        FUN_14247b070(png_ptr, length);
        return;
    }
    else if (info_ptr != 0 && (info_ptr->valid & 0x80)) {
        FUN_14245f8e0(png_ptr, "Duplicate pHYs chunk");
        FUN_14247b070(png_ptr, length);
        return;
    }
    if (length != 9) {
        FUN_14245f8e0(png_ptr, "Incorrect pHYs chunk length");
        FUN_14247b070(png_ptr, length);
        return;
    }
    FUN_1424655e0(png_ptr, buf, 9);
    FUN_142458ba0(png_ptr, buf, 9);
    if (FUN_14247b070(png_ptr, 0))
        return;
    unsigned int res_x = png_get_uint_32(buf);
    unsigned int res_y = png_get_uint_32(buf + 4);
    int unit_type = buf[8];
    FUN_142467830(png_ptr, info_ptr, res_x, res_y, unit_type);
}
}
}   // namespace f4m_14247ce20
