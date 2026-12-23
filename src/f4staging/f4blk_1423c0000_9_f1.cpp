// src/f4staging/f4blk_1423c0000_9_f1.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423c9830
namespace f4m_1423c9830 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Matrix2x4.h line 838 (Matrix2x4<T>::Append_NonOpt)
// src: PC_PDB_2019 0x1423c9830
namespace Scaleform {
namespace Render {

template<typename T> class Matrix2x4
{
public:
    Matrix2x4() {}
    Matrix2x4(const Matrix2x4& src)
    {
        M[0][0] = src.M[0][0]; M[0][1] = src.M[0][1]; M[0][2] = src.M[0][2]; M[0][3] = src.M[0][3];
        M[1][0] = src.M[1][0]; M[1][1] = src.M[1][1]; M[1][2] = src.M[1][2]; M[1][3] = src.M[1][3];
    }
    Matrix2x4& operator=(const Matrix2x4& src)
    {
        M[0][0] = src.M[0][0]; M[0][1] = src.M[0][1]; M[0][2] = src.M[0][2]; M[0][3] = src.M[0][3];
        M[1][0] = src.M[1][0]; M[1][1] = src.M[1][1]; M[1][2] = src.M[1][2]; M[1][3] = src.M[1][3];
        return *this;
    }
    Matrix2x4& Append_NonOpt(const Matrix2x4<T>& m);

    T M[2][4];
};

template<typename T>
Matrix2x4<T>& Matrix2x4<T>::Append_NonOpt(const Matrix2x4<T>& m)
{
    Matrix2x4 t = *this;
    M[0][0] = m.M[0][0] * t.M[0][0] + m.M[0][1] * t.M[1][0];
    M[1][0] = m.M[1][0] * t.M[0][0] + m.M[1][1] * t.M[1][0];
    M[0][1] = m.M[0][0] * t.M[0][1] + m.M[0][1] * t.M[1][1];
    M[1][1] = m.M[1][0] * t.M[0][1] + m.M[1][1] * t.M[1][1];
    M[0][2] = 0;
    M[1][2] = 0;
    M[0][3] = m.M[0][0] * t.M[0][3] + m.M[0][1] * t.M[1][3] + m.M[0][3];
    M[1][3] = m.M[1][0] * t.M[0][3] + m.M[1][1] * t.M[1][3] + m.M[1][3];
    return *this;
}

template Matrix2x4<double>& Matrix2x4<double>::Append_NonOpt(const Matrix2x4<double>& m);

} // Render
} // Scaleform
}   // namespace f4m_1423c9830
