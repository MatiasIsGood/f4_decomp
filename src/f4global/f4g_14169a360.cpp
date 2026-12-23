#define hkSse_sinCoeff0 DAT_142db9da0
#define hkSse_sinCoeff1 DAT_142db9db0
#define hkSse_sinCoeff2 DAT_142db9dc0
#define hkSse_cosCoeff0 DAT_142db9dd0
#define hkSse_cosCoeff1 DAT_142db9de0
#define hkSse_cosCoeff2 DAT_142db9df0
#define hkSse_signMask DAT_142db9e00
#define hkSse_fourOverPi DAT_142db9e40
#define hkSse_DP1 DAT_142db9e50
#define hkSse_DP2 DAT_142db9e60
#define hkSse_DP3 DAT_142db9e70
#define hkSse_floatOne DAT_142db9e80
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_intOne DAT_142db9ec0
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x14169a360
void hkQuaternionf::setFromEulerAngles(hkSimdFloat32Parameter roll, hkSimdFloat32Parameter pitch, hkSimdFloat32Parameter yaw)
{
    const hkFloat32 halfRoll = roll.getReal() * 0.5f;
    const hkFloat32 halfPitch = pitch.getReal() * 0.5f;
    const hkFloat32 halfYaw = yaw.getReal() * 0.5f;

    const hkFloat32 cr = hkMath::cos(halfRoll);
    const hkFloat32 sr = hkMath::sin(halfRoll);
    const hkFloat32 cp = hkMath::cos(halfPitch);
    const hkFloat32 sp = hkMath::sin(halfPitch);
    const hkFloat32 cy = hkMath::cos(halfYaw);
    const hkFloat32 sy = hkMath::sin(halfYaw);

    const hkFloat32 cc = cp * cr;
    const hkFloat32 sc = sp * cr;
    const hkFloat32 ss = sp * sr;
    const hkFloat32 cs = cp * sr;

    m_vec(0) = cc * sy + ss * cy;
    m_vec(1) = cs * cy + sc * sy;
    m_vec(2) = sc * cy - cs * sy;
    m_vec(3) = cc * cy - ss * sy;
}
