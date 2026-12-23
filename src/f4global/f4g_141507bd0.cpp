#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
// src: PC_PDB_2019 0x141507bd0
void hkTransformf::setMulInverseMul(hkTransformf const& a,hkTransformf const& b){
 hkVector4fUtil::rotateInversePoints(a.getRotation(),&b.getColumn<0>(),3,&getColumn(0));
 hkVector4f offset;offset.setSub(b.getTranslation(),a.getTranslation());
 m_translation._setRotatedInverseDir(a.getRotation(),offset);
}

