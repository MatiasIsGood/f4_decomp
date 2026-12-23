// src/f4staging/f4blk_141770000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x14177a400
namespace f4m_14177a400 {
extern unsigned long DAT_145b02f18;   // hkMonitorStream thread-local slot
extern const char DAT_142dba830[];    // end-of-list timer command

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;

        __forceinline void setTime() { m_time0 = hkUint32(__rdtsc()); }
    };

    struct TimerBeginListCommand : public TimerCommand
    {
        const char* m_nameOfFirstSplit;
    };

    static __forceinline hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18)); }
    __forceinline bool memoryAvailable() const { return m_end < m_capacityMinus16; }
    __forceinline char* getEnd() { return m_end; }
    __forceinline void setEnd(char* e) { m_end = e; }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
    {
        m_initialCapacity = capacity;
        this->m_data = capacity ? hkAllocateStack<T>(capacity, "hkLocalArray") : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            this->m_size = 0;
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

class hkThreadLocalBlockStreamAllocator;

class hkBlockStreamBase
{
public:
    struct Block;

    class Range
    {
    public:
        __forceinline void setEmpty() { m_startBlock = 0; m_numElements = 0; }
        __forceinline bool isEmpty() const { return m_numElements == 0; }

        Block* m_startBlock;
        hkUint16 m_startBlockNumElements;
        hkUint16 m_startByteOffset;
        int m_numElements;
    };

    class Stream
    {
    public:
        void initBlockStream(hkThreadLocalBlockStreamAllocator* tlAllocator, bool zeroNewBlocks = false);
        void reset(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator);
        void clear(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator);
        void append(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator, Stream* inStream);
        __forceinline int getTotalNumElems() const { return m_numTotalElements; }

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
        __forceinline Writer() : m_blockStream(0), m_finalizedBlock(0) {}

        void setToEndOfStream(hkThreadLocalBlockStreamAllocator* tlAllocator, Stream* blockStream);
        void finalize();

        Stream* m_blockStream;
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
        hkThreadLocalBlockStreamAllocator* m_tlAllocator;
        hkBool m_finalized;
        Block* m_finalizedBlock;
    };
};

template <typename T>
class hkBlockStream : public hkBlockStreamBase::Stream
{
public:
    class Writer : public hkBlockStreamBase::Writer
    {
    };
};

template <typename T>
class hknpGrid
{
public:
    hkArray<T> m_entries;
};

template <typename T>
struct hknpGridEntries
{
    const T* m_entries;
};

class hknpCollisionCache;
class hknpCsContactJac;

class hknpCollisionCacheStream : public hkBlockStream<hknpCollisionCache>
{
};

class hknpCsContactJacWriter : public hkBlockStream<hknpCsContactJac>::Writer
{
};

class hknpCollisionCacheManager
{
public:
    hknpCollisionCacheStream m_cacheStream;
    hknpCollisionCacheStream m_childCacheStream;
    hknpCollisionCacheStream m_mergeCacheStream;
    hknpCollisionCacheStream m_mergeChildCacheStream;
    hknpCollisionCacheStream m_newCacheStream;
    hknpCollisionCacheStream m_newChildCacheStream;
    hknpCollisionCacheStream m_inactiveCacheStream;
    hknpCollisionCacheStream m_inactiveChildCacheStream;
    hknpCollisionCacheStream m_newUserCacheStream;
    hknpCollisionCacheStream m_newUserChildCacheStream;
    hknpCollisionCacheStream m_crossGridCacheStream;
    hknpCollisionCacheStream m_crossGridChildCacheStream;
    hkArray<hkUint64> m_forcedNewBodyPairs;
    hknpGrid<hkBlockStreamBase::Range> m_cacheGrid;
    hknpGrid<hkBlockStreamBase::Range> m_mergeCacheGrid;
    hknpGrid<hkBlockStreamBase::Range> m_inactiveCacheGrid;
};

class hknpDeactivatedIsland;

class hknpDeactivationManager
{
public:
    hkUint8 m_deactivationData[0x68];
    hkArray<hknpDeactivatedIsland*> m_newlyDeactivatedIslands;
};

class hknpWorld
{
public:
    hkUint8 m_worldData[0x4a0];
    hknpDeactivationManager* m_deactivationManager;
};

class hknpCsContactJacGrid
{
public:
    hkArray<hkBlockStreamBase::Range> m_entries;
};

class hknpSimulationThreadContext;
class hknpSimulationContext;

class hknpModifierSharedData
{
public:
    hkUint8 m_sharedData[0x70];
};

class hknpNarrowPhaseTask;

class hknpCrossGridJacobianBuilder
{
public:
    virtual ~hknpCrossGridJacobianBuilder();
    virtual void virtualFunction01();
    virtual void virtualFunction02();
    virtual void virtualFunction03();
    virtual void virtualFunction04();
    virtual void virtualFunction05();
    virtual void virtualFunction06();
    virtual void virtualFunction07();
    virtual void virtualFunction08();
    virtual void virtualFunction09();
    virtual void virtualFunction10();
    virtual void virtualFunction11();
    virtual void virtualFunction12();
    virtual void virtualFunction13();
    virtual void virtualFunction14();
    virtual void virtualFunction15();
    virtual void virtualFunction16();
    virtual void virtualFunction17();
    virtual void buildCrossGridJacobians(const hknpSimulationThreadContext& tl, hkArray<const hkBlockStreamBase::Range*>& ranges,
        hknpCsContactJacWriter* jacFixedWriter, hknpCsContactJacGrid* jacFixedGrid,
        hknpCsContactJacWriter* jacMovingWriter, hknpCsContactJacGrid* jacMovingGrid) = 0;
};

class hknpModifierManager
{
public:
    hkUint8 m_modifierData[0x568];
    hknpCrossGridJacobianBuilder* m_crossGridJacobianBuilder;
};

class hknpSimulationThreadContext
{
public:
    hknpWorld* m_world;
    hkUint8 m_threadData0[0x30 - 0x8];
    hknpModifierManager* m_modifierManager;
    hkUint8 m_threadData1[0x270 - 0x38];
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;
    hkThreadLocalBlockStreamAllocator* m_heapAllocator;
    hkThreadLocalBlockStreamAllocator* m_jacobianAllocator;
};

class hknpSimulationContext
{
public:
    hknpSimulationThreadContext* getThreadContext();

    void* m_taskGraph;
    int m_numCpuThreads;
    int m_numSpuThreads;
};

class hknpSolverData : public hkBaseObject
{
public:
    struct ThreadData
    {
        hkBlockStream<hkUint8> m_solverTempsStream;
        hkBlockStream<hknpCsContactJac> m_jacMovingStream;
        hkBlockStream<hknpCsContactJac> m_jacFixedStream;
    };

    hkUint64 m_solverDataFlags;
    hknpCsContactJacGrid m_jacMovingGrid;
    hknpCsContactJacGrid m_jacFixedGrid;
    hknpCsContactJacGrid m_jacConstraintsGrid;
    hkBlockStream<hkUint8> m_contactSolverTempsStream;
    hkArray<ThreadData> m_threadData;
    hknpSimulationContext* m_simulationContext;
};

class hkTask : public hkReferencedObject
{
public:
    virtual void process() = 0;
};

class hknpNarrowPhaseTask : public hkTask
{
public:
    enum InputType
    {
        INPUT_NEW_PAIRS,
        INPUT_EXISTING_PAIRS,
    };

    struct ExistingPairsSubTask
    {
        hkBlockStreamBase::Range m_range;
        int m_cost;
        hkUint8 m_linkIndex;
        hkUint8 m_cellIndex;
        hkUint8 m_padding[10];
    };

    struct NewPairSubTask
    {
        hkUint8 m_data[0x10];
    };

    struct ThreadOutput
    {
        void clear(const hknpSimulationThreadContext& tl, InputType inputType);

        hknpCollisionCacheStream m_cacheStream;
        hknpCollisionCacheStream m_childCacheStream;
        hknpCollisionCacheStream m_inactiveCacheStream;
        hknpCollisionCacheStream m_inactiveChildCacheStream;
        hknpCollisionCacheStream m_crossGridCacheStream;
        hknpCollisionCacheStream m_crossGridChildCacheStream;
        hknpCollisionCacheStream m_newUserCacheStream;
        hkBool m_isInitialized;
    };

    hknpModifierSharedData m_sharedData;
    hkUint8 m_sharedDataTail[0xc0 - 0x10 - sizeof(hknpModifierSharedData)];
    InputType m_inputType;
    hkArray<ExistingPairsSubTask> m_existingPairsSubTasks;
    hkArray<NewPairSubTask> m_newPairSubTasks;
    hkUint32 m_currentSubTaskIndex;
    hkUint32* m_currentSubTaskIndexPpu;
    hkArray<ThreadOutput> m_threadOutputs;
};

class hknpCollisionCacheSorter
{
public:
    static void deactivateCache(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
        hknpGrid<hkBlockStreamBase::Range>** inactiveCdCacheGrids, int numGrids,
        hknpDeactivatedIsland** islands, int numIslands,
        hknpCollisionCacheStream& mergedInactiveChildCdCacheStream,
        hknpCollisionCacheStream& inactiveCdCacheStream, hknpCollisionCacheStream& inactiveChildCdCacheStream);
};

class hknpSimulation
{
public:
    virtual ~hknpSimulation();
};

class hknpMultithreadedSimulation : public hknpSimulation
{
public:
    void processNarrowPhaseResults(hknpSimulationContext& simulationContext, hknpCollisionCacheManager& cdCacheManager, hknpSolverData& solverData);

    int m_nextStage;
    hkBlockStream<hkUint64> m_newBroadPhasePairs;
    hkUint8 m_constraintStates[0x18];
    hkUint8 m_activeConstraintGroups[0x10];
    hkUint8 m_reactivatedConstraintGroups[0x18];
    hknpSolverData* m_solverData;
    hkRefPtr<hkReferencedObject> m_prepareNarrowPhaseTask;
    hkRefPtr<hknpNarrowPhaseTask> m_narrowPhaseTask;
};

// src: PC_PDB_2019 0x14177a400
void hknpMultithreadedSimulation::processNarrowPhaseResults(hknpSimulationContext& simulationContext, hknpCollisionCacheManager& cdCacheManager, hknpSolverData& solverData)
{
    if (!m_narrowPhaseTask)
    {
        return;
    }

    hkMonitorStream& timerStream = hkMonitorStream::getInstance();
    if (timerStream.memoryAvailable())
    {
        hkMonitorStream::TimerBeginListCommand* h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand*>(timerStream.getEnd());
        h->m_commandAndMonitor = "LtProcessNarrowPhaseResults";
        h->m_nameOfFirstSplit = "StMergeCacheStreams";
        h->setTime();
        timerStream.setEnd(reinterpret_cast<char*>(h + 1));
    }

    const hknpSimulationThreadContext& tl = *simulationContext.getThreadContext();
    hkThreadLocalBlockStreamAllocator* heapAllocator = tl.m_heapAllocator;

    if (cdCacheManager.m_mergeCacheStream.getTotalNumElems())
    {
        hkArray<hkBlockStreamBase::Range>& entries = cdCacheManager.m_mergeCacheGrid.m_entries;
        for (int i = 0; i < entries.getSize(); i++)
        {
            entries[i].setEmpty();
        }
    }
    cdCacheManager.m_cacheStream.reset(heapAllocator);
    cdCacheManager.m_childCacheStream.reset(heapAllocator);
    cdCacheManager.m_mergeCacheStream.reset(heapAllocator);
    cdCacheManager.m_mergeChildCacheStream.reset(heapAllocator);

    hknpWorld* world = tl.m_world;
    hknpGrid<hkBlockStreamBase::Range>* inactiveCdCacheGrids[1];
    hknpNarrowPhaseTask* tasks[] = { m_narrowPhaseTask };
    const int numTasks = sizeof(tasks) / sizeof(tasks[0]);

    if (world->m_deactivationManager->m_newlyDeactivatedIslands.getSize())
    {
        hknpCollisionCacheStream mergedInactiveChildCdCacheStream;
        mergedInactiveChildCdCacheStream.initBlockStream(heapAllocator);
        {
            hknpNarrowPhaseTask* __restrict task = tasks[0];
            const int numOutputs = task->m_threadOutputs.getSize();
            for (int i = 0; i < numOutputs; i++)
            {
                hknpNarrowPhaseTask::ThreadOutput& output = task->m_threadOutputs[i];
                if (output.m_isInitialized)
                {
                    mergedInactiveChildCdCacheStream.append(heapAllocator, &output.m_inactiveChildCacheStream);
                }
            }
        }

        inactiveCdCacheGrids[0] = &cdCacheManager.m_inactiveCacheGrid;
        hknpDeactivationManager* deactivationManager = world->m_deactivationManager;
        hknpCollisionCacheSorter::deactivateCache(tl, m_narrowPhaseTask->m_sharedData, inactiveCdCacheGrids, 1,
            deactivationManager->m_newlyDeactivatedIslands.begin(), deactivationManager->m_newlyDeactivatedIslands.getSize(),
            mergedInactiveChildCdCacheStream, cdCacheManager.m_inactiveCacheStream, cdCacheManager.m_inactiveChildCacheStream);
        mergedInactiveChildCdCacheStream.clear(heapAllocator);
        inactiveCdCacheGrids[0]->m_entries.clear();
    }

    {
        hknpNarrowPhaseTask* __restrict task = tasks[0];
        const int numOutputs = task->m_threadOutputs.getSize();
        for (int i = 0; i < numOutputs; i++)
        {
            hknpNarrowPhaseTask::ThreadOutput& output = task->m_threadOutputs[i];
            if (output.m_isInitialized)
            {
                cdCacheManager.m_cacheStream.append(heapAllocator, &output.m_cacheStream);
                cdCacheManager.m_childCacheStream.append(heapAllocator, &output.m_childCacheStream);
                cdCacheManager.m_crossGridCacheStream.append(heapAllocator, &output.m_crossGridCacheStream);
                cdCacheManager.m_crossGridChildCacheStream.append(heapAllocator, &output.m_crossGridChildCacheStream);
            }
        }
    }

    {
        hknpNarrowPhaseTask* __restrict task = tasks[0];
        const int numSubTasks = task->m_existingPairsSubTasks.getSize();
        hkLocalArray<const hkBlockStreamBase::Range*> crossGridJacobianRanges(numSubTasks);
        for (int i = 0; i < numSubTasks; i++)
        {
            const hkBlockStreamBase::Range& range = task->m_existingPairsSubTasks[i].m_range;
            if (!range.isEmpty())
            {
                crossGridJacobianRanges.pushBackUnchecked(&range);
            }
        }

        if (crossGridJacobianRanges.getSize())
        {
            hkThreadLocalBlockStreamAllocator* jacobianAllocator = tl.m_jacobianAllocator;
            hknpCsContactJacWriter jacMovingWriter;
            hknpCsContactJacWriter jacFixedWriter;
            jacMovingWriter.setToEndOfStream(jacobianAllocator, &solverData.m_threadData[0].m_jacMovingStream);
            jacFixedWriter.setToEndOfStream(jacobianAllocator, &solverData.m_threadData[0].m_jacFixedStream);
            tl.m_modifierManager->m_crossGridJacobianBuilder->buildCrossGridJacobians(tl, crossGridJacobianRanges,
                &jacFixedWriter, &solverData.m_jacFixedGrid, &jacMovingWriter, &solverData.m_jacMovingGrid);
            jacMovingWriter.finalize();
            jacFixedWriter.finalize();
        }

        const int numOutputs = task->m_threadOutputs.getSize();
        for (int i = 0; i < numOutputs; i++)
        {
            hknpNarrowPhaseTask::ThreadOutput& output = task->m_threadOutputs[i];
            if (output.m_isInitialized)
            {
                output.clear(tl, hknpNarrowPhaseTask::INPUT_EXISTING_PAIRS);
            }
        }
    }

    m_narrowPhaseTask = 0;

    if (timerStream.memoryAvailable())
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(timerStream.getEnd());
        h->m_commandAndMonitor = DAT_142dba830;
        h->setTime();
        timerStream.setEnd(reinterpret_cast<char*>(h + 1));
    }
}
}   // namespace f4m_14177a400

