// src/f4staging/f4blk_1418f0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418f3df0
namespace f4m_1418f3df0 {
extern "C" hkContainerHeapAllocator::Allocator DAT_14382a4d0;
class hkBlockStreamAllocator;
class hkThreadLocalBlockStreamAllocator;

// src: PC_PDB_2019 hkBlockStreamBase::Range, LinkedRange, Stream
class hkBlockStreamBase
{
  public:
    struct Block;
    class __declspec(align(16)) Range
    {
      public:
        Block *m_startBlock;
        hkUint16 m_startByteLocation;
        hkUint16 m_startBlockNumElements;
        int m_numElements;
        __forceinline Range() : m_numElements(0)
        {
        }
        __forceinline void clear()
        {
            m_startBlock = 0;
            m_numElements = 0;
        }
    };
    class LinkedRange : public Range
    {
      public:
        LinkedRange *m_next;
        __forceinline LinkedRange() : m_next(0)
        {
        }
        __forceinline void clear()
        {
            Range::clear();
            m_next = 0;
        }
    };
    class Stream
    {
      public:
        hkBlockStreamAllocator *m_allocator;
        int m_numTotalElements;
        Stream *m_blockStreamPpu;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<Block *, 24> m_blocks;
        void initBlockStream(hkThreadLocalBlockStreamAllocator *, bool);
    };
};
template <class T> class hkBlockStream : public hkBlockStreamBase::Stream
{
};
struct hknpCdPair;
class hknpCdPairStream : public hkBlockStream<hknpCdPair>
{
};

// src: PC_PDB_2019 hknpCsJacRange, hknpCsJacAndTempsRange, hknpCsAtomJacRange
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
  public:
    hkUint8 m_solverId;
    __forceinline hknpCsJacRange(hkUint8 solverId = 0) : m_solverId(solverId)
    {
    }
};
class hknpCsJacAndTempsRange : public hknpCsJacRange
{
  public:
    hkBlockStreamBase::Range m_tempsRange;
    __forceinline hknpCsJacAndTempsRange(hkUint8 solverId = 0) : hknpCsJacRange(solverId)
    {
    }
};
class hknpCsAtomJacRange : public hknpCsJacAndTempsRange
{
  public:
    __forceinline hknpCsAtomJacRange() : hknpCsJacAndTempsRange(1)
    {
    }
};
// src: PC_PDB_2019 hknpCsContactJacWriter::SolveStateInfo
class hknpCsContactJacWriter
{
  public:
    struct SolveStateInfo
    {
        int totalBytes;
        int maxNumPoints;
        __forceinline SolveStateInfo() : totalBytes(0), maxNumPoints(0)
        {
        }
    };
};
// src: PC_PDB_2019 hknpCsContactJacRange
class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
  public:
    hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};

// src: PC_PDB_2019 hknpGrid<hknpCsContactJacRange>, hknpCsContactJacGrid
// The grids contain aligned solver ranges.
template <class T> class __declspec(align(16)) hknpGrid
{
  public:
    hkArray<T> m_entries;
    __forceinline void setSize(int count)
    {
        m_entries._setSize(DAT_14382a4d0, count);
        for (int i = 0; i < m_entries.getSize(); ++i)
            m_entries[i].clear();
    }
};
class hknpCsContactJacGrid : public hknpGrid<hknpCsContactJacRange>
{
};
class hknpCsAtomJacGrid : public hknpGrid<hknpCsAtomJacRange>
{
};

