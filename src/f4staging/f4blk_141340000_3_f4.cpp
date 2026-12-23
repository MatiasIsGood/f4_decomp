// src/f4staging/f4blk_141340000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1413431d0
namespace f4m_1413431d0 {
// GameScript::Profiler::UnregisterScriptForProfile (0x1413431d0): stops profiling a script and closes its log.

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

    // Removes whatever entry the key has.
    struct AlwaysMatchFunctor
    {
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

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

class BSLog
{
public:
    ~BSLog();
};

namespace GameScript
{
    class Profiler
    {
    public:
        void UnregisterScriptForProfile(const BSFixedString& asScriptName);

        void* pVtable;                                          // 00
        BSSpinLock kDataLock;                                   // 08
        BSLog* pGlobalProfilingLog;                             // 10
        char kWatchedStacks[0x30];                              // 18
        BSTHashMap<BSFixedString, BSLog*> kWatchedScripts;      // 48
    };
}

// src: PC_PDB_2019 0x1413431d0
void GameScript::Profiler::UnregisterScriptForProfile(const BSFixedString& asScriptName)
{
    BSAutoLock<BSSpinLock> kLock(kDataLock);
    const BSFixedString* const& rpName = &asScriptName;
    BSLog* pLog;
    if (kWatchedScripts.GetValue(*rpName, pLog))
    {
        if (pLog)
        {
            pLog->~BSLog();
            MemoryManager::Instance().Deallocate(pLog, false);
        }
        kWatchedScripts.Remove(*rpName);
    }
}
}   // namespace f4m_1413431d0

// @f4 0x141343830
namespace f4m_141343830 {
class BSLog;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    static unsigned int Hash(Key key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int InitialSize>
struct BSTScatterTableTraits {};

template <class Traits>
struct BSTScatterTableBase
{
    typedef BSTScatterTableEntry<unsigned __int64, BSLog*, BSTScatterTableDefaultKVStorage> Entry;

    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    Entry* pSentinel;
    uint64_t ullPad18;
    Entry* pEntries;

private:
    void Rehash();

protected:
    void DoRehash() { Rehash(); }
};

template <class Traits>
struct BSTScatterTableKernel : BSTScatterTableBase<Traits>
{
    typedef BSTScatterTableEntry<unsigned __int64, BSLog*, BSTScatterTableDefaultKVStorage> Entry;

    struct NoOpPreviousValueFunctor
    {
    };

    template <class PrevFunctor>
    bool SetAt(Entry* entries, unsigned int hash, const unsigned __int64& key, BSLog* const& value, PrevFunctor& prev);

    void Insert(unsigned int hash, const unsigned __int64& key, BSLog* const& value)
    {
        NoOpPreviousValueFunctor prev;
        while (!SetAt(this->pEntries, hash, key, value, prev))
        {
            this->DoRehash();
        }
    }
};

typedef BSTScatterTableTraits<
    unsigned __int64,
    BSLog*,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned __int64>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSLog*, BSTScatterTableDefaultKVStorage> >,
    8> WatchedObjectTraits;

struct WatchedObjectMap
{
    uint64_t header;
    BSTScatterTableKernel<WatchedObjectTraits> kernel;
};

namespace BSScript {
class IProfilePolicy
{
public:
    virtual ~IProfilePolicy() {}
};
} // namespace BSScript

namespace GameScript {

class Profiler : public BSScript::IProfilePolicy
{
public:
    BSSpinLock kDataLock;
    BSLog* pGlobalProfilingLog;
    uint64_t watchedStacks[6];
    uint64_t watchedScripts[6];
    WatchedObjectMap kWatchedObjects;

    void HandleObjectMove(unsigned __int64 holdHandle, unsigned __int64 hnewHandle);
};

} // namespace GameScript


static inline bool GetAtImpl(
    BSTScatterTableKernel<WatchedObjectTraits>& table,
    unsigned __int64 key,
    BSLog*& outValue)
{
    typedef BSTScatterTableEntry<unsigned __int64, BSLog*, BSTScatterTableDefaultKVStorage> Entry;
    unsigned int oldHash;
    BSCRC32::GenerateCRC(oldHash, key, 0);
    Entry* found = 0;
    if (table.pEntries != 0)
    {
        Entry* entry = &table.pEntries[oldHash & (table.uiSize - 1)];
        if (entry != 0 && entry->pNext != 0)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry != 0 && entry != table.pSentinel);
        }
    }
    bool bFound = (found != 0);
    if (bFound)
        outValue = found->value;
    return bFound;
}

// src: PC_PDB_2019 0x141343830
void GameScript::Profiler::HandleObjectMove(unsigned __int64 holdHandle, unsigned __int64 hnewHandle)
{
    unsigned __int64 newKey = hnewHandle;
    BSAutoLock<BSSpinLock> lock(kDataLock);

    typedef BSTScatterTableEntry<unsigned __int64, BSLog*, BSTScatterTableDefaultKVStorage> Entry;
    BSTScatterTableKernel<WatchedObjectTraits>& table = kWatchedObjects.kernel;

    BSLog* plog;
    if (GetAtImpl(table, holdHandle, plog))
    {
        if (plog != 0)
        {
            unsigned int newHash = BSTScatterTableDefaultHashPolicy<unsigned __int64>::Hash(newKey);
            table.Insert(newHash, hnewHandle, plog);
        }

        unsigned int eraseHash;
        BSCRC32::GenerateCRC(eraseHash, holdHandle, 0);
        Entry* entries = table.pEntries;
        if (entries != 0)
        {
            Entry* cur = &entries[eraseHash & (table.uiSize - 1)];
            if (cur->pNext != 0)
            {
                Entry* prev = 0;
                do
                {
                    if (cur->key == holdHandle)
                    {
                        Entry* next = cur->pNext;
                        if (next == table.pSentinel)
                        {
                            if (prev != 0)
                                prev->pNext = table.pSentinel;
                            cur->pNext = 0;
                        }
                        else
                        {
                            cur->pNext = 0;
                            memcpy_s(cur, sizeof(Entry), next, sizeof(Entry));
                            next->pNext = 0;
                        }
                        ++table.uiFreeCount;
                        break;
                    }
                    prev = cur;
                    cur = cur->pNext;
                } while (cur != table.pSentinel);
            }
        }
    }
}
}   // namespace f4m_141343830

