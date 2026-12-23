// src/f4staging/f4blk_1420d0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1420d4de0
namespace f4m_1420d4de0 {
void FUN_1421e84a0(void*);
void FUN_1421ea810(void*);

void FUN_1420d4de0(void* apArg1)
{
    FUN_1421ea810(apArg1);
    FUN_1421e84a0(apArg1);
}
}   // namespace f4m_1420d4de0

// @f4 0x1420d4e50
namespace f4m_1420d4e50 {
namespace Scaleform { namespace Render
{
    template<typename T>
    class Matrix3x4
    {
    public:
        T GetXScale() const
        {
            return sqrtf(M[0][0] * M[0][0] + M[1][0] * M[1][0] + M[2][0] * M[2][0]);
        }

        // Rescales the x column to length s.
        // src: PC_PDB_2019 0x1420d4e50
        void SetXScale(T s)
        {
            s /= GetXScale();
            M[0][0] *= s;
            M[1][0] *= s;
            M[2][0] *= s;
        }

        T M[3][4];
    };

    template void Matrix3x4<float>::SetXScale(float s);
} }
}   // namespace f4m_1420d4e50

// @f4 0x1420d4ef0
namespace f4m_1420d4ef0 {
namespace Scaleform { namespace Render
{
    template<typename T>
    class Matrix3x4
    {
    public:
        T GetYScale() const
        {
            return sqrtf(M[0][1] * M[0][1] + M[1][1] * M[1][1] + M[2][1] * M[2][1]);
        }

        // Rescales the y column to length s.
        // src: PC_PDB_2019 0x1420d4ef0
        void SetYScale(T s)
        {
            s /= GetYScale();
            M[0][1] *= s;
            M[1][1] *= s;
            M[2][1] *= s;
        }

        T M[3][4];
    };

    template void Matrix3x4<float>::SetYScale(float s);
} }
}   // namespace f4m_1420d4ef0

// @f4 0x1420d4f90
namespace f4m_1420d4f90 {
namespace Scaleform
{
namespace Render
{

template <typename T>
class Matrix3x4Data
{
public:
    static const unsigned Rows = 3;
    T M[Rows][4];
};

template <typename T>
class Matrix3x4 : public Matrix3x4Data<T>
{
public:
    using Matrix3x4Data<T>::M;

    T GetZScale() const
    {
        return sqrtf(M[0][2] * M[0][2] + M[1][2] * M[1][2] + M[2][2] * M[2][2]);
    }

    void SetZScale(T s);
};

// src: PC_PDB_2019 0x1420d4f90
template <typename T>
void Matrix3x4<T>::SetZScale(T s)
{
    s /= GetZScale();
    M[0][2] *= s;
    M[1][2] *= s;
    M[2][2] *= s;
}

template class Matrix3x4<float>;

}
}
}   // namespace f4m_1420d4f90
