// src/f4staging/f4blk_141a70000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x141a721c0
namespace f4m_141a721c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
};

void FUN_141a72c10(Object*, void*, void*, void*);

void FUN_141a721c0(Object* apArg1, void* apArg2, void* apArg3)
{
    FUN_141a72c10(apArg1, apArg2, apArg3, &apArg1->m68);
}
}   // namespace f4m_141a721c0

// @f4 0x141a721d0
namespace f4m_141a721d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
};

void FUN_141a728c0(Object*, void*, void*, void*);

void FUN_141a721d0(Object* apArg1, void* apArg2, void* apArg3)
{
    FUN_141a728c0(apArg1, apArg2, apArg3, &apArg1->m68);
}
}   // namespace f4m_141a721d0

// @f4 0x141a721e0
namespace f4m_141a721e0 {
// An object holding a 16-byte vector at +0x50 (its earlier fields are not known here).
struct VectorHolder
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	__m128 m_vector;  // 50

	void FUN_141a721e0(const __m128& a_vector);
};

// Sets the vector.
void VectorHolder::FUN_141a721e0(const __m128& a_vector)
{
	m_vector = a_vector;
}
}   // namespace f4m_141a721e0

// @f4 0x141a721f0
namespace f4m_141a721f0 {
class hknpShape;
class hkBlockStreamAllocator;
class hkPrimaryCommandDispatcher;
class hkSecondaryCommandDispatcher;
class hknpActionManager;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpCollisionCacheManager;
class hknpCollisionDispatcher;
class hknpCollisionQueryDispatcherBase;
class hknpConstraintAtomSolver;
class hknpContactConstraintSolver;
class hknpDeactivationManager;
class hknpEventDispatcher;
class hknpInternalCommandProcessor;
class hknpMaterialLibrary;
class hknpModifierManager;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSpaceSplitter;

struct hknpBodyIdBaseDiscriminant;

struct hknpMotionIdBaseDiscriminant;

struct hknpMotionId : public hkHandle<hkUint32, 0x7fffffff, hknpMotionIdBaseDiscriminant>
{
};

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

class hknpBody
{
public:
    hkTransformf m_transform;
    hkUint32 m_flags;                       // bit 0/1: static/dynamic (body in use), bit 3: active (guess)
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint64 uiAabb50;                      // hkAabb16 m_aabb (16 bytes), not used here
    hkUint64 uiAabb58;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    hkUint32 m_broadPhaseId;
    hkUint16 m_materialId;
    hkUint8 m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance;
    hkUint16 m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkUint8 m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUint64 m_userData;

    hkBool32 isAddedToWorld() const { return m_broadPhaseId != 0xffffffff; }
};

class hknpBodyManager
{
public:
    class hknpWorld* m_world;
    void* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    // other body manager members, not used here
    uint64_t uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48;
    uint64_t uiUnknown50, uiUnknown58, uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78;
    uint64_t uiUnknown80, uiUnknown88, uiUnknown90, uiUnknown98, uiUnknownA0, uiUnknownA8;
    uint64_t uiUnknownB0, uiUnknownB8, uiUnknownC0;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    // holds read access for one scope (name is a guess)
    struct ReadScope
    {
        hknpThreadSafetyCheck& m_check;
        ReadScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ReadScope() { m_check.releaseReadAccess(); }
    };
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    // inertia, cage and solver fields, not used here
    uint64_t uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;           // local space
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;

