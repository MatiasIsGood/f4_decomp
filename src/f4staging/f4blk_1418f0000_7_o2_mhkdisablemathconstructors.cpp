// src/f4staging/f4blk_1418f0000_7_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hknpSolverInfo.h"
#include "hkAabb16.h"
#include "havok_base.h"
#include <float.h>

// @f4 0x1418f7730
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1418f7730 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpSolverIdDiscriminant;
typedef hkHandle<unsigned, 0x7fffffff, hknpSolverIdDiscriminant> hknpSolverId;
struct hknpConstraintIdDiscriminant;
struct hknpBodyIdDiscriminant;
typedef hkHandle<unsigned, 0x7fffffff, hknpConstraintIdDiscriminant> ConstraintId;
typedef hkHandle<unsigned, 0x7fffffff, hknpBodyIdDiscriminant> BodyId;
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const class hknpShape *m_shape;
  hkAabb16 m_aabb;
  unsigned m_id, m_nextAttachedBodyId, m_motionId, m_broadPhaseId;
  unsigned short m_materialId;
  unsigned char m_qualityId, m_timAngle;
  unsigned short m_maxTimDistance, m_maxContactDistance;
  unsigned m_indexIntoActiveListOrDeactivatedIslandId;
  char m_collisionData[20];
};

struct hkpConstraintAtom;
struct hkpConstraintRuntime;
struct hkpSolverResults;
struct hknpImmediateConstraintIdDiscriminant;
typedef hkHandle<unsigned short, 0xffff, hknpImmediateConstraintIdDiscriminant> ImmediateConstraintId;
struct hkpConstraintData;
class hknpConstraint {
public:
  BodyId m_bodyIdA, m_bodyIdB;
  const hkpConstraintData *m_data;
  ConstraintId m_id;
  enum FlagsEnum { IMMEDIATE = 2, DISABLED = 4 };
  typedef hkFlags<FlagsEnum, unsigned char> Flags;
  ImmediateConstraintId m_immediateId;
  Flags m_flags;
  unsigned char m_type;
  hkBool32 isEnabled() const { return (~(unsigned(m_flags.get()) >> 2)) & 1; }
  const hkpConstraintAtom *m_atoms;
  unsigned short m_sizeOfAtoms, m_sizeOfSchemas;
  unsigned char m_numSolverResults, m_numSolverElemTemps;
  unsigned short m_runtimeSize;
  hkpConstraintRuntime *m_runtime;
  hkUlong m_userData;
};
struct hknpMotion {
  hkVector4f m_centerOfMassAndMassFactor;
  hkQuaternionf m_orientation;
  hkHalf m_inverseInertia[4];
  unsigned m_firstAttachedBodyId;
  hknpSolverId m_solverId;
  hkHalf m_linearVelocityCage[3], m_integrationFactor;
  unsigned short m_motionPropertiesId;
  hkHalf m_maxLinearAccelerationDistancePerStep, m_maxRotationToPreventTunneling;
  unsigned char m_cellIndex, m_spaceSplitterWeight;
  hkVector4f m_linearVelocity, m_angularVelocity, m_previousStepLinearVelocity,
      m_previousStepAngularVelocity;
};
class hknpWorld {
public:
  char m_bodyManagerHeader[32];
  hkArray<hknpBody> m_bodies;
  char m_bodyListsAndMotionManager[176];
  hkArray<hknpMotion> m_motions;
};
namespace hkBlockStreamBase {
struct Block {
  char m_header[32];
  unsigned char m_data[4064];
};
class Writer {
public:
  void *m_blockStream;
  Block *m_currentBlock;
  int m_currentByteLocation, m_currentBlockNumElems;
  void *m_tlAllocator;
  hkBool m_finalized;
  int m_accessSize;

protected:
  void *allocateAndAccessNewBlock();

public:
  __forceinline unsigned char *reserve(int size) {
    if (m_currentByteLocation + size <= int(sizeof(m_currentBlock->m_data)))
      return m_currentBlock->m_data + m_currentByteLocation;
    return static_cast<unsigned char *>(allocateAndAccessNewBlock());
  }
  __forceinline void advance(int size) {
    m_currentByteLocation += size;
    ++m_currentBlockNumElems;
  }
};
} // namespace hkBlockStreamBase
class hknpCsUint8Writer : public hkBlockStreamBase::Writer {};
class hknpCsAtomJacWriter : public hknpCsUint8Writer {};
class hknpCdPairWriter : public hkBlockStreamBase::Writer {};
struct hknpCollisionPair {
  hknpSolverId m_id[2];
  unsigned char m_cell[2];
};
struct hkpVelocityAccumulator {
  unsigned char m_type, m_context;
  unsigned m_deactivationClass;
  float m_gravityFactor;
  hkVector4f m_linearVel, m_angularVel, m_invMasses;
  hkVector4f m_scratch0, m_scratch1, m_scratch2, m_scratch3;
};
struct hkpVelocityAccumulator2 : hkpVelocityAccumulator {
  hkQuaternionf m_coreQworld;
  hkVector4f m_prevIntegrationLinearVelocity, m_prevIntegrationAngularVelocity;
  __forceinline void _initVelocityAccumulator(const hknpMotion &motion) {
    m_linearVel = motion.m_linearVelocity;
    m_angularVel = motion.m_angularVelocity;
    m_invMasses.load<4>(motion.m_inverseInertia);
    hkQuaternionf inverse;
    inverse.setInverse(motion.m_orientation);
    hkRotationf rotation;
    rotation.set(inverse);
    m_scratch0 = rotation.getColumn<0>();
    m_scratch1 = rotation.getColumn<1>();
    m_scratch2 = rotation.getColumn<2>();
    m_scratch3 = motion.m_centerOfMassAndMassFactor;
    m_coreQworld = inverse;
    m_prevIntegrationLinearVelocity = motion.m_previousStepLinearVelocity;
    m_prevIntegrationAngularVelocity = motion.m_previousStepAngularVelocity;
  }
};
struct __declspec(align(16)) hkpConstraintQueryStepInfo {
  hkPadSpu<float> m_subStepDeltaTime, m_microStepDeltaTime, m_subStepInvDeltaTime;
  hkPadSpu<float> m_frameDeltaTime, m_frameInvDeltaTime, m_invNumSteps, m_invNumStepsTimesMicroSteps;
  hkPadSpu<float> m_maxConstraintViolationSqrd, m_rhsFactor, m_virtMassFactor, m_frictionRhsFactor;
};

