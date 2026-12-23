// src/f4staging/f4blk_1417a0000_7_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417a7e40
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417a7e40 {
// hkMatrix3UtilImpl<float>::_computeCrossProduct  // src: PC_PDB_2019 0x1417a7e40
// Written after the Havok 2014.1.0 SDK headers (Common/Base/Math/Matrix/hkMatrix3Util.h and hkMatrix3Util.inl).
// Sets each column of matrixOut to the cross product of the same column of matrixIn with v.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Common/Base/Math/Matrix/hkMatrix3Util.h (the one member this file defines); a private
// stand-in until include/ has the class
template <typename FT>
class hkMatrix3UtilImpl
{
public:
    static __forceinline void _computeCrossProduct(const typename hkRealTypes<FT>::Matrix3& matrixIn, typename hkRealTypes<FT>::VectorParameter v,
                                                   typename hkRealTypes<FT>::Matrix3& matrixOut);
};

// src: Havok 2014.1.0 SDK, Common/Base/Math/Matrix/hkMatrix3Util.inl
template <typename FT>
__forceinline void hkMatrix3UtilImpl<FT>::_computeCrossProduct(const typename hkRealTypes<FT>::Matrix3& matrixIn, typename hkRealTypes<FT>::VectorParameter v,
                                                               typename hkRealTypes<FT>::Matrix3& matrixOut)
{
    const typename hkRealTypes<FT>::Scalar x = v.template getComponent<0>();
    const typename hkRealTypes<FT>::Scalar y = v.template getComponent<1>();
    const typename hkRealTypes<FT>::Scalar z = v.template getComponent<2>();

    // the three columns of the source matrix
    const typename hkRealTypes<FT>::Vector sc0 = matrixIn.template getColumn<0>();
    const typename hkRealTypes<FT>::Vector sc1 = matrixIn.template getColumn<1>();
    const typename hkRealTypes<FT>::Vector sc2 = matrixIn.template getColumn<2>();

    // each destination column is a difference of two scaled source columns
    typename hkRealTypes<FT>::Vector dc0;
    dc0.setMul(sc1, z);
    dc0.subMul(sc2, y);
    typename hkRealTypes<FT>::Vector dc1;
    dc1.setMul(sc2, x);
    dc1.subMul(sc0, z);
    typename hkRealTypes<FT>::Vector dc2;
    dc2.setMul(sc0, y);
    dc2.subMul(sc1, x);
    matrixOut.setCols(dc0, dc1, dc2);
}

template class hkMatrix3UtilImpl<float>;
}   // namespace f4m_1417a7e40
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a7ff0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417a7ff0 {
// hkSymmetricMatrixUtilImpl<float>::_computeInverseBasisTransform  // src: PC_PDB_2019 0x1417a7ff0
// Written after the Havok 2014.1.0 SDK headers (Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.h and
// hkSymmetricMatrix3Util.inl).
// Sets mtxOut to Transpose(R) * Diag(vD) * R, the symmetric matrix of R's basis scaled by the diagonal vD.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.h (the one member this file
// defines); a private stand-in until include/ has the class
template <typename FT>
class hkSymmetricMatrixUtilImpl
{
public:
    static __forceinline void _computeInverseBasisTransform(const typename hkRealTypes<FT>::Matrix3& R, typename hkRealTypes<FT>::VectorParameter vD,
                                                            typename hkRealTypes<FT>::SymmetricMatrix3& mtxOut);
};

// src: Havok 2014.1.0 SDK, Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.inl
template <typename FT>
__forceinline void hkSymmetricMatrixUtilImpl<FT>::_computeInverseBasisTransform(const typename hkRealTypes<FT>::Matrix3& R, typename hkRealTypes<FT>::VectorParameter vD,
                                                                                typename hkRealTypes<FT>::SymmetricMatrix3& mtxOut)
{
    // the columns of R
    const typename hkRealTypes<FT>::Vector c0 = R.template getColumn<0>();
    const typename hkRealTypes<FT>::Vector c1 = R.template getColumn<1>();
    const typename hkRealTypes<FT>::Vector c2 = R.template getColumn<2>();

    typename hkRealTypes<FT>::Vector dc0; dc0.setMul(c0, vD);
    typename hkRealTypes<FT>::Vector dc1; dc1.setMul(c1, vD);
    typename hkRealTypes<FT>::Vector dc2; dc2.setMul(c2, vD);

    hkVector4UtilImpl<FT>::dot3_3vs3(dc0, c0, dc1, c1, dc2, c2, mtxOut.m_diag);
    hkVector4UtilImpl<FT>::dot3_3vs3(dc0, c1, dc1, c2, dc2, c0, mtxOut.m_offDiag);
}

template class hkSymmetricMatrixUtilImpl<float>;
}   // namespace f4m_1417a7ff0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
