// src/f4staging/f4blk_1418f0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1418fa350
#pragma push_macro("HK_TIMER_CMD")
namespace f4m_1418fa350 {
extern unsigned long DAT_145b07bd4;   // hkThreadNumber thread-local slot
extern unsigned long DAT_145b02f18;   // hkMonitorStream thread-local slot
extern const char DAT_142c630d0[];    // timer end command
extern const char DAT_142dba830[];    // timer end-of-list command
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        uint32_t m_time0;

        __forceinline void setTime() { m_time0 = static_cast<uint32_t>(__rdtsc()); }
    };

    struct TimerBeginListCommand : public TimerCommand
    {
        const char* m_nameOfFirstSplit;
    };

    static __forceinline hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18)); }
    __forceinline bool memoryAvailable() const { return m_end < m_capacityMinus16; }
    __forceinline char* getEnd() { return m_end; }
    __forceinline void setEnd(char* e) { m_end = e; }

    __forceinline void timerCommand(const char* name)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(getEnd());
            h->m_commandAndMonitor = name;
            h->setTime();
            setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

class hkThreadLocalBlockStreamAllocator;
class hknpSolverData;
class hknpCollideTimers;
class hknpCollisionCacheStream;
struct hknpCsContactJacInjector;

namespace hkBlockStreamBase {
    struct Block;

    class Stream {
    public:
        void* m_allocator;
        int m_numTotalElements;
        uint8_t pad[0xf0];
    };

    class Writer {
    public:
        __forceinline Writer() : m_blockStream(0) {}
        void finalize();

        Stream* m_blockStream;
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
        hkThreadLocalBlockStreamAllocator* m_tlAllocator;
        uint8_t m_finalized;
        uint8_t pad[3];
        int m_accessSize;

        __forceinline void* reserve(int numBytes) {
            if (m_currentByteLocation + numBytes <= BLOCK_DATA_SIZE) {
                return reinterpret_cast<uint8_t*>(m_currentBlock) + BLOCK_HEADER_SIZE + m_currentByteLocation;
            }
            return allocateAndAccessNewBlock();
        }

        __forceinline void advance(int numBytes) {
            m_currentByteLocation += numBytes;
            m_currentBlockNumElems++;
        }

        enum { BLOCK_HEADER_SIZE = 0x20, BLOCK_DATA_SIZE = 0xfe0 };

    protected:
        void* allocateAndAccessNewBlock();
    };

    class __declspec(align(16)) Range {
    public:
        Range() : m_numElements(0) {}

        __forceinline void setStartPoint(const Writer* writer) {
            Block* block = writer->m_currentBlock;
            uint16_t byteLoc = static_cast<uint16_t>(writer->m_currentByteLocation);
            uint16_t blockNumElems = static_cast<uint16_t>(writer->m_currentBlockNumElems);
            int total = writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems;
            m_numElements = -total;
            m_startBlock = block;
            m_startByteLocation = byteLoc;
            m_startBlockNumElements = blockNumElems;
        }

        __forceinline void setStartPointForCollide(const Writer* __restrict writer) {
            Block* block = writer->m_currentBlock;
            uint16_t byteLoc = static_cast<uint16_t>(writer->m_currentByteLocation);
            uint16_t blockNumElems = static_cast<uint16_t>(writer->m_currentBlockNumElems);
            int numElements = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);
            m_startBlock = block;
            m_startByteLocation = byteLoc;
            m_startBlockNumElements = blockNumElems;
            m_numElements = numElements;
        }

