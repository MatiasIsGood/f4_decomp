// src/f4staging/f4blk_141ed0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141eda1d0
#pragma push_macro("hkSse_DP1")
#pragma push_macro("hkSse_DP2")
#pragma push_macro("hkSse_DP3")
#pragma push_macro("hkSse_cosCoeff0")
#pragma push_macro("hkSse_cosCoeff1")
#pragma push_macro("hkSse_cosCoeff2")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_fourOverPi")
#pragma push_macro("hkSse_intOne")
#pragma push_macro("hkSse_signMask")
#pragma push_macro("hkSse_sinCoeff0")
#pragma push_macro("hkSse_sinCoeff1")
#pragma push_macro("hkSse_sinCoeff2")
#pragma push_macro("s_memoryRouter")
namespace f4m_141eda1d0 {
#define hkSse_sinCoeff0 DAT_142db9da0
#define hkSse_sinCoeff1 DAT_142db9db0
#define hkSse_sinCoeff2 DAT_142db9dc0
#define hkSse_cosCoeff0 DAT_142db9dd0
#define hkSse_cosCoeff1 DAT_142db9de0
#define hkSse_cosCoeff2 DAT_142db9df0
#define hkSse_signMask DAT_142db9e00
#define hkSse_fourOverPi DAT_142db9e40
#define hkSse_DP1 DAT_142db9e50
#define hkSse_DP2 DAT_142db9e60
#define hkSse_DP3 DAT_142db9e70
#define hkSse_floatOne DAT_142db9e80
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_intOne DAT_142db9ec0
#define s_memoryRouter DAT_145b02960
#undef hkSse_sinCoeff0
#undef hkSse_sinCoeff1
#undef hkSse_sinCoeff2
#undef hkSse_cosCoeff0
#undef hkSse_cosCoeff1
#undef hkSse_cosCoeff2
#undef hkSse_signMask
#undef hkSse_fourOverPi
#undef hkSse_DP1
#undef hkSse_DP2
#undef hkSse_DP3
#undef hkSse_floatOne
#undef hkSse_floatHalf
#undef hkSse_intOne
#undef s_memoryRouter

class hkbAnimationBindingSet;
class hkbGeneratorOutput;
class hkbCharacter;
class hkbBehaviorGraph;
class hkbWorld;
class hkbCharacterStringData;
class hkbHandIkDriverInfo;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkbProjectData;
class hkbSpatialQueryInterface;
class hkaBoneAttachment;
class hkbEventQueue;
class hkbProjectAssetManager;
class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbNode;
class hkbSharedEventQueue;
class hkbGeneratorOutputListener;
class hkbSyncVariableSetup;
class hkbNodeInternalStateInfo;
class hkbEventPayload;
enum hkbNodeType : int;
// src: PC_PDB_2019 hkbBindable
class hkbBindable : public hkReferencedObject
{
  public:
    virtual ~hkbBindable();
    hkRefPtr<class hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable *> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};
// src: PC_PDB_2019 hkbNode
class hkbNode : public hkbBindable
{
  public:
    enum CloneState : int;
    virtual ~hkbNode();
    hkUint64 m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkEnum<CloneState, hkInt8> m_cloneState;
    hkEnum<hkbNodeType, hkUint8> m_type;
    class hkbNodeInfo *m_nodeInfo;
};
// src: PC_PDB_2019 hkbModifier
class hkbModifier : public hkbNode
{
  public:
    virtual ~hkbModifier();
    hkBool m_enable;
    hkBool m_padModifier[3];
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
// src: PC_PDB_2019 hkbContext
class hkbContext
{
  public:
    hkbCharacter *m_character;
    hkbBehaviorGraph *m_rootBehavior;
    hkbBehaviorGraph *m_behavior;
    const hkPointerMap<const hkbNode *, int> *m_nodeToIndexMap;
    hkbEventQueue *m_eventQueue;
    hkbSharedEventQueue *m_sharedEventQueue;
    hkbGeneratorOutputListener *m_generatorOutputListener;
    hkbSyncVariableSetup *m_syncVariableSetup;
    hkBool m_eventTriggeredTransition;
    hkPointerMap<short, const hkbNodeInternalStateInfo *> *m_nodeIdToInternalState;
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
    hkbAttachmentManager *m_attachmentManager;
    ~hkbContext();
    const hkVector4f &getWorldUpWS() const;
};
// src: PC_PDB_2019 hkbEventBase
class hkbEventBase
{
  public:
    int m_id;
    hkbEventPayload *m_payload;
};
// src: PC_PDB_2019 hkbEventProperty
class hkbEventProperty : public hkbEventBase
{
};
// src: PC_PDB_2019 hkaFootPlacementIkSolver
class hkaFootPlacementIkSolver : public hkReferencedObject
{
  public:
    // src: PC_PDB_2019 hkaFootPlacementIkSolver::Setup
    struct Setup
    {
        const hkaSkeleton *m_skeleton;
        short m_hipIndex, m_kneeIndex, m_ankleIndex;
        hkVector4f m_kneeAxisLS, m_footEndLS, m_worldUpDirectionWS, m_modelUpDirectionMS;
        float m_originalGroundHeightMS, m_footPlantedAnkleHeightMS, m_footRaisedAnkleHeightMS;
        float m_maxAnkleHeightMS, m_minAnkleHeightMS, m_cosineMaxKneeAngle, m_cosineMinKneeAngle;
        float m_raycastDistanceUp, m_raycastDistanceDown;
        bool m_useFootLocking;
        Setup();
    };
    virtual ~hkaFootPlacementIkSolver();
    hkaFootPlacementIkSolver(const Setup &);
    Setup m_setup;
    float m_currentWeight, m_previousGroundHeightWS;
    hkVector4f m_previousGroundNormalWS;
    float m_previousVerticalDisplacement;
    hkBool m_isFootLocked;
    hkVector4f m_lockedFootPositionInWS;
    float m_footLockUnlockFactor;
    hkBool m_firstTime;
    hkVector4f m_footUnlockingOffset;
};
// src: PC_PDB_2019 hkbFootIkGains
struct hkbFootIkGains
{
    float m_onOffGain, m_groundAscendingGain, m_groundDescendingGain, m_footPlantedGain;
    float m_footRaisedGain, m_footLockingGain, m_worldFromModelFeedbackGain, m_errorUpDownBias;
    float m_alignWorldFromModelGain, m_hipOrientationGain, m_maxKneeAngleDifference, m_ankleOrientationGain;
};
// src: PC_PDB_2019 hkbFootIkModifier
class hkbFootIkModifier : public hkbModifier
{
  public:
    enum AlignMode : int;
    // src: PC_PDB_2019 hkbFootIkModifier::Leg
    struct Leg
    {
        hkQsTransformf m_originalAnkleTransformMS;
        hkVector4f m_kneeAxisLS, m_footEndLS;
        hkbEventProperty m_ungroundedEvent;
        float m_footPlantedAnkleHeightMS, m_footRaisedAnkleHeightMS, m_maxAnkleHeightMS, m_minAnkleHeightMS;
        float m_maxKneeAngleDegrees, m_minKneeAngleDegrees, m_verticalError;
        short m_hipIndex, m_kneeIndex, m_ankleIndex;
        hkBool m_hitSomething, m_isPlantedMS, m_isOriginalAnkleTransformMSSet;
    };
    // src: PC_PDB_2019 hkbFootIkModifier::InternalLegData
    struct InternalLegData
    {
        hkVector4f m_groundPosition;
        hkaFootPlacementIkSolver *m_footIkSolver;
    };
    virtual ~hkbFootIkModifier();
    hkbFootIkGains m_gains;
    hkArray<Leg> m_legs;
    float m_raycastDistanceUp, m_raycastDistanceDown, m_originalGroundHeightMS, m_errorOut, m_verticalOffset;
    unsigned int m_collisionFilterInfo;
    float m_forwardAlignFraction, m_sidewaysAlignFraction, m_sidewaysSampleWidth;
    hkBool m_useTrackData, m_lockFeetWhenPlanted, m_useCharacterUpVector, m_keepSourceFootEndAboveGround;
    hkEnum<AlignMode, hkInt8> m_alignMode;
    hkArray<InternalLegData> m_internalLegData;
    float m_prevIsFootIkEnabled;
    hkBool m_isSetUp, m_isGroundPositionValid;

