// src/f4staging/f4blk_141a80000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a80400
#pragma push_macro("s_alloc")
namespace f4m_141a80400 {
#define s_alloc DAT_14382a4d0
#undef s_alloc

class hkbAnimationBindingSet;
class hkbGeneratorOutput;
class hkbCharacter;
class hkbBehaviorGraph;
class hkbWorld;
class hkbCharacterStringData;
class hkbHandIkDriverInfo;
// src: PC_PDB_2019 hkbHandIkTransforms
struct hkbHandIkTransforms
{
    hkQsTransformf m_shoulderTransform;
    hkQsTransformf m_shoulderSiblingTransform;
    hkQsTransformf m_elbowTransform;
    hkQsTransformf m_elbowSiblingTransform;
    hkQsTransformf m_wristTransform;
};
class hkbBlendCurveUtils
{
  public:
    enum BlendCurve : int;
};
// src: PC_PDB_2019 hkbHandIkDriverInfo
class hkbHandIkDriverInfo : public hkReferencedObject
{
  public:
    struct Hand
    {
        hkVector4f m_elbowAxisLS;
        hkVector4f m_backHandNormalLS;
        hkVector4f m_handOffsetLS;
        hkQuaternionf m_handOrienationOffsetLS;
        float m_maxElbowAngleDegrees, m_minElbowAngleDegrees;
        short m_shoulderIndex, m_shoulderSiblingIndex, m_elbowIndex, m_elbowSiblingIndex, m_wristIndex;
        hkBool m_enforceEndPosition, m_enforceEndRotation;
        hkStringPtr m_localFrameName;
    };
    virtual ~hkbHandIkDriverInfo();
    hkArray<Hand> m_hands;
    hkEnum<hkbBlendCurveUtils::BlendCurve, hkInt8> m_fadeInOutCurve;
};
// src: PC_PDB_2019 hkaSkeleton
class hkaSkeleton : public hkReferencedObject
{
  public:
    struct LocalFrameOnBone;
    struct Partition;
    virtual ~hkaSkeleton();
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<struct hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    hkArray<LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};
// src: PC_PDB_2019 hkbGeneratorOutput
class hkbGeneratorOutput
{
  public:
    enum TrackFlags : int;
    enum TrackTypes : int;
    struct TrackHeader
    {
        short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
        float m_onFraction;
        hkFlags<TrackFlags, hkInt8> m_flags;
        hkEnum<TrackTypes, hkInt8> m_type;
    };
    struct TrackMasterHeader
    {
        int m_numBytes, m_numTracks;
        char m_unused[8];
    };
    struct Tracks
    {
        TrackMasterHeader m_masterHeader;
        TrackHeader m_trackHeaders[1];
    };
    Tracks *m_tracks;
    bool m_deleteTracks;
    __forceinline int getNumData(int trackId) const
    {
        if (m_tracks->m_masterHeader.m_numTracks > trackId)
        {
            if (!m_tracks->m_trackHeaders[trackId].m_flags.anyIsSet(16))
                return m_tracks->m_trackHeaders[trackId].m_numData;
        }
        return 0;
    }
    __forceinline int getNumBoneTransforms() const
    {
        return getNumData(2);
    }
    __forceinline const hkQsTransformf *getPoseLocal() const
    {
        return reinterpret_cast<const hkQsTransformf *>(
            hkAddByteOffsetConst(m_tracks, m_tracks->m_trackHeaders[2].m_dataOffset));
    }
    __forceinline const hkQsTransformf &getWorldFromModel() const
    {
        return *reinterpret_cast<const hkQsTransformf *>(
            hkAddByteOffsetConst(m_tracks, m_tracks->m_trackHeaders[0].m_dataOffset));
    }
};
// src: PC_PDB_2019 hkbShapeSetup
struct hkbShapeSetup
{
  public:
    enum Type : int;
    float m_capsuleHeight;
    float m_capsuleRadius;
    hkStringPtr m_fileName;
    hkEnum<Type, hkInt8> m_type;
};
// src: PC_PDB_2019 hkbRigidBodySetup
struct hkbRigidBodySetup
{
  public:
    enum Type : int;
    unsigned int m_collisionFilterInfo;
    hkEnum<Type, hkInt8> m_type;
    hkbShapeSetup m_shapeSetup;
};
// src: PC_PDB_2019 hkbCharacterControllerSetup
struct hkbCharacterControllerSetup
{
  public:
    hkbRigidBodySetup m_rigidBodySetup;
    hkRefPtr<hkReferencedObject> m_controllerCinfo;
};
// src: PC_PDB_2019 hkbCharacterData
class hkbCharacterData : public hkReferencedObject
{
  public:
    virtual ~hkbCharacterData();
    hkbCharacterControllerSetup m_characterControllerSetup;
    hkVector4f m_modelUpMS;
    hkVector4f m_modelForwardMS;
    hkVector4f m_modelRightMS;
    hkArray<struct hkbVariableInfo> m_characterPropertyInfos;
    hkArray<int> m_numBonesPerLod;
    hkRefPtr<class hkbVariableValueSet> m_characterPropertyValues;
    hkRefPtr<class hkbFootIkDriverInfo> m_footIkDriverInfo;
    hkRefPtr<class hkbHandIkDriverInfo> m_handIkDriverInfo;
    hkRefPtr<hkReferencedObject> m_aiControlDriverInfo;
    hkRefPtr<hkbCharacterStringData> m_stringData;
    hkRefPtr<class hkbMirroredSkeletonInfo> m_mirroredSkeletonInfo;
    hkArray<short> m_boneAttachmentBoneIndices;
    hkArray<hkMatrix4f> m_boneAttachmentTransforms;
    float m_scale;
    short m_numHands;
    short m_numFloatSlots;
};
// src: PC_PDB_2019 hkbCharacterSetup
class hkbCharacterSetup : public hkReferencedObject
{
  public:
    virtual ~hkbCharacterSetup();
    hkArray<hkRefPtr<const class hkaSkeletonMapper>> m_retargetingSkeletonMappers;
    hkRefPtr<const class hkaSkeleton> m_animationSkeleton;
    hkRefPtr<const hkaSkeletonMapper> m_ragdollToAnimationSkeletonMapper;
    hkRefPtr<const hkaSkeletonMapper> m_animationToRagdollSkeletonMapper;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    hkRefPtr<hkbCharacterData> m_data;
    hkRefPtr<const hkaSkeleton> m_unscaledAnimationSkeleton;
    hkRefPtr<class hkaMirroredSkeleton> m_mirroredSkeleton;
    hkRefPtr<class hkbSymbolIdMap> m_characterPropertyIdMap;
    class hkCriticalSection *m_criticalSection;
};
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkbProjectData;
class hkbAnimationBindingSet;
class hkbSpatialQueryInterface;
class hkaBoneAttachment;
class hkbEventQueue;
class hkbProjectAssetManager;
// src: PC_PDB_2019 hkbCharacter
class hkbCharacter : public hkReferencedObject
{
  public:
    virtual ~hkbCharacter();
    hkArray<hkbCharacter *, hkContainerHeapAllocator> m_nearbyCharacters;
    unsigned __int64 m_userData;
    short m_currentLod;
    short m_numTracksInLod;
    hkbGeneratorOutput *m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;
    hkRefPtr<hkbDockingDriver> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
    hkRefPtr<hkbProjectData> m_projectData;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    hkbSpatialQueryInterface *m_spatialQueryInterface;
    hkbWorld *m_world;
    hkArray<hkaBoneAttachment *, hkContainerHeapAllocator> m_boneAttachments;
    hkbEventQueue *m_eventQueue;
    void *m_characterLuaState;
    hkbProjectAssetManager *m_assetManager;
    int m_capabilities;
    int m_effectiveCapabilities;
};
class hkaSkeletonUtils
{
  public:
    static void transformLocalPoseToModelPose(int, const short *, const hkQsTransformf *__restrict,
                                              hkQsTransformf *__restrict);
    static void transformLocalPoseToWorldPose(int, const short *, const hkQsTransformf &,
                                              const hkQsTransformf *__restrict, hkQsTransformf *__restrict);
};
// src: PC_PDB_2019 hkbBehaviorQueryUtils
class hkbBehaviorQueryUtils
{
  public:
    enum CoordinateSpace
    {
        LOCAL_SPACE,
        MODEL_SPACE,
        WORLD_SPACE
    };
    static int getHandIkTransforms(const hkbCharacter *character,
                                   hkArray<hkbHandIkTransforms> &handIndexToTransformsOut,
                                   CoordinateSpace coordinateSpace);
};
static_assert(sizeof(hkbCharacter) == 216, "character layout");
static_assert(sizeof(hkbCharacterSetup) == 104, "character setup layout");
static_assert(sizeof(hkbCharacterData) == 240, "character data layout");
static_assert(sizeof(hkaSkeleton) == 136, "skeleton layout");
static_assert(sizeof(hkbHandIkTransforms) == 240, "hand transforms layout");
static_assert(sizeof(hkbHandIkDriverInfo::Hand) == 96, "hand layout");
static_assert(sizeof(hkbHandIkDriverInfo) == 40, "hand driver info layout");
static_assert(sizeof(hkbGeneratorOutput) == 16, "generator output layout");
static_assert(sizeof(hkbGeneratorOutput::Tracks) == 32, "tracks layout");
static __forceinline void getBoneTransform(const hkbGeneratorOutput &output, const hkQsTransformf *pose,
                                           short boneIndex, hkQsTransformf &transform)
{
    if (boneIndex >= 0 && boneIndex < output.getNumBoneTransforms())
    {
        const hkQsTransformf &source = pose[boneIndex];
        transform = source;
    }
    else
        transform.setZero();
}
// src: PC_PDB_2019 0x141a80400
int hkbBehaviorQueryUtils::getHandIkTransforms(const hkbCharacter *character,
                                               hkArray<hkbHandIkTransforms> &handIndexToTransformsOut,
                                               CoordinateSpace coordinateSpace)
{
    handIndexToTransformsOut.clear();
    if (character)
    {
        const hkbGeneratorOutput *output = character->m_generatorOutput;
        if (output && character->m_setup && character->m_setup->m_data)
        {
            const hkbHandIkDriverInfo *info = character->m_setup->m_data->m_handIkDriverInfo;
            if (info)
            {
                const hkaSkeleton *skeleton = character->m_setup->m_animationSkeleton;
                if (skeleton)
                {
                    handIndexToTransformsOut.reserve(info->m_hands.getSize());
                    const hkQsTransformf *pose = 0;
                    hkArray<hkQsTransformf> convertedPose(
                        coordinateSpace != LOCAL_SPACE ? output->getNumBoneTransforms() : 0);
                    switch (coordinateSpace)
                    {
                    case LOCAL_SPACE:
                        pose = output->getPoseLocal();
                        break;
                    case MODEL_SPACE: {
                        const hkQsTransformf *localPose = output->getPoseLocal();
                        hkaSkeletonUtils::transformLocalPoseToModelPose(output->getNumBoneTransforms(),
                                                                        skeleton->m_parentIndices.begin(), localPose,
                                                                        convertedPose.begin());
                        pose = convertedPose.begin();
                        break;
                    }
                    case WORLD_SPACE: {
                        const hkQsTransformf *localPose = output->getPoseLocal();
                        const hkQsTransformf &worldFromModel = output->getWorldFromModel();
                        hkaSkeletonUtils::transformLocalPoseToWorldPose(
                            output->getNumBoneTransforms(), skeleton->m_parentIndices.begin(), worldFromModel,
                            localPose, convertedPose.begin());
                        pose = convertedPose.begin();
                        break;
                    }
                    }
                    for (int i = 0; i < info->m_hands.getSize(); ++i)
                    {
                        const hkbHandIkDriverInfo::Hand &hand = info->m_hands[i];
                        hkbHandIkTransforms &transforms = handIndexToTransformsOut.expandOne();
                        getBoneTransform(*output, pose, hand.m_shoulderIndex, transforms.m_shoulderTransform);
                        getBoneTransform(*output, pose, hand.m_shoulderSiblingIndex,
                                         transforms.m_shoulderSiblingTransform);
                        getBoneTransform(*output, pose, hand.m_elbowIndex, transforms.m_elbowTransform);
                        getBoneTransform(*output, pose, hand.m_elbowSiblingIndex, transforms.m_elbowSiblingTransform);
                        getBoneTransform(*output, pose, hand.m_wristIndex, transforms.m_wristTransform);
                    }
                }
            }
        }
    }
    return handIndexToTransformsOut.getSize();
}
}   // namespace f4m_141a80400
#pragma pop_macro("s_alloc")