        __forceinline void setStartPointAfterCollide(const Writer* __restrict writer) {
            Block* block = writer->m_currentBlock;
            uint16_t byteLoc = static_cast<uint16_t>(writer->m_currentByteLocation);
            uint16_t blockNumElems = static_cast<uint16_t>(writer->m_currentBlockNumElems);
            int numElements = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);
            m_startBlock = block;
            m_startByteLocation = byteLoc;
            m_startBlockNumElements = blockNumElems;
            m_numElements = numElements;
        }

        void setEndPoint(const Writer* __restrict writer);

        Block* m_startBlock;
        uint16_t m_startByteLocation;
        uint16_t m_startBlockNumElements;
        int m_numElements;
    };

    class __declspec(align(16)) LinkedRange : public Range {
    public:
        LinkedRange() : m_next(0) {}
        LinkedRange* m_next;
        void* m_pad;
    };

    class Reader {
    public:
        uint8_t pad0[8];
        Block* m_currentBlock;
        uint8_t pad1[8];
    };

    class Consumer : public Reader {
    public:
        void setToRange(
            hkThreadLocalBlockStreamAllocator* allocator,
            Stream* blockStream,
            Stream* blockStreamPpu,
            const Range* range);

        Stream* m_blockStream;
        int m_numElementsToFreeInThisBlock;
        int pad;
        hkThreadLocalBlockStreamAllocator* m_allocator;
    };
}

class hknpCollisionCacheConsumer : public hkBlockStreamBase::Consumer {
public:
};

class hknpCollisionCacheWriter : public hkBlockStreamBase::Writer {
public:
};

class hknpCdPairWriter : public hkBlockStreamBase::Writer {
public:
};

class hknpCsContactJacWriter : public hkBlockStreamBase::Writer {
public:
    __forceinline hknpCsContactJacWriter() { m_solveStateInfo.clear(); }

    struct SolveStateInfo {
        int totalBytes;
        int maxNumPoints;
        void clear() {
            totalBytes = 0;
            maxNumPoints = 0;
        }
    };
    SolveStateInfo m_solveStateInfo;
};

class hknpCsJacRange : public hkBlockStreamBase::LinkedRange {
public:
    hknpCsJacRange() : m_solverId(0) {}
    uint8_t m_solverId;
    uint8_t pad[15];
};

class hknpCsJacAndTempsRange : public hknpCsJacRange {
public:
    hkBlockStreamBase::Range m_tempsRange;
};

class hknpCsContactJacRange : public hknpCsJacAndTempsRange {
public:
    hknpCsContactJacRange() {
        m_solveStateInfo.clear();
    }

    void setStartPoint(hknpCsContactJacWriter* writer) {
        hkBlockStreamBase::Range::setStartPoint(writer);
        writer->m_solveStateInfo.clear();
    }

    void setEndPoint(const hknpCsContactJacWriter* writer) {
        hkBlockStreamBase::Range::setEndPoint(writer);
        m_solveStateInfo = writer->m_solveStateInfo;
    }

    hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};

class hknpSimulationThreadContext;
class hknpSimulationContext;
struct hknpNarrowPhaseWriters;

class hknpInternalCollideSharedData {
public:
    uint8_t pad0[0x48];
    hknpCollisionCacheStream* m_cacheStreamInPpu;
    hknpCollisionCacheStream* m_cacheStreamIn2Ppu;
    hknpCollisionCacheStream* m_childCacheStreamInPpu;
    hknpCollisionCacheStream* m_childCacheStreamIn2Ppu;
    uint8_t pad1[0x70 - 0x68];
};

class hknpNarrowPhaseData : public hknpInternalCollideSharedData {
public:
    uint8_t pad2[0xa0 - 0x70];
    hknpSimulationContext* m_simulationContext;
    void* m_userData;
};

class hknpCollideTimers {
public:
    uint8_t m_data[0x420];
};

class hknpSolverData {
public:
    struct ThreadData {
        uint8_t m_data[0x500];
    };

    uint8_t pad0[0x10];
    hknpCsContactJacRange* m_jacMovingGrid;
    uint8_t pad1[0x8];
    hknpCsContactJacRange* m_jacFixedGrid;
    uint8_t pad2[0x140 - 0x28];
    ThreadData* m_threadData;
};

class hknpNarrowPhaseTask {
public:
    enum InputType {
        INPUT_NEW_PAIRS,
        INPUT_EXISTING_PAIRS,
    };

    struct ExistingPairsSubTask {
        hkBlockStreamBase::Range m_range;
        int m_cost;
        uint8_t m_linkIndex;
        uint8_t m_cellIndex;
    };

