// src/f4staging/f4blk_141a70000_4_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a74660
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141a74660 {
#define HK_DISABLE_MATH_CONSTRUCTORS


struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned, 0x7fffffff, hknpConstraintIdDiscriminant>
    ConstraintId;

class hkpConstraintData : public hkReferencedObject {
public:
  hkUlong m_userData;
  virtual int getType() const = 0;
};
struct hkpSetLocalTransformsConstraintAtom {
  hkUint16 m_type;
  hkTransformf m_transformA, m_transformB;
};
struct hkpAngMotorConstraintAtom {
  hkUint16 m_type;
  hkBool m_isEnabled;
  hkUint8 m_motorAxis;
  hkInt16 m_initializedOffset, m_previousTargetAngleOffset,
      m_correspondingAngLimitSolverResultOffset;
  float m_targetAngle;
};
class hkpLimitedHingeConstraintData : public hkpConstraintData {
public:
  struct Atoms {
    hkpSetLocalTransformsConstraintAtom m_transforms;
    char m_setupStabilization[16];
    hkpAngMotorConstraintAtom m_angMotor;
  } m_atoms;
};
class hkpRagdollConstraintData : public hkpConstraintData {
public:
  struct Atoms {
    hkpSetLocalTransformsConstraintAtom m_transforms;
    char m_setupStabilization[16];
    struct MotorAtom {
      hkUint16 m_type;
      hkBool m_isEnabled;
    } m_ragdollMotors;
  } m_atoms;
  void setTargetRelativeOrientationOfBodies(const hkRotationf &);
};
struct hknpConstraint {
  unsigned m_bodyIdA, m_bodyIdB;
  hkpConstraintData *m_data;
  char m_constraintInfo[40];
};
class hknpWorld {
public:
  char m_managers[0x120];
  struct {
    hknpWorld *m_world;
    hknpConstraint *m_constraintBuffer;
  } m_constraintManager;
};
class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<hkaBone> m_bones;
};
class hknpRagdoll : public hkReferencedObject {
public:
  void *m_data;
  hknpWorld *m_world;
  hkArray<unsigned> m_bodyIds;
  hkArray<ConstraintId> m_constraintIds;
  const hkaSkeleton *m_skeleton;
  hkArray<int> m_boneToBodyMap;
  ConstraintId getConstraintId(int bone) const {
    int index = m_boneToBodyMap[bone] - 1;
    return index < 0 ? ConstraintId(ConstraintId::InvalidValue)
                     : m_constraintIds[index];
  }
};
class hknpRagdollController : public hkReferencedObject {
public:
  hknpRagdoll *m_ragdoll;
  float m_strength;
  hkArray<hkQsTransformf> m_desiredPose;
  hkArray<float> m_boneStrengths;
};
class hknpRagdollMotorController : public hknpRagdollController {
public:
  virtual void driveToPose();

protected:
  int updateMotors();
};

