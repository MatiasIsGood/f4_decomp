// src/f4staging/f4blk_1418c0000_0_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418c0970
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1418c0970 {
#define HK_DISABLE_MATH_CONSTRUCTORS
class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<hkaBone> m_bones;
};
class hkaPose {
  enum BoneFlag { LocalDirty = 1, ModelDirty = 2, Descendant = 4 };
  const hkaSkeleton *m_skeleton;
  mutable hkArray<hkQsTransformf> m_localPose, m_modelPose;
  mutable hkArray<unsigned> m_boneFlags;
  mutable hkBool m_modelInSync, m_localInSync;
  hkArray<float> m_floatSlotValues;
  const hkQsTransformf &calculateBoneModelSpace(int) const;
  // src: Havok 2014.1 hkaPose.inl:86; __forceinline = HK_FORCE_INLINE hkaPose.h:101
  __forceinline const hkQsTransformf &getBoneModelSpace(int boneIdx) const {
    if (!(m_boneFlags[boneIdx] & ModelDirty))
      return m_modelPose[boneIdx];
    return calculateBoneModelSpace(boneIdx);
  }
  // src: Havok 2014.1 hkaPose.inl:99; __forceinline = HK_FORCE_INLINE hkaPose.h:97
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
  // src: Havok 2014.1 hkaPose.inl:134; __forceinline = HK_FORCE_INLINE hkaPose.h:240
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
  // src: Havok 2014.1 hkaPose.inl:172; __forceinline = HK_FORCE_INLINE hkaPose.h:241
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
  void setBoneModelSpace(int boneIdx, const hkQsTransformf &boneModel, PropagateOrNot propagateOrNot);
};
// src: PC_PDB_2019 0x1418c0970; Havok 2014.1 hkaPose.inl:205
void hkaPose::setBoneModelSpace(int boneIdx, const hkQsTransformf &boneModel, PropagateOrNot propagateOrNot) {
  if (!propagateOrNot)
    makeFirstChildrenModelSpace(boneIdx);
  else
    makeAllChildrenLocalSpace(boneIdx);
  m_modelPose[boneIdx] = boneModel;
  m_boneFlags[boneIdx] = LocalDirty;
  m_localInSync = false;
}

}   // namespace f4m_1418c0970
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
