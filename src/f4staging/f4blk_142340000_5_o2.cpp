// src/f4staging/f4blk_142340000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142345c00
namespace f4m_142345c00 {
// PCRE 8.21 (pcre_internal.h): a capturing group that is still open while compiling (only used through a pointer here)
struct open_capitem;

// PCRE 8.21 (pcre_internal.h): the state shared by the compile functions
struct compile_data {
    const unsigned char* lcc;              // lower casing table
    const unsigned char* fcc;              // case flipping table
    const unsigned char* cbits;            // character type table
    const unsigned char* ctypes;           // table of type maps
    const unsigned char* start_workspace;
    const unsigned char* start_code;
    const unsigned char* start_pattern;
    const unsigned char* end_pattern;
    open_capitem* open_caps;
    unsigned char* hwm;                    // high watermark of the workspace
    unsigned char* name_table;
    int names_found;
    int name_entry_size;
    int workspace_size;
    int bracount;
    int final_bracount;
    int top_backref;
    unsigned int backref_map;
    int assert_depth;
    int external_options;
    int external_flags;
    int req_varyopt;
    int had_accept;
    int check_lookbehind;
    int nltype;
    int nllen;
    unsigned char nl[4];
};

// src: PCRE 8.21 (pcre_compile.c); static there
// writes an automatic callout (OP_CALLOUT, number 255) with the pattern offset and a length still to be filled in
unsigned char* auto_callout(unsigned char* code, const unsigned char* ptr, compile_data* cd)
{
    *code++ = 112;  // OP_CALLOUT
    *code++ = 255;
    // PUT(code, 0, pattern offset): a 2-byte big-endian link (LINK_SIZE 2); the macro evaluates its value twice
    code[0] = (unsigned char)((int)(ptr - cd->start_pattern) >> 8);
    code[1] = (unsigned char)((int)(ptr - cd->start_pattern) & 255);
    // PUT(code, LINK_SIZE, 0): default length
    code[2] = 0 >> 8;
    code[3] = 0 & 255;
    return code + 2 * 2;
}
}   // namespace f4m_142345c00

// @f4 0x142345c30
namespace f4m_142345c30 {
// PCRE 8.21 (pcre_internal.h): a capturing group that is still open while compiling (only used through a pointer here)
struct open_capitem;

// PCRE 8.21 (pcre_internal.h): the state shared by the compile functions
struct compile_data {
    const unsigned char* lcc;              // lower casing table
    const unsigned char* fcc;              // case flipping table
    const unsigned char* cbits;            // character type table
    const unsigned char* ctypes;           // table of type maps
    const unsigned char* start_workspace;
    const unsigned char* start_code;
    const unsigned char* start_pattern;
    const unsigned char* end_pattern;
    open_capitem* open_caps;
    unsigned char* hwm;                    // high watermark of the workspace
    unsigned char* name_table;
    int names_found;
    int name_entry_size;
    int workspace_size;
    int bracount;
    int final_bracount;
    int top_backref;
    unsigned int backref_map;
    int assert_depth;
    int external_options;
    int external_flags;
    int req_varyopt;
    int had_accept;
    int check_lookbehind;
    int nltype;
    int nllen;
    unsigned char nl[4];
};

// src: PCRE 8.21 (pcre_compile.c); static there
// fills in the length of the pattern item that follows a callout, now that its end is known
void complete_callout(unsigned char* previous_callout, const unsigned char* ptr, compile_data* cd)
{
    // GET(previous_callout, 2): the 2-byte big-endian pattern offset stored by the callout
    int length = (int)(ptr - cd->start_pattern - ((previous_callout[2] << 8) | previous_callout[2 + 1]));
    // PUT(previous_callout, 2 + LINK_SIZE, length)
    previous_callout[2 + 2] = (unsigned char)(length >> 8);
    previous_callout[2 + 2 + 1] = (unsigned char)(length & 255);
}
}   // namespace f4m_142345c30
