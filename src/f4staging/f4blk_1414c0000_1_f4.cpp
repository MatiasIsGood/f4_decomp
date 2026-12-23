// src/f4staging/f4blk_1414c0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1414c11b0
namespace f4m_1414c11b0 {
class hknpThreadSafetyCheck {
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
    void acquireReadAccess();
    void releaseReadAccess();
};

class hkBlockStreamAllocator;
class hkThreadLocalBlockStreamAllocator;
class hkPrimaryCommandDispatcher;
class hknpCollisionCacheStream;
class hknpWorld;

struct hknpCommandGridCell {
    void* m_0;
    int m_8;
    int m_c;
    void* m_10;
    void* m_18;

    hknpCommandGridCell() : m_c(0), m_10(0) {}
};

class hknpCommandGrid {
public:
    hkArray<hknpCommandGridCell> m_cells;

    void init(int numCells) {
        m_cells.setSize(numCells);
        for (int i = 0; i < m_cells.getSize(); ++i) {
            hknpCommandGridCell& c = m_cells[i];
            c.m_0 = 0;
            c.m_c = 0;
            c.m_10 = 0;
        }
    }
};

class hknpSimulationThreadContext {
public:
    hkUint8 m_pad0[0x270];
    hkThreadLocalBlockStreamAllocator* m_alloc1; // +0x270
    hkThreadLocalBlockStreamAllocator* m_alloc2; // +0x278
    hkUint8 m_pad1[0x40];
    hkArray<void*> m_arr;                      // +0x2c0
    hkUint8 m_pad2[0x110];

    hknpSimulationThreadContext();
    void init(hknpWorld* world, hknpCommandGrid* grid, hkBlockStreamAllocator* alloc, int threadId, bool b1, bool b2);
    void dispatchCommands(hkPrimaryCommandDispatcher* dispatcher);
    void shutdownThreadContext(hkThreadLocalBlockStreamAllocator* a1, hkThreadLocalBlockStreamAllocator* a2);
};

class hknpDeactivationManager {
public:
    void garbageCollectAllInactiveCaches(const hknpSimulationThreadContext& ctx, hknpCollisionCacheStream* s1, hknpCollisionCacheStream* s2);
};

class hknpWorld {
public:
    hkUint8 m_pad0[0x158];
    hkBlockStreamAllocator* m_blockStreamAllocator; // +0x158
    hkUint8 m_pad1[0x90];
    hkUint8* m_cacheBase;                           // +0x1f0
    hkUint8 m_pad2[0x10];
    hkUint8 m_flag;                                 // +0x208
    hkUint8 m_pad3[0x297];
    hknpDeactivationManager* m_deactivationManager; // +0x4a0
    hkUint8 m_pad4[0x1e8];
    hknpThreadSafetyCheck m_threadSafetyCheck;      // +0x690

    void garbageCollectAllInactiveCaches();
};

struct hknpWriteAccessGuard {
    hknpThreadSafetyCheck* m_check;
    hknpWriteAccessGuard(hknpThreadSafetyCheck* c) : m_check(c) { m_check->acquireWriteAccess(); }
    ~hknpWriteAccessGuard() { m_check->releaseWriteAccess(); }
};

void hknpWorld::garbageCollectAllInactiveCaches() {
    hknpWriteAccessGuard guard(&m_threadSafetyCheck);
    m_threadSafetyCheck.acquireReadAccess();
    m_threadSafetyCheck.releaseReadAccess();
    hknpSimulationThreadContext ctx;
    hknpCommandGrid grid;
    grid.init(1);
    ctx.init(this, &grid, m_blockStreamAllocator, -1, true, m_flag != 0);
    m_deactivationManager->garbageCollectAllInactiveCaches(
        ctx,
        (hknpCollisionCacheStream*)(m_cacheBase + 0x600),
        (hknpCollisionCacheStream*)(m_cacheBase + 0x700));
    ctx.dispatchCommands(0);
    ctx.shutdownThreadContext(ctx.m_alloc1, ctx.m_alloc2);
}
}   // namespace f4m_1414c11b0

// @f4 0x1414c13e0
namespace f4m_1414c13e0 {
// src: PC_PDB_2019 0x1414c13e0
// PDB signature: hknpWorld::deleteAllCaches
// Bound symbol: ?deleteAllCaches@hknpWorld@@QEAAXXZ
// src: Havok 2014.1.0 hkBlockStreamBaseBlock.h/.inl, hkBlockStreamBaseStream.h/.inl,
//      hkBlockStreamBaseIterators.h/.inl, hkBlockStreamBaseRange.h/.inl,
//      hkBlockStream.h/.inl, hkThreadLocalBlockStreamAllocator.h, hkAabb16.h/.inl

class hkBlockStreamAllocator;
class hkPrimaryCommandDispatcher;
class hknpSpaceSplitter;

// src: Havok 2014.1.0 hkThreadLocalBlockStreamAllocator.h
class hkThreadLocalBlockStreamAllocator
{
public:
	__forceinline hkThreadLocalBlockStreamAllocator(hkBlockStreamAllocator* bsAllocator, int threadId)
		: m_blockStreamAllocator(bsAllocator), m_numFreeBlocks(0)
	{
		m_threadId = threadId;
	}

	__forceinline ~hkThreadLocalBlockStreamAllocator()
	{
		clear();
	}

	void clear();

	int m_threadId;
	int m_pad4;
	hkPadSpu<hkBlockStreamAllocator*> m_blockStreamAllocator;
	hkPadSpu<int> m_numFreeBlocks;
	int m_pad14;
	void* m_freeBlocks[8];
};

namespace hkBlockStreamBase
{
	class Stream;

	// src: Havok 2014.1.0 hkBlockStreamBaseBlock.h/.inl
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

		uint8_t m_header[BLOCK_HEADER_SIZE];
		uint8_t m_data[BLOCK_DATA_SIZE];
	};

	// src: Havok 2014.1.0 hkBlockStreamBaseStream.h/.inl
	class Stream
	{
	public:
		typedef hkThreadLocalBlockStreamAllocator Allocator;

		__forceinline Stream(Allocator* tlAllocator, bool zeroNewBlocks = false)
		{
			initBlockStream(tlAllocator, zeroNewBlocks);
		}

		__forceinline Stream() {}
		__forceinline ~Stream() {}

		void initBlockStream(Allocator* tlAllocator, bool zeroNewBlocks = false);
		void reset(Allocator* __restrict tlAllocator);
		void clear(Allocator* __restrict tlAllocator);

		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<Block*, 24> m_blocks;
	};

	// src: Havok 2014.1.0 hkBlockStreamBaseIterators.h/.inl
	class Writer
	{
	public:
		__forceinline void* reserveBytes(int numBytes)
		{
			int nextLocation = m_currentByteLocation + numBytes;
			if (nextLocation <= Block::BLOCK_DATA_SIZE)
			{
				return static_cast<char*>(m_currentBlock->begin()) + m_currentByteLocation;
			}
			else
			{
				return allocateAndAccessNewBlock();
			}
		}

		__forceinline void advance(int numBytes)
		{
			int nextLocation = m_currentByteLocation + numBytes;
			int numElements = m_currentBlockNumElems + 1;

			m_currentByteLocation = nextLocation;
			m_currentBlockNumElems = numElements;
		}

