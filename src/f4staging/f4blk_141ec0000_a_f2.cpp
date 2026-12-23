// src/f4staging/f4blk_141ec0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141eca080
namespace f4m_141eca080 {
class hkaSplineCompressedAnimation {
    static void Linspace(int m, hkArray<float>& ub, float a, float b);
};
// src: PC_PDB_2019 0x141eca080
void hkaSplineCompressedAnimation::Linspace(int m, hkArray<float>& ub, float a, float b) {
ub[0] = a;
    ub[m] = b;
    for (int i = 1; i < m; ++i) ub[i] = a + float(i) * (1.0f / float(m)) * (b - a);
}


}   // namespace f4m_141eca080
