// src/f4staging/f4blk_140830000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1408307d0
namespace f4m_1408307d0 {
// src: reasoned name. A setting holder with its value at +8.
struct DecibelSetting {
    char unk00[8];
    float value;  // 08
};

float FUN_141aedfd0(float decibels);  // converts the clamped value
extern float DAT_14374c5f0;  // the converted value

// src: reasoned name. Clamps the setting's value to [-100, 0] and stores its conversion.
void FUN_1408307d0(DecibelSetting* setting)
{
    float value = setting->value;
    DAT_14374c5f0 = FUN_141aedfd0(value > 0.0f ? 0.0f : (value < -100.0f ? -100.0f : value));
}
}   // namespace f4m_1408307d0

// @f4 0x140830810
namespace f4m_140830810 {
// src: reasoned name. A setting holder with its value at +8.
struct DecibelSetting {
    char unk00[8];
    float value;  // 08
};

float FUN_141aedfd0(float decibels);  // converts the clamped value
extern float DAT_14374c5f4;  // the converted value

// src: reasoned name. Clamps the setting's value to [-100, 0] and stores its conversion.
void FUN_140830810(DecibelSetting* setting)
{
    float value = setting->value;
    DAT_14374c5f4 = FUN_141aedfd0(value > 0.0f ? 0.0f : (value < -100.0f ? -100.0f : value));
}
}   // namespace f4m_140830810
