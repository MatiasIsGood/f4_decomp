// src/f4staging/f4blk_141720000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141726420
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
namespace f4m_141726420 {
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
class hkbFootIkDriverInfo;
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
// src: PC_PDB_2019 hkBitFieldStorage
template <class Array> struct hkBitFieldStorage
{
    Array m_words;
    int m_numBits;
};
// src: PC_PDB_2019 hkBitFieldBase
template <class Storage> class hkBitFieldBase
{
  public:
    Storage m_storage;
    void setSizeAndFill(int startBit, int numBits, int fillValue);
};
// src: PC_PDB_2019 hkBitField
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int>>>
{
};
// src: PC_PDB_2019 BSIFootIkRaycastInterfaceDB
class BSIFootIkRaycastInterfaceDB
{
  public:
    virtual ~BSIFootIkRaycastInterfaceDB();
    static inline float GetPhysicsToAnimConversion();

  protected:
    virtual hkbSpatialQueryInterface *RequestImpl(const hkbCharacter *) = 0;
    virtual float GetPhysicsToAnimConversionImpl() const = 0;
};
extern BSIFootIkRaycastInterfaceDB *DAT_145b067c8;
inline float BSIFootIkRaycastInterfaceDB::GetPhysicsToAnimConversion()
{
    float conversion = 1.0f;
    if (DAT_145b067c8)
        conversion = DAT_145b067c8->GetPhysicsToAnimConversionImpl();
    return conversion;
}
// src: PC_PDB_2019 hkbFootIkDriverInfo
class hkbFootIkDriverInfo : public hkReferencedObject
{
  public:
    // src: PC_PDB_2019 hkbFootIkDriverInfo::Leg
    struct Leg
    {
        hkVector4f m_kneeAxisLS, m_footEndLS;
        float m_footPlantedAnkleHeightMS, m_footRaisedAnkleHeightMS, m_maxAnkleHeightMS, m_minAnkleHeightMS;
        float m_maxKneeAngleDegrees, m_minKneeAngleDegrees, m_maxAnkleAngleDegrees;
        short m_hipIndex, m_hipSiblingIndex, m_kneeIndex, m_kneeSiblingIndex, m_ankleIndex;
    };
    virtual ~hkbFootIkDriverInfo();
    hkArray<Leg> m_legs;
    float m_raycastDistanceUp, m_raycastDistanceDown, m_originalGroundHeightMS, m_verticalOffset;
    unsigned int m_collisionFilterInfo;
    float m_forwardAlignFraction, m_sidewaysAlignFraction, m_sidewaysSampleWidth;
    hkBool m_lockFeetWhenPlanted, m_useCharacterUpVector, m_isQuadrupedNarrow, m_keepSourceFootEndAboveGround;
};
// src: PC_PDB_2019 hkbFootIkDriver
class hkbFootIkDriver : public hkReferencedObject
{
  public:
    // src: PC_PDB_2019 hkbFootIkDriver::InternalLegData
    struct InternalLegData
    {
        hkVector4f m_groundPosition, m_groundNormal;
        hkaFootPlacementIkSolver *m_footIkSolver;
        float m_verticalError;
        hkBool m_hitSomething, m_isPlantedMS;
    };
    virtual ~hkbFootIkDriver();
    hkArray<InternalLegData> m_internalLegData;
    hkVector4f m_errorOutTranslation;
    hkQuaternionf m_alignWithGroundRotation;
    hkArray<hkQuaternionf> m_prevAnkleRotLSA;
    hkBitField m_prevSetup;
    float m_worldFromModelFeedback, m_prevIsFootIkEnabled;
    hkBool m_isSetUp, m_isGroundPositionValid, m_isDisabled;
    float m_timeStep, m_worldFromModelFeedbackGainGain;

