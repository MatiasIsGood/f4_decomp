// src/f4staging/f4blk_141750000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141756030
namespace f4m_141756030 {
struct IslandEntry
{
    uint64_t value;
};

struct Manager
{
    uint8_t unknown000[0x18];
    void** table;
    uint8_t unknown020[0x38];
    uint16_t* indices;
    int32_t outerCount;
    uint8_t unknown064[0x4];
    IslandEntry* islands;
    int32_t innerCount;
};

bool FUN_141756030(Manager* object)
{
    int64_t outerCount = object->outerCount;
    int64_t outerIndex = 0;
    if (outerCount > 0)
    {
        int64_t innerCount = object->innerCount;
        do
        {
            int64_t innerIndex = 0;
            if (innerCount > 0)
            {
                uint16_t index = object->indices[outerIndex];
                void* target = object->table[index];
                IslandEntry* islands = object->islands;
                do
                {
                    if (islands->value == (uint64_t)target)
                        return true;
                    ++innerIndex;
                    ++islands;
                } while (innerIndex < innerCount);
            }
            ++outerIndex;
        } while (outerIndex < outerCount);
    }
    return false;
}
}   // namespace f4m_141756030

// @f4 0x1417565f0
namespace f4m_1417565f0 {
struct hknpBodyId {
  int m_value;
};
struct hknpBodyIdPair {
  hknpBodyId m_bodyA, m_bodyB;
};
class hkThreadLocalBlockStreamAllocator;
class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
};
class hkBlockStreamBase {
public:
  class Stream {
  public:
    void fixupConsumedBlocks(hkThreadLocalBlockStreamAllocator *__restrict);
  };
};
template <class T> class hkBlockStream : public hkBlockStreamBase::Stream {};
class hknpCollisionCacheStream : public hkBlockStreamBase::Stream {};
class hknpCollisionCacheRange {
  void *block;
  int start, count;
};
struct hknpEventDispatcher {
  struct Entry {
    unsigned short m_nextEntry, m_eventType;
    size_t m_signal;
  };
  char dispatchState[56];
  hkArray<Entry> m_entryPool;
  hkArray<unsigned short> m_bodyToEntryMap;
  bool hasActivationSignal(hknpBodyId id) const {
    if ((unsigned)id.m_value < (unsigned)m_bodyToEntryMap.getSize()) {
      unsigned short index = m_bodyToEntryMap[id.m_value];
      while (index != 0xffff) {
        const Entry &entry = m_entryPool[index];
        if (entry.m_eventType == 11)
          return (entry.m_signal & ~size_t(3)) != 0;
        index = entry.m_nextEntry;
      }
    }
    return false;
  }
};
struct hknpCollisionCacheManager {
  char streams[1792];
  hknpCollisionCacheStream m_inactiveChildCacheStream;
};
struct WorldReadAccess {
  hknpThreadSafetyCheck &owner;
  WorldReadAccess(hknpThreadSafetyCheck &check) : owner(check) {
    owner.acquireReadAccess();
  }
  ~WorldReadAccess() { owner.releaseReadAccess(); }
};
class hknpWorld {
public:
  char simulationState[496];
  hknpCollisionCacheManager *m_collisionCacheManager;
  char worldState[1608 - 504];
  hknpEventDispatcher *m_eventDispatcher;
  char eventState[1680 - 1616];
  hknpThreadSafetyCheck m_threadSafetyCheck;
  hknpEventDispatcher *getEventDispatcher() {
    WorldReadAccess access(m_threadSafetyCheck);
    return m_eventDispatcher;
  }
};
struct hknpBodyActivationEvent {
  unsigned short m_sizePaddedTo16;
  unsigned char m_filterBits, m_primaryType;
  unsigned short m_secondaryType;
  hknpBodyId m_bodyId;
  bool m_activated;
  hknpBodyActivationEvent(hknpBodyId id)
      : m_sizePaddedTo16(16), m_filterBits(0), m_primaryType(3),
        m_secondaryType(11), m_bodyId(id), m_activated(true) {}
};
class hkBlockStreamCommandWriter {
public:
  virtual ~hkBlockStreamCommandWriter();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void exec(const hknpBodyActivationEvent &);
};
class hknpSimulationThreadContext {
public:
  char collisionState[624];
  hkThreadLocalBlockStreamAllocator *m_tempAllocator, *m_heapAllocator;
  char commandState[928 - 640];
  hkBlockStreamCommandWriter *m_commandWriter;
};
extern void FUN_14176e300(hknpWorld *, void *);
extern void FUN_14176e450(hkThreadLocalBlockStreamAllocator *, void *, void *);
extern void FUN_1417587d0(const hknpSimulationThreadContext &,
                          const hknpCollisionCacheRange &,
                          hknpCollisionCacheStream *,
                          hknpCollisionCacheStream *,
                          hknpCollisionCacheStream *,
                          hkArray<hknpCollisionCacheRange> *);