class hknpCsUint8Writer;
class hknpSimulationThreadContext;
class hknpSolverStepInfo;
struct hknpSolverStep;
class hknpSolverVelocity;
struct hknpIdxRange;
// src: PC_PDB_2019 hknpConstraintSolver; the Jacobian-format query is inferred.
class hknpConstraintSolver : public hkReferencedObject
{
  public:
    virtual hknpCsJacRange *allocateTemps(hknpCsJacRange *, hknpCsUint8Writer **);
    virtual const hknpCsJacRange *solveJacobians(const hknpSimulationThreadContext &, const hknpSolverStepInfo &,
                                                 const hknpSolverStep &, const hknpCsJacRange *, hknpSolverVelocity *,
                                                 hknpSolverVelocity *, const hknpIdxRange &, const hknpIdxRange &);
    virtual int getJacobianType() const = 0;
};
class hknpModifier;
class hknpWeldingModifier;
// src: PC_PDB_2019 hknpModifierManager and its nested entry types
// Only the prefix through the constraint solver table is needed here.
class hknpModifierManager
{
  public:
    struct ModifierEntry
    {
        hkUint32 m_enablingFlags;
        hknpModifier *m_modifier;
    };
    struct ModifierEntries
    {
        int m_allEnablingFlags;
        int m_numModifiers;
        ModifierEntry m_entries[8];
    };
    ModifierEntries m_modifiersPerFunction[10];
    hknpWeldingModifier *m_neighborWeldingModifier;
    hknpWeldingModifier *m_motionWeldingModifier;
    hknpWeldingModifier *m_triangleWeldingModifier;
    hknpConstraintSolver *m_constraintSolvers[8];
};
class hknpWorld;
class hknpBodyQuality;
class hknpMaterial;
class hknpMotionProperties;
// src: PC_PDB_2019 hknpSimulationThreadContext (prefix)
class hknpSimulationThreadContext
{
  public:
    hknpWorld *m_world;
    const hknpBodyQuality *m_qualities;
    unsigned int m_numQualities;
    const hknpMaterial *m_materials;
    unsigned int m_numMaterials;
    const hknpMotionProperties *m_motionProperties;
    hknpModifierManager *m_modifierManager;
};
class hknpSimulationContext;
// src: PC_PDB_2019 hknpSolverData, hknpSolverData::ThreadData
class hknpSolverData : public hkBaseObject
{
  public:
    struct ThreadData
    {
        hknpCdPairStream m_activePairStream;
        hkBlockStream<unsigned char> m_jacMovingStream;
        hkBlockStream<unsigned char> m_jacFixedStream;
        hkBlockStream<unsigned char> m_jacConstraintsStream;
        hkBlockStream<unsigned char> m_solverTempsStream;
        ~ThreadData();
    };
    hknpCsContactJacGrid m_jacMovingGrid;
    hknpCsContactJacGrid m_jacFixedGrid;
    hknpCsAtomJacGrid m_jacConstraintsGrid;
    hkBlockStream<unsigned char> m_contactSolverTempsStream;
    hkArray<ThreadData> m_threadData;
    hknpSimulationContext *m_simulationContext;
    virtual ~hknpSolverData();
    hknpSolverData(const hknpSimulationThreadContext &, hkThreadLocalBlockStreamAllocator *,
                   hkThreadLocalBlockStreamAllocator *, int, int, int);
};
static_assert(sizeof(hkBlockStreamBase::Stream) == 256, "stream size");
static_assert(sizeof(hknpCsContactJacRange) == 80, "contact range size");
static_assert(sizeof(hknpCsAtomJacRange) == 64, "atom range size");
static_assert(sizeof(hknpSolverData::ThreadData) == 1280, "thread data size");
static_assert(sizeof(hknpSolverData) == 352, "solver data size");
static_assert(offsetof(hknpSolverData, m_threadData) == 320, "thread data offset");
static_assert(offsetof(hknpModifierManager, m_constraintSolvers) == 1384, "solver table offset");

// src: PC_PDB_2019 0x1418f3df0
hknpSolverData::hknpSolverData(const hknpSimulationThreadContext &tl,
                               hkThreadLocalBlockStreamAllocator *jacobianAllocator,
                               hkThreadLocalBlockStreamAllocator *tempAllocator, int numThreads, int numCells,
                               int numLinks)
{
    bool zeroJacobians = tl.m_modifierManager->m_constraintSolvers[0]->getJacobianType() == 1;
    m_threadData._setSize(DAT_14382a4d0, numThreads);
    for (int i = 0; i < numThreads; ++i)
    {
        ThreadData &data = m_threadData[i];
        data.m_jacMovingStream.initBlockStream(jacobianAllocator, zeroJacobians);
        data.m_jacFixedStream.initBlockStream(jacobianAllocator, zeroJacobians);
        data.m_activePairStream.initBlockStream(tempAllocator, false);
        data.m_jacConstraintsStream.initBlockStream(tempAllocator, zeroJacobians);
        data.m_solverTempsStream.initBlockStream(tempAllocator, false);
    }
    m_jacMovingGrid.setSize(numLinks);
    m_jacFixedGrid.setSize(numCells);
    m_jacConstraintsGrid.setSize(numLinks);
    m_contactSolverTempsStream.initBlockStream(tempAllocator, false);
}
}   // namespace f4m_1418f3df0