// src: PC_PDB_2019 0x141a74660
void hknpRagdollMotorController::driveToPose() {
  int numBones = m_ragdoll->m_skeleton->m_bones.getSize();
  if (updateMotors() > 0) {
    for (int i = 0; i < numBones; ++i) {
      ConstraintId id = m_ragdoll->getConstraintId(i);
      if (!id.isValid())
        continue;
      const hkQsTransformf &pose = m_desiredPose[i];
      hkpConstraintData *data =
          m_ragdoll->m_world->m_constraintManager.m_constraintBuffer[id.value()]
              .m_data;
      switch (data->getType()) {
      case 7: {
        hkpRagdollConstraintData *ragdoll =
            static_cast<hkpRagdollConstraintData *>(data);
        if (ragdoll->m_atoms.m_ragdollMotors.m_isEnabled) {
          hkRotationf rotation;
          rotation.set(pose.getRotation());
          ragdoll->setTargetRelativeOrientationOfBodies(rotation);
        }
        break;
      }
      case 2: {
        hkpLimitedHingeConstraintData *hinge =
            static_cast<hkpLimitedHingeConstraintData *>(data);
        if (hinge->m_atoms.m_angMotor.m_isEnabled) {
          hkQuaternionf currRotBoneA, currRotBoneB;
          currRotBoneA.set(
              hinge->m_atoms.m_transforms.m_transformA.getRotation());
          currRotBoneB.set(
              hinge->m_atoms.m_transforms.m_transformB.getRotation());
          hkQuaternionf rotated, rotDiff;
          rotated.setMul(pose.getRotation(), currRotBoneA);
          rotDiff.setInverseMul(currRotBoneB, rotated);
          hkVector4f desiredRotAxis;
          desiredRotAxis.set(1, 0, 0, 0);
          hkQuaternionf rest;
          hkSimdFloat32 desiredAngle;
          rotDiff.decomposeRestAxis(desiredRotAxis, rest, desiredAngle);
          hinge->m_atoms.m_angMotor.m_targetAngle = desiredAngle.getReal();
        }
        break;
      }
      }
    }
  }
}
}   // namespace f4m_141a74660
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141a74c90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141a74c90 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hknpRagdollController::calcDesiredPoseWorldSpace (0x141a74c90, 379 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?calcDesiredPoseWorldSpace@hknpRagdollController@@QEBAXAEAV?$hkArrayBase@VhkQsTransformf@@@@AEBVhkQsTransformf@@@Z
// signature:  public: void __cdecl hknpRagdollController::calcDesiredPoseWorldSpace(class hkArrayBase<class hkQsTransformf> &,class hkQsTransformf const &)const
// params:     hkArrayBase<hkQsTransformf> & outPoseWorldSpace, hkQsTransformf const & modelToWorld
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// lines:      15 statement groups from the dev PDB line table (1.10.155 rva 0x1a74c80, relocations only)
//   +0x00..+0x05 hknpragdollcontroller.cpp:44  2 ins
//   +0x06..+0x09 hknpragdollcontroller.cpp:47  1 ins
//   +0x0a..+0x0d hknpragdollcontroller.cpp:45  1 ins
//   +0x0e..+0x10 hknpragdollcontroller.cpp:51  1 ins
//   +0x11..+0x14 hknpragdollcontroller.cpp:47  1 ins
//   +0x15..+0x2f hknpragdollcontroller.cpp:51  6 ins
//   +0x30..+0x3f hknpragdollcontroller.cpp:45  3 ins
//   +0x40..+0x48 hknpragdollcontroller.cpp:54  2 ins
//   +0x49..+0x5c hknpragdollcontroller.cpp:55  7 ins
//   +0x5d..+0x64 hknpragdollcontroller.cpp:59  2 ins
//   +0x65..+0x67 hknpragdollcontroller.cpp:58  1 ins
//   +0x68..+0x76 hknpragdollcontroller.cpp:51  4 ins
//   +0x77..+0x15d hknpragdollcontroller.cpp:59  67 ins
//   +0x15e..+0x174 hknpragdollcontroller.cpp:51  5 ins
//   +0x175..+0x17a hknpragdollcontroller.cpp:61  3 ins
//   statement order: 44 47 45 51 47 51 45 54 55 59 58 51 59 51 61
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: DAT_14382a4d0). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator DAT_14382a4d0
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hknpRagdollController.obj  (module hknpRagdollController.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Animation/PhysicsBridge/Ragdoll/Controller/hknpRagdollController.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuAnimation/PhysicsBridge/hkaPhysicsBridge.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_DISABLE_OLD_VECTOR4_INTERFACE _UNICODE UNICODE
// class hdr:  Havok/animation/physicsbridge/ragdoll/controller/hknpragdollcontroller.h:18
// types:      77 defined here, 51 forward-declared, 4 enums
// enums:      hknpContactSolverType::Enum, hknpWorld::SimulationStage, hknpWorldCinfo::LeavingBroadPhaseBehavior, hknpWorldCinfo::SimulationType (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<class T0> class hkBlockStream;
template<class T0> struct hkSignal1;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0, class T1> struct hkSignal2;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBitFieldBase;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
struct hkAabb16;
class hkBitField;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
    struct Block;
}
namespace hkBlockStreamBase {
    class Stream;
}
class hkCriticalSection;
class hkIntSpaceUtil;
class hkPrimaryCommandDispatcher;
class hkSecondaryCommandDispatcher;
struct hkSignal;
struct hkSlot;
class hkaBone;
class hkaSkeleton;
class hknpActionManager;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
class hknpBodyManager;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
class hknpCollisionCacheManager;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
struct hknpConstraintIdDiscriminant;
class hknpConstraintManager;
class hknpContactConstraintSolver;
struct hknpContactSolverType;
class hknpDeactivationManager;
class hknpEventDispatcher;
class hknpInternalCommandProcessor;
class hknpMaterial;
class hknpMaterialLibrary;
class hknpModifierManager;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPhysicsSystem;
class hknpPhysicsSystemData;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpRagdoll;
class hknpRagdollController;
class hknpShape;
class hknpShapeManager;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSolverData;
struct hknpSolverInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpStepInput;
class hknpThreadSafetyCheck;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
// Havok/animation/physicsbridge/ragdoll/controller/hknpragdollcontroller.h:18  (size 0x40)
class hknpRagdollController : public hkReferencedObject
{
public:
    void calcDesiredPoseWorldSpace(hkArrayBase<hkQsTransformf> & outPoseWorldSpace, hkQsTransformf const & modelToWorld) const;   // the target
    hknpRagdoll* m_ragdoll;   // 0x10
    float m_strength;   // 0x18
    hkArray<hkQsTransformf,hkContainerHeapAllocator> m_desiredPose;   // 0x20
    hkArray<float,hkContainerHeapAllocator> m_boneStrengths;   // 0x30
};
// havok/source/physics/physics/extensions/physicssystem/hknpphysicssystem.h:103  (size 0x40)
class hknpPhysicsSystem : public hkReferencedObject
{
public:
    hkRefPtr<hknpPhysicsSystemData const > m_data;   // 0x10
    hkRefPtr<hknpWorld> m_world;   // 0x18
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodyIds;   // 0x20
    hkArray<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant>,hkContainerHeapAllocator> m_constraintIds;   // 0x30
};
// havok/source/animation/physicsbridge/ragdoll/hknpragdoll.h:76  (size 0x58)
class hknpRagdoll : public hknpPhysicsSystem
{
public:
    hkRefPtr<hkaSkeleton const > m_skeleton;   // 0x40
    hkArray<int,hkContainerHeapAllocator> m_boneToBodyMap;   // 0x48
};
// havok/source/physics/physics/extensions/physicssystem/hknpphysicssystem.h:22  (size 0x78)
class hknpPhysicsSystemData : public hkReferencedObject
{
public:
    hkArray<hknpMaterial,hkContainerHeapAllocator> m_materials;   // 0x10
    hkArray<hknpMotionProperties,hkContainerHeapAllocator> m_motionProperties;   // 0x20
    hkArray<hknpMotionCinfo,hkContainerHeapAllocator> m_motionCinfos;   // 0x30
    hkArray<hknpBodyCinfo,hkContainerHeapAllocator> m_bodyCinfos;   // 0x40
    hkArray<hknpConstraintCinfo,hkContainerHeapAllocator> m_constraintCinfos;   // 0x50
    hkArray<hkRefPtr<hkReferencedObject const >,hkContainerHeapAllocator> m_referencedObjects;   // 0x60
    hkStringPtr m_name;   // 0x70
};
// havok/source/common/base/container/bitfield/hkbitfield.h:43  (size 0x18)
template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
    hkArray<unsigned int,hkContainerHeapAllocator> m_words;   // 0x0
    int m_numBits;   // 0x10
};
// havok/source/common/base/container/bitfield/hkbitfield.h:231  (size 0x18)
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
    hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;   // 0x0
};
// havok/source/common/base/container/bitfield/hkbitfield.h:455  (size 0x18)
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
namespace hkBlockStreamBase {
    // havok/source/common/base/container/blockstream/hkblockstreambasestream.h:28  (size 0x100)
    class Stream
    {
    public:
        hkBlockStreamAllocator* m_allocator;   // 0x0
        int m_numTotalElements;   // 0x8
        hkBlockStreamBase::Stream* m_blockStreamPpu;   // 0x10
        hkBool m_partiallyFreed;   // 0x18
        hkBool m_zeroNewBlocks;   // 0x19
        hkBool m_isLocked;   // 0x1a
        hkBool m_spuWronglySentConsumedBlockStreamBack;   // 0x1b
        hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;   // 0x20
    };
}
// havok/source/common/base/container/blockstream/hkblockstream.h:26  (size 0x100)
template<> class hkBlockStream<char> : public hkBlockStreamBase::Stream
{
public:
};
// havok/source/common/base/types/geometry/intspaceutil/hkintspaceutil.h:18  (size 0x60)
class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;   // 0x0
    hkVector4f m_bitOffsetHigh;   // 0x10
    hkVector4f m_bitScale;   // 0x20
    hkVector4f m_bitScaleInv;   // 0x30
    hkAabb m_aabb;   // 0x40
};
// havok/source/physics/physics/dynamics/body/hknpbodyid.h:18  (size 0x4)
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
    hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/physics/dynamics/body/hknpbodymanager.h:23  (size 0xc8)