class hknpDeactivationManager {
  hknpWorld *m_world;
  char islandState[144];
  hkArray<hknpBodyId> m_newActivatedBodyIds;
  hkArray<hknpBodyIdPair> m_activatedBodyPairsWithoutCache;
  hkArray<hknpCollisionCacheRange> m_newActivatedCacheRanges;

public:
  void moveActivatedCaches(const hknpSimulationThreadContext &,
                           hknpCollisionCacheStream *,
                           hknpCollisionCacheStream *,
                           hkBlockStream<hknpBodyIdPair> *,
                           hkArray<hknpCollisionCacheRange> *);
};
// src: PC_PDB_2019 0x1417565f0
void hknpDeactivationManager::moveActivatedCaches(
    const hknpSimulationThreadContext &tl,
    hknpCollisionCacheStream *activatedCacheStreamOut,
    hknpCollisionCacheStream *activatedChildCacheStreamOut,
    hkBlockStream<hknpBodyIdPair> *activatedBodyPairStreamOut,
    hkArray<hknpCollisionCacheRange> *activatedCacheRangesOut) {
  if (m_newActivatedBodyIds.getSize()) {
    hknpBodyId global = {0};
    bool all = m_world->getEventDispatcher()->hasActivationSignal(global);
    int count = m_newActivatedBodyIds.getSize();
    for (int i = 0; i < count; ++i) {
      if (all || m_world->getEventDispatcher()->hasActivationSignal(
                     m_newActivatedBodyIds[i])) {
        hknpBodyActivationEvent event(m_newActivatedBodyIds[i]);
        tl.m_commandWriter->exec(event);
      }
    }
    m_newActivatedBodyIds.clear();
  }
  FUN_14176e300(m_world, &m_activatedBodyPairsWithoutCache);
  if (m_activatedBodyPairsWithoutCache.getSize()) {
    FUN_14176e450(tl.m_tempAllocator, &m_activatedBodyPairsWithoutCache,
                  activatedBodyPairStreamOut);
    m_activatedBodyPairsWithoutCache.clear();
  }
  int count = m_newActivatedCacheRanges.getSize();
  for (int i = 0; i < count; ++i)
    FUN_1417587d0(tl, m_newActivatedCacheRanges[i],
                  &m_world->m_collisionCacheManager->m_inactiveChildCacheStream,
                  activatedCacheStreamOut, activatedChildCacheStreamOut,
                  activatedCacheRangesOut);
  m_newActivatedCacheRanges.clear();
  m_world->m_collisionCacheManager->m_inactiveChildCacheStream
      .fixupConsumedBlocks(tl.m_heapAllocator);
}
}   // namespace f4m_1417565f0

