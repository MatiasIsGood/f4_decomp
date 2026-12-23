// src/f4staging/f4blk_141340000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include <string.h>

// @f4 0x141349720
namespace f4m_141349720 {
struct QuestMapTraits {};
struct QuestHashPolicy {};
class QuestMapKernel : public QuestMapTraits, public QuestHashPolicy {
public:
    unsigned int uiSize, uiFree, uiLastFree;
    void* pTerminator;
    QuestMapKernel(void* terminator) : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(terminator) {}
};
struct QuestMapAllocator {};
class QuestScatterTable : public QuestMapKernel, public QuestMapAllocator {
public:
    void* pTable;
    QuestScatterTable(void* terminator) : QuestMapKernel(terminator), pTable(0) {}
};
struct QuestHashMapTraits {};
class QuestIdSet : public QuestHashMapTraits, public QuestScatterTable {
public:
    QuestIdSet(void* terminator) : QuestScatterTable(terminator) {}
};
namespace GameScript { class QuestCallbackMgr; }
extern GameScript::QuestCallbackMgr* DAT_145adcff0;
struct QuestSingletonTraits {};
struct QuestSingletonBuffer {};
template<class T> class QuestSingleton : public QuestSingletonTraits, public QuestSingletonBuffer {
public:
    QuestSingleton() { DAT_145adcff0 = static_cast<T*>(this); }
};
struct TESQuestStageItemDoneEvent;
struct TESQuestStartStopEvent;
struct BGSEventProcessedEvent;
template<class T> class BSTEventSink { public: virtual ~BSTEventSink(); };
class InitializingSpinLock : public BSSpinLock {
public:
    InitializingSpinLock() {
        BSSpinLock& lock = *this;
        lock.owningThread = 0;
        lock.lockCount = 0;

    }
};
extern unsigned int DAT_143810684, DAT_143810688, DAT_14381068c;
void FUN_140436fc0(BSTEventSink<TESQuestStageItemDoneEvent>*);
void FUN_140437050(BSTEventSink<TESQuestStartStopEvent>*);
void FUN_1404347b0(BSTEventSink<BGSEventProcessedEvent>*);
namespace GameScript {
class QuestCallbackMgr : public QuestSingleton<QuestCallbackMgr>, public BSTEventSink<TESQuestStageItemDoneEvent>, public BSTEventSink<TESQuestStartStopEvent>, public BSTEventSink<BGSEventProcessedEvent> {
public:
    InitializingSpinLock kWaitingOnQuestStartLock;
    QuestIdSet kWaitingOnQuestStart;
    InitializingSpinLock kWaitingOnQuestStageLock;
    QuestIdSet kWaitingOnQuestStage;
    InitializingSpinLock kWaitingOnProcessEventLock;
    QuestIdSet kWaitingOnProcessEvent;
    QuestCallbackMgr();
    virtual ~QuestCallbackMgr();
};
// src: PC_PDB_2019 0x141349720
QuestCallbackMgr::QuestCallbackMgr()
    : kWaitingOnQuestStart(&DAT_143810684), kWaitingOnQuestStage(&DAT_143810688), kWaitingOnProcessEvent(&DAT_14381068c)
{
    FUN_140436fc0(this);
    FUN_140437050(this);
    FUN_1404347b0(this);
}
}
}   // namespace f4m_141349720

// @f4 0x1413498f0
namespace f4m_1413498f0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

