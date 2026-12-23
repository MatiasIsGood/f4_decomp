// src/f4staging/f4blk_1414f0000_6_o2_mhkmaskalign-hkdisablemathconstructors-hkmasktocmpfdat142dbc310.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142dbc310
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1414f6100
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
namespace f4m_1414f6100 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants DAT_143828450
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F DAT_142dbc310

namespace hkAabbUtil {
void calcAabb(const hkTransformf &, const hkAabb &, hkAabb &);
}

namespace hknpHeightFieldShapeUtils {
struct QuadTreeWalkerStackElement {
  hkAabb m_aabb;
  int m_level, m_x, m_z;
  float m_minSquaredDist;
};
static __forceinline void orderByX(hkVector4f &a, hkVector4f &b) {
  hkVector4f left = a;
  hkVector4f right = b;
  hkVector4f ax, bx;
  bx.setBroadcast<0>(right);
  ax.setBroadcast<0>(left);
  hkVector4fComparison mask = bx.greater(ax);
  hkVector4f lo;
  lo.setSelect(mask, left, right);
  a.setSelect(mask, right, left);
  b = lo;
}
static __forceinline void sortByX(hkVector4f *values) {
  orderByX(values[0], values[2]);
  orderByX(values[1], values[3]);
  orderByX(values[0], values[1]);
  orderByX(values[2], values[3]);
  orderByX(values[1], values[2]);
}
template <int Mode>
void descendQuadTreeWithClosestPoint(
    QuadTreeWalkerStackElement *stack, int &stackSize, const hkAabb &aabb,
    const hkVector4f &minY, const hkVector4f &maxY, int x, int z, int nextlevel,
    const hkSimdFloat32 &maxSquaredDist, const hkVector4f &cvxHalfExtent,
    const hkVector4f &cvxCenter, const hkVector4f &intToFloatScale,
    const hkTransformf &heightfieldToWorld);
// src: PC_PDB_2019 0x1414f6100
template <>
void descendQuadTreeWithClosestPoint<1>(
    QuadTreeWalkerStackElement *stack, int &stackSize, const hkAabb &aabb,
    const hkVector4f &minY, const hkVector4f &maxY, int x, int z, int nextlevel,
    const hkSimdFloat32 &maxSquaredDist, const hkVector4f &cvxHalfExtent,
    const hkVector4f &cvxCenter, const hkVector4f &intToFloatScale,
    const hkTransformf &heightfieldToWorld) {
  const hkVector4f &aabbMax = aabb.m_max;
  const hkVector4f &aabbMin = aabb.m_min;
  --stackSize;
  hkVector4f distSquared[4];
  hkVector4fComparison mask[4];
  mask[0].set(hkVector4ComparisonMask::MASK_NONE);
  mask[1].set(hkVector4ComparisonMask::MASK_X);
  mask[2].set(hkVector4ComparisonMask::MASK_XZ);
  mask[3].set(hkVector4ComparisonMask::MASK_Z);
  hkAabb subAabb[4];
  hkVector4f center;
  center = aabbMax;
  center.add(aabbMin);
  center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
  for (int i = 0; i < 4; ++i) {
    subAabb[i].m_min.setSelect(mask[i], center, aabbMin);
    subAabb[i].m_max.setSelect(mask[i], aabbMax, center);
    subAabb[i].m_min.setComponent<1>(minY.getComponent(i));
    subAabb[i].m_max.setComponent<1>(maxY.getComponent(i));
    hkAabb scaledAabb;
    scaledAabb.m_min.setMul(subAabb[i].m_min, intToFloatScale);
    scaledAabb.m_max.setMul(subAabb[i].m_max, intToFloatScale);
    hkAabb scaledAabbWS;
    hkAabbUtil::calcAabb(heightfieldToWorld, scaledAabb, scaledAabbWS);
    scaledAabbWS.m_min.sub(cvxHalfExtent);
    scaledAabbWS.m_max.add(cvxHalfExtent);
    hkVector4f nearest;
    nearest.setMin(scaledAabbWS.m_max, cvxCenter);
    nearest.setMax(scaledAabbWS.m_min, nearest);
    nearest.sub(cvxCenter);
    distSquared[i].setAll(nearest.lengthSquared<3>());
    distSquared[i].setInt24W(i);
  }
  sortByX(distSquared);
  for (int i = 0; i < 4; ++i) {
    hkSimdFloat32 distSq = distSquared[i].getComponent<0>();
    if (distSq > maxSquaredDist)
      continue;
    int index = distSquared[i].getInt16W();
    QuadTreeWalkerStackElement &newElement = stack[stackSize++];
    distSq.store<1>(&newElement.m_minSquaredDist);
    newElement.m_level = nextlevel;
    newElement.m_x = 2 * x + (((index + 1) >> 1) & 1);
    newElement.m_z = 2 * z + ((index >> 1) & 1);
    newElement.m_aabb = subAabb[index];
  }
}

} // namespace hknpHeightFieldShapeUtils
}   // namespace f4m_1414f6100
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