// @f4 0x141756870
namespace f4m_141756870 {
// hknpDeactivationManager::garbageCollectInactiveCaches: compacts the collision caches of the inactive islands. When
// enough garbage has built up (or when forced), it walks the inactive islands, copies each island's caches and child
// caches to the end of the two inactive streams (or moves an island's exclusive ranges there), then frees the blocks
// in front of the first island that still holds caches, or resets a stream that holds none.
// src: PC_PDB_2019 0x141756870 (function name, parameter and local names)
// src: PDB 1.10.155 (hknp class, member and method names, layouts)

class hkThreadLocalBlockStreamAllocator;
class hkBlockStreamAllocator;

// src: Havok 2014.1.0 SDK, Common/Base/Container/BlockStream/hkBlockStreamBaseBlock.h, hkBlockStreamBaseStream.h,
// hkBlockStreamBaseIterators.h, hkBlockStreamBaseRange.h and their .inl files
namespace hkBlockStreamBase
{
    class Stream;
    class Range;

    struct Block
    {
    public:
        enum
        {
            BLOCK_TOTAL_SIZE = 1024 * 4,
            BLOCK_HEADER_SIZE = 32,
            BLOCK_DATA_SIZE = BLOCK_TOTAL_SIZE - BLOCK_HEADER_SIZE,
            BLOCK_ALIGNMENT = 128,
        };

        typedef hkUint16 CountType;

        __forceinline void* begin();

    protected:
        hkUint32 m_numElementsAndBytesUsed;

    public:
        int m_blockIndexInStream;
        Block* m_next;
        hkBlockStreamAllocator* m_allocator;
        Stream* m_blockStream;
        hkUint8 m_data[BLOCK_DATA_SIZE];
    };

    class Stream
    {
    public:
        typedef hkThreadLocalBlockStreamAllocator Allocator;

        friend class Reader;
        friend class Writer;
        friend class Range;

        enum { INPLACE_PBLOCK_STORAGE = 24 };

    public:
        void reset(Allocator* __restrict tlAllocator);
        void freeAllBlocksBeforeRange(Allocator* __restrict tlAllocator, const Range* range);
        void moveExclusiveRangeToBack(Allocator* __restrict tlAllocator, const Range* rangeInOut);

        __forceinline int getTotalNumElems() const;

    protected:
        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        Stream* m_blockStreamPpu;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;

    private:
        hkInplaceArrayAligned16<Block*, INPLACE_PBLOCK_STORAGE> m_blocks;
    };

    class Reader
    {
    public:
        __forceinline Reader();
        __forceinline ~Reader();

        void setToRange(const Range* range);

    protected:
        __forceinline const void* advanceAndAccessNext(int thisElemSize);
        __forceinline const void* access();
        const void* advanceToNewBlock();

    protected:
        friend class Range;

        const Block* m_currentBlock;
        const char* m_currentByteLocation;
        int m_numElementsToReadInOtherBlocks;
        int m_numElementsToReadInThisBlock;
    };

    class Writer
    {
    public:
        friend class Range;

    public:
        __forceinline Writer();
        __forceinline ~Writer();

        void setToEndOfStream(Stream::Allocator* allocator, Stream* blockStreamPpu);

        __forceinline void advance(int numBytes);

        void finalize();

    public:
        __forceinline void* reserveBytes(int numBytes);

    protected:
        void* allocateAndAccessNewBlock();

    public:
        Stream* m_blockStream;

    protected:
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
        Stream::Allocator* m_tlAllocator;
        hkBool m_finalized;
        int m_accessSize;
    };

    class Range
    {
    public:
        __forceinline int getNumElements() const { return m_numElements; }
        __forceinline bool isEmpty() const;
        __forceinline void setStartPoint(const Writer* __restrict writer);
        void setEndPoint(const Writer* __restrict it);

    public:
        Block* m_startBlock;
        Block::CountType m_startByteLocation;
        Block::CountType m_startBlockNumElements;
        int m_numElements;
    };

    __forceinline void* Block::begin()
    {
        return m_data;
    }

    __forceinline int Stream::getTotalNumElems() const
    {
        return m_numTotalElements;
    }

    __forceinline Reader::Reader() {}
    __forceinline Reader::~Reader() {}

    __forceinline const void* Reader::advanceAndAccessNext(int thisElemSize)
    {
        m_numElementsToReadInThisBlock = m_numElementsToReadInThisBlock - 1;
        if (m_numElementsToReadInThisBlock > 0)
        {
            const char* nextLocation = hkAddByteOffsetConst((const char*)m_currentByteLocation, thisElemSize);
            m_currentByteLocation = nextLocation;
            return (const void*)nextLocation;
        }
        else
        {
            const void* data = advanceToNewBlock();
            return data;
        }
    }