class hknpBodyManager
{
public:
    struct PropertyBuffer;
    struct ScheduledBodyChange;
    hknpWorld* m_world;   // 0x0
    hknpMotionManager* m_motionManager;   // 0x8
    hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;   // 0x10
    hkBool m_bodyBufferIsUserOwned;   // 0x20
    hknpBodyId m_firstFreeBodyId;   // 0x24
    hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;   // 0x28
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;   // 0x38
    hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;   // 0x48
    unsigned int m_numAllocatedBodies;   // 0x58
    unsigned int m_numMarkedBodies;   // 0x5c
    unsigned int m_peakBodyIndex;   // 0x60
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;   // 0x68
    hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;   // 0x78
    hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;   // 0x88
    hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;   // 0x98
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;   // 0xa8
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;   // 0xb8
};
// havok/source/physics/physics/dynamics/constraint/hknpconstraintmanager.h:19  (size 0x30)
class hknpConstraintManager
{
public:
    hknpWorld* m_world;   // 0x0
    hknpConstraint* m_constraintBuffer;   // 0x8
    unsigned int m_capacity;   // 0x10
    hkBool m_constraintBufferIsUserOwned;   // 0x14
    hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstDestroyedConstraintId;   // 0x18
    hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstFreeConstraintId;   // 0x1c
    unsigned int m_numAllocatedConstraints;   // 0x20
    unsigned int m_numDestroyedConstraints;   // 0x24
    hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_peakConstraintId;   // 0x28
};
// havok/source/physics/physics/hknptypes.h:234  (size 0x1)
struct hknpContactSolverType
{
    enum Enum {};   // enumerators are not in the PDB facts
};
// havok/source/physics/physics/dynamics/motion/hknpmotionid.h:18  (size 0x4)
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
    hknpMotionId() {}
    explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
    hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/physics/dynamics/motion/hknpmotionmanager.h:24  (size 0x48)
