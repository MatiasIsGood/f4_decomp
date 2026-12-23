// src/f4staging/f4blk_142790000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x142795030
namespace f4m_142795030 {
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

namespace BSScript
{
	namespace Internal
	{
		// src: PC_PDB_2019 (the event relay of the script virtual machine)
		class EventRelay : public BSIntrusiveRefCounted
		{
		public:
			class TargetList;

			void AddRelay(const BSFixedString& asEventName, const ObjectPtr& apDestObj);

			BSTHashMap<BSFixedString, BSTSmartPointer<TargetList>, BSTDefaultScatterTable> kEvents;   // 0x08
		};

		// The objects a relayed event is sent to.
		// src: PC_PDB_2019
		class EventRelay::TargetList : public BSIntrusiveRefCounted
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

// src: PC_PDB_2019 0x142795030
void BSScript::Internal::EventRelay::AddRelay(const BSFixedString& asEventName, const ObjectPtr& apDestObj)
{
	BSTSmartPointer<TargetList> plist;
	if (!kEvents.kTable.GetAt(asEventName, plist) || !plist)
	{
		plist = new TargetList;
		kEvents.kTable.Insert(asEventName, plist);
	}
	plist->AddTarget(apDestObj);
}
}   // namespace f4m_142795030

// @f4 0x142795220
namespace f4m_142795220 {
// BSScript::Internal::EventRelay::RemoveRelay: stand-in layouts of the scatter table, the object set and the
// smart pointer it uses, then the function itself.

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

// One event's destinations, and the relay that keeps them per event name.
namespace BSScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 (class BSScript::Internal::EventRelay, 56 bytes)
        class EventRelay : public BSIntrusiveRefCounted
        {
        public:
            void RemoveRelay(const BSFixedString& asEventName, const BSTSmartPointer<BSScript::Object>& apDestObj);

            class TargetList;
            BSTHashMapBase<BSFixedString, BSTSmartPointer<TargetList> > kEvents;   // 0x8
        };

        // src: PC_PDB_2019 (class BSScript::Internal::EventRelay::TargetList, 56 bytes)
        class EventRelay::TargetList : public BSIntrusiveRefCounted
        {
        public:
            static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

            ObjectSet kTargets;   // 0x8
        };
    }
}

typedef BSTSmartPointer<BSScript::Internal::EventRelay::TargetList> TargetListPtr;
typedef BSTHashMapBase<BSFixedString, TargetListPtr> EventMap;
bool FUN_142798990(EventMap* apThis, const BSFixedString& arKey);   // the map's own Remove
template <>
inline bool EventMap::Remove(const BSFixedString& arKey) { return FUN_142798990(this, arKey); }

namespace BSScript
{
    namespace Internal
    {
        // Looks up the destination list of an event, takes the destination object out of it, and drops the event
        // again once its list is empty.
        // src: PC_PDB_2019 0x142795220
        void EventRelay::RemoveRelay(const BSFixedString& asEventName, const BSTSmartPointer<BSScript::Object>& apDestObj)
        {
            TargetListPtr pTargets;
            if (kEvents.GetAt(asEventName, pTargets) && pTargets)
            {
                pTargets->kTargets.Remove(apDestObj);

                if (pTargets->kTargets.QSize() == 0)
                    kEvents.Remove(asEventName);
            }
        }
    }
}
}   // namespace f4m_142795220

// @f4 0x142795800
namespace f4m_142795800 {
// Papyrus save game: reads a list of script names, each with the object type IDs
// that were bound to it, rebuilds a name -> type-set map and hands it to the caller.

class BSFixedString {
public:
    ~BSFixedString();
    void* data;
};

struct CachedString_FUN_141b41ca0 {
    CachedString_FUN_141b41ca0();
    BSFixedString str;
};

class ErrorMessageCore_FUN_14270a120 {
public:
    ErrorMessageCore_FUN_14270a120();
    virtual void Unk00();
};

class ErrorMessage_FUN_14270a140 : public ErrorMessageCore_FUN_14270a120 {
public:
    ~ErrorMessage_FUN_14270a140();
};

namespace BSScript {
namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ErrorMessage_FUN_14270a140 {
public:
    CachedErrorMessageImpl(T m) : message(m) {}
    virtual void Unk00();
    T message;                              // +0x08
    CachedString_FUN_141b41ca0 cached;      // +0x10
};
}
}

extern "C" const char DAT_1430827f0[];
extern "C" const char DAT_142d8f538[];
int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);

class SaveStream {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual int Read(uint32_t size, void* out);
};

