// src/f4staging/f4blk_1418b0000_c_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418bca10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1418bca10 {
#define HK_DISABLE_MATH_CONSTRUCTORS


extern const hkQuadFloat32 DAT_142db9e90; // 2.0f in each lane
extern const hkQuadFloat32 DAT_143828570; // 0.5f in each lane

static __forceinline hkQuadFloat32 reciprocal(const hkQuadFloat32& scale)
{
    const hkQuadFloat32 estimate = _mm_rcp_ps(scale);
    const hkQuadFloat32 scaledEstimate = _mm_mul_ps(scale, estimate);
    const hkQuadFloat32 correction = _mm_sub_ps(DAT_142db9e90, scaledEstimate);
    return _mm_mul_ps(estimate, correction);
}

static __forceinline void invertTransform(hkQsTransformf& inverse, const hkQsTransformf& transform)
{
    inverse.m_translation.setRotatedInverseDir(transform.m_rotation, transform.m_translation);
    inverse.m_translation.setNeg<4>(inverse.m_translation);
    inverse.m_rotation.setInverse(transform.m_rotation);
    inverse.m_scale.m_quad = reciprocal(transform.m_scale.m_quad);
    inverse.m_scale.zeroComponent<3>();
}

static __forceinline void rotateDirection(hkVector4f& result, const hkQuaternionf& rotation, const hkVector4f& direction)
{
    const hkSimdFloat32 real = rotation.m_vec.getComponent<3>();
    const hkSimdFloat32 realTerm = real * real - hkSimdFloat32::convert(DAT_143828570);
    hkVector4f rotated;
    rotated.setMul(direction, realTerm);
    const hkSimdFloat32 imaginaryDot = rotation.getImag().dot<3>(direction);
    rotated.addMul(rotation.getImag(), imaginaryDot);
    hkVector4f cross;
    cross.setCross(rotation.getImag(), direction);
    rotated.addMul(cross, real);
    result.setAdd(rotated, rotated);
}

static __forceinline void multiplyTransforms(hkQsTransformf& result, const hkQsTransformf& a, const hkQsTransformf& b)
{
    hkVector4f extraTranslation;
    rotateDirection(extraTranslation, a.m_rotation, b.m_translation);
    result.m_translation.setAdd(a.m_translation, extraTranslation);
    result.m_rotation.setMul(a.m_rotation, b.m_rotation);
    result.m_scale.setMul(a.m_scale, b.m_scale);
}

static __forceinline void setRelativeTransform(hkQsTransformf& result, const hkQsTransformf& parent, const hkQsTransformf& child)
{
    hkQsTransformf inverse;
    invertTransform(inverse, parent);
    multiplyTransforms(result, inverse, child);
}


class hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hkaPose
{
public:
    void syncLocalSpace() const;

private:
    enum BoneFlag { LOCAL_DIRTY = 1, MODEL_DIRTY = 2 };

    const hkaSkeleton* m_skeleton;
    mutable hkArray<hkQsTransformf> m_localPose;
    mutable hkArray<hkQsTransformf> m_modelPose;
    mutable hkArray<hkUint32> m_boneFlags;
    mutable hkBool m_modelInSync;
    mutable hkBool m_localInSync;
    mutable hkArray<hkFloat32> m_floatSlotValues;

    const hkQsTransformf& calculateBoneModelSpace(int bone) const;
    const hkQsTransformf& getBoneModelSpace(int bone) const
    {
        return !(m_boneFlags[bone] & MODEL_DIRTY) ? m_modelPose[bone] : calculateBoneModelSpace(bone);
    }
};

// src: PC_PDB_2019 0x1418bca10
void hkaPose::syncLocalSpace() const
{
    if (m_localInSync) {
        return;
    }

    const int numBones = m_skeleton->m_bones.getSize();
    for (int bone = 0; bone < numBones; ++bone) {
        if (m_boneFlags[bone] & LOCAL_DIRTY) {
            const hkQsTransformf& model = m_modelPose[bone];
            const hkInt16 parent = m_skeleton->m_parentIndices[bone];
            if (parent != -1) {
                const hkQsTransformf& parentModel = getBoneModelSpace(parent);
                setRelativeTransform(m_localPose[bone], parentModel, model);
            } else {
                m_localPose[bone] = model;
            }
            m_boneFlags[bone] &= ~LOCAL_DIRTY;
        }
    }

    m_localInSync = true;
}
}   // namespace f4m_1418bca10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418bccc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1418bccc0 {
#define HK_DISABLE_MATH_CONSTRUCTORS


extern const hkQuadFloat32 DAT_142db9e90; // 2.0f in each lane
extern const hkQuadFloat32 DAT_143828570; // 0.5f in each lane

static __forceinline hkQuadFloat32 reciprocal(const hkQuadFloat32& scale)
{
    const hkQuadFloat32 estimate = _mm_rcp_ps(scale);
    const hkQuadFloat32 scaledEstimate = _mm_mul_ps(scale, estimate);
    const hkQuadFloat32 correction = _mm_sub_ps(DAT_142db9e90, scaledEstimate);
    return _mm_mul_ps(estimate, correction);
}

