// src/f4staging/f4blk_1417a0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417a2920
namespace f4m_1417a2920 {
namespace hknpAtomSolverFunctions
{
	// src: PC_PDB_2019 0x1417a2920
	void computeAngularInverseMass(
		const hkVector4f& invIA,
		const hkVector4f& invIB,
		const hkMatrix3f& UA,
		const hkMatrix3f& UB,
		hkMatrix3f& K)
	{
		// Q14: binding the column references in interleaved A/B order fixes
		// MSVC 2012's CSE value-numbering and register coloring to 12 XMM
		// registers (xmm0-xmm11, frame 0x68) instead of spilling into xmm12.
		const hkVector4f& ua0 = UA.getColumn<0>();
		const hkVector4f& ub0 = UB.getColumn<0>();
		const hkVector4f& ua1 = UA.getColumn<1>();
		const hkVector4f& ub1 = UB.getColumn<1>();
		const hkVector4f& ua2 = UA.getColumn<2>();
		const hkVector4f& ub2 = UB.getColumn<2>();

		hkVector4f t00, t01, t02, t11, t12, t22;
		t00.setMul(ua0, ua0);
		t01.setMul(ua0, ua1);
		t02.setMul(ua0, ua2);
		t11.setMul(ua1, ua1);
		t12.setMul(ua1, ua2);
		t22.setMul(ua2, ua2);

		t00.mul(invIA);
		t01.mul(invIA);
		t02.mul(invIA);
		t11.mul(invIA);
		t12.mul(invIA);
		t22.mul(invIA);

		hkVector4f q00, q01, q02, q11, q12, q22;
		q00.setMul(ub0, ub0);
		q01.setMul(ub0, ub1);
		q02.setMul(ub0, ub2);
		q11.setMul(ub1, ub1);
		q12.setMul(ub1, ub2);
		q22.setMul(ub2, ub2);

		t00.addMul(q00, invIB);
		t01.addMul(q01, invIB);
		t02.addMul(q02, invIB);
		t11.addMul(q11, invIB);
		t12.addMul(q12, invIB);
		t22.addMul(q22, invIB);

		// Q14: inline expansion of Havok's HK_TRANSPOSE3f macro (matching the
		// _tmp/_ctmp locals); hkVector4UtilImpl::transpose alters register scheduling.
		{
			const hkQuadFloat32 _tmp = _mm_unpacklo_ps(t00.m_quad, t01.m_quad);
			const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(t00.m_quad, t01.m_quad), t02.m_quad, 0xe4);
			t00.m_quad = _mm_movelh_ps(_tmp, t02.m_quad);
			t01.m_quad = _mm_shuffle_ps(_mm_movehl_ps(t00.m_quad, _tmp), t02.m_quad, 0xd4);
			t02.m_quad = _ctmp;
		}
		{
			const hkQuadFloat32 _tmp = _mm_unpacklo_ps(t11.m_quad, t12.m_quad);
			const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(t11.m_quad, t12.m_quad), t22.m_quad, 0xe4);
			t11.m_quad = _mm_movelh_ps(_tmp, t22.m_quad);
			t12.m_quad = _mm_shuffle_ps(_mm_movehl_ps(t11.m_quad, _tmp), t22.m_quad, 0xd4);
			t22.m_quad = _ctmp;
		}

		hkVector4f dotsA;
		dotsA.setAdd(t00, t01);
		dotsA.add(t02);

		hkVector4f dotsB;
		dotsB.setAdd(t11, t12);
		dotsB.add(t22);

		K.setColumn<0>(dotsA);

		hkVector4f tmpB;
		t00.setBroadcast<1>(dotsA);
		tmpB.setPermutation<hkVectorPermutation::XXYY>(dotsB);
		tmpB.setSelect<hkVector4ComparisonMask::MASK_X>(t00, tmpB);
		K.setColumn<1>(tmpB);

		dotsA.setBroadcast<2>(dotsA);
		dotsB.setSelect<hkVector4ComparisonMask::MASK_X>(dotsA, dotsB);
		K.setColumn<2>(dotsB);
	}
}
}   // namespace f4m_1417a2920

// @f4 0x1417a2e30
namespace f4m_1417a2e30 {
extern void FUN_1417a0f40(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_1417a2e30(uint64_t argument1,int64_t argument2,uint64_t argument3,int64_t argument4, uint64_t argument5,uint64_t argument6,int *argument7,int *argument8)
{
  FUN_1417a0f40((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 0x28)), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(argument4 + 0x30), (uint64_t)((int64_t)*argument7 * 0x20 + *(int64_t *)(argument2 + 0x88)), (uint64_t)(argument5), (uint64_t)((int64_t)*argument8 * 0x20 + *(int64_t *)(argument2 + 0x88)), (uint64_t)(argument6));
  return;
}
}   // namespace f4m_1417a2e30

