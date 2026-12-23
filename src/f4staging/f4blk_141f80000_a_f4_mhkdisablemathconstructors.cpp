// src/f4staging/f4blk_141f80000_a_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f8ad10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace f4m_141f8ad10 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants DAT_143828450
class hknpShape : public hkReferencedObject {};
class hknpSphereShape : public hknpShape {
public:
  static hknpSphereShape *createSphereShape(const hkVector4f &, float);
};
class hkLocalFrame : public hkReferencedObject {};
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {};
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
struct hknpMaterialId : hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant> {};
struct hknpMotionPropertiesId
    : hkHandle<unsigned short, 0xffff, struct hknpMotionPropertiesIdDiscriminant> {
  enum Preset { DYNAMIC = 1 };
};
struct hknpBodyQualityId : hkHandle<hkUint8, 255, struct hknpBodyQualityIdBaseDiscriminant> {};
struct hknpBody {
  enum SpuFlagsEnum { DEFAULT_SPU_FLAGS = 0 };
};
struct hknpCollisionFlags : hkFlags<void, int> {};
struct hknpBodyCinfo {
  hknpBodyCinfo();
  const hknpShape *m_shape;
  hknpBodyId m_reservedBodyId;
  hknpMotionId m_motionId;
  hknpBodyQualityId m_qualityId;
  hknpMaterialId m_materialId;
  unsigned m_collisionFilterInfo;
  hknpCollisionFlags m_flags;
  float m_collisionLookAheadDistance;
  hkStringPtr m_name;
  hkUlong m_userData;
  hkVector4f m_position;
  hkQuaternionf m_orientation;
  hkFlags<hknpBody::SpuFlagsEnum, hkUint8> m_spuFlags;
  hkRefPtr<hkLocalFrame> m_localFrame;
};
struct hknpMotionCinfo {
  hknpMotionCinfo();
  void initializeWithMass(const hknpBodyCinfo *, int, float);
  hknpMotionPropertiesId m_motionPropertiesId;
  hkBool m_enableDeactivation;
  float m_inverseMass;
  float m_massFactor;
  float m_maxLinearAccelerationDistancePerStep;
  float m_maxRotationToPreventTunneling;
  hkVector4f m_inverseInertiaLocal;
  hkVector4f m_centerOfMassWorld;
  hkQuaternionf m_orientation;
  hkVector4f m_linearVelocity;
  hkVector4f m_angularVelocity;
};
class hknpMaterial {
public:
  hknpMaterial();
  hkStringPtr m_name;
  unsigned m_isExclusive;
  hknpCollisionFlags m_flags;
  unsigned char m_triggerType, m_triggerManifoldTolerance;
  hkHalf m_dynamicFriction, m_staticFriction, m_restitution;
  unsigned char m_frictionCombinePolicy, m_restitutionCombinePolicy;
  hkHalf m_weldingTolerance;
  float m_maxContactImpulse, m_fractionOfClippedImpulseToApply;
  unsigned char m_massChangerCategory;
  hkHalf m_massChangerHeavyObjectFactor, m_softContactForceFactor, m_softContactDampFactor;
  unsigned char m_softContactSeperationVelocity;
  class hknpSurfaceVelocity *m_surfaceVelocity;
  hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;
  hkUlong m_userData;
  hkBool m_isShared;
};
class hknpMotionProperties {
public:
  unsigned m_isExclusive;
  unsigned m_flags;
  float m_gravityFactor, m_timeFactor, m_maxLinearSpeed, m_maxAngularSpeed;
  float m_linearDamping, m_angularDamping;
  float m_solverStabilizationSpeedThreshold, m_solverStabilizationSpeedReduction, m_maxDistSqrd,
      m_maxRotSqrd, m_invBlockSize;
  short m_pathingUpperThreshold, m_pathingLowerThreshold;
  unsigned char m_numDeactivationFrequencyPasses, m_deactivationVelocityScaleSquare,
      m_minimumPathingVelocityScaleSquare, m_spikingVelocityScaleThresholdSquared,
      m_minimumSpikingVelocityScaleSquared;
  explicit hknpMotionProperties(hknpMotionPropertiesId::Preset preset) : m_isExclusive(0) {
    setPreset(preset, 9.81f, 1.0f);
  }
  void setPreset(hknpMotionPropertiesId::Preset, float, float);
};
class hknpMaterialLibrary : public hkReferencedObject {
public:
  hknpMaterialId addEntry(const hknpMaterial &);
};
class hknpMotionPropertiesLibrary : public hkReferencedObject {
public:
  hknpMotionPropertiesId addEntry(const hknpMotionProperties &);
};
class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
  void acquireWriteAccess();
  void releaseWriteAccess();
  void checkRead() { Accessor<0> read(*this); }
  template <int WRITE> struct Accessor {
    hknpThreadSafetyCheck &m_owner;
    explicit Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) {
      if (WRITE)
        m_owner.acquireWriteAccess();
      else
        m_owner.acquireReadAccess();
    }
    ~Accessor() {
      if (WRITE)
        m_owner.releaseWriteAccess();
      else
        m_owner.releaseReadAccess();
    }
  };
};
namespace hknpActivationMode {
enum Enum { ACTIVATE = 1 };
}
typedef hknpThreadSafetyCheck::Accessor<1> WriteAccess;

