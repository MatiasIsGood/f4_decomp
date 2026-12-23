// src/f4staging/f4blk_141ee0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ee7330
namespace f4m_141ee7330 {
class hkMemoryAllocator
{
public:
    virtual void Slot0();
};

extern hkMemoryAllocator DAT_14382a4d0;

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* arrayPtr, int elementSize);
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    void addReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected + 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class hkbJigglerGroup : public hkReferencedObject
{
};

struct hkArrayJiggler
{
    hkbJigglerGroup** m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbJigglerModifier
{
public:
    void addJigglerGroup(hkbJigglerGroup* jigglerGroup);

    char pad[0x58];
    hkArrayJiggler m_jigglerGroups;
};

// src: PC_PDB_2019 0x141ee7330
void hkbJigglerModifier::addJigglerGroup(hkbJigglerGroup* jigglerGroup)
{
    hkArrayJiggler& a = m_jigglerGroups;
    if (a.m_size == (a.m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, &a, 8);
    a.m_data[a.m_size] = jigglerGroup;
    a.m_size++;
    jigglerGroup->addReference();
}
}   // namespace f4m_141ee7330

// @f4 0x141ee73b0
namespace f4m_141ee73b0 {
class hkaSkeleton;
class hkaPose {
public:
  enum BoneFlag { LOCAL_DIRTY = 1, MODEL_DIRTY = 2 };
  const hkaSkeleton *m_skeleton;
  mutable hkArray<hkQsTransformf> m_localPose, m_modelPose;
  mutable hkArray<unsigned> m_boneFlags;
  const hkQsTransformf &getBoneModelSpace(int bone) const {
    return !(m_boneFlags[bone] & MODEL_DIRTY) ? m_modelPose[bone] : calculateBoneModelSpace(bone);
  }

private:
  const hkQsTransformf &calculateBoneModelSpace(int bone) const;
};

class hkbBoneIndexArray {
public:
  char m_pad[0x30];
  hkArray<hkInt16> m_boneIndices;
};

class hkbJigglerGroup {
public:
  char m_pad[0x30];
  hkbBoneIndexArray *m_boneIndices;
};

class hkbGeneratorOutput {
public:
  enum { TRACK_WORLD_FROM_MODEL = 0, TRACK_POSE = 2 };
  enum { TRACK_FLAG_SPARSE = 1 << 4 };
  struct TrackHeader {
    hkInt16 m_capacity;
    hkInt16 m_numData;
    hkInt16 m_dataOffset;
    hkInt16 m_elementSizeBytes;
    hkReal m_onFraction;
    hkInt8 m_flags;
    hkInt8 m_type;
  };
  struct Tracks {
    hkInt32 m_numBytes;
    hkInt32 m_numTracks;
    hkInt8 m_unused[8];
    TrackHeader m_trackHeaders[1];
  };
  bool trackExists(int trackId) const { return m_tracks->m_numTracks > trackId; }
  const TrackHeader &getTrackHeader(int trackId) const { return m_tracks->m_trackHeaders[trackId]; }
  __forceinline int getNumPoseLocal() const {
    return (trackExists(TRACK_POSE) && ((~((unsigned)getTrackHeader(TRACK_POSE).m_flags >> 4)) & 1))
               ? getTrackHeader(TRACK_POSE).m_numData
               : 0;
  }
  const hkQsTransformf &getWorldFromModel() const {
    return *reinterpret_cast<const hkQsTransformf *>(reinterpret_cast<const char *>(m_tracks) +
                                                     m_tracks->m_trackHeaders[TRACK_WORLD_FROM_MODEL].m_dataOffset);
  }
  Tracks *m_tracks;
};

class hkbJigglerModifier {
public:
  char m_pad0[0x58];
  hkArray<hkbJigglerGroup *> m_jigglerGroups;
  hkBool m_jiggleCoordinates;
  char m_pad1[0x80 - 0x69];
  hkArray<hkVector4f> m_currentPositions;
  float m_timeStep;
  hkBool m_initNextModify;

private:
  void initialize(const hkaPose &pose, const hkbGeneratorOutput &inOut);
};

// src: PC_PDB_2019 0x141ee73b0
void hkbJigglerModifier::initialize(const hkaPose &pose, const hkbGeneratorOutput &inOut) {
  bool initNext = false;
  int index = 0;
  for (int g = 0; g < m_jigglerGroups.getSize(); ++g) {
    const hkbJigglerGroup &group = *m_jigglerGroups[g];
    const int numBones = group.m_boneIndices ? group.m_boneIndices->m_boneIndices.getSize() : 0;
    for (int i = 0; i < numBones; ++i) {
      const hkInt16 boneIndex = group.m_boneIndices->m_boneIndices[i];
      if (boneIndex < 0 || boneIndex >= inOut.getNumPoseLocal()) {
        initNext = true;
      } else {
        if (!m_jiggleCoordinates) {
          const hkQsTransformf &modelFromBone = pose.getBoneModelSpace(boneIndex);
          m_currentPositions[index].setTransformedPos(inOut.getWorldFromModel(), modelFromBone.m_translation);
        } else {
          const hkQsTransformf &modelFromBone = pose.getBoneModelSpace(boneIndex);
          m_currentPositions[index] = modelFromBone.m_translation;
        }
      }
      ++index;
    }
  }
  m_initNextModify = initNext;
  m_timeStep = 0.0f;
}
}   // namespace f4m_141ee73b0

// @f4 0x141ee7590
#pragma push_macro("g_vectorfConstants")
namespace f4m_141ee7590 {
#define g_vectorfConstants DAT_143828450

class hkbJigglerGroup
{
public:
    char groupProperties[0x38];
    float m_mass;
    float m_stiffness;
    float m_damping;
};

class hkbJigglerModifier
{
    char pad[0x90];
    float m_timeStep;
    void jiggleBone(
        const hkVector4f& desiredPositionWS,
        const hkbJigglerGroup& jigglerGroup,
        hkVector4f& currentVelocityWS,
        hkVector4f& currentPositionWS);
};

// src: PC_PDB_2019 0x141ee7590
void hkbJigglerModifier::jiggleBone(
    const hkVector4f& desiredPositionWS,
    const hkbJigglerGroup& jigglerGroup,
    hkVector4f& currentVelocityWS,
    hkVector4f& currentPositionWS)
{
    const float timeStepSq = m_timeStep * m_timeStep;
    hkVector4f force;
    force.setSub(currentPositionWS, desiredPositionWS);
    hkVector4f vk;
    vk.setAll(-jigglerGroup.m_stiffness);
    force.mul(vk);
    hkVector4f vd;
    vd.setAll(-jigglerGroup.m_damping);
    force.addMul(vd, currentVelocityWS);
    hkVector4f vdt;
    vdt.setAll(m_timeStep);
    force.mul(vdt);
    hkVector4f vkdt2;
    vkdt2.setAll(jigglerGroup.m_stiffness * timeStepSq);
    force.subMul(vkdt2, currentVelocityWS);
    hkVector4f vinv;
    vinv.setAll(1.0f / (jigglerGroup.m_mass + jigglerGroup.m_damping * m_timeStep + jigglerGroup.m_stiffness * timeStepSq));
    force.mul(vinv);
    currentVelocityWS.add(force);
    hkVector4f vt;
    vt.setAll(m_timeStep);
    currentPositionWS.addMul(vt, currentVelocityWS);
}
}   // namespace f4m_141ee7590
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141ee7660
namespace f4m_141ee7660 {
class hkbBindable : public hkReferencedObject
{
public:
	uint64_t uiUnknown10;   // meaning unknown
	uint64_t uiUnknown18;   // meaning unknown
	uint64_t uiUnknown20;   // meaning unknown
	uint64_t uiUnknown28;   // meaning unknown
};

class hkbBoneIndexArray;

class hkbJigglerGroup : public hkbBindable
{
public:
	hkRefPtr<hkbBoneIndexArray> m_boneIndices;   // +0x30
	float m_mass;                                // +0x38
	float m_stiffness;                           // +0x3C
	float m_damping;                             // +0x40
	float m_maxElongation;                       // +0x44
	float m_maxCompression;                      // +0x48
	hkBool m_propagateToChildren;                // +0x4C
	hkBool m_affectSiblings;                     // +0x4D
	hkBool m_rotateBonesForSkinning;             // +0x4E
};

class hkbJigglerModifier
{
private:
	void preserveBoneLength(float nativeBoneLength, const hkVector4f& positionOfParentWS,
	                        const hkbJigglerGroup& jigglerGroup, hkVector4f& positionOfChildWS);
};

// src: PC_PDB_2019 0x141ee7660
void hkbJigglerModifier::preserveBoneLength(float nativeBoneLength, const hkVector4f& positionOfParentWS,
                                            const hkbJigglerGroup& jigglerGroup, hkVector4f& positionOfChildWS)
{
	// keep the bone between its compressed and elongated lengths
	const float minLength = nativeBoneLength * (1.0f - jigglerGroup.m_maxCompression);
	const float maxLength = nativeBoneLength * (1.0f + jigglerGroup.m_maxElongation);

	hkVector4f bone;
	bone.setSub(positionOfChildWS, positionOfParentWS);

	const float length = hkMath::clamp(bone.length<3>().getReal(), minLength, maxLength);

	bone.normalize<3>();
	positionOfChildWS.setAddMul(positionOfParentWS, bone, length);
}
}   // namespace f4m_141ee7660

// @f4 0x141ee77c0
namespace f4m_141ee77c0 {
class hkbJigglerGroup;
class hkbJigglerModifier {
    void computeJiggleBoneOrientation(const hkQsTransformf&, const hkQsTransformf&,
        const hkQsTransformf&, const hkQsTransformf&, hkQuaternionf&);
    void computeJiggleBoneTransform(const hkQsTransformf&, const hkbJigglerGroup&,
        const hkQuaternionf&, const hkQsTransformf*, const hkQsTransformf*, hkQsTransformf&);
};

// src: PC_PDB_2019 0x141ee77c0
void hkbJigglerModifier::computeJiggleBoneTransform(const hkQsTransformf& worldFromModel,
    const hkbJigglerGroup& jigglerGroup, const hkQuaternionf& rotationWS,
    const hkQsTransformf* actualChildModelFromBone, const hkQsTransformf* desiredChildModelFromBone,
    hkQsTransformf& modelFromBone) {
    hkQsTransformf worldFromBone;
    worldFromBone.setMul(worldFromModel, modelFromBone);
    hkQuaternionf newWorldFromBoneOrientation;
    computeJiggleBoneOrientation(worldFromModel, worldFromBone, *actualChildModelFromBone,
        *desiredChildModelFromBone, newWorldFromBoneOrientation);

    hkQsTransformf inverse;
    inverse.m_translation.setRotatedInverseDir(worldFromModel.m_rotation, worldFromModel.m_translation);
    inverse.m_translation.setNeg<4>(inverse.m_translation);

    worldFromBone.setRotation(newWorldFromBoneOrientation);
    const hkVector4f scaleWS = worldFromBone.m_scale;
    inverse.m_rotation.setInverse(worldFromModel.m_rotation);
    inverse.m_scale.setReciprocal(worldFromModel.m_scale);
    inverse.m_scale.zeroComponent<3>();

    hkVector4f offset;
    offset._setRotatedDir(inverse.m_rotation, worldFromBone.m_translation);
    modelFromBone.m_translation.setAdd(inverse.m_translation, offset);
    hkQuaternionf modelRotation;
    modelRotation.setMul(inverse.m_rotation, worldFromBone.m_rotation);
    hkVector4f modelScale;
    modelScale.setMul(inverse.m_scale, scaleWS);
    modelFromBone.m_rotation = modelRotation;
    modelFromBone.m_scale = modelScale;
}
}   // namespace f4m_141ee77c0

// @f4 0x141ee7a80
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141ee7a80 {
#define hkSse_floatTwo DAT_142db9e90
#define g_vectorfConstants DAT_143828450

class hkbJigglerGroup {
public:
    char groupProperties[0x4c];
    hkBool m_propagateToChildren;
};
class hkbJigglerModifier {
    void computeJiggleBoneTransformIgnoreSiblings(const hkQsTransformf& worldFromModel, const hkbJigglerGroup& jigglerGroup,
                                                   const hkQuaternionf& rotationWS, bool hasChildBones,
                                                   hkQsTransformf& modelFromBone, bool& propagetOrNot);
};

// src: PC_PDB_2019 0x141ee7a80
void hkbJigglerModifier::computeJiggleBoneTransformIgnoreSiblings(const hkQsTransformf& worldFromModel,
    const hkbJigglerGroup& jigglerGroup, const hkQuaternionf& rotationWS, bool hasChildBones,
    hkQsTransformf& modelFromBone, bool& propagetOrNot) {
    hkQsTransformf worldFromBone;
    worldFromBone.setMul(worldFromModel, modelFromBone);
    if (!jigglerGroup.m_propagateToChildren && !hasChildBones) {
        worldFromBone.m_rotation.setMul(rotationWS, worldFromBone.m_rotation);
        propagetOrNot = false;
    } else {
        worldFromBone.m_rotation.setMul(rotationWS, worldFromBone.m_rotation);
        propagetOrNot = true;
    }
    modelFromBone.setMulInverseMul(worldFromModel, worldFromBone);
}
}   // namespace f4m_141ee7a80
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141ee7db0
#pragma push_macro("g_vectorfConstants")
namespace f4m_141ee7db0 {
#define g_vectorfConstants DAT_143828450

class hkbJigglerModifier {
    void computeRotation(const hkVector4f&, const hkVector4f&, const hkVector4f&, hkQuaternionf&);
    void computeJiggleBoneOrientation(const hkQsTransformf&, const hkQsTransformf&, const hkQsTransformf&,
                                      const hkQsTransformf&, hkQuaternionf&);
};

// src: PC_PDB_2019 0x141ee7db0
void hkbJigglerModifier::computeJiggleBoneOrientation(const hkQsTransformf& modelFromParent, const hkQsTransformf& modelFromBone,
    const hkQsTransformf& initialChild, const hkQsTransformf& jiggleChild, hkQuaternionf& orientation) {
    hkQsTransformf initialModel, jiggleModel;
    initialModel.setMul(modelFromParent, initialChild);
    jiggleModel.setMul(modelFromParent, jiggleChild);
    hkQuaternionf delta;
    computeRotation(modelFromBone.m_translation, initialModel.m_translation, jiggleModel.m_translation, delta);
    orientation.setMul(delta, modelFromBone.m_rotation);
}
}   // namespace f4m_141ee7db0
#pragma pop_macro("g_vectorfConstants")
