// src/f4staging/f4blk_141890000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418951a0
namespace f4m_1418951a0 {
class hkThreadLocalBlockStreamAllocator;
class hknpSolverStepInfo;

class hkBlockStreamBase
{
public:
    class Block;
    class Stream;

    class Range
    {
    public:
        bool isEmpty() const { return m_numElements == 0; }

        Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;
    };

    class LinkedRange : public Range
    {
    public:
        LinkedRange* m_next;
        uint8_t m_pad18[0x8];
    };

    class Writer
    {
    public:
        Writer() : m_blockStream(0) {}

        void setToEndOfStream(hkThreadLocalBlockStreamAllocator* tlAllocator, Stream* blockStream);
        void finalize();

        Stream* m_blockStream;
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
        hkThreadLocalBlockStreamAllocator* m_tlAllocator;
        bool m_finalized;
        int m_accessSize;
    };
};

class hkBlockStreamBase::Stream
{
};

template <typename T>
class hkBlockStream : public hkBlockStreamBase::Stream
{
public:
    class Writer : public hkBlockStreamBase::Writer
    {
    };
};

class hknpCsUint8Writer : public hkBlockStream<unsigned char>::Writer
{
};

class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
    unsigned char m_solverId;
    uint8_t m_pad21[0xf];
};

class hknpConstraintSolver : public hkReferencedObject
{
public:
    virtual hknpCsJacRange* allocateTemps(hknpCsJacRange* range, hknpCsUint8Writer** tempsWriters);
};

class hknpThreadSafetyCheck
{
public:
    template <int WRITE_ACCESS>
    class Accessor
    {
    public:
        Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireWriteAccess(); }
        ~Accessor() { m_owner.releaseWriteAccess(); }

        hknpThreadSafetyCheck& m_owner;
    };

    void acquireWriteAccess();
    void releaseWriteAccess();
};

class hknpModifierManager
{
public:
    uint8_t m_pad000[0x568];
    hknpConstraintSolver* m_constraintSolvers[8];
};

class hknpWorld
{
public:
    hknpModifierManager* getModifierManager()
    {
        hknpThreadSafetyCheck::Accessor<1> accessor(m_threadSafetyCheck);
        return m_modifierManager;
    }

    uint8_t m_pad000[0x150];
    hknpModifierManager* m_modifierManager;
    uint8_t m_pad158[0x538];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpSimulationThreadContext
{
public:
    hkPadSpu<hknpWorld*> m_world;
    uint8_t m_pad008[0x268];
    hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_tempAllocator;
};

class hknpCsJacGridSchedulerInfo
{
public:
    int m_flags;
    unsigned char m_priority;
};

class hknpCsAbstractJacGrid
{
public:
    hknpCsJacRange* getEntry(int index) { return reinterpret_cast<hknpCsJacRange*>(m_ranges + m_stride * index); }

    int m_stride;
    int m_size;
    unsigned char* m_ranges;
};

class hknpSolverUtil
{
public:
    static void allocateSolverTemps(const hknpSimulationThreadContext& tl, const hknpCsJacGridSchedulerInfo* jacGridInfos,
        hknpCsAbstractJacGrid* jacGrids, int jacGridCount, hkBlockStream<unsigned char>* __restrict solverTempsStream,
        hkBlockStream<unsigned char>* __restrict contactSolverTempsStream);
};

// src: PC_PDB_2019 0x1418951a0
void hknpSolverUtil::allocateSolverTemps(const hknpSimulationThreadContext& tl, const hknpCsJacGridSchedulerInfo* jacGridInfos,
    hknpCsAbstractJacGrid* jacGrids, int jacGridCount, hkBlockStream<unsigned char>* __restrict solverTempsStream,
    hkBlockStream<unsigned char>* __restrict contactSolverTempsStream)
{
    hknpModifierManager* modifierManager = tl.m_world->getModifierManager();

    hknpCsUint8Writer sharedTempsWriter;
    sharedTempsWriter.setToEndOfStream(tl.m_tempAllocator, solverTempsStream);
    hknpCsUint8Writer contactTempsWriter;
    contactTempsWriter.setToEndOfStream(tl.m_tempAllocator, contactSolverTempsStream);

    hknpCsUint8Writer* tempsWriters[8];
    tempsWriters[0] = &contactTempsWriter;
    tempsWriters[1] = &sharedTempsWriter;
    for (int i = 2; i < 8; i++)
    {
        tempsWriters[i] = 0;
    }

    for (int gridIndex = 0; gridIndex < jacGridCount; gridIndex++)
    {
        hknpCsAbstractJacGrid& grid = jacGrids[gridIndex];
        for (int entryIndex = 0; entryIndex < grid.m_size; entryIndex++)
        {
            hknpCsJacRange* range = grid.getEntry(entryIndex);
            if (!range->isEmpty())
            {
                do
                {
                    range = modifierManager->m_constraintSolvers[range->m_solverId]->allocateTemps(range, tempsWriters);
                } while (range);
            }
        }
    }

    contactTempsWriter.finalize();
    sharedTempsWriter.finalize();
}
}   // namespace f4m_1418951a0

