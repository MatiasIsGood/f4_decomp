#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatOne DAT_142db9e80
#define hkSse_signMask DAT_142db9e00
#define hkSse_pi DAT_142db9e10
#define hkSse_piOver2 DAT_142db9e30
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x14169afc0
void hkQuaternionf::decomposeRestAxis(hkVector4fParameter axis,
    hkQuaternionf& restOut, hkSimdFloat32& angleOut) const
{
    restOut = *this;
    restOut.removeAxisComponent(axis);
    hkQuaternionf twist;
    twist.setInverseMul(restOut, *this);
    twist.normalize();
    const hkVector4f components = twist.m_vec;
    const hkSimdFloat32 angle = twist.getAngleSr();
    const hkSimdFloat32 direction = axis.dot<3>(components) * components.getComponent<3>();
    angleOut.setFlipSign(angle, direction);
}