		hkPadSpu<Stream*> m_blockStream;
		hkPadSpu<Block*> m_currentBlock;
		hkPadSpu<int> m_currentByteLocation;
		hkPadSpu<int> m_currentBlockNumElems;

	protected:
		void* allocateAndAccessNewBlock();
	};

	// src: Havok 2014.1.0 hkBlockStreamBaseRange.h / hkBlockStreamBaseRange.inl
	class Range
	{
	public:
		__forceinline Range()
			: m_numElements(0)
		{
		}

		__forceinline void clearRange()
		{
			m_startBlock = 0;
			m_numElements = 0;
		}

		__forceinline bool isEmpty() const
		{
			return m_numElements == 0;
		}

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

		void setEndPoint(const Writer* __restrict writer);

		Block* m_startBlock;
		Block::CountType m_startByteLocation;
		Block::CountType m_startBlockNumElements;
		hkInt32 m_numElements;
	};

	class __declspec(align(16)) LinkedRange : public Range
	{
	public:
		__forceinline LinkedRange()
			: Range(), m_next(0)
		{
		}

		__forceinline void clearRange()
		{
			Range::clearRange();
			m_next = 0;
		}

		template <typename T>
		__forceinline void appendPersistentRange(T* range)
		{
			if (m_numElements == 0)
			{
				*((T*)this) = *range;
				return;
			}
			range->m_next = m_next;
			m_next = range;
		}

		LinkedRange* m_next;
	};
}

// src: Havok 2014.1.0 hkBlockStream.h/.inl
template <typename T>
class hkBlockStream : public hkBlockStreamBase::Stream
{
public:
	__forceinline hkBlockStream(Allocator* tlAllocator, bool zeroNewBlocks = false)
		: hkBlockStreamBase::Stream(tlAllocator, zeroNewBlocks)
	{
	}

	__forceinline hkBlockStream()
		: hkBlockStreamBase::Stream()
	{
	}

	__forceinline ~hkBlockStream()
	{
	}

	class Writer : public hkBlockStreamBase::Writer
	{
	public:
		template <typename T2>
		__forceinline T2* reserve()
		{
			return (T2*)hkBlockStreamBase::Writer::reserveBytes(sizeof(T2));
		}
	};
};

struct hknpBodyIdPair
{
	uint32_t m_a;
	uint32_t m_b;
};

struct hkCommand {};

class hknpCollisionCacheRange : public hkBlockStreamBase::Range
{
};

class hknpCollisionCacheStream : public hkBlockStreamBase::Stream
{
public:
	__forceinline hknpCollisionCacheStream(hkThreadLocalBlockStreamAllocator* alloc)
		: hkBlockStreamBase::Stream(alloc)
	{
	}
};

// src: PC_PDB_2019 hknpCommandGrid : hknpGrid<hkBlockStreamBase::LinkedRange>
template <typename T>
class hknpGrid
{
public:
	__forceinline void setSize(int numCells)
	{
		m_entries.setSize(numCells);
		clearGrid();
	}

	__forceinline void clearGrid()
	{
		for (int i = 0; i < m_entries.getSize(); ++i)
		{
			m_entries[i].clearRange();
		}
	}

	hkArray<T> m_entries;
};

class hknpCommandGrid : public hknpGrid<hkBlockStreamBase::LinkedRange>
{
};

// src: PC_PDB_2019 hkBlockStreamCommandWriter
struct hkBlockStreamCommandWriter
{
	uint8_t m_pad00[0x10];
	hkBlockStream<hkCommand>::Writer m_writer;
};

class hknpWorld;

// src: PC_PDB_2019 hknpSimulationThreadContext
class hknpSimulationThreadContext
{
public:
	hknpSimulationThreadContext();

	void init(hknpWorld* world, hknpCommandGrid* grid, hkBlockStreamAllocator* alloc, int threadId, bool flag1, bool flag2);
	void dispatchCommands(hkPrimaryCommandDispatcher* dispatcher);
	void shutdownThreadContext(hkThreadLocalBlockStreamAllocator* alloc1, hkThreadLocalBlockStreamAllocator* alloc2);

	__forceinline void openCommandRange()
	{
		m_currentGridEntryRange.setStartPoint(&m_commandWriter->m_writer);
	}

	__forceinline void flushCommands()
	{
		m_currentGridEntryRange.setEndPoint(&m_commandWriter->m_writer);
		hkBlockStream<hkCommand>::Writer& writer = m_commandWriter->m_writer;
		if (!m_currentGridEntryRange.isEmpty())
		{
			hkBlockStreamBase::LinkedRange* head = &m_commandGrid->m_entries[0];
			if (head->isEmpty())
			{
				*head = m_currentGridEntryRange;
			}
			else
			{
				hkBlockStreamBase::LinkedRange* dst = writer.reserve<hkBlockStreamBase::LinkedRange>();
				*dst = m_currentGridEntryRange;
				head->appendPersistentRange(dst);
				writer.advance(sizeof(hkBlockStreamBase::LinkedRange));
			}
		}
		m_currentGridEntryRange.setStartPoint(&m_commandWriter->m_writer);
	}

	uint8_t m_pad000[0x270];
	hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_tempAllocator;
	hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_heapAllocator;
	uint8_t m_pad280[0x20];
	hkBlockStream<hkCommand> m_commandBlockStream;
	hkPadSpu<hkBlockStreamCommandWriter*> m_commandWriter;
	hkPadSpu<hknpCommandGrid*> m_commandGrid;
	hkBlockStreamBase::LinkedRange m_currentGridEntryRange;
	uint8_t m_pad3D0[0x10];
};

class hknpThreadSafetyCheck
{
public:
	struct WriteLock
	{
		__forceinline WriteLock(hknpThreadSafetyCheck* check)
			: m_check(check)
		{
			m_check->acquireWriteAccess();
		}

		__forceinline ~WriteLock()
		{
			m_check->releaseWriteAccess();
		}

		hknpThreadSafetyCheck* m_check;
	};

	void acquireWriteAccess();
	void releaseWriteAccess();
	void acquireReadAccess();
	void releaseReadAccess();
};

class hknpDeactivatedIsland
{
public:
	void deleteAllCaches();

	uint8_t m_pad00[0x59];
	hkBool m_isMarkedForActivation;
};

class hknpDeactivationManager
{
public:
	void activateMarkedIslands(bool flag);
	void moveActivatedCaches(const hknpSimulationThreadContext& ctx, hknpCollisionCacheStream* stream1, hknpCollisionCacheStream* stream2, hkBlockStream<hknpBodyIdPair>* bodyPairs, hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator>* ranges);

	uint8_t m_pad00[0x18];
	hkArray<hknpDeactivatedIsland*> m_deactivatedIslands;
	uint8_t m_pad28[0x30];
	hkArray<hkUint16> m_islandsMarkedForActivation;
	uint8_t m_pad68[0x40];
	hkArray<hknpBodyIdPair> m_activatedBodyPairsWithoutCache;
	hkArray<hknpCollisionCacheRange> m_newActivatedCacheRanges;
};

