// src/f4staging/f4blk_1412f0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "BSTArray.h"

// @f4 0x1412f4020
namespace f4m_1412f4020 {
namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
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
struct ObjectSetTable_1412f4020
{
	ObjectSetTable_1412f4020() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(&DAT_14380b50c), pEntries(0) {}

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const void* pSentinel;
	unsigned __int64 uiPad18;
	void* pEntries;
};

// BSTScatterTableBase<Object set>::SetAtImpl(const K&, const V&)
bool FUN_141305dd0(ObjectSetTable_1412f4020* apTable, const BSTSmartPointer<BSScript::Object>& akKey, const BSTSmartPointer<BSScript::Object>& akValue);
// BSTScatterTableBase<Object set>::KillTable<void (const K&, const V&)> and its no-op callback
void FUN_1413033a0(const BSTSmartPointer<BSScript::Object>& akKey, const BSTSmartPointer<BSScript::Object>& akValue);
void FUN_1412f9a60(ObjectSetTable_1412f4020* apTable, void (*apfnDestroy)(const BSTSmartPointer<BSScript::Object>&, const BSTSmartPointer<BSScript::Object>&), bool abFree);

namespace GameScript
{
	namespace Internal
	{
		class RadiationDamageRegistrationList : public BSIntrusiveRefCounted
		{
		public:
			RadiationDamageRegistrationList() {}
			~RadiationDamageRegistrationList() { FUN_1412f9a60(&Registrations.kTable, FUN_1413033a0, true); }
			void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
			void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }

			void AddRegistration(const BSTSmartPointer<BSScript::Object>& apObject) { FUN_141305dd0(&Registrations.kTable, apObject, apObject); }

			struct
			{
				unsigned __int64 uiPad;
				ObjectSetTable_1412f4020 kTable;
			} Registrations;   // +0x08
		};
	}
}

typedef BSTHashMap<unsigned __int64, BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList>, BSTDefaultScatterTable> RadMap_t;

// <lambda_1ad56a46c4ce773ff54a4e26b1a14eea>: captures the script object by reference
struct Lambda_1412f4020
{
	const BSTSmartPointer<BSScript::Object>& rObject;
	void operator()(const BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList>& apList) const
	{
		apList->AddRegistration(rObject);
	}
};

// src: PC_PDB_2019 0x1412f4020
void FUN_1412f4020(RadMap_t& arMap, const unsigned __int64& arKeyToAdd, const Lambda_1412f4020& aFunctor)
{
	BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList> pvalue;
	if (!arMap.kTable.GetAt(arKeyToAdd, pvalue) || !pvalue)
	{
		pvalue = new GameScript::Internal::RadiationDamageRegistrationList;
		arMap.kTable.Insert(arKeyToAdd, pvalue);
	}
	aFunctor(pvalue);
}
}   // namespace f4m_1412f4020

// @f4 0x1412f4350
namespace f4m_1412f4350 {
// src: PC_PDB_2019 (BSTTuple, BSTArrayIterator, BSTArray::RemoveAt/RemoveFast/begin/end take and return the iterator by value)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;     // 00
    T2 second;    // 08
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : pItem(arOther.pItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
    T* operator->() const { return pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }

    T* pItem;    // 00
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }

    iterator RemoveFast(iterator aIter)
    {
        uint32_t uiIndex = (uint32_t)(aIter.pItem - (T*)this->data);
        uint32_t uiMove = size - uiIndex - 1;
        uiMove = uiMove < 1 ? uiMove : 1;
        MoveItems(this->data, uiIndex, size - uiMove, uiMove, sizeof(T));
        --size;
        return iterator(!size ? 0 : (T*)this->data + uiIndex);
    }

    iterator RemoveAt(iterator aIter)
    {
        uint32_t uiIndex = (uint32_t)(aIter.pItem - (T*)this->data);
        if (size == 1)
        {
            if (this->data)
                size = 0;
        }
        else
        {
            MoveItems(this->data, uiIndex, uiIndex + 1, size - uiIndex - 1, sizeof(T));
            --size;
        }
        return iterator(!size ? 0 : (T*)this->data + uiIndex);
    }
};

class TESForm;

