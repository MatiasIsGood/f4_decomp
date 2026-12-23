#include "f4_common.h"

// src: Shared double-vector constant table and sine approximation constants.
#define g_vectordConstants DAT_1438287f0
#define hkSse_D_pi DAT_142dba040
#define hkSse_D_twoPi DAT_142dba030
#define hkSse_D_fourOverPi DAT_142dba070
#include "hkPlanarPrelude.h"
#undef hkSse_D_fourOverPi
#undef hkSse_D_twoPi
#undef hkSse_D_pi
#undef g_vectordConstants

// src: PC_PDB_2019 0x141aad250
void hkQuaterniond::setAxisAngle_Approximate(const hkVector4d& axis, const hkSimdDouble64& angle)
{
    const hkSimdDouble64 halfAngle = angle * hkSimdDouble64::getConstant<HK_QUADREAL_INV_2>();
    hkSimdDouble64 sine;
    hkSimdDouble64 cosine;
    hkVector4UtilImpl<hkDouble64>::sinCosApproximation(halfAngle, sine, cosine);

    hkVector4d imaginary;
    imaginary.setMul(axis, sine);
    m_vec.setXYZ_W(imaginary, cosine);
}
