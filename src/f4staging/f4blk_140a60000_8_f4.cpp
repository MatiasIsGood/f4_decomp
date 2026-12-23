// src/f4staging/f4blk_140a60000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140a68450
namespace f4m_140a68450 {
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct ParamList {
    void FUN_141b427e0();
};

struct ScriptParam {
    __forceinline ~ScriptParam() {
        if (bound) {
            bound = false;
        }
        params.FUN_141b427e0();
    }

    BSFixedString name;
    ParamList params;
    uint8_t unk09[0x2f];
    bool bound;
    uint8_t unk39[0x37];
};

void FUN_140b37bc0(ScriptParam* dest, const ScriptParam& source);

struct ParamArray {
    void FUN_140a68450(uint32_t start, uint32_t count, ScriptParam& value);

    ScriptParam* data;
};

// Copies value into count slots from start, then destroys the by-value argument.
void ParamArray::FUN_140a68450(uint32_t start, uint32_t count, ScriptParam& value) {
    ScriptParam* item = &data[start];
    if (count) {
        uint64_t remaining = count;
        do {
            if (item) {
                FUN_140b37bc0(item, value);
            }
            ++item;
        } while (--remaining);
    }
    value.~ScriptParam();
}
}   // namespace f4m_140a68450