// The query stores this callback address. This function never invokes it.
extern void FUN_1419d7a30();
class hkpConstraintQueryIn : public hkpConstraintQueryStepInfo {
public:
  hkPadSpu<const hkpVelocityAccumulator *> m_bodyA, m_bodyB;
  hkPadSpu<const hkTransformf *> m_transformA, m_transformB;
  hkPadSpu<float> m_tau, m_damping;
  hkSimdFloat32 m_maxConstraintViolationSqrd;
  hkPadSpu<class hkpConstraintInstance *> m_constraintInstance;
  hkPadSpu<class hkpViolatedConstraintArray *> m_violatedConstraints;
  hkPadSpu<unsigned> m_accumulatorAIndex, m_accumulatorBIndex;
  void (*m_beginConstraints)();
  hkpConstraintQueryIn() : m_beginConstraints(FUN_1419d7a30) {}
};
class hkpJacobianSchema {};
class hkpConstraintQueryOut {
public:
  hkPadSpu<hkpJacobianSchema *> m_jacobianSchemas;
  hkPadSpu<hkpConstraintRuntime *> m_constraintRuntime;
  hkPadSpu<void *> m_constraintRuntimeInMainMemory;
};
struct hknpJacobianHeaderSchema {
  unsigned char m_typeLittleEndian, m_solverResultStriding;
  hknpConstraint::Flags m_flags;
  unsigned char m_typeBigEndian;
  hknpSolverId m_bodyASolverIndex, m_bodyBSolverIndex;
  unsigned char m_cellIndexA, m_cellIndexB, m_isLinkFlipped, m_schemaSizeDiv16;
  hkpSolverResults *m_solverResultInMainMemory;
  ConstraintId m_constraintId;
  ImmediateConstraintId m_immediateConstraintId;
  void setHeaderType() {
    // The first word also serves as the schema's floating-point tag.
    *reinterpret_cast<float *>(this) += 1.1920928955078125e-7f;
    m_typeLittleEndian = 1;
  }
};
extern void FUN_1418f76b0(const hknpSolverInfo &, hkpConstraintQueryStepInfo *__restrict);
extern void FUN_1419d2be0(const hkpConstraintAtom *, int, const hkpConstraintQueryIn &,
                          hkpConstraintQueryOut &);

