// src/f4staging/f4blk_142140000_9_f1.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142149550
namespace f4m_142149550 {
namespace Scaleform { namespace Render {
template<class T> class Matrix2x4Data { public: T M[2][4]; };
template<class T> class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4(const Matrix2x4& other)
    {
        M[0][0] = other.M[0][0]; M[0][1] = other.M[0][1];
        M[0][2] = other.M[0][2]; M[0][3] = other.M[0][3];
        M[1][0] = other.M[1][0]; M[1][1] = other.M[1][1];
        M[1][2] = other.M[1][2]; M[1][3] = other.M[1][3];
    }

    Matrix2x4& Prepend(const Matrix2x4& m)
    {
        const Matrix2x4 old(*this);
        M[0][0] = old.M[0][0] * m.M[0][0] + old.M[0][1] * m.M[1][0];
        M[1][0] = old.M[1][0] * m.M[0][0] + old.M[1][1] * m.M[1][0];
        M[0][1] = old.M[0][0] * m.M[0][1] + old.M[0][1] * m.M[1][1];
        M[1][1] = old.M[1][0] * m.M[0][1] + old.M[1][1] * m.M[1][1];
        M[0][2] = M[1][2] = 0;
        M[0][3] += old.M[0][0] * m.M[0][3] + old.M[0][1] * m.M[1][3];
        M[1][3] += old.M[1][0] * m.M[0][3] + old.M[1][1] * m.M[1][3];
        return *this;
    }
};

// src: PC_PDB_2019 0x142149550
const Matrix2x4<float> operator*(const Matrix2x4<float>& m1, const Matrix2x4<float>& m2)
{
    return Matrix2x4<float>(m1).Prepend(m2);
}
}}
}   // namespace f4m_142149550