  private:
    void setup(const hkbContext &, const hkaSkeleton &);
};
static_assert(sizeof(hkbFootIkDriver) == 128, "foot driver layout");
static_assert(sizeof(hkbFootIkDriver::InternalLegData) == 48, "driver leg state layout");
static_assert(sizeof(hkbFootIkDriverInfo) == 72, "driver configuration layout");
static_assert(sizeof(hkbFootIkDriverInfo::Leg) == 80, "configured leg layout");
static_assert(sizeof(hkBitField) == 24, "bitfield layout");
static_assert(sizeof(BSIFootIkRaycastInterfaceDB) == 8, "raycast interface layout");
static_assert(sizeof(hkaFootPlacementIkSolver::Setup) == 128, "solver setup layout");
static_assert(sizeof(hkaFootPlacementIkSolver) == 240, "solver layout");
static_assert(sizeof(hkbContext) == 96, "context layout");
static_assert(sizeof(hkaSkeleton) == 136, "skeleton layout");
// src: PC_PDB_2019 0x141726420
void hkbFootIkDriver::setup(const hkbContext &context, const hkaSkeleton &skeleton)
{
    float scale = context.m_character->m_generatorOutput->getWorldFromModel().getScale()(0);
    scale *= BSIFootIkRaycastInterfaceDB::GetPhysicsToAnimConversion();
    const hkbFootIkDriverInfo *info = context.m_character->m_setup->m_data->m_footIkDriverInfo;
    const int numLegs = info->m_legs.getSize();
    m_prevSetup.setSizeAndFill(0, numLegs, 0);
    hkaFootPlacementIkSolver::Setup setupData;
    for (int i = 0; i < numLegs; ++i)
    {
        setupData.m_hipIndex = info->m_legs[i].m_hipIndex;
        setupData.m_kneeIndex = info->m_legs[i].m_kneeIndex;
        setupData.m_ankleIndex = info->m_legs[i].m_ankleIndex;
        if (setupData.m_hipIndex >= 0 && setupData.m_kneeIndex >= 0 && setupData.m_ankleIndex >= 0)
        {
            setupData.m_skeleton = &skeleton;
            setupData.m_kneeAxisLS = info->m_legs[i].m_kneeAxisLS;
            setupData.m_footEndLS = info->m_legs[i].m_footEndLS;
            setupData.m_worldUpDirectionWS = context.getWorldUpWS();
            setupData.m_modelUpDirectionMS = context.m_character->m_setup->m_data->m_modelUpMS;
            setupData.m_originalGroundHeightMS = info->m_originalGroundHeightMS;
            setupData.m_footEndLS.mul(scale);
            setupData.m_minAnkleHeightMS = scale * info->m_legs[i].m_minAnkleHeightMS;
            setupData.m_maxAnkleHeightMS = scale * info->m_legs[i].m_maxAnkleHeightMS;
            setupData.m_footPlantedAnkleHeightMS = scale * info->m_legs[i].m_footPlantedAnkleHeightMS;
            setupData.m_footRaisedAnkleHeightMS = scale * info->m_legs[i].m_footRaisedAnkleHeightMS;
            const float radiansPerDegree = 3.14159265358979323846f / 180.0f;
            setupData.m_cosineMaxKneeAngle = hkMath::cos(info->m_legs[i].m_maxKneeAngleDegrees * radiansPerDegree);
            setupData.m_cosineMinKneeAngle = hkMath::cos(info->m_legs[i].m_minKneeAngleDegrees * radiansPerDegree);
            setupData.m_raycastDistanceUp = scale * info->m_raycastDistanceUp;
            setupData.m_raycastDistanceDown = scale * info->m_raycastDistanceDown;
            setupData.m_useFootLocking = info->m_lockFeetWhenPlanted;
            m_internalLegData[i].m_footIkSolver = new hkaFootPlacementIkSolver(setupData);
            m_internalLegData[i].m_groundPosition.setZero();
        }
    }
    m_isSetUp = true;
}
}   // namespace f4m_141726420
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