namespace hknpConstraintAtomSolverSetup {
static __forceinline hknpJacobianHeaderSchema *_buildHeaderSchema(
    hkpConstraintQueryOut &out, const hknpConstraint *constraint,
    hknpSolverId solverIdA, hknpSolverId solverIdB) {
  hknpJacobianHeaderSchema *header =
      reinterpret_cast<hknpJacobianHeaderSchema *>(out.m_jacobianSchemas.val());
  const hknpConstraint::Flags &flags = constraint->m_flags;
  hkpConstraintRuntime *runtime = out.m_constraintRuntime;
  header->setHeaderType();
  header->m_constraintId =
      flags.anyIsSet(hknpConstraint::IMMEDIATE) ? ConstraintId::invalid() : constraint->m_id;
  header->m_solverResultInMainMemory = reinterpret_cast<hkpSolverResults *>(runtime);
  header->m_bodyASolverIndex = solverIdA;
  header->m_immediateConstraintId = constraint->m_immediateId;
  header->m_solverResultStriding = 8;
  header->m_bodyBSolverIndex = solverIdB;
  out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(header + 1);
  return header;
}

// src: PC_PDB_2019 0x1418f7730
void buildJacobiansSt(hknpWorld *world, hknpSolverInfo &solverInfo, hknpConstraint *constraints,
                      int numConstraints, hknpCsAtomJacWriter &schemaWriter,
                      hknpCsUint8Writer &solverTempsWriter, hknpCdPairWriter *activePairWriter) {
  hkpConstraintQueryIn in;
  FUN_1418f76b0(solverInfo, &in);
  in.m_tau = solverInfo.m_tau;
  in.m_damping = solverInfo.m_damping.getReal();
  in.m_maxConstraintViolationSqrd = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
  in.m_constraintInstance = 0;
  in.m_violatedConstraints = 0;
  in.m_accumulatorAIndex = 0x7fff;
  in.m_accumulatorBIndex = 0x7fff;
  hkpVelocityAccumulator2 velAccumA, velAccumB;
  in.m_bodyA = &velAccumA;
  in.m_bodyB = &velAccumB;
  for (int i = 0; i < numConstraints; ++i) {
    const hknpConstraint *__restrict constraint = &constraints[i];
    if (!constraint->m_bodyIdA.isValid() || !constraint->isEnabled())
      continue;
    const hknpBody &a = world->m_bodies[int(constraint->m_bodyIdA.m_value)];
    const hknpBody &b = world->m_bodies[int(constraint->m_bodyIdB.m_value)];
    if (!(a.m_broadPhaseId + 1) || !(b.m_broadPhaseId + 1) || ((a.m_flags & 5) && (b.m_flags & 5)) ||
        (!(a.m_flags & 8) && !(b.m_flags & 8)))
      continue;
    const hknpMotion *__restrict motionA = &world->m_motions[int(a.m_motionId)];
    const hknpMotion *__restrict motionB = &world->m_motions[int(b.m_motionId)];
    const hknpSolverId solverIdA = motionA->m_solverId, solverIdB = motionB->m_solverId;

    hkpConstraintQueryOut out;
    out.m_constraintRuntime = constraint->m_runtime;
    out.m_constraintRuntimeInMainMemory = constraint->m_runtime;
    in.m_transformA = &a.m_transform;
    in.m_transformB = &b.m_transform;
    hkpJacobianSchema *start =
        reinterpret_cast<hkpJacobianSchema *>(schemaWriter.reserve(constraint->m_sizeOfSchemas));
    out.m_jacobianSchemas = start;
    const unsigned char cellIndexA = motionA->m_cellIndex;
    const unsigned char cellIndexB = motionB->m_cellIndex;
    if (activePairWriter && !(a.m_flags & 1) && !(b.m_flags & 1)) {
      hknpCollisionPair *__restrict activePair =
          reinterpret_cast<hknpCollisionPair *>(activePairWriter->reserve(sizeof(hknpCollisionPair)));
      activePairWriter->advance(sizeof(hknpCollisionPair));
      activePair->m_cell[1] = cellIndexB;
      activePair->m_cell[0] = cellIndexA;
      activePair->m_id[0] = solverIdA;
      activePair->m_id[1] = solverIdB;
    }

    hknpJacobianHeaderSchema *__restrict header =
        _buildHeaderSchema(out, constraint, solverIdA, solverIdB);
    header->m_cellIndexB = cellIndexB;
    header->m_isLinkFlipped = hkUint32(int(cellIndexB) - int(cellIndexA)) >> 31;
    header->m_flags = constraint->m_flags;
    header->m_cellIndexA = cellIndexA;
    velAccumA._initVelocityAccumulator(*motionA);
    velAccumB._initVelocityAccumulator(*motionB);
    FUN_1419d2be0(constraint->m_atoms, constraint->m_sizeOfAtoms, in, out);

    int *tempCount = reinterpret_cast<int *>(solverTempsWriter.reserve(sizeof(int)));
    const int count = constraint->m_numSolverElemTemps;
    *tempCount = count;
    solverTempsWriter.advance(sizeof(int));
    const int tempsSizeBytes = count * sizeof(float);
    solverTempsWriter.reserve(tempsSizeBytes);
    solverTempsWriter.advance(tempsSizeBytes);

    const int schemaSize = int(hkGetByteOffset(start, out.m_jacobianSchemas.val()));
    header->m_schemaSizeDiv16 = schemaSize >> 4;
    schemaWriter.advance(schemaSize);
  }
}
} // namespace hknpConstraintAtomSolverSetup
}   // namespace f4m_1418f7730
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418f7c40
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_NULL")
namespace f4m_1418f7c40 {
#define HK_DISABLE_MATH_CONSTRUCTORS

#ifndef HK_NULL
#define HK_NULL 0
#endif

// Forward declarations (// src: PC_PDB_2019, Havok 2014.1.0)
class hkBlockStreamAllocator;
class hkThreadLocalBlockStreamAllocator;
struct hkpConstraintAtom;
struct hkpConstraintRuntime;
class hkpConstraintInstance;
class hkpViolatedConstraintArray;
class hkpConstraintQueryOut;
class hknpWorld;
class hknpMotionManager;

struct hknpBodyIdBaseDiscriminant;
struct hknpMotionIdBaseDiscriminant;
struct hknpConstraintIdDiscriminant;
struct hknpImmediateConstraintIdDiscriminant;
struct hknpSolverIdDiscriminant;

typedef hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> hknpConstraintId;
typedef hkHandle<unsigned short, 65535, hknpImmediateConstraintIdDiscriminant> hknpImmediateConstraintId;
typedef hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> hknpSolverId;

// src: PC_PDB_2019
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    __forceinline hknpBodyId() {}
    __forceinline hknpBodyId(int v) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(v) {}
};

