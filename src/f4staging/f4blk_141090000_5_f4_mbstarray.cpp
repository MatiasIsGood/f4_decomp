// src/f4staging/f4blk_141090000_5_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <string.h>

// @f4 0x141095360
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141095360 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the writing thread's id, then the lock count).
class BSReadWriteLock
{
public:
	void LockForRead();
	void UnlockRead();

	uint32_t uiWriterThread;
	volatile uint32_t uiLockCount;
};

template <class T>
struct BSAutoLockReadLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForRead(); }
	static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	BSTArray() {}
	~BSTArray()
	{
		if (Allocator::data)
		{
			Allocator::Deallocate();
			size = 0;
		}
	}
};

template <class T>
class BSScrapArray;

template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}

	uint32_t iHandle;
};

class Actor;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class CombatTargetLocationAngle;

class CombatTargetReservation
{
public:
	CombatTargetReservation(unsigned int auiTargetID) : uiTargetID(auiTargetID) {}

	bool FindTargetReservations(BSPointerHandle<Actor> ahActor, unsigned int auiCount, BSScrapArray<CombatTargetLocationAngle>& arAngleArray) const;

	unsigned int uiTargetID;
	BSTArray<unsigned int> ReservationArray;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey, 0);
		return uiHash;
	}
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	bool GetAt(const Key& akKey, Value& arValue) const
	{
		unsigned int uiHash = this->GetHash(akKey);
		const Entry* pFound = 0;
		if (kAllocator.pEntries)
		{
			const Entry* pEntry = &kAllocator.pEntries[uiHash & (uiCapacity - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == akKey)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != pSentinel);
			}
		}
		bool bFound = pFound != 0;
		if (bFound)
			arValue = pFound->value;
		return bFound;
	}

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

typedef BSTScatterTableEntry<unsigned int, CombatTargetReservation*, BSTScatterTableDefaultKVStorage> ReservationEntry;
typedef BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatTargetReservation*, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<ReservationEntry>, 8> > ReservationKernel;

struct ReservationMap_t
{
	unsigned __int64 uiPad;
	ReservationKernel kKernel;
};

class CombatTargetMap
{
public:
	bool FindTargetReservations(unsigned int auiTargetID, BSPointerHandle<Actor> ahActor, unsigned int auiCount, BSScrapArray<CombatTargetLocationAngle>& arAngleArray) const;

	void* vtbl;                          // 0x00
	ReservationMap_t ReservationMap;     // 0x08
	mutable BSReadWriteLock Lock;        // 0x38
};

// src: PC_PDB_2019 0x141095360
bool CombatTargetMap::FindTargetReservations(unsigned int auiTargetID, BSPointerHandle<Actor> ahActor, unsigned int auiCount, BSScrapArray<CombatTargetLocationAngle>& arAngleArray) const
{
	bool bResult;
	BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLocker(Lock);
	CombatTargetReservation* pReservation;
	if (ReservationMap.kKernel.GetAt(auiTargetID, pReservation))
	{
		bResult = pReservation->FindTargetReservations(ahActor, auiCount, arAngleArray);
	}
	else
	{
		CombatTargetReservation kReservation(auiTargetID);
		bResult = kReservation.FindTargetReservations(ahActor, auiCount, arAngleArray);
	}
	return bResult;
}
}   // namespace f4m_141095360
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141095580
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141095580 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the writing thread's id, then the lock count).
class BSReadWriteLock
{
public:
	void LockForRead();
	void UnlockRead();
	void LockForWrite();
	void UnlockWrite();

	uint32_t uiWriterThread;
	volatile uint32_t uiLockCount;
};

template <class T>
struct BSAutoLockReadLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForRead(); }
	static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForWrite(); }
	static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// MemoryManager::UpdateInitState(char*, unsigned int*), protected static in the game.
void FUN_141b0f450(char* apBuffer, unsigned int* apFence);

inline MemoryManager& GetMemoryManager_141095580()
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
	return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	BSTArray() {}
	~BSTArray()
	{
		if (Allocator::data)
		{
			Allocator::Deallocate();
			size = 0;
		}
	}
};

template <class T>
class BSScrapArray;

template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}

	uint32_t iHandle;
};

class Actor;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class CombatTargetLocationAngle;
class CombatTargetLocation;

class CombatTargetReservation
{
public:
	CombatTargetReservation(unsigned int auiTargetID) : uiTargetID(auiTargetID) {}

	void* operator new(size_t uiSize) { return GetMemoryManager_141095580().Allocate(uiSize, 0, false); }

