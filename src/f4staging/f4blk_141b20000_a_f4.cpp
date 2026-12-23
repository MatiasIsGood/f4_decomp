// src/f4staging/f4blk_141b20000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141b2a920
namespace f4m_141b2a920 {
// An interned string handle.  src: modding community (BSFixedString)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* data;
};

struct NamedSetting {
    BSFixedString name;
    uint32_t value;
    uint8_t flagA;
    uint8_t flagB;
    uint8_t flagC;
    uint32_t extra;
};

struct NamedSettingArray {
    NamedSetting* data;
};

// Copy-constructs count settings from the template, starting at index.
void FUN_141b2a920(NamedSettingArray* array, uint32_t index, uint32_t count, const NamedSetting& value) {
    NamedSetting* slot = array->data + index;
    for (uint32_t i = 0; i < count; ++i, ++slot) {
        new (slot) NamedSetting(value);
    }
}
}   // namespace f4m_141b2a920