// src: PC_PDB_2019
struct hknpMotionId : public hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>
{
    __forceinline hknpMotionId() {}
    __forceinline hknpMotionId(int v) : hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>(v) {}
};

// src: Havok 2014.1.0 (hkpSolverResults.h)
class hkpSolverResults
{
public:
    hkReal m_impulseApplied;
    hkReal m_internalSolverData;
};

// src: Havok 2014.1.0 (hkpSolverElemTemp.h)
struct hkpSolverElemTemp
{
    union
    {
        hkReal m_impulseApplied;
        hkReal m_usedImpulseFactor;
    };
};

// src: Havok 2013.2 (hkpJacobianSchema.h:178-185)
class hkpJacobianSchema
{
public:
    enum SchemaType
    {
        SCHEMA_TYPE_END = 0,
        SCHEMA_TYPE_HEADER = 1,
    };

    typedef hkEnum<SchemaType, hkInt8> JointSchemaType;

    static __forceinline void setType(hkpJacobianSchema* schema, SchemaType type)
    {
        *reinterpret_cast<hkReal*>(schema) += FLT_EPSILON;
        *reinterpret_cast<JointSchemaType*>(schema) = type;
    }
};

// src: Havok 2014.1.0 (hkBlockStreamBaseBlock.h, hkBlockStreamBaseStream.h, hkBlockStreamBaseIterators.h, hkBlockStreamBaseRange.h)
namespace hkBlockStreamBase
{
    class Stream;
    class Writer;

    struct Block
    {
        enum
        {
            BLOCK_TOTAL_SIZE = 1024 * 4,
            BLOCK_HEADER_SIZE = 32,
            BLOCK_DATA_SIZE = BLOCK_TOTAL_SIZE - BLOCK_HEADER_SIZE,
            BLOCK_ALIGNMENT = 128,
        };

        typedef hkUint16 CountType;

        __forceinline void* begin() { return m_data; }
        __forceinline const void* begin() const { return m_data; }

        __declspec(align(16)) hkUint32 m_numElementsAndBytesUsed;
        int m_blockIndexInStream;
        Block* m_next;
        hkBlockStreamAllocator* m_allocator;
        Stream* m_blockStream;
        __declspec(align(16)) hkUchar m_data[BLOCK_DATA_SIZE];
    };

    class Stream
    {
    public:
        typedef hkThreadLocalBlockStreamAllocator Allocator;

        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        Stream* m_blockStreamPpu;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<Block*, 24, hkContainerHeapAllocator> m_blocks;
    };

    class Writer
    {
    public:
        __forceinline Writer() { m_blockStream = HK_NULL; }
        __forceinline ~Writer() {}

        void setToStartOfStream(Stream::Allocator* allocator, Stream* blockStreamPpu);
        void setToEndOfStream(Stream::Allocator* allocator, Stream* blockStreamPpu);

        __forceinline void advance(int numBytes)
        {
            int nextLocation = m_currentByteLocation + numBytes;
            int numElements = m_currentBlockNumElems + 1;
            m_currentByteLocation = nextLocation;
            m_currentBlockNumElems = numElements;
        }

        void finalize();

        __forceinline void* reserveBytes(int numBytes)
        {
            int nextLocation = m_currentByteLocation + numBytes;
            if (nextLocation <= Block::BLOCK_DATA_SIZE)
            {
                return hkAddByteOffset(m_currentBlock->begin(), m_currentByteLocation);
            }
            else
            {
                return allocateAndAccessNewBlock();
            }
        }

        __forceinline void* advanceAndReserveNext(int currentNumBytes, int reservedNumBytes)
        {
            advance(currentNumBytes);
            return reserveBytes(reservedNumBytes);
        }

    protected:
        void* allocateAndAccessNewBlock();

    public:
        hkPadSpu<Stream*> m_blockStream;
        hkPadSpu<Block*> m_currentBlock;
        hkPadSpu<int> m_currentByteLocation;
        hkPadSpu<int> m_currentBlockNumElems;
        hkPadSpu<Stream::Allocator*> m_tlAllocator;
        hkBool m_finalized;
        int m_accessSize;
    };

    class Range
    {
    public:
        __forceinline Range() : m_numElements(0) {}

        __forceinline bool isEmpty() const { return m_numElements == 0; }

        __forceinline void setStartPoint(const Writer* __restrict writer)
        {
            Block* currentBlock = writer->m_currentBlock;
            Block::CountType startByteLocation = Block::CountType(writer->m_currentByteLocation);
            Block::CountType startBlockNumElements = Block::CountType(writer->m_currentBlockNumElems);
            int numElements = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);

            m_startBlock = currentBlock;
            m_startByteLocation = startByteLocation;
            m_startBlockNumElements = startBlockNumElements;
            m_numElements = numElements;
        }