// @f4 0x1417a2eb0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417a2eb0 {
// hkSymmetricMatrixUtilImpl<float>::_solve<4>  // src: PC_PDB_2019 0x1417a2eb0
// Written after the Havok 2014.1.0 SDK headers (Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.h and
// hkSymmetricMatrix3Util.inl).
// Solves mtx * x = b for x with |x| <= vMax per component: the unbounded solution, then four Jacobi iterations that
// clamp it to the interval.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.h (the member this file defines and
// the ones it calls); a private stand-in until include/ has the class
template <typename FT>
class hkSymmetricMatrixUtilImpl
{
public:
    /// Solves the linear system: mtx * v = b, for v.
    static __forceinline void _solve(const typename hkRealTypes<FT>::SymmetricMatrix3& mtx, typename hkRealTypes<FT>::VectorParameter b, typename hkRealTypes<FT>::Vector& solutionOut);

    /// Sets inverseOut = Inverse(t).
    static __forceinline void _computeInverse(const typename hkRealTypes<FT>::SymmetricMatrix3& origT, typename hkRealTypes<FT>::SymmetricMatrix3& inverseOut);

    /// Computes vOut = t * vIn
    static __forceinline void _multiply(const typename hkRealTypes<FT>::SymmetricMatrix3& t, typename hkRealTypes<FT>::VectorParameter vIn, typename hkRealTypes<FT>::Vector& vOut);

    /// Solves the linear system: mtx * v = b for v, where |v| < vMax per component.
    /// The problem is a LCP and the returned solution is an approximation computed via Jacobi iterations.
    /// The number of iterations is given as a template parameter
    template <int NIter>
    static __forceinline void _solve(const typename hkRealTypes<FT>::SymmetricMatrix3& mtx, typename hkRealTypes<FT>::VectorParameter b, typename hkRealTypes<FT>::VectorParameter vMax, typename hkRealTypes<FT>::Vector& solutionOut);

    /// Returns the element with maximum absolute value in the matrix
    static __forceinline const typename hkRealTypes<FT>::Scalar _getMaxAbsElement(const typename hkRealTypes<FT>::SymmetricMatrix3& t);
};

// src: Havok 2014.1.0 SDK, Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.inl (this and the members below)
template <typename FT>
__forceinline const typename hkRealTypes<FT>::Scalar hkSymmetricMatrixUtilImpl<FT>::_getMaxAbsElement(const typename hkRealTypes<FT>::SymmetricMatrix3& t)
{
    typename hkRealTypes<FT>::Vector d; d.setAbs(t.m_diag);
    typename hkRealTypes<FT>::Vector od; od.setAbs(t.m_offDiag);
    d.setMax(d, od);
    return d.template horizontalMax<3>();
}

template <typename FT>
__forceinline void hkSymmetricMatrixUtilImpl<FT>::_computeInverse(const typename hkRealTypes<FT>::SymmetricMatrix3& origT, typename hkRealTypes<FT>::SymmetricMatrix3& inverseOut)
{
    // We need to scale the elements to reduce precision errors!
    const typename hkRealTypes<FT>::Scalar pivot = _getMaxAbsElement(origT);
    typename hkRealTypes<FT>::Scalar invPivot; invPivot.template setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(pivot);

    typename hkRealTypes<FT>::Vector d_xyz; d_xyz.setMul(invPivot, origT.m_diag);                                   // [m00, m11, m22]
    typename hkRealTypes<FT>::Vector od_xyz; od_xyz.setMul(invPivot, origT.m_offDiag);                              // [m01, m12, m20]
    typename hkRealTypes<FT>::Vector d_yzx; d_yzx.template setPermutation<hkVectorPermutation::YZXW>(d_xyz);       // [m11, m22, m00]
    typename hkRealTypes<FT>::Vector d_zxy; d_zxy.template setPermutation<hkVectorPermutation::ZXYW>(d_xyz);       // [m22, m00, m11]
    typename hkRealTypes<FT>::Vector diag; diag.setMul(d_yzx, d_zxy);                                               // [m11 * m22, m22 * m00, m00 * m11]
    typename hkRealTypes<FT>::Vector det; det.setMul(d_xyz, diag);                                                  // [m00 * m11 * m22, *]

    typename hkRealTypes<FT>::Vector od_yzx; od_yzx.template setPermutation<hkVectorPermutation::YZXW>(od_xyz);    // [m12, m20, m01]
    typename hkRealTypes<FT>::Vector od_zxy; od_zxy.template setPermutation<hkVectorPermutation::ZXYW>(od_xyz);    // [m20, m01, m12]
    typename hkRealTypes<FT>::Vector od_yzx_Sq; od_yzx_Sq.setMul(od_yzx, od_yzx);                                   // [m12 * m12, m20 * m20, m01 * m01]
    diag.sub(od_yzx_Sq);                                                                                            // [m11 * m22 - m12 * m12, m22 * m00 - m20 * m20, m00 * m11 - m01 * m01]

    typename hkRealTypes<FT>::Vector offDiag; offDiag.setMul(od_yzx, od_zxy);                                       // [m12 * m20, m20 * m01, m01 * m12]
    typename hkRealTypes<FT>::Vector offDiagProd; offDiagProd.setMul(od_xyz, offDiag);                              // [m01 * m12 * m20, *]
    offDiagProd.add(offDiagProd);                                                                                   // 2x [m01 * m12 * m20, *]
    det.add(offDiagProd);                                                                                           // [m00 * m11 * m22 + 2 * m01 * m12 * m20, *]
    offDiag.subMul(d_zxy, od_xyz);                                                                                  // [m12 * m20 - m22 * m01, m20 * m01 - m00 * m12, m01 * m12 - m11 * m20]

    // Compute and invert determinant
    const typename hkRealTypes<FT>::Scalar determinant = det.template getComponent<0>() - d_xyz.template dot<3>(od_yzx_Sq);
    // m00 * m11 * m22 + 2 * m01 * m12 * m20 - m00 * m12 * m12 - m11 * m20 * m20 - m22 * m01 * m01
    typename hkRealTypes<FT>::Scalar absDet; absDet.setAbs(determinant);
    typename hkRealTypes<FT>::Scalar invDet; invDet.setReciprocal(determinant);
    invDet.zeroIfFalse(absDet.greater(hkRealTypes<FT>::Scalar::template getConstant<HK_QUADREAL_EPS>()));
    invDet.mul(invPivot);

    // Store inverse tensor
    inverseOut.m_diag.setMul(diag, invDet);
    inverseOut.m_offDiag.setMul(offDiag, invDet);
}

