// src/f4staging/f4blk_141c40000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c46c00
namespace f4m_141c46c00 {
struct TextKey_141c46c00
{
    float    time; // 0x00
    uint64_t text; // 0x08, a BSFixedString
};

// src: RTTI
class NiTextKeyExtraData
{
public:
    bool FUN_141b94a90(NiTextKeyExtraData* other); // base class IsEqual
    bool FUN_141c46c00(NiTextKeyExtraData* other);

    uint8_t            unk00[0x18];
    uint32_t           keyCount; // 0x18
    TextKey_141c46c00* keys;     // 0x20
};

// IsEqual: the same number of keys, with the same times and texts.
bool NiTextKeyExtraData::FUN_141c46c00(NiTextKeyExtraData* other)
{
    if (!other)
    {
        return false;
    }
    if (!FUN_141b94a90(other))
    {
        return false;
    }
    if (keyCount != other->keyCount)
    {
        return false;
    }
    for (uint32_t i = 0; i < keyCount; ++i)
    {
        if (keys[i].time != other->keys[i].time || keys[i].text != other->keys[i].text)
        {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_141c46c00
