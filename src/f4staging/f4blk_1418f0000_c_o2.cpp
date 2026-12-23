// src/f4staging/f4blk_1418f0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1418fc420
namespace f4m_1418fc420 {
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
        Stream* m_blockStream;
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
        hkThreadLocalBlockStreamAllocator* m_tlAllocator;
        uint8_t m_finalized;
        uint8_t pad[3];
        int m_accessSize;
    };

    class __declspec(align(16)) Range {
    public:
        Range() : m_numElements(0) {}

        void setStartPoint(const Writer* writer) {
            uint16_t byteLoc = static_cast<uint16_t>(writer->m_currentByteLocation);
            Block* block = writer->m_currentBlock;
            uint16_t blockNumElems = static_cast<uint16_t>(writer->m_currentBlockNumElems);
            int total = writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems;
            m_startBlock = block;
            m_startByteLocation = byteLoc;
            m_startBlockNumElements = blockNumElems;
            m_numElements = -total;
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
    virtual void pad9() = 0;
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

class hknpSimulationThreadContext {
public:
    uint8_t pad0[0x30];
    hknpModifierManager* m_modifierManager;
    uint8_t pad1[0x240];
    hkThreadLocalBlockStreamAllocator* m_heapAllocator;
    uint8_t pad2[0x8];
    hknpCsContactJacInjector* m_jacInjectors[3];
    uint8_t pad3[0x100];
    hkBlockStreamCommandWriter* m_commandWriter;
    uint8_t pad4[0x8];
    mutable hkBlockStreamBase::LinkedRange m_currentGridEntryRange;
};

class hknpInternalCollideSharedData {
public:
    uint8_t pad0[0x48];
    hknpCollisionCacheStream* m_cacheStreamInPpu;
    uint8_t pad1[0x8];
    hknpCollisionCacheStream* m_childCacheStreamInPpu;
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

class hknpNarrowPhaseTask {
public:
    struct NewPairSubTask {
        hkBlockStreamBase::Range m_cacheRange;
        hknpCsContactJacRange m_jacobianRange;
        hkBlockStreamBase::LinkedRange m_commandRange;
    };

    uint8_t pad0[0xd8];
    NewPairSubTask* m_newPairSubTasks;
    uint8_t pad1[0x30];
    hknpCollisionCacheStream* m_cacheStreamIn;
    hknpCollisionCacheStream* m_childCacheStreamIn;

protected:
    void processNewPairSubTask(
        hknpSimulationThreadContext const& threadContext,
        hknpInternalCollideSharedData const& sharedData,
        hknpSolverData* __restrict solverData,
        unsigned int taskIdx,
        hknpNarrowPhaseWriters& writers,
        hknpCollideTimers* collideTimers);
};

// src: PC_PDB_2019 0x1418fc420
void hknpNarrowPhaseTask::processNewPairSubTask(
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
}   // namespace f4m_1418fc420

// @f4 0x1418fc7b0
namespace f4m_1418fc7b0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_1418fc7b0 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_1418fc7b0 {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1418fc7b0
template <>
hkResult hkArray<Elem_1418fc7b0, Alloc_1418fc7b0>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_1418fc7b0::get(), this, newCap, static_cast<int>(sizeof(Elem_1418fc7b0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1418fc7b0

// @f4 0x1418fc910
namespace f4m_1418fc910 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    uint8_t pad30[0xc];
    int m3c; // +0x3c
    void* m40; // +0x40
    uint8_t pad48[0x8];
    void* m50; // +0x50
    unsigned char m58; // +0x58
};

extern unsigned char DAT_142dd4758[];

Object* FUN_1418fc910(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = apArg2;
    apArg1->m0 = DAT_142dd4758;
    apArg1->m18 = apArg3;
    apArg1->m28 = 0;
    (&apArg1->m20)[0] = apArg4;
    apArg1->m3c = 0;
    apArg1->m40 = 0;
    apArg1->m58 = 1;
    apArg1->m50 = apArg5;
    return apArg1;
}
}   // namespace f4m_1418fc910

// @f4 0x1418fc960
namespace f4m_1418fc960 {
// src: PC_PDB_2019 0x1418fc960
class hknpNarrowPhaseTask;
class hknpPrepare2ndRoundNarrowPhaseTask {
public:
    void setOutputTasks(class hknpNarrowPhaseTask *, class hknpNarrowPhaseTask *);
};

void hknpPrepare2ndRoundNarrowPhaseTask::setOutputTasks(class hknpNarrowPhaseTask * arg0, class hknpNarrowPhaseTask *)
{
    *reinterpret_cast<class hknpNarrowPhaseTask **>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x28) = arg0;
}
}   // namespace f4m_1418fc960
