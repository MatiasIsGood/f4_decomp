// src/f4staging/f4blk_1418d0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418d7060
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1418d7060 {
#define hkSse_floatTwo DAT_142db9e90
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {};
struct hknpMotionId
    : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
};
struct hknpBody {
  char transform[64];
  unsigned m_flags;
  char bodyState[36];
  hknpMotionId m_motionId;
  char motionState[36];
};
struct hknpMotion {
  hkVector4f m_centerOfMassAndMassFactor;
  hkQuaternionf m_orientation;
  hkHalf m_inverseInertia[4];
  char solverState[23];
  unsigned char m_spaceSplitterWeight;
  hkVector4f m_velocities[4];
};
struct hkSimplePropertyValue {
  hkUint64 m_data;
  hkSimplePropertyValue() {}
  hkSimplePropertyValue(hkUint64 value) : m_data(value) {}
  void setReal(float value) {
    m_data = *reinterpret_cast<const unsigned *>(&value);
  }
};
class hknpBodyManager {
public:
  struct PropertyBuffer {
    int m_bufferSize, m_propertySize;
    unsigned *bits;
    char occupancyState[8];
    unsigned m_numBits;
    hkUint64 *m_properties;
  };
};
extern void *FUN_1416e6080(void *, unsigned short, void *);
struct ReadAccess {
  hknpThreadSafetyCheck &owner;
  ReadAccess(hknpThreadSafetyCheck &c) : owner(c) { owner.acquireReadAccess(); }
  ~ReadAccess() { owner.releaseReadAccess(); }
};
class hknpWorld {
public:
  char worldHeader[32];
  hkArray<hknpBody> m_bodies;
  char bodyManager[40];
  char m_propertyMap[136];
  hkArray<hknpMotion> m_motions;
  char motionAllocation[20];
  unsigned m_peakMotionIndex;
  char simulationState[1416];
  hknpThreadSafetyCheck m_threadSafetyCheck;
  __forceinline hkBool32 valid(hknpBodyId id) {
    ReadAccess lock(m_threadSafetyCheck);
    hkBool32 result = id.value() < unsigned(m_bodies.getCapacity()) &&
                      (m_bodies[int(id.value())].m_flags & 3) != 0;

    return result;
  }
  __forceinline const hknpBody &getBody(hknpBodyId id) {
    ReadAccess lock(m_threadSafetyCheck);
    const hknpBody &body = m_bodies[int(id.value())];

    return body;
  }
  __forceinline const hknpMotion &getMotion(hknpMotionId id) {
    ReadAccess lock(m_threadSafetyCheck);
    const hknpMotion &motion = m_motions[int(id.value())];

    return motion;
  }
  template <class T>
  __forceinline const T *getProperty(hknpBodyId id, unsigned short key) {
    ReadAccess lock(m_threadSafetyCheck);
    hknpBodyManager::PropertyBuffer *p =
        static_cast<hknpBodyManager::PropertyBuffer *>(
            FUN_1416e6080(m_propertyMap, key, 0));
    const T *result;
    if (p && p->m_numBits > id.value() &&
        ((p->bits[int(id.value()) >> 5] >> (id.value() & 31)) & 1))
      result = reinterpret_cast<const T *>(p->m_properties) + id.value();
    else
      result = 0;

    return result;
  }
};
template <class Id> class hkbnpRefCountedId : public hkReferencedObject {
public:
  Id m_id;
};
class hkbnpPhysicsInterface : public hkReferencedObject {
  void *m_spatialQueries;
  hknpWorld *m_world;

protected:
  virtual hkSimplePropertyValue getRigidBodyPropertyImpl(hkReferencedObject *,
                                                         unsigned short) const;
};
// src: PC_PDB_2019 0x1418d7060
hkSimplePropertyValue
hkbnpPhysicsInterface::getRigidBodyPropertyImpl(hkReferencedObject *handle,
                                                unsigned short key) const {
  if (!m_world)
    return hkSimplePropertyValue(0);
  hknpBodyId id = static_cast<hkbnpRefCountedId<hknpBodyId> *>(handle)->m_id;
  if (id.value() == 0x7fffffff || !m_world->valid(id))
    return hkSimplePropertyValue(0);
  if (key == 0x1403) {
    hknpMotionId motionId = m_world->getBody(id).m_motionId;
    if (motionId.value() <= m_world->m_peakMotionIndex &&
        m_world->m_motions[int(motionId.value())].m_spaceSplitterWeight) {
      hkVector4f inertia;
      inertia.load<4>(m_world->getMotion(motionId).m_inverseInertia);
      hkSimdFloat32 mass;
      mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(
          inertia.getComponent<3>());
      hkSimplePropertyValue result;
      result.setReal(mass.getReal());
      return result;
    }
  } else if (key == 0x1404) {
    const hkUint64 *value = m_world->getProperty<hkUint64>(id, key);
    return hkSimplePropertyValue(value ? *value : 0);
  }
  const hkSimplePropertyValue *value =
      m_world->getProperty<hkSimplePropertyValue>(id, key);
  return (!value ? hkSimplePropertyValue(0)
                 : hkSimplePropertyValue(value->m_data));
}
}   // namespace f4m_1418d7060
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1418d7300
namespace f4m_1418d7300 {
struct hknpBodyId {
    __forceinline hkUint32 value() const { return m_serialAndIndex; }
    __forceinline hkBool32 isValid() const { return m_serialAndIndex != 0x7fffffff; }

    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    hkUint32 m_state;
};

struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

struct hknpWriteAccessScope {
    __forceinline hknpWriteAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireWriteAccess(); }
    __forceinline ~hknpWriteAccessScope() { m_check->releaseWriteAccess(); }
    hknpThreadSafetyCheck* m_check;
};