// @f4 0x141895300
namespace f4m_141895300 {
struct hkcdManifold4 {
    int m_numPoints;
    float m_minimumDistance;
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    float m_distances[4];
    hkVector4f m_positions[4];
};

class hknpMotion {
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hkUint32 m_firstAttachedBodyId;
    hkUint32 m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hkUint16 m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    hkUint8 m_cellIndex;
    hkUint8 m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

class hknpSolverUtil {
public:
    static void calculateProjectedPointVelocitiesUsingIntegratedVelocities(
        const hkcdManifold4&, const hknpMotion*, const hknpMotion*, hkVector4f* __restrict);
};

// src: PC_PDB_2019 0x141895300
void hknpSolverUtil::calculateProjectedPointVelocitiesUsingIntegratedVelocities(
    const hkcdManifold4& manifold, const hknpMotion* motionA, const hknpMotion* motionB,
    hkVector4f* __restrict projectedPointVelocitiesOut)
{
    hkMxVectorf<4> positions, armA, armB;
    positions.moveLoad(manifold.m_positions);
    hkMxSinglef<4> centerA(motionA->m_centerOfMassAndMassFactor);
    hkMxSinglef<4> centerB(motionB->m_centerOfMassAndMassFactor);
    armA.setSub(positions, centerA);
    armB.setSub(positions, centerB);

    hkVector4f angularA, angularB;
    angularA._setRotatedDir(motionA->m_orientation, motionA->m_previousStepAngularVelocity);
    hkMxSinglef<4> spinA(angularA);
    angularB._setRotatedDir(motionB->m_orientation, motionB->m_previousStepAngularVelocity);
    hkMxSinglef<4> spinB(angularB);

    hkVector4f linear;
    linear.setSub(motionA->m_previousStepLinearVelocity, motionB->m_previousStepLinearVelocity);
    hkSimdFloat32 speed = linear.dot<3>(manifold.m_normal);

    hkMxVectorf<4> velocityA, velocityB, relative;
    velocityA.setCross(spinA, armA);
    velocityB.setCross(spinB, armB);
    relative.setSub(velocityA, velocityB);

    hkMxRealf<4> projected;
    projected.setDot<3>(hkMxSinglef<4>(manifold.m_normal), relative);
    hkVector4f rotational;
    projected.storePacked(rotational);

    projectedPointVelocitiesOut->setAdd(rotational, speed);
}
}   // namespace f4m_141895300

// @f4 0x141895660
namespace f4m_141895660 {
// src: PC_PDB_2019 (manifold layout and member names)
struct hkcdManifold4
{
    int m_numPoints;
    float m_minimumDistance;
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    float m_distances[4];
    hkVector4f m_positions[4];
};

// src: PC_PDB_2019 (motion layout and member names)
class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    unsigned int m_firstAttachedBodyId;
    unsigned int m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    unsigned short m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

class hknpSolverUtil
{
public:
    static void calculateProjectedPointVelocities(const hkcdManifold4& manifold,
        const hknpMotion* motionA, const hknpMotion* motionB,
        hkVector4f* __restrict projectedPointVelocitiesOut);
};

// src: PC_PDB_2019 0x141895660
void hknpSolverUtil::calculateProjectedPointVelocities(const hkcdManifold4& manifold,
    const hknpMotion* motionA, const hknpMotion* motionB,
    hkVector4f* __restrict projectedPointVelocitiesOut)
{
    hkMxVectorf<4> positions, armA, armB;
    positions.moveLoad(manifold.m_positions);
    hkMxSinglef<4> centerA(motionA->m_centerOfMassAndMassFactor);
    hkMxSinglef<4> centerB(motionB->m_centerOfMassAndMassFactor);
    armA.setSub(positions, centerA);
    armB.setSub(positions, centerB);

    hkVector4f angularA, angularB;
    angularA._setRotatedDir(motionA->m_orientation, motionA->m_angularVelocity);
    hkMxSinglef<4> spinA(angularA);
    angularB._setRotatedDir(motionB->m_orientation, motionB->m_angularVelocity);
    hkMxSinglef<4> spinB(angularB);

    hkVector4f linear;
    linear.setSub(motionA->m_linearVelocity, motionB->m_linearVelocity);
    hkSimdFloat32 speed = linear.dot<3>(manifold.m_normal);

    hkMxVectorf<4> velocityA, velocityB, relative;
    velocityA.setCross(spinA, armA);
    velocityB.setCross(spinB, armB);
    relative.setSub(velocityA, velocityB);

    hkMxRealf<4> projected;
    projected.setDot<3>(hkMxSinglef<4>(manifold.m_normal), relative);
    hkVector4f rotational;
    projected.storePacked(rotational);

    projectedPointVelocitiesOut->setAdd(rotational, speed);
}
}   // namespace f4m_141895660

// @f4 0x141895a80
namespace f4m_141895a80 {
// The priority comparator the Jacobian grid sorter orders its entries with.
struct JacGridPrioritySorter {
    const void* m_pOwner;   // +0x00
};

void FUN_141895aa0(unsigned char* pArr, int lb, int ub, JacGridPrioritySorter cmpLess);

// src: PC_PDB_2019 0x141895a80
void FUN_141895a80(unsigned char* pArr, int iSize, JacGridPrioritySorter cmpLess)
{
    if (iSize > 1)
        FUN_141895aa0(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace f4m_141895a80

// @f4 0x141895aa0
namespace f4m_141895aa0 {
// src: PDB 1.10.155 (hkAlgorithm::quickSortRecursive<unsigned char, JacGridPrioritySorter>, sort/hksort.inl)

struct JacGridEntry
{
    unsigned int unk00;
    unsigned char priority;
    unsigned char unk05[3];
};

struct JacGridPrioritySorter
{
    const JacGridEntry* entries;

    bool operator()(unsigned char a, unsigned char b) const
    {
        return entries[a].priority < entries[b].priority;
    }
};

void FUN_141895aa0(unsigned char* pArr, int d, int h, JacGridPrioritySorter cmpLess)
{
    int i;
    int j;

begin:
    i = h;
    j = d;

    unsigned char cmpValue = pArr[(i + j) >> 1];

    do
    {
        while (cmpLess(pArr[j], cmpValue))
        {
            j++;
        }
        while (cmpLess(cmpValue, pArr[i]))
        {
            i--;
        }

        if (i >= j)
        {
            if (i != j)
            {
                unsigned char tmp = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = tmp;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i)
    {
        FUN_141895aa0(pArr, d, i, cmpLess);
    }

    if (j < h)
    {
        d = j;
        goto begin;
    }
}
}   // namespace f4m_141895aa0

// @f4 0x141895f20
namespace f4m_141895f20 {
// addr: 0x141895f20
// src: reasoned buffer release sequence

class Allocator_141895f20 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_141895f20 DAT_14382a4d0;

struct ByteBuffer_141895f20 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_141895f20(ByteBuffer_141895f20* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_141895f20* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141895f20
