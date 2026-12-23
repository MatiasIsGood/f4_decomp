// src/f4staging/f4blk_1407d0000_8_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1407d8e80
#pragma push_macro("g_vectorfConstants")
namespace f4m_1407d8e80 {
#define g_vectorfConstants DAT_143828450

extern __declspec(thread) bool DAT_146a8d539;       // thread is inside a physics step

struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {};
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
struct hknpMotionPropertiesId : hkHandle<unsigned short, 0xffff, struct hknpMotionPropertiesIdDiscriminant> {};
struct hknpBody {
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const void* m_shape;
    hkUint16 m_aabb[8];
    hknpBodyId m_id, m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned m_broadPhaseId;
    unsigned char m_collisionProperties[24];
    hkUlong m_userData;
};
class hknpMotion {
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkUint16 m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    unsigned m_solverId;
    hkUint16 m_linearVelocityCage[3], m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    char m_motionState[0x80 - 0x3a];
};
class __declspec(align(16)) hknpMotionProperties {
public:
    unsigned m_isExclusive, m_flags;
    float m_gravityFactor;
    char m_propertiesState[0x40 - 12];
};
struct hknpMotionPropertiesLibrary {
    char m_signals[40];
    hkArray<hknpMotionProperties> m_entries;
    hknpMotionPropertiesId addEntry(const hknpMotionProperties& motionProperties);
};
class hknpThreadSafetyCheck {
  public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};
struct ReadAccess {
    hknpThreadSafetyCheck& m_owner;
    ReadAccess(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
    ~ReadAccess() { m_owner.releaseReadAccess(); }
};
struct WriteAccess {
    hknpThreadSafetyCheck& m_owner;
    WriteAccess(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireWriteAccess(); }
    ~WriteAccess() { m_owner.releaseWriteAccess(); }
};
struct hknpBodyManager {
    void* m_world;
    void* m_motionManager;
    hkArray<hknpBody> m_bodies;
    char m_state[168];
};
struct hknpMotionManager {
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion> m_motions;
};
struct hknpWorld {
    char m_referenceObject[16];
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    char m_simulationState[1248];
    hknpMotionPropertiesLibrary* m_motionPropertiesLibrary;
    char m_worldSettings[184];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpBody& getBody(hknpBodyId id) const {
        ReadAccess read(m_threadSafetyCheck);
        const hknpBody& body = m_bodyManager.m_bodies[int(id.value())];
        return body;
    }
    __forceinline const hknpMotion& getMotion(hknpMotionId id) const {
        ReadAccess read(m_threadSafetyCheck);
        const hknpMotion& motion = m_motionManager.m_motions[int(id.value())];
        return motion;
    }
    __forceinline hknpMotionPropertiesLibrary* getMotionPropertiesLibrary() const {
        ReadAccess read(m_threadSafetyCheck);
        hknpMotionPropertiesLibrary* library = m_motionPropertiesLibrary;
        return library;
    }
    __forceinline hknpMotionPropertiesLibrary* accessMotionPropertiesLibrary() {
        WriteAccess write(m_threadSafetyCheck);
        getMotionPropertiesLibrary();
        return m_motionPropertiesLibrary;
    }
};
class hknpBSWorld : public hknpWorld {
  public:
    void activateBody(hknpBodyId id);
    hknpMotion& accessMotion(hknpMotionId id);
};
extern void FUN_141d6d890(hknpBSWorld const* self);
extern void FUN_141d6d8f0(hknpBSWorld const* self);
extern void FUN_141d6d8b0(hknpBSWorld const* self);

struct WorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld* world;
    Mode mode;
    WorldLock(hknpBSWorld* w) : world(w), mode(Write)
    {
        if (!DAT_146a8d539) {
            FUN_141d6d890(world);
        } else {
            world = 0;
            mode = None;
        }
    }
    ~WorldLock()
    {
        if (world) {
            if (mode == Read)
                FUN_141d6d8f0(world);
            else
                FUN_141d6d8b0(world);
        }
    }
};

struct WaterManagerState {
    char m_state[0x148];
    hknpBodyId m_ignoredBodyId;
};
extern WaterManagerState* DAT_1458ceb28;

// src: PC_PDB_2019 0x1407d8e80
void FUN_1407d8e80(hknpBSWorld* apPhysicsWorld, hknpBodyId aBodyId, float aGravityFactor)
{
    const hknpBody& body = apPhysicsWorld->getBody(aBodyId);
    if ((body.m_flags & 3) && (body.m_flags & 8) && (body.m_collisionFilterInfo & 0x7f) != 0x1e
        && DAT_1458ceb28->m_ignoredBodyId.m_value != aBodyId.m_value) {
        const hknpMotion& motion = apPhysicsWorld->getMotion(body.m_motionId);
        const hknpMotionPropertiesLibrary* library = apPhysicsWorld->getMotionPropertiesLibrary();
        hknpMotionProperties motionProperties = library->m_entries[motion.m_motionPropertiesId.value()];
        if (motionProperties.m_gravityFactor != aGravityFactor) {
            WorldLock lock(apPhysicsWorld);
            apPhysicsWorld->activateBody(aBodyId);
            hknpMotion& accessed = apPhysicsWorld->accessMotion(body.m_motionId);
            motionProperties.m_gravityFactor = aGravityFactor;
            accessed.m_motionPropertiesId = apPhysicsWorld->accessMotionPropertiesLibrary()->addEntry(motionProperties);
        }
    }
}
}   // namespace f4m_1407d8e80
#pragma pop_macro("g_vectorfConstants")
