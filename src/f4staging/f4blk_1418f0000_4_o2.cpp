// src/f4staging/f4blk_1418f0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"
#include <new>

// @f4 0x1418f42f0
namespace f4m_1418f42f0 {
extern void FUN_14175db30(uint64_t, uint64_t);

void FUN_1418f42f0(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  int64_t value1;
  int64_t value2;
  uint64_t value3;

  if (0 < (int)*(uint32_t *)(argument1 + 0x148)) {
    value3 = (uint64_t)*(uint32_t *)(argument1 + 0x148);
    value2 = 0;
    do {
      value1 = *(int64_t *)(argument1 + 0x140) + value2;
      FUN_14175db30((uint64_t)(value1 + 0x100), (uint64_t)(argument2));
      FUN_14175db30((uint64_t)(value1 + 0x200), (uint64_t)(argument2));
      FUN_14175db30((uint64_t)(value1), (uint64_t)(argument3));
      FUN_14175db30((uint64_t)(value1 + 0x300), (uint64_t)(argument3));
      FUN_14175db30((uint64_t)(value1 + 0x400), (uint64_t)(argument3));
      value2 = value2 + 0x500;
      value3 = value3 - 1;
    } while (value3 != 0);
  }
  FUN_14175db30((uint64_t)(argument1 + 0x40), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_1418f42f0

// @f4 0x1418f43c0
namespace f4m_1418f43c0 {
extern const hkUint8 DAT_145b06c90[][17];   // grid cell pair to link index

class hkThreadLocalBlockStreamAllocator
{
public:
    void clear();
};

class hkBlockStreamBase
{
public:
    struct Block
    {
        hkUint16 m_numElements;
    };

    class Stream;
    class Writer;

    class Range
    {
    public:
        __forceinline Range() : m_numElements(0) {}
        __forceinline bool isEmpty() const { return m_numElements == 0; }
        __forceinline void setStartPoint(const Writer* __restrict writer);
        void setEndPoint(const Writer* __restrict writer);
        __forceinline void setEntireStream(const Stream* stream);

        Block* m_startBlock;
        hkUint16 m_startByteLocation;
        hkUint16 m_startBlockNumElements;
        int m_numElements;
    };

    class __declspec(align(16)) LinkedRange : public Range
    {
    public:
        LinkedRange* m_next;
    };

    class Stream
    {
    public:
        void initBlockStream(hkThreadLocalBlockStreamAllocator* tlAllocator, bool zeroNewBlocks = false);
        void reset(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator);
        void clear(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator);
        void append(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator, Stream* inStream);
        __forceinline int getTotalNumElems() const { return m_numTotalElements; }
        __forceinline bool isEmpty() const { return m_numTotalElements == 0; }

        hkThreadLocalBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        void* m_consumedBlocks;
        void* m_lastBlock;
        hkInplaceArrayAligned16<Block*, 24> m_blocks;
    };

    class Writer
    {
    public:
        __forceinline Writer() : m_blockStream(0) {}

        void setToEndOfStream(hkThreadLocalBlockStreamAllocator* tlAllocator, Stream* blockStream);
        void finalize();

        __forceinline void* reserve(int numBytes)
        {
            if (m_currentByteLocation + numBytes <= BLOCK_DATA_SIZE)
            {
                return reinterpret_cast<hkUint8*>(m_currentBlock) + BLOCK_HEADER_SIZE + m_currentByteLocation;
            }
            return allocateAndAccessNewBlock();
        }

        __forceinline void advance(int numBytes)
        {
            m_currentByteLocation += numBytes;
            m_currentBlockNumElems++;
        }

    protected:
        void* allocateAndAccessNewBlock();

    public:
        enum { BLOCK_HEADER_SIZE = 0x20, BLOCK_DATA_SIZE = 0xfe0 };

        Stream* m_blockStream;
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
        hkThreadLocalBlockStreamAllocator* m_tlAllocator;
        hkBool m_finalized;
    };

    class Reader
    {
    public:
        void setToStartOfStream(const Stream* stream);

        hkUint8 m_readerData[0x30];
    };
};

__forceinline void hkBlockStreamBase::Range::setStartPoint(const Writer* __restrict writer)
{
    Block* block = writer->m_currentBlock;
    const hkUint16 byteLocation = hkUint16(writer->m_currentByteLocation);
    const hkUint16 blockNumElems = hkUint16(writer->m_currentBlockNumElems);
    const int numElements = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);
    m_startBlock = block;
    m_startByteLocation = byteLocation;
    m_startBlockNumElements = blockNumElems;
    m_numElements = numElements;
}

__forceinline void hkBlockStreamBase::Range::setEntireStream(const Stream* stream)
{
    const bool isEmpty = stream->isEmpty();
    m_startBlock = !isEmpty ? stream->m_blocks[0] : 0;
    m_startByteLocation = 0;
    m_startBlockNumElements = !isEmpty ? m_startBlock->m_numElements : 0;
    m_numElements = stream->getTotalNumElems();
}

template <typename T>
class hkBlockStream : public hkBlockStreamBase::Stream
{
public:
    class Writer : public hkBlockStreamBase::Writer
    {
    };

    class Reader : public hkBlockStreamBase::Reader
    {
    };
};

struct hknpBodyId
{
    __forceinline int value() const { return m_value; }

    hkUint32 m_value;
};

struct hknpManifold;
class hknpMaterial;
class hknpModifierManager;
class hknpSimulationThreadContext;
struct hknpStreamContactJacobian;
template <int N> struct hknpMxContactJacobianBase;
class hknpCsContactJac;

struct hknpCollisionFlags
{
    __forceinline hknpCollisionFlags(hkUint32 bits) : m_bits(bits) {}

    hkUint32 m_bits;
};

class hknpCsContactJacWriter : public hkBlockStream<hknpCsContactJac>::Writer
{
public:
    struct SolveStateInfo
    {
        __forceinline void clear() { m_words[0] = 0; m_words[1] = 0; }

        int m_words[2];
    };

    __forceinline hknpCsContactJacWriter() { m_solveStateInfo.clear(); }

    SolveStateInfo m_solveStateInfo;
};

class __declspec(align(16)) hknpCsContactJacRange : public hkBlockStreamBase::LinkedRange
{
public:
    __forceinline hknpCsContactJacRange()
    {
        m_next = 0;
        m_isFirst = 0;
        m_solveStateIndex = 0;
        m_solveStateInfo.clear();
    }

    __forceinline void setStartPoint(hknpCsContactJacWriter* writer)
    {
        hkBlockStreamBase::Range::setStartPoint(writer);
        writer->m_solveStateInfo.clear();
    }

    __forceinline void setEndPoint(hknpCsContactJacWriter* writer)
    {
        hkBlockStreamBase::Range::setEndPoint(writer);
        m_solveStateInfo = writer->m_solveStateInfo;
    }

    __declspec(align(16)) hkUint8 m_isFirst;
    hkUint8 m_rangeData[0x3c - 0x21];
    int m_solveStateIndex;
    hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};

class hknpCsContactJacGrid
{
public:
    __forceinline void addRange(hknpCsContactJacWriter& writer, int index, const hknpCsContactJacRange& range)
    {
        if (!range.isEmpty())
        {
            hknpCsContactJacRange& head = m_entries[index];
            if (head.isEmpty())
            {
                head = range;
            }
            else
            {
                hknpCsContactJacRange* entry = static_cast<hknpCsContactJacRange*>(writer.reserve(sizeof(hknpCsContactJacRange)));
                *entry = range;
                if (head.isEmpty())
                {
                    head = *entry;
                }
                else
                {
                    entry->m_next = head.m_next;
                    head.m_next = entry;
                }
                writer.advance(sizeof(hknpCsContactJacRange));
            }
        }
    }

    hkArray<hknpCsContactJacRange> m_entries;
};

struct hknpStoredBodyId
{
    __forceinline hknpStoredBodyId(const hknpBodyId& id) : m_value(id.m_value) {}
    hkUint32 m_value;
};

class hkCommand
{
public:
    __forceinline hkCommand(hkUint8 filter, hkUint8 type, hkUint16 subType, int sizeInBytes) : m_filter(filter), m_type(type), m_subType(subType)
    {
        setSizeInBytes(sizeInBytes);
    }
    __forceinline void setSizeInBytes(int sizeInBytes) { m_sizeInBytes = hkUint16(sizeInBytes); }
    hkUint16 m_sizeInBytes;
    hkUint8 m_filter;
    hkUint8 m_type;
    hkUint16 m_subType;
};

class hknpBodyCommand : public hkCommand
{
public:
    __forceinline hknpBodyCommand(hknpBodyId bodyId, int sizeInBytes) : hkCommand(1, 2, 4, sizeInBytes), m_bodyId(bodyId) {}

    hknpStoredBodyId m_bodyId;
};

class hknpAddContactRangeCommand : public hknpBodyCommand
{
public:
    __forceinline hknpAddContactRangeCommand(hknpBodyId bodyId) : hknpBodyCommand(bodyId, sizeof(hknpAddContactRangeCommand)) {}

    hknpCsContactJacRange m_range;
    hknpCsContactJacGrid* m_jacGrid;
    int m_gridIndex;
};

class hknpCommandWriter : public hkReferencedObject
{
public:
    hkBlockStreamBase::Writer m_writer;
};

class hknpBody
{
public:
    // Low byte of the flags selected by the mask.
    __forceinline hkUint8 testFlags(hkUint32 mask) const
    {
        union { hkUint32 m_all; hkUint8 m_bytes[4]; } selected;
        selected.m_all = m_flags & mask;
        return selected.m_bytes[0];
    }

    hkUint8 m_bodyData0[0x40];
    hkUint32 m_flags;
    hkUint8 m_bodyData1[0x68 - 0x44];
    int m_motionId;
    hkUint8 m_bodyData2[4];
    hkUint16 m_materialId;
    hkUint8 m_bodyData3[0x90 - 0x72];
};

class hknpMotion
{
public:
    hkUint8 m_motionData[0x80];
};

class hknpMaterial
{
public:
    hkUint8 m_materialData[0x50];
};

class hknpMaterialLibrary
{
public:
    __forceinline const hknpMaterial& getEntry(hkUint16 id) const { return m_entries[id]; }

    hkUint8 m_libraryData[0x28];
    hknpMaterial* m_entries;
};

class hknpBodyManager
{
public:
    hkUint8 m_bodyManagerData0[0x10];
    hknpBody* m_bodies;
    hkUint8 m_bodyManagerData1[0x78 - 0x18];
    hkUint8* m_bodyCellIndices;
    hkUint8 m_bodyManagerData2[0xc8 - 0x80];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};

struct hknpReadAccess
{
    __forceinline hknpReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    __forceinline ~hknpReadAccess() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

class hknpDeactivationManager
{
public:
    void activateMarkedIslands(bool force);
};

class hknpWorld
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId id)
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[id.value()];
    }

    __forceinline const hknpMotion& getMotion(int id)
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return m_motions[id];
    }

