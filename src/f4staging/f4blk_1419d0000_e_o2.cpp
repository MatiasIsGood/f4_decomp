// src/f4staging/f4blk_1419d0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419de580
namespace f4m_1419de580 {
// src: PC_PDB_2019 0x1419de580
void hkInternalConstraintUtils_computeInertiaScaleFactors(const hkVector4f& invInertiaA, const hkVector4f& invInertiaB,
                                                         const hkSimdFloat32& armLenA, const hkSimdFloat32& armLenB,
                                                         const hkSimdFloat32& scaleFactor,
                                                         hkSimdFloat32& fOutA, hkSimdFloat32& fOutB)
{
    const hkSimdFloat32 maxInvInertiaA = invInertiaA.horizontalMax<3>();
    const hkSimdFloat32 maxInvInertiaB = invInertiaB.horizontalMax<3>();

    hkSimdFloat32 fA = maxInvInertiaA * armLenA * scaleFactor;
    hkSimdFloat32 fB = maxInvInertiaB * armLenB * scaleFactor;
    const hkSimdFloat32 eps = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
    const hkVector4fComparison cmpA = fA.greater(eps);
    const hkVector4fComparison cmpB = fB.greater(eps);
    fA.setDiv(invInertiaA.getComponent<3>(), fA);
    fB.setDiv(invInertiaB.getComponent<3>(), fB);

    const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    fA.setSelect(cmpA, fA, one);
    fB.setSelect(cmpB, fB, one);
    fA.setMin(fA, one);
    fB.setMin(fB, one);

    fOutA = armLenA * fA;
    fOutB = armLenB * fB;
}
}   // namespace f4m_1419de580
