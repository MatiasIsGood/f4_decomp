// src/f4staging/f4blk_141330000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x14133a210
namespace f4m_14133a210 {
namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);

	// BSFixedString keys hash by their pool entry pointer.
	inline void GenerateCRC(unsigned int& aruiCRC, const BSFixedString& akString, unsigned int auiSeed)
	{
		GenerateCRC(aruiCRC, *(const unsigned __int64*)&akString, auiSeed);
	}
}

// The scatter tables' end-of-chain marker (pack data_names: deadbeef).
extern char DAT_14380b50c;

// src: PC_PDB_2019 (BSIntrusiveRefCounted: one volatile 32-bit count)
class BSIntrusiveRefCounted
{
public:
	BSIntrusiveRefCounted() : uiRefCount(0) {}
	unsigned int IncRef() { return _InterlockedIncrement((long*)&uiRefCount); }
	unsigned int DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }

	unsigned int uiRefCount;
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
	BSTSmartPointer(const BSTSmartPointer& arRHS) : pPtr(arRHS.pPtr)
	{
		if (pPtr)
			RefManager::Acquire(pPtr);
	}
	~BSTSmartPointer()
	{
		if (pPtr)
			RefManager::Release(pPtr);
	}
	BSTSmartPointer& operator=(T* apRHS)
	{
		if (pPtr != apRHS)
		{
			if (apRHS)
				RefManager::Acquire(apRHS);
			T* pOld = pPtr;
			pPtr = apRHS;
			if (pOld)
				RefManager::Release(pOld);
		}
		return *this;
	}
	BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
	{
		if (pPtr != arRHS.pPtr)
		{
			T* pNew = arRHS.pPtr;
			if (pNew)
				RefManager::Acquire(pNew);
			T* pOld = pPtr;
			pPtr = pNew;
			if (pOld)
				RefManager::Release(pOld);
		}
		return *this;
	}
	T* operator->() const { return pPtr; }
	T& operator*() const { return *pPtr; }
	bool operator!() const { return pPtr == 0; }

	T* pPtr;
};

namespace BSScript
{
	class Object;
}

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : key(akKey), value(akValue), pNext(apNext) {}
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

inline bool operator==(const BSFixedString& akLHS, const BSFixedString& akRHS)
{
	return akLHS.pData == akRHS.pData;
}

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	BSTScatterTableHeapAllocator() : pEntries(0) {}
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

	struct NoOpPreviousValueFunctor
	{
		void operator()(const Value&) {}
	};

	BSTScatterTableKernel() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((const Entry*)&DAT_14380b50c) {}

	template <class Functor>
	bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, const Value& akValue, Functor& arFunctor)
	{
		if (!apEntries)
			return false;
		Entry* pEntry = &apEntries[auiHash & (uiCapacity - 1)];
		if (!pEntry->pNext)
		{
			new (pEntry) Entry(akKey, akValue, const_cast<Entry*>(pSentinel));
			--uiFree;
			return true;
		}
		Entry* pCurrent = pEntry;
		do
		{
			if (pCurrent->key == akKey)
			{
				arFunctor(pCurrent->value);
				pCurrent->value = akValue;
				return true;
			}
			pCurrent = pCurrent->pNext;
		} while (pCurrent != pSentinel);

		Entry* pNew = GetNewEntry(apEntries);
		if (!pNew)
			return false;
		Entry* pHome = &apEntries[this->GetHash(pEntry->key) & (uiCapacity - 1)];
		if (pEntry == pHome)
		{
			new (pNew) Entry(akKey, akValue, pEntry->pNext);
			pEntry->pNext = pNew;
		}
		else
		{
			Entry* pPrev = pHome;
			while (pPrev->pNext != pEntry)
				pPrev = pPrev->pNext;
			memcpy_s(pNew, sizeof(Entry), pEntry, sizeof(Entry));
			pPrev->pNext = pNew;
			new (pEntry) Entry(akKey, akValue, const_cast<Entry*>(pSentinel));
		}
		return true;
	}

	Entry* GetNewEntry(Entry* apEntries);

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
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;

	__forceinline bool Insert(const Key& akKey, const Value& akValue)
	{
		return SetAt(akKey, akValue);
	}

	__forceinline bool SetAt(const Key& akKey, const Value& akValue)
	{
		return SetAtImpl(akKey, akValue);
	}

