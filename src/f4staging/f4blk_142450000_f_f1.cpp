// src/f4staging/f4blk_142450000_f_f1.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x14245fd50
#pragma push_macro("PNG_MAX_ERROR_TEXT")
#pragma push_macro("fixed_message")
#pragma push_macro("fixed_message_ln")
namespace f4m_14245fd50 {
// src: libpng 1.6 (png.c, png_fixed_error; the "fixed point overflow in " message is in the executable):
// reports a fixed-point overflow in the named computation and does not return.

#define PNG_MAX_ERROR_TEXT 64
#define fixed_message "fixed point overflow in "
#define fixed_message_ln ((sizeof fixed_message) - 1)

struct png_struct_def;
typedef const png_struct_def* png_const_structrp;
typedef const char* png_const_charp;

// png_error
__declspec(noreturn) void FUN_14245fc40(png_const_structrp png_ptr, png_const_charp error_message);

__declspec(noreturn) void png_fixed_error(png_const_structrp png_ptr, png_const_charp name)
{
    int iin;
    char msg[fixed_message_ln + PNG_MAX_ERROR_TEXT];
    memcpy(msg, fixed_message, fixed_message_ln);
    iin = 0;
    if (name != NULL)
    {
        while (iin < (PNG_MAX_ERROR_TEXT - 1) && name[iin] != 0)
        {
            msg[fixed_message_ln + iin] = name[iin];
            ++iin;
        }
    }
    *(msg + fixed_message_ln + iin) = 0;
    FUN_14245fc40(png_ptr, msg);
}
}   // namespace f4m_14245fd50
#pragma pop_macro("PNG_MAX_ERROR_TEXT")
#pragma pop_macro("fixed_message")
#pragma pop_macro("fixed_message_ln")