// Removes every tuple whose key is akKey; abFast swaps the last element in instead of keeping the order.
void FUN_1412f4350(BSTArray<BSTTuple<TESForm*, uint64_t> >& arArray, TESForm* const& arKey, bool abFast)
{
    BSTArray<BSTTuple<TESForm*, uint64_t> >::iterator it = arArray.begin();
    // the condition's second operand is always true; its && makes the end() temporary a conditionally destroyed one
    while (it != arArray.end() && true)
    {
        if (it->first == arKey)
        {
            if (abFast)
                it = arArray.RemoveFast(it);
            else
                it = arArray.RemoveAt(it);
        }
        else
            ++it;
    }
}
}   // namespace f4m_1412f4350

// @f4 0x1412f44a0
namespace f4m_1412f44a0 {
// src: PC_PDB_2019 (BSTTuple, BSTArrayIterator, BSTArray::RemoveAt/RemoveFast/begin/end take and return the iterator by value)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;     // 00
    T2 second;    // 08
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : pItem(arOther.pItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
    T* operator->() const { return pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }

    T* pItem;    // 00
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }

    iterator RemoveFast(iterator aIter)
    {
        uint32_t uiIndex = (uint32_t)(aIter.pItem - (T*)this->data);
        uint32_t uiMove = size - uiIndex - 1;
        uiMove = uiMove < 1 ? uiMove : 1;
        MoveItems(this->data, uiIndex, size - uiMove, uiMove, sizeof(T));
        --size;
        return iterator(!size ? 0 : (T*)this->data + uiIndex);
    }

    iterator RemoveAt(iterator aIter)
    {
        uint32_t uiIndex = (uint32_t)(aIter.pItem - (T*)this->data);
        if (size == 1)
        {
            if (this->data)
                size = 0;
        }
        else
        {
            MoveItems(this->data, uiIndex, uiIndex + 1, size - uiIndex - 1, sizeof(T));
            --size;
        }
        return iterator(!size ? 0 : (T*)this->data + uiIndex);
    }
};

class TESForm;

namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}


namespace GameScript
{
	namespace
	{
		// 0x28 bytes; only PassesFilter is called here
		class HitFilter
		{
		public:
			bool FUN_1412ec830(unsigned __int64 auiTargetID, const TESForm* apSource, const TESForm* apProjectile, bool abPowerAttack,
				bool abSneakAttack, bool abBashAttack, bool abHitBlocked, const bool& arbExtra) const;   // PassesFilter

			unsigned __int64 auiData[5];
		};
	}
}

// the inlined lambda (by-reference captures): [&](const HitFilter& akFilter) { bool bFound = akFilter.PassesFilter(...); rbFound = bFound; return bFound; }
struct Lambda_1412f44a0
{
	bool& rbFound;
	const unsigned __int64& ruiTargetID;
	const TESForm* const& rpSource;
	const TESForm* const& rpProjectile;
	const bool& rbPowerAttack;
	const bool& rbSneakAttack;
	const bool& rbBashAttack;
	const bool& rbHitBlocked;
	const bool& rbExtra;

	bool operator()(const GameScript::HitFilter& akFilter) const
	{
		bool bFound = akFilter.FUN_1412ec830(ruiTargetID, rpSource, rpProjectile, rbPowerAttack, rbSneakAttack, rbBashAttack, rbHitBlocked, rbExtra);
		rbFound = bFound;
		return bFound;
	}
};

// Removes the first element the functor accepts (BSContainer::ForEachResult loop flag); abFast swaps the last element in instead of keeping the order.
void FUN_1412f44a0(BSTArray<GameScript::HitFilter>& arArray, const Lambda_1412f44a0& aFunctor, bool abFast)
{
	BSTArray<GameScript::HitFilter>::iterator it = arArray.begin();
	BSContainer::ForEachResult eResult = BSContainer::kContinue;
	while (it != arArray.end() && eResult == BSContainer::kContinue)
	{
		bool bRemove = aFunctor(*it.pItem);
		eResult = bRemove ? BSContainer::kStop : BSContainer::kContinue;
		if (bRemove)
		{
			if (abFast)
				it = arArray.RemoveFast(it);
			else
				it = arArray.RemoveAt(it);
		}
		else
			++it;
	}
}
}   // namespace f4m_1412f44a0

// @f4 0x1412f46a0
namespace f4m_1412f46a0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap, keeping the order.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast);
};

