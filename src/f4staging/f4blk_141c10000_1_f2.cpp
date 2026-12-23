// src/f4staging/f4blk_141c10000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c11720
namespace f4m_141c11720 {
extern "C" float DAT_142c4b1f4;

// The source values.  src: reasoned name
struct SourceValues
{
    float m_fField00;
    float m_fField04;
    float m_fField08;
    float m_fField0c;
    float m_fField10;
    float m_fField14;
    float m_fField18;
    float m_fField1c;
};

// The destination values.  src: reasoned name
struct DestValues
{
    uint8_t m_auGap00[0x48];
    float m_fField48;  // 0x48
    float m_fField4c;  // 0x4c
    float m_fField50;  // 0x50
    float m_fField54;  // 0x54
    float m_fField58;  // 0x58
    float m_fField5c;  // 0x5c
    float m_fField60;  // 0x60
    float m_fField64;  // 0x64
    uint8_t m_auGap68[8];
    volatile uint8_t m_uField70; // 0x70
};

// src: reasoned name — copies the set values, skipping the unset sentinel.
void FUN_141c11720(DestValues* self, SourceValues* source)
{
    float value0 = source->m_fField00;
    float sentinel = DAT_142c4b1f4;
    if (value0 != sentinel)
    {
        self->m_fField48 = value0;
        self->m_fField4c = source->m_fField04;
        self->m_fField50 = source->m_fField08;
    }

    if (source->m_fField10 != sentinel)
    {
        self->m_fField54 = source->m_fField0c;
        self->m_fField58 = source->m_fField10;
        self->m_fField5c = source->m_fField14;
        self->m_fField60 = source->m_fField18;
    }

    if (source->m_fField1c != sentinel)
        self->m_fField64 = source->m_fField1c;

    self->m_uField70 = 1;
}
}   // namespace f4m_141c11720