class hknpWorld : public hkReferencedObject {
public:
  enum AdditionMode { ADD_IMMEDIATELY = 2 };
  enum AdditionFlagsEnum { DEFAULT_FLAGS = 0 };
  char m_managersAndSimulation[0x5a0];
  hkVector4f m_gravity;
  void *m_defaultModifierSet;
  hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
  hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
  char m_qualityAndDispatchState[0xb8];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  const hkVector4f &getGravity() const {
    m_threadSafetyCheck.checkRead();
    return m_gravity;
  }
  hknpMotionId createMotion(const hknpMotionCinfo &);
  hknpBodyId createBody(const hknpBodyCinfo &, AdditionMode,
                        hkFlags<AdditionFlagsEnum, unsigned char>);
  __forceinline hknpBodyId createDynamicBody(const hknpBodyCinfo &body,
                                             const hknpMotionCinfo &motion, AdditionMode mode,
                                             hkFlags<AdditionFlagsEnum, unsigned char> flags) {
    WriteAccess access(m_threadSafetyCheck);
    m_threadSafetyCheck.checkRead();
    hknpBodyCinfo copy(body);
    copy.m_motionId = createMotion(motion);
    return createBody(copy, mode, flags);
  }
  void destroyBodies(const hknpBodyId *, int, hknpActivationMode::Enum);
  hknpMaterialLibrary *accessMaterialLibrary() {
    WriteAccess write(m_threadSafetyCheck);
    m_threadSafetyCheck.checkRead();
    return m_materialLibrary;
  }
  hknpMotionPropertiesLibrary *accessMotionPropertiesLibrary() {
    WriteAccess write(m_threadSafetyCheck);
    m_threadSafetyCheck.checkRead();
    return m_motionPropertiesLibrary;
  }
};
class hknpFirstPersonGunBulletListener : public hkReferencedObject {
public:
  virtual ~hknpFirstPersonGunBulletListener();