        void setEndPoint(const Writer* __restrict it);

    public:
        __declspec(align(16)) Block* m_startBlock;
        Block::CountType m_startByteLocation;
        Block::CountType m_startBlockNumElements;
        int m_numElements;
    };

    class LinkedRange : public Range
    {
    public:
        __forceinline LinkedRange() : Range(), m_next(HK_NULL) {}

        template <typename T>
        __forceinline void appendPersistentRange(T* __restrict range)
        {
            if (m_numElements == 0)
            {
                *((T*)this) = *range;
                return;
            }
            range->m_next = m_next;
            m_next = range;
        }

    public:
        LinkedRange* m_next;
    };
}

// src: Havok 2014.1.0 (hkBlockStream.h)
template <typename T>
class hkBlockStream : public hkBlockStreamBase::Stream
{
public:
    class Writer : public hkBlockStreamBase::Writer
    {
    public:
        template <typename T2>
        __forceinline T2* reserve()
        {
            return (T2*)hkBlockStreamBase::Writer::reserveBytes(sizeof(T2));
        }

        template <typename T2>
        __forceinline T2* reserve(int numBytes)
        {
            return (T2*)hkBlockStreamBase::Writer::reserveBytes(numBytes);
        }

        __forceinline T* reserve(int numBytes)
        {
            return (T*)hkBlockStreamBase::Writer::reserveBytes(numBytes);
        }
    };
};

// src: Havok 2014.1.0 (hkpVelocityAccumulator.h)
class hkpVelocityAccumulator
{
public:
    enum hkpAccumulatorType
    {
        HK_RIGID_BODY,
        HK_KEYFRAMED_RIGID_BODY,
        HK_NO_GRAVITY_RIGID_BODY,
        HK_END
    };

    enum hkpAccumulatorContext
    {
        ACCUMULATOR_CONTEXT_BUILD_JACOBIANS,
        ACCUMULATOR_CONTEXT_SOLVER,
    };

    hkEnum<hkpAccumulatorType, hkUint8> m_type;
    hkEnum<hkpAccumulatorContext, hkUint8> m_context;
    hkUint32 m_deactivationClass;
    hkReal m_gravityFactor;

    hkVector4f m_linearVel;
    hkVector4f m_angularVel;
    hkVector4f m_invMasses;

    __forceinline void setCenterOfMassInWorld(const hkVector4f& worldCenterOfMass)
    {
        m_scratch3 = worldCenterOfMass;
    }

    __forceinline void setCoreFromWorldMatrix(const hkMatrix3f& rot)
    {
        *(hkRotationf*)&m_scratch0 = *(const hkRotationf*)&rot;
    }

    hkVector4f m_scratch0;
    hkVector4f m_scratch1;
    hkVector4f m_scratch2;
    hkVector4f m_scratch3;
};

// src: Havok 2014.1.0 (hkpVelocityAccumulator.h)
class hkpVelocityAccumulator2 : public hkpVelocityAccumulator
{
public:
    hkQuaternionf m_coreQworld;
    hkVector4f m_prevIntegrationLinearVelocity;
    hkVector4f m_prevIntegrationAngularVelocity;
};

// src: Havok 2014.1.0 (hkpConstraintQueryIn.h)
class hkpConstraintQueryStepInfo
{
public:
    __declspec(align(16)) hkPadSpu<hkReal> m_subStepDeltaTime;
    hkPadSpu<hkReal> m_microStepDeltaTime;
    hkPadSpu<hkReal> m_subStepInvDeltaTime;
    hkPadSpu<hkReal> m_frameDeltaTime;
    hkPadSpu<hkReal> m_frameInvDeltaTime;
    hkPadSpu<hkReal> m_invNumSteps;
    hkPadSpu<hkReal> m_invNumStepsTimesMicroSteps;
    hkPadSpu<hkReal> m_maxConstraintViolationSqrd;
    hkPadSpu<hkReal> m_rhsFactor;
    hkPadSpu<hkReal> m_virtMassFactor;
    hkPadSpu<hkReal> m_frictionRhsFactor;
};

class hkpConstraintQueryIn : public hkpConstraintQueryStepInfo
{
public:
    typedef void(__cdecl* FnBeginConstraints)(const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out, hkpSolverResults* sr, int solverResultStriding);

    hkpConstraintQueryIn(FnBeginConstraints beginConstraintsFunc) : m_beginConstraints(beginConstraintsFunc) {}

    __declspec(align(16)) hkPadSpu<const hkpVelocityAccumulator*> m_bodyA;
    hkPadSpu<const hkpVelocityAccumulator*> m_bodyB;
    hkPadSpu<const hkTransformf*> m_transformA;
    hkPadSpu<const hkTransformf*> m_transformB;
    hkPadSpu<hkReal> m_tau;
    hkPadSpu<hkReal> m_damping;
    hkSimdFloat32 m_maxConstraintViolationSqrd;
    hkPadSpu<hkpConstraintInstance*> m_constraintInstance;
    hkPadSpu<hkpViolatedConstraintArray*> m_violatedConstraints;
    hkPadSpu<hkUint32> m_accumulatorAIndex;
    hkPadSpu<hkUint32> m_accumulatorBIndex;
    FnBeginConstraints m_beginConstraints;
};