// @f4 0x141a808b0
namespace f4m_141a808b0 {
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
};
class hkbFootIkDriverInfo : public hkReferencedObject {
public:
  struct Leg {
    hkVector4f m_kneeAxisLS, m_footEndLS;
    float m_footPlantedAnkleHeightMS, m_footRaisedAnkleHeightMS,
        m_maxAnkleHeightMS, m_minAnkleHeightMS, m_maxKneeAngleDegrees,
        m_minKneeAngleDegrees, m_maxAnkleAngleDegrees;
    short m_hipIndex, m_hipSiblingIndex, m_kneeIndex, m_kneeSiblingIndex,
        m_ankleIndex;
  };
  hkArray<Leg> m_legs;
};
class hkbCharacterData : public hkReferencedObject {
public:
  char m_characterProperties[136];
  hkbFootIkDriverInfo *m_footIkDriverInfo;
};
class hkbCharacterSetup : public hkReferencedObject {
public:
  hkArray<void *> m_retargetingSkeletonMappers;
  hkaSkeleton *m_animationSkeleton;
  void *m_ragdollToAnimationSkeletonMapper, *m_animationToRagdollSkeletonMapper,
      *m_animationBindingSet;
  hkbCharacterData *m_data;
};
class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    unsigned char m_flags, m_type;
    short m_unused;
  };
  struct Tracks {
    int m_numBytes, m_numTracks, m_unused[2];
    TrackHeader m_trackHeaders[1];
  };
  Tracks *m_tracks;
  bool isValid(int i) const { return m_tracks->m_numTracks > i && !(m_tracks->m_trackHeaders[i].m_flags & 16); }
  int getNumData(int i) const { return m_tracks->m_trackHeaders[i].m_numData; }
  int getNumPoseLocal() const {
    int n = isValid(2) ? getNumData(2) : 0;
    return n;
  }
  const hkQsTransformf *track(int index) const {
    return reinterpret_cast<const hkQsTransformf *>(
        reinterpret_cast<const char *>(m_tracks) +
        m_tracks->m_trackHeaders[index].m_dataOffset);
  }
};
class hkbCharacter : public hkReferencedObject {
public:
  hkArray<void *> m_nearbyCharacters;
  hkUlong m_userData;
  short m_currentLod, m_numTracksInLod;
  hkbGeneratorOutput *m_generatorOutput;
  hkStringPtr m_name;
  void *m_ragdollDriver, *m_ragdollInterface, *m_characterControllerDriver,
      *m_footIkDriver, *m_handIkDriver, *m_dockingDriver, *m_aiControlDriver;
  hkbCharacterSetup *m_setup;
};
struct hkbFootIkTransforms {
  hkQsTransformf m_hipTransform, m_kneeTransform, m_ankleTransform;
};
class hkaSkeletonUtils {
public:
  static void transformLocalPoseToModelPose(int, const short *,
                                            const hkQsTransformf *__restrict,
                                            hkQsTransformf *__restrict);
  static void transformLocalPoseToWorldPose(int, const short *,
                                            const hkQsTransformf &,
                                            const hkQsTransformf *__restrict,
                                            hkQsTransformf *__restrict);
};
class hkbBehaviorQueryUtils {
public:
  enum CoordinateSpace { LOCAL, MODEL, WORLD };
  static int getFootIkTransforms(const hkbCharacter *,
                                 hkArray<hkbFootIkTransforms> &,
                                 CoordinateSpace);
};