    __forceinline const void* Reader::access()
    {
        return (const void*)m_currentByteLocation;
    }

    __forceinline Writer::Writer()
    {
        m_blockStream = 0;
    }

    __forceinline Writer::~Writer() {}

    __forceinline void Writer::advance(int numBytes)
    {
        int nextLocation = m_currentByteLocation + numBytes;
        int numElements = m_currentBlockNumElems + 1;
        m_currentByteLocation = nextLocation;
        m_currentBlockNumElems = numElements;
    }

    __forceinline void* Writer::reserveBytes(int numBytes)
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

    __forceinline bool Range::isEmpty() const
    {
        return m_numElements == 0;
    }

    __forceinline void Range::setStartPoint(const Writer* __restrict writer)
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
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/BlockStream/hkBlockStream.h and .inl
template <typename T>
class hkBlockStream : public hkBlockStreamBase::Stream
{
public:
    class Writer : public hkBlockStreamBase::Writer
    {
    public:
        __forceinline T* reserve(int numBytes);
    };

    class Reader : public hkBlockStreamBase::Reader
    {
    public:
        __forceinline const T* advanceAndAccessNext(int thisElemSize);
        __forceinline const T* advanceAndAccessNext(const T* __restrict data);
        __forceinline const T* access();
    };
};

template <typename T>
__forceinline T* hkBlockStream<T>::Writer::reserve(int numBytes)
{
    return (T*)hkBlockStreamBase::Writer::reserveBytes(numBytes);
}

template <typename T>
__forceinline const T* hkBlockStream<T>::Reader::advanceAndAccessNext(int thisElemSize)
{
    return (const T*)hkBlockStreamBase::Reader::advanceAndAccessNext(thisElemSize);
}

template <typename T>
__forceinline const T* hkBlockStream<T>::Reader::access()
{
    return (T*)hkBlockStreamBase::Reader::access();
}

template <typename T>
__forceinline const T* hkBlockStream<T>::Reader::advanceAndAccessNext(const T* __restrict data)
{
    return advanceAndAccessNext(data->getSizeInBytes());
}

class hknpSimulationThreadContext;
class hknpCollisionCacheWriter;
class hknpCollisionCacheStream;
class hknpModifierSharedData;
class hknpInternalCollideSharedData;
class hknpCdBody;
class hknpCdBodyBase;
class hknpShape;
class hknpCsContactJacInjector;
class hknpJacobianConsumer;
struct hknpCollideTimers;

// src: PDB 1.10.155 (enumerators)
struct hknpCollisionCacheDestructReason
{
    enum Enum
    {
        AABBS_DONT_OVERLAP = 0,
        OBJECTS_TOO_FAR = 1,
        BODY_IS_INVALID = 2,
        SHAPE_TAG_CHANGED = 3,
        CACHE_DISABLED = 4,
        CACHE_DEACTIVATED = 5,
        CACHE_DELETED_BY_USER = 6,
        CACHE_DUPLICATED_ENTRY_FOUND = 7,
        BODY_MOTION_CHANGED = 8,
    };
};

// src: PDB 1.10.155 (members, getSizeInBytes, moveChildCachesWithoutConsuming and its parameters)
struct hknpCollisionCache
{
    int getSizeInBytes() const { return m_sizeDiv16 << 4; }
    void moveChildCachesWithoutConsuming(const hknpSimulationThreadContext& tl, hknpCollisionCacheWriter* childCacheWriter);

