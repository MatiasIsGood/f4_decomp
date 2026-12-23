// src/f4staging/f4blk_1419b0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419bf000
#pragma push_macro("HK_ERROR")
#pragma push_macro("HK_MONITOR_ADD_VALUE")
#pragma push_macro("HK_MONITOR_ADD_VALUE_INTERN")
#pragma push_macro("HK_MONITOR_COMMAND_ADD_VALUE")
#pragma push_macro("HK_MONITOR_TYPE_INT")
namespace f4m_1419bf000 {
// Windows critical section (the kit has no windows.h)
struct _RTL_CRITICAL_SECTION
{
	void* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
public:
	inline void enter()
	{
		EnterCriticalSection(&m_section);
	}
	inline void leave()
	{
		LeaveCriticalSection(&m_section);
	}

protected:
	_RTL_CRITICAL_SECTION m_section;
};

class hkMonitorStream;

// hkMonitorStream::m_instance, the thread-local slot of the monitor stream (not named in the shared map)
extern "C" hkThreadLocalData<hkMonitorStream*> DAT_145b02f18;

// Havok 2014.1 hkMonitorStream.h, hkMonitorStream.inl, only what this function uses
class hkMonitorStream
{
	public:

		static hkMonitorStream& getInstance()
		{
			return *DAT_145b02f18.getData();
		}

		__forceinline char* __cdecl getEnd() { return m_end.val(); }
		__forceinline char* __cdecl getCapacityMinus16() { return m_capacityMinus16.val(); }
		__forceinline hkBool __cdecl memoryAvailable( ) { return getEnd() < getCapacityMinus16(); }
		__forceinline void __cdecl setEnd(char* ptr) {  m_end = ptr; }

		struct Command
		{
			const char* m_commandAndMonitor;
		};

		struct AddValueCommand : public hkMonitorStream::Command
		{
			float m_value;
		};

	protected:

		hkPadSpu<char*> m_start;
		hkPadSpu<char*> m_end;
		hkPadSpu<char*> m_capacity;
		hkPadSpu<char*> m_capacityMinus16;
		hkBool m_isBufferAllocatedOnTheHeap;
};

#define HK_MONITOR_TYPE_INT "i"
#define HK_MONITOR_COMMAND_ADD_VALUE "M"
#define HK_MONITOR_ADD_VALUE_INTERN( STREAM, NAME, VALUE, MONITOR_TYPE ) { if ( STREAM.memoryAvailable() ) { hkMonitorStream::AddValueCommand* __restrict h = reinterpret_cast<hkMonitorStream::AddValueCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = HK_MONITOR_COMMAND_ADD_VALUE MONITOR_TYPE NAME; h->m_value = VALUE; (STREAM).setEnd( (char*)(h+1) ); } }
#define HK_MONITOR_ADD_VALUE( NAME, VALUE, MONITOR_TYPE ) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_MONITOR_ADD_VALUE_INTERN( mStream, NAME, VALUE, MONITOR_TYPE ); }

// HK_CURRENT_FILE string of hkFixedBlockStreamAllocator.cpp (not named in the shared map)
extern "C" const char DAT_142de9b70[];

// Havok 2014.1 hkError.h
#define HK_ERROR(id, TEXT) { char assertBuf[512]; hkErrStream ostr(assertBuf,sizeof(assertBuf)); ostr << TEXT; if ( hkError::messageError(id, assertBuf, DAT_142de9b70, 154) ) { __debugbreak(); } }

// hkString::memSet (folded copy, not named in the shared map)
void FUN_1416550c0(void* dst, int c, int n);

class hkBlockStreamAllocator;

// Havok 2014.1 hkBlockStreamBaseBlock.h
namespace hkBlockStreamBase
{
	class Stream;

	struct Block
	{
		enum
		{
			BLOCK_TOTAL_SIZE = 1024*4,
			BLOCK_HEADER_SIZE = 32,
			BLOCK_DATA_SIZE = BLOCK_TOTAL_SIZE - BLOCK_HEADER_SIZE,
			BLOCK_ALIGNMENT = 128,
		};

	protected:
		__declspec(align(16)) hkUint32 m_numElementsAndBytesUsed;

	public:
		int m_blockIndexInStream;
		Block* m_next;
		hkBlockStreamAllocator* m_allocator;
		Stream* m_blockStream;
		__declspec(align(16)) hkUchar m_data[BLOCK_DATA_SIZE];
	};
}

// Havok 2014.1 hkBlockStreamAllocator.h
class hkBlockStreamAllocator : public hkReferencedObject
{
public:
	typedef hkBlockStreamBase::Block Block;

	virtual void blockAllocBatch(Block** blocksOut, int nblocks) = 0;
	virtual void blockFreeBatch(Block** blocks, int nblocks) = 0;
	virtual int getBytesUsed() const = 0;
	virtual int getMaxBytesUsed() const = 0;
	virtual int getCapacity() const = 0;
	virtual void freeAllRemainingAllocations() = 0;
	virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics& statsOut) const = 0;
};

// Havok 2014.1 hkFixedBlockStreamAllocator.h
class hkFixedBlockStreamAllocator : public hkBlockStreamAllocator
{
public:
	typedef hkBlockStreamBase::Block Block;

	virtual void blockAllocBatch(Block** blocksOut, int nblocks);
	virtual void blockFreeBatch(Block** blocks, int nblocks);
	virtual int getBytesUsed() const;
	virtual int getMaxBytesUsed() const;
	virtual int getCapacity() const;

public:
	mutable hkCriticalSection m_criticalSection;
	__declspec(align(16)) Block* m_blocks;
	hkArray<Block*> m_freeList;
	int m_capacity;
	int m_minFreeListSize;
	hkBool m_dontDeallocate;
	hkBool m_enableAllocationTimerInfo;
};