template <class T>
static inline bool ReadValue(SaveStream* stream, T& out)
{
    __declspec(align(8)) T value;
    int result = stream->Read(sizeof(T), &value);
    if (result == 0)
        out = value;
    return result == 0;
}

static inline void* HeapAllocate(size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

static inline void HeapFree(void* p)
{
    MemoryManager::Instance().Deallocate(p, false);
}

__declspec(noalias) void FUN_141b10830(uint32_t* hash, const void* key, uint32_t seed);

struct ObjectTypeInfo;
void FUN_1426ed160(ObjectTypeInfo* type);
int FUN_1426ed210(ObjectTypeInfo* type);
void FUN_1426ebfa0(ObjectTypeInfo* type);

struct TypePtr {
    TypePtr() : ptr(0) {}
    TypePtr(const TypePtr& other) : ptr(other.ptr)
    {
        if (other.ptr)
            FUN_1426ed160(other.ptr);
    }
    ~TypePtr()
    {
        ObjectTypeInfo* p = ptr;
        if (p && FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            HeapFree(p);
        }
    }
    ObjectTypeInfo* ptr;
};

struct TypeEntry {
    TypePtr key;
    TypeEntry* next;                        // +0x08
};

extern char DAT_14380b50c[];
void FUN_1413033a0(void* entry);

struct TypeSet_FUN_141318270 {
    __declspec(noalias) TypeSet_FUN_141318270(uint32_t count);
    TypeSet_FUN_141318270() : capacity(0), free(0), good(0), sentinel((TypeEntry*)DAT_14380b50c), entries(0) {}
    ~TypeSet_FUN_141318270();
    void Swap(TypeSet_FUN_141318270& other)
    {
        uint32_t c = capacity; capacity = other.capacity; other.capacity = c;
        uint32_t f = free; free = other.free; other.free = f;
        uint32_t g = good; good = other.good; other.good = g;
        TypeEntry* s = sentinel; sentinel = other.sentinel; other.sentinel = s;
        TypeEntry* e = entries; entries = other.entries; other.entries = e;
    }
    uint32_t unk00;
    uint32_t capacity;                      // +0x04
    uint32_t free;                          // +0x08
    uint32_t good;                          // +0x0c
    TypeEntry* sentinel;                    // +0x10
    uint64_t allocator;                     // +0x18
    TypeEntry* entries;                     // +0x20
};

__declspec(noalias) void FUN_1412f9a60(TypeSet_FUN_141318270* set, void (*release)(void*), bool freeMemory);
void FUN_141303820(TypeSet_FUN_141318270* set)
{
    uint32_t oldCap = set->capacity;
    uint32_t newCap = oldCap ? (oldCap * 2) : 8;
    TypeEntry* oldEntries = set->entries;
    TypeEntry* newEntries = (TypeEntry*)HeapAllocate(sizeof(TypeEntry) * newCap);
    for (uint32_t i = 0; i < newCap; ++i)
        newEntries[i].next = 0;
    set->capacity = newCap;
    set->free = newCap;
    set->good = newCap;
    set->entries = newEntries;
    if (oldEntries) {
        for (uint32_t i = 0; i < oldCap; ++i) {
            if (oldEntries[i].next) {
                uint32_t h;
                FUN_141b10830(&h, oldEntries[i].key.ptr, 0);
                TypeEntry* e = &newEntries[h & (newCap - 1)];
                e->key.ptr = oldEntries[i].key.ptr;
                e->next = set->sentinel;
                --set->free;
            }
        }
        HeapFree(oldEntries);
    }
}

inline TypeSet_FUN_141318270::~TypeSet_FUN_141318270()
{
    FUN_1412f9a60(this, FUN_1413033a0, true);
}

struct TypeSet {
    TypeSet(uint32_t count) : base(count) {}
    TypeSet() {}
    uint64_t header;
    TypeSet_FUN_141318270 base;
};

struct TypeSetHolder {
    TypeSetHolder() : refCount(0) {}
    long refCount;
    uint32_t pad04;
    TypeSet set;                            // +0x08 (base at +0x10)
};

struct TypeSetPtr {
    TypeSetPtr(TypeSetHolder* p) : ptr(p)
    {
        if (p)
            _InterlockedIncrement(&p->refCount);
    }
    ~TypeSetPtr()
    {
        TypeSetHolder* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->set.base.~TypeSet_FUN_141318270();
            HeapFree(p);
        }
    }
    TypeSetHolder* operator->() const { return ptr; }
    TypeSetHolder* ptr;
};

