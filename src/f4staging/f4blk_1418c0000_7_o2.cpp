// src/f4staging/f4blk_1418c0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418c7090
namespace f4m_1418c7090 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?updateKeyframeRigidBody@hkbAttachmentManager@@AEAAXMPEAUhkbAttachmentInstance@@AEAUhkbSceneCharacters@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/Attachment/hkbAttachmentManager.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
template<class T0> class hkBitFieldBase;
template<class T0> struct hkBitFieldStorage;
template<class T0, class T1> class hkCachedHashMap;
template<class T0> class hkQueue;
template<class T0, class T1> class hkStorageStringMap;
template<class T0, class T1> class hkStringMap;
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
class hkBitField;
class hkCriticalSection;
class hkLocalFrame;
class hkPseudoRandomGenerator;
struct hkStringMapOperations;
class hkaBoneAttachment;
class hkaMirroredSkeleton;
class hkaRaycastInterface;
class hkaSkeleton;
class hkaSkeletonMapper;
class hkbAnimationBindingSet;
class hkbAnimationBindingWithTriggers;
class hkbAssetBundle;
class hkbAssetLoader;
struct hkbAttachmentInstance;
class hkbAttachmentManager;
class hkbAttachmentSetup;
struct hkbAttachmentTargets;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBindable;
class hkbCharacter;
class hkbCharacterController;
class hkbCharacterControllerDriver;
class hkbCharacterData;
class hkbCharacterSetup;
class hkbContext;
class hkbDockingDriver;
class hkbDockingTarget;
class hkbEvent;
class hkbEventBase;
class hkbEventPayload;
class hkbEventQueue;
class hkbFootIkDriver;
class hkbGenerateNodesJob;
class hkbGenerator;
class hkbGeneratorOutput;
class hkbGeneratorPartitionInfo;
class hkbGeneratorSyncInfo;
class hkbHandIkDriver;
class hkbHandle;
class hkbNode;
struct hkbNodeInfo;
struct hkbNodePartitionInfo;
class hkbPhysicsInterface;
class hkbPhysicsUtils;
class hkbProjectAssetManager;
class hkbProjectData;
class hkbProjectStringData;
class hkbRagdollController;
class hkbRagdollDriver;
class hkbRagdollInterface;
struct hkbSceneCharacters;
class hkbSceneModifier;
class hkbScriptAssetLoader;
class hkbSharedEventQueue;
class hkbSpatialQueryInterface;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
class hkbSymbolLinker;
class hkbTransitionEffect;
class hkbUnloadedAnimationListener;
class hkbVariableBindingSet;
class hkbVariableValueSet;
class hkbWorld;
struct hkbWorldEnums;
struct hkbWorldFromModelModeData;
class hkbWorldListener;
enum hkbNodeType {};
class hkbAttachmentManager
{
public:
private:
	void updateKeyframeRigidBody(float timestep, hkbAttachmentInstance * attachment, hkbSceneCharacters & sceneCharacters);
public:
	hkArray<hkbAttachmentInstance *,hkContainerHeapAllocator> m_attachments;
	hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
	hkCriticalSection* m_criticalSection;
};
class hkbHandle : public hkReferencedObject
{
public:
	void getWorldFromHandleTransform(hkbPhysicsInterface * physicsInterface, hkTransformf & worldFromHandle, hkPointerMap<hkbCharacter *,hkbGeneratorOutput *,hkContainerHeapAllocator> const * characterOutputs) const;
	const hkLocalFrame* m_frame;
	hkRefPtr<hkReferencedObject> m_rigidBody;
	hkbCharacter* m_character;
	short m_animationBoneIndex;
};
struct hkbAttachmentTargets
{
	hkbHandle m_attacherHandle;
	hkbHandle m_attacheeHandle;
};
struct hkbAttachmentInstance
{
	hkbAttachmentSetup* m_setup;
	hkbAttachmentTargets m_targets;
	float m_timeAttached;
	hkRefPtr<hkReferencedObject> m_constraint;
};
class hkbAttachmentSetup : public hkReferencedObject
{
public:
	enum AttachmentType {};
	float m_blendInTime;
	float m_moveAttacherFraction;
	float m_gain;
	float m_extrapolationTimeStep;
	float m_fixUpGain;
	float m_maxLinearDistance;
	float m_maxAngularDistance;
	hkEnum<hkbAttachmentSetup::AttachmentType,signed char> m_attachmentType;
};
class hkLocalFrame : public hkReferencedObject
{
public:
	void getTransformToRoot(hkTransformf & transform) const;
};
class hkbCharacter : public hkReferencedObject
{
public:
	hkArray<hkbCharacter *,hkContainerHeapAllocator> m_nearbyCharacters;
	unsigned __int64 m_userData;
	short m_currentLod;
	short m_numTracksInLod;
	hkbGeneratorOutput* m_generatorOutput;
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
	hkbSpatialQueryInterface* m_spatialQueryInterface;
	hkbWorld* m_world;
	hkArray<hkaBoneAttachment *,hkContainerHeapAllocator> m_boneAttachments;
	hkbEventQueue* m_eventQueue;
	void* m_characterLuaState;
	hkbProjectAssetManager* m_assetManager;
	int m_capabilities;
	int m_effectiveCapabilities;
};
class hkaRaycastInterface
{
public:
	virtual ~hkaRaycastInterface();
};
class hkbSpatialQueryInterface : public hkaRaycastInterface
{
public:
};
class hkRootLevelContainer;
class hkbCharacterController;
struct hkbCharacterControllerSetup;
struct hkbCharacterControllerInstanceSetup;
class hkbRagdollController;
struct hkbRagdollControllerSetup;
struct hkbRagdollControllerInstanceSetup;
class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface
{
public:
    virtual hkbRagdollInterface* createRagdollInterface(const hkbCharacterSetup* setup, const hkRootLevelContainer& container) const = 0;
    virtual hkbCharacterController* createCharacterController(const hkbCharacterControllerSetup& setup, const hkbCharacterControllerInstanceSetup& instanceSetup) const = 0;
    virtual hkbRagdollController* createRagdollController(const hkbRagdollControllerSetup& setup, const hkbRagdollControllerInstanceSetup& instanceSetup) const = 0;
    virtual hkBool isRigidBodyInWorld(hkReferencedObject* rigidBody) const = 0;
    virtual hkBool isCollisionEnabled(unsigned int filterInfoA, unsigned int filterInfoB) const = 0;
    virtual void getGravity(hkVector4f& gravity) const = 0;
    virtual void step(float timestep) = 0;
    virtual void endFrame() = 0;
    virtual void getRigidBodyCenterOfMassImpl(hkReferencedObject* rigidBody, hkVector4f& centerOfMass) const = 0;
    virtual void setRigidBodyTransformImpl(hkReferencedObject* rigidBody, const hkQsTransformf& transform) const = 0;
    virtual void getRigidBodyTransformImpl(hkReferencedObject* rigidBody, hkQsTransformf& transform) const = 0;
};
class hkbGeneratorOutput
{
public:
	struct Tracks;
	hkbGeneratorOutput::Tracks* m_tracks;
	bool m_deleteTracks;
};
class hkbCharacterSetup : public hkReferencedObject
{
public:
	hkArray<hkRefPtr<hkaSkeletonMapper const >,hkContainerHeapAllocator> m_retargetingSkeletonMappers;
	hkRefPtr<hkaSkeleton const > m_animationSkeleton;
	hkRefPtr<hkaSkeletonMapper const > m_ragdollToAnimationSkeletonMapper;
	hkRefPtr<hkaSkeletonMapper const > m_animationToRagdollSkeletonMapper;
	hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
	hkRefPtr<hkbCharacterData> m_data;
	hkRefPtr<hkaSkeleton const > m_unscaledAnimationSkeleton;
	hkRefPtr<hkaMirroredSkeleton> m_mirroredSkeleton;
	hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;
	hkCriticalSection* m_criticalSection;
};
struct hkbSceneCharacters
{
	struct SceneCharacterInfo;
	hkPointerMap<hkbCharacter *,hkbGeneratorOutput *,hkContainerHeapAllocator> m_characterOutputs;
	hkArray<hkbSceneCharacters::SceneCharacterInfo *,hkContainerHeapAllocator> m_characterInfos;
	bool m_isPhysicsUpdated;
};
class hkbPhysicsUtils
{
public:
	static void applyHardKeyFrame(hkbPhysicsInterface * physicsInterface, hkVector4f const & nextPosition, hkQuaternionf const & nextOrientation, float invDeltaTime, hkReferencedObject * rigidBody);
};
// Drives a keyframed attachee body toward the attacher's frame, blending in over the setup's blend-in time.
void hkbAttachmentManager::updateKeyframeRigidBody(float timestep, hkbAttachmentInstance * attachment, hkbSceneCharacters & sceneCharacters)
{
    hkbAttachmentSetup* setup = attachment->m_setup;
    hkbAttachmentTargets& targets = attachment->m_targets;
    if ((targets.m_attacherHandle.m_rigidBody.val() || targets.m_attacherHandle.m_character) &&
        targets.m_attacheeHandle.m_rigidBody.val() && m_physicsInterface.val())
    {
        hkTransformf worldFromAttacherFrame;
        targets.m_attacherHandle.getWorldFromHandleTransform(m_physicsInterface.val(), worldFromAttacherFrame, &sceneCharacters.m_characterOutputs);

        hkReferencedObject* attacheeBody = targets.m_attacheeHandle.m_rigidBody.val();
        const hkLocalFrame* attacheeFrame = targets.m_attacheeHandle.m_frame;
        hkVector4f pos;
        hkQuaternionf goalRot;
        if (attacheeFrame)
        {
            hkTransformf bodyFromAttacheeFrame;
            attacheeFrame->getTransformToRoot(bodyFromAttacheeFrame);
            hkTransformf worldFromBody;
            worldFromBody.setMulMulInverse(worldFromAttacherFrame, bodyFromAttacheeFrame);
            pos = worldFromBody.getTranslation();
            goalRot.set(worldFromBody.getRotation());
        }
        else
        {
            pos = worldFromAttacherFrame.getTranslation();
            goalRot.set(worldFromAttacherFrame.getRotation());
        }

        hkVector4f nextPos;
        hkQuaternionf nextRot;
        if (!(setup->m_blendInTime >= attachment->m_timeAttached))
        {
            nextPos = pos;
            nextRot = goalRot;
        }
        else
        {
            hkQsTransformf transform;
            m_physicsInterface.val()->getRigidBodyTransformImpl(attacheeBody, transform);
            const float t = hkMath::min2(1.0f, timestep / (setup->m_blendInTime - attachment->m_timeAttached));
            nextPos.setMul(hkSimdFloat32(1.0f - t), transform.m_translation);
            nextPos.addMul(hkSimdFloat32(t), pos);
            nextRot.setSlerp(transform.m_rotation, goalRot, hkSimdFloat32(t));
        }
        hkbPhysicsUtils::applyHardKeyFrame(m_physicsInterface.val(), nextPos, nextRot, 1.0f / timestep, attacheeBody);
    }
}
}   // namespace f4m_1418c7090