    hkUint8 unknown000[0x8];
    hkUint8 m_type;
    hkUint8 m_sizeDiv16;
    hkUint8 unknown00a[0x6];
};

// src: PDB 1.10.155 (base)
struct hknpCompositeCollisionCache : public hknpCollisionCache
{
    hkUint8 unknown010[0x40];
};

// src: PDB 1.10.155 (base)
class hknpCollisionCacheStream : public hkBlockStream<hknpCollisionCache>
{
};

// src: PDB 1.10.155 (base)
class hknpCollisionCacheWriter : public hkBlockStream<hknpCollisionCache>::Writer
{
};

// src: PDB 1.10.155 (base)
class hknpCollisionCacheReader : public hkBlockStream<hknpCollisionCache>::Reader
{
};

// src: PDB 1.10.155 (base)
class hknpCollisionCacheRange : public hkBlockStreamBase::Range
{
};

// src: PDB 1.10.155 (the destructor in slot 0, collide, destructCollisionCache, destructAndKillJacobian, member)
class hknpCollisionDetector
{
public:
    virtual ~hknpCollisionDetector();
    virtual void collide(const hknpSimulationThreadContext&, const hknpModifierSharedData&, hknpCdBody*, const hknpShape*, hknpCdBody*, const hknpShape*, hknpCollisionCache*, hknpCsContactJacInjector*);
    virtual void destructCollisionCache(const hknpSimulationThreadContext&, const hknpModifierSharedData&, hknpCollisionCache*, hknpCollisionCacheStream*, hknpCollisionCacheStream*, hknpCdBodyBase*, hknpCdBodyBase*, hknpCollisionCacheDestructReason::Enum) = 0;
    virtual void destructAndKillJacobian(const hknpSimulationThreadContext&, const hknpModifierSharedData&, hknpCollisionCache*, hknpCollisionCacheStream*, hknpCollisionCacheStream*, hknpCdBodyBase*, hknpCdBodyBase*, hknpCollisionCacheDestructReason::Enum) = 0;

    hkUint32 m_useChildCaches;
};

// src: PDB 1.10.155 (base, collideWithChildren, moveAndConsumeChildCachesZeroJacobianPointers,
// moveChildCachesWithoutConsuming)
class hknpCompositeCollisionDetector : public hknpCollisionDetector
{
public:
    virtual void collideWithChildren(const hknpSimulationThreadContext&, const hknpInternalCollideSharedData&, hknpCdBody*, const hknpShape*, hknpCdBody*, const hknpShape*, hknpCompositeCollisionCache*, hknpCollisionCacheStream*, hknpCollisionCacheStream*, hknpCollisionCacheWriter*, hknpJacobianConsumer*, hknpCsContactJacInjector*, hknpCollideTimers*) = 0;
    virtual void moveAndConsumeChildCachesZeroJacobianPointers(const hknpSimulationThreadContext&, hknpCompositeCollisionCache*, hknpCollisionCacheStream*, hknpCollisionCacheStream*, hknpCollisionCacheWriter*);
    virtual void moveChildCachesWithoutConsuming(const hknpSimulationThreadContext&, hknpCompositeCollisionCache*, hknpCollisionCacheWriter*);
};

// src: PDB 1.10.155 (member)
class hknpModifierManager
{
public:
    hkUint8 unknown000[0x5A8];
    hknpCollisionDetector* m_collisionDetectors[8];
    hkUint8 unknown5e8[0x30];
};

// src: PDB 1.10.155 (members)
class hknpSimulationThreadContext
{
public:
    hkUint8 unknown000[0x30];
    hkPadSpu<hknpModifierManager*> m_modifierManager;
    hkUint8 unknown038[0x240];
    hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_heapAllocator;
    hkUint8 unknown280[0x160];
};

inline void hknpCollisionCache::moveChildCachesWithoutConsuming(const hknpSimulationThreadContext& tl, hknpCollisionCacheWriter* childCacheWriter)
{
    hknpCollisionDetector* detector = tl.m_modifierManager->m_collisionDetectors[m_type];
    if (detector->m_useChildCaches)
    {
        static_cast<hknpCompositeCollisionDetector*>(detector)->moveChildCachesWithoutConsuming(tl, static_cast<hknpCompositeCollisionCache*>(this), childCacheWriter);
    }
}

// src: PDB 1.10.155 (the discriminant); the handle's own name is the one the Havok 2014.1.0 SDK's HK_DECLARE_HANDLE
// (Common/Base/Types/hkHandle.h) gives a handle with that discriminant, written as the macro expands
struct hknpIslandIdDiscriminant {};
typedef hkHandle<hkUint16, 0xFFFF, hknpIslandIdDiscriminant> hknpIslandId;

// src: PDB 1.10.155 (members)
class hknpDeactivatedIsland
{
public:
    hknpCollisionCacheRange m_inactiveCaches;
    hknpCollisionCacheRange m_inactiveChildCaches;
    hkUint8 unknown020[0x36];
    hkUint16 m_garbageIndex;
    hkBool m_useExclusiveCacheRanges;
    hkUint8 unknown059[0x7];
};

// src: PDB 1.10.155 (members)
class hknpDeactivationManager
{
public:
    void garbageCollectInactiveCaches(const hknpSimulationThreadContext& tl, hknpCollisionCacheStream* inactiveStreamInOut, hknpCollisionCacheStream* inactiveChildStreamInOut, bool forceGarbageCollection);

