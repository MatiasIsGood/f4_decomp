// src/f4staging/f4blk_140100000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14010d960
namespace f4m_14010d960 {
extern const float DAT_142c4b190;
extern const float DAT_142c48d60;

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    float UnitizeGetLength();
};

// src: PC_PDB_2019 0x14010d960
float NiPoint3::UnitizeGetLength()
{
    float length = sqrtf(x * x + y * y + z * z);
    if (length > DAT_142c4b190)
    {
        float scale = DAT_142c48d60 / length;
        x *= scale;
        y *= scale;
        z *= scale;
        return length;
    }
    x = 0.0f;
    y = 0.0f;
    z = 0.0f;
    return 0.0f;
}
}   // namespace f4m_14010d960
