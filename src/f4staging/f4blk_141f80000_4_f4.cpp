// src/f4staging/f4blk_141f80000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f849c0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141f849c0 {
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatTwo DAT_142db9e90
#define g_vectorfConstants DAT_143828450

class hclShape : public hkReferencedObject {
public:
  hclShape(int type) : m_type(type) {}
  int m_type;
};

class hclConvexPlanesShape : public hclShape {
public:
  hclConvexPlanesShape(const hkArray<hkVector4f> &planeEquations, hkArray<hkVector4f> &vertices);

  hkArray<hkVector4f> m_planeEquations;
  hkTransformf m_localFromWorld;
  hkTransformf m_worldFromLocal;
  hkAabb m_objAabb;
  hkVector4f m_geomCentroid;
};

// src: PC_PDB_2019 0x141f849c0
hclConvexPlanesShape::hclConvexPlanesShape(const hkArray<hkVector4f> &planeEquations, hkArray<hkVector4f> &vertices)
    : hclShape(11) {
  m_planeEquations = planeEquations;
  m_objAabb.setEmpty();
  m_geomCentroid.setZero();
  for (int i = 0; i < vertices.getSize(); i++) {
    const hkVector4f &v = vertices[i];
    m_geomCentroid.add(v);
    m_objAabb.includePoint(v);
  }
  m_geomCentroid.mul(hkSimdFloat32(1.0f / hkFloat32(vertices.getSize())));
}
}   // namespace f4m_141f849c0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
