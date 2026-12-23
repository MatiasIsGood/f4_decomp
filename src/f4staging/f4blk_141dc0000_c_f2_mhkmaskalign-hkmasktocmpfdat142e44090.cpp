// src/f4staging/f4blk_141dc0000_c_f2_mhkmaskalign-hkmasktocmpfdat142e44090.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F DAT_142e44090
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "BSTArray_inst.h"
#include <intrin.h>

// @f4 0x141dcc1f0
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141dcc1f0 {
#define HK_MASKTOCMP_F DAT_142e44090
#define HKMASKALIGN_SPECIAL_MEMBERS


class bhkWorld;
class bhkCharacterController;
class bhkCharRigidBodyController;
class bhkCharacterPointCollector;
class bhkCharacterRigidBody;
class hknpSolverData;
class hknpCharacterStateManager;
class hknpCharacterState;
class hknpCharacterContext;
class hknpBSWorld;
class hknpThreadSafetyCheck {};
struct hknpCollisionResult;
class CFilter {
public:
    CFilter() {}
    unsigned uiFilter;
    bool isCharacter() const { return (uiFilter & 0x7f) == 30; }
    bool isDisabled() const { return (uiFilter >> 15) & 1; }
    bool blocksMovement() const { return isCharacter() ? isDisabled() : false; }
};
class NiObject : public NiRefObject {
public:
    virtual class NiRTTI const *GetRTTI() const;
    virtual class NiNode const *IsNode() const;
    virtual class NiNode *IsNode();
    virtual class NiSwitchNode *IsSwitchNode();
    virtual class BSFadeNode *IsFadeNode();
    virtual class BSMultiBoundNode *IsMultiBoundNode();
    virtual class BSGeometry *IsGeometry();
    virtual class NiTriStrips *IsTriStrips();
    virtual class BSTriShape *IsTriShape();
    virtual class BSDynamicTriShape *IsDynamicTriShape();
    virtual class BSSegmentedTriShape *IsSegmentedTriShape();
    virtual class BSSubIndexTriShape *IsSubIndexTriShape();
    virtual class NiGeometry *IsNiGeometry();
    virtual class NiTriBasedGeom *IsNiTriBasedGeom();
    virtual class NiTriShape *IsNiTriShape();
    virtual class NiParticles *IsParticlesGeom();
    virtual class NiParticleSystem *IsParticleSystem();
    virtual class BSLines *IsLinesGeom();
    virtual class NiLight *IsLight();
    virtual class bhkNiCollisionObject *IsBhkNiCollisionObject();
    virtual class bhkBlendCollisionObject *IsBhkBlendCollisionObject();
    virtual class bhkRigidBody *IsBhkRigidBody() const;
    virtual class bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
    virtual class bhkNPCollisionObject *IsbhkNPCollisionObject();
    virtual class NiObject *CreateClone(class NiCloningProcess &);
    virtual void LoadBinary(class NiStream &);
    virtual void LinkObject(class NiStream &);
    virtual bool RegisterStreamables(class NiStream &);
    virtual void SaveBinary(class NiStream &);
    virtual bool IsEqual(class NiObject *);
    virtual void ProcessClone(class NiCloningProcess &);
    virtual unsigned int GetBlockAllocationSize() const;
    virtual void PostLinkObject(class NiStream &);
    virtual class NiRTTI const *GetStreamableRTTI() const;
    virtual void SetGroup(class NiObjectGroup *);
    virtual class NiObjectGroup *GetGroup() const;
    virtual class NiControllerManager *IsNiControllerManager();
};
class bhkNPCollisionObject : public NiObject {
public:
    virtual void unresolvedSlot39();
    virtual void SetSceneGraphObject(class NiAVObject *);
    virtual void UpdateWorldData(class NiUpdateData &);
    virtual void unresolvedSlot42();
    virtual void Convert(unsigned int, void *);
    virtual void LockMotionImpl();
    virtual void CreateInstance(class bhkWorld &);
    virtual void AddToWorld(class bhkWorld &);
    virtual void RemoveFromWorld();
    virtual bool SetCollisionFilterInfo(class CFilter);
    char collisionData[0x20];
    CFilter GetCollisionFilterInfo() const;
};
typedef BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> CollisionObjects;

struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {
    hknpBodyId() {}
    explicit hknpBodyId(int id) : hkHandle(id) {}
};
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
class hkContactPoint {
public:
    hkVector4f m_position;
    hkVector4f m_separatingNormal;
};
class hknpBody {
public:
    hkTransformf m_transform;
    unsigned m_flags;
    unsigned m_collisionFilterInfo;
    char m_shapeProperties[0x20];
    hknpMotionId m_motionId;
    char m_motionProperties[0xc];
    unsigned m_indexIntoActiveListOrDeactivatedIslandId;
    char m_links[0x14];
};
class hknpMotion {
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    char m_properties[0x18];
    hkVector4f m_linearVelocity, m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity, m_previousStepAngularVelocity;

    float getMass() const {
        hkVector4f inverse;
        inverse.load<4>(m_inverseInertia);
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(inverse.getComponent<3>());
        return mass.getReal();
    }
};
extern void FUN_141d9c6b0(bhkCharacterController *self, CollisionObjects* apDeferredReleaseColObjs);
extern void FUN_1414b2500(hknpThreadSafetyCheck *self);
extern void FUN_1414b2640(hknpThreadSafetyCheck *self);
extern class bhkCharacterController * FUN_141d9c690(class hknpBSWorld const * apWorld, struct hknpBodyId const & arBodyId);
class bhkCharRigidBodyManager {
public:
    struct HandleBumpedCharacterCmd {
        hkContactPoint ContactPoint;
        bhkCharacterController* pMyController;
        bhkCharacterController* pOtherController;
    };
    typedef BSTArray<HandleBumpedCharacterCmd, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> BumpCommands;
    struct ThreadLocalCharRBDeferredCmds {
        char velocityAndConstraintArrays[0x30];
        BumpCommands HandleBumpedCharacterCmdA;
    };
};
typedef bhkCharRigidBodyManager::HandleBumpedCharacterCmd HandleBumpedCharacterCmd;
extern unsigned int FUN_141dcd610(bhkCharRigidBodyManager::BumpCommands*, const HandleBumpedCharacterCmd& aValue);
extern void FUN_141d9c080(bhkCharacterController *self, class bhkCharacterController & arCharCon, class hkContactPoint const & arContact);
extern bool FUN_141d9b7c0(class hknpBody const & arBody, class hknpMotion const & arBodyMotion);
extern void FUN_141d9bc60(bhkCharacterController *self, struct hknpBodyId const & arBodyId, class hkContactPoint const & arContactPointC);
extern void FUN_141e1b0e0(bhkCharacterPointCollector *self, struct hknpCollisionResult const & arEvent, bool abFilterEdgeHitsOnAdd);
extern void FUN_141d9a610(bhkCharacterController *self);
extern void FUN_141dcc0a0(bhkCharRigidBodyController *self);
extern void FUN_141e1bb90(bhkCharacterPointCollector *self);
class hknpCharacterProxy {
public:
    struct Contact {
        hkVector4f m_position, m_normal;
        float m_distance, m_fraction;
        hknpBodyId m_bodyB;
        unsigned m_shapeKeyB, m_shapeKeyA, m_collisionFilterInfoB;
        hkDebugOnlyMember<hkBool> m_debugWasBodyBRemoved;
    };
};
extern void FUN_141d9cd50(bhkCharacterController *self, const hknpCharacterProxy::Contact& arResultC);
extern class bhkNPCollisionObject * FUN_141d7f2f0(class bhkWorld const * apWorld, struct hknpBodyId const & aBodyId);
extern void FUN_141d9a850(bhkCharacterController *self, class bhkNPCollisionObject * apSupportBody);
extern void FUN_141e1bae0(bhkCharacterPointCollector const *self, CollisionObjects& arColObjA);
extern void FUN_141e1b920(bhkCharacterPointCollector *self);
extern bool FUN_141d9dd50(bhkCharacterController *self, CollisionObjects* apDeferredReleaseColObjs);

struct hknpDeactivatedIsland {
    char m_cacheAndIslandState[0x59];
    hkBool m_isMarkedForActivation;
};
struct hknpDeactivationManager {
    char m_worldAndStates[0x18];
    hkArray<hknpDeactivatedIsland*> m_deactivatedIslands;
};
struct hknpBodyManager {
    class hknpWorld* m_world;
    struct hknpMotionManager* m_motionManager;
    hkArray<hknpBody> m_bodies;
    char m_state[0xa8];
};
struct hknpMotionManager {
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion> m_motions;
    char m_motionState[0x30];
};
class hknpWorld : public hkReferencedObject {
public:
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    char simulationData[0x380];
    hknpDeactivationManager* m_deactivationManager;
    char m_systems[0x1e8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    struct ReadAccess {
        hknpThreadSafetyCheck& check;
        __forceinline ReadAccess(hknpThreadSafetyCheck& c) : check(c) { FUN_1414b2500(&check); }
        __forceinline ~ReadAccess() { FUN_1414b2640(&check); }
    };
    __forceinline const hknpBody& getBody(hknpBodyId id) const {
        ReadAccess access(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[int(id.value())];
    }
    __forceinline const hknpMotion& getMotion(hknpMotionId id) const {
        ReadAccess access(m_threadSafetyCheck);
        return m_motionManager.m_motions[int(id.value())];
    }
};
class hknpBSWorld : public hknpWorld {};
class hknpCharacterRigidBodyListener : public hkReferencedObject {};
class hknpCharacterRigidBody : public hkReferencedObject {
public:
    enum ContactType { VirtualContact = 1 };
    struct ContactPointInfo {
        ContactPointInfo() {}
        ContactPointInfo(const ContactPointInfo& src)
            : m_contactPoint(src.m_contactPoint), m_otherBodyId(src.m_otherBodyId),
              m_stickyFactor(src.m_stickyFactor), m_characterShapeKey(src.m_characterShapeKey),
              m_otherBodyShapeKey(src.m_otherBodyShapeKey), m_contactType(src.m_contactType),
              m_debugWasOtherBodyRemoved(src.m_debugWasOtherBodyRemoved) {}
        hkContactPoint m_contactPoint;
        hknpBodyId m_otherBodyId;
        float m_stickyFactor;
        unsigned m_characterShapeKey;
        unsigned m_otherBodyShapeKey;
        hkEnum<ContactType, unsigned char> m_contactType;
        hkDebugOnlyMember<hkBool> m_debugWasOtherBodyRemoved;
    };
    hknpBodyId m_bodyId;
    const class hknpShape* m_shape;
    hknpWorld* m_world;
    hkRefPtr<hknpCharacterRigidBodyListener> m_listener;
    hkVector4f m_up;
    float m_maxSlopeCosine, m_maxSpeedForSimplexSolver;
    float m_supportDistance, m_hardSupportDistance;
    hkVector4f m_acceleration;
    float m_maxForce;
    hkArray<ContactPointInfo> m_manifold;
};
class hknpBSCharacterRigidBody : public hknpCharacterRigidBody {
public:
    hkArray<ContactPointInfo> StairContactA;
    hkArray<ContactPointInfo> DynamicBodyContactA;
    void* m_userData;
    bool m_subscribedToWorld;
    bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds* pDeferredCommands;
};
typedef hknpCharacterRigidBody::ContactPointInfo ContactPointInfo;
extern void FUN_141e1eae0(bhkCharacterRigidBody* self, const ContactPointInfo& arContactPoint, hknpSolverData* apSolverData, hknpBodyId aBodyId);

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        unsigned short m_shapeMaterialId;
        hkPadSpu<unsigned> m_shapeKey;
        hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUint64> m_shapeUserData;
        BodyInfo() : m_shapeMaterialId(0xffff), m_shapeCollisionFilterInfo(0), m_shapeUserData(0) {}
        __forceinline void set(hknpBodyId id, unsigned key) {
            m_bodyId = id;
            m_shapeKey = key;
        }
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned m_queryType;
    hkPadSpu<unsigned> m_hitResult;

    __forceinline hknpCollisionResult(hknpBodyId id, const ContactPointInfo& contact) {
        m_position = contact.m_contactPoint.m_position;
        m_normal = contact.m_contactPoint.m_separatingNormal;
        m_fraction = contact.m_contactPoint.m_separatingNormal(3);
        m_queryBodyInfo.set(id, contact.m_characterShapeKey);
        m_hitBodyInfo.set(contact.m_otherBodyId, contact.m_otherBodyShapeKey);
        m_queryType = 4;
        m_hitResult = 0;
    }
};
class bhkCharacterPointCollector {
public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
    virtual ~bhkCharacterPointCollector();
    virtual void reset();
    virtual void addHit(const hknpCollisionResult&);
    virtual bool hasHit() const;
    virtual void sortHits();
    virtual int getNumHits() const;
    virtual hknpCollisionResult* getHits();
    char hitStorage[0x400];
};
class bhkCharacterRigidBody : public NiObject {
public:
    hkRefPtr<hkReferencedObject> spCharRigidObject;
    const hknpBody* GetBody() const {
        hknpCharacterRigidBody *object = static_cast<hknpCharacterRigidBody*>(spCharRigidObject.val());
        if (object) {
            hknpBodyId id = object->m_bodyId;
            return &object->m_world->getBody(id);
        }
        return 0;
    }
};
struct BumpListener {
    virtual ~BumpListener();
    virtual void OnBump(bhkCharacterController*, bhkCharacterController*);
};
extern BumpListener* DAT_145ad2f70;
struct bhkICharOrientationController {
    virtual ~bhkICharOrientationController();
    virtual void Reset();
    virtual void Update(bhkCharacterController*);
    virtual void GetOrientation();
    virtual void SetOrientation();
    virtual void GetUp();
    virtual void SetUp();
    virtual void GetForward();
    virtual void SetForward();
    virtual void GetRotation();
    virtual void SetRotation();
    virtual void CheckSupport(bool&);
};
class hknpCharacterState {
public:
    enum hknpCharacterStateType { NoState = 11 };
    virtual ~hknpCharacterState();
    virtual void stateType();
    virtual void change();
    virtual void update();
    virtual void enterState();
    virtual void leaveState();
    virtual void beforeSimulation();
    virtual void afterSimulation();
    virtual void beforeCollide();
    virtual void postCollide(bhkCharacterController*);
};
extern hknpCharacterState::hknpCharacterStateType FUN_1416a60d0(hknpCharacterContext const *self);
extern hknpCharacterState* FUN_141721160(hknpCharacterStateManager const *self, hknpCharacterState::hknpCharacterStateType stateType);
class hknpCharacterContext : public hkReferencedObject {
public:
    unsigned m_characterType;
    const hknpCharacterStateManager* m_stateManager;
    hknpCharacterState::hknpCharacterStateType m_currentState;
    hknpCharacterState::hknpCharacterStateType m_previousState;
    char m_motionSettings[0x38];
};
struct hknpCharacterSurfaceInfo {
    enum SupportedState { Supported = 2 };
    hkBool m_isSurfaceDynamic;
    hkEnum<SupportedState, unsigned char> m_supportedState;
    float m_surfaceDistanceExcess;
    hkVector4f m_surfaceNormal, m_surfaceVelocity;
};
class bhkCharacterController : public bhkNPCollisionObject {
public:
    virtual float GetKeepDistanceImpl() const;
    virtual void InitPhysicsSystemImpl(class bhkCharacterControllerCinfo const &);
    virtual void GetPositionImpl(class hkVector4f &, bool) const;
    virtual void SetPositionImpl(class hkVector4f const &, bool, bool);
    virtual void GetPredictedPositionImpl(class hkVector4f &, bool) const;
    virtual void ClearPreviousStepCachedDataImpl();
    virtual void GetTransformImpl(class hkTransformf &) const;
    virtual void SetTransformImpl(class hkTransformf const &);
    virtual void GetLinearVelocityImpl(hkVector4f&) const;
    virtual void SetLinearVelocityImpl(const hkVector4f&);
    virtual bool CheckPenetrationImpl();
    virtual bool IntegrateStepImpl(CollisionObjects*);
    virtual void FinishMoveImpl(struct MoveData const&);
    virtual void CheckSupportImpl();
    virtual void SetWorldImpl(bhkWorld*);
    virtual bhkWorld* GetWorldImpl() const;
    virtual hknpBodyId GetBodyIdImpl() const;

    char movementInput[0x130];
    hkVector4f OutVelocity;
    char contactData[0x70];
    hkVector4f hkSupportNorm;
    char collisionBounds[0x60];
    NiPoint3 CachedLinearVelocity;
    NiPoint3 RemainderDeltaWS;
    bhkICharOrientationController* pOrientationCtrl;
    hknpCharacterSurfaceInfo SurfaceInfo;
    hknpCharacterContext Context;
    bool stateUnchanged() const {
        const hknpCharacterState::hknpCharacterStateType previous = Context.m_previousState;
        return FUN_1416a60d0(&Context) == previous;
    }
    unsigned iFlags;
    bool TestFlag(unsigned bit) const { return ((iFlags >> bit) & 1) != 0; }
    hknpCharacterState::hknpCharacterStateType eWantState;
    char motionParams[0x110];
    float fMaxSlope;
    unsigned eSupportMaterial;
    unsigned eSupportLayer;
    char controllerSettings[0x2c];
};
class bhkCharRigidBodyController : public bhkCharacterController, public hknpCharacterRigidBodyListener {
    bhkCharacterRigidBody CharRigidBody;
    bhkCharacterPointCollector PointCollector;
    void PostCollide(hknpCharacterRigidBody*, hknpSolverData*, hkArray<ContactPointInfo>&, CollisionObjects*);
};

extern const float DAT_142c48d60, DAT_1438532a8;
extern const hkVector4f DAT_143828470;
extern unsigned long DAT_145b02f18;

struct hkMonitorStream {
    struct TimerCommand { const char* command; unsigned time0, time1; };
    TimerCommand* m_start;
    TimerCommand* m_end;
    TimerCommand* m_capacity;
    TimerCommand* m_capacityMinus16;
    static __forceinline void mark(const char* command) {
        hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
        TimerCommand* next = stream->m_end;
        if (next < stream->m_capacityMinus16) {
            next->command = command;
            next->time0 = unsigned(__rdtsc());
            stream->m_end = next + 1;
        }
    }
};

// src: PC_PDB_2019 0x141dcc1f0
void bhkCharRigidBodyController::PostCollide(hknpCharacterRigidBody* apCharacterRB,
    hknpSolverData* apCollideOut, hkArray<ContactPointInfo>& arNewContactPointsA,
    CollisionObjects* apDeferredReleaseColObjs)
{
    if (TestFlag(17))
        return;
    FUN_141d9c6b0(this, apDeferredReleaseColObjs);
    hknpBSCharacterRigidBody* character = static_cast<hknpBSCharacterRigidBody*>(apCharacterRB);
    if (apCollideOut) {
        hknpBodyId charRbBodyId = GetBodyIdImpl();
        const hknpBSWorld* world = static_cast<hknpBSWorld*>(apCharacterRB->m_world);
        for (ContactPointInfo& contact : character->DynamicBodyContactA) {
            const hknpBody& body = world->getBody(contact.m_otherBodyId);
            const hknpMotion& motion = world->getMotion(body.m_motionId);
            bool constrain = true;
            if ((body.m_collisionFilterInfo & 0x7f) == 30) {
                if (TestFlag(27))
                    continue;
                if (iFlags & 0x10004000)
                    constrain = false;
                bhkCharacterController* other = FUN_141d9c690(world, contact.m_otherBodyId);
                if (other) {
                    if (character->pDeferredCommands) {
                        HandleBumpedCharacterCmd cmd;
                        cmd.pMyController = this;
                        cmd.pOtherController = other;
                        cmd.ContactPoint = contact.m_contactPoint;
                        FUN_141dcd610(&character->pDeferredCommands->HandleBumpedCharacterCmdA, cmd);
                    } else {
                        FUN_141d9c080(this, *other, contact.m_contactPoint);
                        if (DAT_145ad2f70)
                            DAT_145ad2f70->OnBump(this, other);
                    }
                    if (other->iFlags & 0x10004000) {
                        contact.m_contactType = hknpCharacterRigidBody::VirtualContact;
                        contact.m_otherBodyId = hknpBodyId(0);
                        constrain = true;
                    }
                }
                if (!constrain)
                    continue;
            } else {
                if (motion.getMass() >= DAT_1438532a8) {
                    contact.m_contactType = hknpCharacterRigidBody::VirtualContact;
                    contact.m_otherBodyId = hknpBodyId(0);
                }
                if (TestFlag(21) && FUN_141d9b7c0(body, motion))
                    FUN_141d9bc60(this, contact.m_otherBodyId, contact.m_contactPoint);
            }
            FUN_141e1eae0(&CharRigidBody, contact, apCollideOut, charRbBodyId);
        }
    }
    character->DynamicBodyContactA.setSizeUnchecked(0);
    if (character->StairContactA.getSize()) {
        iFlags |= 4;
        if (stateUnchanged())
            iFlags |= 0x400;
        for (ContactPointInfo& contact : character->StairContactA) {
            hkVector4f adjustedStairNormal = contact.m_contactPoint.m_separatingNormal;
            adjustedStairNormal(2) = DAT_142c48d60;
            adjustedStairNormal.normalize<3>();
            contact.m_contactPoint.m_separatingNormal.setXYZ(adjustedStairNormal);
            arNewContactPointsA.pushBack(contact);
            hknpCollisionResult stairCollisionResult(apCharacterRB->m_bodyId, contact);
            FUN_141e1b0e0(&PointCollector, stairCollisionResult, false);
        }
    }

    if (CharRigidBody.GetBody()->m_flags & 8)
        FUN_141d9a610(this);
    FUN_141dcc0a0(this);
    hkVector4f& velocity = OutVelocity;
    GetLinearVelocityImpl(velocity);
    NiPoint3& out = CachedLinearVelocity;
    float x = velocity.getComponent(0).getReal();
    const float scale = 69.99125f;
    out.x = x * scale;
    out.y = velocity.getComponent(1).getReal() * scale;
    out.z = velocity.getComponent(2).getReal() * scale;
    iFlags |= 0x10000;
    pOrientationCtrl->Update(this);
    CheckSupportImpl();
    iFlags &= ~0x10000;
    {
        bool bsupported = SurfaceInfo.m_supportedState.val() == hknpCharacterSurfaceInfo::Supported;
        pOrientationCtrl->CheckSupport(bsupported);
        if (TestFlag(13)) {
            if (!bsupported || OutVelocity(2) <= 0.0f)
                iFlags &= ~0x2000;
            else {
                hkVector4f direction = velocity;
                float length = direction.length<3>().getReal();
                if (length > 0.0f && hkSupportNorm(2) >= fMaxSlope) {
                    direction.m_quad = _mm_mul_ps(_mm_set1_ps(1.0f / length), direction.m_quad);
                    if (direction.dot<3>(hkSupportNorm).getReal() <= 0.05f)
                        iFlags &= ~0x2000;
                }
            }
            bsupported = false;
        }
        if (bsupported)
            iFlags |= 0x100;
        else
            iFlags &= ~0x100;
    }
    if (GetCollisionFilterInfo().blocksMovement())
        velocity.setZero();

    for (const ContactPointInfo& contact : apCharacterRB->m_manifold) {
        hknpCollisionResult manifoldCollisionResult(apCharacterRB->m_bodyId, contact);
        if (contact.m_contactPoint.m_separatingNormal(2) >= fMaxSlope &&
            stateUnchanged())
            iFlags |= 0x400;
        FUN_141e1b0e0(&PointCollector, manifoldCollisionResult, false);
    }
    FUN_141e1bb90(&PointCollector);
    const hknpBody& body = apCharacterRB->m_world->getBody(apCharacterRB->m_bodyId);
    if (!(body.m_flags & 8) &&
        !apCharacterRB->m_world->m_deactivationManager->m_deactivatedIslands[body.m_indexIntoActiveListOrDeactivatedIslandId]->m_isMarkedForActivation)
        iFlags |= 0x400;

    eSupportMaterial = 0;
    eSupportLayer = 0;
    hknpCharacterProxy::Contact contact;
    hkVector4f normal = DAT_143828470;
    bool foundSupport = false;
    for (int i = 0; i < PointCollector.getNumHits(); ++i) {
        const hknpCollisionResult& hit = PointCollector.getHits()[i];
        float normalZ = hit.m_normal.getComponent(2).getReal();
        const __m128 zero = {0.0f};
        if (normalZ >= _mm_cvtss_f32(zero)) {
            contact.m_position = hit.m_position;
            contact.m_normal = hit.m_normal;
            contact.m_fraction = hit.m_fraction;
            contact.m_bodyB = hit.m_hitBodyInfo.m_bodyId;
            contact.m_shapeKeyB = hit.m_hitBodyInfo.m_shapeKey;
            contact.m_collisionFilterInfoB = hit.m_hitBodyInfo.m_shapeCollisionFilterInfo;
            FUN_141d9cd50(this, contact);
            FUN_141d9a850(this, FUN_141d7f2f0(GetWorldImpl(), hit.m_hitBodyInfo.m_bodyId));
            foundSupport = true;
            normal.add(hit.m_normal);
        }
    }
    if (foundSupport) {
        normal.normalizeIfNotZero<3>();
        hkSupportNorm = normal;
    }
    if (TestFlag(4))
        iFlags |= 0x400;
    if (apDeferredReleaseColObjs)
        FUN_141e1bae0(&PointCollector, *apDeferredReleaseColObjs);
    FUN_141e1b920(&PointCollector);
    hkMonitorStream::mark("Ttupdate character state");
    const hknpCharacterStateManager* manager = Context.m_stateManager;
    FUN_141721160(manager, FUN_1416a60d0(&Context))->postCollide(this);
    hkMonitorStream::mark("Et");
    FUN_141d9dd50(this, apDeferredReleaseColObjs);
    eWantState = hknpCharacterState::NoState;
    character->StairContactA.setSizeUnchecked(0);
}
}   // namespace f4m_141dcc1f0
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
