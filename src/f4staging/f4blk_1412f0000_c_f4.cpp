// src/f4staging/f4blk_1412f0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1412fcbf0
namespace f4m_1412fcbf0 {
void FUN_1412ff160(void* apEntry);

namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSIntrusiveRefCounted: one volatile 32-bit count)
class BSIntrusiveRefCounted
{
public:
	unsigned int IncRef() { return _InterlockedIncrement((long*)&uiRefCount); }
	unsigned int DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }

	volatile unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
	template <class T>
	static void Acquire(T* apPtr) { apPtr->IncRef(); }
	template <class T>
	static __forceinline void Release(T* apPtr)
	{
		if (apPtr->DecRef() == 0)
			delete apPtr;
	}
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pPtr(0) {}
	~BSTSmartPointer()
	{
		if (pPtr)
			RefManager::Release(pPtr);
	}
	BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
	{
		T* pNew = arRHS.pPtr;
		if (pPtr != pNew)
		{
			T* pOld = pPtr;
			pPtr = pNew;
			if (pNew)
				RefManager::Acquire(pNew);
			if (pOld)
				RefManager::Release(pOld);
		}
		return *this;
	}
	T* operator->() const { return pPtr; }
	bool operator!() const { return pPtr == 0; }

	T* pPtr;
};

namespace BSScript
{
	class Object;
	class IObjectHandlePolicy
	{
	public:
		virtual ~IObjectHandlePolicy();
		virtual bool HandleIsType(unsigned int auiType, unsigned __int64 ahHandle) const = 0;
		virtual bool GetHandleType(unsigned __int64 ahHandle, unsigned int& aruiType) const = 0;
		virtual bool IsHandleLoaded(unsigned __int64 ahHandle) const = 0;
		virtual bool IsHandleObjectAvailable(unsigned __int64 ahHandle) const = 0;
		virtual bool ShouldAttemptToCleanHandle(unsigned __int64 ahHandle) const = 0;
		virtual unsigned __int64 EmptyHandle() const = 0;
	};
}

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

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

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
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

	struct AlwaysMatchFunctor
	{
		bool operator()(const Value&) const { return true; }
	};

	template <class Functor>
	bool ConditionalRemoveAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, Functor& arFunctor)
	{
		bool bRemoved = false;
		if (apEntries)
		{
			Entry* pEntry = &apEntries[auiHash & (uiCapacity - 1)];
			if (pEntry->pNext)
			{
				Entry* pPrev = 0;
				do
				{
					if (pEntry->key == akKey)
					{
						if (arFunctor(pEntry->value))
						{
							bRemoved = true;
							Entry* pNext = pEntry->pNext;
							if (pNext == pSentinel)
							{
								if (pPrev)
									pPrev->pNext = const_cast<Entry*>(pSentinel);
								FUN_1412ff160(pEntry);
							}
							else
							{
								FUN_1412ff160(pEntry);
								memcpy_s(pEntry, sizeof(Entry), pNext, sizeof(Entry));
								pNext->pNext = 0;
							}
							++uiFree;
						}
						break;
					}
					pPrev = pEntry;
					pEntry = pEntry->pNext;
				} while (pEntry != pSentinel);
			}
		}
		return bRemoved;
	}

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

	bool Remove(const Key& akKey)
	{
		unsigned int uiHash = this->GetHash(akKey);
		AlwaysMatchFunctor kFunctor;
		return ConditionalRemoveAt(kAllocator.pEntries, uiHash, akKey, kFunctor);
	}

	unsigned int QSize() const { return uiCapacity - uiFree; }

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
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
	typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
		BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap
{
public:
	typedef typename Table<Key, Value>::Table TableType;

	unsigned __int64 uiPad;
	TableType kTable;
};

namespace GameScript
{
	namespace Internal
	{
		class HitRegistrationList : public BSIntrusiveRefCounted
		{
		public:
			~HitRegistrationList();
			void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }

			void RemoveAllRegistrations(const BSTSmartPointer<BSScript::Object>& apObject);
			bool IsEmpty() const { return Registrations.kTable.QSize() == 0; }

			BSTHashMap<BSTSmartPointer<BSScript::Object>, void*, BSTDefaultScatterTable> Registrations;   // +0x08
		};
	}
}

// BSTScatterTableBase<Object -> HitFilterSet>::KillTable<void (const K&, const V&)> and its no-op callback
void FUN_1413033b0(const BSTSmartPointer<BSScript::Object>& akKey, void* const& akValue);
void FUN_1412f9b80(void* apTable, void (*apfnDestroy)(const BSTSmartPointer<BSScript::Object>&, void* const&), bool abFree);