	bool FindTargetReservations(BSPointerHandle<Actor> ahActor, unsigned int auiCount, BSScrapArray<CombatTargetLocationAngle>& arAngleArray) const;
	CombatTargetLocation* ReserveTarget(BSPointerHandle<Actor> ahActor, const CombatTargetLocationAngle& arAngle, const NiPoint3& arLocationOffset);

	unsigned int uiTargetID;
	BSTArray<unsigned int> ReservationArray;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey, 0);
		return uiHash;
	}
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	bool GetAt(const Key& akKey, Value& arValue) const
	{
		return GetAt(kAllocator.pEntries, this->GetHash(akKey), akKey, arValue);
	}
	bool GetAt(const Entry* apEntries, unsigned int uiHash, const Key& akKey, Value& arValue) const
	{
		const Entry* pFound = 0;
		if (apEntries)
		{
			const Entry* pEntry = &apEntries[uiHash & (uiCapacity - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == akKey)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != pSentinel);
			}
		}
		bool bFound = pFound != 0;
		if (bFound)
		{
			Value* pValue = &arValue;
			*pValue = pFound->value;
		}
		return bFound;
	}

	struct NoOpPreviousValueFunctor
	{
	};

	template <class Functor>
	bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, const Value& akValue, Functor& arFunctor);

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

	__forceinline bool SetAtImpl(unsigned int uiHash, const Key& akKey, const Value& akValue)
	{
		NoOpPreviousValueFunctor kFunctor;
		while (!BSTScatterTableKernel<Traits>::SetAt(this->kAllocator.pEntries, uiHash, akKey, akValue, kFunctor))
			Rehash();
		return true;
	}

	__forceinline bool SetAt(const Key& akKey, Value akValue, Key akHashKey)
	{
		return SetAtImpl(this->GetHash(akHashKey), akKey, akValue);
	}

private:
	void Rehash();
};

typedef BSTScatterTableEntry<unsigned int, CombatTargetReservation*, BSTScatterTableDefaultKVStorage> ReservationEntry;
typedef BSTScatterTableTraits<unsigned int, CombatTargetReservation*, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<ReservationEntry>, 8> ReservationTraits;
typedef BSTScatterTableBase<ReservationTraits> ReservationKernel;

struct ReservationMap_t
{
	unsigned __int64 uiPad;
	ReservationKernel kKernel;
};

class CombatTargetMap
{
public:
	CombatTargetLocation* ReserveTarget(unsigned int auiTargetID, BSPointerHandle<Actor> ahActor, const CombatTargetLocationAngle& arAngle, const NiPoint3& arLocationOffset);

	void* vtbl;                          // 0x00
	ReservationMap_t ReservationMap;     // 0x08
	mutable BSReadWriteLock Lock;        // 0x38
};

// src: PC_PDB_2019 0x141095580
CombatTargetLocation* CombatTargetMap::ReserveTarget(unsigned int auiTargetID, BSPointerHandle<Actor> ahActor, const CombatTargetLocationAngle& arAngle, const NiPoint3& arLocationOffset)
{
	unsigned int uiTargetID = auiTargetID;
	BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLocker(Lock);
	CombatTargetReservation* pReservation;
	if (!ReservationMap.kKernel.GetAt(uiTargetID, pReservation))
	{
		pReservation = new CombatTargetReservation(uiTargetID);
		ReservationMap.kKernel.SetAt(auiTargetID, pReservation, uiTargetID);
	}
	return pReservation->ReserveTarget(ahActor, arAngle, arLocationOffset);
}
}   // namespace f4m_141095580
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141095750
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141095750 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the writing thread's id, then the lock count).
class BSReadWriteLock
{
public:
	void LockForRead();
	void UnlockRead();
	void LockForWrite();
	void UnlockWrite();

	uint32_t uiWriterThread;
	volatile uint32_t uiLockCount;
};

template <class T>
struct BSAutoLockReadLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForRead(); }
	static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForWrite(); }
	static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// MemoryManager::UpdateInitState(char*, unsigned int*), protected static in the game.
void FUN_141b0f450(char* apBuffer, unsigned int* apFence);

inline MemoryManager& GetMemoryManager_141095580()
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
	return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	BSTArray() {}
	~BSTArray()
	{
		if (Allocator::data)
		{
			Allocator::Deallocate();
			size = 0;
		}
	}
};

template <class T>
class BSScrapArray;

template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}

	uint32_t iHandle;
};

class Actor;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class CombatTargetLocationAngle;
class CombatTargetLocation
{
public:
	unsigned int QTargetID() const { return uiTargetID; }

