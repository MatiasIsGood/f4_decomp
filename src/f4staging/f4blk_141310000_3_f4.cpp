// src/f4staging/f4blk_141310000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <string.h>
#include <new>

// @f4 0x1413131a0
namespace f4m_1413131a0 {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char* apString);
    const char* QString() const;

    void* pData;   // BSStringPool::Entry*
};

// Keeps the string in a buffer inside the object.
template <class T, int N>
class FixedLengthMemoryManagementPol
{
public:
    T cBuffer[N];   // name guessed
};

template <class T, int N, template <class, int> class MemoryPolicy>
class BSStringT : public MemoryPolicy<T, N>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}

    int SPrintF(const char* apFormat, ...);

    operator const T*() const { return pString ? pString : ""; }

    T* pString;
    uint16_t sLen;      // name guessed
    uint16_t sMaxLen;   // name guessed
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apPtr)
    {
        _InterlockedIncrement(&apPtr->iRefCount);
    }

    template <class T>
    static void Release(T* apPtr)
    {
        if (_InterlockedDecrement(&apPtr->iRefCount) == 0)
            delete apPtr;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arPointer) : pPtr(arPointer.pPtr)
    {
        if (pPtr)
            RefManager::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pold = pPtr;
        if (pold)
            RefManager::Release(pold);
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arPointer)
    {
        if (arPointer.pPtr != pPtr)
        {
            T* pold = pPtr;
            pPtr = arPointer.pPtr;
            if (pPtr)
                RefManager::Acquire(pPtr);
            if (pold)
                RefManager::Release(pold);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

namespace BSScript {

class IFunction
{
public:
    virtual ~IFunction();

    volatile long iRefCount;
};

class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo();

    bool GetStateFunction(const BSFixedString& asStateName, const BSFixedString& asFunctionName,
                          BSTSmartPointer<IFunction>& arFunction, bool abVirtualOnly) const;

    volatile long iRefCount;
    BSFixedString sName;                                // name guessed
    BSTSmartPointer<ObjectTypeInfo> spParentTypeInfo;   // name guessed
};

class Object
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;   // name guessed
};

}

extern BSFixedString DAT_145adcc88;   // sEmptyStateNameC

namespace GameScript {

class CustomEventHandler
{
public:
    bool CanReceiveCustomEvent(const BSTSmartPointer<BSScript::Object>& apObject,
                               const BSFixedString& asEventName) const;
};

// src: PC_PDB_2019 0x1413131a0
// An object can receive a custom event when its script, or a parent script, has a "::remote_<event>"
// function in the empty state.
bool CustomEventHandler::CanReceiveCustomEvent(const BSTSmartPointer<BSScript::Object>& apObject,
                                               const BSFixedString& asEventName) const
{
    BSFixedString sfunctionName;
    BSStringT<char, 1024, FixedLengthMemoryManagementPol> sbuffer;
    sbuffer.SPrintF("::remote_%s", asEventName.QString());
    sfunctionName = sbuffer;

    BSTSmartPointer<BSScript::ObjectTypeInfo> ptypeInfo;
    ptypeInfo = apObject->spTypeInfo;
    bool bfound = false;
    BSTSmartPointer<BSScript::IFunction> pfunction;
    while (ptypeInfo && !bfound)
    {
        bfound = ptypeInfo->GetStateFunction(DAT_145adcc88, sfunctionName, pfunction, true) && pfunction;
        ptypeInfo = ptypeInfo->spParentTypeInfo;
    }
    return bfound;
}

}
}   // namespace f4m_1413131a0

