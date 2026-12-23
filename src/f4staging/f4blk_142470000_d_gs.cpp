// src/f4staging/f4blk_142470000_d_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14247d690
namespace f4m_14247d690 {
// src: reasoned (libpng pngrutil.c png_handle_tIME, unnamed in the pack)
struct png_info_def {
    unsigned int pad0;
    unsigned int pad1;
    unsigned int valid;
};
struct png_struct_def {
    char pad0[0x154];
    unsigned int mode;
};
struct png_time_def {
    unsigned short year;
    unsigned char month;
    unsigned char day;
    unsigned char hour;
    unsigned char minute;
    unsigned char second;
};
extern "C" {
void FUN_14245fc40(png_struct_def* png_ptr, const char* message);
void FUN_14245f8e0(png_struct_def* png_ptr, const char* message);
void FUN_1424655e0(png_struct_def* png_ptr, unsigned char* buf, unsigned int length);
int FUN_142458ba0(png_struct_def* png_ptr, const unsigned char* buf, unsigned int length);
int FUN_14247b070(png_struct_def* png_ptr, unsigned int skip);
void FUN_142467df0(png_struct_def* png_ptr, png_info_def* info_ptr, png_time_def* mod_time);

// src: PC_PDB_2019 0x14247d690
void png_handle_tIME(png_struct_def* png_ptr, png_info_def* info_ptr, unsigned int length)
{
    unsigned char buf[7];
    png_time_def mod_time;
    if ((png_ptr->mode & 1) == 0) {
        FUN_14245fc40(png_ptr, "Out of place tIME chunk");
        __assume(0);
    }
    if (info_ptr != 0 && (info_ptr->valid & 0x200)) {
        FUN_14245f8e0(png_ptr, "Duplicate tIME chunk");
        FUN_14247b070(png_ptr, length);
        return;
    }
    if (png_ptr->mode & 4)
        png_ptr->mode |= 8;
    if (length != 7) {
        FUN_14245f8e0(png_ptr, "Incorrect tIME chunk length");
        FUN_14247b070(png_ptr, length);
        return;
    }
    FUN_1424655e0(png_ptr, buf, 7);
    FUN_142458ba0(png_ptr, buf, 7);
    if (FUN_14247b070(png_ptr, 0))
        return;
    mod_time.second = buf[6];
    mod_time.minute = buf[5];
    mod_time.hour = buf[4];
    mod_time.day = buf[3];
    mod_time.month = buf[2];
    mod_time.year = (unsigned short)((buf[0] << 8) + buf[1]);
    FUN_142467df0(png_ptr, info_ptr, &mod_time);
}
}
}   // namespace f4m_14247d690
