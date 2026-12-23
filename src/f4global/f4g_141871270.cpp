#include "f4_common.h"
#define g_vectorfConstants DAT_143828450
#include "hkPlanarPrelude.h"
#include "havok_base.h"
// src: PC_PDB_2019 0x141871270
void hkQsTransformf::get4x4ColumnMajor(float* p) const {
 hkRotationf rotation;rotation.set(m_rotation);
 hkMatrix3f diagonal;diagonal.setDiagonalMul(m_scale,hkMatrix3f::getIdentity());
 hkRotationf scaled;scaled.setMul(rotation,diagonal);
 hkTransformf transform;
 transform.getRotation()=scaled;
 transform.setTranslation(m_translation);
 transform.get4x4ColumnMajor(p);
}