    struct NewPairSubTask {
        hkBlockStreamBase::Range m_cacheRange;
        hknpCsContactJacRange m_jacobianRange;
        hkBlockStreamBase::LinkedRange m_commandRange;
    };

    struct ThreadOutput {
        void init(hknpSimulationThreadContext const& threadContext, InputType inputType);

        uint8_t m_data0[0x700];
        bool m_initialized;
        uint8_t m_data1[0x710 - 0x701];
    };

    virtual void process();

    uint8_t pad0[0x8];
    hknpNarrowPhaseData m_sharedData;
    InputType m_inputType;
    ExistingPairsSubTask* m_existingPairsSubTasks;
    int m_numExistingPairsSubTasks;
    int m_existingPairsSubTasksCapacity;
    NewPairSubTask* m_newPairSubTasks;
    int m_numNewPairSubTasks;
    int m_newPairSubTasksCapacity;
    unsigned int m_currentSubTaskIndex;
    unsigned int* m_currentSubTaskIndexPpu;
    ThreadOutput* m_threadOutputs;
    int m_numThreadOutputs;
    int m_threadOutputsCapacity;
    hknpSolverData* m_solverData;
    hknpCollisionCacheStream* m_cacheStreamIn;
    hknpCollisionCacheStream* m_childCacheStreamIn;
    uint8_t m_firstThread;
    bool m_runOnPpu;
    bool m_waitForCacheDeactivation;
    hkBlockStreamBase::Range* m_cacheGridIn;
    hkBlockStreamBase::Range* m_cacheGridIn2;
    hknpCollisionCacheStream* m_cacheStreamIn2;
    hknpCollisionCacheStream* m_childCacheStreamIn2;
    hkBlockStreamBase::Range* m_cacheGridOut;
    hkBlockStreamBase::Range* m_inactiveCacheGridOut;

protected:
    __forceinline void processExistingPairsSubTask(
        hknpSimulationThreadContext const& threadContext,
        hknpInternalCollideSharedData const& sharedData,
        hknpSolverData* solverData,
        unsigned int taskIdx,
        hknpNarrowPhaseWriters& writers,
        hknpCollideTimers* collideTimers);

    __forceinline void processNewPairSubTask(
        hknpSimulationThreadContext const& threadContext,
        hknpInternalCollideSharedData const& sharedData,
        hknpSolverData* __restrict solverData,
        unsigned int taskIdx,
        hknpNarrowPhaseWriters& writers,
        hknpCollideTimers* collideTimers);
};

struct hknpNarrowPhaseWriters {
    hknpCollisionCacheWriter m_cacheWriter;
    hknpCollisionCacheWriter m_childCacheWriter;
    hknpCollisionCacheWriter m_inactiveCacheWriter;
    hknpCollisionCacheWriter m_inactiveChildCacheWriter;
    hknpCsContactJacWriter m_movingJacobianWriter;
    hknpCsContactJacWriter m_fixedJacobianWriter;
    hknpCdPairWriter m_activePairWriter;
    hknpCollisionCacheWriter m_crossGridCacheWriter;
    hknpCollisionCacheWriter m_crossGridChildCacheWriter;
    hknpCsContactJacWriter m_crossGridJacobianWriter;

    __forceinline void finalize() {
        if (m_crossGridCacheWriter.m_blockStream) {
            m_crossGridCacheWriter.finalize();
            m_crossGridChildCacheWriter.finalize();
            m_crossGridJacobianWriter.finalize();
        }
        m_cacheWriter.finalize();
        m_childCacheWriter.finalize();
        m_inactiveCacheWriter.finalize();
        m_inactiveChildCacheWriter.finalize();
        m_movingJacobianWriter.finalize();
        m_fixedJacobianWriter.finalize();
        m_activePairWriter.finalize();
    }

protected:
    friend class hknpNarrowPhaseTask;
    void init(hknpSimulationThreadContext const& threadContext, hknpSolverData::ThreadData* __restrict threadData,
        hknpNarrowPhaseTask::ThreadOutput& threadOutput, hknpNarrowPhaseTask::InputType inputType);
};