namespace GameScript
{
    namespace
    {
        // One hit filter: the object it was registered for first (40 bytes; the rest is the filter).
        struct HitFilter
        {
            bool operator==(const HitFilter& arOther) const
            {
                return uiObject == arOther.uiObject && uiFilter08 == arOther.uiFilter08 && uiFilter0C == arOther.uiFilter0C
                    && uiFilter10 == arOther.uiFilter10 && uiFilter14 == arOther.uiFilter14 && uiFilter18 == arOther.uiFilter18
                    && uiFilter1C == arOther.uiFilter1C && bFilter20 == arOther.bFilter20;
            }

            unsigned __int64 uiObject;
            unsigned int uiFilter08;
            unsigned int uiFilter0C;
            unsigned int uiFilter10;
            unsigned int uiFilter14;
            unsigned int uiFilter18;
            unsigned int uiFilter1C;
            bool bFilter20;
        };
    }
}

using GameScript::HitFilter;

// The functor (a lambda in the source) that finds and removes the first hit filter equal to a given one.
class EqualHitFilterFinder
{
public:
    BSContainer::ForEachResult operator()(const HitFilter& arFilter, bool& rbRemove) const
    {
        const bool bEqual = arFilter == rFilter;
        rbRemove = bEqual;
        return bEqual ? BSContainer::Stop : BSContainer::Continue;
    }

    const HitFilter& rFilter;
};

// The hit filters of a script event registration.
struct HitFilterArray : public BSTArray<HitFilter>
{
    void FUN_1412f46a0(const EqualHitFilterFinder& aFunctor, bool abRemoveFast);
};

// The array's ConditionalRemove with that functor: removes the filters it marks, until it stops.
// src: reasoned 0x1412f46a0 (no symbol: a BSTArray ConditionalRemove instance; the type names are PC_PDB_2019)
void HitFilterArray::FUN_1412f46a0(const EqualHitFilterFinder& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<HitFilter> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}
}   // namespace f4m_1412f46a0

// @f4 0x1412f48a0
namespace f4m_1412f48a0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap, keeping the order.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast);
};

namespace GameScript
{
    namespace
    {
        // One hit filter: the object it was registered for first (40 bytes; the rest is the filter).
        struct HitFilter
        {
            unsigned __int64 uiObject;
            char cFilter08[0x20];
        };
    }
}

using GameScript::HitFilter;

// The functor (a lambda in the source) that marks the hit filters registered for an object.
class ObjectHitFilterMatcher
{
public:
    BSContainer::ForEachResult operator()(const HitFilter& arFilter, bool& rbRemove) const
    {
        rbRemove = arFilter.uiObject == uiObject;
        return BSContainer::Continue;
    }

    unsigned __int64 uiObject;
};

// The hit filters of a script event registration.
struct HitFilterArray : public BSTArray<HitFilter>
{
    void FUN_1412f48a0(const ObjectHitFilterMatcher& aFunctor, bool abRemoveFast);
};

// The array's ConditionalRemove with that functor: removes the filters it marks, until it stops.
// src: reasoned 0x1412f48a0 (no symbol: a BSTArray ConditionalRemove instance; the type names are PC_PDB_2019)
void HitFilterArray::FUN_1412f48a0(const ObjectHitFilterMatcher& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<HitFilter> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}
}   // namespace f4m_1412f48a0

// @f4 0x1412f4a60
namespace f4m_1412f4a60 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap, keeping the order.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast);
};

class TESObjectREFR;
class EffectSetting;

namespace BSScript
{
    struct IObjectHandlePolicy;
}

namespace GameScript
{
    namespace
    {
        // src: PC_PDB_2019 (MagicEffectApplyFilter, 16 bytes)
        class MagicEffectApplyFilter
        {
        public:
            bool PassesFilter(const TESObjectREFR& arTarget, const EffectSetting* apEffect, const BSScript::IObjectHandlePolicy& arPolicy) const;

            char cData[0x10];
        };
    }
}

using GameScript::MagicEffectApplyFilter;

// The functor (a lambda in the source) that finds and removes the first filter the effect passes.
class FirstPassingFilterFinder
{
public:
    BSContainer::ForEachResult operator()(const MagicEffectApplyFilter& arFilter, bool& rbRemove) const
    {
        const bool bPassed = arFilter.PassesFilter(rTarget, rpEffect, rPolicy);
        rbPassed = bPassed;
        rbRemove = bPassed;
        return bPassed ? BSContainer::Stop : BSContainer::Continue;
    }

