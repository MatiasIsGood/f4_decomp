// src/f4staging/f4blk_1421d0000_a_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421da180
namespace f4m_1421da180 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix2x4
{
public:
    Matrix2x4() {}

    Matrix2x4(T sx, T shx, T tx, T shy, T sy, T ty) { SetMatrix(sx, shx, tx, shy, sy, ty); }

    void SetMatrix(T sx, T shx, T tx, T shy, T sy, T ty)
    {
        M[0][0] = sx;
        M[0][1] = shx;
        M[0][2] = 0;
        M[0][3] = tx;
        M[1][0] = shy;
        M[1][1] = sy;
        M[1][2] = 0;
        M[1][3] = ty;
    }

    Matrix2x4& Invert();

    Matrix2x4& Append(const Matrix2x4& m);

    // Sets the matrix that maps the parallelogram src onto the parallelogram dst; each is three corners (x, y pairs),
    // with the first as the origin.
    // src: PC_PDB_2019 0x1421da180
    Matrix2x4& SetParlToParl(const T* src, const T* dst)
    {
        SetMatrix(src[2] - src[0], src[4] - src[0], src[0], src[3] - src[1], src[5] - src[1], src[1]);
        Matrix2x4 m(dst[2] - dst[0], dst[4] - dst[0], dst[0], dst[3] - dst[1], dst[5] - dst[1], dst[1]);
        Invert();
        Append(m);
        return *this;
    }

    T M[2][4];
};

template Matrix2x4<float>& Matrix2x4<float>::SetParlToParl(const float* src, const float* dst);

}
}
}   // namespace f4m_1421da180