// src: PC_PDB_2019 hknpCollisionCacheManager
struct hknpCollisionCacheManager
{
	hknpCollisionCacheStream m_cacheStream;
	hknpCollisionCacheStream m_childCacheStream;
	hknpCollisionCacheStream m_mergeCacheStream;
	hknpCollisionCacheStream m_mergeChildCacheStream;
	hknpCollisionCacheStream m_newCacheStream;
	hknpCollisionCacheStream m_newChildCacheStream;
	hknpCollisionCacheStream m_inactiveCacheStream;
	hknpCollisionCacheStream m_inactiveChildCacheStream;
	uint8_t m_pad800[0x410];
	hknpGrid<hkBlockStreamBase::Range> m_cacheGrid;
	hknpGrid<hkBlockStreamBase::Range> m_mergeCacheGrid;
};

// src: PC_PDB_2019 hknpBody (m_flags is hknpCollisionFlags, a 32-bit hkFlags)
class hknpBody
{
public:
	enum FlagsEnum
	{
		IS_STATIC = 1 << 0
	};

	__forceinline bool isStatic() const { return m_flags.anyIsSet(IS_STATIC) != 0; }

	uint8_t m_transform[0x40];
	hkFlags<FlagsEnum, hkUint32> m_flags;
	uint8_t m_pad44[0x4c];
};

// src: Havok 2014.1.0 hkAabb16.h / hkAabb16.inl
struct hkAabb16
{
	__forceinline void setEmptyKeyUnchanged()
	{
		m_min[0] = m_min[1] = m_min[2] = 0xffff;
		m_max[0] = m_max[1] = m_max[2] = 0;
	}

	hkUint16 m_min[3];
	hkUint16 m_key;
	hkUint16 m_max[3];
	hkUint16 m_key1;
};

class hknpBodyManager
{
public:
	void rebuildActiveBodyArray();
	void rebuildBodyIdToCellIndexMap();

	uint8_t m_pad00[0x10];
	hkArray<hknpBody> m_bodies;
	uint8_t m_pad20[0x08];
	hkArray<hkAabb16> m_previousAabbs;
};

class hknpMotionManager
{
public:
	void rebuildMotionHistogram(const hknpSpaceSplitter& splitter);
};

class hknpWorld
{
public:
	void deleteAllCaches();

	uint8_t m_pad000[0x10];
	hknpBodyManager m_bodyManager;
	uint8_t m_pad048[0x90];
	hknpMotionManager m_motionManager;
	uint8_t m_pad0D9[0x7f];
	hkBlockStreamAllocator* m_blockStreamAllocator;
	uint8_t m_pad160[0x10];
	hknpSpaceSplitter* m_spaceSplitter;
	uint8_t m_pad178[0x78];
	hknpCollisionCacheManager* m_collisionCacheManager;
	uint8_t m_pad1F8[0x10];
	hkBool m_enableDeactivation;
	uint8_t m_pad209[0x297];
	hknpDeactivationManager* m_deactivationManager;
	uint8_t m_pad4A8[0x1e8];
	hknpThreadSafetyCheck m_threadSafetyCheck;
};

void hknpWorld::deleteAllCaches()
{
	hknpThreadSafetyCheck::WriteLock writeLock(&m_threadSafetyCheck);
	m_threadSafetyCheck.acquireReadAccess();
	m_threadSafetyCheck.releaseReadAccess();

	for (int i = 0; i < m_deactivationManager->m_deactivatedIslands.getSize(); ++i)
	{
		hknpDeactivatedIsland* island = m_deactivationManager->m_deactivatedIslands[i];
		if (island)
		{
			island->deleteAllCaches();
			if (!island->m_isMarkedForActivation)
			{
				island->m_isMarkedForActivation = true;
				m_deactivationManager->m_islandsMarkedForActivation.pushBack(static_cast<hkUint16>(i));
			}
		}
	}

	m_deactivationManager->m_newActivatedCacheRanges.clear();
	m_deactivationManager->m_activatedBodyPairsWithoutCache.clear();

	hkThreadLocalBlockStreamAllocator tlAllocator(m_blockStreamAllocator, -1);

	m_collisionCacheManager->m_cacheGrid.clearGrid();

	m_collisionCacheManager->m_cacheStream.reset(&tlAllocator);
	m_collisionCacheManager->m_childCacheStream.reset(&tlAllocator);
	m_collisionCacheManager->m_inactiveCacheStream.reset(&tlAllocator);
	m_collisionCacheManager->m_inactiveChildCacheStream.reset(&tlAllocator);
	m_collisionCacheManager->m_newCacheStream.reset(&tlAllocator);
	m_collisionCacheManager->m_newChildCacheStream.reset(&tlAllocator);

	m_collisionCacheManager->m_mergeCacheGrid.clearGrid();

	m_collisionCacheManager->m_mergeCacheStream.reset(&tlAllocator);
	m_collisionCacheManager->m_mergeChildCacheStream.reset(&tlAllocator);

	for (int i = 0; i < m_bodyManager.m_bodies.getSize(); ++i)
	{
		const hknpBody& body = m_bodyManager.m_bodies[i];
		if (!body.isStatic())
		{
			m_bodyManager.m_previousAabbs[i].setEmptyKeyUnchanged();
		}
	}

	{
		hknpSimulationThreadContext threadContext;
		hknpCommandGrid commandGrid;
		commandGrid.setSize(1);
		threadContext.init(this, &commandGrid, m_blockStreamAllocator, -1, true, m_enableDeactivation);

		hknpCollisionCacheStream stream1(threadContext.m_heapAllocator);
		hknpCollisionCacheStream stream2(threadContext.m_heapAllocator);
		hkBlockStream<hknpBodyIdPair> bodyPairs(threadContext.m_heapAllocator);

		threadContext.openCommandRange();
		m_deactivationManager->activateMarkedIslands(true);
		m_deactivationManager->moveActivatedCaches(threadContext, &stream1, &stream2, &bodyPairs, 0);
		threadContext.flushCommands();

		bodyPairs.clear(threadContext.m_heapAllocator);
		stream1.clear(threadContext.m_heapAllocator);
		stream2.clear(threadContext.m_heapAllocator);

		threadContext.dispatchCommands(0);
		threadContext.shutdownThreadContext(threadContext.m_tempAllocator, threadContext.m_heapAllocator);
	}

	m_bodyManager.rebuildActiveBodyArray();
	m_bodyManager.rebuildBodyIdToCellIndexMap();
	m_motionManager.rebuildMotionHistogram(*m_spaceSplitter);

	m_threadSafetyCheck.acquireReadAccess();
	m_threadSafetyCheck.releaseReadAccess();
}
}   // namespace f4m_1414c13e0

