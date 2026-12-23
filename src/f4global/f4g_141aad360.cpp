#define hkSse_intOne DAT_142db9ec0
#define hkSse_D_sinCoeff0 DAT_142db9ed0
#define hkSse_D_sinCoeff1 DAT_142db9ee0
#define hkSse_D_sinCoeff2 DAT_142db9ef0
#define hkSse_D_sinCoeff3 DAT_142db9f00
#define hkSse_D_sinCoeff4 DAT_142db9f10
#define hkSse_D_sinCoeff5 DAT_142db9f20
#define hkSse_D_cosCoeff0 DAT_142db9f30
#define hkSse_D_cosCoeff1 DAT_142db9f40
#define hkSse_D_cosCoeff2 DAT_142db9f50
#define hkSse_D_cosCoeff3 DAT_142db9f60
#define hkSse_D_cosCoeff4 DAT_142db9f70
#define hkSse_D_cosCoeff5 DAT_142db9f80
#define hkSse_D_fourOverPi DAT_142dba070
#define hkSse_D_DP1 DAT_142dba080
#define hkSse_D_DP2 DAT_142dba090
#define hkSse_D_DP3 DAT_142dba0a0
#define hkSse_doubleHalf DAT_142dba0b0
#define hkSse_doubleOne DAT_142dba0c0
#define hkSse_D_signMask DAT_142dba0d0
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x141aad360
void hkQuaterniond::setFromEulerAngles(hkSimdDouble64Parameter roll, hkSimdDouble64Parameter pitch, hkSimdDouble64Parameter yaw)
{
    const hkDouble64 halfRoll = roll.getReal() * 0.5;
    const hkDouble64 halfPitch = pitch.getReal() * 0.5;
    const hkDouble64 halfYaw = yaw.getReal() * 0.5;

    const hkDouble64 cr = hkMath::cos(halfRoll);
    const hkDouble64 sr = hkMath::sin(halfRoll);
    const hkDouble64 cp = hkMath::cos(halfPitch);
    const hkDouble64 sp = hkMath::sin(halfPitch);
    const hkDouble64 cy = hkMath::cos(halfYaw);
    const hkDouble64 sy = hkMath::sin(halfYaw);

    const hkDouble64 cc = cp * cr;
    const hkDouble64 sc = sp * cr;
    const hkDouble64 ss = sp * sr;
    const hkDouble64 cs = cp * sr;

    m_vec(0) = cc * sy + ss * cy;
    m_vec(1) = cs * cy + sc * sy;
    m_vec(2) = sc * cy - cs * sy;
    m_vec(3) = cc * cy - ss * sy;
}


