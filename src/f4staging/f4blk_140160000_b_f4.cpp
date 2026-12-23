// src/f4staging/f4blk_140160000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x14016b0a0
namespace f4m_14016b0a0 {
// The engine's pooled string.  src: RTTI
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();

    const char* data;
};

const char* FUN_141b41fe0(void* object);
void FUN_141b41fc0(BSFixedString* out, const BSFixedString& name);

// Gives the name without its "_End" suffix, when it has one.  src: reasoned
bool FUN_14016b0a0(void* object, BSFixedString* out)
{
    const char* name = FUN_141b41fe0(object);
    size_t length = strlen(name);
    if (length > 4 && _stricmp(name + length - 4, "_End") == 0) {
        char buffer[260];
        size_t count = length - 4;
        strncpy_s(buffer, count + 1, name, count);
        FUN_141b41fc0(out, BSFixedString(buffer));
        return true;
    }
    return false;
}
}   // namespace f4m_14016b0a0