static __forceinline void invertTransform(hkQsTransformf& inverse, const hkQsTransformf& transform)
{
    inverse.m_translation.setRotatedInverseDir(transform.m_rotation, transform.m_translation);
    inverse.m_translation.setNeg<4>(inverse.m_translation);
    inverse.m_rotation.setInverse(transform.m_rotation);
    inverse.m_scale.m_quad = reciprocal(transform.m_scale.m_quad);
    inverse.m_scale.zeroComponent<3>();
}

static __forceinline void rotateDirection(hkVector4f& result, const hkQuaternionf& rotation, const hkVector4f& direction)
{
    const hkSimdFloat32 real = rotation.m_vec.getComponent<3>();
    const hkSimdFloat32 realTerm = real * real - hkSimdFloat32::convert(DAT_143828570);
    hkVector4f rotated;
    rotated.setMul(direction, realTerm);
    const hkSimdFloat32 imaginaryDot = rotation.getImag().dot<3>(direction);
    rotated.addMul(rotation.getImag(), imaginaryDot);
    hkVector4f cross;
    cross.setCross(rotation.getImag(), direction);
    rotated.addMul(cross, real);
    result.setAdd(rotated, rotated);
}

static __forceinline void multiplyTransforms(hkQsTransformf& result, const hkQsTransformf& a, const hkQsTransformf& b)
{
    hkVector4f extraTranslation;
    rotateDirection(extraTranslation, a.m_rotation, b.m_translation);
    result.m_translation.setAdd(a.m_translation, extraTranslation);
    result.m_rotation.setMul(a.m_rotation, b.m_rotation);
    result.m_scale.setMul(a.m_scale, b.m_scale);
}

static __forceinline void setRelativeTransform(hkQsTransformf& result, const hkQsTransformf& parent, const hkQsTransformf& child)
{
    hkQsTransformf inverse;
    invertTransform(inverse, parent);
    multiplyTransforms(result, inverse, child);
}


class hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hkaPose
{
public:
    void syncLocalSpace() const;
    void syncModelSpace() const;

private:
    enum BoneFlag { LOCAL_DIRTY = 1, MODEL_DIRTY = 2, INTERNAL_FLAG1 = 8 };

    const hkaSkeleton* m_skeleton;
    mutable hkArray<hkQsTransformf> m_localPose;
    mutable hkArray<hkQsTransformf> m_modelPose;
    mutable hkArray<hkUint32> m_boneFlags;
    mutable hkBool m_modelInSync;
    mutable hkBool m_localInSync;
    mutable hkArray<hkFloat32> m_floatSlotValues;

    const hkQsTransformf& calculateBoneModelSpace(int bone) const;
    const hkQsTransformf& getBoneModelSpace(int bone) const
    {
        return !(m_boneFlags[bone] & MODEL_DIRTY) ? m_modelPose[bone] : calculateBoneModelSpace(bone);
    }
};

// src: PC_PDB_2019 0x1418bccc0
void hkaPose::syncModelSpace() const
{
    if (m_modelInSync) {
        return;
    }
    const int numBones = m_skeleton->m_bones.getSize();
    for (int bone = 0; bone < numBones; ++bone) {
        if (m_boneFlags[bone] & MODEL_DIRTY) {
            const hkQsTransformf& local = m_localPose[bone];
            const hkInt16 parent = m_skeleton->m_parentIndices[bone];
            if (parent != -1) {
                m_modelPose[bone].setMul(m_modelPose[parent], local);
            } else {
                m_modelPose[bone] = local;
            }
            m_boneFlags[bone] &= ~MODEL_DIRTY;
        }
    }
    m_modelInSync = true;
}
}   // namespace f4m_1418bccc0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418bce80
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1418bce80 {
#define HK_DISABLE_MATH_CONSTRUCTORS
class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<hkaBone> m_bones;
};
// src: Havok 2014.1 hkaPose.h:30 (layout PC_PDB_2019); helpers hkaPose.inl:29-175, HK_FORCE_INLINE = __forceinline (hkaPose.h:97,101,230-240)
class hkaPose {
public:
  hkQsTransformf &accessBoneLocalSpace(int boneIdx);
  __forceinline const hkQsTransformf &getBoneModelSpace(int boneIdx) const;
  __forceinline const hkQsTransformf &getBoneLocalSpace(int boneIdx) const;
private:
  typedef hkUint32 hkaPoseFlag;
  const hkaSkeleton *m_skeleton;
  mutable hkArray<hkQsTransformf> m_localPose;
  mutable hkArray<hkQsTransformf> m_modelPose;
  mutable hkArray<hkaPoseFlag> m_boneFlags;
  mutable hkBool m_modelInSync;
  mutable hkBool m_localInSync;
  hkArray<float> m_floatSlotValues;
  enum {
    F_BONE_LOCAL_DIRTY = 0x1,
    F_BONE_MODEL_DIRTY = 0x2,
    F_BONE_INTERNAL_FLAG1 = 0x4
  };
  __forceinline int isFlagOn(int boneIdx, hkaPoseFlag enumToCheck) const;
  __forceinline void setFlag(int boneIdx, hkaPoseFlag enumToCheck) const;
  __forceinline void clearFlag(int boneIdx, hkaPoseFlag enumToCheck) const;
  __forceinline int isFlagOnExplicit(hkaPoseFlag flag, hkaPoseFlag enumToCheck) const;
  __forceinline void setFlagExplicit(hkaPoseFlag &flag, hkaPoseFlag enumToCheck) const;
  __forceinline void clearFlagExplicit(hkaPoseFlag &flag, hkaPoseFlag enumToCheck) const;
  __forceinline void makeAllChildrenLocalSpace(int boneIdx) const;
  const hkQsTransformf &calculateBoneModelSpace(int boneIdx) const;
};