    __forceinline const hknpMaterialLibrary* getMaterialLibrary()
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return m_materialLibrary;
    }

    __forceinline int getContactSolverType()
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return m_contactSolverType;
    }

    void activateBody(hknpBodyId id);

    hkUint8 m_worldData0[0x10];
    hknpBodyManager m_bodyManager;
    hkUint8 m_worldData1[0xe0 - 0xd8];
    hknpMotion* m_motions;
    hkUint8 m_worldData2[0x310 - 0xe8];
    int m_contactSolverType;
    hkUint8 m_worldData3[0x330 - 0x314];
    hknpSolverInfo m_solverInfo;
    hkUint8 m_worldData4[0x4a0 - 0x330 - sizeof(hknpSolverInfo)];
    hknpDeactivationManager* m_deactivationManager;
    hkUint8 m_worldData5[0x5c8 - 0x4a8];
    hknpMaterialLibrary* m_materialLibrary;
    hkUint8 m_worldData6[0x690 - 0x5d0];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class __declspec(align(16)) hknpSimulationThreadContext
{
public:
    hknpWorld* m_world;
    hkUint8 m_threadData0[0x30 - 0x8];
    hknpModifierManager* m_modifierManager;
    hkUint8 m_threadData1[0x280 - 0x38];
    hkThreadLocalBlockStreamAllocator* m_jacobianAllocator;
    hkUint8 m_threadData2[0x3a0 - 0x288];
    hknpCommandWriter* m_commandWriter;
    hkUint8 m_threadData3[0x3e0 - 0x3a8];
};