class hknpConstraintSolver {
public:
    virtual void pad0() = 0;
    virtual void pad1() = 0;
    virtual void pad2() = 0;
    virtual void pad3() = 0;
    virtual void pad4() = 0;
    virtual void pad5() = 0;
    virtual void pad6() = 0;
    virtual void pad7() = 0;
    virtual void pad8() = 0;
    virtual void setupJacobianInjectors(hknpCsContactJacInjector* const* injectors, hknpCsContactJacWriter* const* writers, int numWriters) = 0;
    virtual void finalizeJacobians(hknpCsContactJacInjector* const* injectors, int numInjectors) = 0;
};

class hknpModifierManager {
public:
    uint8_t pad[0x568];
    hknpConstraintSolver* m_constraintSolvers[8];
};

class hkBlockStreamCommandWriter {
public:
    uint8_t pad[0x10];
    hkBlockStreamBase::Writer m_writer;
};

template <typename T>
__forceinline void addRange(hkBlockStreamBase::Writer& writer, T& head, const T& range) {
    if (head.m_numElements == 0) {
        head = range;
    } else {
        T* entry = static_cast<T*>(writer.reserve(sizeof(T)));
        *entry = range;
        if (head.m_numElements == 0) {
            head = *entry;
        } else {
            entry->m_next = head.m_next;
            head.m_next = entry;
        }
        writer.advance(sizeof(T));
    }
}

class hknpCommandGrid {
public:
    hkBlockStreamBase::LinkedRange* m_entries;
};

class hknpSimulationThreadContext {
public:
    uint8_t pad0[0x30];
    hknpModifierManager* m_modifierManager;
    uint8_t pad1[0x240];
    hkThreadLocalBlockStreamAllocator* m_heapAllocator;
    uint8_t pad2[0x8];
    mutable hknpCsContactJacInjector* m_jacInjectors[3];
    uint8_t pad3[0x100];
    hkBlockStreamCommandWriter* m_commandWriter;
    hknpCommandGrid* m_commandGrid;
    mutable hkBlockStreamBase::LinkedRange m_currentGridEntryRange;
    uint8_t pad4[0x3e0 - 0x3d0];
};

class hknpSimulationContext {
public:
    void* m_taskGraph;
    int m_numCpuThreads;
    int m_numSpuThreads;
    hknpSimulationThreadContext m_threadContexts[12];
};

class hknpCollidePipeline {
public:
    static void mergeAndCollide2Streams(
        const hknpSimulationThreadContext& threadContext,
        const hknpInternalCollideSharedData& sharedData,
        int flags,
        hknpCollisionCacheConsumer& cacheConsumer,
        hknpCollisionCacheStream& childCacheStreamIn,
        hknpCollisionCacheStream* childCacheStreamInPpu,
        hknpCollisionCacheConsumer* cacheConsumer2,
        hknpCollisionCacheStream* cacheStream2,
        hknpCollisionCacheStream* childCacheStream2,
        hknpCollisionCacheWriter& cacheWriter,
        hknpCollisionCacheWriter& childCacheWriter,
        hknpCollisionCacheWriter* inactiveCacheWriter,
        hknpCollisionCacheWriter* inactiveChildCacheWriter,
        hknpCollisionCacheWriter* crossGridCacheWriter,
        hknpCollisionCacheWriter* crossGridChildCacheWriter,
        hknpCdPairWriter& activePairWriter,
        hknpCsContactJacInjector* __restrict movingInjector,
        hknpCsContactJacInjector* __restrict fixedInjector,
        hknpCsContactJacInjector* __restrict crossGridInjector,
        hknpCollideTimers* __restrict collideTimers);
};