	unsigned char aucUnknown00[0x14];    // meaning unknown
	unsigned int uiTargetID;             // 0x14
};

class CombatTargetReservation
{
public:
	CombatTargetReservation(unsigned int auiTargetID) : uiTargetID(auiTargetID) {}

	void* operator new(size_t uiSize) { return GetMemoryManager_141095580().Allocate(uiSize, 0, false); }
	void operator delete(void* apMemory) { GetMemoryManager_141095580().Deallocate(apMemory, false); }

	bool FindTargetReservations(BSPointerHandle<Actor> ahActor, unsigned int auiCount, BSScrapArray<CombatTargetLocationAngle>& arAngleArray) const;
	~CombatTargetReservation() {}

	bool UnreserveTarget(CombatTargetLocation* apTargetLocation);

	unsigned int uiTargetID;
	BSTArray<unsigned int> ReservationArray;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey, 0);
		return uiHash;
	}
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	bool GetAt(const Key& akKey, Value& arValue) const
	{
		return GetAt(kAllocator.pEntries, this->GetHash(akKey), akKey, arValue);
	}
	bool GetAt(const Entry* apEntries, unsigned int uiHash, const Key& akKey, Value& arValue) const
	{
		const Entry* pFound = 0;
		if (apEntries)
		{
			const Entry* pEntry = &apEntries[uiHash & (uiCapacity - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == akKey)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != pSentinel);
			}
		}
		bool bFound = pFound != 0;
		if (bFound)
			arValue = pFound->value;
		return bFound;
	}

	struct NoOpPreviousValueFunctor
	{
	};

	template <class Functor>
	bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, const Value& akValue, Functor& arFunctor);

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

	__forceinline void Remove(const Key& akKey)
	{
		unsigned int uiHash = this->GetHash(akKey);
		if (this->kAllocator.pEntries)
		{
			typename BSTScatterTableKernel<Traits>::Entry* pEntry = &this->kAllocator.pEntries[uiHash & (this->uiCapacity - 1)];
			if (pEntry->pNext)
			{
				typename BSTScatterTableKernel<Traits>::Entry* pPrev = 0;
				do
				{
					if (pEntry->key == akKey)
					{
						typename BSTScatterTableKernel<Traits>::Entry* pNext = pEntry->pNext;
						if (pNext == this->pSentinel)
						{
							if (pPrev)
								pPrev->pNext = this->pSentinel;
							pEntry->pNext = 0;
						}
						else
						{
							pEntry->pNext = 0;
							memcpy_s(pEntry, sizeof(*pEntry), pNext, sizeof(*pEntry));
							pNext->pNext = 0;
						}
						++this->uiFree;
						break;
					}
					pPrev = pEntry;
					pEntry = pEntry->pNext;
				} while (pEntry != this->pSentinel);
			}
		}
	}

	__forceinline bool SetAtImpl(const Key& akKey, const Value& akValue)
	{
		NoOpPreviousValueFunctor kFunctor;
		unsigned int uiHash = this->GetHash(akKey);
		while (!BSTScatterTableKernel<Traits>::SetAt(this->kAllocator.pEntries, uiHash, akKey, akValue, kFunctor))
			Rehash();
		return true;
	}

	__forceinline bool SetAt(const Key& akKey, Value akValue)
	{
		return SetAtImpl(akKey, akValue);
	}

private:
	void Rehash();
};

typedef BSTScatterTableEntry<unsigned int, CombatTargetReservation*, BSTScatterTableDefaultKVStorage> ReservationEntry;
typedef BSTScatterTableTraits<unsigned int, CombatTargetReservation*, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<ReservationEntry>, 8> ReservationTraits;
typedef BSTScatterTableBase<ReservationTraits> ReservationKernel;

struct ReservationMap_t
{
	unsigned __int64 uiPad;
	ReservationKernel kKernel;
};

class CombatTargetMap
{
public:
	void UnreserveTarget(CombatTargetLocation* apTargetLocation);

	void* vtbl;                          // 0x00
	ReservationMap_t ReservationMap;     // 0x08
	mutable BSReadWriteLock Lock;        // 0x38
};

// src: PC_PDB_2019 0x141095750
void CombatTargetMap::UnreserveTarget(CombatTargetLocation* apTargetLocation)
{
	BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLocker(Lock);
	CombatTargetReservation* pReservation;
	if (ReservationMap.kKernel.GetAt(apTargetLocation->QTargetID(), pReservation))
	{
		if (pReservation->UnreserveTarget(apTargetLocation))
		{
			delete pReservation;
			ReservationMap.kKernel.Remove(apTargetLocation->QTargetID());
		}
	}
}
}   // namespace f4m_141095750
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1410958c0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1410958c0 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the writing thread's id, then the lock count).
class BSReadWriteLock
{
public:
	void LockForRead();
	void UnlockRead();
	void LockForWrite();
	void UnlockWrite();