class hknpSimulationContext
{
public:
    static int getCurrentThreadNumber();
    __forceinline hknpSimulationThreadContext* getThreadContext(int index) { return &m_threadContexts[index]; }

    void* m_taskGraph;
    int m_numCpuThreads;
    int m_numSpuThreads;
    hknpSimulationThreadContext m_threadContexts[1];
};

class hknpMxJacobianSorter
{
public:
    __forceinline hknpMxJacobianSorter(hknpCsContactJacWriter* jacWriter) { m_jacWriter = jacWriter; m_numOpen = 0; }

    int getJacobianLocation(hkUint32 key, hknpMxContactJacobianBase<1>** mxJac0, hknpMxContactJacobianBase<1>** mxJac1);

    hkUint8 m_sorterData[0x800];
    hkUint64 m_numOpen;
    hkUint64 m_sorterData1;
    hknpCsContactJacWriter* m_jacWriter;
    hkUint64 m_sorterData2;
};

class hknpMxContactSolverSetup
{
public:
    struct BuildContactInput
    {
        float m_friction;
        float m_maxImpulse;
        float m_fractionOfClippedImpulseToApply;
    };

    static void buildContactJacobian(const hknpSimulationThreadContext* tl, const hknpManifold& manifold, const hknpSolverInfo& solverInfo,
        const BuildContactInput& input, const hknpBody* __restrict bodyA, const hknpMotion* motionA, const hknpMaterial* materialA,
        const hknpBody* __restrict bodyB, const hknpMotion* motionB, const hknpMaterial* materialB,
        hknpMxContactJacobianBase<1>* __restrict mxJac0, hknpMxContactJacobianBase<1>* __restrict mxJac1, int mxId);
};

class hknpStreamContactSolver
{
public:
    static hknpStreamContactJacobian* buildJacobianCacheless(const hknpManifold& manifold, const hknpSolverInfo& solverInfo,
        const hknpModifierManager* modifierManager, float friction, float maxImpulse, float fractionOfClippedImpulseToApply,
        hknpCollisionFlags flags, hkUint16 userData, const hknpBody* __restrict bodyA, const hknpMotion* motionA,
        const hknpMaterial* materialA, const hknpBody* __restrict bodyB, const hknpMotion* motionB, const hknpMaterial* materialB,
        hknpCsContactJacWriter* jacWriter);
};

__forceinline int getLinkIndex(int cellA, int cellB) { const int a = (cellA + 1) & 0xff; const int b = (cellB + 1) & 0xff; return DAT_145b06c90[b][a]; }