__forceinline void hknpNarrowPhaseTask::processExistingPairsSubTask(
    hknpSimulationThreadContext const& threadContext,
    hknpInternalCollideSharedData const& sharedData,
    hknpSolverData* solverData,
    unsigned int taskIdx,
    hknpNarrowPhaseWriters& writers,
    hknpCollideTimers* collideTimers)
{
    ExistingPairsSubTask* __restrict subTask = &m_existingPairsSubTasks[static_cast<int>(taskIdx)];

    const int cellIndex = subTask->m_cellIndex;
    const int linkIndex = subTask->m_linkIndex;

    hknpCsContactJacRange movingJacobianRangeOut;
    movingJacobianRangeOut.setStartPoint(&writers.m_movingJacobianWriter);

    hknpCsContactJacRange fixedJacobianRangeOut;
    fixedJacobianRangeOut.setStartPoint(&writers.m_fixedJacobianWriter);

    subTask->m_range.setStartPointForCollide(&writers.m_crossGridJacobianWriter);

    hknpCollisionCacheConsumer cacheConsumer;
    cacheConsumer.setToRange(
        threadContext.m_heapAllocator,
        reinterpret_cast<hkBlockStreamBase::Stream*>(m_cacheStreamIn),
        reinterpret_cast<hkBlockStreamBase::Stream*>(sharedData.m_cacheStreamInPpu),
        &m_cacheGridIn[linkIndex]);

    hknpCollisionCacheConsumer cacheConsumer2;
    if (m_cacheGridIn2) {
        cacheConsumer2.setToRange(
            threadContext.m_heapAllocator,
            reinterpret_cast<hkBlockStreamBase::Stream*>(m_cacheStreamIn2),
            reinterpret_cast<hkBlockStreamBase::Stream*>(sharedData.m_cacheStreamIn2Ppu),
            &m_cacheGridIn2[linkIndex]);
    } else {
        cacheConsumer2.m_currentBlock = 0;
    }

    hkBlockStreamBase::Range cacheRangeOut;
    hkBlockStreamBase::Range inactiveCacheRangeOut;
    cacheRangeOut.setStartPoint(&writers.m_cacheWriter);
    inactiveCacheRangeOut.setStartPoint(&writers.m_inactiveCacheWriter);

    threadContext.m_currentGridEntryRange.setStartPointForCollide(&threadContext.m_commandWriter->m_writer);

    hknpCollidePipeline::mergeAndCollide2Streams(
        threadContext,
        sharedData,
        linkIndex,
        cacheConsumer,
        *m_childCacheStreamIn,
        sharedData.m_childCacheStreamInPpu,
        &cacheConsumer2,
        m_childCacheStreamIn2,
        sharedData.m_childCacheStreamIn2Ppu,
        writers.m_cacheWriter,
        writers.m_childCacheWriter,
        &writers.m_inactiveCacheWriter,
        &writers.m_inactiveChildCacheWriter,
        &writers.m_crossGridCacheWriter,
        &writers.m_crossGridChildCacheWriter,
        writers.m_activePairWriter,
        threadContext.m_jacInjectors[0],
        threadContext.m_jacInjectors[1],
        threadContext.m_jacInjectors[2],
        collideTimers);

    threadContext.m_currentGridEntryRange.setEndPoint(&threadContext.m_commandWriter->m_writer);
    {
        hkBlockStreamBase::LinkedRange& commandRange = threadContext.m_currentGridEntryRange;
        hkBlockStreamBase::Writer& commandWriter = threadContext.m_commandWriter->m_writer;
        if (commandRange.m_numElements != 0) {
            addRange(commandWriter, threadContext.m_commandGrid->m_entries[linkIndex], commandRange);
        }
    }
    threadContext.m_currentGridEntryRange.setStartPointAfterCollide(&threadContext.m_commandWriter->m_writer);

    cacheRangeOut.setEndPoint(&writers.m_cacheWriter);
    inactiveCacheRangeOut.setEndPoint(&writers.m_inactiveCacheWriter);
    m_cacheGridOut[linkIndex] = cacheRangeOut;
    m_inactiveCacheGridOut[linkIndex] = inactiveCacheRangeOut;

    threadContext.m_modifierManager->m_constraintSolvers[0]->finalizeJacobians(threadContext.m_jacInjectors, 3);

    movingJacobianRangeOut.setEndPoint(&writers.m_movingJacobianWriter);
    fixedJacobianRangeOut.setEndPoint(&writers.m_fixedJacobianWriter);
    subTask->m_range.setEndPoint(&writers.m_crossGridJacobianWriter);

    if (movingJacobianRangeOut.m_numElements != 0) {
        addRange(writers.m_movingJacobianWriter, solverData->m_jacMovingGrid[linkIndex], movingJacobianRangeOut);
    }
    if (cellIndex != 0xff && fixedJacobianRangeOut.m_numElements != 0) {
        addRange(writers.m_fixedJacobianWriter, solverData->m_jacFixedGrid[cellIndex], fixedJacobianRangeOut);
    }
}

