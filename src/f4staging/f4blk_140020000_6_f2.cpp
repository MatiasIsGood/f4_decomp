// src/f4staging/f4blk_140020000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1400269b0
namespace f4m_1400269b0 {
extern const float DAT_142c4b190;
extern const float DAT_142c48d60;

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    void Unitize();
};

// src: PC_PDB_2019 0x1400269b0
void NiPoint3::Unitize()
{
    float length = sqrtf(x * x + y * y + z * z);
    if (length > DAT_142c4b190) {
        float inverse = DAT_142c48d60 / length;
        x *= inverse;
        y *= inverse;
        z *= inverse;
    } else {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
}
}   // namespace f4m_1400269b0