// src: Havok 2014.1.0 (hkpConstraintQueryOut.h)
class hkpConstraintQueryOut
{
public:
    hkPadSpu<hkpJacobianSchema*> m_jacobianSchemas;
    hkPadSpu<hkpConstraintRuntime*> m_constraintRuntime;
    hkPadSpu<void*> m_constraintRuntimeInMainMemory;
};

// src: PC_PDB_2019
struct hknpCollisionFlags : public hkFlags<void, int>
{
    enum Enum
    {
        IS_STATIC = 0x0001,
    };
};

// src: PC_PDB_2019
class hknpBody
{
public:
    __forceinline const hkTransformf& getTransform() const { return m_transform; }
    __forceinline unsigned int isStatic() const { return m_flags.anyIsSet(hknpCollisionFlags::IS_STATIC); }

    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    hkUint8 _pad44[0x24];
    hknpMotionId m_motionId;
    hkUint8 _pad6c[0x24];
};

// src: PC_PDB_2019
class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hknpSolverId m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hkUint16 m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

// src: PC_PDB_2019
class hknpConstraint
{
public:
    enum FlagsEnum
    {
        IS_IMMEDIATE = 0x0002,
    };

    __forceinline unsigned int isImmediate() const { return m_flags.anyIsSet(IS_IMMEDIATE); }

    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
    void* m_data;
    hknpConstraintId m_id;
    hknpImmediateConstraintId m_immediateId;
    hkFlags<FlagsEnum, unsigned char> m_flags;
    unsigned char m_type;
    const hkpConstraintAtom* m_atoms;
    unsigned short m_sizeOfAtoms;
    unsigned short m_sizeOfSchemas;
    unsigned char m_numSolverResults;
    unsigned char m_numSolverElemTemps;
    unsigned short m_runtimeSize;
    hkpConstraintRuntime* m_runtime;
    unsigned long long m_userData;
};

// src: PC_PDB_2019
class hknpBodyManager
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId id) const { return m_bodies[id.value()]; }

    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    hkUint8 _pad20[0xa8];
};

// src: PC_PDB_2019
class hknpMotionManager
{
public:
    __forceinline const hknpMotion& getMotion(hknpMotionId id) const { return m_motions[id.value()]; }

    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
    hkUint8 _pad18[0x30];
};

// src: PC_PDB_2019
class hknpWorld : public hkReferencedObject
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId id) const { return m_bodyManager.getBody(id); }
    __forceinline const hknpMotion& getMotion(hknpMotionId id) const { return m_motionManager.getMotion(id); }

    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hkUint8 _pad120[0x210];
    hknpSolverInfo m_solverInfo;
    hkUint8 _pad470[0x220];
};

// src: PC_PDB_2019
class hknpSimulationThreadContext
{
public:
    hkUint8 _pad00[0x270];
    hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_tempAllocator;
    hkUint8 _pad278[0x168];
};

// src: PC_PDB_2019
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
    __forceinline hknpCsJacRange(unsigned char solverId) : hkBlockStreamBase::LinkedRange(), m_solverId(solverId) {}

    unsigned char m_solverId;
};

class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
    __forceinline hknpCsJacAndTempsRange(unsigned char solverId) : hknpCsJacRange(solverId) {}

    hkBlockStreamBase::Range m_tempsRange;
};

class hknpCsAtomJacRange : public hknpCsJacAndTempsRange
{
public:
    __forceinline hknpCsAtomJacRange(unsigned char solverId) : hknpCsJacAndTempsRange(solverId) {}
};

template <typename T>
class hknpGrid
{
public:
    __forceinline T& operator[](int idx) { return m_entries[idx]; }

    hkArray<T, hkContainerHeapAllocator> m_entries;
};

class hknpCsAtomJacGrid : public hknpGrid<hknpCsAtomJacRange>
{
};

class hknpCsUint8Writer : public hkBlockStream<unsigned char>::Writer
{
};

class hknpCsAtomJacWriter : public hknpCsUint8Writer
{
};

struct hknpCollisionPair
{
    hknpSolverId m_id[2];
    unsigned char m_cell[2];
};

class hknpCdPairStream : public hkBlockStream<hknpCollisionPair>
{
};

class hknpCdPairWriter : public hkBlockStream<hknpCollisionPair>::Writer
{
};