// @f4 0x141313570
namespace f4m_141313570 {
// GameScript::CustomEventHandler::UnregisterForCustomEvent. Builds on another contributor's best_2 (2026-11-30): same
// types, with the kit's MemoryManager.h, the combined `GetAt(..) && prelay` condition (puts the relay register's
// restore before the unlock) and a BSTSmartPointer::operator= that loads and increments the new pointer before it
// reads the old one (gives rbx to the lock and rdi to the relay). No exception frame in the game: builds without /EHsc.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class BSFixedString
{
public:
    static const BSFixedString& QEmptyString();

    void* pData;   // BSStringPool::Entry*
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arPointer)
    {
        if (arPointer.pPtr != pPtr)
        {
            T* pNew = arPointer.pPtr;
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            T* pOld = pPtr;
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

// Entry field names are the real ones; table fields named uiUnknown are guesses. Offsets are the real ones.
template <class K, class V>
struct BSTScatterTableEntry
{
    K Key;
    V Value;
    BSTScatterTableEntry* pNext;
};

template <class K, class V>
class BSTScatterTableBase
{
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    ~BSTScatterTableBase();

    bool GetAtImpl(const K& arKey, V& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey.pPtr, 0);
        const Entry* pFound = 0;
        if (pTable)
        {
            const Entry* pEntry = &pTable[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key.pPtr == arKey.pPtr)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->Value;
        return bFound;
    }

    unsigned int QSize() const { return uiSize - uiFree; }

    unsigned int uiUnknown00;   // meaning unknown
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    uint64_t uiAllocator;       // meaning unknown (allocator state)
    Entry* pTable;
};

template <class K, class V>
struct BSTDefaultScatterTable;

template <class K, class V, class Table>
struct BSTHashMapTraits
{
    typedef K key_type;
    typedef V mapped_type;
};

template <class Traits>
class BSTHashMapBase
{
public:
    typedef typename Traits::key_type K;
    typedef typename Traits::mapped_type V;

    bool GetAt(const K& arKey, V& arValue) const { return kTable.GetAtImpl(arKey, arValue); }
    bool Remove(const K& arKey);
    unsigned int QSize() const { return kTable.QSize(); }

    uint64_t uiUnknown00;                // meaning unknown
    BSTScatterTableBase<K, V> kTable;    // name guessed
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, Table<K, V> > >
{
};

namespace BSScript
{
    class Object;
    class IVirtualMachine;
}

namespace
{
    class CustomEventTargets : public BSIntrusiveRefCounted
    {
    };
}

// The entry function the event map passes to KillTable (its real name is not in the symbol map).
void FUN_14131a7d0(const BSFixedString& asEventName, const BSTSmartPointer<CustomEventTargets>& apTargets);
void FUN_141317470(BSTScatterTableBase<BSFixedString, BSTSmartPointer<CustomEventTargets> >* apTable,
                   void (*apFunction)(const BSFixedString&, const BSTSmartPointer<CustomEventTargets>&), bool abFree);

template <>
inline BSTScatterTableBase<BSFixedString, BSTSmartPointer<CustomEventTargets> >::~BSTScatterTableBase()
{
    FUN_141317470(this, FUN_14131a7d0, true);
}

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 (class GameScript::Internal::CustomEventRelay, 56 bytes)
        class CustomEventRelay : public BSIntrusiveRefCounted
        {
        public:
            static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

            void RemoveRelay(const BSFixedString& asEventName, const BSTSmartPointer<BSScript::Object>& apEventTarget);

            BSTHashMap<BSFixedString, BSTSmartPointer<CustomEventTargets>, BSTDefaultScatterTable> EventsMap;
        };
    }

    // src: PC_PDB_2019 (class GameScript::CustomEventHandler, 80 bytes)
    class CustomEventHandler
    {
    public:
        virtual ~CustomEventHandler();

        void UnregisterForCustomEvent(const BSTSmartPointer<BSScript::Object>& apEventSource,
                                      const BSFixedString& asEventName,
                                      const BSTSmartPointer<BSScript::Object>& apEventTarget);

        uint64_t uiUnknown08;   // meaning unknown (singleton base)
        BSTSmartPointer<BSScript::IVirtualMachine> pVM;
        BSSpinLock CustomEventLock;
        BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<Internal::CustomEventRelay>, BSTDefaultScatterTable>
            CustomEventRelays;
    };

    // src: PC_PDB_2019 0x141313570
    void CustomEventHandler::UnregisterForCustomEvent(const BSTSmartPointer<BSScript::Object>& apEventSource,
                                                      const BSFixedString& asEventName,
                                                      const BSTSmartPointer<BSScript::Object>& apEventTarget)
    {
        if (apEventSource.pPtr && apEventTarget.pPtr && asEventName.pData != BSFixedString::QEmptyString().pData)
        {
            BSAutoLock<BSSpinLock> kLock(CustomEventLock);
            BSTSmartPointer<Internal::CustomEventRelay> prelay;
            if (CustomEventRelays.GetAt(apEventSource, prelay) && prelay.pPtr)
            {
            prelay->RemoveRelay(asEventName, apEventTarget);
            if (prelay->EventsMap.QSize() == 0)
                CustomEventRelays.Remove(apEventSource);
            }
        }
    }
}
}   // namespace f4m_141313570

// @f4 0x141313be0
namespace f4m_141313be0 {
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
		T* pOld = pPtr;
		if (pOld != apRHS)
		{
			if (apRHS)
				RefManager::Acquire(apRHS);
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

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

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

	// @f4-second-body 0x141317c50
	bool FUN_141317c50(Entry* apEntries, unsigned int auiHash, const Key& akKey, const Value& akValue, NoOpPreviousValueFunctor& arFunctor)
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
		while (!BSTScatterTableKernel<Traits>::FUN_141317c50(this->kAllocator.pEntries, uiHash, akKey, akValue, kFunctor))
			FUN_14131aa90();
		return true;
	}

private:
	void FUN_14131aa90();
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

// The event relay's target list: script objects as both key and value.
struct ObjectSetTable
{
	ObjectSetTable() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(&DAT_14380b50c), pEntries(0) {}

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const void* pSentinel;
	unsigned __int64 uiPad18;
	void* pEntries;
};

struct ObjectSetMap
{
	unsigned __int64 uiPad;
	ObjectSetTable kTable;
};

// BSTScatterTableBase<object set>::SetAtImpl(const K&, const V&)
bool FUN_141305dd0(ObjectSetTable* apTable, const ObjectPtr& akKey, const ObjectPtr& akValue);
// BSTScatterTableBase<object set>::KillTable<void (const K&, const V&)> and its do-nothing callback
void FUN_1413033a0(const ObjectPtr& akKey, const ObjectPtr& akValue);
void FUN_1412f9a60(ObjectSetTable* apTable, void (*apfnDestroy)(const ObjectPtr&, const ObjectPtr&), bool abFree);

namespace GameScript
{
	namespace Internal
	{
		// src: PC_PDB_2019 0x141313be0
		class CustomEventRelay : public BSIntrusiveRefCounted
		{
		public:
			class TargetList;