// src: PC_PDB_2019 0x141a808b0
int hkbBehaviorQueryUtils::getFootIkTransforms(
    const hkbCharacter *character,
    hkArray<hkbFootIkTransforms> &footIndexToTransformsOut,
    CoordinateSpace coordinateSpace) {
  footIndexToTransformsOut.clear();
  if (character && character->m_generatorOutput && character->m_setup &&
      character->m_setup->m_data) {
    const hkbGeneratorOutput *output = character->m_generatorOutput;
    const hkbFootIkDriverInfo *info =
        character->m_setup->m_data->m_footIkDriverInfo;
    if (info) {
      const hkaSkeleton *skeleton = character->m_setup->m_animationSkeleton;
      if (skeleton) {
        footIndexToTransformsOut.reserve(info->m_legs.getSize());
        const hkQsTransformf *pose = 0;
        hkArray<hkQsTransformf> converted(
            coordinateSpace != LOCAL ? output->getNumPoseLocal() : 0);
        switch (coordinateSpace) {
        case LOCAL:
          pose = output->track(2);
          break;
        case MODEL: {
          const hkQsTransformf *local = output->track(2);
          hkaSkeletonUtils::transformLocalPoseToModelPose(
              (output->m_tracks->m_numTracks > 2 &&
                       !(output->m_tracks->m_trackHeaders[2].m_flags & 16)
                   ? output->m_tracks->m_trackHeaders[2].m_numData
                   : 0),
              skeleton->m_parentIndices.begin(), local, converted.begin());
          pose = converted.begin();
          break;
        }
        case WORLD: {
          const hkQsTransformf *local = output->track(2);
          const hkQsTransformf &world = *output->track(0);
          hkaSkeletonUtils::transformLocalPoseToWorldPose(
              (output->m_tracks->m_numTracks > 2 &&
                       !(output->m_tracks->m_trackHeaders[2].m_flags & 16)
                   ? output->m_tracks->m_trackHeaders[2].m_numData
                   : 0),
              skeleton->m_parentIndices.begin(), world, local,
              converted.begin());
          pose = converted.begin();
          break;
        }
        }
        for (int i = 0; i < info->m_legs.getSize(); ++i) {
          const hkbFootIkDriverInfo::Leg &leg = info->m_legs[i];
          hkbFootIkTransforms &transforms =
              footIndexToTransformsOut.expandOne();
          if (leg.m_hipIndex >= 0 &&
              leg.m_hipIndex <
                  (output->m_tracks->m_numTracks > 2 &&
                           !(output->m_tracks->m_trackHeaders[2].m_flags & 16)
                       ? output->m_tracks->m_trackHeaders[2].m_numData
                       : 0))
            transforms.m_hipTransform = pose[leg.m_hipIndex];
          else
            transforms.m_hipTransform.setZero();
          if (leg.m_kneeIndex >= 0 &&
              leg.m_kneeIndex <
                  (output->m_tracks->m_numTracks > 2 &&
                           !(output->m_tracks->m_trackHeaders[2].m_flags & 16)
                       ? output->m_tracks->m_trackHeaders[2].m_numData
                       : 0))
            transforms.m_kneeTransform = pose[leg.m_kneeIndex];
          else
            transforms.m_kneeTransform.setZero();
          if (leg.m_ankleIndex >= 0 &&
              leg.m_ankleIndex <
                  (output->m_tracks->m_numTracks > 2 &&
                           !(output->m_tracks->m_trackHeaders[2].m_flags & 16)
                       ? output->m_tracks->m_trackHeaders[2].m_numData
                       : 0))
            transforms.m_ankleTransform = pose[leg.m_ankleIndex];
          else
            transforms.m_ankleTransform.setZero();
        }
      }
    }
  }
  return footIndexToTransformsOut.getSize();
}
}   // namespace f4m_141a808b0

