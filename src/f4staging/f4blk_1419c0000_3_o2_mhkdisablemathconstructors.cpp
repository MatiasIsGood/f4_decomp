// src/f4staging/f4blk_1419c0000_3_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419c3ef0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1419c3ef0 {
#define g_vectorfConstants DAT_143828450   // the map binds g_vectorfConstants 0x10 too high (kit note 2026-11-27)
// the 23-bit reciprocal loads hkMath::hkSse_floatTwo, which the map does not name: bind it by address
#define hkSse_floatTwo DAT_142db9e90
// the game's Havok was built without hkVector4f's copy constructor (kit opt-in)
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpMotionIdDiscriminant;
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant> {};
// layout read off the listing (stride 0x60): the motion id at +0x0c, the body flags at +0x18
class hknpBodyCinfo {
public:
  const void *m_shape;            // 0x00
  hkUint32 m_reservedBodyId;      // 0x08
  hknpMotionId m_motionId;        // 0x0c
  hkUint8 m_qualityId;            // 0x10
  hkUint16 m_materialId;          // 0x12
  hkUint32 m_collisionFilterInfo; // 0x14
  hkUint32 m_flags;               // 0x18
  char m_pad1c[0x60 - 0x1c];
};
// layout read off the listing (stride 0x70): the local inverse inertia at +0x20
class hknpMotionCinfo {
public:
  char m_pad00[0x20];
  hkVector4f m_inverseInertiaLocal;   // 0x20
  char m_pad30[0x70 - 0x30];
};
class hknpPhysicsSystemData : public hkReferencedObject {
public:
  hkArray<char> m_materials;             // 0x10
  hkArray<char> m_motionProperties;      // 0x20
  hkArray<hknpMotionCinfo> m_motionCinfos; // 0x30
  hkArray<hknpBodyCinfo> m_bodyCinfos;   // 0x40
};

namespace hknpRagdollUtils {
namespace {
// layout read off the listing: the rigid body index at +0, the child nodes at +0x20
struct ConstraintTreeNode {
  int m_rigidBodyIndex;
  char m_pad04[0x20 - 0x04];
  hkArray<ConstraintTreeNode *> m_children;
};
}
}

// src: PC_PDB_2019 0x1419c3ef0 hknpRagdollUtils::`anonymous namespace'::optimizeInertiaOfConstraintTreeRecursive
// Named by address: the game's name carries the anonymous-namespace hash ?A0x18985531, which our unit cannot
// reproduce, so under the real name the recursive call stays unresolved. The call must stay a self-call
// (an extern declaration changes the saved registers), so the definition itself carries the address name.
hkSimdFloat32 FUN_1419c3ef0(hknpPhysicsSystemData *system, hknpRagdollUtils::ConstraintTreeNode *node,
                            const hkSimdFloat32 &inertiaFactorHint) {
  const hknpBodyCinfo &body = system->m_bodyCinfos[node->m_rigidBodyIndex];
  const hknpMotionId motionId = body.m_motionId;
  if (!motionId.isValid() || (body.m_flags & 5)) {
    return hkSimdFloat32::getConstant<HK_QUADREAL_0>();
  }

  hkSimdFloat32 sumChildInertia; sumChildInertia.setZero();
  hkSimdFloat32 maxChildInertia; maxChildInertia.setZero();
  for (int i = 0; i < node->m_children.getSize(); i++) {
    hkSimdFloat32 childInertia = FUN_1419c3ef0(system, node->m_children[i], inertiaFactorHint);
    sumChildInertia = sumChildInertia + childInertia;
    maxChildInertia.setMax(childInertia, maxChildInertia);
  }

  hkVector4f inertia;
  inertia.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(system->m_motionCinfos[motionId.value()].m_inverseInertiaLocal);
  const hkSimdFloat32 maxInertia = inertia.horizontalMax<3>();
  if (sumChildInertia.isEqualZero()) {
    return maxInertia;
  }

  hkSimdFloat32 minInertia;
  minInertia.setMin(sumChildInertia, maxInertia * inertiaFactorHint);
  minInertia.setMax(minInertia, maxChildInertia);
  hkVector4f minInertia4;
  minInertia4.setAll(minInertia);
  inertia.setMax(inertia, minInertia4);
  system->m_motionCinfos[motionId.value()].m_inverseInertiaLocal.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(inertia);

  hkSimdFloat32 result;
  result.setMin(maxInertia * inertiaFactorHint, sumChildInertia + maxInertia);
  result.setMax(result, minInertia);
  return result;
}
}   // namespace f4m_1419c3ef0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