class hknpSolverData : public hkBaseObject
{
public:
    struct ThreadData
    {
        hkBlockStream<hkUint8> m_activePairStream;
        hkBlockStream<hkUint8> m_jacMovingStream;
        hkBlockStream<hkUint8> m_jacFixedStream;
        hkBlockStream<hkUint32> m_constraintSchemaStream;
        hkBlockStream<hkUint8> m_solverTempsStream;
    };

    struct SimpleMaterial
    {
        float m_friction;
        float m_maxImpulse;
        float m_fractionOfClippedImpulseToApply;
    };

    virtual void addImmediateContactConstraint(hknpBodyId bodyIdA, hknpBodyId bodyIdB, const hknpManifold& manifold,
        const hknpMaterial* childMaterialA, const hknpMaterial* childMaterialB, const SimpleMaterial& material,
        hknpMxContactJacobianBase<1>** mxJacOut, int* mxIdOut);

    hkUint64 m_solverDataFlags;
    hknpCsContactJacGrid m_jacMovingGrid;
    hknpCsContactJacGrid m_jacFixedGrid;
    hkUint8 m_jacConstraintsGrid[0x10];
    hkBlockStream<hkUint8> m_contactSolverTempsStream;
    hkArray<ThreadData> m_threadData;
    hknpSimulationContext* m_simulationContext;
};

// src: PC_PDB_2019 0x1418f43c0
void hknpSolverData::addImmediateContactConstraint(hknpBodyId bodyIdA, hknpBodyId bodyIdB, const hknpManifold& manifold,
    const hknpMaterial* childMaterialA, const hknpMaterial* childMaterialB, const SimpleMaterial& material,
    hknpMxContactJacobianBase<1>** mxJacOut, int* mxIdOut)
{
    const int threadIndex = hknpSimulationContext::getCurrentThreadNumber();
    hknpSimulationThreadContext* tl = m_simulationContext->getThreadContext(threadIndex);
    ThreadData& threadData = m_threadData.getSize() == 1 ? m_threadData[0] : m_threadData[threadIndex];
    hknpWorld* world = tl->m_world;

    const int cellA = world->m_bodyManager.m_bodyCellIndices[bodyIdA.value()];
    const int cellB = world->m_bodyManager.m_bodyCellIndices[bodyIdB.value()];
    if (cellA == 0xff && cellB == 0xff)
    {
        return;
    }
    const int linkIndex = getLinkIndex(cellA, cellB);

    hknpCsContactJacWriter jacWriter;
    jacWriter.setToEndOfStream(tl->m_jacobianAllocator, &threadData.m_jacMovingStream);
    hknpCsContactJacRange jacobianRange;
    jacobianRange.setStartPoint(&jacWriter);

    const hknpBody& bodyA = world->getBody(bodyIdA);
    const hknpBody& bodyB = world->getBody(bodyIdB);
    const hknpMotion& motionA = world->getMotion(bodyA.m_motionId);
    const hknpMotion& motionB = world->getMotion(bodyB.m_motionId);

    if (!bodyA.testFlags(9))
    {
        world->activateBody(bodyIdA);
        world->m_deactivationManager->activateMarkedIslands(true);
    }
    else if (!bodyB.testFlags(9))
    {
        world->activateBody(bodyIdB);
        world->m_deactivationManager->activateMarkedIslands(true);
    }

    const hknpMaterialLibrary* materialLibrary = world->getMaterialLibrary();
    const hknpMaterial* materialA = childMaterialA ? childMaterialA : &materialLibrary->getEntry(bodyA.m_materialId);
    const hknpMaterial* materialB = childMaterialB ? childMaterialB : &materialLibrary->getEntry(bodyB.m_materialId);

    if (world->getContactSolverType() == 1)
    {
        hknpMxJacobianSorter sorter(&jacWriter);
        hknpMxContactJacobianBase<1>* mxJac;
        const int mxId = sorter.getJacobianLocation(0, &mxJac, &mxJac);

        hknpMxContactSolverSetup::BuildContactInput input;
        input.m_friction = material.m_friction;
        input.m_maxImpulse = material.m_maxImpulse;
        input.m_fractionOfClippedImpulseToApply = material.m_fractionOfClippedImpulseToApply;

        hknpMxContactSolverSetup::buildContactJacobian(tl, manifold, world->m_solverInfo, input, &bodyA, &motionA, materialA,
            &bodyB, &motionB, materialB, mxJac, mxJac, mxId);

        if (mxJacOut)
        {
            *mxJacOut = mxJac;
            *mxIdOut = mxId;
        }
    }
    else
    {
        hknpStreamContactSolver::buildJacobianCacheless(manifold, world->m_solverInfo, tl->m_modifierManager, material.m_friction,
            material.m_maxImpulse, material.m_fractionOfClippedImpulseToApply, 0, 0, &bodyA, &motionA, materialA,
            &bodyB, &motionB, materialB, &jacWriter);
    }

    jacobianRange.setEndPoint(&jacWriter);

    if (m_threadData.getSize() == 1)
    {
        m_jacMovingGrid.addRange(jacWriter, linkIndex, jacobianRange);
    }
    else
    {
        hknpAddContactRangeCommand* __restrict command = new (tl->m_commandWriter->m_writer.reserve(sizeof(hknpAddContactRangeCommand))) hknpAddContactRangeCommand(bodyIdA);
        command->m_range = jacobianRange;
        command->m_jacGrid = &m_jacMovingGrid;
        command->m_gridIndex = linkIndex;
        tl->m_commandWriter->m_writer.advance(sizeof(hknpAddContactRangeCommand));
    }

    jacWriter.finalize();
}
}   // namespace f4m_1418f43c0