__forceinline void hknpNarrowPhaseTask::processNewPairSubTask(
    hknpSimulationThreadContext const& threadContext,
    hknpInternalCollideSharedData const& sharedData,
    hknpSolverData* __restrict solverData,
    unsigned int taskIdx,
    hknpNarrowPhaseWriters& writers,
    hknpCollideTimers* collideTimers)
{
    (void)solverData;

    NewPairSubTask* __restrict subTask = &m_newPairSubTasks[static_cast<int>(taskIdx)];

    hkBlockStreamBase::Range inactiveCacheRangeOut;
    inactiveCacheRangeOut.setStartPoint(&writers.m_inactiveCacheWriter);

    hknpCsContactJacRange movingJacobianRangeOut;
    movingJacobianRangeOut.setStartPoint(&writers.m_movingJacobianWriter);

    hknpCsContactJacRange fixedJacobianRangeOut;
    fixedJacobianRangeOut.setStartPoint(&writers.m_fixedJacobianWriter);

    hknpCollisionCacheConsumer cacheConsumer;
    cacheConsumer.setToRange(
        threadContext.m_heapAllocator,
        reinterpret_cast<hkBlockStreamBase::Stream*>(m_cacheStreamIn),
        reinterpret_cast<hkBlockStreamBase::Stream*>(sharedData.m_cacheStreamInPpu),
        &subTask->m_cacheRange);

    hknpCollisionCacheConsumer cacheConsumer2;
    cacheConsumer2.m_currentBlock = 0;

    threadContext.m_currentGridEntryRange.setStartPointForCollide(&threadContext.m_commandWriter->m_writer);

    hknpCollidePipeline::mergeAndCollide2Streams(
        threadContext,
        sharedData,
        0,
        cacheConsumer,
        *m_childCacheStreamIn,
        sharedData.m_childCacheStreamInPpu,
        &cacheConsumer2,
        0,
        0,
        writers.m_cacheWriter,
        writers.m_childCacheWriter,
        &writers.m_inactiveCacheWriter,
        &writers.m_inactiveChildCacheWriter,
        0,
        0,
        writers.m_activePairWriter,
        threadContext.m_jacInjectors[0],
        threadContext.m_jacInjectors[1],
        0,
        collideTimers);

    threadContext.m_currentGridEntryRange.setEndPoint(&threadContext.m_commandWriter->m_writer);
    subTask->m_commandRange = threadContext.m_currentGridEntryRange;
    threadContext.m_currentGridEntryRange.setStartPointAfterCollide(&threadContext.m_commandWriter->m_writer);

    threadContext.m_modifierManager->m_constraintSolvers[0]->finalizeJacobians(threadContext.m_jacInjectors, 2);

    movingJacobianRangeOut.setEndPoint(&writers.m_movingJacobianWriter);
    fixedJacobianRangeOut.setEndPoint(&writers.m_fixedJacobianWriter);

    if (movingJacobianRangeOut.m_numElements != 0) {
        subTask->m_jacobianRange = movingJacobianRangeOut;
    } else if (fixedJacobianRangeOut.m_numElements != 0) {
        subTask->m_jacobianRange = fixedJacobianRangeOut;
    } else {
        subTask->m_jacobianRange.m_startBlock = 0;
        subTask->m_jacobianRange.m_numElements = 0;
        subTask->m_jacobianRange.m_next = 0;
    }

    inactiveCacheRangeOut.setEndPoint(&writers.m_inactiveCacheWriter);
}


