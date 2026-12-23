// src/f4staging/f4blk_1418e0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418ed640
namespace f4m_1418ed640 {
class hkThreadLocalBlockStreamAllocator;

class hkBlockStreamBase
{
public:
    class Stream;

    struct Block
    {
        unsigned char m_header[32];
        unsigned char m_data[4064];
    };

    class Range
    {
    public:
        Block* m_startBlock;
        unsigned short m_startByteOffset;
        unsigned short m_startBlockCount;
        int m_count;
    };

    class Reader
    {
    public:
        void setToRange(const Range* range);

        const void* advance(int size)
        {
            if (--m_remaining > 0)
            {
                const unsigned char* next = reinterpret_cast<const unsigned char*>(
                    static_cast<ptrdiff_t>(size) + reinterpret_cast<ptrdiff_t>(m_current));
                m_current = next;
                return next;
            }
            return advanceToNewBlock();
        }

        const Block* m_block;
        const unsigned char* m_current;
        int m_remainingInRange;
        int m_remaining;

    protected:
        const void* advanceToNewBlock();
    };

    class Writer
    {
    public:
        Writer() : m_stream(0) {}
        void setToEndOfStream(hkThreadLocalBlockStreamAllocator* allocator, Stream* stream);
        void finalize();

        void* reserve(int size)
        {
            if (m_offset + size <= sizeofData)
                return m_block->m_data + m_offset;
            return allocateAndAccessNewBlock();
        }

        void advance(int size)
        {
            m_offset += size;
            ++m_count;
        }

    protected:
        void* allocateAndAccessNewBlock();

    private:
        enum { sizeofData = 4064 };
        Stream* m_stream;
        Block* m_block;
        int m_offset;
        int m_count;
        hkThreadLocalBlockStreamAllocator* m_allocator;
    };
};

class hkBlockStreamBase::Stream {};
class hknpCollisionCacheStream : public hkBlockStreamBase::Stream {};

class hknpSimulationThreadContext
{
public:
    unsigned char m_context[0x278];
    hkThreadLocalBlockStreamAllocator* m_blockAllocator;
};

template <class T>
class hknpGrid
{
public:
    T* m_entries;
    int m_size;
};

struct CollisionCacheHeader
{
    unsigned int m_bodyIdA;
    unsigned int m_bodyIdB;
    unsigned char m_type;
    unsigned char m_sizeInQuads;
};

class hknpCollisionCacheSorter
{
public:
    static void mergeCacheRanges(const hknpSimulationThreadContext& context,
        hknpGrid<hkBlockStreamBase::Range>& ranges, hknpCollisionCacheStream& stream);
};

static void copyCacheQuads(void* destination, const void* source, int count)
{
    const __m128* input = static_cast<const __m128*>(source);
    __m128* output = static_cast<__m128*>(destination);
    do
    {
        *output++ = *input++;
    } while (--count > 0);
}

// src: PC_PDB_2019 0x1418ed640
void hknpCollisionCacheSorter::mergeCacheRanges(const hknpSimulationThreadContext& context,
    hknpGrid<hkBlockStreamBase::Range>& ranges, hknpCollisionCacheStream& stream)
{
    hkBlockStreamBase::Writer writer;
    writer.setToEndOfStream(context.m_blockAllocator, &stream);
    for (int i = 0; i < ranges.m_size; ++i)
    {
        const hkBlockStreamBase::Range& range = ranges.m_entries[i];
        if (range.m_count == 0)
            continue;

        hkBlockStreamBase::Reader reader;
        reader.setToRange(&range);
        const CollisionCacheHeader* cache = reinterpret_cast<const CollisionCacheHeader*>(reader.m_current);
        while (cache)
        {
            const int size = cache->m_sizeInQuads << 4;
            void* destination = writer.reserve(size);
            copyCacheQuads(destination, cache, size >> 4);
            writer.advance(size);
            cache = static_cast<const CollisionCacheHeader*>(reader.advance(cache->m_sizeInQuads << 4));
        }
    }
    writer.finalize();
}
}   // namespace f4m_1418ed640

