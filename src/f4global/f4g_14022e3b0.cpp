#include "f4_common.h"
#define g_vectorfConstants DAT_143828450
#include "hkPlanarPrelude.h"
#include "havok_base.h"
class hknpShape:public hkReferencedObject {};
void FUN_1416550c0(void*,int,int) throw();
struct hknpShapeInstance {
 hkTransformf m_transform; hkVector4f m_scale;
 hkRefPtr<hknpShape const> m_shape;
 unsigned short m_shapeTag,m_destructionTag;
 unsigned char m_padding[30];
 __forceinline hknpShapeInstance():m_transform(hkTransformf::getIdentity()),m_scale(hkVector4f::getConstant<HK_QUADREAL_1>()),m_shapeTag(0xffff),m_destructionTag(0xffff){
  
  
  m_transform.getRotation().getColumn<0>().setInt24W(64);
  FUN_1416550c0(m_padding,0,30);
 }
};
// src: PC_PDB_2019 0x14022e3b0
template void hkArrayUtil::construct<hknpShapeInstance>(hknpShapeInstance*,int,hkTrait::TraitBool<0>);