inline GameScript::Internal::HitRegistrationList::~HitRegistrationList()
{
	FUN_1412f9b80(&Registrations.kTable, FUN_1413033b0, true);
}

typedef BSTHashMap<unsigned __int64, BSTSmartPointer<GameScript::Internal::HitRegistrationList>, BSTDefaultScatterTable> HitMap_t;

struct RemoveObjectClosure_1412fcbf0
{
	const BSTSmartPointer<BSScript::Object>* pObject;
};

// ConditionalRemoveImpl<lambda> (folded with the MagicEffectApplyRegistrationList copy)
void FUN_1412f6360(HitMap_t::TableType* apTable, const RemoveObjectClosure_1412fcbf0& arFunctor);

// src: PC_PDB_2019 0x1412fcbf0
void FUN_1412fcbf0(const BSTSmartPointer<BSScript::Object>& apObject, unsigned __int64 ahTarget, const BSScript::IObjectHandlePolicy& aHandlePolicy, HitMap_t& arMap)
{
	if (ahTarget != aHandlePolicy.EmptyHandle())
	{
		BSTSmartPointer<GameScript::Internal::HitRegistrationList> spList;
		if (arMap.kTable.GetAt(ahTarget, spList))
		{
			bool bRemove = !spList;
			if (!bRemove)
			{
				spList->RemoveAllRegistrations(apObject);
				bRemove = spList->IsEmpty();
			}
			if (bRemove)
				arMap.kTable.Remove(ahTarget);
		}
	}
	else
	{
		RemoveObjectClosure_1412fcbf0 kFunctor = { &apObject };
		FUN_1412f6360(&arMap.kTable, kFunctor);
	}
}
}   // namespace f4m_1412fcbf0

// @f4 0x1412fcd60
namespace f4m_1412fcd60 {
void FUN_1412ff1d0(void* apEntry);

namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSIntrusiveRefCounted: one volatile 32-bit count)
class BSIntrusiveRefCounted
{
public:
	unsigned int IncRef() { return _InterlockedIncrement((long*)&uiRefCount); }
	unsigned int DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }

	volatile unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
	template <class T>
	static void Acquire(T* apPtr) { apPtr->IncRef(); }
	template <class T>
	static __forceinline void Release(T* apPtr)
	{
		if (apPtr->DecRef() == 0)
			delete apPtr;
	}
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pPtr(0) {}
	~BSTSmartPointer()
	{
		if (pPtr)
			RefManager::Release(pPtr);
	}
	BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
	{
		T* pNew = arRHS.pPtr;
		if (pPtr != pNew)
		{
			T* pOld = pPtr;
			pPtr = pNew;
			if (pNew)
				RefManager::Acquire(pNew);
			if (pOld)
				RefManager::Release(pOld);
		}
		return *this;
	}
	T* operator->() const { return pPtr; }
	bool operator!() const { return pPtr == 0; }

	T* pPtr;
};

namespace BSScript
{
	class Object;
	class IObjectHandlePolicy
	{
	public:
		virtual ~IObjectHandlePolicy();
		virtual bool HandleIsType(unsigned int auiType, unsigned __int64 ahHandle) const = 0;
		virtual bool GetHandleType(unsigned __int64 ahHandle, unsigned int& aruiType) const = 0;
		virtual bool IsHandleLoaded(unsigned __int64 ahHandle) const = 0;
		virtual bool IsHandleObjectAvailable(unsigned __int64 ahHandle) const = 0;
		virtual bool ShouldAttemptToCleanHandle(unsigned __int64 ahHandle) const = 0;
		virtual unsigned __int64 EmptyHandle() const = 0;
	};
}

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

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

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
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

	struct AlwaysMatchFunctor
	{
		bool operator()(const Value&) const { return true; }
	};

	template <class Functor>
	bool ConditionalRemoveAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, Functor& arFunctor)
	{
		bool bRemoved = false;
		if (apEntries)
		{
			Entry* pEntry = &apEntries[auiHash & (uiCapacity - 1)];
			if (pEntry->pNext)
			{
				Entry* pPrev = 0;
				do
				{
					if (pEntry->key == akKey)
					{
						if (arFunctor(pEntry->value))
						{
							bRemoved = true;
							Entry* pNext = pEntry->pNext;
							if (pNext == pSentinel)
							{
								if (pPrev)
									pPrev->pNext = const_cast<Entry*>(pSentinel);
								FUN_1412ff1d0(pEntry);
							}
							else
							{
								FUN_1412ff1d0(pEntry);
								memcpy_s(pEntry, sizeof(Entry), pNext, sizeof(Entry));
								pNext->pNext = 0;
							}
							++uiFree;
						}
						break;
					}
					pPrev = pEntry;
					pEntry = pEntry->pNext;
				} while (pEntry != pSentinel);
			}
		}
		return bRemoved;
	}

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

	bool Remove(const Key& akKey)
	{
		unsigned int uiHash = this->GetHash(akKey);
		AlwaysMatchFunctor kFunctor;
		return ConditionalRemoveAt(kAllocator.pEntries, uiHash, akKey, kFunctor);
	}

	unsigned int QSize() const { return uiCapacity - uiFree; }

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
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
	typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
		BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap
{
public:
	typedef typename Table<Key, Value>::Table TableType;

	unsigned __int64 uiPad;
	TableType kTable;
};

