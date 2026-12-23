// src/f4staging/f4blk_140800000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1408067e0
namespace f4m_1408067e0 {
extern "C" float DAT_145a58104;
extern "C" float DAT_145a58568;

inline float ISqrt_approx_in_neighborhood(float s)
{
    const float NEIGHBORHOOD = 0.959066f;
    return DAT_145a58568 + (s - NEIGHBORHOOD) * DAT_145a58104;
}

class NiQuaternion {
public:
    void FastNormalize();
    float m_fW, m_fX, m_fY, m_fZ;
};

// src: PC_PDB_2019 0x1408067e0
void NiQuaternion::FastNormalize()
{
    float s = m_fX * m_fX + m_fY * m_fY + m_fZ * m_fZ + m_fW * m_fW;
    float k = ISqrt_approx_in_neighborhood(s);
    if (s <= 0.91521198f) {
        k *= ISqrt_approx_in_neighborhood(k * k * s);
        if (s <= 0.65211970f) {
            k *= ISqrt_approx_in_neighborhood(k * k * s);
        }
    }
    m_fX *= k;
    m_fY *= k;
    m_fZ *= k;
    m_fW *= k;
}
}   // namespace f4m_1408067e0
