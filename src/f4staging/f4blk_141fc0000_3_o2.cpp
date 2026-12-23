// src/f4staging/f4blk_141fc0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141fc3090
namespace f4m_141fc3090 {
struct KnotArray {
    const float* data;
};

// hkaNURBS::BasisFuns  // src: PC_PDB_2019 0x141fc3090
void FUN_141fc3090(int span, float parameter, int degree,
                   const KnotArray& knots, float* basis)
{
    float right[4];
    float left[4];

    basis[0] = 1.0f;
    for (int order = 1; order <= degree; ++order) {
        left[order] = parameter - knots.data[span - order + 1];
        right[order] = knots.data[span + order] - parameter;
        float saved = 0.0f;
        for (int j = 0; j < order; ++j) {
            const float temp = basis[j] / (right[j + 1] + left[order - j]);
            basis[j] = saved + right[j + 1] * temp;
            saved = left[order - j] * temp;
        }
        basis[order] = saved;
    }
}
}   // namespace f4m_141fc3090