			void AddRelay(const BSFixedString& asEventName, const ObjectPtr& apDestObj);

			BSTHashMap<BSFixedString, BSTSmartPointer<TargetList>, BSTDefaultScatterTable> kEvents;   // 0x08
		};

		// The objects a relayed event is sent to.
		// src: PC_PDB_2019
		class CustomEventRelay::TargetList : public BSIntrusiveRefCounted
		{
		public:
			TargetList() {}
			~TargetList() { FUN_1412f9a60(&kTargets.kTable, FUN_1413033a0, true); }
			void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
			void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }

			void AddTarget(const ObjectPtr& apObject) { FUN_141305dd0(&kTargets.kTable, apObject, apObject); }

			ObjectSetMap kTargets;   // 0x08
		};
	}
}

// src: PC_PDB_2019 0x141313be0
void GameScript::Internal::CustomEventRelay::AddRelay(const BSFixedString& asEventName, const ObjectPtr& apDestObj)
{
	BSTSmartPointer<TargetList> plist;
	if (!kEvents.kTable.GetAt(asEventName, plist) || !plist)
	{
		plist = new TargetList;
		kEvents.kTable.Insert(asEventName, plist);
	}
	plist->AddTarget(apDestObj);
}
}   // namespace f4m_141313be0

// @f4 0x141313dd0
namespace f4m_141313dd0 {
// GameScript::Internal::CustomEventRelay::RemoveRelay: looks up the target set for an event name,
// removes the destination object from it, and removes the event entry when the set becomes empty.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
    inline void GenerateCRC(unsigned int& auiCRC, const BSFixedString& arKey, unsigned int auiSeed) { GenerateCRC(auiCRC, *(const unsigned __int64*)&arKey, auiSeed); }
}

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
    static void Release(T* apPtr)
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
        if (pPtr && pPtr->DecRef() == 0)
            delete pPtr;
    }
    BSTSmartPointer& operator=(T* apRHS)
    {
        T* pOld = pPtr;
        if (pOld != apRHS)
        {
            if (apRHS)
                RefManager::Acquire(apRHS);
            pPtr = apRHS;
            if (pOld && pOld->DecRef() == 0)
                delete pOld;
        }
        return *this;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        return operator=(arRHS.pPtr);
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
    T* pPtr;
};

namespace BSScript
{
    class Object;
}

template <class K, class V>
struct BSTScatterTableEntry
{
    K Key;
    V Value;
    BSTScatterTableEntry* pNext;
};

// Scatter table kernel and storage layout.
template <class K, class V>
class BSTScatterTableBase
{
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    ~BSTScatterTableBase();