  // The first two callbacks receive a body ID and a world. The last receives two vectors.
  virtual void bulletCreatedCallback(hknpBodyId, hknpWorld *);
  virtual void bulletDeletedCallback(hknpBodyId, hknpWorld *);
  virtual void fireGunCallback(const hkVector4f &, const hkVector4f &);
};
template <class T> class hkQueue {
public:
  T *m_data;
  int m_capacity, m_head, m_tail, m_elementsInUse;
  void setCapacity(int);
  void enqueue(const T &id) {
    if (m_elementsInUse >= m_capacity) {
      if (m_capacity == 0)
        setCapacity(8);
      else
        setCapacity(m_capacity + m_capacity);
    }
    if (m_tail == m_capacity)
      m_tail = 0;
    m_data[m_tail++] = id;
    ++m_elementsInUse;
  }
  T dequeue() {
    T result = m_data[m_head++];
    if (m_head == m_capacity)
      m_head = 0;
    --m_elementsInUse;
    return result;
  }
};
class hknpFirstPersonGun : public hkReferencedObject {
public:
  unsigned char m_type;
  hkStringPtr m_name;
  unsigned char m_keyboardKey;
  hkArray<hknpFirstPersonGunBulletListener *> m_listeners;
  unsigned m_collisionFilterInfo;
  struct SweepSphereOut {
    hkVector4f m_position, m_normal;
    unsigned m_shapeKey;
    hknpBodyId m_bodyId;
  };
  static hkResult sweepSphere(const hknpWorld *, const hkVector4f &, float, const hkVector4f &,
                              SweepSphereOut &, unsigned);
  static void calcVelocityToTarget(const hkVector4f &, const hkVector4f &, const hkVector4f &,
                                   float, hkVector4f &);
};
extern const float DAT_142c4b1cc;
class hknpBallGun : public hknpFirstPersonGun {
public:
  virtual void fireGun(hknpWorld *, const hkTransformf &);
  float m_bulletRadius, m_bulletVelocity, m_bulletMass, m_damageMultiplier;
  int m_maxBulletsInWorld;
  hkVector4f m_bulletOffsetFromCenter;
  hkQueue<hknpBodyId> *m_addedBodyIds;
  hknpMaterialId m_materialId;
  hknpMotionPropertiesId m_motionPropertiesId;
  hkRefPtr<hknpShape> m_bulletShape;
  unsigned m_raiseContactEvents;
};
// src: PC_PDB_2019 0x141f8ad10
void hknpBallGun::fireGun(hknpWorld *world, const hkTransformf &viewTransform) {
  hkVector4f from = viewTransform.getTranslation();
  hkVector4f direction = viewTransform.getColumn<0>();
  hkVector4f sweepStart, sweepEnd;
  sweepStart.setAdd(from, direction);
  const float distance = DAT_142c4b1cc;
  sweepEnd.setAddMul(sweepStart, direction, hkSimdReal::fromFloat(distance));
  if (!m_materialId.isValid()) {
    hknpMaterial mtl;
    mtl.m_restitution.setZero();
    mtl.m_dynamicFriction.setOne();
    m_materialId = world->accessMaterialLibrary()->addEntry(mtl);
  }
  if (!m_motionPropertiesId.isValid()) {
    hknpMotionProperties mpi(hknpMotionPropertiesId::DYNAMIC);
    mpi.m_linearDamping = 0;
    mpi.m_angularDamping = 0.4f;
    m_motionPropertiesId = world->accessMotionPropertiesLibrary()->addEntry(mpi);
  }
  if (!m_bulletShape.val()) {
    hkVector4f vZero;
    vZero.setZero();
    m_bulletShape.setAndDontIncrementRefCount(
        hknpSphereShape::createSphereShape(vZero, m_bulletRadius));
  }
  hknpBodyCinfo bi;
  bi.m_shape = m_bulletShape.val();
  bi.m_qualityId.m_value = 11;
  bi.m_materialId = m_materialId;
  bi.m_position.setAdd(m_bulletOffsetFromCenter, sweepStart);
  bi.m_orientation.setIdentity();
  if (m_raiseContactEvents)
    bi.m_flags.orWith(0x80);
  hknpMotionCinfo mi;
  mi.initializeWithMass(&bi, 1, m_bulletMass);
  mi.m_motionPropertiesId = m_motionPropertiesId;
  SweepSphereOut target;
  if (sweepSphere(world, sweepStart, m_bulletRadius, sweepEnd, target, 0) == HK_SUCCESS) {
    calcVelocityToTarget(bi.m_position, target.m_position, world->getGravity(), m_bulletVelocity,
                         mi.m_linearVelocity);
  } else
    mi.m_linearVelocity.setMul(hkSimdReal::fromFloat(m_bulletVelocity), direction);
  hkVector4f targetPos = target.m_position;
  for (int i = 0; i < m_listeners.getSize(); ++i)
    m_listeners[i]->fireGunCallback(from, targetPos);
  hknpBodyId bulletId =
      world->createDynamicBody(bi, mi, hknpWorld::ADD_IMMEDIATELY, hknpWorld::DEFAULT_FLAGS);
  m_addedBodyIds->enqueue(bulletId);
  for (int i = 0; i < m_listeners.getSize(); ++i)
    m_listeners[i]->bulletCreatedCallback(bulletId, world);
  if (m_addedBodyIds->m_elementsInUse > m_maxBulletsInWorld) {
    hknpBodyId rbId = m_addedBodyIds->dequeue();
    for (int i = m_listeners.getSize() - 1; i >= 0; --i)
      m_listeners[i]->bulletDeletedCallback(rbId, world);
    world->destroyBodies(&rbId, 1, hknpActivationMode::ACTIVATE);
  }
}
}   // namespace f4m_141f8ad10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