struct hkSimplePropertyValue {
    hkUint64 m_data;
};

class hknpBody {
public:
    __forceinline hkBool32 isValid() const { return m_flags & 3; }

    hkTransformf m_transform;    // 0x00
    hkUint32 m_flags;            // 0x40
    hkUint8 m_rest[0x4c];        // to 0x90
};

class hknpBodyManager {
public:
    template <typename T>
    void setProperty(hknpBodyId bodyId, hkUint16 key, const T& value);

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }

    hkUint8 m_reserved00[0x10];
    hkArray<hknpBody> m_bodies;   // world + 0x20
};

class hknpWorld : public hkReferencedObject {
public:
    template <typename T>
    __forceinline void setBodyProperty(hknpBodyId bodyId, hkUint16 key, const T& value)
    {
        hknpWriteAccessScope scope(&m_threadSafetyCheck);
        m_bodyManager.setProperty<T>(bodyId, key, value);
    }

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    hknpBodyManager m_bodyManager;                          // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690
};

// The physics-side object behind a behaviour rigid-body handle.
class hkbnpRigidBody : public hkReferencedObject {
public:
    hknpBodyId m_bodyId;   // 0x10
};

class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    virtual void setRigidBodyPropertyImpl(hkReferencedObject* handle, hkUint16 key, hkSimplePropertyValue value) const;

    hkUint8 m_reserved10[0x8];
    hknpWorld* m_world;   // 0x18
};

// src: PC_PDB_2019 0x1418d7300
void hkbnpPhysicsInterface::setRigidBodyPropertyImpl(hkReferencedObject* handle, hkUint16 key, hkSimplePropertyValue value) const
{
    if (m_world) {
        const hknpBodyId bodyId = static_cast<hkbnpRigidBody*>(handle)->m_bodyId;
        if (bodyId.isValid() && m_world->isBodyValid(bodyId))
            m_world->setBodyProperty(bodyId, key, value);
    }
}
}   // namespace f4m_1418d7300

// @f4 0x1418d73d0
#pragma push_macro("g_vectorfConstants")
namespace f4m_1418d73d0 {
#define g_vectorfConstants DAT_143828450

typedef hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> hknpBodyId;
typedef hkHandle<unsigned, 0x7fffffff, struct hknpConstraintIdDiscriminant> hknpConstraintId;
template<class Id> struct hkbnpRefCountedId : hkReferencedObject { Id m_id; };
class hkLocalFrame {
public:
    void getTransformToRoot(hkTransformf&) const;
    void getPositionInRoot(hkVector4f&) const;
};
struct hkbConstraintSetup {
    enum Type { BALL_AND_SOCKET, RAGDOLL };
    hkEnum<Type, hkInt8> m_type;
};
struct hkbConstraintInstanceSetup {
    hkbnpRefCountedId<hknpBodyId>* m_rigidBodyA;
    hkbnpRefCountedId<hknpBodyId>* m_rigidBodyB;
    const hkLocalFrame* m_frame;
};

struct hknpBody {
    hkTransformf m_transform;
    unsigned m_flags;
    char m_shapeProperties[40];
    unsigned m_addedToWorldFlags;
    char m_motionProperties[32];
};
class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};
struct ReadAccess {
    hknpThreadSafetyCheck& check;
    ReadAccess(hknpThreadSafetyCheck& check) : check(check) { check.acquireReadAccess(); }
    ~ReadAccess() { check.releaseReadAccess(); }
};
class hknpConstraintCinfo {
public:
    hkRefPtr<hkReferencedObject> m_constraintData;
    hknpBodyId m_bodyA, m_bodyB;
    unsigned char m_flags;
    hknpConstraintCinfo() : m_flags(0) {}
};
class hknpWorld {
public:
    char m_header[32];
    hkArray<hknpBody> m_bodies;
    char m_simulationState[0x690-0x30];
    hknpThreadSafetyCheck m_threadSafetyCheck;
    __forceinline hkBool32 isBodyValid(hknpBodyId id) {
        ReadAccess lock(m_threadSafetyCheck);
        hkBool32 valid = id.isValid() && id.m_value < unsigned(m_bodies.getCapacity()) &&
                     (m_bodies[int(id.m_value)].m_flags & 3);
        return valid;
    }
    __forceinline hkBool32 isBodyAdded(hknpBodyId id) {
        ReadAccess lock(m_threadSafetyCheck);
        hkBool32 added = isBodyValid(id) && m_bodies[int(id.m_value)].m_addedToWorldFlags + 1u;
        return added;
    }
    hknpConstraintId createConstraint(const hknpConstraintCinfo&);
};
class hkpRagdollConstraintData : public hkReferencedObject {
public:
    hkpRagdollConstraintData();
    void setInBodySpace(const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&);
    char m_localAtoms[0x138-16];
    float m_twistMin, m_twistMax;
    char m_coneAtom[0x15c-0x140];
    float m_coneMax;
    char m_planeAtom[0x178-0x160];
    float m_planeMin, m_planeMax;
    char m_ballSocketAtom[0x20];
};
class hkpBallAndSocketConstraintData : public hkReferencedObject {
public:
    hkpBallAndSocketConstraintData();
    void setInBodySpace(const hkVector4f&, const hkVector4f&);
    char m_atoms[0x60];
};
class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    void* m_spatialInterface;
    hknpWorld* m_world;
    hkbnpRefCountedId<hknpConstraintId>* createHandle(hknpConstraintId) const;
