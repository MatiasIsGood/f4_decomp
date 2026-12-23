// src/f4staging/f4blk_1414d0000_e_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1414de1f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414de1f0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
class hknpShape : public hkReferencedObject {};

class hkLocalFrame : public hkReferencedObject {};
typedef hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> hknpBodyIdBase;
struct hknpBodyId : hknpBodyIdBase {
  hknpBodyId() {}
  hknpBodyId(const hknpBodyIdBase &value) : hknpBodyIdBase(value) {}
};
typedef hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdBaseDiscriminant> hknpMotionIdBase;
struct hknpMotionId : hknpMotionIdBase {
  hknpMotionId() {}
  hknpMotionId(const hknpMotionIdBase &value) : hknpMotionIdBase(value) {}
};
typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdBaseDiscriminant> hknpMaterialIdBase;
struct hknpMaterialId : hknpMaterialIdBase {
  hknpMaterialId() {}
  hknpMaterialId(const hknpMaterialIdBase &value) : hknpMaterialIdBase(value) {}
};
struct hknpMotionPropertiesId
    : hkHandle<unsigned short, 0xffff, struct hknpMotionPropertiesIdDiscriminant> {};
struct hknpBodyQualityId : hkHandle<hkUint8, 255, struct hknpBodyQualityIdBaseDiscriminant> {};
struct hknpBody {
  enum FlagsEnum { INTERNAL_FLAGS = 15, DO_NOT_CREATE = 0x4000 };
  enum SpuFlagsEnum { DEFAULT_SPU_FLAGS = 0 };
};
// The full 32-bit mask is carried unsigned through the body copy and flag test.
struct hknpCollisionFlags : hkFlags<hknpBody::FlagsEnum, unsigned> {};
struct hknpBodyCinfo {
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
  hkStringPtr m_name;
  unsigned m_isExclusive, m_flags;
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
struct hknpActivationBehavior {
  enum Enum { KEEP_ACTIVATION = 1 };
};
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
  hknpThreadSafetyCheck m_threadSafetyCheck;
  hknpMotionId createMotion(const hknpMotionCinfo &);
  hknpBodyId createBody(const hknpBodyCinfo &, AdditionMode,
                        hkFlags<AdditionFlagsEnum, unsigned char>);
  void setBodyTransform(hknpBodyId, const hkTransformf &, hknpActivationBehavior::Enum);
  void destroyMotions(hknpMotionId *, int);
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
class hknpPhysicsSystemData : public hkReferencedObject {
public:
  hkArray<hknpMaterial> m_materials;
  hkArray<hknpMotionProperties> m_motionProperties;
  hkArray<hknpMotionCinfo> m_motionCinfos;
  hkArray<hknpBodyCinfo> m_bodyCinfos;
};
typedef hkHandle<unsigned, 0x7fffffff, struct hknpConstraintIdDiscriminant> hknpConstraintId;
class hknpPhysicsSystem : public hkReferencedObject {
public:
  enum Flags { CREATE_CONSTRAINTS = 4 };
  hkRefPtr<const hknpPhysicsSystemData> m_data;
  hkRefPtr<hknpWorld> m_world;
  hkArray<hknpBodyId> m_bodyIds;
  hkArray<hknpConstraintId> m_constraintIds;
  hknpPhysicsSystem(const hknpPhysicsSystemData *data, hknpWorld *world,
                    const hkTransformf &transform, hknpWorld::AdditionMode mode,
                    hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char> additionFlags,
                    Flags flags);

protected:
  void createConstraints(hknpWorld *, Flags);
};
// src: PC_PDB_2019 0x1414de1f0
hknpPhysicsSystem::hknpPhysicsSystem(
    const hknpPhysicsSystemData *data, hknpWorld *world, const hkTransformf &transform,
    hknpWorld::AdditionMode additionMode,
    hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char> additionFlags, Flags flags)
    : m_data(data), m_world(world) {
  hkArray<hknpMaterialId, hkContainerTempAllocator> materialIdMap;
  hkArray<hknpMotionId, hkContainerTempAllocator> motionIdMap;
  int numMaterials = m_data->m_materials.getSize();
  materialIdMap.setSize(numMaterials);
  for (int i = 0; i < numMaterials; ++i) {
    const hknpMaterial &material = m_data->m_materials[i];
    materialIdMap[i] = m_world->accessMaterialLibrary()->addEntry(material);
  }
  int numMotions = m_data->m_motionCinfos.getSize();
  motionIdMap.setSize(numMotions);
  for (int i = 0; i < numMotions; ++i) {
    const hknpPhysicsSystemData *systemData = m_data.val();
    hknpMotionCinfo motionCinfo = systemData->m_motionCinfos[i];
    if (motionCinfo.m_motionPropertiesId.isValid()) {
      const hknpMotionProperties &properties =
          systemData->m_motionProperties[motionCinfo.m_motionPropertiesId.value()];
      motionCinfo.m_motionPropertiesId =
          m_world->accessMotionPropertiesLibrary()->addEntry(properties);
    } else
      motionCinfo.m_motionPropertiesId.m_value = 2;
    motionIdMap[i] = m_world->createMotion(motionCinfo);
  }
  int numBodies = m_data->m_bodyCinfos.getSize();
  m_bodyIds.setSize(numBodies);
  for (int i = 0; i < numBodies; ++i) {
    hknpBodyCinfo bodyCinfo = m_data->m_bodyCinfos[i];
    bodyCinfo.m_flags.clear(hknpBody::INTERNAL_FLAGS);
    bodyCinfo.m_materialId = materialIdMap[bodyCinfo.m_materialId.value()];
    bodyCinfo.m_motionId.m_value =
        bodyCinfo.m_motionId.isValid() ? motionIdMap[bodyCinfo.m_motionId.value()].value() : 0;
    hknpBodyId id = hknpBodyId::invalid();
    if (!bodyCinfo.m_flags.anyIsSet(hknpBody::DO_NOT_CREATE) && bodyCinfo.m_shape) {
      id = m_world->createBody(bodyCinfo, additionMode, additionFlags);
      hkTransformf bodyTransform;
      bodyTransform.setRotation(bodyCinfo.m_orientation);
      bodyTransform.setTranslation(bodyCinfo.m_position);
      bodyTransform.setMul(transform, bodyTransform);
      world->setBodyTransform(id, bodyTransform, hknpActivationBehavior::KEEP_ACTIVATION);
    } else if (bodyCinfo.m_motionId.isValid() && bodyCinfo.m_motionId.value() != 0)
      m_world->destroyMotions(&bodyCinfo.m_motionId, 1);
    m_bodyIds[i] = id;
  }
  if (flags & CREATE_CONSTRAINTS)
    createConstraints(world, flags);
}
}   // namespace f4m_1414de1f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