    void _getAngularVelocity(hkVector4f& angularVelocityOut) const
    {
        angularVelocityOut._setRotatedDir(m_orientation, m_angularVelocity);
    }
};

class hknpMotionManager
{
public:
    uint64_t uiUnknown0;                    // meaning unknown
    hkArray<hknpMotion, hkContainerHeapAllocator> motionStore;     // motion storage (name is a guess)
    // other motion manager members, not used here
    uint64_t uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38, uiUnknown40;
};

class hknpWorld : public hkReferencedObject
{
public:
    void setBodyVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity, const hkVector4f& angularVelocity);
    void activateBody(hknpBodyId bodyId);

    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::ReadScope readScope(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpThreadSafetyCheck::ReadScope readScope(m_threadSafetyCheck);
        return m_motionManager.motionStore[motionId.value()];
    }

    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    // hknpConstraintManager m_constraintManager, not used here
    uint64_t uiUnknown120, uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140, uiUnknown148;
    hknpModifierManager* m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    hknpSimulation* m_simulation;
    hknpSpaceSplitter* m_spaceSplitter;
    hknpBroadPhase* m_broadPhase;
    // hkIntSpaceUtil m_intSpaceUtil, not used here
    uint64_t uiUnknown180, uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0, uiUnknown1A8;
    uint64_t uiUnknown1B0, uiUnknown1B8, uiUnknown1C0, uiUnknown1C8, uiUnknown1D0, uiUnknown1D8;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager* m_collisionCacheManager;
    hknpCollisionDispatcher* m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    // padding
    hkUint8 uiUnknown209;
    hkUint8 uiUnknown20A;
    hkUint8 uiUnknown20B;
    hkUint32 uiUnknown20C;
    // hkBlockStream<char> m_lastFrameContactData, not used here
    uint64_t uiUnknown210, uiUnknown218, uiUnknown220, uiUnknown228, uiUnknown230, uiUnknown238;
    uint64_t uiUnknown240, uiUnknown248, uiUnknown250, uiUnknown258, uiUnknown260, uiUnknown268;
    uint64_t uiUnknown270, uiUnknown278, uiUnknown280, uiUnknown288, uiUnknown290, uiUnknown298;
    uint64_t uiUnknown2A0, uiUnknown2A8, uiUnknown2B0, uiUnknown2B8, uiUnknown2C0, uiUnknown2C8;
    uint64_t uiUnknown2D0, uiUnknown2D8, uiUnknown2E0, uiUnknown2E8, uiUnknown2F0, uiUnknown2F8;
    uint64_t uiUnknown300, uiUnknown308;
    hkUint32 uiUnknown310;                  // m_contactSolverType (enum)
    hkUint32 uiUnknown314;                  // padding
    hknpContactConstraintSolver* m_contactSolver;
    hknpConstraintAtomSolver* m_constraintAtomSolver;
    // padding or unknown
    uint64_t uiUnknown328;
    // hknpSolverInfo m_solverInfo, not used here
    uint64_t uiUnknown330, uiUnknown338, uiUnknown340, uiUnknown348, uiUnknown350, uiUnknown358;
    uint64_t uiUnknown360, uiUnknown368, uiUnknown370, uiUnknown378, uiUnknown380, uiUnknown388;
    uint64_t uiUnknown390, uiUnknown398, uiUnknown3A0, uiUnknown3A8, uiUnknown3B0, uiUnknown3B8;
    uint64_t uiUnknown3C0, uiUnknown3C8, uiUnknown3D0, uiUnknown3D8, uiUnknown3E0, uiUnknown3E8;
    uint64_t uiUnknown3F0, uiUnknown3F8, uiUnknown400, uiUnknown408, uiUnknown410, uiUnknown418;
    uint64_t uiUnknown420, uiUnknown428, uiUnknown430, uiUnknown438, uiUnknown440, uiUnknown448;
    uint64_t uiUnknown450, uiUnknown458, uiUnknown460, uiUnknown468;
    hkBool m_enableSolverDynamicScheduling;
    // padding
    hkUint8 uiUnknown471;
    hkUint8 uiUnknown472;
    hkUint8 uiUnknown473;
    hkUint32 uiUnknown474;
    // hkArray<hknpSolverVelocity,hkContainerHeapAllocator> m_solverVelocities, not used here
    uint64_t uiUnknown478, uiUnknown480;
    // hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator> m_solverSumVelocities, not used here
    uint64_t uiUnknown488, uiUnknown490;
    hkBool m_deactivationEnabled;
    // padding
    hkUint8 uiUnknown499;
    hkUint8 uiUnknown49A;
    hkUint8 uiUnknown49B;
    hkUint32 uiUnknown49C;
    hknpDeactivationManager* m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    // padding
    hkUint8 uiUnknown4A9;
    hkUint8 uiUnknown4AA;
    hkUint8 uiUnknown4AB;
    hkUint32 uiUnknown4AC;
    // hknpWorldSignals m_signals, not used here
    uint64_t uiUnknown4B0, uiUnknown4B8, uiUnknown4C0, uiUnknown4C8, uiUnknown4D0, uiUnknown4D8;
    uint64_t uiUnknown4E0, uiUnknown4E8, uiUnknown4F0, uiUnknown4F8, uiUnknown500, uiUnknown508;
    uint64_t uiUnknown510, uiUnknown518, uiUnknown520, uiUnknown528, uiUnknown530, uiUnknown538;
    uint64_t uiUnknown540, uiUnknown548, uiUnknown550, uiUnknown558, uiUnknown560, uiUnknown568;
    uint64_t uiUnknown570, uiUnknown578, uiUnknown580, uiUnknown588, uiUnknown590;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
    hkUint64 m_userData;
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    // hkBitField m_dirtyMaterials, not used here
    uint64_t uiUnknown5E0, uiUnknown5E8, uiUnknown5F0;
    // hkBitField m_dirtyQualities, not used here
    uint64_t uiUnknown5F8, uiUnknown600, uiUnknown608;
    // hknpShapeManager m_shapeManager, not used here
    uint64_t uiUnknown610, uiUnknown618, uiUnknown620, uiUnknown628, uiUnknown630;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    hknpNullShapeTagCodec* m_nullShapeTagCodec;
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    // padding
    hkUint8 uiUnknown659;
    hkUint8 uiUnknown65A;
    hkUint8 uiUnknown65B;
    hkUint32 uiUnknown65C;
    hknpPostCollideTask* m_postCollideTask;
    hknpPostSolveTask* m_postSolveTask;
    hkUint32 uiUnknown670;                  // m_simulationStage (enum)
    hkUint32 uiUnknown674;                  // padding
    hknpSimulationContext* m_simulationContext;
    hknpActionManager* m_actionManager;
    hkUint8 uiUnknown688;                   // m_simulationType (enum)
    hkBool m_mergeEventsBeforeDispatch;
    hkUint8 uiUnknown68A;                   // m_leavingBroadPhaseBehavior (enum)
    // padding
    hkUint8 uiUnknown68B;
    hkUint32 uiUnknown68C;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpCharacterRigidBody : public hkReferencedObject
{
public:
    void setLinearVelocity(const hkVector4f& newVel, const hkSimdFloat32& timestep, hkBool forceActivate);
    void setLinearAccelerationToMassModifier(const hkVector4f& newAcc);

    hknpBodyId m_bodyId;
    const hknpShape* m_shape;
    hknpWorld* m_world;
};

// src: PC_PDB_2019 0x141a721f0
void hknpCharacterRigidBody::setLinearVelocity(const hkVector4f& newVel, const hkSimdFloat32& timestep, hkBool forceActivate)
{
    const hknpMotion& motion = m_world->getMotion(m_world->getBody(m_bodyId).m_motionId);

    if (!newVel.allEqual<3>(motion.m_linearVelocity, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
    {
        {
            hkVector4f currentAcc;
            currentAcc.setSub(newVel, motion.m_linearVelocity);
            currentAcc.mul(timestep.reciprocal());
            setLinearAccelerationToMassModifier(currentAcc);
        }
        {
            hkVector4f angVel;
            motion._getAngularVelocity(angVel);
            m_world->setBodyVelocity(m_bodyId, newVel, angVel);
        }
    }
    else if (forceActivate)
    {
        m_world->activateBody(m_bodyId);
    }
}
}   // namespace f4m_141a721f0

// @f4 0x141a724e0
namespace f4m_141a724e0 {
extern "C" void FUN_1414b2500(void* self);
extern "C" void FUN_1414b2640(void* self);
extern "C" void FUN_1414b31f0(void* self, uint32_t a, void* b, uint32_t c);

struct Cls_141a724e0 {
    uint8_t unk00[0x10];
    int32_t unk10;
    uint8_t unk14[0xc];
    void* unk20;
};

struct Sub_141a724e0 {
    uint8_t unk00[0x20];
    void* unk20;
};

extern "C" void FUN_141a724e0(Cls_141a724e0* self, void* src)
{
    Sub_141a724e0* sub = static_cast<Sub_141a724e0*>(self->unk20);
    int64_t idx = self->unk10;
    FUN_1414b2500(reinterpret_cast<uint8_t*>(sub) + 0x690);
    uint8_t* base = static_cast<uint8_t*>(sub->unk20);
    uint8_t* elem = base + (idx + idx * 8) * 0x10;
    FUN_1414b2640(reinterpret_cast<uint8_t*>(sub) + 0x690);
    uint8_t buf[0x40];
    __m128 v0 = _mm_load_ps(reinterpret_cast<const float*>(elem));
    _mm_store_ps(reinterpret_cast<float*>(buf), v0);
    __m128 v1 = _mm_load_ps(reinterpret_cast<const float*>(elem + 0x10));
    _mm_store_ps(reinterpret_cast<float*>(buf + 0x10), v1);
    __m128 v2 = _mm_load_ps(reinterpret_cast<const float*>(elem + 0x20));
    _mm_store_ps(reinterpret_cast<float*>(buf + 0x20), v2);
    __m128 v3 = _mm_load_ps(reinterpret_cast<const float*>(elem + 0x30));
    _mm_store_ps(reinterpret_cast<float*>(buf + 0x30), v3);
    __m128 v4 = _mm_load_ps(reinterpret_cast<const float*>(src));
    _mm_store_ps(reinterpret_cast<float*>(buf + 0x30), v4);
    FUN_1414b31f0(self->unk20, static_cast<uint32_t>(self->unk10), buf, 1);
}
}   // namespace f4m_141a724e0

// @f4 0x141a725c0
namespace f4m_141a725c0 {
// Same code as 0x141f6acc0 (matched). Original name unknown.
struct Obj {
    char m_pad_0x0[0x70];
    int m_value;
};

void FUN_141a725c0(Obj* self) { self->m_value = 0; }
}   // namespace f4m_141a725c0

// @f4 0x141a72890
namespace f4m_141a72890 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_141a72890;
struct Object2_141a72890;

struct Object_141a72890
{
    uint8_t pad0[0x28];
    Object2_141a72890* m28; // +0x28
};

struct Object2_141a72890
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6(void*);
};


void FUN_141a72890(Object_141a72890* apArg1)
{
    if (apArg1->m28 != 0)
    {
        apArg1->m28->vf6(apArg1);
        return;
    }
}
}   // namespace f4m_141a72890

// @f4 0x141a728b0
namespace f4m_141a728b0 {
// Same code as 0x1400d9800 (matched). Original name unknown.
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
};

void FUN_141a728b0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s4();
    return;
}
}   // namespace f4m_141a728b0