protected:
	__forceinline bool SetAtImpl(const Key& akKey, const Value& akValue)
	{
		unsigned int uiHash = this->GetHash(akKey);
		typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kFunctor;
		while (!BSTScatterTableKernel<Traits>::SetAt(this->kAllocator.pEntries, uiHash, akKey, akValue, kFunctor))
			Rehash();
		return true;
	}

private:
	void Rehash();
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

// BSTSet<BSTSmartPointer<BSScript::Object>> (BSTSetKeyValuePolicy): only SetAtImpl and KillTable are called
struct ObjectSetTable_14133a210
{
	ObjectSetTable_14133a210() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(&DAT_14380b50c), pEntries(0) {}

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const void* pSentinel;
	unsigned __int64 uiPad18;
	void* pEntries;
};

// BSTScatterTableBase<Object set>::SetAtImpl(const K&, const V&)
bool FUN_141305dd0(ObjectSetTable_14133a210* apTable, const BSTSmartPointer<BSScript::Object>& akKey, const BSTSmartPointer<BSScript::Object>& akValue);
// BSTScatterTableBase<Object set>::KillTable<void (const K&, const V&)> and its no-op callback
void FUN_1413033a0(const BSTSmartPointer<BSScript::Object>& akKey, const BSTSmartPointer<BSScript::Object>& akValue);
void FUN_1412f9a60(ObjectSetTable_14133a210* apTable, void (*apfnDestroy)(const BSTSmartPointer<BSScript::Object>&, const BSTSmartPointer<BSScript::Object>&), bool abFree);

namespace GameScript
{
	namespace Internal
	{
		class EventRegistrationObjectList : public BSIntrusiveRefCounted
		{
		public:
			EventRegistrationObjectList() {}
			~EventRegistrationObjectList() { FUN_1412f9a60(&Registrations.kTable, FUN_1413033a0, true); }
			void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
			void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }

			void AddRegistration(const BSTSmartPointer<BSScript::Object>& apObject) { FUN_141305dd0(&Registrations.kTable, apObject, apObject); }

			struct
			{
				unsigned __int64 uiPad;
				ObjectSetTable_14133a210 kTable;
			} Registrations;   // +0x08
		};
	}
}

typedef BSTHashMap<BSFixedString, BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList>, BSTDefaultScatterTable> EventMap_t;

// <lambda_c69930f6b51bc825379e14b73864906a>: captures the script object by reference
struct Lambda_14133a210
{
	const BSTSmartPointer<BSScript::Object>& rObject;
	void operator()(const BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList>& apList) const
	{
		apList->AddRegistration(rObject);
	}
};

// src: PC_PDB_2019 0x14133a210
void FUN_14133a210(EventMap_t& arMap, const BSFixedString& arKeyToAdd, const Lambda_14133a210& aFunctor)
{
	BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList> pvalue;
	if (!arMap.kTable.GetAt(arKeyToAdd, pvalue) || !pvalue)
	{
		pvalue = new GameScript::Internal::EventRegistrationObjectList;
		arMap.kTable.Insert(arKeyToAdd, pvalue);
	}
	aFunctor(pvalue);
}
}   // namespace f4m_14133a210

// @f4 0x14133a400
namespace f4m_14133a400 {
namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);

	// BSFixedString keys hash by their pool entry pointer.
	inline void GenerateCRC(unsigned int& aruiCRC, const BSFixedString& akString, unsigned int auiSeed)
	{
		GenerateCRC(aruiCRC, *(const unsigned __int64*)&akString, auiSeed);
	}
}

// The scatter tables' end-of-chain marker (pack data_names: deadbeef).
extern char DAT_14380b50c;

// src: PC_PDB_2019 (BSIntrusiveRefCounted: one volatile 32-bit count)
class BSIntrusiveRefCounted
{
public:
	BSIntrusiveRefCounted() : uiRefCount(0) {}
	unsigned int IncRef() { return _InterlockedIncrement((long*)&uiRefCount); }
	unsigned int DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }

	unsigned int uiRefCount;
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
	BSTSmartPointer(const BSTSmartPointer& arRHS) : pPtr(arRHS.pPtr)
	{
		if (pPtr)
			RefManager::Acquire(pPtr);
	}
	~BSTSmartPointer()
	{
		if (pPtr)
			RefManager::Release(pPtr);
	}
	BSTSmartPointer& operator=(T* apRHS)
	{
		if (pPtr != apRHS)
		{
			if (apRHS)
				RefManager::Acquire(apRHS);
			T* pOld = pPtr;
			pPtr = apRHS;
			if (pOld)
				RefManager::Release(pOld);
		}
		return *this;
	}
	BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
	{
		if (pPtr != arRHS.pPtr)
		{
			T* pNew = arRHS.pPtr;
			if (pNew)
				RefManager::Acquire(pNew);
			T* pOld = pPtr;
			pPtr = pNew;
			if (pOld)
				RefManager::Release(pOld);
		}
		return *this;
	}
	T* operator->() const { return pPtr; }
	T& operator*() const { return *pPtr; }
	bool operator!() const { return pPtr == 0; }

	T* pPtr;
};

