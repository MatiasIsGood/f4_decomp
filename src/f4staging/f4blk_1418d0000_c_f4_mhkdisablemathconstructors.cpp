// src/f4staging/f4blk_1418d0000_c_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418dc640
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1418dc640 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450
class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<hkaBone> m_bones;
  hkArray<hkQsTransformf> m_referencePose;
};
class hkaSkeletonUtils {
public:
  static void getModelSpaceScale(const hkaSkeleton &, const hkQsTransformf *,
                                 int, hkVector4f &);
};
struct hknpBody {
  hkTransformf m_transform;
  char m_bodyProperties[80];
};
struct hknpActivationBehavior {
  enum Enum { ZERO_VELOCITY_THRESHOLD, ACTIVATE };
};
struct hknpBodyId;
struct hknpWorld {
  void setBodyTransform(hknpBodyId, const hkTransformf &, hknpActivationBehavior::Enum);
  void setBodyLinearVelocity(hknpBodyId, const hkVector4f &);
  void setBodyAngularVelocity(hknpBodyId, const hkVector4f &);
  char m_header[16];
  struct BodyManager {
    hknpWorld *m_world;
    void *m_motionManager;
    hkArray<hknpBody> m_bodies;
  } m_bodyManager;
};
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {
  hknpBodyId() {}
  explicit hknpBodyId(int id)
      : hkHandle<unsigned, 0x7fffffff, hknpBodyIdDiscriminant>(id) {}
};
class hknpRagdoll : public hkReferencedObject {
public:
  const void *m_data;
  hknpWorld *m_world;
  hkArray<hknpBodyId> m_bodyIds;
  hkArray<unsigned> m_constraintIds;
  const hkaSkeleton *m_skeleton;
  hkArray<int> m_boneToBodyMap;
  hknpBodyId getBodyId(int bone) const {
    int index = m_boneToBodyMap[bone];
    return index != -1 ? hknpBodyId(m_bodyIds[index].value())
                       : hknpBodyId(0x7fffffff);
  }
  void setPoseModelSpace(const hkQsTransformf *, const hkQsTransformf &);
};

// src: PC_PDB_2019 0x1418dc640
void hknpRagdoll::setPoseModelSpace(const hkQsTransformf *poseModelSpaceIn,
                                    const hkQsTransformf &worldFromModel) {
  const int numBones = m_skeleton->m_bones.getSize();
  for (int i = 0; i < numBones; ++i) {
    hknpBodyId bodyId = getBodyId(i);
    if (bodyId.isValid()) {
      hkQsTransformf worldFromBone;
      worldFromBone.setMul(worldFromModel, poseModelSpaceIn[i]);
      worldFromBone.m_rotation.normalize();
      hkTransformf bodyTransform;
      worldFromBone.copyToTransformNoScale(bodyTransform);
      m_world->setBodyTransform(bodyId, bodyTransform,
                                hknpActivationBehavior::ACTIVATE);
      hkStringBuf buf;
      m_world->setBodyLinearVelocity(bodyId, hkVector4f::getZero());
      m_world->setBodyAngularVelocity(bodyId, hkVector4f::getZero());
    }
  }
}
}   // namespace f4m_1418dc640
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