// src: PC_PDB_2019 (hknpJacobianHeaderSchema, size 0x20)
class hknpJacobianHeaderSchema
{
public:
    __forceinline void initHeader(hkpSolverResults* sr, int solverResultStriding, const hknpConstraint* constraint)
    {
        hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema*>(this), hkpJacobianSchema::SCHEMA_TYPE_HEADER);
        m_constraintId = constraint->isImmediate() ? hknpConstraintId::invalid() : constraint->m_id;
        m_solverResultInMainMemory = sr;
        m_immediateConstraintId = constraint->m_immediateId;
        m_solverResultStriding = static_cast<hkUint8>(solverResultStriding);
    }

    unsigned char m_typeLittleEndian;
    unsigned char m_solverResultStriding;
    hkFlags<hknpConstraint::FlagsEnum, unsigned char> m_flags;
    unsigned char m_typeBigEndian;
    hknpSolverId m_bodyASolverIndex;
    hknpSolverId m_bodyBSolverIndex;
    unsigned char m_cellIndexA;
    unsigned char m_cellIndexB;
    unsigned char m_isLinkFlipped;
    unsigned char m_schemaSizeDiv16;
    hkpSolverResults* m_solverResultInMainMemory;
    hknpConstraintId m_constraintId;
    hknpImmediateConstraintId m_immediateConstraintId;
};

// src: PC_PDB_2019 (hknpSpaceSplitter::isLinkFlipped)
class hknpSpaceSplitter
{
public:
    static __forceinline int isLinkFlipped(int cellA, int cellB)
    {
        return static_cast<int>(static_cast<unsigned int>(cellB - cellA) >> 31);
    }
};

void __cdecl FUN_1419d7a30(const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out, hkpSolverResults* sr, int solverResultStriding);
void __cdecl hknpSolverBuildJacobianFromAtomsNotContact(const hkpConstraintAtom* atoms, int sizeOfAllAtoms, const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out);

namespace hknpConstraintAtomSolverSetup
{
    struct ConstraintState
    {
        unsigned short m_islandIndex;
        unsigned short m_linkIndex;
        hknpConstraintId m_constraintId;
    };

    void __cdecl setupConstraintStepInfo(const hknpSolverInfo& solverInfo, hkpConstraintQueryStepInfo* __restrict stepInfo);

    static __forceinline hknpJacobianHeaderSchema* _buildHeaderSchema(
        const hkpConstraintQueryIn&,
        hkpConstraintQueryOut& out,
        const hknpConstraint* constraint)
    {
        hknpJacobianHeaderSchema* __restrict sc = reinterpret_cast<hknpJacobianHeaderSchema*>(out.m_jacobianSchemas.val());
        hkpSolverResults* sr = reinterpret_cast<hkpSolverResults*>(out.m_constraintRuntime.val());
        sc->initHeader(sr, sizeof(hkpSolverResults), constraint);
        out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema*>(hkAddByteOffset(sc, sizeof(hknpJacobianHeaderSchema)));
        return sc;
    }

    static __forceinline void _initVelocityAccumulator(const hknpMotion& motion, hkpVelocityAccumulator2& velAccum)
    {
        velAccum.m_linearVel = motion.m_linearVelocity;
        velAccum.m_angularVel = motion.m_angularVelocity;
        velAccum.m_invMasses.load<4>(motion.m_inverseInertia);

        hkQuaternionf coreQworld;
        coreQworld.setInverse(motion.m_orientation);
        hkRotationf coreFromWorld;
        coreFromWorld.set(coreQworld);

        velAccum.setCoreFromWorldMatrix(coreFromWorld);
        velAccum.setCenterOfMassInWorld(motion.m_centerOfMassAndMassFactor);
        velAccum.m_coreQworld = coreQworld;
        velAccum.m_prevIntegrationLinearVelocity = motion.m_previousStepLinearVelocity;
        velAccum.m_prevIntegrationAngularVelocity = motion.m_previousStepAngularVelocity;
    }