// @f4 0x141a80fd0
namespace f4m_141a80fd0 {
enum hkbNodeType { NODE_TYPE_INVALID };
class hkbNode {
public:
  char m_bindings[48];
  hkUlong m_userData;
  hkStringPtr m_name;
  unsigned short m_id;
  unsigned char m_cloneState, m_type;
};
extern hkContainerTempAllocator::Allocator DAT_14382a4c8;
class hkbBehaviorGraph;
struct hkbNodeInfo {
  hkbNode *m_nodeTemplate;
  hkbNode *m_nodeClone;
  hkbBehaviorGraph *m_behavior;
};
class hkbBehaviorGraph {
public:
  char m_graphState[192];
  hkbNode *m_rootGenerator;
  void *m_data, *m_template, *m_rootGeneratorClone;
  hkArray<hkbNodeInfo *> *m_activeNodes;
};
class hkbUtils {
public:
  struct NodeBehaviorPair {
    hkbNode *m_nodeTemplate;
    hkbBehaviorGraph *m_behavior;
  };
  static void
  collectNodesLeafFirst(hkbNode *, const hkbBehaviorGraph *, int,
                        hkArray<NodeBehaviorPair, hkContainerTempAllocator> &);
};
class hkbBehaviorQueryUtils {
public:
  static int getNodesByName(const hkbBehaviorGraph *, const char *,
                            hkArray<hkbUtils::NodeBehaviorPair> &, hkbNodeType,
                            int);
};
// src: PC_PDB_2019 0x141a80fd0
int hkbBehaviorQueryUtils::getNodesByName(
    const hkbBehaviorGraph *behavior, const char *nodeName,
    hkArray<hkbUtils::NodeBehaviorPair> &nodesOut, hkbNodeType type,
    int flags) {
  nodesOut.clear();
  if (behavior) {
    hkPointerMap<hkbNode *, int> nodesMap;
    if (flags & 1) {
      const hkArray<hkbNodeInfo *> &nodeInfos = *behavior->m_activeNodes;
      for (int i = 0; i < nodeInfos.getSize(); ++i) {
        const hkbNodeInfo *info = nodeInfos[i];
        if ((!type || type == info->m_nodeTemplate->m_type) &&
            (!(flags & 4) || (info->m_nodeTemplate->m_type >= 1 &&
                              info->m_nodeTemplate->m_type <= 63)) &&
            info->m_nodeTemplate->m_name == nodeName) {
          hkbUtils::NodeBehaviorPair &pair = nodesOut.expandOne();
          pair.m_behavior = info->m_behavior;
          pair.m_nodeTemplate = info->m_nodeTemplate;
        }
      }
    } else {
      hkArray<hkbUtils::NodeBehaviorPair, hkContainerTempAllocator> nodeInfos;
      hkbUtils::collectNodesLeafFirst(behavior->m_rootGenerator, behavior,
                                      flags, nodeInfos);
      for (int i = 0; i < nodeInfos.getSize(); ++i) {
        const hkbUtils::NodeBehaviorPair &info = nodeInfos[i];
        if ((!type || type == info.m_nodeTemplate->m_type) &&
            (!(flags & 4) || (info.m_nodeTemplate->m_type >= 1 &&
                              info.m_nodeTemplate->m_type <= 63)) &&
            info.m_nodeTemplate->m_name == nodeName)
          nodesOut.pushBack(info);
      }
      nodeInfos._clearAndDeallocate(DAT_14382a4c8);
    }
  }
  return nodesOut.getSize();
}
}   // namespace f4m_141a80fd0
