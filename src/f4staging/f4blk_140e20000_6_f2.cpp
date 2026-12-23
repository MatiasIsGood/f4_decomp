// src/f4staging/f4blk_140e20000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140e264c0
namespace f4m_140e264c0 {
// The read/write lock the storage guards its arrays with.
class BSReadWriteLock
{
public:
	void LockForRead();      // 0x141b10930
	void UnlockRead();       // 0x141b10bf0

	uint32_t uiReaderThread;
	uint32_t uiReaderCount;
};

// Takes a read lock on a lock and drops it again when the guard goes out of scope.
class BSReadLockGuard
{
public:
	BSReadLockGuard(BSReadWriteLock* apLock) : pLock(apLock)
	{
		pLock->LockForRead();
	}

	~BSReadLockGuard()
	{
		if (pLock)
			pLock->UnlockRead();
	}

private:
	BSReadWriteLock* pLock;
};

// A key with the value the storage holds for it.
template <class T1, class T2>
struct BSTTuple
{
	bool operator==(const BSTTuple<T1, T2>& arRhs) const
	{
		return first == arRhs.first && second == arRhs.second;
	}

	T1 first;
	T2 second;
};

template <class T, class Allocator>
class BSTArray
{
public:
	T& operator[](uint32_t auiIndex) const
	{
		return static_cast<T*>(allocator.data)[auiIndex];
	}

	Allocator allocator;   // 0x00: the block and its capacity
	BSTArrayBase base;     // 0x10: the element count
};

// The three floats a timed value carries.
struct Modifiers
{
	bool operator==(const Modifiers& arRhs) const
	{
		bool bSame = true;
		for (uint32_t i = 0; i < 3 && bSame; ++i)
			bSame = fValue[i] == arRhs.fValue[i];
		return bSame;
	}

	float fValue[3];
};

// One actor's stored values, keyed by actor value.
class ActorValueStorage
{
public:
	typedef BSTArray<BSTTuple<uint32_t, float>, BSTArrayHeapAllocator> BaseValueArray;
	typedef BSTArray<BSTTuple<uint32_t, Modifiers>, BSTArrayHeapAllocator> ModifierArray;

	bool Compare(const ActorValueStorage& arSource) const;

	BaseValueArray BaseValuesA;             // 0x00
	ModifierArray ModifiersA;               // 0x18
	mutable BSReadWriteLock AVLock;         // 0x30
};

// src: PC_PDB_2019 0x140e264c0
bool ActorValueStorage::Compare(const ActorValueStorage& arSource) const
{
	// The storage keeps its arrays under the lock, so hold it for the whole walk.
	BSReadLockGuard kGuard(&AVLock);

	// bSame holds "every key and value matched so far"; the caller is told whether
	// anything differs, so the answer is its negation.
	bool bSame;
	if (arSource.BaseValuesA.base.size != BaseValuesA.base.size
		|| arSource.ModifiersA.base.size != ModifiersA.base.size)
	{
		bSame = false;
	}
	else
	{
		bSame = true;
		for (uint32_t i = 0; i < BaseValuesA.base.size && bSame; ++i)
			bSame = BaseValuesA[i] == arSource.BaseValuesA[i];

		if (bSame)
		{
			for (uint32_t j = 0; j < ModifiersA.base.size && bSame; ++j)
				bSame = ModifiersA[j] == arSource.ModifiersA[j];
		}
	}

	return !bSame;
}
}   // namespace f4m_140e264c0