// @f4 0x141343c50
namespace f4m_141343c50 {
struct RefObj1343c50 {
    virtual void Release(int a);
    volatile long refCount;
};

struct RefPtr1343c50 {
    RefObj1343c50* p;
    RefPtr1343c50(RefObj1343c50* ptr) : p(ptr) {
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
    }
    ~RefPtr1343c50() {
        RefObj1343c50* cur = p;
        if (cur && _InterlockedDecrement(&cur->refCount) == 0) {
            cur->Release(1);
        }
    }
};

extern void* DAT_145adcf70;
extern void FUN_141b41d70(void* s, void* d);
extern void FUN_141b41e60(void* s);
extern void FUN_1426f0960(void* arr);

struct BSFixedStr {
    void* p;
    BSFixedStr() { FUN_141b41d70(this, &DAT_145adcf70); }
    ~BSFixedStr() { FUN_141b41e60(this); }
};

struct Arr1343c50 {
    union {
        void* p;
        uint32_t flags;
    };
    uint64_t q8;
    Arr1343c50() : p(0) { flags = 0; q8 = 0; }
    ~Arr1343c50() { FUN_1426f0960(this); }
};

extern void* DAT_142d90d58;

struct QueueItem1343c50 {
    void* vftable;
    RefPtr1343c50 ref;
    uint8_t b10;
    uint8_t unk11[7];
    Arr1343c50 arr18;
    BSFixedStr s28;
    BSFixedStr s30;
    BSFixedStr s38;
    QueueItem1343c50(RefObj1343c50* ptr)
        : vftable(&DAT_142d90d58), ref(ptr), b10(0) {}
};

struct Obj1343c50 {
    uint8_t unk00[8];
    BSSpinLock lock8;
};

extern bool FUN_141344270(Obj1343c50* self, QueueItem1343c50* item);
extern void FUN_1413427d0(Obj1343c50* self, uint32_t id);
extern void FUN_141344490(Obj1343c50* self, const char* msg, uint32_t id, uint32_t flag, QueueItem1343c50* item);

// src: PC_PDB_2019 0x141343c50
void fn_141343c50(Obj1343c50* self, uint32_t id, uint32_t flag, RefObj1343c50** ppObj) {
    QueueItem1343c50 item(*ppObj);
    {
        BSAutoLock<BSSpinLock> guard(self->lock8);
        if (!flag && FUN_141344270(self, &item)) {
            FUN_1413427d0(self, id);
        }
        FUN_141344490(self, "QUEUE_PUSH", id, flag, &item);
    }
}
}   // namespace f4m_141343c50