  private:
    void setup(const hkbContext &, const hkaSkeleton &);
};
static_assert(sizeof(hkbModifier) == 88, "modifier base layout");
static_assert(sizeof(hkbFootIkModifier) == 224, "foot modifier layout");
static_assert(sizeof(hkbFootIkModifier::Leg) == 144, "leg layout");
static_assert(sizeof(hkbFootIkModifier::InternalLegData) == 32, "internal leg layout");
static_assert(sizeof(hkaFootPlacementIkSolver::Setup) == 128, "solver setup layout");
static_assert(sizeof(hkaFootPlacementIkSolver) == 240, "solver layout");
static_assert(sizeof(hkbFootIkGains) == 48, "gains layout");
static_assert(sizeof(hkbEventProperty) == 16, "event property layout");
static_assert(sizeof(hkbContext) == 96, "context layout");
static_assert(sizeof(hkaSkeleton) == 136, "skeleton layout");
// src: PC_PDB_2019 0x141eda1d0
void hkbFootIkModifier::setup(const hkbContext &context, const hkaSkeleton &skeleton)
{
    hkaFootPlacementIkSolver::Setup setupData;
    for (int i = 0; i < m_legs.getSize(); ++i)
    {
        setupData.m_hipIndex = m_legs[i].m_hipIndex;
        setupData.m_kneeIndex = m_legs[i].m_kneeIndex;
        setupData.m_ankleIndex = m_legs[i].m_ankleIndex;
        if (setupData.m_hipIndex >= 0 && setupData.m_kneeIndex >= 0 && setupData.m_ankleIndex >= 0)
        {
            setupData.m_skeleton = &skeleton;
            setupData.m_kneeAxisLS = m_legs[i].m_kneeAxisLS;
            setupData.m_footEndLS = m_legs[i].m_footEndLS;
            setupData.m_worldUpDirectionWS = context.getWorldUpWS();
            setupData.m_modelUpDirectionMS = context.m_character->m_setup->m_data->m_modelUpMS;
            setupData.m_originalGroundHeightMS = m_originalGroundHeightMS;
            setupData.m_minAnkleHeightMS = m_legs[i].m_minAnkleHeightMS;
            setupData.m_maxAnkleHeightMS = m_legs[i].m_maxAnkleHeightMS;
            setupData.m_footPlantedAnkleHeightMS = m_legs[i].m_footPlantedAnkleHeightMS;
            setupData.m_footRaisedAnkleHeightMS = m_legs[i].m_footRaisedAnkleHeightMS;
            const float radiansPerDegree = 3.14159265358979323846f / 180.0f;
            setupData.m_cosineMaxKneeAngle = hkMath::cos(m_legs[i].m_maxKneeAngleDegrees * radiansPerDegree);
            setupData.m_cosineMinKneeAngle = hkMath::cos(m_legs[i].m_minKneeAngleDegrees * radiansPerDegree);
            setupData.m_raycastDistanceUp = m_raycastDistanceUp;
            setupData.m_raycastDistanceDown = m_raycastDistanceDown;
            setupData.m_useFootLocking = m_lockFeetWhenPlanted;
            m_internalLegData[i].m_footIkSolver = new hkaFootPlacementIkSolver(setupData);
            m_internalLegData[i].m_groundPosition.setZero();
        }
    }
    m_isSetUp = true;
}
}   // namespace f4m_141eda1d0
#pragma pop_macro("hkSse_DP1")
#pragma pop_macro("hkSse_DP2")
#pragma pop_macro("hkSse_DP3")
#pragma pop_macro("hkSse_cosCoeff0")
#pragma pop_macro("hkSse_cosCoeff1")
#pragma pop_macro("hkSse_cosCoeff2")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_fourOverPi")
#pragma pop_macro("hkSse_intOne")
#pragma pop_macro("hkSse_signMask")
#pragma pop_macro("hkSse_sinCoeff0")
#pragma pop_macro("hkSse_sinCoeff1")
#pragma pop_macro("hkSse_sinCoeff2")
#pragma pop_macro("s_memoryRouter")