struct MapEntry;
extern char DAT_1438bec98[];
void FUN_142767c00(void* entry);

struct TypeMap_FUN_142797c30 {
    __declspec(noalias) TypeMap_FUN_142797c30(uint32_t count);
    TypeMap_FUN_142797c30() : capacity(0), free(0), good(0), sentinel((MapEntry*)DAT_1438bec98), entries(0) {}
    ~TypeMap_FUN_142797c30();
    void Swap(TypeMap_FUN_142797c30& other)
    {
        uint32_t c = capacity; capacity = other.capacity; other.capacity = c;
        uint32_t f = free; free = other.free; other.free = f;
        uint32_t g = good; good = other.good; other.good = g;
        MapEntry* s = sentinel; sentinel = other.sentinel; other.sentinel = s;
        MapEntry* e = entries; entries = other.entries; other.entries = e;
    }
    uint32_t unk00;
    uint32_t capacity;                      // +0x04
    uint32_t free;                          // +0x08
    uint32_t good;                          // +0x0c
    MapEntry* sentinel;                     // +0x10
    uint64_t allocator;                     // +0x18
    MapEntry* entries;                      // +0x20
};

__declspec(noalias) void FUN_142753550(TypeMap_FUN_142797c30* map, void (*release)(void*), bool freeMemory);
struct MapEntry {
    BSFixedString key;
    TypeSetPtr value;
    MapEntry* next;
};
bool FUN_142797870(TypeMap_FUN_142797c30* map, MapEntry* entries, uint32_t hash, const CachedString_FUN_141b41ca0* key, const TypeSetPtr* value, bool* inserted)
{
    if (!entries)
        return false;
    uint32_t mask = map->capacity - 1;
    MapEntry* e = &entries[hash & mask];
    if (!e->next) {
        e->key.data = key->str.data;
        e->value.ptr = value->ptr;
        if (value->ptr) _InterlockedIncrement(&value->ptr->refCount);
        e->next = map->sentinel;
        --map->free;
        return true;
    }
    MapEntry* p = e;
    do {
        if (p->key.data == key->str.data) {
            p->value.ptr = value->ptr;
            return true;
        }
        p = p->next;
    } while (p != map->sentinel);
    if (!map->free)
        return false;
    MapEntry* slot = 0;
    do {
        map->good = (map->good - 1) & mask;
        if (!entries[map->good].next)
            slot = &entries[map->good];
    } while (!slot);
    --map->free;
    uint32_t homeHash;
    FUN_141b10830(&homeHash, e->key.data, 0);
    MapEntry* home = &entries[homeHash & (map->capacity - 1)];
    if (e == home) {
        slot->key.data = key->str.data;
        slot->value.ptr = value->ptr;
        slot->next = e->next;
        e->next = slot;
    } else {
        MapEntry* prev = home;
        while (prev->next != e) prev = prev->next;
        memcpy_s(slot, sizeof(MapEntry), e, sizeof(MapEntry));
        prev->next = slot;
        e->key.data = key->str.data;
        e->value.ptr = value->ptr;
        e->next = map->sentinel;
    }
    return true;
}
__declspec(noalias) void FUN_142798880(TypeMap_FUN_142797c30* map);

inline TypeMap_FUN_142797c30::~TypeMap_FUN_142797c30()
{
    FUN_142753550(this, FUN_142767c00, true);
}

struct TypeMap {
    TypeMap(uint32_t count) : base(count) {}
    TypeMap() {}
    uint64_t header;
    TypeMap_FUN_142797c30 base;
};

struct TypeMapHolder {
    TypeMapHolder() : refCount(0) {}
    long refCount;
    uint32_t pad04;
    TypeMap map;                            // +0x08 (base at +0x10)
};

struct TypeMapPtr {
    void Assign(TypeMapHolder* p)
    {
        if (p)
            _InterlockedIncrement(&p->refCount);
        TypeMapHolder* old = ptr;
        if (old != p) {
            ptr = p;
            p = old;
        }
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->map.base.~TypeMap_FUN_142797c30();
            HeapFree(p);
        }
    }
    TypeMapHolder* ptr;
};

class StringTable;
bool FUN_14270e130(StringTable* strings, SaveStream* stream, CachedString_FUN_141b41ca0* name);

class LoadContext {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0a();
    virtual bool GetTypeInfo(uint64_t typeID, TypePtr* out);
    virtual void V0c(); virtual void V0d(); virtual void V0e(); virtual void V0f();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14();
    virtual StringTable* GetStrings();
};