	uint32_t uiWriterThread;
	volatile uint32_t uiLockCount;
};

template <class T>
struct BSAutoLockReadLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForRead(); }
	static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForWrite(); }
	static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// MemoryManager::UpdateInitState(char*, unsigned int*), protected static in the game.
void FUN_141b0f450(char* apBuffer, unsigned int* apFence);

inline MemoryManager& GetMemoryManager_141095580()
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
	return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	BSTArray() {}
	~BSTArray()
	{
		if (Allocator::data)
		{
			Allocator::Deallocate();
			size = 0;
		}
	}
};

template <class T>
class BSScrapArray;

template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}

	uint32_t iHandle;
};

class Actor;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class CombatTargetLocationAngle;
class CombatTargetLocation
{
public:
	unsigned int QTargetID() const { return uiTargetID; }

	unsigned char aucUnknown00[0x14];    // meaning unknown
	unsigned int uiTargetID;             // 0x14
};

class CombatTargetReservation
{
public:
	CombatTargetReservation(unsigned int auiTargetID) : uiTargetID(auiTargetID) {}

	void* operator new(size_t uiSize) { return GetMemoryManager_141095580().Allocate(uiSize, 0, false); }

	bool FindTargetReservations(BSPointerHandle<Actor> ahActor, unsigned int auiCount, BSScrapArray<CombatTargetLocationAngle>& arAngleArray) const;
	bool ReserveTarget(CombatTargetLocation* apTargetLocation);

	unsigned int uiTargetID;
	BSTArray<unsigned int> ReservationArray;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey, 0);
		return uiHash;
	}
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	bool GetAt(const Key& akKey, Value& arValue) const
	{
		return GetAt(kAllocator.pEntries, this->GetHash(akKey), akKey, arValue);
	}
	bool GetAt(const Entry* apEntries, unsigned int uiHash, const Key& akKey, Value& arValue) const
	{
		const Entry* pFound = 0;
		if (apEntries)
		{
			const Entry* pEntry = &apEntries[uiHash & (uiCapacity - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == akKey)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != pSentinel);
			}
		}
		bool bFound = pFound != 0;
		if (bFound)
		{
			Value* pValue = &arValue;
			*pValue = pFound->value;
		}
		return bFound;
	}

	struct NoOpPreviousValueFunctor
	{
	};

	template <class Functor>
	bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, const Value& akValue, Functor& arFunctor);

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

	__forceinline bool SetAtImpl(const Key& akKey, const Value& akValue)
	{
		NoOpPreviousValueFunctor kFunctor;
		unsigned int uiHash = this->GetHash(akKey);
		while (!BSTScatterTableKernel<Traits>::SetAt(this->kAllocator.pEntries, uiHash, akKey, akValue, kFunctor))
			Rehash();
		return true;
	}

	__forceinline bool SetAt(const Key& akKey, Value akValue)
	{
		return SetAtImpl(akKey, akValue);
	}

private:
	void Rehash();
};

typedef BSTScatterTableEntry<unsigned int, CombatTargetReservation*, BSTScatterTableDefaultKVStorage> ReservationEntry;
typedef BSTScatterTableTraits<unsigned int, CombatTargetReservation*, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<ReservationEntry>, 8> ReservationTraits;
typedef BSTScatterTableBase<ReservationTraits> ReservationKernel;

struct ReservationMap_t
{
	unsigned __int64 uiPad;
	ReservationKernel kKernel;
};

class CombatTargetMap
{
public:
	bool ReserveTarget(CombatTargetLocation* apTargetLocation);

	void* vtbl;                          // 0x00
	ReservationMap_t ReservationMap;     // 0x08
	mutable BSReadWriteLock Lock;        // 0x38
};

// src: PC_PDB_2019 0x1410958c0
bool CombatTargetMap::ReserveTarget(CombatTargetLocation* apTargetLocation)
{
	BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLocker(Lock);
	CombatTargetReservation* pReservation;
	if (!ReservationMap.kKernel.GetAt(apTargetLocation->QTargetID(), pReservation))
	{
		pReservation = new CombatTargetReservation(apTargetLocation->QTargetID());
		ReservationMap.kKernel.SetAt(apTargetLocation->QTargetID(), pReservation);
	}
	return pReservation->ReserveTarget(apTargetLocation);
}
}   // namespace f4m_1410958c0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