    bool GetAtImpl(const K& arKey, V& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        const Entry* pFound = 0;
        if (pTable)
        {
            const Entry* pEntry = &pTable[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key.pData == arKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->Value;
        return bFound;
    }

    unsigned int uiUnknown00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    uint64_t uiAllocator;
    Entry* pTable;
};

template <class K, class V>
class BSTHashMapBase
{
public:
    bool GetAt(const K& arKey, V& arValue) const { return kTable.GetAtImpl(arKey, arValue); }
    bool Remove(const K& arKey);

    uint64_t uiUnknown00;
    BSTScatterTableBase<K, V> kTable;
};

// The target set of one event: BSTSet<BSTSmartPointer<BSScript::Object>> (table body at +8 of the set).
typedef BSTSmartPointer<BSScript::Object> ObjectPtr;
struct ObjectSetEntry
{
    ObjectPtr Key;
    ObjectPtr Value;
    ObjectSetEntry* pNext;
};
class ObjectSetTable
{
public:
    struct AlwaysMatchFunctor
    {
    };

    ~ObjectSetTable();
    bool ConditionalRemoveAt(ObjectSetEntry* apTable, unsigned int auiHash, const ObjectPtr& arKey, AlwaysMatchFunctor& arFunctor);
    bool RemoveAt(const ObjectPtr& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey.pPtr, 0);
        AlwaysMatchFunctor kFunctor;
        return ConditionalRemoveAt(pTable, uiHash, arKey, kFunctor);
    }
    unsigned int QSize() const { return uiSize - uiFree; }

    unsigned int uiUnknown00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ObjectSetEntry* pTerminator;
    uint64_t uiAllocator;
    ObjectSetEntry* pTable;
};
class ObjectSet
{
public:
    bool Remove(const ObjectPtr& arObject) { return kTable.RemoveAt(arObject); }
    unsigned int QSize() const { return kTable.QSize(); }

    uint64_t uiUnknown00;
    ObjectSetTable kTable;
};

void FUN_1413033a0(const ObjectPtr& arKey, const ObjectPtr& arValue);                                    // set entry killer
void FUN_1412f9a60(ObjectSetTable* apTable, void (*apFunction)(const ObjectPtr&, const ObjectPtr&), bool abFree);  // KillTable
bool FUN_1412f4d80(ObjectSetTable* apThis, ObjectSetEntry* apTable, unsigned int auiHash, const ObjectPtr& arKey,
                   ObjectSetTable::AlwaysMatchFunctor& arFunctor);                                         // kernel ConditionalRemoveAt

inline ObjectSetTable::~ObjectSetTable() { FUN_1412f9a60(this, FUN_1413033a0, true); }
inline bool ObjectSetTable::ConditionalRemoveAt(ObjectSetEntry* apTable, unsigned int auiHash, const ObjectPtr& arKey,
                                                AlwaysMatchFunctor& arFunctor)
{
    return FUN_1412f4d80(this, apTable, auiHash, arKey, arFunctor);
}

namespace
{
    class CustomEventTargets : public BSIntrusiveRefCounted
    {
    public:
        static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

        ObjectSet Targets;   // 0x8
    };
}

typedef BSTHashMapBase<BSFixedString, BSTSmartPointer<CustomEventTargets> > EventMap;
bool FUN_14131ad00(EventMap* apThis, const BSFixedString& arKey);   // BSTHashMapBase::Remove

template <>
inline bool EventMap::Remove(const BSFixedString& arKey) { return FUN_14131ad00(this, arKey); }

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 (class GameScript::Internal::CustomEventRelay, 56 bytes)
        class CustomEventRelay : public BSIntrusiveRefCounted
        {
        public:
            void RemoveRelay(const BSFixedString& asEventName, const BSTSmartPointer<BSScript::Object>& apDestObj);

            EventMap EventsMap;
        };

        // src: PC_PDB_2019 0x141313dd0
        void CustomEventRelay::RemoveRelay(const BSFixedString& asEventName, const BSTSmartPointer<BSScript::Object>& apDestObj)
        {
            BSTSmartPointer<CustomEventTargets> pTargets;
            if (EventsMap.GetAt(asEventName, pTargets) && pTargets)
            {
                pTargets->Targets.Remove(apDestObj);

                if (pTargets->Targets.QSize() == 0)
                    EventsMap.Remove(asEventName);
            }
        }
    }
}
}   // namespace f4m_141313dd0
