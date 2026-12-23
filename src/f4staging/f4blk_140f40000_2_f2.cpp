// src/f4staging/f4blk_140f40000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140f42340
namespace f4m_140f42340 {
// Source record inspected by the predicate; the two floats sit at +0x38/+0x3c.
// src: reasoned (field offsets from the function's loads)
struct Record {
    uint8_t unk00[0x38]; // +0x00
    float   value38;     // +0x38, compared against zero
    float   value3c;     // +0x3c, compared against zero
};

// Destination object: a single boolean result byte at +0x20.
// src: reasoned (field offset from the function's store)
struct Result {
    uint8_t unk00[0x20]; // +0x00
    bool    flag;        // +0x20
};

void FUN_140f42340(Result* out, Record* record)
{
    int valid = (record->value38 == 0.0f) && (record->value3c >= 0.0f);
    out->flag = static_cast<char>(valid) == 0;
}
}   // namespace f4m_140f42340