namespace BSScript
{
	class Object;
}

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : key(akKey), value(akValue), pNext(apNext) {}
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

inline bool operator==(const BSFixedString& akLHS, const BSFixedString& akRHS)
{
	return akLHS.pData == akRHS.pData;
}

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	BSTScatterTableHeapAllocator() : pEntries(0) {}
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

	struct NoOpPreviousValueFunctor
	{
		void operator()(const Value&) {}
	};

	BSTScatterTableKernel() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((const Entry*)&DAT_14380b50c) {}

	template <class Functor>
	bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, const Value& akValue, Functor& arFunctor)
	{
		if (!apEntries)
			return false;
		Entry* pEntry = &apEntries[auiHash & (uiCapacity - 1)];
		if (!pEntry->pNext)
		{
			new (pEntry) Entry(akKey, akValue, const_cast<Entry*>(pSentinel));
			--uiFree;
			return true;
		}
		Entry* pCurrent = pEntry;
		do
		{
			if (pCurrent->key == akKey)
			{
				arFunctor(pCurrent->value);
				pCurrent->value = akValue;
				return true;
			}
			pCurrent = pCurrent->pNext;
		} while (pCurrent != pSentinel);

		Entry* pNew = GetNewEntry(apEntries);
		if (!pNew)
			return false;
		Entry* pHome = &apEntries[this->GetHash(pEntry->key) & (uiCapacity - 1)];
		if (pEntry == pHome)
		{
			new (pNew) Entry(akKey, akValue, pEntry->pNext);
			pEntry->pNext = pNew;
		}
		else
		{
			Entry* pPrev = pHome;
			while (pPrev->pNext != pEntry)
				pPrev = pPrev->pNext;
			memcpy_s(pNew, sizeof(Entry), pEntry, sizeof(Entry));
			pPrev->pNext = pNew;
			new (pEntry) Entry(akKey, akValue, const_cast<Entry*>(pSentinel));
		}
		return true;
	}

	Entry* GetNewEntry(Entry* apEntries);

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
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;

	__forceinline bool Insert(const Key& akKey, const Value& akValue)
	{
		return SetAt(akKey, akValue);
	}

	__forceinline bool SetAt(const Key& akKey, const Value& akValue)
	{
		return SetAtImpl(akKey, akValue);
	}

protected:
	__forceinline bool SetAtImpl(const Key& akKey, const Value& akValue)
	{
		unsigned int uiHash = this->GetHash(akKey);
		typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kFunctor;
		while (!BSTScatterTableKernel<Traits>::SetAt(this->kAllocator.pEntries, uiHash, akKey, akValue, kFunctor))
			Rehash();
		return true;
	}

private:
	void Rehash();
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

// BSTSet<BSTSmartPointer<BSScript::Object>> (BSTSetKeyValuePolicy): only SetAtImpl and KillTable are called
struct ObjectSetTable_14133a400
{
	ObjectSetTable_14133a400() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(&DAT_14380b50c), pEntries(0) {}

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const void* pSentinel;
	unsigned __int64 uiPad18;
	void* pEntries;
};

// BSTScatterTableBase<Object set>::SetAtImpl(const K&, const V&)
bool FUN_141305dd0(ObjectSetTable_14133a400* apTable, const BSTSmartPointer<BSScript::Object>& akKey, const BSTSmartPointer<BSScript::Object>& akValue);
// BSTScatterTableBase<Object set>::KillTable<void (const K&, const V&)> and its no-op callback
void FUN_1413033a0(const BSTSmartPointer<BSScript::Object>& akKey, const BSTSmartPointer<BSScript::Object>& akValue);
void FUN_1412f9a60(ObjectSetTable_14133a400* apTable, void (*apfnDestroy)(const BSTSmartPointer<BSScript::Object>&, const BSTSmartPointer<BSScript::Object>&), bool abFree);

namespace GameScript
{
	namespace Internal
	{
		class EventRegistrationObjectList : public BSIntrusiveRefCounted
		{
		public:
			EventRegistrationObjectList() {}
			~EventRegistrationObjectList() { FUN_1412f9a60(&Registrations.kTable, FUN_1413033a0, true); }
			void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
			void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }

			void AddRegistration(const BSTSmartPointer<BSScript::Object>& apObject) { FUN_141305dd0(&Registrations.kTable, apObject, apObject); }

			struct
			{
				unsigned __int64 uiPad;
				ObjectSetTable_14133a400 kTable;
			} Registrations;   // +0x08
		};
	}
}

typedef BSTHashMap<BSFixedString, BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList>, BSTDefaultScatterTable> EventMap_t;

// <lambda_e1d84dfa17992f3c7a0e3197c3e984a9>: captures the script object by reference
struct Lambda_14133a400
{
	const BSTSmartPointer<BSScript::Object>& rObject;
	void operator()(const BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList>& apList) const
	{
		apList->AddRegistration(rObject);
	}
};

// src: PC_PDB_2019 0x14133a400
void FUN_14133a400(EventMap_t& arMap, const BSFixedString& arKeyToAdd, const Lambda_14133a400& aFunctor)
{
	BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList> pvalue;
	if (!arMap.kTable.GetAt(arKeyToAdd, pvalue) || !pvalue)
	{
		pvalue = new GameScript::Internal::EventRegistrationObjectList;
		arMap.kTable.Insert(arKeyToAdd, pvalue);
	}
	aFunctor(pvalue);
}
}   // namespace f4m_14133a400

// @f4 0x14133a700
namespace f4m_14133a700 {
// Game/Script/EventHandlers/BGSGameScriptMenuEventHandler.cpp

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace BSStringPool
{
class Entry;
}

// src: PC_PDB_2019 (BSFixedString: the pooled string entry; assignment bound in the symbol map)
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arRHS);

    BSStringPool::Entry* pData;
};

namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer; assignment bound in the symbol map)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS);
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSTScatterTable building blocks: an entry is the key/value storage, then the chain pointer)
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    ~BSTScatterTableDefaultKVStorage();

    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTSetKeyValuePolicy
{
    Key key;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy;

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};

template <class T>
struct BSTScatterTableDefaultHashPolicy<BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> >
{
    unsigned int operator()(const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pPtr), 0);
        return uiHash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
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
    };

    unsigned int QSize() const { return uiCapacity - uiFree; }

    // src: reasoned name (an empty slot below the end)
    static bool IsUnoccupied(const Entry* apEntry, const Entry* apEnd) { return apEntry < apEnd && !apEntry->pNext; }
    // the first occupied slot at or after apEntry (kept copy e.g. 0x141735b20)
    // Q14: the condition in an inline call keeps the game's top-tested loop
    static Entry* GetOccupied(Entry* apEntry, const Entry* apEnd)
    {
        while (IsUnoccupied(apEntry, apEnd))
            ++apEntry;
        return apEntry;
    }
    static void DestructEntry(Entry* apEntry) { apEntry->~Entry(); }

    template <class Functor>
    bool ConditionalRemoveAt(Entry* apTable, unsigned int auiHashValue, const Key& akKey, Functor& aFunctor);

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    Entry* pSentinel;           // 0x10
};