int hkaPose::isFlagOn(int boneIdx, hkaPoseFlag enumToCheck) const {
  return m_boneFlags[boneIdx] & enumToCheck;
}
void hkaPose::setFlag(int boneIdx, hkaPoseFlag enumToCheck) const {
  m_boneFlags[boneIdx] |= enumToCheck;
}
void hkaPose::clearFlag(int boneIdx, hkaPoseFlag enumToCheck) const {
  m_boneFlags[boneIdx] &= static_cast<hkaPoseFlag>(~enumToCheck);
}
int hkaPose::isFlagOnExplicit(hkaPoseFlag flag, hkaPoseFlag enumToCheck) const {
  return flag & enumToCheck;
}
void hkaPose::setFlagExplicit(hkaPoseFlag &flag, hkaPoseFlag enumToCheck) const {
  flag |= enumToCheck;
}
void hkaPose::clearFlagExplicit(hkaPoseFlag &flag, hkaPoseFlag enumToCheck) const {
  flag &= static_cast<hkaPoseFlag>(~enumToCheck);
}

const hkQsTransformf &hkaPose::getBoneModelSpace(int boneIdx) const {
  if (!isFlagOn(boneIdx, F_BONE_MODEL_DIRTY)) {
    return m_modelPose[boneIdx];
  } else {
    return calculateBoneModelSpace(boneIdx);
  }
}

const hkQsTransformf &hkaPose::getBoneLocalSpace(int boneIdx) const {
  if (!isFlagOn(boneIdx, F_BONE_LOCAL_DIRTY)) {
    return m_localPose[boneIdx];
  } else {
    const hkQsTransformf &modelFromBone = m_modelPose[boneIdx];
    const hkInt16 parentIdx = m_skeleton->m_parentIndices[boneIdx];
    if (parentIdx != -1) {
      const hkQsTransformf &modelFromParent = getBoneModelSpace(parentIdx);
      m_localPose[boneIdx].setMulInverseMul(modelFromParent, modelFromBone);
    } else {
      m_localPose[boneIdx] = modelFromBone;
    }
    clearFlag(boneIdx, F_BONE_LOCAL_DIRTY);
    return m_localPose[boneIdx];
  }
}

void hkaPose::makeAllChildrenLocalSpace(int boneIdx) const {
  const int numBones = m_skeleton->m_bones.getSize();
  setFlag(boneIdx, F_BONE_INTERNAL_FLAG1);
  {
    for (int i = boneIdx + 1; i < numBones; ++i) {
      const hkInt16 parentId = m_skeleton->m_parentIndices[i];
      if (parentId != -1 && isFlagOn(parentId, F_BONE_INTERNAL_FLAG1)) {
        getBoneLocalSpace(i);
        setFlag(i, F_BONE_INTERNAL_FLAG1);
        m_modelInSync = false;
      }
    }
  }
  {
    for (int i = boneIdx + 1; i < numBones; ++i) {
      hkaPoseFlag f = m_boneFlags[i];
      if (isFlagOnExplicit(f, F_BONE_INTERNAL_FLAG1)) {
        setFlagExplicit(f, F_BONE_MODEL_DIRTY);
        clearFlagExplicit(f, F_BONE_INTERNAL_FLAG1);
        m_boneFlags[i] = f;
      }
    }
  }
}

// src: PC_PDB_2019 0x1418bce80 (hkaPose.cpp); body per the Havok 2014 prebuilt hkaAnimation release object
hkQsTransformf &hkaPose::accessBoneLocalSpace(int boneIdx) {
  makeAllChildrenLocalSpace(boneIdx);
  getBoneLocalSpace(boneIdx);
  m_boneFlags[boneIdx] = F_BONE_MODEL_DIRTY;
  m_modelInSync = false;
  return m_localPose[boneIdx];
}
}   // namespace f4m_1418bce80
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