    hkUint8 unknown000[0x18];
    hkArray<hknpDeactivatedIsland*> m_deactivatedIslands;
    hkUint8 unknown028[0x50];
    hkArray<hknpIslandId> m_inactiveIslands;
    int m_totalGarbage;
    int m_garbageIterator;
    int m_garbageIteratorEnd;
    hkUint8 unknown094[0x34];
};

// src: PC_PDB_2019 0x141756870
void hknpDeactivationManager::garbageCollectInactiveCaches(const hknpSimulationThreadContext& tl, hknpCollisionCacheStream* inactiveStreamInOut, hknpCollisionCacheStream* inactiveChildStreamInOut, bool forceGarbageCollection)
{
    int numCachesCopied = 0;

    if (m_garbageIterator == -1)
    {
        // Start a new pass only with at least 64 garbage caches, making up at least a tenth of the stream.
        if (m_totalGarbage < 64 && !forceGarbageCollection)
        {
            return;
        }
        if (m_totalGarbage * 100 < inactiveStreamInOut->getTotalNumElems() * 10 && !forceGarbageCollection)
        {
            return;
        }
        m_totalGarbage = 0;
        m_garbageIterator = 0;
        m_garbageIteratorEnd = m_inactiveIslands.getSize();
    }

    if (m_garbageIterator >= m_garbageIteratorEnd)
    {
        // The pass is done: drop the islands it visited from the front of the list.
        m_garbageIterator = -1;
        if (m_garbageIteratorEnd > 0)
        {
            m_inactiveIslands.removeAtAndCopy(0, m_garbageIteratorEnd);
            m_garbageIteratorEnd = 0;
        }
        return;
    }

    hknpCollisionCacheWriter dstWriter;
    dstWriter.setToEndOfStream(tl.m_heapAllocator, inactiveStreamInOut);
    hknpCollisionCacheWriter dstChildWriter;
    dstChildWriter.setToEndOfStream(tl.m_heapAllocator, inactiveChildStreamInOut);

    while (m_garbageIterator < m_garbageIteratorEnd)
    {
        // Copy at most 16 caches per call, unless forced.
        if (!forceGarbageCollection && numCachesCopied >= 16)
        {
            break;
        }

        hknpIslandId islandId = m_inactiveIslands[m_garbageIterator++];
        if (!islandId.isValid())
        {
            continue;
        }

        hknpDeactivatedIsland* island = m_deactivatedIslands[islandId.value()];
        if (island->m_useExclusiveCacheRanges)
        {
            dstWriter.finalize();
            dstChildWriter.finalize();
            inactiveStreamInOut->moveExclusiveRangeToBack(tl.m_heapAllocator, &island->m_inactiveCaches);
            inactiveChildStreamInOut->moveExclusiveRangeToBack(tl.m_heapAllocator, &island->m_inactiveChildCaches);
            dstWriter.setToEndOfStream(tl.m_heapAllocator, inactiveStreamInOut);
            dstChildWriter.setToEndOfStream(tl.m_heapAllocator, inactiveChildStreamInOut);
        }
        else
        {
            hknpCollisionCacheReader srcReader;
            srcReader.setToRange(&island->m_inactiveCaches);

            island->m_inactiveCaches.setStartPoint(&dstWriter);
            island->m_inactiveChildCaches.setStartPoint(&dstChildWriter);

            for (const hknpCollisionCache* src = srcReader.access(); src; src = srcReader.advanceAndAccessNext(src))
            {
                const int size = src->getSizeInBytes();
                hknpCollisionCache* dst = dstWriter.reserve(size);
                hkString::memCpy16NonEmpty(dst, src, size >> 4);
                dst->moveChildCachesWithoutConsuming(tl, &dstChildWriter);
                dstWriter.advance(size);
            }

            island->m_inactiveCaches.setEndPoint(&dstWriter);
            island->m_inactiveChildCaches.setEndPoint(&dstChildWriter);
        }

        island->m_garbageIndex = hkUint16(m_inactiveIslands.getSize() - m_garbageIteratorEnd);
        m_inactiveIslands.pushBack(islandId);
        numCachesCopied += island->m_inactiveCaches.getNumElements() + island->m_inactiveChildCaches.getNumElements();
    }

    dstWriter.finalize();
    dstChildWriter.finalize();

    // Free the blocks in front of the first island still holding caches; a stream with none left is reset.
    bool freedCaches = false;
    bool freedChildCaches = false;
    for (int i = m_garbageIterator; i < m_inactiveIslands.getSize(); i++)
    {
        hknpIslandId islandId = m_inactiveIslands[i];
        if (!islandId.isValid())
        {
            continue;
        }

        hknpDeactivatedIsland* island = m_deactivatedIslands[islandId.value()];
        if (!freedCaches && !island->m_inactiveCaches.isEmpty())
        {
            inactiveStreamInOut->freeAllBlocksBeforeRange(tl.m_heapAllocator, &island->m_inactiveCaches);
            freedCaches = true;
            if (freedChildCaches)
            {
                break;
            }
        }
        if (!freedChildCaches && !island->m_inactiveChildCaches.isEmpty())
        {
            inactiveChildStreamInOut->freeAllBlocksBeforeRange(tl.m_heapAllocator, &island->m_inactiveChildCaches);
            freedChildCaches = true;
            if (freedCaches)
            {
                break;
            }
        }
    }

    if (!freedCaches)
    {
        inactiveStreamInOut->reset(tl.m_heapAllocator);
    }
    if (!freedChildCaches)
    {
        inactiveChildStreamInOut->reset(tl.m_heapAllocator);
    }
}
}   // namespace f4m_141756870

// @f4 0x141756d60
namespace f4m_141756d60 {
class hknpCollisionCacheStream;
class hknpSimulationThreadContext;

struct hknpDeactivationManager;

struct hknpDeactivationManager
{
    // src: PC_PDB_2019 0x141756870
    void garbageCollectInactiveCaches(const hknpSimulationThreadContext&, hknpCollisionCacheStream*, hknpCollisionCacheStream*, bool);

    void garbageCollectAllInactiveCaches(const hknpSimulationThreadContext&, hknpCollisionCacheStream*, hknpCollisionCacheStream*);

    uint8_t unknown000[0x8c];
    int m_garbageIterator;
};

// src: PC_PDB_2019 0x141756d60 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names)
void hknpDeactivationManager::garbageCollectAllInactiveCaches(const hknpSimulationThreadContext& tl, hknpCollisionCacheStream* inactiveStreamInOut, hknpCollisionCacheStream* inactiveChildStreamInOut)
{
    int value;

    value = this->m_garbageIterator;
    while (value != -1)
    {
        garbageCollectInactiveCaches(tl, inactiveStreamInOut, inactiveChildStreamInOut, true);
        value = this->m_garbageIterator;
    }
    garbageCollectInactiveCaches(tl, inactiveStreamInOut, inactiveChildStreamInOut, true);
}
}   // namespace f4m_141756d60