// src: reasoned name (the iterators' common base with a user destructor)
// Q14: the destructor keeps the iterator in its home slot through the optimizer, as the game's code does (the remove
// path keeps its null test of the current entry)
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::Key Key;
    typedef typename Kernel::Entry Entry;

    // src: PC_PDB_2019 (BSTScatterTableBase<>::Iterator: the current slot and the end of the table)
    struct Iterator : public BSTIteratorBase
    {
        Iterator(Entry* apEntry, Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        // Q14: member-wise assignment (the implicit one copies the removal result through a stack temporary)
        Iterator& operator=(const Iterator& arOther)
        {
            pEntry = arOther.pEntry;
            pEnd = arOther.pEnd;
            return *this;
        }
        Iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const Iterator& arOther) const { return pEntry != arOther.pEntry; }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    unsigned int QSizeImpl() const { return this->QSize(); }

    Iterator begin()
    {
        Entry* pEntry = 0;
        Entry* pEnd = 0;
        if (pTable)
        {
            pEntry = pTable;
            pEnd = pTable + this->uiCapacity;
            pEntry = Kernel::GetOccupied(pEntry, pEnd);
        }
        return Iterator(pEntry, pEnd);
    }
    Iterator end()
    {
        Entry* pEnd = pTable ? pTable + this->uiCapacity : 0;
        return Iterator(pEnd, pEnd);
    }

    bool RemoveImpl(const Key& akKey)
    {
        typename Kernel::AlwaysMatchFunctor kMatch;
        return Kernel::ConditionalRemoveAt(pTable, (*this)(akKey), akKey, kMatch);
    }

protected:
    // kept copies e.g. 0x14131ae90
    Iterator RemoveAtImpl(const Iterator& aIter)
    {
        Entry* pEntry = aIter.pEntry;
        if (pEntry)
        {
            Entry* pNext = pEntry->pNext;
            if (pNext)
            {
                if (pNext == this->pSentinel)
                {
                    Entry* pHome = &pTable[(*this)(pEntry->key) & (this->uiCapacity - 1)];
                    if (pHome != pEntry)
                    {
                        while (pHome->pNext != pEntry)
                            pHome = pHome->pNext;
                        pHome->pNext = this->pSentinel;
                    }
                    pNext = pEntry;
                    ++pEntry;
                }
                else
                {
                    pEntry->key = pNext->key;
                    pEntry->value = pNext->value;
                    pEntry->pNext = pNext->pNext;
                    if (pNext < pEntry)
                        ++pEntry;
                }
                Kernel::DestructEntry(pNext);
                ++this->uiFree;
            }
            pEntry = Kernel::GetOccupied(pEntry, aIter.pEnd);
        }
        return Iterator(pEntry, aIter.pEnd);
    }

    template <class Functor>
    void ConditionalRemoveImpl(const Functor& aFunctor)
    {
        Iterator curr = begin();
        const Iterator last = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (curr != last && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(curr->key, curr->value, bshouldDelete);
            if (bshouldDelete)
                curr = RemoveAtImpl(curr);
            else
                ++curr;
        }
    }

public:
    void* pAllocatorPad;        // 0x18
    Entry* pTable;              // 0x20
};

// the game's usual table
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

template <class TLookup, template <class> class THashPolicy, template <class> class TAllocator>
struct BSTSetTraits
{
    typedef TLookup KeyType;
    typedef BSTScatterTable<TLookup, TLookup, BSTSetKeyValuePolicy, THashPolicy, TAllocator, 8> TableType;
};

// a set of keys: its table sits at +8, after the empty traits base
template <class TTraits>
class BSTSetBase : public TTraits, protected TTraits::TableType
{
public:
    unsigned int QSize() const { return this->QSizeImpl(); }
    bool Remove(const typename TTraits::KeyType& akKey) { return this->RemoveImpl(akKey); }
};

template <class TLookup, template <class> class THashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<TLookup, THashPolicy, BSTScatterTableHeapAllocator> >
{
};

namespace BSScript
{
class Object;
}
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

// objects that count the references held to them
struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount;
};

namespace GameScript
{
    namespace Internal
    {
        // src: PDB 1.10.155 (EventRegistrationObjectList: base, RegistrationSet, QEmpty; size 0x38)
        class EventRegistrationObjectList : public BSIntrusiveRefCounted
        {
        public:
            bool QEmpty() const { return RegistrationSet.QSize() == 0; }

            BSTSet<ObjectPtr, BSTScatterTableDefaultHashPolicy> RegistrationSet;  // 08
        };
    }
}

typedef BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList, BSTSmartPointerIntrusiveRefCount> EventRegistrationObjectListPtr;

// The closure of the lambda that drops one object from every event's registration list (captures the object by reference).
class lambda_d8beac9d3c655f78b182d2a53c786ef5
{
public:
    BSContainer::ForEachResult operator()(const BSFixedString&, EventRegistrationObjectListPtr& aspTargets, bool& abshouldDelete) const
    {
        abshouldDelete = true;
        if (aspTargets)
        {
            aspTargets->RegistrationSet.Remove(spObject);
            abshouldDelete = aspTargets->QEmpty();
        }
        return BSContainer::kContinue;
    }

    const ObjectPtr& spObject;
};

typedef BSTScatterTableTraits<BSFixedString, EventRegistrationObjectListPtr, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, EventRegistrationObjectListPtr, BSTScatterTableDefaultKVStorage> >, 8>
    RegistrationTableTraits;

// src: PC_PDB_2019 0x14133a700
template void BSTScatterTableBase<RegistrationTableTraits>::ConditionalRemoveImpl<lambda_d8beac9d3c655f78b182d2a53c786ef5>(
    const lambda_d8beac9d3c655f78b182d2a53c786ef5& aFunctor);
}   // namespace f4m_14133a700