// @f4 0x1418f4990
namespace f4m_1418f4990 {
extern const hkUint8 DAT_145b06c90[][17];   // grid cell pair to link index

class hkThreadLocalBlockStreamAllocator
{
public:
    void clear();
};

class hkBlockStreamBase
{
public:
    struct Block
    {
        hkUint16 m_numElements;
    };

    class Stream;
    class Writer;

    class Range
    {
    public:
        __forceinline Range() : m_numElements(0) {}
        __forceinline bool isEmpty() const { return m_numElements == 0; }
        __forceinline void setStartPoint(const Writer* __restrict writer);
        void setEndPoint(const Writer* __restrict writer);
        __forceinline void setEntireStream(const Stream* stream);

        Block* m_startBlock;
        hkUint16 m_startByteLocation;
        hkUint16 m_startBlockNumElements;
        int m_numElements;
    };

    class __declspec(align(16)) LinkedRange : public Range
    {
    public:
        LinkedRange* m_next;
    };

    class Stream
    {
    public:
        void initBlockStream(hkThreadLocalBlockStreamAllocator* tlAllocator, bool zeroNewBlocks = false);
        void reset(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator);
        void clear(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator);
        void append(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator, Stream* inStream);
        __forceinline int getTotalNumElems() const { return m_numTotalElements; }
        __forceinline bool isEmpty() const { return m_numTotalElements == 0; }

        hkThreadLocalBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        void* m_consumedBlocks;
        void* m_lastBlock;
        hkInplaceArrayAligned16<Block*, 24> m_blocks;
    };

    class Writer
    {
    public:
        __forceinline Writer() : m_blockStream(0) {}

        void setToEndOfStream(hkThreadLocalBlockStreamAllocator* tlAllocator, Stream* blockStream);
        void finalize();

        __forceinline void* reserve(int numBytes)
        {
            if (m_currentByteLocation + numBytes <= BLOCK_DATA_SIZE)
            {
                return reinterpret_cast<hkUint8*>(m_currentBlock) + BLOCK_HEADER_SIZE + m_currentByteLocation;
            }
            return allocateAndAccessNewBlock();
        }

        __forceinline void advance(int numBytes)
        {
            m_currentByteLocation += numBytes;
            m_currentBlockNumElems++;
        }

    protected:
        void* allocateAndAccessNewBlock();

    public:
        enum { BLOCK_HEADER_SIZE = 0x20, BLOCK_DATA_SIZE = 0xfe0 };

        Stream* m_blockStream;
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
        hkThreadLocalBlockStreamAllocator* m_tlAllocator;
        hkBool m_finalized;
    };

    class Reader
    {
    public:
        void setToStartOfStream(const Stream* stream);

        hkUint8 m_readerData[0x30];
    };
};

__forceinline void hkBlockStreamBase::Range::setStartPoint(const Writer* __restrict writer)
{
    Block* block = writer->m_currentBlock;
    const hkUint16 byteLocation = hkUint16(writer->m_currentByteLocation);
    const hkUint16 blockNumElems = hkUint16(writer->m_currentBlockNumElems);
    const int numElements = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);
    m_startBlock = block;
    m_startByteLocation = byteLocation;
    m_startBlockNumElements = blockNumElems;
    m_numElements = numElements;
}

__forceinline void hkBlockStreamBase::Range::setEntireStream(const Stream* stream)
{
    const bool isEmpty = stream->isEmpty();
    m_startBlock = !isEmpty ? stream->m_blocks[0] : 0;
    m_startByteLocation = 0;
    m_startBlockNumElements = !isEmpty ? m_startBlock->m_numElements : 0;
    m_numElements = stream->getTotalNumElems();
}

template <typename T>
class hkBlockStream : public hkBlockStreamBase::Stream
{
public:
    class Writer : public hkBlockStreamBase::Writer
    {
    };

    class Reader : public hkBlockStreamBase::Reader
    {
    };
};

struct hknpBodyId
{
    __forceinline hknpBodyId() {}
    __forceinline int value() const { return m_value; }

    hkUint32 m_value;
};

struct hknpManifold;
class hknpMaterial;
class hknpModifierManager;
class hknpSimulationThreadContext;
struct hknpStreamContactJacobian;
template <int N> struct hknpMxContactJacobianBase;
class hknpCsContactJac;
class hknpWorld;
class hknpCsUint8Reader;
struct hknpManifoldCollisionCache;