// @f4 0x1418edc40
namespace f4m_1418edc40 {
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
struct hknpBodyIdPair {
  hknpBodyId m_bodyA, m_bodyB;
};
struct CacheInfo {
  int m_linkIndex;
  hknpBodyIdPair m_bodyPair;
  const void *m_data;
  struct CompareLinks {};
  struct CompareBodyIds {};
};
extern void FUN_1418ee560(CacheInfo *, int, int, CacheInfo::CompareLinks);
extern void FUN_1418ee3e0(CacheInfo *, int, int, CacheInfo::CompareBodyIds);

namespace hkAlgorithm {
template <class Compare>
inline void quickSort(CacheInfo *data, int count, Compare comp);
template <>
inline void quickSort(CacheInfo *data, int count,
                      CacheInfo::CompareLinks comp) {
  if (count > 1)
    FUN_1418ee560(data, 0, count - 1, comp);
}
template <>
inline void quickSort(CacheInfo *data, int count,
                      CacheInfo::CompareBodyIds comp) {
  if (count > 1)
    FUN_1418ee3e0(data, 0, count - 1, comp);
}

} // namespace hkAlgorithm

// src: PC_PDB_2019 0x1418edc40
void hknpCacheSorter_sortCachesByLinkAndBodyId(CacheInfo *__restrict data,
                                               int numData, int maxKey) {
  if (numData < 50) {
    hkAlgorithm::quickSort(data, numData, CacheInfo::CompareLinks());
    return;
  }
  int *offsets = hkAllocateStack<int>(maxKey);
  CacheInfo *__restrict temp = hkAllocateStack<CacheInfo>(numData);
  for (int i = 0; i < maxKey; ++i)
    offsets[i] = 0;
  for (int i = 0; i < numData; ++i) {
    ++offsets[data[i].m_linkIndex];
    temp[i] = data[i];
  }
  int total = 0;
  for (int i = 0; i < maxKey; ++i) {
    int count = offsets[i];
    offsets[i] = total;
    total += count;
  }
  for (int i = 0; i < numData; ++i)
    data[offsets[temp[i].m_linkIndex]++] = temp[i];
  int start = 0;
  for (int i = 0; i < maxKey; ++i) {
    int end = offsets[i];
    int n = end - start;
    if (n)
      hkAlgorithm::quickSort(data + start, n, CacheInfo::CompareBodyIds());
    start = end;
  }
  hkDeallocateStack(temp, numData);
  hkDeallocateStack(offsets, maxKey);
}
}   // namespace f4m_1418edc40

// @f4 0x1418eded0
namespace f4m_1418eded0 {
class hkThreadLocalBlockStreamAllocator;
class hknpModifierSharedData;
struct hknpCollisionCache;

// src: PC_PDB_2019 callee symbols
class hkBlockStreamBase
{
public:
    struct Block;
    class Stream
    {
    public:
        hkThreadLocalBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
    };

    class Writer
    {
    public:
        Writer() : m_stream(0) {}

        void setToEndOfStream(hkThreadLocalBlockStreamAllocator* allocator, Stream* stream);
        void finalize();

        void advanceToNewBlock()
        {
            if (m_currentByteOffset != 0) {
                m_currentByteOffset = BLOCK_DATA_SIZE;
                allocateAndAccessNewBlock();
            }
        }

        Stream* m_stream;
        Block* m_currentBlock;
        int m_currentByteOffset;
        int m_currentBlockNumElements;
        hkThreadLocalBlockStreamAllocator* m_allocator;
        Block* m_previousBlock;

    protected:
        void* allocateAndAccessNewBlock();

    private:
        enum { BLOCK_DATA_SIZE = 4096 - 32 };
    };

    class Range
    {
    public:
        void setStartPoint(const Writer* __restrict writer)
        {
            int totalElements = writer->m_stream->m_numTotalElements;
            const hkUint16 byteLocation = static_cast<hkUint16>(writer->m_currentByteOffset);
            const hkUint16 elementIndex = static_cast<hkUint16>(writer->m_currentBlockNumElements);
            Block* block = writer->m_currentBlock;
            const int startCount = -totalElements - writer->m_currentBlockNumElements;
            m_startBlock = block;
            m_startByteLocation = byteLocation;
            m_startBlockElementIndex = elementIndex;
            m_numElements = startCount;
        }

        void setStartPointExclusive(Writer* __restrict writer)
        {
            writer->advanceToNewBlock();
            setStartPoint(writer);
        }

        void setEndPoint(const Writer* __restrict writer);

        void setEndPointExclusive(Writer* __restrict writer)
        {
            writer->advanceToNewBlock();
            setEndPoint(writer);
        }