class ErrorLog {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0a(); virtual void V0b();
    virtual void V0c(); virtual void V0d(); virtual void V0e(); virtual void V0f();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V1a(); virtual void V1b();
    virtual void V1c(); virtual void V1d(); virtual void V1e(); virtual void V1f();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V2a(); virtual void V2b();
    virtual void V2c(); virtual void V2d(); virtual void V2e(); virtual void V2f();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33();
    virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37();
    virtual void V38(); virtual void V39(); virtual void V3a(); virtual void V3b();
    virtual void V3c();
    virtual void PostError(const ErrorMessage_FUN_14270a140& error, int severity);
};

bool FUN_142795800(SaveStream* stream, LoadContext* context, ErrorLog* log, bool* outOk, TypeMapPtr* outMap)
{
    uint32_t count = 0;
    bool ok = ReadValue(stream, count);
    TypeMap map(count);
    for (uint32_t i = 0; i < count; ++i) {
        if (!ok)
            break;
        CachedString_FUN_141b41ca0 name;
        uint32_t typeCount = 0;
        ok = FUN_14270e130(context->GetStrings(), stream, &name) && ReadValue(stream, typeCount);
        TypeSet set(typeCount);
        uint32_t j = 0; uint32_t* apJ[1] = { &j }; for (; *apJ[0] < typeCount; ++(*apJ[0])) {
            if (!ok)
                break;
            uint64_t typeID = 0;
            ok = ReadValue(stream, typeID);
            if (ok) {
                TypePtr type;
                if (context->GetTypeInfo(typeID, &type)) {
                    uint32_t hash;
                    FUN_141b10830(&hash, type.ptr, 0);
                    for (;;) {
                        TypeEntry* entries = set.base.entries;
                        if (entries) {
                            uint32_t mask = set.base.capacity - 1;
                            TypeEntry* e = &entries[hash & mask];
                            if (!e->next) {
                                new (&e->key) TypePtr(type);
                                e->next = set.base.sentinel;
                                --set.base.free;
                                break;
                            }
                            TypeEntry* p = e;
                            do {
                                if (p->key.ptr == type.ptr)
                                    goto found;
                                p = p->next;
                            } while (p != set.base.sentinel);
                            TypeEntry* slot = 0;
                            if (set.base.free) {
                                do {
                                    set.base.good = (set.base.good - 1) & mask;
                                    TypeEntry* c = &entries[set.base.good];
                                    if (!c->next)
                                        slot = c;
                                } while (!slot);
                                --set.base.free;
                                uint32_t homeHash;
                                FUN_141b10830(&homeHash, e->key.ptr, 0);
                                TypeEntry* home = &entries[homeHash & (set.base.capacity - 1)];
                                if (e == home) {
                                    TypeEntry* next = e->next;
                                    new (&slot->key) TypePtr(type);
                                    slot->next = next;
                                    e->next = slot;
                                } else {
                                    TypeEntry* prev = home;
                                    while (prev->next != e)
                                        prev = prev->next;
                                    memcpy_s(slot, sizeof(TypeEntry), e, sizeof(TypeEntry));
                                    prev->next = slot;
                                    new (&e->key) TypePtr(type);
                                    e->next = set.base.sentinel;
                                }
                                break;
                            }
                        }
                        FUN_141303820(&set.base);
                    }
                found:;
                } else {
                    char buffer[0x400];
                    FUN_1400431d0(buffer, 0x400, DAT_1430827f0, typeID);
                    log->PostError(BSScript::Internal::CachedErrorMessageImpl<char*>(buffer), 2);
                    *outOk = false;
                }
            }
        }
        if (ok) {
            if (set.base.capacity != set.base.free) {
                void* memory = HeapAllocate(sizeof(TypeSetHolder));
                TypeSetHolder* holder = memory ? new (memory) TypeSetHolder : 0;
                TypeSetPtr value(holder);
                set.base.Swap(value->set.base);
                uint32_t hash;
                FUN_141b10830(&hash, name.str.data, 0);
                bool inserted;
                while (!FUN_142797870(&map.base, map.base.entries, hash, &name, &value, &inserted))
                    FUN_142798880(&map.base);
            }
        } else {
            log->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(DAT_142d8f538), 2);
        }
    }
    if (ok && (map.base.capacity - map.base.free) != 0) {
        void* memory = HeapAllocate(sizeof(TypeMapHolder));
        TypeMapHolder* holder = memory ? new (memory) TypeMapHolder : 0;
        outMap->Assign(holder);
        map.base.Swap(outMap->ptr->map.base);
    }
    return ok;
}
}   // namespace f4m_142795800