namespace hknpContactSolverType
{
    enum Enum
    {
        CONTACT_SOLVER_STREAM,
        CONTACT_SOLVER_MX
    };
}

struct hknpContactJacobian;

struct hknpCollisionFlags
{
    __forceinline hknpCollisionFlags(hkUint32 bits) : m_bits(bits) {}

    hkUint32 m_bits;
};

class hknpCsContactJacWriter : public hkBlockStream<hknpCsContactJac>::Writer
{
public:
    struct SolveStateInfo
    {
        __forceinline void clear() { m_words[0] = 0; m_words[1] = 0; }

        int m_words[2];
    };

    __forceinline hknpCsContactJacWriter() { m_solveStateInfo.clear(); }

    SolveStateInfo m_solveStateInfo;
};

class __declspec(align(16)) hknpCsContactJacRange : public hkBlockStreamBase::LinkedRange
{
public:
    __forceinline hknpCsContactJacRange()
    {
        m_next = 0;
        m_isFirst = 0;
        m_solveStateIndex = 0;
        m_solveStateInfo.clear();
    }

    __forceinline void setStartPoint(hknpCsContactJacWriter* writer)
    {
        hkBlockStreamBase::Range::setStartPoint(writer);
        writer->m_solveStateInfo.clear();
    }

    __forceinline void setEndPoint(hknpCsContactJacWriter* writer)
    {
        hkBlockStreamBase::Range::setEndPoint(writer);
        m_solveStateInfo = writer->m_solveStateInfo;
    }

    __declspec(align(16)) hkUint8 m_isFirst;
    hkUint8 m_rangeData[0x3c - 0x21];
    int m_solveStateIndex;
    hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};

class hknpCsContactJacGrid
{
public:
    __forceinline void addRange(hknpCsContactJacWriter& writer, int index, const hknpCsContactJacRange& range)
    {
        if (!range.isEmpty())
        {
            hknpCsContactJacRange& head = m_entries[index];
            if (head.isEmpty())
            {
                head = range;
            }
            else
            {
                hknpCsContactJacRange* entry = static_cast<hknpCsContactJacRange*>(writer.reserve(sizeof(hknpCsContactJacRange)));
                *entry = range;
                if (head.isEmpty())
                {
                    head = *entry;
                }
                else
                {
                    entry->m_next = head.m_next;
                    head.m_next = entry;
                }
                writer.advance(sizeof(hknpCsContactJacRange));
            }
        }
    }

    hkArray<hknpCsContactJacRange> m_entries;
};

struct hknpStoredBodyId
{
    __forceinline hknpStoredBodyId(const hknpBodyId& id) : m_value(id.m_value) {}
    hkUint32 m_value;
};

class hkCommand
{
public:
    __forceinline hkCommand(hkUint8 filter, hkUint8 type, hkUint16 subType, int sizeInBytes) : m_filter(filter), m_type(type), m_subType(subType)
    {
        setSizeInBytes(sizeInBytes);
    }
    __forceinline void setSizeInBytes(int sizeInBytes) { m_sizeInBytes = hkUint16(sizeInBytes); }
    hkUint16 m_sizeInBytes;
    hkUint8 m_filter;
    hkUint8 m_type;
    hkUint16 m_subType;
};

class hknpBodyCommand : public hkCommand
{
public:
    __forceinline hknpBodyCommand(hknpBodyId bodyId, int sizeInBytes) : hkCommand(1, 2, 4, sizeInBytes), m_bodyId(bodyId) {}

    hknpStoredBodyId m_bodyId;
};

class hknpAddContactRangeCommand : public hknpBodyCommand
{
public:
    __forceinline hknpAddContactRangeCommand(hknpBodyId bodyId) : hknpBodyCommand(bodyId, sizeof(hknpAddContactRangeCommand)) {}

    hknpCsContactJacRange m_range;
    hknpCsContactJacGrid* m_jacGrid;
    int m_gridIndex;
};

class hknpCommandWriter : public hkReferencedObject
{
public:
    hkBlockStreamBase::Writer m_writer;
};

class hknpBody
{
public:
    hkUint8 m_bodyData0[0x60];
    __forceinline hknpBodyId getId() const { return m_id; }

    hknpBodyId m_id;
    hkUint8 m_bodyData1[0x90 - 0x64];
};

class hknpBodyManager
{
public:
    hkUint8 m_bodyManagerData0[0x10];
    hknpBody* m_bodies;
    hkUint8 m_bodyManagerData1[0x78 - 0x18];
    hkUint8* m_bodyCellIndices;
    hkUint8 m_bodyManagerData2[0xc8 - 0x80];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};

struct hknpReadAccess
{
    __forceinline hknpReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    __forceinline ~hknpReadAccess() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

class hknpWorld
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId id)
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[id.value()];
    }

    __forceinline hknpContactSolverType::Enum getContactSolverType()
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return m_contactSolverType;
    }

    hkUint8 m_worldData0[0x10];
    hknpBodyManager m_bodyManager;
    hkUint8 m_worldData1[0x310 - 0xd8];
    hknpContactSolverType::Enum m_contactSolverType;
    hkUint8 m_worldData2[0x690 - 0x314];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