protected:
    virtual hkReferencedObject* createConstraintImpl(const hkbConstraintSetup&, const hkbConstraintInstanceSetup&);
};
extern int FUN_1416ddfb0(int, const char*, const char*, int);
extern void FUN_1400273b0(const hkReferencedObject*);
extern const hkVector4f DAT_142c68f30;
extern const hkVector4f DAT_142c66a90;

// src: PC_PDB_2019 0x1418d73d0
hkReferencedObject* hkbnpPhysicsInterface::createConstraintImpl(const hkbConstraintSetup& setup, const hkbConstraintInstanceSetup& instanceSetup) {
    hkbnpRefCountedId<hknpBodyId>* bodyA = instanceSetup.m_rigidBodyA;
    hkbnpRefCountedId<hknpBodyId>* bodyB = instanceSetup.m_rigidBodyB;
    if (!m_world || !bodyA->m_id.isValid() || !bodyB->m_id.isValid() ||
        !m_world->isBodyAdded(bodyA->m_id) || !m_world->isBodyAdded(bodyB->m_id)) {
        char buffer[512];
        hkErrStream message(buffer, sizeof(buffer));
        message << "Stored rigid body is no longer valid.";
        FUN_1416ddfb0(0x22440081, buffer, "hkbnpPhysicsInterface.cpp", 1296);
        return 0;
    }
    hkReferencedObject* data;
    switch (setup.m_type) {
    case hkbConstraintSetup::RAGDOLL: {
        hkTransformf a, b;
        if (!instanceSetup.m_frame) a.setIdentity();
        else instanceSetup.m_frame->getTransformToRoot(a);
        if (!instanceSetup.m_frame) b.setIdentity();
        else instanceSetup.m_frame->getTransformToRoot(b);
        hkVector4f twist = DAT_142c68f30, plane = DAT_142c66a90;
        hkVector4f twistA, twistB, planeA, planeB;
        twistA.setRotatedDir(a.getRotation(), twist);
        twistB.setRotatedDir(b.getRotation(), twist);
        planeA.setRotatedDir(a.getRotation(), plane);
        planeB.setRotatedDir(b.getRotation(), plane);
        hkVector4f pivotA = a.getTranslation(), pivotB = b.getTranslation();
        hkpRagdollConstraintData* ragdoll = new hkpRagdollConstraintData;
        ragdoll->setInBodySpace(pivotA, pivotB, planeA, planeB, twistA, twistB);
        ragdoll->m_twistMin = ragdoll->m_twistMax = 0;
        ragdoll->m_planeMin = ragdoll->m_planeMax = 0;
        ragdoll->m_coneMax = 0;
        data = ragdoll;
        break;
    }
    case hkbConstraintSetup::BALL_AND_SOCKET: {
        hkVector4f pivotA, pivotB;
        if (!instanceSetup.m_frame) pivotA.setZero();
        else instanceSetup.m_frame->getPositionInRoot(pivotA);
        if (!instanceSetup.m_frame) pivotB.setZero();
        else instanceSetup.m_frame->getPositionInRoot(pivotB);
        hkpBallAndSocketConstraintData* ball = new hkpBallAndSocketConstraintData;
        ball->setInBodySpace(pivotA, pivotB);
        data = ball;
        break;
    }
    default:
        return 0;
    }
    hknpConstraintCinfo info;
    info.m_constraintData = data;
    info.m_bodyA = bodyA->m_id;
    info.m_bodyB = bodyB->m_id;
    hknpConstraintId constraint = m_world->createConstraint(info);
    FUN_1400273b0(data);
    return createHandle(constraint);
}
}   // namespace f4m_1418d73d0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1418d7bb0
namespace f4m_1418d7bb0 {
class hkTaskQueue : public hkReferencedObject {};
class hkThreadPool : public hkReferencedObject {};
class hkBlockStreamAllocator : public hkReferencedObject {};
class hkFixedBlockStreamAllocator : public hkBlockStreamAllocator {
  char m_blockStorage[96];

public:
  hkFixedBlockStreamAllocator(int);
};
class hkCriticalSection {
  void *m_section[5];

public:
  hkCriticalSection(int);
  void *operator new(hk_size_t n) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(int(n));
  }
  void operator delete(void *p, hk_size_t n) {
    hkMemoryRouter::getInstance().heap().blockFree(p, int(n));
  }
};
class hknpWorld;
struct hknpBodyId {
  unsigned m_value;
};
struct hknpBodyCinfo;
typedef hkHandle<unsigned, 0x7fffffff, struct hknpConstraintIdDiscriminant>
    hknpConstraintId;