// @f4 0x14177a9d0
namespace f4m_14177a9d0 {
extern unsigned long DAT_145b02f18;   // hkMonitorStream thread-local slot
extern const char DAT_142dba830[];    // end-of-list timer command

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;

        __forceinline void setTime() { m_time0 = hkUint32(__rdtsc()); }
    };

    struct TimerBeginListCommand : public TimerCommand
    {
        const char* m_nameOfFirstSplit;
    };

    static __forceinline hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18)); }
    __forceinline bool memoryAvailable() const { return m_end < m_capacityMinus16; }
    __forceinline char* getEnd() { return m_end; }
    __forceinline void setEnd(char* e) { m_end = e; }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
    {
        m_initialCapacity = capacity;
        this->m_data = capacity ? hkAllocateStack<T>(capacity, "hkLocalArray") : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            this->m_size = 0;
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

class hkThreadLocalBlockStreamAllocator;

class hkBlockStreamBase
{
public:
    struct Block;

    class Range
    {
    public:
        __forceinline void setEmpty() { m_startBlock = 0; m_numElements = 0; }
        __forceinline bool isEmpty() const { return m_numElements == 0; }

        Block* m_startBlock;
        hkUint16 m_startBlockNumElements;
        hkUint16 m_startByteOffset;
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
        __forceinline Writer() : m_blockStream(0) { m_finalizedWords[0] = 0; m_finalizedWords[1] = 0; }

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
        union { Block* m_finalizedBlock; int m_finalizedWords[2]; };
    };
};

template <typename T>
class hkBlockStream : public hkBlockStreamBase::Stream
{
public:
    class Writer : public hkBlockStreamBase::Writer
    {
    };
};

template <typename T>
class hknpGrid
{
public:
    hkArray<T> m_entries;
};

template <typename T>
struct hknpGridEntries
{
    const T* m_entries;
};

class hknpCollisionCache;
class hknpCsContactJac;

class hknpCollisionCacheStream : public hkBlockStream<hknpCollisionCache>
{
};

class hknpCsContactJacWriter : public hkBlockStream<hknpCsContactJac>::Writer
{
};

class hknpCollisionCacheManager
{
public:
    hknpCollisionCacheStream m_cacheStream;
    hknpCollisionCacheStream m_childCacheStream;
    hknpCollisionCacheStream m_mergeCacheStream;
    hknpCollisionCacheStream m_mergeChildCacheStream;
    hknpCollisionCacheStream m_newCacheStream;
    hknpCollisionCacheStream m_newChildCacheStream;
    hknpCollisionCacheStream m_inactiveCacheStream;
    hknpCollisionCacheStream m_inactiveChildCacheStream;
    hknpCollisionCacheStream m_newUserCacheStream;
    hknpCollisionCacheStream m_newUserChildCacheStream;
    hknpCollisionCacheStream m_crossGridCacheStream;
    hknpCollisionCacheStream m_crossGridChildCacheStream;
    hkArray<hkUint64> m_forcedNewBodyPairs;
    hknpGrid<hkBlockStreamBase::Range> m_cacheGrid;
    hknpGrid<hkBlockStreamBase::Range> m_mergeCacheGrid;
    hknpGrid<hkBlockStreamBase::Range> m_inactiveCacheGrid;
};

class hknpDeactivatedIsland;

class hknpDeactivationManager
{
public:
    hkUint8 m_deactivationData[0x68];
    hkArray<hknpDeactivatedIsland*> m_newlyDeactivatedIslands;
};

class hknpWorld
{
public:
    hkUint8 m_worldData[0x4a0];
    hknpDeactivationManager* m_deactivationManager;
};

class hknpCsContactJacGrid
{
public:
    hkArray<hkBlockStreamBase::Range> m_entries;
};

class hknpSimulationThreadContext;
class hknpSimulationContext;

class hknpModifierSharedData
{
public:
    hkUint8 m_sharedData[0x70];
};

class hknpNarrowPhaseTask;

class hknpCrossGridJacobianBuilder
{
public:
    virtual ~hknpCrossGridJacobianBuilder();
    virtual void virtualFunction01();
    virtual void virtualFunction02();
    virtual void virtualFunction03();
    virtual void virtualFunction04();
    virtual void virtualFunction05();
    virtual void virtualFunction06();
    virtual void virtualFunction07();
    virtual void virtualFunction08();
    virtual void virtualFunction09();
    virtual void virtualFunction10();
    virtual void virtualFunction11();
    virtual void virtualFunction12();
    virtual void virtualFunction13();
    virtual void virtualFunction14();
    virtual void virtualFunction15();
    virtual void virtualFunction16();
    virtual void buildNewCrossGridJacobians(const hknpSimulationThreadContext& tl, hkArray<const hkBlockStreamBase::Range*>& ranges,
        hknpCsContactJacWriter* jacFixedWriter, hknpCsContactJacGrid* jacFixedGrid,
        hknpCsContactJacWriter* jacMovingWriter, hknpCsContactJacGrid* jacMovingGrid) = 0;
    virtual void buildCrossGridJacobians(const hknpSimulationThreadContext& tl, hkArray<const hkBlockStreamBase::Range*>& ranges,
        hknpCsContactJacWriter* jacFixedWriter, hknpCsContactJacGrid* jacFixedGrid,
        hknpCsContactJacWriter* jacMovingWriter, hknpCsContactJacGrid* jacMovingGrid) = 0;
};

class hknpModifierManager
{
public:
    hkUint8 m_modifierData[0x568];
    hknpCrossGridJacobianBuilder* m_crossGridJacobianBuilder;
};

class hknpCdCacheRangeWriter : public hkReferencedObject
{
public:
    hkBlockStreamBase::Writer m_writer;
};

class hknpSimulationThreadContext
{
public:
    __forceinline void addCacheRange(const hkBlockStreamBase::LinkedRange& range) const
    {
        hkBlockStreamBase::Writer& writer = m_cacheRangeWriter->m_writer;
        if (!range.isEmpty())
        {
            hkBlockStreamBase::LinkedRange& head = m_cacheRangeGrid->m_entries[0];
            if (head.isEmpty())
            {
                head = range;
            }
            else
            {
                hkBlockStreamBase::LinkedRange* entry = static_cast<hkBlockStreamBase::LinkedRange*>(writer.reserve(sizeof(hkBlockStreamBase::LinkedRange)));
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
                writer.advance(sizeof(hkBlockStreamBase::LinkedRange));
            }
        }
    }

    hknpWorld* m_world;
    hkUint8 m_threadData0[0x30 - 0x8];
    hknpModifierManager* m_modifierManager;
    hkUint8 m_threadData1[0x270 - 0x38];
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;
    hkThreadLocalBlockStreamAllocator* m_heapAllocator;
    hkThreadLocalBlockStreamAllocator* m_jacobianAllocator;
    hkUint8 m_threadData2[0x3a0 - 0x288];
    hknpCdCacheRangeWriter* m_cacheRangeWriter;
    hknpGrid<hkBlockStreamBase::LinkedRange>* m_cacheRangeGrid;
};

class hknpSimulationContext
{
public:
    hknpSimulationThreadContext* getThreadContext();

    void* m_taskGraph;
    int m_numCpuThreads;
    int m_numSpuThreads;
};

class hknpSolverData : public hkBaseObject
{
public:
    struct ThreadData
    {
        hkBlockStream<hkUint8> m_solverTempsStream;
        hkBlockStream<hknpCsContactJac> m_jacMovingStream;
        hkBlockStream<hknpCsContactJac> m_jacFixedStream;
    };

    hkUint64 m_solverDataFlags;
    hknpCsContactJacGrid m_jacMovingGrid;
    hknpCsContactJacGrid m_jacFixedGrid;
    hknpCsContactJacGrid m_jacConstraintsGrid;
    hkBlockStream<hkUint8> m_contactSolverTempsStream;
    hkArray<ThreadData> m_threadData;
    hknpSimulationContext* m_simulationContext;
};

class hkTask : public hkReferencedObject
{
public:
    virtual void process() = 0;
};

class hknpNarrowPhaseTask : public hkTask
{
public:
    enum InputType
    {
        INPUT_NEW_PAIRS,
        INPUT_EXISTING_PAIRS,
    };

    struct ExistingPairsSubTask
    {
        hkBlockStreamBase::Range m_range;
        int m_cost;
        hkUint8 m_linkIndex;
        hkUint8 m_cellIndex;
        hkUint8 m_padding[10];
    };

    struct NewPairSubTask
    {
        hkUint8 m_data0[0x10];
        hkBlockStreamBase::Range m_range;
        hkUint8 m_data1[0x40];
        hkBlockStreamBase::LinkedRange m_cacheRange;
    };

    struct ThreadOutput
    {
        void clear(const hknpSimulationThreadContext& tl, InputType inputType);

        hknpCollisionCacheStream m_cacheStream;
        hknpCollisionCacheStream m_childCacheStream;
        hknpCollisionCacheStream m_inactiveCacheStream;
        hknpCollisionCacheStream m_inactiveChildCacheStream;
        hknpCollisionCacheStream m_crossGridCacheStream;
        hknpCollisionCacheStream m_crossGridChildCacheStream;
        hknpCollisionCacheStream m_newUserCacheStream;
        hkBool m_isInitialized;
    };

    hknpModifierSharedData m_sharedData;
    hkUint8 m_sharedDataTail[0xc0 - 0x10 - sizeof(hknpModifierSharedData)];
    InputType m_inputType;
    hkArray<ExistingPairsSubTask> m_existingPairsSubTasks;
    hkArray<NewPairSubTask> m_newPairSubTasks;
    hkUint32 m_currentSubTaskIndex;
    hkUint32* m_currentSubTaskIndexPpu;
    hkArray<ThreadOutput> m_threadOutputs;
};

class hknpCollisionCacheSorter
{
public:
    static void deactivateCache(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
        hknpGrid<hkBlockStreamBase::Range>** inactiveCdCacheGrids, int numGrids,
        hknpDeactivatedIsland** islands, int numIslands,
        hknpCollisionCacheStream& mergedInactiveChildCdCacheStream,
        hknpCollisionCacheStream& inactiveCdCacheStream, hknpCollisionCacheStream& inactiveChildCdCacheStream);
};

class hknpSimulation
{
public:
    virtual ~hknpSimulation();
};

class hknpPrepare2ndRoundNarrowPhaseTask : public hkTask
{
public:
    hkUint8 m_taskData[0x20];
    hkBlockStreamBase::LinkedRange m_cacheRange;
};

class hknpMultithreadedSimulation : public hknpSimulation
{
public:
    void process2ndRoundNarrowPhaseResults(hknpSimulationContext& simulationContext, hknpCollisionCacheManager& cdCacheManager, hknpSolverData& solverData);

    int m_nextStage;
    hkBlockStream<hkUint64> m_newBroadPhasePairs;
    hkUint8 m_constraintStates[0x18];
    hkUint8 m_activeConstraintGroups[0x10];
    hkUint8 m_reactivatedConstraintGroups[0x18];
    hknpSolverData* m_solverData;
    hkRefPtr<hkReferencedObject> m_prepareNarrowPhaseTask;
    hkRefPtr<hknpNarrowPhaseTask> m_narrowPhaseTask;
    hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask> m_prepare2ndRoundNarrowPhaseTask;
    hkRefPtr<hknpNarrowPhaseTask> m_2ndRoundNarrowPhaseTask;
};

// src: PC_PDB_2019 0x14177a9d0
void hknpMultithreadedSimulation::process2ndRoundNarrowPhaseResults(hknpSimulationContext& simulationContext, hknpCollisionCacheManager& cdCacheManager, hknpSolverData& solverData)
{
    hkMonitorStream& timerStream = hkMonitorStream::getInstance();
    if (timerStream.memoryAvailable())
    {
        hkMonitorStream::TimerBeginListCommand* h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand*>(timerStream.getEnd());
        h->m_commandAndMonitor = "LtProcess2ndRoundNarrowPhaseResults";
        h->m_nameOfFirstSplit = "StMergeCacheStreams";
        h->setTime();
        timerStream.setEnd(reinterpret_cast<char*>(h + 1));
    }

    const hknpSimulationThreadContext* __restrict context = simulationContext.getThreadContext();
    const hknpSimulationThreadContext& tl = *context;
    hkThreadLocalBlockStreamAllocator* heapAllocator = tl.m_heapAllocator;

    cdCacheManager.m_newCacheStream.reset(heapAllocator);
    cdCacheManager.m_newChildCacheStream.reset(heapAllocator);

    hknpNarrowPhaseTask* tasks[] = { m_2ndRoundNarrowPhaseTask };
    const int numTasks = sizeof(tasks) / sizeof(tasks[0]);

    hknpNarrowPhaseTask* __restrict task = tasks[0];
    const int numOutputs = task->m_threadOutputs.getSize();
    for (int i = 0; i < numOutputs; i++)
    {
        hknpNarrowPhaseTask::ThreadOutput& output = task->m_threadOutputs[i];
        if (output.m_isInitialized)
        {
            cdCacheManager.m_newCacheStream.append(heapAllocator, &output.m_cacheStream);
            cdCacheManager.m_newChildCacheStream.append(heapAllocator, &output.m_childCacheStream);
        }
    }
    {
        hknpNarrowPhaseTask* __restrict task = tasks[0];
        const int numSubTasks = task->m_newPairSubTasks.getSize();
        hkLocalArray<const hkBlockStreamBase::Range*> jacobianRanges(numSubTasks);
        for (int i = 0; i < numSubTasks; i++)
        {
            const hknpNarrowPhaseTask::NewPairSubTask& subTask = task->m_newPairSubTasks[i];
            if (!subTask.m_range.isEmpty())
            {
                jacobianRanges.pushBackUnchecked(&subTask.m_range);
            }
            if (!subTask.m_cacheRange.isEmpty())
            {
                tl.addCacheRange(subTask.m_cacheRange);
            }
        }
        if (jacobianRanges.getSize())
        {
            hknpCsContactJacWriter jacMovingWriter;
            hknpCsContactJacWriter jacFixedWriter;
            jacMovingWriter.setToEndOfStream(tl.m_jacobianAllocator, &solverData.m_threadData[0].m_jacMovingStream);
            jacFixedWriter.setToEndOfStream(tl.m_jacobianAllocator, &solverData.m_threadData[0].m_jacFixedStream);
            tl.m_modifierManager->m_crossGridJacobianBuilder->buildNewCrossGridJacobians(tl, jacobianRanges,
                &jacFixedWriter, &solverData.m_jacFixedGrid, &jacMovingWriter, &solverData.m_jacMovingGrid);
            jacMovingWriter.finalize();
            jacFixedWriter.finalize();
        }
        for (int i = 0; i < numOutputs; i++)
        {
            hknpNarrowPhaseTask::ThreadOutput& output = task->m_threadOutputs[i];
            if (output.m_isInitialized)
            {
                output.clear(tl, hknpNarrowPhaseTask::INPUT_NEW_PAIRS);
            }
        }
    }

    tl.addCacheRange(m_prepare2ndRoundNarrowPhaseTask->m_cacheRange);

    m_prepare2ndRoundNarrowPhaseTask = 0;
    m_2ndRoundNarrowPhaseTask = 0;

    if (timerStream.memoryAvailable())
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(timerStream.getEnd());
        h->m_commandAndMonitor = DAT_142dba830;
        h->setTime();
        timerStream.setEnd(reinterpret_cast<char*>(h + 1));
    }
}
}   // namespace f4m_14177a9d0
