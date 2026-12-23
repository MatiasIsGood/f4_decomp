// src/f4staging/f4blk_141d50000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141d5b280
#pragma push_macro("NDEBUG")
namespace f4m_141d5b280 {
#define NDEBUG
namespace DirectX {
struct BC4_SNORM
{
    float DecodeFromIndex(size_t uIndex) const;

    union
    {
        struct
        {
            int8_t red_0;
            int8_t red_1;
            uint8_t indices[6];
        };
        uint64_t data;
    };
};
// src: PC_PDB_2019 0x141d5b280
float BC4_SNORM::DecodeFromIndex(size_t uIndex) const
{
    int8_t sred_0 = (red_0 == -128)? -127 : red_0;
    int8_t sred_1 = (red_1 == -128)? -127 : red_1;

    if (uIndex == 0)
        return sred_0 / 127.0f;
    if (uIndex == 1)
        return sred_1 / 127.0f;
    float fred_0 = sred_0 / 127.0f;
    float fred_1 = sred_1 / 127.0f;
    if (red_0 > red_1)
    {
        uIndex -= 1;
        return (fred_0 * (7-uIndex) + fred_1 * uIndex) / 7.0f;
    }
    else
    {
        if (uIndex == 6)
            return -1.0f;
        if (uIndex == 7)
            return 1.0f;
        uIndex -= 1;
        return (fred_0 * (5-uIndex) + fred_1 * uIndex) / 5.0f;
    }
}
}
}   // namespace f4m_141d5b280
#pragma pop_macro("NDEBUG")