    bool& rbPassed;
    const TESObjectREFR& rTarget;
    const EffectSetting*& rpEffect;
    const BSScript::IObjectHandlePolicy& rPolicy;
};

// The magic effect apply filters of a script event registration.
struct MagicEffectApplyFilterArray : public BSTArray<MagicEffectApplyFilter>
{
    void FUN_1412f4a60(const FirstPassingFilterFinder& aFunctor, bool abRemoveFast);
};

// The array's ConditionalRemove with that functor: removes the filters it marks, until it stops.
// src: reasoned 0x1412f4a60 (no symbol: a BSTArray ConditionalRemove instance; the callee and type names are PC_PDB_2019)
void MagicEffectApplyFilterArray::FUN_1412f4a60(const FirstPassingFilterFinder& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<MagicEffectApplyFilter> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}
}   // namespace f4m_1412f4a60

// @f4 0x1412f4bf0
namespace f4m_1412f4bf0 {
struct Entry_1412f4bf0
{
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t pad0d[3];

    bool operator==(const Entry_1412f4bf0& aRhs) const
    {
        return unk00 == aRhs.unk00 && unk08 == aRhs.unk08 && unk0c == aRhs.unk0c;
    }
};

struct RemoveFunctor_1412f4bf0
{
    const Entry_1412f4bf0* pTarget;

    bool operator()(const Entry_1412f4bf0& aItem, int& aeContinue) const
    {
        bool bMatch = (aItem == *pTarget);
        aeContinue = bMatch ? 0 : 1;
        return bMatch;
    }
};

struct BSTArrayHeapAllocator_1412f4bf0
{
    void* pData;
    uint32_t uiCapacity;

    void* QBuffer() { return pData; }
};

template <class T>
class BSTArray_1412f4bf0 : public BSTArrayHeapAllocator_1412f4bf0, public BSTArrayBase
{
public:
    struct iterator
    {
        T* pCur;
        iterator(T* ap) : pCur(ap) {}
        ~iterator() {}
        bool operator!=(const iterator& aRhs) const { return pCur != aRhs.pCur; }
        T& operator*() const { return *pCur; }
        iterator& operator++() { ++pCur; return *this; }
    };

    uint32_t QSize() const { return size; }

    iterator begin()
    {
        if (!QSize())
            return iterator(0);
        return iterator(static_cast<T*>(QBuffer()));
    }

    iterator end()
    {
        T* pEnd;
        if (!size)
            pEnd = 0;
        else
            pEnd = static_cast<T*>(QBuffer()) + size;
        return iterator(pEnd);
    }

    iterator RemoveFast(iterator aIt)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIt.pCur - static_cast<T*>(QBuffer()));
        uint32_t uiMove = 1;
        uint32_t uiTail = size - uiIndex - 1;
        if (uiTail < uiMove)
            uiMove = uiTail;
        MoveItems(QBuffer(), uiIndex, size - uiMove, uiMove, sizeof(T));
        --size;
        if (!size)
            return iterator(0);
        return iterator(static_cast<T*>(QBuffer()) + uiIndex);
    }

    iterator Remove(iterator aIt)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIt.pCur - static_cast<T*>(QBuffer()));
        if (size == 1)
        {
            if (QBuffer())
                size = 0;
        }
        else
        {
            MoveItems(QBuffer(), uiIndex, uiIndex + 1, size - uiIndex - 1, sizeof(T));
            --size;
        }
        if (!size)
            return iterator(0);
        return iterator(static_cast<T*>(QBuffer()) + uiIndex);
    }

    void FUN_1412f4bf0(const RemoveFunctor_1412f4bf0& aFunctor, bool abFastRemove);
};

// src: reasoned name (BSTArray::ConditionalRemove)
void BSTArray_1412f4bf0<Entry_1412f4bf0>::FUN_1412f4bf0(const RemoveFunctor_1412f4bf0& aFunctor, bool abFastRemove)
{
    iterator it = begin();
    int eContinue = 1;
    while (it != end() && eContinue == 1)
    {
        if (aFunctor(*it, eContinue))
        {
            if (abFastRemove)
            {
                it = RemoveFast(it);
            }
            else
            {
                it = Remove(it);
            }
        }
        else
        {
            ++it;
        }
    }
}
}   // namespace f4m_1412f4bf0
