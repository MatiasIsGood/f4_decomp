// src/f4staging/f4blk_1417a0000_2_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417a2aa0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417a2aa0 {
// src: PC_PDB_2019 0x1417a2aa0
#define HK_DISABLE_MATH_CONSTRUCTORS

static inline void _computeCrossProduct(hkVector4f arm, const hkMatrix3f& t, hkMatrix3f& u)
{
	const hkSimdFloat32 x = arm.getComponent<0>();
	const hkSimdFloat32 y = arm.getComponent<1>();
	const hkSimdFloat32 z = arm.getComponent<2>();
	hkVector4f c0; c0.setMul(t.getColumn<1>(), z); c0.subMul(t.getColumn<2>(), y);
	u.getColumn<0>() = c0;
	hkVector4f c1; c1.setMul(t.getColumn<2>(), x); c1.subMul(t.getColumn<0>(), z);
	u.getColumn<1>() = c1;
	hkVector4f c2; c2.setMul(t.getColumn<0>(), y); c2.subMul(t.getColumn<1>(), x);
	u.getColumn<2>() = c2;
}

static inline void _computeInverseBasisTransform(const hkMatrix3f& u, hkVector4fParameter invInertia, hkSymmetricMatrix3f& out)
{
	hkVector4f c0 = u.getColumn<0>();
	hkVector4f c1 = u.getColumn<1>();
	hkVector4f c2 = u.getColumn<2>();
	hkVector4f a0; a0.setMul(c0, invInertia);
	hkVector4f a1; a1.setMul(c1, invInertia);
	hkVector4f a2; a2.setMul(c2, invInertia);
	hkVector4UtilImpl<hkFloat32>::dot3_3vs3(a0, c0, a1, c1, a2, c2, out.m_diag);
	hkVector4UtilImpl<hkFloat32>::dot3_3vs3(c1, a0, c2, a1, a2, c0, out.m_offDiag);
}

namespace hknpAtomSolverFunctions
{
	void computeInverseVirtualMass3D(const hkQuaternionf& rotA, const hkQuaternionf& rotB, const hkVector4f& vWorldArmA, const hkVector4f& vWorldArmB, const hkVector4f& invInertiaA, const hkVector4f& invInertiaB, hkSymmetricMatrix3Impl<float>& outK, hkMatrix3f& UA, hkMatrix3f& UB);
}

void hknpAtomSolverFunctions::computeInverseVirtualMass3D(const hkQuaternionf& rotA, const hkQuaternionf& rotB, const hkVector4f& vWorldArmA, const hkVector4f& vWorldArmB, const hkVector4f& invInertiaA, const hkVector4f& invInertiaB, hkSymmetricMatrix3Impl<float>& outK, hkMatrix3f& UA, hkMatrix3f& UB)
{
	hkQuaternionf invRotA; invRotA.setInverse(rotA);
	hkQuaternionf invRotB; invRotB.setInverse(rotB);
	hkRotationf tA; hkVector4UtilImpl<hkFloat32>::convertQuaternionToRotation(invRotA, tA);
	hkRotationf tB; hkVector4UtilImpl<hkFloat32>::convertQuaternionToRotation(invRotB, tB);
	_computeCrossProduct(vWorldArmA, tA, UA);
	_computeCrossProduct(vWorldArmB, tB, UB);

	hkSymmetricMatrix3f tmpUA; _computeInverseBasisTransform(UA, invInertiaA, tmpUA);
	hkSymmetricMatrix3f tmpUB; _computeInverseBasisTransform(UB, invInertiaB, tmpUB);
	hkSymmetricMatrix3f K; K.setAdd(tmpUA, tmpUB);
	K.addDiag(invInertiaA.getComponent<3>() + invInertiaB.getComponent<3>());
	outK = K;
}
}   // namespace f4m_1417a2aa0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