hkUint8 FUN_1418945f0(hknpContactSolverType::Enum type, const hknpWorld* world, const hknpContactJacobian* jac);
hknpBodyId FUN_141894570(hknpContactSolverType::Enum type, const hknpContactJacobian* jac);
hknpBodyId FUN_141894580(hknpContactSolverType::Enum type, const hknpContactJacobian* jac);

class hknpContactJacobianUtil
{
public:
    static hkUint8 getCellIndexB(hknpContactSolverType::Enum type, const hknpWorld* world, const hknpContactJacobian* jac);
};

class __declspec(align(16)) hknpSimulationThreadContext
{
public:
    hknpWorld* m_world;
    hkUint8 m_threadData0[0x30 - 0x8];
    hknpModifierManager* m_modifierManager;
    hkUint8 m_threadData1[0x280 - 0x38];
    hkThreadLocalBlockStreamAllocator* m_jacobianAllocator;
    hkUint8 m_threadData2[0x3a0 - 0x288];
    hknpCommandWriter* m_commandWriter;
    hkUint8 m_threadData3[0x3e0 - 0x3a8];
};

class hknpSimulationContext
{
public:
    static int getCurrentThreadNumber();
    __forceinline hknpSimulationThreadContext* getThreadContext(int index) { return &m_threadContexts[index]; }

    void* m_taskGraph;
    int m_numCpuThreads;
    int m_numSpuThreads;
    hknpSimulationThreadContext m_threadContexts[1];
};

class hknpMxJacobianSorter
{
public:
    enum { NUM_KEY_GROUPS = 1 };

    __forceinline hknpMxJacobianSorter(hknpCsContactJacWriter* jacWriter)
    {
        m_jacWriter = jacWriter;
        for (int i = 0; i < NUM_KEY_GROUPS; i++)
        {
            m_numOpen[i] = 0;
            m_numUsed[i] = 0;
        }
    }

    int getJacobianLocation(hkUint32 key, hknpMxContactJacobianBase<1>** mxJac0, hknpMxContactJacobianBase<1>** mxJac1);

    hkUint8 m_sorterData[0x800];
    int m_numOpen[NUM_KEY_GROUPS];
    int m_numUsed[NUM_KEY_GROUPS];
    hkUint64 m_sorterData1;
    hknpCsContactJacWriter* m_jacWriter;
    hkUint64 m_sorterData2;
};

struct hknpContactHeaderData
{
    __forceinline void operator=(const hknpContactHeaderData& other)
    {
        m_bodyIdA = other.m_bodyIdA;
        m_bodyIdB = other.m_bodyIdB;
        m_materialIdA = other.m_materialIdA;
        m_materialIdB = other.m_materialIdB;
        m_shapeKeyA = other.m_shapeKeyA;
        m_shapeKeyB = other.m_shapeKeyB;
        for (int i = 0; i < 8; i++)
        {
            m_pointData[i] = other.m_pointData[i];
        }
        m_flags = other.m_flags;
        m_solverFlags = other.m_solverFlags;
        m_userData = other.m_userData;
    }

    hkUint32 m_bodyIdA;
    hkUint32 m_bodyIdB;
    hkUint32 m_materialIdA;
    hkUint32 m_materialIdB;
    hkUint32 m_shapeKeyA;
    hkUint32 m_shapeKeyB;
    hkUint8 m_pointData[8];
    hkUint32 m_flags;
    hkUint32 m_solverFlags;
    hkUint64 m_userData;
};

struct hknpContactFrictionJacobian
{
    __forceinline void operator=(const hknpContactFrictionJacobian& other)
    {
        hkString::memCpy16(this, &other, sizeof(hknpContactFrictionJacobian) / 16);
    }

    hkVector4f m_data[7];
};

template <int N>
struct hknpContactPointData
{
    hkVector4f m_angular[N];
    float m_rhs[N];
    float m_effMass[N];
};

template <int N>
struct hknpMxContactJacobianBase
{
    hknpContactHeaderData m_manifoldData[N];
    hkUint8 m_disableNegImpulseClip;
    hkUint8 m_useIncreasedIterations;
    hkUint8 m_maxNumContactPoints;
    hkUint8 m_executeLastIterationOnly;
    float m_maxImpulsePerStep[N];
    __declspec(align(16)) float m_massChangerData[N];
    hkVector4f m_linear0[N];
    hknpContactPointData<N> m_contactPointData[4];
    hknpContactFrictionJacobian m_friction[N];
};

struct hknpContactJacobian : public hknpMxContactJacobianBase<1>
{
};

class hknpStreamContactSolver
{
public:
    static hknpStreamContactJacobian* cloneJacobianIntoStream(const void* jac, hknpManifoldCollisionCache* cache,
        hknpCsUint8Reader* reader, hknpCsContactJacWriter* writer, hkBlockStreamBase::Block** blockOut);
};

__forceinline int getLinkIndex(int cellA, int cellB) { const int a = (cellA + 1) & 0xff; const int b = (cellB + 1) & 0xff; return DAT_145b06c90[b][a]; }