    void __cdecl buildJacobiansMt(
        const hknpSimulationThreadContext& tl,
        hknpWorld* world,
        hknpConstraint* constraints,
        const hkArray<ConstraintState, hkContainerHeapAllocator>& states,
        int firstIndex,
        int lastIndex,
        hknpCsAtomJacGrid& grid,
        hkBlockStream<unsigned char>* stream,
        hkBlockStream<unsigned char>* solverTempsStream,
        hknpCdPairStream* activePairStream)
    {
        if (states.isEmpty())
        {
            return;
        }

        hkpConstraintQueryIn in(FUN_1419d7a30);
        setupConstraintStepInfo(world->m_solverInfo, &in);

        in.m_tau = world->m_solverInfo.m_tau;
        in.m_damping = world->m_solverInfo.m_damping.getReal();
        in.m_maxConstraintViolationSqrd = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
        in.m_constraintInstance = HK_NULL;
        in.m_violatedConstraints = HK_NULL;

        hkpVelocityAccumulator2 velAccumA;
        hkpVelocityAccumulator2 velAccumB;
        in.m_bodyA = &velAccumA;
        in.m_bodyB = &velAccumB;

        hknpCsAtomJacWriter jacConstraintWriter;
        jacConstraintWriter.setToEndOfStream(tl.m_tempAllocator, stream);

        hknpCsUint8Writer solverTempsWriter;
        solverTempsWriter.setToEndOfStream(tl.m_tempAllocator, solverTempsStream);

        hknpCdPairWriter activePairWriter;
        if (activePairStream)
        {
            activePairWriter.setToEndOfStream(tl.m_tempAllocator, activePairStream);
        }

        hknpCsAtomJacRange jacobianRange(1);
        int currentLinkIndex = -1;

        for (int i = firstIndex; i <= lastIndex; i++)
        {
            const int linkIndex = states[i].m_linkIndex;
            if (linkIndex != currentLinkIndex)
            {
                if (currentLinkIndex != -1)
                {
                    jacobianRange.setEndPoint(&jacConstraintWriter);
                    jacobianRange.m_tempsRange.setEndPoint(&solverTempsWriter);
                    if (!jacobianRange.isEmpty())
                    {
                        hknpCsAtomJacRange* presistentRange = jacConstraintWriter.reserve<hknpCsAtomJacRange>();
                        *presistentRange = jacobianRange;
                        grid[currentLinkIndex].appendPersistentRange(presistentRange);
                        jacConstraintWriter.advance(sizeof(hknpCsAtomJacRange));
                    }
                }
                currentLinkIndex = linkIndex;
                jacobianRange.setStartPoint(&jacConstraintWriter);
                jacobianRange.m_tempsRange.setStartPoint(&solverTempsWriter);
            }

            const hknpConstraint& constraint = constraints[states[i].m_constraintId.value()];
            const hknpBody& bodyA = world->getBody(constraint.m_bodyIdA);
            const hknpBody& bodyB = world->getBody(constraint.m_bodyIdB);
            const hknpMotion* __restrict motionA = &world->getMotion(bodyA.m_motionId);
            const hknpMotion* __restrict motionB = &world->getMotion(bodyB.m_motionId);
            hknpSolverId solverIdA = motionA->m_solverId;
            hknpSolverId solverIdB = motionB->m_solverId;

            if (solverIdA.isValid() && solverIdB.isValid())
            {
                unsigned char cellIndexA = motionA->m_cellIndex;
                unsigned char cellIndexB = motionB->m_cellIndex;

                if (activePairStream && !bodyA.isStatic() && !bodyB.isStatic())
                {
                    hknpCollisionPair* __restrict activePair = activePairWriter.reserve(sizeof(hknpCollisionPair));
                    activePair->m_cell[0] = cellIndexA;
                    activePair->m_cell[1] = cellIndexB;
                    activePair->m_id[0] = solverIdA;
                    activePair->m_id[1] = solverIdB;
                    activePairWriter.advance(sizeof(hknpCollisionPair));
                }

                in.m_accumulatorAIndex = 0x7fff;
                in.m_accumulatorBIndex = 0x7fff;
                in.m_transformA = &bodyA.getTransform();
                in.m_transformB = &bodyB.getTransform();

                hkpConstraintQueryOut out;
                out.m_constraintRuntime = constraint.m_runtime;
                out.m_constraintRuntimeInMainMemory = out.m_constraintRuntime;

                out.m_jacobianSchemas = jacConstraintWriter.reserve<hkpJacobianSchema>(constraint.m_sizeOfSchemas);

                hknpJacobianHeaderSchema* __restrict header = _buildHeaderSchema(in, out, &constraint);
                header->m_bodyASolverIndex = solverIdA;
                header->m_bodyBSolverIndex = solverIdB;
                header->m_cellIndexA = cellIndexA;
                header->m_cellIndexB = cellIndexB;
                header->m_isLinkFlipped = static_cast<hkUint8>(hknpSpaceSplitter::isLinkFlipped(cellIndexA, cellIndexB));
                header->m_flags = constraint.m_flags;
                _initVelocityAccumulator(*motionA, velAccumA);
                _initVelocityAccumulator(*motionB, velAccumB);

                hknpSolverBuildJacobianFromAtomsNotContact(constraint.m_atoms, constraint.m_sizeOfAtoms, in, out);

                int* numTempsPtr = solverTempsWriter.reserve<int>();
                *numTempsPtr = constraint.m_numSolverElemTemps;
                solverTempsWriter.advance(sizeof(int));

                int solverTempsSize = constraint.m_numSolverElemTemps * sizeof(hkpSolverElemTemp);
                solverTempsWriter.reserve(solverTempsSize);
                solverTempsWriter.advance(solverTempsSize);

                int schemaSize = hkGetByteOffsetInt(header, out.m_jacobianSchemas.val());
                header->m_schemaSizeDiv16 = static_cast<hkUint8>(schemaSize >> 4);
                jacConstraintWriter.advance(schemaSize);
            }
        }

        if (currentLinkIndex != -1)
        {
            jacobianRange.setEndPoint(&jacConstraintWriter);
            jacobianRange.m_tempsRange.setEndPoint(&solverTempsWriter);
            if (!jacobianRange.isEmpty())
            {
                hknpCsAtomJacRange* presistentRange = jacConstraintWriter.reserve<hknpCsAtomJacRange>();
                *presistentRange = jacobianRange;
                grid[currentLinkIndex].appendPersistentRange(presistentRange);
                jacConstraintWriter.advance(sizeof(hknpCsAtomJacRange));
            }
        }

        if (activePairStream)
        {
            activePairWriter.finalize();
        }
        solverTempsWriter.finalize();
        jacConstraintWriter.finalize();
    }
}
}   // namespace f4m_1418f7c40
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_NULL")
