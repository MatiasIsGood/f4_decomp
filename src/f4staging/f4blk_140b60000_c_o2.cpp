// src/f4staging/f4blk_140b60000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x140b6cfa0
namespace f4m_140b6cfa0 {
const char* FUN_141b41fe0(void* name);

extern void** DAT_145a67b98;
extern uint32_t DAT_145a67ba8;
struct Range {
    void** last;
    void** first;
    Range(void** data, uint32_t size) : last(0), first(size == 0 ? 0 : data)
    {
        if (size)
            last = data + size;
    }
};

bool FUN_140b6cfa0(const char* name)
{
    Range r(DAT_145a67b98, DAT_145a67ba8);
    void** it = r.first;
    bool found = false;
    for (; it != r.last; ++it) {
        found = strcmp(FUN_141b41fe0(it), name) == 0;
        if (found)
            break;
    }
    return found;
}
}   // namespace f4m_140b6cfa0
