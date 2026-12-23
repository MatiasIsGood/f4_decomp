// src/f4staging/f4blk_141770000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141776590
namespace f4m_141776590 {
class hkThreadLocalBlockStreamAllocator;

class hkBlockStreamBase
{
public:
    struct Block
    {
        hkUint16 m_numElements;
    };

    class Stream;
    class Writer;
    class Consumer;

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

        __forceinline void clearAndAppend(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator, Stream* inStream)
        {
            clear(tlAllocator);
            append(tlAllocator, inStream);
        }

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
        void setToStartOfStream(hkThreadLocalBlockStreamAllocator* tlAllocator, Stream* blockStream);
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

    class Consumer
    {
    public:
        void setToStartOfStream(hkThreadLocalBlockStreamAllocator* tlAllocator, Stream* blockStream, Stream* consumedStream = 0);

        hkUint8 m_consumerData[0x30];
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

template <typename T>
class hknpGrid
{
public:
    hkArray<T> m_entries;
};

struct hknpBodyIdPair
{
    hkUint32 m_bodyIdA;
    hkUint32 m_bodyIdB;
};
class hknpCollisionCache;
class hknpCollisionCacheRange;
class hknpWorld;
class hknpSimulationThreadContext;
class hknpSimulationContext;

class hknpCollisionCacheStream : public hkBlockStream<hknpCollisionCache>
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
    hkArray<hknpBodyIdPair> m_forcedNewBodyPairs;
};

class hknpModifierSharedData
{
public:
    hkUint8 m_sharedData[0x70];
};

class __declspec(align(16)) hknpInternalCollideSharedData : public hknpModifierSharedData
{
public:
    hknpInternalCollideSharedData(hknpWorld* world);
};

class hknpDeactivatedIsland;

class hknpCollisionCacheSorter
{
public:
    static void deactivateCache(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
        hknpCollisionCacheStream& cacheStream, hknpCollisionCacheStream& childCacheStream,
        hknpDeactivatedIsland** islands, int numIslands,
        hknpCollisionCacheStream& inactiveCacheStream, hknpCollisionCacheStream& inactiveChildCacheStream);
};

class hknpDeactivationManager
{
public:
    hkUint8 m_deactivationData[0x68];
    hkArray<hknpDeactivatedIsland*> m_newlyDeactivatedIslands;
};

class hknpWorld
{
public:
    hkUint8 m_worldData0[0x4a0];
    hknpDeactivationManager* m_deactivationManager;
};

struct hknpCsContactJacInjector;
class hknpCsContactJac;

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

class __declspec(align(16)) hknpCsContactJacRange : public hkBlockStreamBase::Range
{
public:
    hkUint8 m_rangeData[0x40 - sizeof(hkBlockStreamBase::Range)];
    hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};

class hknpContactSolver
{
public:
    virtual ~hknpContactSolver();
    virtual void virtualFunction1();
    virtual void virtualFunction2();
    virtual void virtualFunction3();
    virtual void virtualFunction4();
    virtual void virtualFunction5();
    virtual void virtualFunction6();
    virtual void virtualFunction7();
    virtual void virtualFunction8();
    virtual void setupInjectors(hknpCsContactJacInjector** injectors, hknpCsContactJacWriter** writers, int numWriters) = 0;
    virtual void finalizeInjectors(hknpCsContactJacInjector** injectors, int numInjectors) = 0;
};

class hknpModifierManager
{
public:
    hkUint8 m_modifierData[0x568];
    hknpContactSolver* m_contactSolver;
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
    mutable hknpCsContactJacInjector* m_jacInjectors[3];
};

class hknpCdPairStream : public hkBlockStream<hkUint64>
{
};

class hknpCdPairWriter : public hkBlockStream<hkUint64>::Writer
{
};

class hknpCollisionCacheWriter : public hkBlockStream<hknpCollisionCache>::Writer
{
};

class hknpCollisionCacheConsumer : public hkBlockStreamBase::Consumer
{
};

class hknpCollideTimers
{
public:
    hkUint8 m_timers[0x420];
};

class hknpCollidePipeline
{
public:
    static void mergeAndCollide2Streams(const hknpSimulationThreadContext& tl, const hknpInternalCollideSharedData& sharedData,
        int cellIndex, hknpCollisionCacheConsumer& cacheConsumer, hknpCollisionCacheStream& childCacheStream,
        hknpCollisionCacheStream* childCacheStreamB, hknpCollisionCacheConsumer* cacheConsumer2,
        hknpCollisionCacheStream* childCacheStream2, hknpCollisionCacheStream* childCacheStream2B,
        hknpCollisionCacheWriter& cacheWriter, hknpCollisionCacheWriter& childCacheWriter,
        hknpCollisionCacheWriter* inactiveCacheWriter, hknpCollisionCacheWriter* inactiveChildCacheWriter,
        hknpCollisionCacheWriter* crossGridCacheWriter, hknpCollisionCacheWriter* crossGridChildCacheWriter,
        hknpCdPairWriter& activePairWriter, hknpCsContactJacInjector* __restrict movingJacInjector,
        hknpCsContactJacInjector* __restrict fixedJacInjector, hknpCsContactJacInjector* __restrict crossGridJacInjector,
        hknpCollideTimers* __restrict timers);
};

// src: PC_PDB_2019 0x141776590
void hknpSingleThreadedSimulation_collideInternal(const hknpSimulationThreadContext& threadContext, hknpCollisionCacheManager* cacheManager,
    hknpCdPairStream* activePairStreamOut, hkBlockStream<unsigned char>* movingJacStreamOut, hkBlockStream<unsigned char>* fixedJacStreamOut,
    hknpCsContactJacRange* movingJacRangeOut, hknpCsContactJacRange* fixedJacRangeOut)
{
    if (cacheManager->m_cacheStream.isEmpty() && cacheManager->m_newCacheStream.isEmpty())
    {
        return;
    }

    hknpWorld* world = threadContext.m_world;

    hknpCdPairWriter activePairWriter;
    activePairWriter.setToEndOfStream(threadContext.m_tempAllocator, activePairStreamOut);

    hknpCollisionCacheStream updateCacheStream;
    updateCacheStream.initBlockStream(threadContext.m_heapAllocator);
    hknpCollisionCacheWriter cacheWriter;
    cacheWriter.setToStartOfStream(threadContext.m_heapAllocator, &updateCacheStream);

    hknpCollisionCacheStream updatedChildCacheStream;
    updatedChildCacheStream.initBlockStream(threadContext.m_heapAllocator);
    hknpCollisionCacheStream inactiveCacheStream;
    inactiveCacheStream.initBlockStream(threadContext.m_heapAllocator);
    hknpCollisionCacheStream inactiveChildCacheStream;
    inactiveChildCacheStream.initBlockStream(threadContext.m_heapAllocator);

    hknpInternalCollideSharedData collideSharedData(world);

    hknpCollisionCacheConsumer cacheConsumer;
    cacheConsumer.setToStartOfStream(threadContext.m_heapAllocator, &cacheManager->m_cacheStream);
    hknpCollisionCacheConsumer cacheConsumer2;
    cacheConsumer2.setToStartOfStream(threadContext.m_heapAllocator, &cacheManager->m_newCacheStream);

    hknpCsContactJacWriter jacMovingWriter;
    jacMovingWriter.setToEndOfStream(threadContext.m_jacobianAllocator, movingJacStreamOut);
    hknpCsContactJacWriter fixedJacWriter;
    fixedJacWriter.setToEndOfStream(threadContext.m_jacobianAllocator, fixedJacStreamOut);

    hknpCsContactJacWriter* writers[] = { &jacMovingWriter, &fixedJacWriter };
    threadContext.m_modifierManager->m_contactSolver->setupInjectors(threadContext.m_jacInjectors, writers, 2);

    hknpCollisionCacheWriter inactiveCacheWriter;
    inactiveCacheWriter.setToStartOfStream(threadContext.m_heapAllocator, &inactiveCacheStream);
    hknpCollisionCacheWriter inactiveChildCacheWriter;
    inactiveChildCacheWriter.setToStartOfStream(threadContext.m_heapAllocator, &inactiveChildCacheStream);
    hknpCollisionCacheWriter childCacheWriter;
    childCacheWriter.setToStartOfStream(threadContext.m_heapAllocator, &updatedChildCacheStream);

    movingJacRangeOut->setStartPoint(&jacMovingWriter);
    jacMovingWriter.m_solveStateInfo.clear();
    fixedJacRangeOut->setStartPoint(&fixedJacWriter);
    fixedJacWriter.m_solveStateInfo.clear();

    hknpCollideTimers collideTimers;
    hknpCollidePipeline::mergeAndCollide2Streams(threadContext, collideSharedData, 0, cacheConsumer,
        cacheManager->m_childCacheStream, 0, &cacheConsumer2, &cacheManager->m_newChildCacheStream, 0,
        cacheWriter, childCacheWriter, &inactiveCacheWriter, &inactiveChildCacheWriter, 0, 0,
        activePairWriter, threadContext.m_jacInjectors[0], threadContext.m_jacInjectors[1], 0, &collideTimers);

    threadContext.m_modifierManager->m_contactSolver->finalizeInjectors(threadContext.m_jacInjectors, 2);

    childCacheWriter.finalize();
    inactiveCacheWriter.finalize();
    inactiveChildCacheWriter.finalize();

    movingJacRangeOut->setEndPoint(&jacMovingWriter);
    movingJacRangeOut->m_solveStateInfo = jacMovingWriter.m_solveStateInfo;
    fixedJacRangeOut->setEndPoint(&fixedJacWriter);
    fixedJacRangeOut->m_solveStateInfo = fixedJacWriter.m_solveStateInfo;

    jacMovingWriter.finalize();
    fixedJacWriter.finalize();
    cacheWriter.finalize();
    activePairWriter.finalize();

    cacheManager->m_childCacheStream.clearAndAppend(threadContext.m_heapAllocator, &updatedChildCacheStream);
    updatedChildCacheStream.clear(threadContext.m_heapAllocator);
    cacheManager->m_cacheStream.clearAndAppend(threadContext.m_heapAllocator, &updateCacheStream);
    updateCacheStream.clear(threadContext.m_heapAllocator);

    cacheManager->m_newCacheStream.reset(threadContext.m_heapAllocator);
    cacheManager->m_newChildCacheStream.reset(threadContext.m_heapAllocator);

    hknpDeactivationManager* deactivationManager = threadContext.m_world->m_deactivationManager;
    if (deactivationManager->m_newlyDeactivatedIslands.getSize())
    {
        hknpCollisionCacheSorter::deactivateCache(threadContext, collideSharedData, inactiveCacheStream, inactiveChildCacheStream,
            deactivationManager->m_newlyDeactivatedIslands.begin(), deactivationManager->m_newlyDeactivatedIslands.getSize(),
            cacheManager->m_inactiveCacheStream, cacheManager->m_inactiveChildCacheStream);
    }

    inactiveChildCacheStream.clear(threadContext.m_heapAllocator);
    inactiveCacheStream.clear(threadContext.m_heapAllocator);
}
}   // namespace f4m_141776590