template <class A, class B> struct hkSignal2 {
  struct Slot;
  Slot *m_slots;
  template <class C, class Method> Slot *subscribe(C *, Method, const char *);
};
template <class A, class B, class D> struct hkSignal3 {
  struct Slot;
  Slot *m_slots;
  template <class C, class Method> Slot *subscribe(C *, Method, const char *);
};
struct hknpWorldSignals {
  void *m_worldSignals[4];
  hkSignal3<hknpWorld *, const hknpBodyCinfo *, hknpBodyId> m_bodyCreated;
  void *m_bodySignals[2];
  hkSignal2<hknpWorld *, hknpBodyId> m_bodyDestroyed;
  void *m_motionAndConstraintSignals[13];
  hkSignal2<hknpWorld *, hknpConstraintId> m_constraintDestroyed;
};
class hknpWorld : public hkReferencedObject {
  char m_worldState[1184];

public:
  hknpWorldSignals m_signals;
};
class hkbSpatialQueryInterface {
public:
  virtual ~hkbSpatialQueryInterface();
};
class hkbPhysicsInterface : public hkReferencedObject,
                            public hkbSpatialQueryInterface {};
class __multiple_inheritance hkbnpPhysicsInterface;
class hkbnpPhysicsInterface : public hkbPhysicsInterface {
  hkRefPtr<hknpWorld> m_world;
  hkRefPtr<hkTaskQueue> m_taskQueue;
  hkRefPtr<hkThreadPool> m_threadPool;
  hkRefPtr<hkBlockStreamAllocator> m_stepLocalAllocator;
  char m_multiThreadCheck[16];
  hkCriticalSection *m_criticalSection;

protected:
  void init(hknpWorld *, hkTaskQueue *, hkThreadPool *,
            hkBlockStreamAllocator *);

public:
  void FUN_1418d4ac0(hknpWorld *, hknpBodyId);
  void FUN_1418d4b00(hknpWorld *, hknpConstraintId);
  void onBodyCreatedSignal(hknpWorld *, const hknpBodyCinfo *, hknpBodyId);
};
// src: PC_PDB_2019 0x1418d7bb0
void hkbnpPhysicsInterface::init(
    hknpWorld *world, hkTaskQueue *taskQueue, hkThreadPool *threadPool,
    hkBlockStreamAllocator *stepLocalStreamAllocator) {
  m_world = world;
  m_taskQueue = taskQueue;
  m_threadPool = threadPool;
  m_criticalSection = 0;
  if (m_world) {
    m_criticalSection = new hkCriticalSection(0);
    if (!stepLocalStreamAllocator)
      m_stepLocalAllocator.setAndDontIncrementRefCount(
          new hkFixedBlockStreamAllocator(2 * 1024 * 1024));
    else
      m_stepLocalAllocator = stepLocalStreamAllocator;
    m_world->m_signals.m_bodyDestroyed.subscribe(
        this, &hkbnpPhysicsInterface::FUN_1418d4ac0, "hkbnpPhysicsInterface");
    m_world->m_signals.m_constraintDestroyed.subscribe(
        this, &hkbnpPhysicsInterface::FUN_1418d4b00, "hkbnpPhysicsInterface");
    m_world->m_signals.m_bodyCreated.subscribe(
        this, &hkbnpPhysicsInterface::onBodyCreatedSignal,
        "hkbnpPhysicsInterface");
  }
}
}   // namespace f4m_1418d7bb0