__forceinline void copyContactJacobian(const hknpContactJacobian* __restrict jac, hknpMxContactJacobianBase<1>* __restrict mxJac, int mxId)
{
    mxJac->m_manifoldData[mxId] = jac->m_manifoldData[0];
    mxJac->m_disableNegImpulseClip &= ~(1 << mxId);
    mxJac->m_useIncreasedIterations &= ~(1 << mxId);
    mxJac->m_disableNegImpulseClip |= (jac->m_disableNegImpulseClip & 1) << mxId;
    mxJac->m_useIncreasedIterations |= (jac->m_useIncreasedIterations & 1) << mxId;
    mxJac->m_maxImpulsePerStep[mxId] = jac->m_maxImpulsePerStep[0];
    mxJac->m_massChangerData[mxId] = jac->m_massChangerData[0];
    mxJac->m_linear0[mxId] = jac->m_linear0[0];
    mxJac->m_friction[mxId] = jac->m_friction[0];
    mxJac->m_maxNumContactPoints = hkMath::max2(mxJac->m_maxNumContactPoints, jac->m_manifoldData[0].m_pointData[4]);
    for (int i = 0; i < 4; i++)
    {
        const hknpContactPointData<1>& source = jac->m_contactPointData[i];
        hknpContactPointData<1>& dest = mxJac->m_contactPointData[i];
        dest.m_rhs[mxId] = source.m_rhs[0];
        dest.m_effMass[mxId] = source.m_effMass[0];
        hkString::memCpy(&dest.m_angular[mxId], &source.m_angular[0], sizeof(hkVector4f));
    }
}

class hknpSolverData : public hkBaseObject
{
public:
    struct ThreadData
    {
        hkBlockStream<hkUint8> m_activePairStream;
        hkBlockStream<hkUint8> m_jacMovingStream;
        hkBlockStream<hkUint8> m_jacFixedStream;
        hkBlockStream<hkUint32> m_constraintSchemaStream;
        hkBlockStream<hkUint8> m_solverTempsStream;
    };

    virtual void addImmediateContactConstraintUsingJacobian(const hknpContactJacobian* jac);

    hkUint64 m_solverDataFlags;
    hknpCsContactJacGrid m_jacMovingGrid;
    hknpCsContactJacGrid m_jacFixedGrid;
    hkUint8 m_jacConstraintsGrid[0x10];
    hkBlockStream<hkUint8> m_contactSolverTempsStream;
    hkArray<ThreadData> m_threadData;
    hknpSimulationContext* m_simulationContext;
};

// src: PC_PDB_2019 0x1418f4990
void hknpSolverData::addImmediateContactConstraintUsingJacobian(const hknpContactJacobian* jac)
{
    const int threadIndex = hknpSimulationContext::getCurrentThreadNumber();
    hknpSimulationThreadContext* tl = m_simulationContext->getThreadContext(threadIndex);
    ThreadData& threadData = m_threadData.getSize() == 1 ? m_threadData[0] : m_threadData[threadIndex];
    hknpWorld* world = tl->m_world;

    const int linkIndex = getLinkIndex(FUN_1418945f0(world->getContactSolverType(), world, jac),
        hknpContactJacobianUtil::getCellIndexB(world->getContactSolverType(), world, jac));

    hknpCsContactJacWriter jacWriter;
    jacWriter.setToEndOfStream(tl->m_jacobianAllocator, &threadData.m_jacMovingStream);
    hknpCsContactJacRange jacobianRange;
    jacobianRange.setStartPoint(&jacWriter);

    const hknpBody& bodyA = world->getBody(FUN_141894570(world->getContactSolverType(), jac));
    const hknpBody& bodyB = world->getBody(FUN_141894580(world->getContactSolverType(), jac));

    if (world->getContactSolverType() == hknpContactSolverType::CONTACT_SOLVER_MX)
    {
        hknpMxJacobianSorter sorter(&jacWriter);
        hknpMxContactJacobianBase<1>* mxJac;
        const int mxId = sorter.getJacobianLocation(0, &mxJac, &mxJac);

        copyContactJacobian(jac, mxJac, mxId);
    }
    else
    {
        hknpStreamContactSolver::cloneJacobianIntoStream(jac, 0, 0, &jacWriter, 0);
    }

    jacobianRange.setEndPoint(&jacWriter);

    if (m_threadData.getSize() == 1)
    {
        m_jacMovingGrid.addRange(jacWriter, linkIndex, jacobianRange);
    }
    else
    {
        hknpAddContactRangeCommand* __restrict command = new (tl->m_commandWriter->m_writer.reserve(sizeof(hknpAddContactRangeCommand))) hknpAddContactRangeCommand(bodyA.getId());
        command->m_range = jacobianRange;
        command->m_jacGrid = &m_jacMovingGrid;
        command->m_gridIndex = linkIndex;
        tl->m_commandWriter->m_writer.advance(sizeof(hknpAddContactRangeCommand));
    }

    jacWriter.finalize();
}
}   // namespace f4m_1418f4990