namespace GameScript
{
	namespace Internal
	{
		class MagicEffectApplyRegistrationList : public BSIntrusiveRefCounted
		{
		public:
			~MagicEffectApplyRegistrationList();
			void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }

			void RemoveAllRegistrations(const BSTSmartPointer<BSScript::Object>& apObject);
			bool IsEmpty() const { return Registrations.kTable.QSize() == 0; }

			BSTHashMap<BSTSmartPointer<BSScript::Object>, void*, BSTDefaultScatterTable> Registrations;   // +0x08
		};
	}
}

// BSTScatterTableBase<Object -> MagicEffectApplyFilterSet>::KillTable<void (const K&, const V&)> and its no-op callback
void FUN_1413033c0(const BSTSmartPointer<BSScript::Object>& akKey, void* const& akValue);
void FUN_1412f9d00(void* apTable, void (*apfnDestroy)(const BSTSmartPointer<BSScript::Object>&, void* const&), bool abFree);

inline GameScript::Internal::MagicEffectApplyRegistrationList::~MagicEffectApplyRegistrationList()
{
	FUN_1412f9d00(&Registrations.kTable, FUN_1413033c0, true);
}

typedef BSTHashMap<unsigned __int64, BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList>, BSTDefaultScatterTable> MagicEffectApplyMap_t;

struct RemoveObjectClosure_1412fcd60
{
	const BSTSmartPointer<BSScript::Object>* pObject;
};

// ConditionalRemoveImpl<lambda> (folded with the MagicEffectApplyRegistrationList copy)
void FUN_1412f5530(MagicEffectApplyMap_t::TableType* apTable, const RemoveObjectClosure_1412fcd60& arFunctor);

// src: PC_PDB_2019 0x1412fcd60
void FUN_1412fcd60(const BSTSmartPointer<BSScript::Object>& apObject, unsigned __int64 ahTarget, const BSScript::IObjectHandlePolicy& aHandlePolicy, MagicEffectApplyMap_t& arMap)
{
	if (ahTarget != aHandlePolicy.EmptyHandle())
	{
		BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList> spList;
		if (arMap.kTable.GetAt(ahTarget, spList))
		{
			bool bRemove = !spList;
			if (!bRemove)
			{
				spList->RemoveAllRegistrations(apObject);
				bRemove = spList->IsEmpty();
			}
			if (bRemove)
				arMap.kTable.Remove(ahTarget);
		}
	}
	else
	{
		RemoveObjectClosure_1412fcd60 kFunctor = { &apObject };
		FUN_1412f5530(&arMap.kTable, kFunctor);
	}
}
}   // namespace f4m_1412fcd60

// @f4 0x1412fced0
namespace f4m_1412fced0 {
void FUN_1412ff240(void* apEntry);

namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSIntrusiveRefCounted: one volatile 32-bit count)
class BSIntrusiveRefCounted
{
public:
	unsigned int IncRef() { return _InterlockedIncrement((long*)&uiRefCount); }
	unsigned int DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }

	volatile unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
	template <class T>
	static void Acquire(T* apPtr) { apPtr->IncRef(); }
	template <class T>
	static __forceinline void Release(T* apPtr)
	{
		if (apPtr->DecRef() == 0)
			delete apPtr;
	}
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pPtr(0) {}
	~BSTSmartPointer()
	{
		if (pPtr)
			RefManager::Release(pPtr);
	}
	BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
	{
		T* pNew = arRHS.pPtr;
		if (pPtr != pNew)
		{
			T* pOld = pPtr;
			pPtr = pNew;
			if (pNew)
				RefManager::Acquire(pNew);
			if (pOld)
				RefManager::Release(pOld);
		}
		return *this;
	}
	T* operator->() const { return pPtr; }
	bool operator!() const { return pPtr == 0; }

	T* pPtr;
};