// @f4 0x1414c1b50
namespace f4m_1414c1b50 {
struct hknpEventType
{
    enum Enum : int;
};

struct hknpEventSignal;

class hknpEventDispatcher : public hkReferencedObject
{
public:
    hknpEventSignal& getSignal(hknpEventType::Enum eventType);
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    class ScopedWriteAccess
    {
    public:
        __forceinline explicit ScopedWriteAccess(hknpThreadSafetyCheck* check) : m_check(check)
        {
            m_check->acquireWriteAccess();
        }

        __forceinline ~ScopedWriteAccess() { m_check->releaseWriteAccess(); }

    private:
        hknpThreadSafetyCheck* m_check;
    };

private:
    unsigned char m_storage[0x40];
};

class hknpWorld : public hkReferencedObject
{
public:
    hknpEventSignal& getEventSignal(hknpEventType::Enum eventType);

private:
    unsigned char m_worldState[0x648 - 0x10];
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    unsigned char m_simulationState[0x690 - 0x650];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x1414c1b50
hknpEventSignal& hknpWorld::getEventSignal(hknpEventType::Enum eventType)
{
    hknpThreadSafetyCheck::ScopedWriteAccess access(&m_threadSafetyCheck);
    return m_eventDispatcher->getSignal(eventType);
}
}   // namespace f4m_1414c1b50

// @f4 0x1414c1bb0
namespace f4m_1414c1bb0 {
// src: PC_PDB_2019 0x1414c1bb0  hknpWorld::getEventSignal (Havok 2014.1, hknpWorld.inl)

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
};

struct hknpEventType
{
    enum Enum { DUMMY };
};

struct hknpEventSignal;

class hknpEventDispatcher
{
public:
    hknpEventSignal& getSignal(hknpEventType::Enum type, hknpBodyId id);
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
    hkUint8 m_state[0x10];
};

struct hknpWriteScope
{
    __forceinline hknpWriteScope(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireWriteAccess(); }
    __forceinline ~hknpWriteScope() { m_check->releaseWriteAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpWorld
{
public:
    hknpEventSignal& getEventSignal(hknpEventType::Enum type, hknpBodyId id);
    __forceinline hknpEventDispatcher* getEventDispatcher() const { return m_eventDispatcher; }

    hkUint8 m_pad0[0x648];
    hknpEventDispatcher* m_eventDispatcher;
    hkUint8 m_pad1[0x690 - 0x650];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

hknpEventSignal& hknpWorld::getEventSignal(hknpEventType::Enum eventType, hknpBodyId id)
{
    hknpWriteScope scope(m_threadSafetyCheck);
    return getEventDispatcher()->getSignal(eventType, id);
}
}   // namespace f4m_1414c1bb0

// @f4 0x1414c1c10
namespace f4m_1414c1c10 {
extern void* (__stdcall *DAT_142c175d0)(unsigned long idx);
extern unsigned long DAT_145b02960;

class hkMemoryAllocator_1414c1c10 {
public:
    virtual void Unknown00();
    virtual void* BlockAlloc(int bytes);
};

struct hkMemoryRouter_1414c1c10 {
    char pad00[0x58];
    hkMemoryAllocator_1414c1c10* heap;
};

struct Lock_1414c1c10 {
    void FUN_1414b2700() throw();
    void FUN_1414b28c0() throw();
    char pad[8];
};

struct Owner_1414c1c10;

struct Guard_1414c1c10 {
    explicit Guard_1414c1c10(Lock_1414c1c10* l) throw() : lock(l) { lock->FUN_1414b2700(); }
    ~Guard_1414c1c10() throw() { lock->FUN_1414b28c0(); }
    Lock_1414c1c10* lock;
};

struct Created_1414c1c10 {
    void* FUN_1414d4e00(Owner_1414c1c10* owner) throw();
    char pad[0x50];
};

struct Owner_1414c1c10 {
    char pad00[0x680];
    Created_1414c1c10* created;     // 0x680
    char pad688[8];
    Lock_1414c1c10 lock;            // 0x690

    Created_1414c1c10* FUN_1414c1c10();
};

Created_1414c1c10* Owner_1414c1c10::FUN_1414c1c10()
{
    Guard_1414c1c10 guard(&lock);
    if (!created)
    {
        Created_1414c1c10* obj = (Created_1414c1c10*)static_cast<hkMemoryRouter_1414c1c10*>(DAT_142c175d0(DAT_145b02960))->heap->BlockAlloc(0x50);
        if (obj)
            obj = (Created_1414c1c10*)obj->FUN_1414d4e00(this);
        created = obj;
    }
    return created;
}
}   // namespace f4m_1414c1c10

// @f4 0x1414c1c90
namespace f4m_1414c1c90 {
// src: PC_PDB_2019 hkVector4f
class hkVector4f;
// src: RTTI
class hknpWorld;

// src: PC_PDB_2019 hknpThreadSafetyCheck
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();  // src: PC_PDB_2019 0x1414b2500
    void releaseReadAccess();  // src: PC_PDB_2019 0x1414b2640
    void acquireWriteAccess();  // src: PC_PDB_2019 0x1414b2700
    void releaseWriteAccess();  // src: PC_PDB_2019 0x1414b28c0
};

// src: PC_PDB_2019 hknpWorldShiftUtil
class hknpWorldShiftUtil
{
public:
    static void shiftWorld(hknpWorld* world, const hkVector4f& offset);  // src: PC_PDB_2019 0x141789330
};

struct WriteScope_1414c1c90
{
    explicit WriteScope_1414c1c90(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
    ~WriteScope_1414c1c90() { m_check.releaseWriteAccess(); }
    hknpThreadSafetyCheck& m_check;
};

struct ReadScope_1414c1c90
{
    explicit ReadScope_1414c1c90(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~ReadScope_1414c1c90() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

// src: RTTI
class hknpWorld
{
public:
    void shiftWorld(const hkVector4f& offset);

    char pad_0[0x690];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x1414c1c90
void hknpWorld::shiftWorld(const hkVector4f& offset)
{
    WriteScope_1414c1c90 writeScope(m_threadSafetyCheck);
    {
        ReadScope_1414c1c90 readScope(m_threadSafetyCheck);
    }
    hknpWorldShiftUtil::shiftWorld(this, offset);
}
}   // namespace f4m_1414c1c90

// @f4 0x1414c1d00
namespace f4m_1414c1d00 {
class hkVector4f;
struct hknpBodyId;
struct hkContainerHeapAllocator;
template <typename T, typename Allocator> class hkArray;

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    char m_data[8];
};

class hknpWorld;

class hknpWorldShiftUtil
{
public:
    static void shiftBroadPhase(hknpWorld* world, const hkVector4f& requestedCenterPos, hkVector4f& effectiveCenterPosOut,
                                hkArray<hknpBodyId, hkContainerHeapAllocator>* bodiesOutsideTheBroadPhase);
};

struct hknpWriteScope
{
    hknpWriteScope(hknpThreadSafetyCheck& c) : m_check(c) { m_check.acquireWriteAccess(); }
    ~hknpWriteScope() { m_check.releaseWriteAccess(); }
    hknpThreadSafetyCheck& m_check;
};
struct hknpReadScope
{
    hknpReadScope(hknpThreadSafetyCheck& c) : m_check(c) { m_check.acquireReadAccess(); }
    ~hknpReadScope() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};
// src: PC_PDB_2019 (layout: m_threadSafetyCheck at 0x690)
class hknpWorld
{
public:
    void shiftBroadPhase(const hkVector4f& requestedCenterPos, hkVector4f& effectiveCenterPosOut,
                         hkArray<hknpBodyId, hkContainerHeapAllocator>* bodiesOutsideTheBroadPhase);

    char m_pad0[0x690];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x1414c1d00
void hknpWorld::shiftBroadPhase(const hkVector4f& requestedCenterPos, hkVector4f& effectiveCenterPosOut,
                                hkArray<hknpBodyId, hkContainerHeapAllocator>* bodiesOutsideTheBroadPhase)
{
    hknpWriteScope ws(m_threadSafetyCheck);
    { hknpReadScope rs(m_threadSafetyCheck); }
    hknpWorldShiftUtil::shiftBroadPhase(this, requestedCenterPos, effectiveCenterPosOut, bodiesOutsideTheBroadPhase);
}
}   // namespace f4m_1414c1d00

// @f4 0x1414c1d90
namespace f4m_1414c1d90 {
class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
    void acquireReadAccess();
    void releaseReadAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

struct hknpReadAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpReadAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~hknpReadAccessGuard()
    {
        m_check.releaseReadAccess();
    }
};

class hknpBroadPhase
{
public:
    virtual ~hknpBroadPhase();
    virtual void op1();
    virtual void op2();
    virtual void op3();
    virtual void update(void* bodies, int flag);
};

class hknpBodyManager
{
public:
    unsigned char m_padding00_10[0x10];
    void* m_bodies;
};

class hknpWorld
{
public:
    unsigned char m_padding00_10[0x10];
    hknpBodyManager m_bodyManager;
    unsigned char m_padding28_178[0x178 - 0x28];
    hknpBroadPhase* m_broadPhase;
    unsigned char m_padding180_690[0x690 - 0x180];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void updateBroadPhase();
};

// src: PC_PDB_2019 0x1414c1d90
void hknpWorld::updateBroadPhase()
{
    hknpWriteAccessGuard writeGuard(m_threadSafetyCheck);
    {
        hknpReadAccessGuard readGuard(m_threadSafetyCheck);
    }
    m_broadPhase->update(m_bodyManager.m_bodies, 1);
}
}   // namespace f4m_1414c1d90

// @f4 0x1414c1e00
namespace f4m_1414c1e00 {
struct hknpBodyId;
struct hknpBody;

class hknpBroadPhase {
public:
    enum UpdateMode : int;

    virtual ~hknpBroadPhase();
    virtual void addBodies(const hknpBodyId* ids, int count, hknpBody* bodies) = 0;
    virtual void removeBodies(const hknpBodyId* ids, int count, hknpBody* bodies) = 0;
    virtual void markBodiesDirty(hknpBodyId* ids, int count) = 0;
    virtual void update(hknpBody* bodies, UpdateMode mode) = 0;
    virtual void optimize(hknpBody* bodies);
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

private:
    unsigned char m_state[0x40];
};

class hknpBodyManager {
public:
    hknpBody* accessBodyBuffer() { return m_bodies; }

private:
    unsigned char m_bodySlots[0x10];
    hknpBody* m_bodies;
    unsigned char m_remainingState[0xb0];
};

class hknpWorld : public hkReferencedObject {
public:
    void optimizeBroadPhase();

private:
    class ScopedReadAccess {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ScopedReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

    class ScopedWriteAccess {
    public:
        explicit ScopedWriteAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
        ~ScopedWriteAccess() { m_check.releaseWriteAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

    hknpBodyManager& accessBodyManager()
    {
        ScopedReadAccess access(m_threadSafetyCheck);
        return m_bodyManager;
    }

    hknpBodyManager m_bodyManager;
    unsigned char m_stateBeforeBroadPhase[0xa0];
    hknpBroadPhase* m_broadPhase;
    unsigned char m_stateBeforeThreadCheck[0x510];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x1414c1e00
void hknpWorld::optimizeBroadPhase()
{
    ScopedWriteAccess access(m_threadSafetyCheck);
    m_broadPhase->optimize(accessBodyManager().accessBodyBuffer());
}
}   // namespace f4m_1414c1e00

// @f4 0x1414c1e60
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414c1e60 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x1414c1e60 (symbol map: hknpWorld::freeDestroyedObjects(), hknpThreadSafetyCheck::acquire/release
//      Read/WriteAccess, hknpDeactivationManager::removeInvalidBodiesScheduledForDeactivation and
//      activateMarkedIslands, hknpBodyManager::freeDestroyedBodyIds, hknpMotionManager::deleteMarkedMotions,
//      hknpConstraintManager::freeDestroyedConstraintIds, static hknpCollisionCacheManager::filterBodyPairs)

struct hknpBodyIdPair;

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    uint8_t unk00[0x10];
};

// Holds read access to a world for its lifetime.
class hknpReadAccess1414c1e60
{
public:
    hknpReadAccess1414c1e60(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~hknpReadAccess1414c1e60() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

// Holds write access to a world for its lifetime.
class hknpWriteAccess1414c1e60
{
public:
    hknpWriteAccess1414c1e60(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
    ~hknpWriteAccess1414c1e60() { m_check.releaseWriteAccess(); }

    hknpThreadSafetyCheck& m_check;
};

class hknpBodyManager
{
public:
    int freeDestroyedBodyIds();

    uint8_t unk00[0xc8];
};

class hknpMotionManager
{
public:
    int deleteMarkedMotions();

    uint8_t unk00[0x48];
};

class hknpConstraintManager
{
public:
    int freeDestroyedConstraintIds();

    uint8_t unk00[0x10];
};

class hknpDeactivationManager
{
public:
    void removeInvalidBodiesScheduledForDeactivation();
    void activateMarkedIslands(bool b);
};

class hknpWorld;

class hknpCollisionCacheManager
{
public:
    static void filterBodyPairs(hknpWorld* world, hkArray<hknpBodyIdPair>& pairs);

    uint8_t unk000[0xc00];
    hkArray<hknpBodyIdPair> m_newPairs;   // c00
};

class hknpWorld
{
public:
    void freeDestroyedObjects();

    hknpBodyManager* getBodyManager()
    {
        hknpReadAccess1414c1e60 access(m_threadSafetyCheck);
        return &m_bodyManager;
    }

    uint8_t unk000[0x10];
    hknpBodyManager m_bodyManager;                        // 10
    hknpMotionManager m_motionManager;                    // d8
    hknpConstraintManager m_constraintManager;            // 120
    uint8_t unk130[0x1f0 - 0x130];
    hknpCollisionCacheManager* m_collisionCacheManager;   // 1f0
    uint8_t unk1f8[0x4a0 - 0x1f8];
    hknpDeactivationManager* m_deactivationManager;       // 4a0
    uint8_t unk4a8[0x690 - 0x4a8];
    hknpThreadSafetyCheck m_threadSafetyCheck;            // 690
};

void hknpWorld::freeDestroyedObjects()
{
    hknpWriteAccess1414c1e60 access(m_threadSafetyCheck);

    hknpBodyManager* bodyManager = getBodyManager();
    m_deactivationManager->removeInvalidBodiesScheduledForDeactivation();
    m_deactivationManager->activateMarkedIslands(true);
    bodyManager->freeDestroyedBodyIds();
    m_motionManager.deleteMarkedMotions();
    m_constraintManager.freeDestroyedConstraintIds();
    hknpCollisionCacheManager::filterBodyPairs(this, m_collisionCacheManager->m_newPairs);
}
}   // namespace f4m_1414c1e60
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414c1f10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414c1f10 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?setTraceDispatcher@hknpWorld@@QEAAPEAVhkSecondaryCommandDispatcher@@PEAV2@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/World/hknpWorld.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBitFieldBase;
template<class T0> class hkBlockStream;
template<class T0> struct hkSignal1;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0, class T1> struct hkSignal2;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hknpGrid;
template<class T0> class hkFixedArray;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
template<class T0> class hkRelArray;
template<int V0> struct hknpMxContactJacobianBase;
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
struct hkAabb16;
class hkBitField;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkBlockStreamCommandWriter;
class hkCommand;
class hkCriticalSection;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
class hkIntSpaceUtil;
class hkLocalFrame;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal;
struct hkSignal0;
struct hkSlot;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hkUnionFind;
namespace hkcdGsk {
	struct Cache;
}
struct hkcdRay;
class hkcdVertex;
struct hknpAabbQuery;
class hknpAction;
class hknpActionManager;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
struct hknpCdBody;
class hknpCdPairStream;
struct hknpClosestPointsQuery;
struct hknpCollisionCache;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
struct hknpCollisionCacheType;
class hknpCollisionDetector;
struct hknpCollisionDispatchType;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionFlags;
struct hknpCollisionPair;
struct hknpCollisionQuery;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
struct hknpCollisionQueryType;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
struct hknpConstraintIdDiscriminant;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
struct hknpContactJacobian;
struct hknpContactSolverType;
class hknpConvexPolytopeShape;
class hknpConvexShape;
class hknpCsAbstractJacGrid;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpCsUint8Writer;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
struct hknpDeactivationState;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
struct hknpEvent;
class hknpEventDispatcher;
struct hknpEventHandlerInput;
struct hknpEventSignal;
struct hknpEventType;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInplaceTriangleShape;
class hknpInternalCommandProcessor;
struct hknpIslandIdDiscriminant;
struct hknpManifold;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpModifier;
class hknpModifierManager;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
struct hknpPointQuery;
class hknpPostCollideTask;
class hknpPostSolveTask;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
class hknpShape;
struct hknpShapeCastQuery;
struct hknpShapeCollector;
struct hknpShapeKeyMask;
struct hknpShapeKeyPath;
class hknpShapeManager;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
struct hknpShapeType;
class hknpSimulation;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
struct hknpSolverInfo;
struct hknpSolverStep;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
struct hknpStepInput;
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpTriangleShape;
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
	hkArray<unsigned int,hkContainerHeapAllocator> m_words;
	int m_numBits;
};
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
template<> class hkBlockStream<char> : public hkBlockStreamBase::Stream
{
public:
};
class hkIntSpaceUtil
{
public:
	hkVector4f m_bitOffsetLow;
	hkVector4f m_bitOffsetHigh;
	hkVector4f m_bitScale;
	hkVector4f m_bitScaleInv;
	hkAabb m_aabb;
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
class hknpBodyManager
{
public:
	struct PropertyBuffer;
	struct ScheduledBodyChange;
	enum ScheduledBodyFlagsEnum {};
	hknpWorld* m_world;
	hknpMotionManager* m_motionManager;
	hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;
	hkBool m_bodyBufferIsUserOwned;
	hknpBodyId m_firstFreeBodyId;
	hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;
	hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;
	hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;
	unsigned int m_numAllocatedBodies;
	unsigned int m_numMarkedBodies;
	unsigned int m_peakBodyIndex;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;
	hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
	hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;
	hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};
class hknpConstraintManager
{
public:
	hknpWorld* m_world;
	hknpConstraint* m_constraintBuffer;
	unsigned int m_capacity;
	hkBool m_constraintBufferIsUserOwned;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstDestroyedConstraintId;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstFreeConstraintId;
	unsigned int m_numAllocatedConstraints;
	unsigned int m_numDestroyedConstraints;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_peakConstraintId;
};
struct hknpContactSolverType
{
	enum Enum {};
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
	hknpMotionId() {}
	explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
	hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
class hknpMotionManager
{
public:
	struct CellData;
	hknpBodyManager* m_bodyManager;
	hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;
	hkBool m_motionBufferIsUserOwned;
	hknpMotionId m_firstFreeMotionId;
	hknpMotionId m_firstMarkedMotionId;
	unsigned int m_numAllocatedMotions;
	unsigned int m_numMarkedMotions;
	unsigned int m_peakMotionIndex;
	hkArray<hknpMotionManager::CellData,hkContainerHeapAllocator> m_activeMotionGrid;
	hkBool m_isLocked;
};
class hknpShapeManager
{
public:
	struct MutableShapeInfo;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_mutableShapeInfos;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_freeMutableShapeInfos;
	hkBool m_isAnyShapeMutated;
};
struct hknpSolverInfo
{
	float m_tau;
	float m_frictionTau;
	hkSimdFloat32 m_damping;
	hkSimdFloat32 m_deltaTime;
	hkSimdFloat32 m_invDeltaTime;
	hkSimdFloat32 m_subStepDeltaTime;
	hkSimdFloat32 m_subStepInvDeltaTime;
	hkSimdFloat32 m_distanceToLinearTim;
	hkSimdFloat32 m_linearTimToDistance;
	hkSimdFloat32 m_collisionTolerance;
	hkSimdFloat32 m_unitScale;
	hkSimdFloat32 m_collisionAccuracy;
	float m_maxApproachSpeedForHighQualitySolver;
	int m_numSteps;
	float m_invNumSteps;
	int m_numMicroSteps;
	float m_invNumMicroSteps;
	float m_nominalGravityLength;
	float m_expectedDeltaTime;
	unsigned int m_stepSolveCount;
	hkVector4f m_globalAccelerationPerSubStep;
	hkVector4f m_globalAccelerationPerStep;
	hkVector4f m_integrateVelocityFactor;
	hkVector4f m_invIntegrateVelocityFactor;
	hkSimdFloat32 m_rhsFactor;
	hkSimdFloat32 m_frictionRhsFactor;
	float m_dampDivTau;
	float m_tauDivDamp;
	float m_dampDivFrictionTau;
	float m_frictionTauDivDamp;
};
struct _RTL_CRITICAL_SECTION
{
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
class hkCriticalSection
{
public:
	_RTL_CRITICAL_SECTION m_section;
};
class hknpThreadSafetyCheck
{
public:
	struct State;
	struct State
	{
		unsigned int m_numReaders : 5;
		unsigned int m_numWriters : 3;
		unsigned int m_writerThreadId : 24;
	};
	void acquireWriteAccess();
	void releaseWriteAccess();
	hknpThreadSafetyCheck::State m_state;
	hkCriticalSection m_criticalSection;
	hkBool m_enabled;
};
struct hknpWorldCinfo
{
	enum LeavingBroadPhaseBehavior {};
	enum SimulationType {};
	int m_bodyBufferCapacity;
	hknpBody* m_userBodyBuffer;
	int m_motionBufferCapacity;
	hknpMotion* m_userMotionBuffer;
	int m_constraintBufferCapacity;
	hknpConstraint* m_userConstraintBuffer;
	hkBlockStreamAllocator* m_persistentStreamAllocator;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	int m_numSplitterCells;
	hkVector4f m_gravity;
	hkBool m_enableContactCaching;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hkAabb m_broadPhaseAabb;
	hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;
	hkRefPtr<hknpCollisionFilter> m_collisionFilter;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	float m_collisionTolerance;
	float m_relativeCollisionAccuracy;
	hkBool m_enableWeldingForDefaultObjects;
	hkBool m_enableWeldingForCriticalObjects;
	float m_solverTau;
	float m_solverDamp;
	int m_solverIterations;
	int m_solverMicrosteps;
	float m_defaultSolverTimestep;
	float m_maxApproachSpeedForHighQualitySolver;
	hkBool m_enableDeactivation;
	hkBool m_deleteCachesOnDeactivation;
	int m_largeIslandSize;
	hkBool m_enableSolverDynamicScheduling;
	hknpContactSolverType::Enum m_contactSolverType;
	float m_unitScale;
	hkBool m_applyUnitScaleToStaticConstants;
};
template<> class hkPtrAndInt<hkSlot,unsigned int,3>
{
public:
	unsigned __int64 m_ptrAndInt;
};
struct hkSlot
{
	virtual ~hkSlot();
	hkPtrAndInt<hkSlot,unsigned int,3> m_next;
	void* m_object;
};
struct hkSignal
{
	hkPtrAndInt<hkSlot,unsigned int,3> m_slots;
};
template<> struct hkSignal1<hknpWorld *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkVector4f const &> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraint *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraintManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpSolverData *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpStepInput const &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,bool> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId> : public hkSignal
{
};
struct hknpWorldSignals
{
	struct BodyAddedSignal;
	struct BodyAttachToCompoundSignal;
	struct BodyBufferChangedSignal;
	struct BodyBufferFullSignal;
	struct BodyChangedSignal;
	struct BodyCreatedSignal;
	struct BodyDestroyedSignal;
	struct BodyDetachToCompoundSignal;
	struct BodyRemovedSignal;
	struct BodyShapeSetSignal;
	struct BodySwitchStaticDynamicSignal;
	struct ConstraintBufferChangedSignal;
	struct ConstraintBufferFullSignal;
	struct ConstraintCreatedSignal;
	struct ConstraintDestroyedSignal;
	struct ConstraintDisabledSignal;
	struct ConstraintEnabledSignal;
	struct ImmediateConstraintAddedSignal;
	struct MotionBufferChangedSignal;
	struct MotionBufferFullSignal;
	struct MotionCreatedSignal;
	struct MotionDestroyedSignal;
	struct PostCollideSignal;
	struct PostSolveSignal;
	struct PreCollideSignal;
	struct PreSolveSignal;
	struct StaticBodyMovedSignal;
	struct WorldDestroyedSignal;
	struct WorldShiftedSignal;
	struct WorldDestroyedSignal : public hkSignal1<hknpWorld *>
	{
	};
	struct WorldShiftedSignal : public hkSignal2<hknpWorld *,hkVector4f const &>
	{
	};
	struct BodyBufferFullSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyBufferChangedSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyCreatedSignal : public hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>
	{
	};
	struct BodyAddedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyRemovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyDestroyedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct MotionBufferFullSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionBufferChangedSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionCreatedSignal : public hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId>
	{
	};
	struct MotionDestroyedSignal : public hkSignal2<hknpWorld *,hknpMotionId>
	{
	};
	struct StaticBodyMovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodySwitchStaticDynamicSignal : public hkSignal3<hknpWorld *,hknpBodyId,bool>
	{
	};
	struct BodyAttachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId>
	{
	};
	struct BodyDetachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId>
	{
	};
	struct BodyShapeSetSignal : public hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &>
	{
	};
	struct BodyChangedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct ConstraintBufferFullSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintBufferChangedSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintCreatedSignal : public hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDestroyedSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintEnabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDisabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ImmediateConstraintAddedSignal : public hkSignal2<hknpWorld *,hknpConstraint *>
	{
	};
	struct PreCollideSignal : public hkSignal2<hknpWorld *,hknpStepInput const &>
	{
	};
	struct PostCollideSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PreSolveSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PostSolveSignal : public hkSignal1<hknpWorld *>
	{
	};
	hknpWorldSignals::WorldDestroyedSignal m_worldDestroyed;
	hknpWorldSignals::WorldShiftedSignal m_worldShifted;
	hknpWorldSignals::BodyBufferFullSignal m_bodyBufferFull;
	hknpWorldSignals::BodyBufferChangedSignal m_bodyBufferChanged;
	hknpWorldSignals::BodyCreatedSignal m_bodyCreated;
	hknpWorldSignals::BodyAddedSignal m_bodyAdded;
	hknpWorldSignals::BodyRemovedSignal m_bodyRemoved;
	hknpWorldSignals::BodyDestroyedSignal m_bodyDestroyed;
	hknpWorldSignals::MotionBufferFullSignal m_motionBufferFull;
	hknpWorldSignals::MotionBufferChangedSignal m_motionBufferChanged;
	hknpWorldSignals::MotionCreatedSignal m_motionCreated;
	hknpWorldSignals::MotionDestroyedSignal m_motionDestroyed;
	hknpWorldSignals::StaticBodyMovedSignal m_staticBodyMoved;
	hknpWorldSignals::BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
	hknpWorldSignals::BodyAttachToCompoundSignal m_bodyAttached;
	hknpWorldSignals::BodyDetachToCompoundSignal m_bodyDetached;
	hknpWorldSignals::BodyShapeSetSignal m_bodyShapeChanged;
	hknpWorldSignals::BodyChangedSignal m_bodyChanged;
	hknpWorldSignals::ConstraintBufferFullSignal m_constraintBufferFull;
	hknpWorldSignals::ConstraintBufferChangedSignal m_constraintBufferChanged;
	hknpWorldSignals::ConstraintCreatedSignal m_constraintCreated;
	hknpWorldSignals::ConstraintDestroyedSignal m_constraintDestroyed;
	hknpWorldSignals::ConstraintEnabledSignal m_constraintEnabled;
	hknpWorldSignals::ConstraintDisabledSignal m_constraintDisabled;
	hknpWorldSignals::ImmediateConstraintAddedSignal m_immediateConstraintAdded;
	hknpWorldSignals::PreCollideSignal m_preCollide;
	hknpWorldSignals::PostCollideSignal m_postCollide;
	hknpWorldSignals::PreSolveSignal m_preSolve;
	hknpWorldSignals::PostSolveSignal m_postSolve;
};
class hknpWorld : public hkReferencedObject
{
public:
	enum SimulationStage {};
	hkSecondaryCommandDispatcher * setTraceDispatcher(hkSecondaryCommandDispatcher * dispatcher);
	hknpBodyManager m_bodyManager;
	hknpMotionManager m_motionManager;
	hknpConstraintManager m_constraintManager;
	hknpModifierManager* m_modifierManager;
	hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
	hkBlockStreamAllocator* m_stepLocalStreamAllocator;
	hknpSimulation* m_simulation;
	hknpSpaceSplitter* m_spaceSplitter;
	hknpBroadPhase* m_broadPhase;
	hkIntSpaceUtil m_intSpaceUtil;
	hkSimdFloat32 m_collisionTolerance;
	hknpCollisionCacheManager* m_collisionCacheManager;
	hknpCollisionDispatcher* m_collisionDispatcher;
	hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
	hkBool m_contactCachingEnabled;
	hkBlockStream<char> m_lastFrameContactData;
	hknpContactSolverType::Enum m_contactSolverType;
	hknpContactConstraintSolver* m_contactSolver;
	hknpConstraintAtomSolver* m_constraintAtomSolver;
	hknpSolverInfo m_solverInfo;
	hkBool m_enableSolverDynamicScheduling;
	hkArray<hknpSolverVelocity,hkContainerHeapAllocator> m_solverVelocities;
	hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator> m_solverSumVelocities;
	hkBool m_deactivationEnabled;
	hknpDeactivationManager* m_deactivationManager;
	hkBool m_deleteCachesOnDeactivation;
	hknpWorldSignals m_signals;
	hkPrimaryCommandDispatcher* m_commandDispatcher;
	hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
	unsigned __int64 m_userData;
	hkVector4f m_gravity;
	hkRefPtr<hkReferencedObject> m_defaultModifierSet;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkBitField m_dirtyMaterials;
	hkBitField m_dirtyQualities;
	hknpShapeManager m_shapeManager;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	hknpNullShapeTagCodec* m_nullShapeTagCodec;
	hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
	hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
	hkBool m_consistencyChecksEnabled;
	hknpPostCollideTask* m_postCollideTask;
	hknpPostSolveTask* m_postSolveTask;
	hkEnum<hknpWorld::SimulationStage,unsigned int> m_simulationStage;
	hknpSimulationContext* m_simulationContext;
	hknpActionManager* m_actionManager;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hknpThreadSafetyCheck m_threadSafetyCheck;
};
struct hknpMotionPropertiesId : public hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
	hknpMotionPropertiesId() {}
	explicit hknpMotionPropertiesId(int value) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(value) {}
	hknpMotionPropertiesId(const hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(handle) {}
};
struct hknpMotionIdBaseDiscriminant
{
};
struct hkAabb16
{
	unsigned short m_min[3];
	unsigned short m_key;
	unsigned short m_max[3];
	unsigned short m_key1;
};
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
	hknpBodyQualityId() {}
	explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
	hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
class hknpBody
{
public:
	enum SpuFlagsEnum {};
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	unsigned int m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	unsigned int m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	unsigned char m_timAngle;
	unsigned short m_maxTimDistance;
	unsigned short m_maxContactDistance;
	unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	unsigned char m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	unsigned __int64 m_userData;
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	struct BuildSurfaceGeometryConfig;
	struct GetShapeKeysConfig;
	struct MassConfig;
	struct SdfContactPoint;
	struct SdfQuery;
	enum FlagsEnum {};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMaterialIdBaseDiscriminant
{
};
struct hknpBodyQualityIdBaseDiscriminant
{
};
struct hknpMotionPropertiesIdBaseDiscriminant
{
};
class hkpConstraintData : public hkReferencedObject
{
public:
	enum ConstraintType {};
	unsigned __int64 m_userData;
};
class hknpConstraint
{
public:
	enum FlagsEnum {};
	hknpBodyId m_bodyIdA;
	hknpBodyId m_bodyIdB;
	hkRefPtr<hkpConstraintData> m_data;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_id;
	hkHandle<unsigned short,65535,hknpImmediateConstraintIdDiscriminant> m_immediateId;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
	hkEnum<hkpConstraintData::ConstraintType,unsigned char> m_type;
	const hkpConstraintAtom* m_atoms;
	unsigned short m_sizeOfAtoms;
	unsigned short m_sizeOfSchemas;
	unsigned char m_numSolverResults;
	unsigned char m_numSolverElemTemps;
	unsigned short m_runtimeSize;
	hkpConstraintRuntime* m_runtime;
	unsigned __int64 m_userData;
};
struct hknpConstraintIdDiscriminant
{
};
namespace hkBlockStreamBase {
	class Range
	{
	public:
		hkBlockStreamBase::Block* m_startBlock;
		unsigned short m_startByteLocation;
		unsigned short m_startBlockNumElements;
		int m_numElements;
	};
}
struct hknpBodyCinfo
{
	const hknpShape* m_shape;
	hknpBodyId m_reservedBodyId;
	hknpMotionId m_motionId;
	hknpBodyQualityId m_qualityId;
	hknpMaterialId m_materialId;
	unsigned int m_collisionFilterInfo;
	hknpCollisionFlags m_flags;
	float m_collisionLookAheadDistance;
	hkStringPtr m_name;
	unsigned __int64 m_userData;
	hkVector4f m_position;
	hkQuaternionf m_orientation;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	hkRefPtr<hkLocalFrame> m_localFrame;
};
struct hknpMotionCinfo
{
	hknpMotionPropertiesId m_motionPropertiesId;
	hkBool m_enableDeactivation;
	float m_inverseMass;
	float m_massFactor;
	float m_maxLinearAccelerationDistancePerStep;
	float m_maxRotationToPreventTunneling;
	hkVector4f m_inverseInertiaLocal;
	hkVector4f m_centerOfMassWorld;
	hkQuaternionf m_orientation;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
};
class hknpConstraintCinfo
{
public:
	hkRefPtr<hkpConstraintData> m_constraintData;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
};
struct hknpStepInput
{
	float m_deltaTime;
	hkBlockStreamAllocator* m_stepLocalStreamAllocator;
	int m_numCpuThreads;
	int m_numSpuThreads;
};
namespace hkBlockStreamBase {
	class Writer
	{
	public:
		hkBlockStreamBase::Stream* m_blockStream;
		hkBlockStreamBase::Block* m_currentBlock;
		int m_currentByteLocation;
		int m_currentBlockNumElems;
		hkThreadLocalBlockStreamAllocator* m_tlAllocator;
		hkBool m_finalized;
		int m_accessSize;
	};
}
template<> class hkBlockStream<unsigned char> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
	class Writer : public hkBlockStreamBase::Writer
	{
	public:
	};
};
namespace hkBlockStreamBase {
	class LinkedRange : public hkBlockStreamBase::Range
	{
	public:
		hkBlockStreamBase::LinkedRange* m_next;
		unsigned char pad_0018[0x8];
	};
}
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
	unsigned char m_solverId;
	unsigned char pad_0021[0xf];
};
class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
	hkBlockStreamBase::Range m_tempsRange;
};
class hknpCsAtomJacRange : public hknpCsJacAndTempsRange
{
public:
};
template<> class hknpGrid<hknpCsAtomJacRange>
{
public:
	hkArray<hknpCsAtomJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsAtomJacGrid : public hknpGrid<hknpCsAtomJacRange>
{
public:
};
class hknpCsContactJacWriter : public hkBlockStream<unsigned char>::Writer
{
public:
	struct SolveStateInfo;
	struct SolveStateInfo
	{
		int totalBytes;
		int maxNumPoints;
	};
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};
class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
	unsigned char pad_0048[0x8];
};
template<> class hknpGrid<hknpCsContactJacRange>
{
public:
	hkArray<hknpCsContactJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsContactJacGrid : public hknpGrid<hknpCsContactJacRange>
{
public:
};
class hknpSolverData : public hkBaseObject
{
public:
	struct SimpleMaterial;
	struct ThreadData;
	unsigned char pad_0008[0x8];
	hknpCsContactJacGrid m_jacMovingGrid;
	hknpCsContactJacGrid m_jacFixedGrid;
	hknpCsAtomJacGrid m_jacConstraintsGrid;
	hkBlockStream<unsigned char> m_contactSolverTempsStream;
	hkArray<hknpSolverData::ThreadData,hkContainerHeapAllocator> m_threadData;
	hknpSimulationContext* m_simulationContext;
	unsigned char pad_0158[0x8];
};
class hkSecondaryCommandDispatcher : public hkReferencedObject
{
public:
};
struct hkl_WriteCheck
{
    hknpThreadSafetyCheck* m_check;
    hkl_WriteCheck(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireWriteAccess(); }
    ~hkl_WriteCheck() { m_check->releaseWriteAccess(); }
};

hkSecondaryCommandDispatcher * hknpWorld::setTraceDispatcher(hkSecondaryCommandDispatcher * dispatcher)
{
    hkl_WriteCheck check(&m_threadSafetyCheck);
    m_traceDispatcher = dispatcher;
    return dispatcher;
}
}   // namespace f4m_1414c1f10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