// src: PC_PDB_2019 0x1419bf000
void hkFixedBlockStreamAllocator::blockAllocBatch(Block** blocksOut, int nblocks)
{
	m_criticalSection.enter();

	for (int i = 0; i < nblocks; i++)
	{
		if (m_freeList.isEmpty())
		{
			HK_ERROR(0xf03df676, "Out of blockstream memory");
			FUN_1416550c0(blocksOut, 0, (nblocks - i) * sizeof(Block*));
			break;
		}
		*blocksOut++ = m_freeList.back();
		m_freeList.popBack();
	}

	if (m_freeList.getSize() < m_minFreeListSize)
	{
		m_minFreeListSize = m_freeList.getSize();
	}

	if (m_enableAllocationTimerInfo)
	{
		HK_MONITOR_ADD_VALUE("MemSizeUsed", float(getBytesUsed()), HK_MONITOR_TYPE_INT);
	}

	m_criticalSection.leave();
}
}   // namespace f4m_1419bf000
#pragma pop_macro("HK_ERROR")
#pragma pop_macro("HK_MONITOR_ADD_VALUE")
#pragma pop_macro("HK_MONITOR_ADD_VALUE_INTERN")
#pragma pop_macro("HK_MONITOR_COMMAND_ADD_VALUE")
#pragma pop_macro("HK_MONITOR_TYPE_INT")

// @f4 0x1419bfa40
#pragma push_macro("g_vectorfConstants")
namespace f4m_1419bfa40 {
#define g_vectorfConstants DAT_143828450

struct hknpCollisionResult {
  struct BodyInfo {
    hkHandle<unsigned, 0x7fffffff, struct BodyTag> m_bodyId;
    hkHandle<unsigned short, 0xffff, struct MaterialTag> m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  float m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  unsigned m_hitResult;
  hknpCollisionResult() { reset(); }
  void reset() {
    m_queryType = 0;
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.m_bodyId = m_queryBodyInfo.m_bodyId.invalid();
    m_queryBodyInfo.m_shapeKey = ~0u;
    m_queryBodyInfo.m_shapeMaterialId =
        m_queryBodyInfo.m_shapeMaterialId.invalid();
    m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_queryBodyInfo.m_shapeUserData = 0;
    m_hitBodyInfo.m_bodyId = m_hitBodyInfo.m_bodyId.invalid();
    m_hitBodyInfo.m_shapeKey = ~0u;
    m_hitBodyInfo.m_shapeMaterialId = m_hitBodyInfo.m_shapeMaterialId.invalid();
    m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hitBodyInfo.m_shapeUserData = 0;
    m_hitResult = 0;
  }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
  hknpCollisionQueryCollector() : m_hints(0) {}
  virtual void reset() = 0;
  virtual void addHit(const hknpCollisionResult &) = 0;
  virtual bool hasHit() const = 0;
  virtual int getNumHits() const = 0;
  virtual const hknpCollisionResult *getHits() const = 0;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
  void addHit(const hknpCollisionResult &);
  bool hasHit() const;
  int getNumHits() const;
  const hknpCollisionResult *getHits() const;
  hkInplaceArray<hknpCollisionResult, 10> m_hits;

  __forceinline hknpAllHitsCollector() { reset(); }
  ~hknpAllHitsCollector() { reset(); }
  void reset() {
    m_hits.clear();
    m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
  }
};

class hkStepInfo {
public:
  float m_startTime, m_endTime, m_deltaTime, m_invDeltaTime;
};
class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
};
struct hknpWorld {
  char simulationState[0x5b0];
  hkVector4f m_gravity;
  char queryState[0xd0];
  hknpThreadSafetyCheck m_threadSafetyCheck;
};
class hknpCharacterProxy {
public:
  char configuration[0x38];
  hknpWorld *m_world;
  char contactState[0x60];
  hkVector4f m_linearVelocity;
  struct ObjectInteraction;
  void integrateWithCollectors(const hkStepInfo &, const hkVector4f &,
                               hknpAllHitsCollector &, hknpAllHitsCollector &,
                               hkArray<ObjectInteraction> *);
};
class hkbnpCharacterProxyController {
public:
  virtual void integrate(const hkVector4f &newVelocity, float timestep);
  char controllerState[0x48];
  hkRefPtr<hknpCharacterProxy> m_characterProxy;
};

// src: PC_PDB_2019 0x1419bfa40
void hkbnpCharacterProxyController::integrate(const hkVector4f &newVelocity,
                                              float timestep) {
  m_characterProxy->m_linearVelocity = newVelocity;
  hkStepInfo stepInfo;
  stepInfo.m_deltaTime = timestep;
  stepInfo.m_invDeltaTime = 1.0f / timestep;

  hknpThreadSafetyCheck &check = m_characterProxy->m_world->m_threadSafetyCheck;
  hknpWorld &world = *m_characterProxy->m_world;
  check.acquireReadAccess();
  const hkVector4f &gravity = world.m_gravity;
  check.releaseReadAccess();

  hknpAllHitsCollector castCollector, startCollector;
  m_characterProxy->integrateWithCollectors(stepInfo, gravity,
                                            castCollector, startCollector, 0);
}
}   // namespace f4m_1419bfa40
#pragma pop_macro("g_vectorfConstants")