struct hknpWorkerTimers
{
    __forceinline hknpWorkerTimers(hkMonitorStream& stream, int threadIdx) : m_stream(stream), m_threadIdx(threadIdx)
    {
        if (m_threadIdx > 0)
        {
            m_stream.timerCommand("TtPhysics");
            m_stream.timerCommand("TtCollide");
        }
    }
    __forceinline ~hknpWorkerTimers()
    {
        if (m_threadIdx > 0)
        {
            m_stream.timerCommand(DAT_142c630d0);
            m_stream.timerCommand(DAT_142c630d0);
        }
    }
    hkMonitorStream& m_stream;
    int m_threadIdx;
};

#define HK_TIMER_CMD(NAME) { if (timerStream.memoryAvailable()) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(timerStream.getEnd()); h->m_commandAndMonitor = NAME; h->setTime(); timerStream.setEnd(reinterpret_cast<char*>(h + 1)); } }

__forceinline int hkAtomicExchangeAdd(unsigned int* variable, int amount) { return _InterlockedExchangeAdd(reinterpret_cast<long*>(variable), amount); }

// src: PC_PDB_2019 0x1418fa350
void hknpNarrowPhaseTask::process()
{
    if (m_numThreadOutputs == 0 || m_waitForCacheDeactivation) {
        return;
    }

    const int threadIdx = static_cast<int>(reinterpret_cast<uintptr_t>(TlsGetValue(DAT_145b07bd4)));
    hkMonitorStream& timerStream = hkMonitorStream::getInstance();

    hknpWorkerTimers workerTimers(timerStream, threadIdx);

    if (timerStream.memoryAvailable()) {
        hkMonitorStream::TimerBeginListCommand* h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand*>(timerStream.getEnd());
        h->m_commandAndMonitor = "LtNarrowPhase";
        h->m_nameOfFirstSplit = "StInit";
        h->setTime();
        timerStream.setEnd(reinterpret_cast<char*>(h + 1));
    }

    hknpSimulationThreadContext& threadContext = m_sharedData.m_simulationContext->m_threadContexts[threadIdx];
    hknpSolverData::ThreadData* threadData = &m_solverData->m_threadData[threadIdx];

    ThreadOutput& threadOutput = m_threadOutputs[threadIdx - m_firstThread];
    if (!threadOutput.m_initialized) {
        threadOutput.init(threadContext, m_inputType);
    }

    hknpNarrowPhaseWriters writers;
    writers.init(threadContext, threadData, threadOutput, m_inputType);

    hknpCsContactJacWriter* jacobianWriters[3] = { &writers.m_movingJacobianWriter, &writers.m_fixedJacobianWriter, &writers.m_crossGridJacobianWriter };
    threadContext.m_modifierManager->m_constraintSolvers[0]->setupJacobianInjectors(
        threadContext.m_jacInjectors, jacobianWriters, m_inputType == INPUT_EXISTING_PAIRS ? 3 : 2);

    const int numSubTasks = m_inputType == INPUT_EXISTING_PAIRS ? m_numExistingPairsSubTasks : m_numNewPairSubTasks;
    hknpCollideTimers collideTimers;

    for (;;) {
        const int taskIdx = hkAtomicExchangeAdd(m_currentSubTaskIndexPpu, 1);
        if (taskIdx >= numSubTasks) {
            break;
        }

        HK_TIMER_CMD("StSubTask");

        if (m_inputType == INPUT_EXISTING_PAIRS) {
            processExistingPairsSubTask(threadContext, m_sharedData, m_solverData, taskIdx, writers, &collideTimers);
        } else {
            processNewPairSubTask(threadContext, m_sharedData, m_solverData, taskIdx, writers, &collideTimers);
        }
    }

    HK_TIMER_CMD("StFinalizeWriters");
    writers.finalize();
    HK_TIMER_CMD(DAT_142dba830);
}
}   // namespace f4m_1418fa350
#pragma pop_macro("HK_TIMER_CMD")