namespace BSScript
{
	class Object;
	class IObjectHandlePolicy
	{
	public:
		virtual ~IObjectHandlePolicy();
		virtual bool HandleIsType(unsigned int auiType, unsigned __int64 ahHandle) const = 0;
		virtual bool GetHandleType(unsigned __int64 ahHandle, unsigned int& aruiType) const = 0;
		virtual bool IsHandleLoaded(unsigned __int64 ahHandle) const = 0;
		virtual bool IsHandleObjectAvailable(unsigned __int64 ahHandle) const = 0;
		virtual bool ShouldAttemptToCleanHandle(unsigned __int64 ahHandle) const = 0;
		virtual unsigned __int64 EmptyHandle() const = 0;
	};
}

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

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

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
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

	struct AlwaysMatchFunctor
	{
		bool operator()(const Value&) const { return true; }
	};

	template <class Functor>
	bool ConditionalRemoveAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, Functor& arFunctor)
	{
		bool bRemoved = false;
		if (apEntries)
		{
			Entry* pEntry = &apEntries[auiHash & (uiCapacity - 1)];
			if (pEntry->pNext)
			{
				Entry* pPrev = 0;
				do
				{
					if (pEntry->key == akKey)
					{
						if (arFunctor(pEntry->value))
						{
							bRemoved = true;
							Entry* pNext = pEntry->pNext;
							if (pNext == pSentinel)
							{
								if (pPrev)
									pPrev->pNext = const_cast<Entry*>(pSentinel);
								FUN_1412ff240(pEntry);
							}
							else
							{
								FUN_1412ff240(pEntry);
								memcpy_s(pEntry, sizeof(Entry), pNext, sizeof(Entry));
								pNext->pNext = 0;
							}
							++uiFree;
						}
						break;
					}
					pPrev = pEntry;
					pEntry = pEntry->pNext;
				} while (pEntry != pSentinel);
			}
		}
		return bRemoved;
	}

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

	bool Remove(const Key& akKey)
	{
		unsigned int uiHash = this->GetHash(akKey);
		AlwaysMatchFunctor kFunctor;
		return ConditionalRemoveAt(kAllocator.pEntries, uiHash, akKey, kFunctor);
	}

	unsigned int QSize() const { return uiCapacity - uiFree; }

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
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
	typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
		BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap
{
public:
	typedef typename Table<Key, Value>::Table TableType;

	unsigned __int64 uiPad;
	TableType kTable;
};

namespace GameScript
{
	namespace Internal
	{
		class RadiationDamageRegistrationList : public BSIntrusiveRefCounted
		{
		public:
			~RadiationDamageRegistrationList();
			void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }

			void RemoveAllRegistrations(const BSTSmartPointer<BSScript::Object>& apObject);
			bool IsEmpty() const { return Registrations.kTable.QSize() == 0; }

			BSTHashMap<BSTSmartPointer<BSScript::Object>, void*, BSTDefaultScatterTable> Registrations;   // +0x08
		};
	}
}

// BSTScatterTableBase<Object -> RadiationDamageFilterSet>::KillTable<void (const K&, const V&)> and its no-op callback
void FUN_1413033a0(const BSTSmartPointer<BSScript::Object>& akKey, void* const& akValue);
void FUN_1412f9a60(void* apTable, void (*apfnDestroy)(const BSTSmartPointer<BSScript::Object>&, void* const&), bool abFree);

inline GameScript::Internal::RadiationDamageRegistrationList::~RadiationDamageRegistrationList()
{
	FUN_1412f9a60(&Registrations.kTable, FUN_1413033a0, true);
}

typedef BSTHashMap<unsigned __int64, BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList>, BSTDefaultScatterTable> RadiationDamageMap_t;

struct RemoveObjectClosure_1412fced0
{
	const BSTSmartPointer<BSScript::Object>* pObject;
};

// ConditionalRemoveImpl<lambda> (folded with the MagicEffectApplyRegistrationList copy)
void FUN_1412f5760(RadiationDamageMap_t::TableType* apTable, const RemoveObjectClosure_1412fced0& arFunctor);

// src: PC_PDB_2019 0x1412fced0
void FUN_1412fced0(const BSTSmartPointer<BSScript::Object>& apObject, unsigned __int64 ahTarget, const BSScript::IObjectHandlePolicy& aHandlePolicy, RadiationDamageMap_t& arMap)
{
	if (ahTarget != aHandlePolicy.EmptyHandle())
	{
		BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList> spList;
		if (arMap.kTable.GetAt(ahTarget, spList))
		{
			bool bRemove = !spList;
			if (!bRemove)
			{
				spList->RemoveAllRegistrations(apObject);
				bRemove = spList->IsEmpty();
			}
			if (bRemove)
				arMap.kTable.Remove(ahTarget);
		}
	}
	else
	{
		RemoveObjectClosure_1412fced0 kFunctor = { &apObject };
		FUN_1412f5760(&arMap.kTable, kFunctor);
	}
}
}   // namespace f4m_1412fced0
