// src/f4staging/f4blk_1418d0000_c_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418dc0e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace f4m_1418dc0e0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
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
struct hknpWorld {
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
  void getPoseWorldSpace(hkQsTransformf *, const hkQsTransformf &,
                         const hkQsTransformf *) const;
};

// src: PC_PDB_2019 0x1418dc0e0
void hknpRagdoll::getPoseWorldSpace(
    hkQsTransformf *poseWorldSpaceOut, const hkQsTransformf &worldFromModel,
    const hkQsTransformf *localSpacePoseForUnmappedBonesOptional) const {
  if (!localSpacePoseForUnmappedBonesOptional)
    localSpacePoseForUnmappedBonesOptional =
        m_skeleton->m_referencePose.begin();
  for (int i = 0; i < m_skeleton->m_bones.getSize(); ++i) {
    hknpBodyId body = getBodyId(i);
    if (body.isValid()) {
      poseWorldSpaceOut[i].setFromTransformNoScale(
          m_world->m_bodyManager.m_bodies[body.value()].m_transform);
      hkaSkeletonUtils::getModelSpaceScale(*m_skeleton,
                                           m_skeleton->m_referencePose.begin(),
                                           i, poseWorldSpaceOut[i].m_scale);
    } else {
      const int parent = m_skeleton->m_parentIndices[i];
      hkQsTransformf parentWorld;
      if (parent >= 0)
        parentWorld = poseWorldSpaceOut[parent];
      else
        parentWorld = worldFromModel;
      hkQsTransformf &out = poseWorldSpaceOut[i];
      const hkQsTransformf &local = localSpacePoseForUnmappedBonesOptional[i];
      hkVector4f u;
      u._setRotatedDir(parentWorld.m_rotation, local.m_translation);
      out.m_translation.setAdd(parentWorld.m_translation, u);
      const hkVector4f a = parentWorld.m_rotation.getImag(),
                       b = local.m_rotation.getImag();
      const hkSimdFloat32 aw = parentWorld.m_rotation.getRealPart(),
                          bw = local.m_rotation.getRealPart();
      hkVector4f v;
      v.setCross(a, b);
      __m128 left = _mm_mul_ps(aw.m_real, b.m_quad),
             right = _mm_mul_ps(bw.m_real, a.m_quad);
      v.m_quad = _mm_add_ps(v.m_quad, left);
      v.m_quad = _mm_add_ps(v.m_quad, right);
      const hkSimdFloat32 w = aw * bw - a.dot<3>(b);
      out.m_rotation.m_vec.setXYZ_W(v, w);
      out.m_scale.setMul(parentWorld.m_scale, local.m_scale);
    }
  }
}
}   // namespace f4m_1418dc0e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1418dc460
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1418dc460 {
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
  void getPoseWorldSpace(hkQsTransformf *poseWorldSpaceOut) const;
  void getPoseModelSpace(hkQsTransformf *, const hkQsTransformf &) const;
};

// src: PC_PDB_2019 0x1418dc460
void hknpRagdoll::getPoseModelSpace(hkQsTransformf *poseModelSpaceOut,
                                    const hkQsTransformf &worldFromModel) const {
  getPoseWorldSpace(poseModelSpaceOut);
  const int numBones = m_skeleton->m_bones.getSize();
  hkQsTransformf modelFromWorld;
  modelFromWorld.setInverse(worldFromModel);
  for (int i = 0; i < numBones; ++i)
    poseModelSpaceOut[i].setMul(modelFromWorld, poseModelSpaceOut[i]);
}
}   // namespace f4m_1418dc460
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1418dc8d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1418dc8d0 {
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
  void setPoseAndVelocitiesModelSpace(const hkQsTransformf *poseModelSpaceA, const hkQsTransformf &worldFromModelA,
                                      const hkQsTransformf *poseModelSpaceB, const hkQsTransformf &worldFromModelB,
                                      float timestep);
};

// src: PC_PDB_2019 0x1418dc8d0
void hknpRagdoll::setPoseAndVelocitiesModelSpace(const hkQsTransformf *poseModelSpaceA,
                                                 const hkQsTransformf &worldFromModelA,
                                                 const hkQsTransformf *poseModelSpaceB,
                                                 const hkQsTransformf &worldFromModelB, float timestep) {
  const hkReal invTimestep = 1.0f / timestep;
  const int numBones = m_skeleton->m_bones.getSize();
  for (int i = 0; i < numBones; ++i) {
    hknpBodyId bodyId = getBodyId(i);
    if (bodyId.isValid()) {
      hkQsTransformf rbTransformA;
      rbTransformA.setMul(worldFromModelA, poseModelSpaceA[i]);
      rbTransformA.m_rotation.normalize();
      hkQsTransformf rbTransformB;
      rbTransformB.setMul(worldFromModelB, poseModelSpaceB[i]);
      rbTransformB.m_rotation.normalize();
      hkTransformf bodyTransform;
      rbTransformB.copyToTransformNoScale(bodyTransform);
      m_world->setBodyTransform(bodyId, bodyTransform, hknpActivationBehavior::ACTIVATE);
      hkVector4f linearVelocity;
      linearVelocity.setSub(rbTransformB.m_translation, rbTransformA.m_translation);
      linearVelocity.mul(hkSimdFloat32::fromFloat(invTimestep));
      m_world->setBodyLinearVelocity(bodyId, linearVelocity);
      hkVector4f angularVelocity;
      hkQuaternionf quatDif;
      quatDif.setMulInverse(rbTransformB.m_rotation, rbTransformA.m_rotation);
      quatDif.normalize();
      if (!quatDif.hasValidAxis()) {
        angularVelocity.setZero();
      } else {
        const hkReal angle = quatDif.getAngle();
        quatDif.getAxis(angularVelocity);
        angularVelocity.mul(hkSimdFloat32::fromFloat(angle * invTimestep));
      }
      m_world->setBodyAngularVelocity(bodyId, angularVelocity);
    }
  }
}
}   // namespace f4m_1418dc8d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1418dce70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1418dce70 {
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
  void getWorldFromBoneTransform(int boneIdx, hkQsTransformf &worldFromBoneOut) const;
};

// src: PC_PDB_2019 0x1418dce70
void hknpRagdoll::getWorldFromBoneTransform(int boneIdx, hkQsTransformf &worldFromBoneOut) const {
  hknpBodyId body = getBodyId(boneIdx);
  if (body.isValid()) {
    worldFromBoneOut.setFromTransformNoScale(
        m_world->m_bodyManager.m_bodies[body.value()].m_transform);
    hkaSkeletonUtils::getModelSpaceScale(*m_skeleton, m_skeleton->m_referencePose.begin(),
                                         boneIdx, worldFromBoneOut.m_scale);
  } else {
    const int parent = m_skeleton->m_parentIndices[boneIdx];
    const hkQsTransformf &parentFromBone = m_skeleton->m_referencePose[boneIdx];
    hkQsTransformf worldFromParent;
    if (parent >= 0)
      getWorldFromBoneTransform(parent, worldFromParent);
    else
      worldFromParent.setIdentity();
    worldFromBoneOut.setMul(worldFromParent, parentFromBone);
  }
}
}   // namespace f4m_1418dce70
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