        Block* m_startBlock;
        hkUint16 m_startByteLocation;
        hkUint16 m_startBlockElementIndex;
        int m_numElements;
    };
};

class hknpCollisionCacheStream : public hkBlockStreamBase::Stream
{
};

class hknpCollisionCacheWriter : public hkBlockStreamBase::Writer
{
};

// src: reasoned names for the fields used when deactivating collision caches
struct hknpBodyIdPair;

class hknpDeactivatedIsland
{
public:
    hkBlockStreamBase::Range m_collisionCaches;
    hkBlockStreamBase::Range m_childCollisionCaches;
    hkArray<hkUint32> m_bodyIds;
    hkArray<hkUint32> m_activationInfo;
    hkArray<hknpBodyIdPair> m_deletedCachePairs;
    hkUint16 m_islandId;
    hkUint16 m_unknown052;
    hkUint32 m_unknown054;
    hkBool m_useExclusiveCacheBlocks;
};

class hknpWorld
{
public:
    hkUint64 m_unknown000;
    hkUint64 m_unknown008;
    hkUint64 m_unknown010;
    hkUint64 m_unknown018;
    hkUint64 m_unknown020;
    hkUint64 m_unknown028;
    hkUint64 m_unknown030;
    hkUint64 m_unknown038;
    hkUint64 m_unknown040;
    hkUint64 m_unknown048;
    hkUint64 m_unknown050;
    hkUint64 m_unknown058;
    hkUint64 m_unknown060;
    hkUint64 m_unknown068;
    hkUint64 m_unknown070;
    hkUint64 m_unknown078;
    hkUint64 m_unknown080;
    hkUint64 m_unknown088;
    hkUint64 m_unknown090;
    hkUint64 m_unknown098;
    hkUint64 m_unknown0a0;
    hkUint64 m_unknown0a8;
    hkUint64 m_unknown0b0;
    hkUint64 m_unknown0b8;
    hkUint64 m_unknown0c0;
    hkUint64 m_unknown0c8;
    hkUint64 m_unknown0d0;
    hkUint64 m_unknown0d8;
    hkUint64 m_unknown0e0;
    hkUint64 m_unknown0e8;
    hkUint64 m_unknown0f0;
    hkUint64 m_unknown0f8;
    hkUint64 m_unknown100;
    hkUint64 m_unknown108;
    hkUint64 m_unknown110;
    hkUint64 m_unknown118;
    hkUint64 m_unknown120;
    hkUint64 m_unknown128;
    hkUint64 m_unknown130;
    hkUint64 m_unknown138;
    hkUint64 m_unknown140;
    hkUint64 m_unknown148;
    hkUint64 m_unknown150;
    hkUint64 m_unknown158;
    hkUint64 m_unknown160;
    hkUint64 m_unknown168;
    hkUint64 m_unknown170;
    hkUint64 m_unknown178;
    hkUint64 m_unknown180;
    hkUint64 m_unknown188;
    hkUint64 m_unknown190;
    hkUint64 m_unknown198;
    hkUint64 m_unknown1a0;
    hkUint64 m_unknown1a8;
    hkUint64 m_unknown1b0;
    hkUint64 m_unknown1b8;
    hkUint64 m_unknown1c0;
    hkUint64 m_unknown1c8;
    hkUint64 m_unknown1d0;
    hkUint64 m_unknown1d8;
    hkUint64 m_unknown1e0;
    hkUint64 m_unknown1e8;
    hkUint64 m_unknown1f0;
    hkUint64 m_unknown1f8;
    hkUint64 m_unknown200;
    hkUint64 m_unknown208;
    hkUint64 m_unknown210;
    hkUint64 m_unknown218;
    hkUint64 m_unknown220;
    hkUint64 m_unknown228;
    hkUint64 m_unknown230;
    hkUint64 m_unknown238;
    hkUint64 m_unknown240;
    hkUint64 m_unknown248;
    hkUint64 m_unknown250;
    hkUint64 m_unknown258;
    hkUint64 m_unknown260;
    hkUint64 m_unknown268;
    hkUint64 m_unknown270;
    hkUint64 m_unknown278;
    hkUint64 m_unknown280;
    hkUint64 m_unknown288;
    hkUint64 m_unknown290;
    hkUint64 m_unknown298;
    hkUint64 m_unknown2a0;
    hkUint64 m_unknown2a8;
    hkUint64 m_unknown2b0;
    hkUint64 m_unknown2b8;
    hkUint64 m_unknown2c0;
    hkUint64 m_unknown2c8;
    hkUint64 m_unknown2d0;
    hkUint64 m_unknown2d8;
    hkUint64 m_unknown2e0;
    hkUint64 m_unknown2e8;
    hkUint64 m_unknown2f0;
    hkUint64 m_unknown2f8;
    hkUint64 m_unknown300;
    hkUint64 m_unknown308;
    hkUint64 m_unknown310;
    hkUint64 m_unknown318;
    hkUint64 m_unknown320;
    hkUint64 m_unknown328;
    hkUint64 m_unknown330;
    hkUint64 m_unknown338;
    hkUint64 m_unknown340;
    hkUint64 m_unknown348;
    hkUint64 m_unknown350;
    hkUint64 m_unknown358;
    hkUint64 m_unknown360;
    hkUint64 m_unknown368;
    hkUint64 m_unknown370;
    hkUint64 m_unknown378;
    hkUint64 m_unknown380;
    hkUint64 m_unknown388;
    hkUint64 m_unknown390;
    hkUint64 m_unknown398;
    hkUint64 m_unknown3a0;
    hkUint64 m_unknown3a8;
    hkUint64 m_unknown3b0;
    hkUint64 m_unknown3b8;
    hkUint64 m_unknown3c0;
    hkUint64 m_unknown3c8;
    hkUint64 m_unknown3d0;
    hkUint64 m_unknown3d8;
    hkUint64 m_unknown3e0;
    hkUint64 m_unknown3e8;
    hkUint64 m_unknown3f0;
    hkUint64 m_unknown3f8;
    hkUint64 m_unknown400;
    hkUint64 m_unknown408;
    hkUint64 m_unknown410;
    hkUint64 m_unknown418;
    hkUint64 m_unknown420;
    hkUint64 m_unknown428;
    hkUint64 m_unknown430;
    hkUint64 m_unknown438;
    hkUint64 m_unknown440;
    hkUint64 m_unknown448;
    hkUint64 m_unknown450;
    hkUint64 m_unknown458;
    hkUint64 m_unknown460;
    hkUint64 m_unknown468;
    hkUint64 m_unknown470;
    hkUint64 m_unknown478;
    hkUint64 m_unknown480;
    hkUint64 m_unknown488;
    hkUint64 m_unknown490;
    hkUint64 m_unknown498;
    hkUint64 m_unknown4a0;
    hkBool m_deleteCachesOnDeactivation;
};

class hknpSimulationThreadContext
{
public:
    hknpWorld* m_world;
    hkUint64 m_unknown008;
    hkUint64 m_unknown010;
    hkUint64 m_unknown018;
    hkUint64 m_unknown020;
    hkUint64 m_unknown028;
    hkUint64 m_unknown030;
    hkUint64 m_unknown038;
    hkUint64 m_unknown040;
    hkUint64 m_unknown048;
    hkUint64 m_unknown050;
    hkUint64 m_unknown058;
    hkUint64 m_unknown060;
    hkUint64 m_unknown068;
    hkUint64 m_unknown070;
    hkUint64 m_unknown078;
    hkUint64 m_unknown080;
    hkUint64 m_unknown088;
    hkUint64 m_unknown090;
    hkUint64 m_unknown098;
    hkUint64 m_unknown0a0;
    hkUint64 m_unknown0a8;
    hkUint64 m_unknown0b0;
    hkUint64 m_unknown0b8;
    hkUint64 m_unknown0c0;
    hkUint64 m_unknown0c8;
    hkUint64 m_unknown0d0;
    hkUint64 m_unknown0d8;
    hkUint64 m_unknown0e0;
    hkUint64 m_unknown0e8;
    hkUint64 m_unknown0f0;
    hkUint64 m_unknown0f8;
    hkUint64 m_unknown100;
    hkUint64 m_unknown108;
    hkUint64 m_unknown110;
    hkUint64 m_unknown118;
    hkUint64 m_unknown120;
    hkUint64 m_unknown128;
    hkUint64 m_unknown130;
    hkUint64 m_unknown138;
    hkUint64 m_unknown140;
    hkUint64 m_unknown148;
    hkUint64 m_unknown150;
    hkUint64 m_unknown158;
    hkUint64 m_unknown160;
    hkUint64 m_unknown168;
    hkUint64 m_unknown170;
    hkUint64 m_unknown178;
    hkUint64 m_unknown180;
    hkUint64 m_unknown188;
    hkUint64 m_unknown190;
    hkUint64 m_unknown198;
    hkUint64 m_unknown1a0;
    hkUint64 m_unknown1a8;
    hkUint64 m_unknown1b0;
    hkUint64 m_unknown1b8;
    hkUint64 m_unknown1c0;
    hkUint64 m_unknown1c8;
    hkUint64 m_unknown1d0;
    hkUint64 m_unknown1d8;
    hkUint64 m_unknown1e0;
    hkUint64 m_unknown1e8;
    hkUint64 m_unknown1f0;
    hkUint64 m_unknown1f8;
    hkUint64 m_unknown200;
    hkUint64 m_unknown208;
    hkUint64 m_unknown210;
    hkUint64 m_unknown218;
    hkUint64 m_unknown220;
    hkUint64 m_unknown228;
    hkUint64 m_unknown230;
    hkUint64 m_unknown238;
    hkUint64 m_unknown240;
    hkUint64 m_unknown248;
    hkUint64 m_unknown250;
    hkUint64 m_unknown258;
    hkUint64 m_unknown260;
    hkUint64 m_unknown268;
    hkUint64 m_unknown270;
    hkThreadLocalBlockStreamAllocator* m_heapAllocator;
};

class hknpDeactivationManager
{
public:
    static void deactivateCaches(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
                                 bool deleteCaches, const hknpCollisionCache* cache,
                                 hknpCollisionCacheStream& mergedChildCacheStream,
                                 hknpCollisionCacheWriter& writer, hknpCollisionCacheWriter& childWriter,
                                 hkArray<hknpBodyIdPair>& deletedCachePairs);
};

namespace
{
// src: PC_PDB_2019 quickSortRecursive specialization
struct CacheInfo
{
    hkUint32 m_islandId;
    hkUint32 m_unknown004;
    hkUint64 m_unknown008;
    const hknpCollisionCache* m_cache;
};

struct CacheInfoLess
{
    bool operator()(const CacheInfo& left, const CacheInfo& right) const
    {
        return left.m_islandId < right.m_islandId;
    }
};
}

extern "C" void FUN_1418ee560(CacheInfo* entries, int first, int last, CacheInfoLess less);

namespace hkAlgorithm
{
// src: reasoned wrapper for the recursive quicksort
inline void quickSort(CacheInfo* entries, int size, CacheInfoLess less)
{
    if (size > 1) {
        FUN_1418ee560(entries, 0, size - 1, less);
    }
}
}

// src: PC_PDB_2019 0x1418eded0
void hknpCacheSorter_sortAndCopyDeactivatedCaches(const hknpSimulationThreadContext& tl,
                                                 const hknpModifierSharedData& sharedData,
                                                 hkArray<CacheInfo>& cacheInfos,
                                                 hknpDeactivatedIsland** deactivatedIslands, int numIslands,
                                                 hknpCollisionCacheStream& mergedChildCacheStreamIn,
                                                 hknpCollisionCacheStream& inactiveCacheStreamOut,
                                                 hknpCollisionCacheStream& inactiveChildCacheStreamOut)
{
    hkAlgorithm::quickSort(cacheInfos.begin(), cacheInfos.getSize(), CacheInfoLess());

    hknpCollisionCacheWriter writer;
    writer.setToEndOfStream(tl.m_heapAllocator, &inactiveCacheStreamOut);
    hknpCollisionCacheWriter childWriter;
    childWriter.setToEndOfStream(tl.m_heapAllocator, &inactiveChildCacheStreamOut);

    int cacheIndex = 0;
    const int numCaches = cacheInfos.getSize();
    for (int islandIndex = 0; islandIndex < numIslands; ++islandIndex) {
        hknpDeactivatedIsland* island = deactivatedIslands[islandIndex];
        if (!island) {
            continue;
        }

        if (island->m_useExclusiveCacheBlocks) {
            island->m_collisionCaches.setStartPointExclusive(&writer);
            island->m_childCollisionCaches.setStartPointExclusive(&childWriter);
        } else {
            island->m_collisionCaches.setStartPoint(&writer);
            island->m_childCollisionCaches.setStartPoint(&childWriter);
        }

        while (cacheIndex < numCaches && cacheInfos[cacheIndex].m_islandId == island->m_islandId) {
            hknpDeactivationManager::deactivateCaches(tl, sharedData, static_cast<bool>(tl.m_world->m_deleteCachesOnDeactivation),
                                                      cacheInfos[cacheIndex].m_cache, mergedChildCacheStreamIn,
                                                      writer, childWriter, island->m_deletedCachePairs);
            ++cacheIndex;
        }

        if (island->m_useExclusiveCacheBlocks) {
            island->m_collisionCaches.setEndPointExclusive(&writer);
            island->m_childCollisionCaches.setEndPointExclusive(&childWriter);
        } else {
            island->m_collisionCaches.setEndPoint(&writer);
            island->m_childCollisionCaches.setEndPoint(&childWriter);
        }
    }

    childWriter.finalize();
    writer.finalize();
}
}   // namespace f4m_1418eded0