extern char DAT_143810690[];
void FUN_141352550(void* entry);

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static __forceinline void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        T* object = other.pPtr;
        if (object)
            Manager::Acquire(object);
    }
    BSTSmartPointer(T* object) : pPtr(object)
    {
        if (object)
            Manager::Acquire(object);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            Manager::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    BSTSmartPointer& operator=(T* object)
    {
        T* previous = pPtr;
        if (previous != object) {
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        new (&entry.first) K(key);
        new (&entry.second) V(value);
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    BSTScatterTableHeapAllocator() {}

    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    BSTScatterTableKernel(Entry* marker) : size(0), freeCount(0), lastFree(0), sentinel(marker) {}

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x14134e870
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase() : BSTScatterTableKernel<Traits>(reinterpret_cast<typename Kernel::Entry*>(DAT_143810690)) { this->entries = 0; }
    typedef void (*DestroyFunction)(void*);
    ~BSTScatterTableBase() { FUN_14134e1b0(FUN_141352550, true); }
    void FUN_14134e1b0(DestroyFunction destroy, bool release);

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace BSScript {
class IVirtualMachine;
}

namespace GameScript {
namespace QuestMgrInternal {
class WaitingOnQuestStageItemScripts;

class WaitingOnQuestStageScripts : public BSIntrusiveRefCounted {
public:
    WaitingOnQuestStageScripts(unsigned int auiQuestFormID) : uiQuestFormID(auiQuestFormID) {}

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    bool AddWaitingScript(unsigned int auiStageToWaitFor, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);

    unsigned int uiQuestFormID;
    BSTHashMap<unsigned int, BSTSmartPointer<WaitingOnQuestStageItemScripts>, BSTDefaultScatterTable> kStages;
};
}

class QuestCallbackMgr {
public:
    bool WaitForQuestStage(unsigned int auiQuestFormID, unsigned int auiStageToWaitFor, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    BSSpinLock kWaitingOnQuestStageLock;
    BSTHashMap<unsigned int, BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStageScripts>, BSTDefaultScatterTable> kWaitingOnQuestStage;
};

// src: PC_PDB_2019 0x1413498f0
bool QuestCallbackMgr::WaitForQuestStage(unsigned int auiQuestFormID, unsigned int auiStageToWaitFor, unsigned int auiStackID, BSScript::IVirtualMachine* apVM)
{
    AutoMemContext context(0x12);
    bool bresult = false;
    BSAutoLock<BSSpinLock> lock(kWaitingOnQuestStageLock);

    BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStageScripts> spscripts;
    if (!kWaitingOnQuestStage.GetAt(auiQuestFormID, spscripts) || !spscripts) {
        spscripts = new QuestMgrInternal::WaitingOnQuestStageScripts(auiQuestFormID);
        kWaitingOnQuestStage.SetAt(auiQuestFormID, spscripts);
    }
    if (spscripts)
        bresult = spscripts->AddWaitingScript(auiStageToWaitFor, auiStackID, apVM);
    return bresult;
}
}
}   // namespace f4m_1413498f0

// @f4 0x141349b80
namespace f4m_141349b80 {
// GameScript::QuestCallbackMgr::ClearStageWait (0x141349b80): stops one script stack waiting on a quest stage, and
// forgets the quest once nothing waits on it.

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // the thread's memory context id

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    unsigned int uiPrevious;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

template <>
struct BSTScatterTableDefaultHashPolicy<unsigned int>
{
    unsigned int operator()(const unsigned int& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    entry_type* FindIn(entry_type* apEntries, unsigned int uiHash, const key_type& kKey) const
    {
        entry_type* pFound = 0;
        if (apEntries)
        {
            entry_type* pEntry = &apEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

public:
    template <class V>
    __forceinline bool GetValueData(const key_type& kKey, unsigned __int64 aulData, V& rValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        return GetValueImpl(kKey, uiHash, rValue);
    }

protected:

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindIn(pEntries, uiHash, kKey);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    // Copies out the key's value; false when the key is not there.
    template <class V>
    bool GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& akKey, V& arValue) const;

    template <class V>
    __forceinline bool GetAt(const key_type& akKey, V& arValue) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        return GetAt(this->pEntries, uiHash, akKey, arValue);
    }

    // Removes whatever entry the key has.
    struct AlwaysMatchFunctor
    {
        bool operator()(value_type&) { return true; }
    };

    __forceinline void Remove(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchFunctor kFunctor;
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    // Hands the removed value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(value_type* apValue) : pValue(apValue) {}

        value_type* pValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor);

    __forceinline void RemoveAtData(const key_type& akKey, unsigned __int64 aulData, value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void RemoveAtHash(const key_type& akKey, unsigned int auiHash, value_type& arValue)
    {
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, auiHash, akKey, kFunctor);
    }

    __forceinline value_type RemoveAndGet(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        value_type kValue;
        AlwaysMatchExtractValueFunctor kFunctor(&kValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
        return kValue;
    }

    __forceinline void RemoveAt(const key_type& akKey, value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

// Unlinks the key's entry if the functor accepts it.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pEntry = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pEntry->pNext)
        return false;
    entry_type* pPrev = 0;
    while (!(pEntry->kKey == akKey))
    {
        pPrev = pEntry;
        pEntry = pEntry->pNext;
        if (pEntry == this->pSentinel)
            return false;
    }
    if (!arFunctor(pEntry->kValue))
        return false;
    if (pEntry->pNext == this->pSentinel)
    {
        if (pPrev)
            pPrev->pNext = this->pSentinel;
        pEntry->pNext = 0;
    }
    else
    {
        // Pull the next entry of the chain into this bucket, then free its old slot.
        entry_type* pNext = pEntry->pNext;
        entry_type* pHome = &apEntries[typename Traits::hash_policy()(pNext->kKey) & (this->uiCapacity - 1)];
        if (pHome != pEntry)
        {
            entry_type* pWalk = pHome;
            while (pWalk->pNext != pNext)
                pWalk = pWalk->pNext;
            pWalk->pNext = pEntry;
        }
        memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
        pNext->pNext = 0;
        if (this->uiGood == (unsigned int)(pNext - apEntries))
            this->uiGood = (unsigned int)(pEntry - apEntries);
    }
    ++this->uiFree;
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
public:
    bool FUN_141352f40(const Key& akKey);     // BSTHashMapBase<...>::Remove
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr && !pPtr->DecRef())
            delete pPtr;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        if (pPtr == arRhs.pPtr)
            return *this;
        T* pNew = arRhs.pPtr;
        if (pNew)
            pNew->IncRef();
        T* pOld = pPtr;
        pPtr = pNew;
        if (pOld && !pOld->DecRef())
            delete pOld;
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class T>
struct BSTScatterTableDefaultHashPolicy<BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> >
{
    unsigned int operator()(const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pPtr, 0);
        return uiHash;
    }
};

enum BSEventNotifyControl
{
    BSEventNotifyControl_kContinue = 0,
    BSEventNotifyControl_kStop = 1
};

template <class Event>
class BSTEventSource;


namespace GameScript
{
    namespace
    {
        class WaitingOnQuestStageItemScripts;
    }

    namespace QuestMgrInternal
    {
        // The scripts waiting on the stages of one quest.
        class WaitingOnQuestStageScripts
        {
        public:
            void IncRef() { _InterlockedIncrement(&uiRefCount); }
            long DecRef() { return _InterlockedDecrement(&uiRefCount); }
            bool Empty() const { return kItems.QSize() == 0; }
            void ClearWait(unsigned int auiStage, unsigned int auiStackID);

            void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

            typedef BSTSmartPointer<WaitingOnQuestStageItemScripts, BSTSmartPointerIntrusiveRefCount> ItemPtr;

            static void FUN_141352550(ItemPtr& arItem);     // releases one entry's value

            struct ItemMap : public BSTScatterTableBase<BSTScatterTableTraits<unsigned int, ItemPtr, BSTScatterTableDefaultKVStorage,
                                                                             BSTScatterTableDefaultHashPolicy<unsigned int>,
                                                                             BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ItemPtr, BSTScatterTableDefaultKVStorage> >,
                                                                             8> >
            {
                ~ItemMap() { FUN_14134e1b0(&FUN_141352550, true); }
                void FUN_14134e1b0(void (*apfnRelease)(ItemPtr&), bool abFree);     // KillTable
            };

            volatile long uiRefCount;   // 00
            char cPad04[0xc];
            ItemMap kItems;             // 10
        };
    }

    class QuestCallbackMgr
    {
    public:
        void ClearStageWait(unsigned int auiQuestFormID, unsigned int auiStageToWaitFor, unsigned int auiStackID);

        char cPad00[0x58];
        BSSpinLock kWaitingOnQuestStageLock;    // 58
        BSTHashMap<unsigned int, BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStageScripts, BSTSmartPointerIntrusiveRefCount> > kWaitingOnQuestStage;   // 60
    };
}

// src: PC_PDB_2019 0x141349b80
void GameScript::QuestCallbackMgr::ClearStageWait(unsigned int auiQuestFormID, unsigned int auiStageToWaitFor, unsigned int auiStackID)
{
    BSAutoLock<BSSpinLock> kLock(kWaitingOnQuestStageLock);
    BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStageScripts> pWaiting;
    if (kWaitingOnQuestStage.GetValue(auiQuestFormID, pWaiting) && pWaiting)
    {
        MemoryContextScope kContext(0x12);
        pWaiting->ClearWait(auiStageToWaitFor, auiStackID);
        if (pWaiting->Empty())
            kWaitingOnQuestStage.Remove(auiQuestFormID);
    }
}
}   // namespace f4m_141349b80

// @f4 0x141349d60
namespace f4m_141349d60 {
// Source: disassembly of 0x141349d60 + PDB function facts (GameScript::QuestCallbackMgr::ProcessEvent, params arEvt, __formal)
// and PDB class layouts of GameScript::QuestCallbackMgr, TESQuestStageItemDoneEvent,
// GameScript::QuestMgrInternal::WaitingOnQuestStageScripts, BSIntrusiveRefCounted, BSTHashMap / BSTHashMapBase /
// BSTDefaultScatterTable / BSTScatterTable / BSTScatterTableBase / BSTScatterTableKernel / BSTScatterTableEntry /
// BSTScatterTableDefaultKVStorage; shared headers BSSpinLock.h, MemoryManager.h

// src: PC_PDB_2019 return type of the BSTEventSink<T>::ProcessEvent overrides (decorated W4BSEventNotifyControl)
enum BSEventNotifyControl { kContinue, kStop };   // src: reasoned (0 = keep notifying)

template <class T0> class BSTEventSource;

// src: PC_PDB_2019 BSTEventSink<T> (flag-only copy of BSTEventSink.h, with the ProcessEvent slot the overrides name)
template <class T0> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T0& arEvt, BSTEventSource<T0>* apSource) = 0;   // src: PC_PDB_2019 (overrides' declaration; apSource reasoned)
};

// src: PC_PDB_2019 TESQuestStageItemDoneEvent
struct TESQuestStageItemDoneEvent {
    unsigned int uiQuestFormID;   // 0x0
    unsigned short usStageID;     // 0x4
    unsigned char ucItemID;       // 0x6
};
struct TESQuestStartStopEvent;
struct BGSEventProcessedEvent;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiSeed);   // shared symbol map (parameter names: src: reasoned)
}

// the thread's memory-context word (.tls offset 0x9c0); the symbol map has no name for it
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// sets the thread's memory context for a scope and puts the old one back at exit
struct MemoryContextScope {   // src: reasoned (save/set/restore of the context word)
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;   // src: reasoned
};

template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 BSTScatterTableDefaultKVStorage<K,V> (Key 0x0, Value 0x8)
template <class K, class V> struct BSTScatterTableDefaultKVStorage {
    K Key;
    V Value;
};

// src: PC_PDB_2019 BSTScatterTableEntry<K,V,Storage> (pNext 0x10)
template <class K, class V, template <class, class> class S> struct BSTScatterTableEntry : public S<K, V> {
    BSTScatterTableEntry* pNext;
};

template <class K> struct BSTScatterTableDefaultHashPolicy {   // src: PC_PDB_2019 (empty)
    unsigned int CalculateHash(const K& akKey) const   // src: reasoned (CRC of the key)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, 0);
        return uiHash;
    }
};
template <class E> struct BSTScatterTableHeapAllocator {};       // src: PC_PDB_2019 (empty)

template <class K, class V, template <class, class> class S, class H, class A, int N>
struct BSTScatterTableTraits {   // src: PC_PDB_2019 (empty)
    typedef K KeyType;   // src: reasoned
    typedef BSTScatterTableEntry<K, V, S> EntryType;   // src: reasoned
};

// src: PC_PDB_2019 BSTScatterTableKernel<Traits> (uiSize 0x4, uiFree 0x8, uiLastFree 0xc, pTerminator 0x10)
template <class Tr, class H> class BSTScatterTableKernel : public Tr, public H {
public:
    typedef typename Tr::EntryType EntryType;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PC_PDB_2019 BSTScatterTableBase<Traits> (pTable 0x20)
template <class Tr> class BSTScatterTableBase;
template <class K, class V, template <class, class> class S, class H, class A, int N>
class BSTScatterTableBase<BSTScatterTableTraits<K, V, S, H, A, N> >
    : public BSTScatterTableKernel<BSTScatterTableTraits<K, V, S, H, A, N>, H>, public A {
public:
    typedef BSTScatterTableEntry<K, V, S> EntryType;
    ~BSTScatterTableBase();
    bool empty() const { return this->uiSize - this->uiFree == 0; }   // src: reasoned
    EntryType* FindEntry(const K& akKey, unsigned int auiHash) const   // src: reasoned (the bucket of the hash, then its chain to the terminator)
    {
        EntryType* pFound = 0;   // src: reasoned
        if (pTable) {
            EntryType* pEntry = &pTable[auiHash & (this->uiSize - 1)];
            if (pEntry && pEntry->pNext) {   // src: reasoned (an empty bucket has no next link)
                do {
                    if (pEntry->Key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != this->pTerminator);
            }
        }
        return pFound;
    }
private:
    template <class F> void KillTable(F& afnRelease, bool abFree);   // shared symbol map (parameter names: src: reasoned)
public:
    EntryType* pTable;
};

template <class K, class V, template <class, class> class S, template <class> class H, template <class> class A, int N>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<K, V, S, H<K>, A<BSTScatterTableEntry<K, V, S> >, N> > {};

template <class K, class V> struct BSTDefaultScatterTable
    : public BSTScatterTable<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8> {};

template <class K, class V, class T> struct BSTHashMapTraits {};   // src: PC_PDB_2019 (empty)

// src: PC_PDB_2019 BSTHashMapBase<Traits> (traits at 0x0, the table at 0x8)
template <class Tr> class BSTHashMapBase;
template <class K, class V, class T>
class BSTHashMapBase<BSTHashMapTraits<K, V, T> > : public BSTHashMapTraits<K, V, T>, public T {
public:
    bool GetValue(const K& akKey, V& arValue) const   // src: reasoned
    {
        const unsigned int uiHash = this->CalculateHash(akKey);
        typename T::EntryType* pFound = this->FindEntry(akKey, uiHash);
        const bool bFound = pFound != 0;   // Q14: the result is kept as a flag and tested, as the game does (setne, test)
        if (bFound)
            arValue = pFound->Value;
        return bFound;
    }
    bool Remove(const K& akKey);   // shared symbol map
};

template <class K, class V, template <class, class> class T>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, T<K, V> > > {};

namespace GameScript {
    namespace { class WaitingOnQuestStageItemScripts; }
    namespace QuestMgrInternal {
        class WaitingOnQuestStartScripts;
        class WaitingOnQuestStageScripts;
    }
}

// the table's do-nothing release callback (3 bytes); the symbol map has no name for it
void FUN_141352550(const unsigned int&, const BSTSmartPointer<GameScript::WaitingOnQuestStageItemScripts, BSTSmartPointerIntrusiveRefCount>&);

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::WaitingOnQuestStageItemScripts, BSTSmartPointerIntrusiveRefCount>,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::WaitingOnQuestStageItemScripts, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> >, 8> >
    StageItemTableBase;   // src: reasoned (short name for the stage table's base)

template <>
inline StageItemTableBase::~BSTScatterTableBase() { KillTable(FUN_141352550, true); }   // src: reasoned (the release callback does nothing)

// src: PC_PDB_2019 BSIntrusiveRefCounted (uiRefCount 0x0)
class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

namespace GameScript {
namespace QuestMgrInternal {

// src: PC_PDB_2019 GameScript::QuestMgrInternal::WaitingOnQuestStageScripts (uiQuestFormID 0x4, kStages 0x8)
class WaitingOnQuestStageScripts : public BSIntrusiveRefCounted {
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }   // src: reasoned (the game frees through the memory manager)
    void HandleItemDone(unsigned int auiStage, unsigned int auiItem);   // shared symbol map (parameter names: src: reasoned)

    unsigned int uiQuestFormID;
    BSTHashMap<unsigned int, BSTSmartPointer<WaitingOnQuestStageItemScripts, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kStages;
};

}  // namespace QuestMgrInternal
}  // namespace GameScript

// src: PC_PDB_2019 class layout BSTSmartPointer (pPtr)
template <>
class BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts, BSTSmartPointerIntrusiveRefCount> {
public:
    typedef GameScript::QuestMgrInternal::WaitingOnQuestStageScripts T;   // src: reasoned
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0)
            delete p;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)   // src: reasoned
    {
        T* pOld = pPtr;
        if (pOld != arRhs.pPtr) {
            T* pNew = arRhs.pPtr;   // Q14: the new pointer read once into a local, then stored and its count raised, as the game's register use shows
            pPtr = pNew;
            if (pPtr)
                _InterlockedIncrement(reinterpret_cast<long*>(&pNew->uiRefCount));
            if (pOld && _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }   // src: reasoned
    operator bool() const { return pPtr != 0; }   // src: reasoned

    T* pPtr;
};

template <class T0, class T1> struct BSTSDMTraits { typedef T1 OpType; };   // src: PC_PDB_2019 (empty; OpType src: reasoned)
template <class T0> struct BSTSingletonSDMOpStaticBuffer {};             // src: PC_PDB_2019 (empty)
template <class Tr> struct BSTSingletonSDMBase : public Tr, public Tr::OpType {};   // src: PC_PDB_2019 (traits at 0, the op at 1)
template <class T0, template <class> class T1> struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T0, T1<T0> > > {};   // src: PC_PDB_2019

namespace GameScript {

// src: PC_PDB_2019 GameScript::QuestCallbackMgr (200 bytes)
class QuestCallbackMgr : public BSTEventSink<TESQuestStageItemDoneEvent>,
                         public BSTEventSink<TESQuestStartStopEvent>,
                         public BSTEventSink<BGSEventProcessedEvent>,
                         public BSTSingletonSDM<QuestCallbackMgr, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual BSEventNotifyControl ProcessEvent(const TESQuestStageItemDoneEvent& arEvt, BSTEventSource<TESQuestStageItemDoneEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESQuestStartStopEvent& arEvt, BSTEventSource<TESQuestStartStopEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSEventProcessedEvent& arEvt, BSTEventSource<BGSEventProcessedEvent>*);

    BSSpinLock kWaitingOnQuestStartLock;   // 0x1c
    BSTHashMap<unsigned int, BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStartScripts, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kWaitingOnQuestStart;   // 0x28
    BSSpinLock kWaitingOnQuestStageLock;   // 0x58
    BSTHashMap<unsigned int, BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStageScripts, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kWaitingOnQuestStage;   // 0x60
};

// src: PC_PDB_2019 0x141349d60
BSEventNotifyControl QuestCallbackMgr::ProcessEvent(const TESQuestStageItemDoneEvent& arEvt, BSTEventSource<TESQuestStageItemDoneEvent>*)
{
    BSAutoLock<BSSpinLock> kLock(kWaitingOnQuestStageLock);   // src: reasoned
    BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStageScripts, BSTSmartPointerIntrusiveRefCount> spWaiting;   // src: reasoned
    if (kWaitingOnQuestStage.GetValue(arEvt.uiQuestFormID, spWaiting) && spWaiting) {
        MemoryContextScope kContext(0x12);   // src: reasoned
        spWaiting->HandleItemDone(arEvt.usStageID, arEvt.ucItemID);
        if (spWaiting->kStages.empty())
            kWaitingOnQuestStage.Remove(arEvt.uiQuestFormID);
    }
    return kContinue;
}

}  // namespace GameScript
}   // namespace f4m_141349d60