template <typename FT>
__forceinline void hkSymmetricMatrixUtilImpl<FT>::_multiply(const typename hkRealTypes<FT>::SymmetricMatrix3& t, typename hkRealTypes<FT>::VectorParameter vIn, typename hkRealTypes<FT>::Vector& vOut)
{
    typename hkRealTypes<FT>::Vector tmp0; tmp0.setMul(t.m_diag, vIn);       // [m00 * x, m11 * y, m22 * z]
    typename hkRealTypes<FT>::Vector tmp1; tmp1.setMul(t.m_offDiag, vIn);    // [m01 * x, m12 * y, m20 * z]
    typename hkRealTypes<FT>::Vector tmp2;
    tmp2.template setPermutation<hkVectorPermutation::YZXW>(vIn);             // [y, z, x, w]
    tmp1.template setPermutation<hkVectorPermutation::ZXYW>(tmp1);            // [m20 * z, m01 * x, m12 * y]

    tmp0.addMul(t.m_offDiag, tmp2);                                           // [m00 * x + m01 * y, m11 * y + m12 * z, m22 * z + m20 * x]
    vOut.setAdd(tmp0, tmp1);                                                  // [m00 * x + m01 * y + m20 * z, m01 * x + m11 * y + m12 * z, m20 * x + m12 * y + m22 * z]
}

template <typename FT>
__forceinline void hkSymmetricMatrixUtilImpl<FT>::_solve(const typename hkRealTypes<FT>::SymmetricMatrix3& mtx, typename hkRealTypes<FT>::VectorParameter b, typename hkRealTypes<FT>::Vector& solutionOut)
{
    typename hkRealTypes<FT>::SymmetricMatrix3 inv;
    _computeInverse(mtx, inv);
    _multiply(inv, b, solutionOut);
}

template <typename FT>
template <int NIter>
__forceinline void hkSymmetricMatrixUtilImpl<FT>::_solve(const typename hkRealTypes<FT>::SymmetricMatrix3& mtx, typename hkRealTypes<FT>::VectorParameter b, typename hkRealTypes<FT>::VectorParameter vMax, typename hkRealTypes<FT>::Vector& solutionOut)
{
    // Compute the unbounded solution
    typename hkRealTypes<FT>::Vector x; _solve(mtx, b, x);
    typename hkRealTypes<FT>::Vector vMin; vMin.template setNeg<3>(vMax);

    // Applying the limit makes the problem a LCP. Run a few Jacobi iterations
    // to compute an approximate solution that obeys the limits.
    typename hkRealTypes<FT>::Vector invD; invD.template setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(mtx.m_diag);
    for (int iter = NIter - 1; iter >= 0; iter--)
    {
        // Compute new solution
        typename hkRealTypes<FT>::Vector tmp1; tmp1.setMul(mtx.m_offDiag, x);    // [m01 * x, m12 * y, m20 * z]
        typename hkRealTypes<FT>::Vector tmp2;
        tmp2.template setPermutation<hkVectorPermutation::YZXW>(x);               // [y, z, x, w]
        tmp1.template setPermutation<hkVectorPermutation::ZXYW>(tmp1);            // [m20 * z, m01 * x, m12 * y]
        x.setAddMul(tmp1, mtx.m_offDiag, tmp2);                                   // [m01 * y + m20 * z, m01 * x + m12 * z, m20 * x + m12 * y]
        x.setSub(b, x);
        x.mul(invD);

        // Clamp to interval
        x.setMin(x, vMax);
        x.setMax(x, vMin);
    }

    solutionOut = x;
}

template void hkSymmetricMatrixUtilImpl<float>::_solve<4>(const hkSymmetricMatrix3f& mtx, const hkVector4f& b, const hkVector4f& vMax, hkVector4f& solutionOut);
}   // namespace f4m_1417a2eb0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
