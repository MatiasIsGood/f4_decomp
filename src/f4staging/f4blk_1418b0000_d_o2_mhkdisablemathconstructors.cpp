// src/f4staging/f4blk_1418b0000_d_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418bd380
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1418bd380 {
#define HK_DISABLE_MATH_CONSTRUCTORS
class hkaBone;
// src: RTTI class name and sibling pose layout.
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<hkaBone> m_bones;
};
// src: PC_PDB_2019 0x1418bd380
class hkaPose {
  enum BoneFlag { LocalDirty = 1, ModelDirty = 2, Descendant = 4 };
  const hkaSkeleton *m_skeleton;
  mutable hkArray<hkQsTransformf> m_localPose, m_modelPose;
  mutable hkArray<unsigned> m_boneFlags;
  mutable hkBool m_modelInSync, m_localInSync;
  hkArray<float> m_floatSlotValues;
  // src: PC_PDB_2019 0x1418bdd50
  const hkQsTransformf &calculateBoneModelSpace(int boneIdx) const;
  // src: Havok 2014.1 hkaPose.inl:86
  __forceinline const hkQsTransformf &getBoneModelSpace(int boneIdx) const {
    if (!(m_boneFlags[boneIdx] & ModelDirty))
      return m_modelPose[boneIdx];
    return calculateBoneModelSpace(boneIdx);
  }
  // src: Havok 2014.1 hkaPose.inl:99
  __forceinline const hkQsTransformf &getBoneLocalSpace(int boneIdx) const {
    if (!(m_boneFlags[boneIdx] & LocalDirty))
      return m_localPose[boneIdx];
    const hkQsTransformf &modelFromBone = m_modelPose[boneIdx];
    const short parentIdx = m_skeleton->m_parentIndices[boneIdx];
    if (parentIdx != -1) {
      const hkQsTransformf &modelFromParent = getBoneModelSpace(parentIdx);
      m_localPose[boneIdx].setMulInverseMul(modelFromParent, modelFromBone);
    } else {
      m_localPose[boneIdx] = modelFromBone;
    }
    m_boneFlags[boneIdx] &= ~unsigned(LocalDirty);
    return m_localPose[boneIdx];
  }
  // src: Havok 2014.1 hkaPose.inl:134
  __forceinline void makeAllChildrenLocalSpace(int boneIdx) const {
    const int numBones = m_skeleton->m_bones.getSize();
    m_boneFlags[boneIdx] |= Descendant;
    for (int i = boneIdx + 1; i < numBones; ++i) {
      const short parentId = m_skeleton->m_parentIndices[i];
      if (parentId != -1 && (m_boneFlags[parentId] & Descendant)) {
        getBoneLocalSpace(i);
        m_boneFlags[i] |= Descendant;
        m_modelInSync = false;
      }
    }
    for (int i = boneIdx + 1; i < numBones; ++i) {
      unsigned f = m_boneFlags[i];
      if (f & Descendant) {
        f |= ModelDirty;
        f &= ~unsigned(Descendant);
        m_boneFlags[i] = f;
      }
    }
  }
  // src: Havok 2014.1 hkaPose.inl:172
  __forceinline void makeFirstChildrenModelSpace(int boneIdx) const {
    const int numBones = m_skeleton->m_bones.getSize();
    for (int i = boneIdx + 1; i < numBones; ++i) {
      const short parentId = m_skeleton->m_parentIndices[i];
      if (parentId == boneIdx) {
        getBoneModelSpace(i);
        m_boneFlags[i] = LocalDirty;
        m_localInSync = false;
      }
    }
  }

public:
  enum PropagateOrNot { DONT_PROPAGATE, PROPAGATE };
  hkQsTransformf &accessBoneModelSpace(int boneIdx, PropagateOrNot propagateOrNot);
};
// src: PC_PDB_2019 0x1418bd380
hkQsTransformf &hkaPose::accessBoneModelSpace(int boneIdx, PropagateOrNot propagateOrNot) {
  if (!propagateOrNot)
    makeFirstChildrenModelSpace(boneIdx);
  else
    makeAllChildrenLocalSpace(boneIdx);
  getBoneModelSpace(boneIdx);
  m_boneFlags[boneIdx] = LocalDirty;
  m_localInSync = false;
  return m_modelPose[boneIdx];
}
}   // namespace f4m_1418bd380
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418bdd50
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1418bdd50 {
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

// src: PC_PDB_2019 0x1418bdd50
const hkQsTransformf& hkaPose::calculateBoneModelSpace(int theBoneIdx) const
{
    int rootIdx = theBoneIdx;
    while (m_boneFlags[rootIdx] & MODEL_DIRTY) {
        const hkInt16 parentIdx = m_skeleton->m_parentIndices[rootIdx];
        if (parentIdx == -1) {
            m_modelPose[rootIdx] = m_localPose[rootIdx];
            m_boneFlags[rootIdx] &= ~MODEL_DIRTY;
            break;
        }
        m_boneFlags[rootIdx] |= INTERNAL_FLAG1;
        rootIdx = parentIdx;
    }
    for (int bone = rootIdx + 1; bone <= theBoneIdx; ++bone) {
        if (m_boneFlags[bone] & INTERNAL_FLAG1) {
            const hkInt16 parentIdx = m_skeleton->m_parentIndices[bone];
            m_modelPose[bone].setMul(m_modelPose[parentIdx], m_localPose[bone]);
            m_boneFlags[bone] &= ~(MODEL_DIRTY | INTERNAL_FLAG1);
        }
    }
    return m_modelPose[theBoneIdx];
}
}   // namespace f4m_1418bdd50
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