class hknpMotionManager
{
public:
    struct CellData;
    hknpBodyManager* m_bodyManager;   // 0x0
    hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;   // 0x8
    hkBool m_motionBufferIsUserOwned;   // 0x18
    hknpMotionId m_firstFreeMotionId;   // 0x1c
    hknpMotionId m_firstMarkedMotionId;   // 0x20
    unsigned int m_numAllocatedMotions;   // 0x24
    unsigned int m_numMarkedMotions;   // 0x28
    unsigned int m_peakMotionIndex;   // 0x2c
    hkArray<hknpMotionManager::CellData,hkContainerHeapAllocator> m_activeMotionGrid;   // 0x30
    hkBool m_isLocked;   // 0x40
};
// havok/source/physics/physics/dynamics/world/shapemanager/hknpshapemanager.h:17  (size 0x28)
class hknpShapeManager
{
public:
    struct MutableShapeInfo;
    hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_mutableShapeInfos;   // 0x0
    hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_freeMutableShapeInfos;   // 0x10
    hkBool m_isAnyShapeMutated;   // 0x20
};
// havok/source/physics/physics/dynamics/solver/hknpsolverinfo.h:15  (size 0x140)
struct hknpSolverInfo
{
    float m_tau;   // 0x0
    float m_frictionTau;   // 0x4
    hkSimdFloat32 m_damping;   // 0x10
    hkSimdFloat32 m_deltaTime;   // 0x20
    hkSimdFloat32 m_invDeltaTime;   // 0x30
    hkSimdFloat32 m_subStepDeltaTime;   // 0x40
    hkSimdFloat32 m_subStepInvDeltaTime;   // 0x50
    hkSimdFloat32 m_distanceToLinearTim;   // 0x60
    hkSimdFloat32 m_linearTimToDistance;   // 0x70
    hkSimdFloat32 m_collisionTolerance;   // 0x80
    hkSimdFloat32 m_unitScale;   // 0x90
    hkSimdFloat32 m_collisionAccuracy;   // 0xa0
    float m_maxApproachSpeedForHighQualitySolver;   // 0xb0
    int m_numSteps;   // 0xb4
    float m_invNumSteps;   // 0xb8
    int m_numMicroSteps;   // 0xbc
    float m_invNumMicroSteps;   // 0xc0
    float m_nominalGravityLength;   // 0xc4
    float m_expectedDeltaTime;   // 0xc8
    unsigned int m_stepSolveCount;   // 0xcc
    hkVector4f m_globalAccelerationPerSubStep;   // 0xd0
    hkVector4f m_globalAccelerationPerStep;   // 0xe0
    hkVector4f m_integrateVelocityFactor;   // 0xf0
    hkVector4f m_invIntegrateVelocityFactor;   // 0x100
    hkSimdFloat32 m_rhsFactor;   // 0x110
    hkSimdFloat32 m_frictionRhsFactor;   // 0x120
    float m_dampDivTau;   // 0x130
    float m_tauDivDamp;   // 0x134
    float m_dampDivFrictionTau;   // 0x138
    float m_frictionTauDivDamp;   // 0x13c
};
// winnt.h:17231  (size 0x28)
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;   // 0x0
    long LockCount;   // 0x8
    long RecursionCount;   // 0xc
    void* OwningThread;   // 0x10
    void* LockSemaphore;   // 0x18
    unsigned __int64 SpinCount;   // 0x20
};
// havok/source/common/base/thread/criticalsection/hkcriticalsection.h:56  (size 0x28)
class hkCriticalSection
{
public:
    _RTL_CRITICAL_SECTION m_section;   // 0x0
};
// havok/source/physics/physics/base/threadsafetycheck/hknpthreadsafetycheck.h:19  (size 0x38)
class hknpThreadSafetyCheck
{
public:
    struct State;
    // havok/source/physics/physics/base/threadsafetycheck/hknpthreadsafetycheck.h:89  (size 0x4)
    struct State
    {
        unsigned int m_numReaders : 5;   // 0x0
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };
    hknpThreadSafetyCheck::State m_state;   // 0x0
    hkCriticalSection m_criticalSection;   // 0x8
    hkBool m_enabled;   // 0x30
};
// havok/source/physics/physics/dynamics/world/hknpworldcinfo.h:26  (size 0x100)
struct hknpWorldCinfo
{
    enum LeavingBroadPhaseBehavior {};   // enumerators are not in the PDB facts
    enum SimulationType {};   // enumerators are not in the PDB facts
    int m_bodyBufferCapacity;   // 0x0
    hknpBody* m_userBodyBuffer;   // 0x8
    int m_motionBufferCapacity;   // 0x10
    hknpMotion* m_userMotionBuffer;   // 0x18
    int m_constraintBufferCapacity;   // 0x20
    hknpConstraint* m_userConstraintBuffer;   // 0x28
    hkBlockStreamAllocator* m_persistentStreamAllocator;   // 0x30
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;   // 0x38
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;   // 0x40
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;   // 0x48
    hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;   // 0x50
    int m_numSplitterCells;   // 0x54
    hkVector4f m_gravity;   // 0x60
    hkBool m_enableContactCaching;   // 0x70
    hkBool m_mergeEventsBeforeDispatch;   // 0x71
    hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;   // 0x72
    hkAabb m_broadPhaseAabb;   // 0x80
    hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;   // 0xa0
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;   // 0xa8
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;   // 0xb0
    float m_collisionTolerance;   // 0xb8
    float m_relativeCollisionAccuracy;   // 0xbc
    hkBool m_enableWeldingForDefaultObjects;   // 0xc0
    hkBool m_enableWeldingForCriticalObjects;   // 0xc1
    float m_solverTau;   // 0xc4
    float m_solverDamp;   // 0xc8
    int m_solverIterations;   // 0xcc
    int m_solverMicrosteps;   // 0xd0
    float m_defaultSolverTimestep;   // 0xd4
    float m_maxApproachSpeedForHighQualitySolver;   // 0xd8
    hkBool m_enableDeactivation;   // 0xdc
    hkBool m_deleteCachesOnDeactivation;   // 0xdd
    int m_largeIslandSize;   // 0xe0
    hkBool m_enableSolverDynamicScheduling;   // 0xe4
    hknpContactSolverType::Enum m_contactSolverType;   // 0xe8
    float m_unitScale;   // 0xec
    hkBool m_applyUnitScaleToStaticConstants;   // 0xf0
};
// havok/source/common/base/types/hkptrandint.h:14  (size 0x8)
template<> class hkPtrAndInt<hkSlot,unsigned int,3>
{
public:
    unsigned __int64 m_ptrAndInt;   // 0x0
};
// havok/source/common/base/types/hksignalslots.h:37  (size 0x18)
struct hkSlot
{
    virtual ~hkSlot();   // the vptr at 0 (declared only)
    hkPtrAndInt<hkSlot,unsigned int,3> m_next;   // 0x8
    void* m_object;   // 0x10
};
// havok/source/common/base/types/hksignalslots.h:63  (size 0x8)
struct hkSignal
{
    hkPtrAndInt<hkSlot,unsigned int,3> m_slots;   // 0x0
};
// havok/source/common/base/types/hksignalslots.hxx:10  (size 0x8)
template<> struct hkSignal1<hknpWorld *> : public hkSignal
{
};
// havok/source/common/base/types/hksignalslots.hxx:10  (size 0x8)
template<> struct hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
// havok/source/common/base/types/hksignalslots.hxx:10  (size 0x8)
template<> struct hkSignal2<hknpWorld *,hkVector4f const &> : public hkSignal
{
};
// havok/source/common/base/types/hksignalslots.hxx:10  (size 0x8)
template<> struct hkSignal2<hknpWorld *,hknpBodyId> : public hkSignal
{
};
// havok/source/common/base/types/hksignalslots.hxx:10  (size 0x8)
template<> struct hkSignal2<hknpWorld *,hknpBodyManager *> : public hkSignal
{
};
// havok/source/common/base/types/hksignalslots.hxx:10  (size 0x8)
template<> struct hkSignal2<hknpWorld *,hknpConstraint *> : public hkSignal
{
};
// havok/source/common/base/types/hksignalslots.hxx:10  (size 0x8)
template<> struct hkSignal2<hknpWorld *,hknpConstraintManager *> : public hkSignal
{
};
// havok/source/common/base/types/hksignalslots.hxx:10  (size 0x8)
template<> struct hkSignal2<hknpWorld *,hknpMotionId> : public hkSignal
{
};
// havok/source/common/base/types/hksignalslots.hxx:10  (size 0x8)
template<> struct hkSignal2<hknpWorld *,hknpMotionManager *> : public hkSignal
{
};
// havok/source/common/base/types/hksignalslots.hxx:10  (size 0x8)
template<> struct hkSignal2<hknpWorld *,hknpSolverData *> : public hkSignal
{
};
// havok/source/common/base/types/hksignalslots.hxx:10  (size 0x8)
template<> struct hkSignal2<hknpWorld *,hknpStepInput const &> : public hkSignal
{
};
// havok/source/common/base/types/hksignalslots.hxx:10  (size 0x8)
template<> struct hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId> : public hkSignal
{
};
// havok/source/common/base/types/hksignalslots.hxx:10  (size 0x8)
template<> struct hkSignal3<hknpWorld *,hknpBodyId,bool> : public hkSignal
{
};
// havok/source/common/base/types/hksignalslots.hxx:10  (size 0x8)
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &> : public hkSignal
{
};
// havok/source/common/base/types/hksignalslots.hxx:10  (size 0x8)
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId> : public hkSignal
{
};
// havok/source/common/base/types/hksignalslots.hxx:10  (size 0x8)
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId> : public hkSignal
{
};
// havok/source/common/base/types/hksignalslots.hxx:10  (size 0x8)
template<> struct hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
// havok/source/common/base/types/hksignalslots.hxx:10  (size 0x8)
template<> struct hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId> : public hkSignal
{
};
// havok/source/physics/physics/dynamics/world/hknpworldsignals.h:21  (size 0xe8)
struct hknpWorldSignals
{
    struct BodyAddedSignal;
    struct BodyAttachToCompoundSignal;
    struct BodyBufferChangedSignal;
    struct BodyBufferFullSignal;
    struct BodyChangedSignal;
    struct BodyCreatedSignal;
    struct BodyDestroyedSignal;
    struct BodyDetachToCompoundSignal;
    struct BodyRemovedSignal;
    struct BodyShapeSetSignal;
    struct BodySwitchStaticDynamicSignal;
    struct ConstraintBufferChangedSignal;
    struct ConstraintBufferFullSignal;
    struct ConstraintCreatedSignal;
    struct ConstraintDestroyedSignal;
    struct ConstraintDisabledSignal;
    struct ConstraintEnabledSignal;
    struct ImmediateConstraintAddedSignal;
    struct MotionBufferChangedSignal;
    struct MotionBufferFullSignal;
    struct MotionCreatedSignal;
    struct MotionDestroyedSignal;
    struct PostCollideSignal;
    struct PostSolveSignal;
    struct PreCollideSignal;
    struct PreSolveSignal;
    struct StaticBodyMovedSignal;
    struct WorldDestroyedSignal;
    struct WorldShiftedSignal;
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:29  (size 0x8)
    struct WorldDestroyedSignal : public hkSignal1<hknpWorld *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:33  (size 0x8)
    struct WorldShiftedSignal : public hkSignal2<hknpWorld *,hkVector4f const &>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:41  (size 0x8)
    struct BodyBufferFullSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:45  (size 0x8)
    struct BodyBufferChangedSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:49  (size 0x8)
    struct BodyCreatedSignal : public hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:53  (size 0x8)
    struct BodyAddedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:57  (size 0x8)
    struct BodyRemovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:61  (size 0x8)
    struct BodyDestroyedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:65  (size 0x8)
    struct MotionBufferFullSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:69  (size 0x8)
    struct MotionBufferChangedSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:73  (size 0x8)
    struct MotionCreatedSignal : public hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:77  (size 0x8)
    struct MotionDestroyedSignal : public hkSignal2<hknpWorld *,hknpMotionId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:81  (size 0x8)
    struct StaticBodyMovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:85  (size 0x8)
    struct BodySwitchStaticDynamicSignal : public hkSignal3<hknpWorld *,hknpBodyId,bool>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:89  (size 0x8)
    struct BodyAttachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:93  (size 0x8)
    struct BodyDetachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:97  (size 0x8)
    struct BodyShapeSetSignal : public hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:101  (size 0x8)
    struct BodyChangedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:109  (size 0x8)
    struct ConstraintBufferFullSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:113  (size 0x8)
    struct ConstraintBufferChangedSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:117  (size 0x8)
    struct ConstraintCreatedSignal : public hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:121  (size 0x8)
    struct ConstraintDestroyedSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:125  (size 0x8)
    struct ConstraintEnabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:129  (size 0x8)
    struct ConstraintDisabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:133  (size 0x8)
    struct ImmediateConstraintAddedSignal : public hkSignal2<hknpWorld *,hknpConstraint *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:141  (size 0x8)
    struct PreCollideSignal : public hkSignal2<hknpWorld *,hknpStepInput const &>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:145  (size 0x8)
    struct PostCollideSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:149  (size 0x8)
    struct PreSolveSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
    {
    };
    // havok/source/physics/physics/dynamics/world/hknpworldsignals.h:153  (size 0x8)
    struct PostSolveSignal : public hkSignal1<hknpWorld *>
    {
    };
    hknpWorldSignals::WorldDestroyedSignal m_worldDestroyed;   // 0x0
    hknpWorldSignals::WorldShiftedSignal m_worldShifted;   // 0x8
    hknpWorldSignals::BodyBufferFullSignal m_bodyBufferFull;   // 0x10
    hknpWorldSignals::BodyBufferChangedSignal m_bodyBufferChanged;   // 0x18
    hknpWorldSignals::BodyCreatedSignal m_bodyCreated;   // 0x20
    hknpWorldSignals::BodyAddedSignal m_bodyAdded;   // 0x28
    hknpWorldSignals::BodyRemovedSignal m_bodyRemoved;   // 0x30
    hknpWorldSignals::BodyDestroyedSignal m_bodyDestroyed;   // 0x38
    hknpWorldSignals::MotionBufferFullSignal m_motionBufferFull;   // 0x40
    hknpWorldSignals::MotionBufferChangedSignal m_motionBufferChanged;   // 0x48
    hknpWorldSignals::MotionCreatedSignal m_motionCreated;   // 0x50
    hknpWorldSignals::MotionDestroyedSignal m_motionDestroyed;   // 0x58
    hknpWorldSignals::StaticBodyMovedSignal m_staticBodyMoved;   // 0x60
    hknpWorldSignals::BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;   // 0x68
    hknpWorldSignals::BodyAttachToCompoundSignal m_bodyAttached;   // 0x70
    hknpWorldSignals::BodyDetachToCompoundSignal m_bodyDetached;   // 0x78
    hknpWorldSignals::BodyShapeSetSignal m_bodyShapeChanged;   // 0x80
    hknpWorldSignals::BodyChangedSignal m_bodyChanged;   // 0x88
    hknpWorldSignals::ConstraintBufferFullSignal m_constraintBufferFull;   // 0x90
    hknpWorldSignals::ConstraintBufferChangedSignal m_constraintBufferChanged;   // 0x98
    hknpWorldSignals::ConstraintCreatedSignal m_constraintCreated;   // 0xa0
    hknpWorldSignals::ConstraintDestroyedSignal m_constraintDestroyed;   // 0xa8
    hknpWorldSignals::ConstraintEnabledSignal m_constraintEnabled;   // 0xb0
    hknpWorldSignals::ConstraintDisabledSignal m_constraintDisabled;   // 0xb8
    hknpWorldSignals::ImmediateConstraintAddedSignal m_immediateConstraintAdded;   // 0xc0
    hknpWorldSignals::PreCollideSignal m_preCollide;   // 0xc8
    hknpWorldSignals::PostCollideSignal m_postCollide;   // 0xd0
    hknpWorldSignals::PreSolveSignal m_preSolve;   // 0xd8
    hknpWorldSignals::PostSolveSignal m_postSolve;   // 0xe0
};
// havok/source/physics/physics/dynamics/world/hknpworld.h:74  (size 0x6d0)
class hknpWorld : public hkReferencedObject
{
public:
    enum SimulationStage {};   // enumerators are not in the PDB facts
    hknpBodyManager m_bodyManager;   // 0x10
    hknpMotionManager m_motionManager;   // 0xd8
    hknpConstraintManager m_constraintManager;   // 0x120
    hknpModifierManager* m_modifierManager;   // 0x150
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;   // 0x158
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;   // 0x160
    hknpSimulation* m_simulation;   // 0x168
    hknpSpaceSplitter* m_spaceSplitter;   // 0x170
    hknpBroadPhase* m_broadPhase;   // 0x178
    hkIntSpaceUtil m_intSpaceUtil;   // 0x180
    hkSimdFloat32 m_collisionTolerance;   // 0x1e0
    hknpCollisionCacheManager* m_collisionCacheManager;   // 0x1f0
    hknpCollisionDispatcher* m_collisionDispatcher;   // 0x1f8
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;   // 0x200
    hkBool m_contactCachingEnabled;   // 0x208
    hkBlockStream<char> m_lastFrameContactData;   // 0x210
    hknpContactSolverType::Enum m_contactSolverType;   // 0x310
    hknpContactConstraintSolver* m_contactSolver;   // 0x318
    hknpConstraintAtomSolver* m_constraintAtomSolver;   // 0x320
    hknpSolverInfo m_solverInfo;   // 0x330
    hkBool m_enableSolverDynamicScheduling;   // 0x470
    hkArray<hknpSolverVelocity,hkContainerHeapAllocator> m_solverVelocities;   // 0x478
    hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator> m_solverSumVelocities;   // 0x488
    hkBool m_deactivationEnabled;   // 0x498
    hknpDeactivationManager* m_deactivationManager;   // 0x4a0
    hkBool m_deleteCachesOnDeactivation;   // 0x4a8
    hknpWorldSignals m_signals;   // 0x4b0
    hkPrimaryCommandDispatcher* m_commandDispatcher;   // 0x598
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;   // 0x5a0
    unsigned __int64 m_userData;   // 0x5a8
    hkVector4f m_gravity;   // 0x5b0
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;   // 0x5c0
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;   // 0x5c8
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;   // 0x5d0
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;   // 0x5d8
    hkBitField m_dirtyMaterials;   // 0x5e0
    hkBitField m_dirtyQualities;   // 0x5f8
    hknpShapeManager m_shapeManager;   // 0x610
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;   // 0x638
    hknpNullShapeTagCodec* m_nullShapeTagCodec;   // 0x640
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;   // 0x648
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;   // 0x650
    hkBool m_consistencyChecksEnabled;   // 0x658
    hknpPostCollideTask* m_postCollideTask;   // 0x660
    hknpPostSolveTask* m_postSolveTask;   // 0x668
    hkEnum<hknpWorld::SimulationStage,unsigned int> m_simulationStage;   // 0x670
    hknpSimulationContext* m_simulationContext;   // 0x678
    hknpActionManager* m_actionManager;   // 0x680
    hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;   // 0x688
    hkBool m_mergeEventsBeforeDispatch;   // 0x689
    hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;   // 0x68a
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};
// havok/source/physics/physics/dynamics/constraint/hknpconstraintid.h:15  (size 0x1)
struct hknpConstraintIdDiscriminant
{
};
// havok/source/animation/animation/rig/hkaskeleton.h:29  (size 0x88)
class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;
    hkStringPtr m_name;   // 0x10
    hkArray<short,hkContainerHeapAllocator> m_parentIndices;   // 0x18
    hkArray<hkaBone,hkContainerHeapAllocator> m_bones;   // 0x28
    hkArray<hkQsTransformf,hkContainerHeapAllocator> m_referencePose;   // 0x38
    hkArray<float,hkContainerHeapAllocator> m_referenceFloats;   // 0x48
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_floatSlots;   // 0x58
    hkArray<hkaSkeleton::LocalFrameOnBone,hkContainerHeapAllocator> m_localFrames;   // 0x68
    hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator> m_partitions;   // 0x78
};


void hknpRagdollController::calcDesiredPoseWorldSpace(hkArrayBase<hkQsTransformf>& outPoseWorldSpace, const hkQsTransformf& modelToWorld) const
{
    const hkaSkeleton* skeleton = m_ragdoll->m_skeleton;
    const int numBones = skeleton->m_bones.getSize();
    const hkQsTransformf* local = m_desiredPose.begin();
    for (int i = 0; i < numBones; i++, local++)
    {
        const int parentIdx = skeleton->m_parentIndices[i];
        const hkQsTransformf& parent = (parentIdx >= 0) ? outPoseWorldSpace[parentIdx] : modelToWorld;
        hkQsTransformf& dst = outPoseWorldSpace[i];
        dst.setMul(parent, *local);
    }
}
}   // namespace f4m_141a74c90
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
