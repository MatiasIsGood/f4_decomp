// src/f4staging/f4blk_140810000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140813450
namespace f4m_140813450 {
class BSResourceNiBinaryStream {
public:
    virtual ~BSResourceNiBinaryStream();
    virtual operator bool() const;
    unsigned int GetLine(char* buffer, unsigned int capacity, int delimiter);
};

namespace BSStringUtilities {
char* Rstrip(char* string);
}

class SyncData;
SyncData* ReadSyncAnimDataForSubgraph(BSResourceNiBinaryStream& stream, unsigned int version,
                                     bool hasSubgraphs);

// src: PC_PDB_2019 0x140813450
SyncData* ReadSyncAnimData(BSResourceNiBinaryStream& stream)
{
    SyncData* result = nullptr;
    if (stream) {
        char line[1024];
        stream.GetLine(line, sizeof(line), '\n');
        BSStringUtilities::Rstrip(line);
        const unsigned short version = static_cast<unsigned short>(atoi(line + 1));
        unsigned int subgraphCount = 1;
        if (version > 1) {
            stream.GetLine(line, sizeof(line), '\n');
            BSStringUtilities::Rstrip(line);
            subgraphCount = static_cast<unsigned int>(_strtoui64(line, nullptr, 10));
        }

        for (unsigned int i = 0; i != subgraphCount; ++i)
            result = ReadSyncAnimDataForSubgraph(stream, version, version > 1);
    }
    return result;
}
}   // namespace f4m_140813450

// @f4 0x140813bf0
namespace f4m_140813bf0 {
// GetSynchronizedEventData (0x140813bf0): looks up the scene event data a synchronized animation graph gives an event.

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

struct SubgraphIdentifier
{
    unsigned __int64 ulIdentifier;
};

template <>
struct BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>
{
    unsigned int operator()(const SubgraphIdentifier& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey.ulIdentifier, 0);
        return uiHash;
    }
};

inline bool operator==(const SubgraphIdentifier& arLhs, const SubgraphIdentifier& arRhs) { return arLhs.ulIdentifier == arRhs.ulIdentifier; }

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

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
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

class NiTransform
{
public:
    float m[16];
};

namespace BGSSynchronizedAnimationManager
{
    struct SceneEventData
    {
        NiTransform Offset;                 // 00
        unsigned int uiLinkCRC;             // 40
        BSFixedString BehaviorGraphName;    // 48
    };
}

// The scene event data of one synchronized graph, by event name.
class SceneEventDataMap
{
public:
    bool FUN_140819fb0(const BSFixedString& akKey, BGSSynchronizedAnimationManager::SceneEventData& arValue) const;   // GetAtImpl
};

// What a synchronized graph knows about its scene.
struct SynchronizedGraphData
{
    char cPad00[0x40];
    SceneEventDataMap kSceneEvents;     // 40
};

// the synchronized graphs, by subgraph
extern BSTHashMap<SubgraphIdentifier, SynchronizedGraphData*> DAT_14374bb70;

// src: PC_PDB_2019 0x140813bf0
bool GetSynchronizedEventData(const SubgraphIdentifier& arGraphIdentifier, const BSFixedString& arEventName, BGSSynchronizedAnimationManager::SceneEventData& arSceneData)
{
    const SubgraphIdentifier* const& rpId = &arGraphIdentifier;
    SynchronizedGraphData* pData;
    return DAT_14374bb70.GetValue(*rpId, pData) && pData && pData->kSceneEvents.FUN_140819fb0(arEventName, arSceneData);
}
}   // namespace f4m_140813bf0

// @f4 0x140813cc0
namespace f4m_140813cc0 {
struct Entry
{
	void* key;
	void* value;
	Entry* next;
};

struct ScatterTable
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	Entry* sentinel;
	char pad20[0x8];
	Entry* entries;
};

extern ScatterTable DAT_14374bb70;
void FUN_141b10830(unsigned int*, void*, unsigned int);
bool FUN_140819940(void*, void*);

struct Iter
{
	Entry* entry;
	bool operator!=(const Iter& aOther) const { return entry != aOther.entry; }
	Entry* operator->() const { return entry; }
};

inline Iter End()
{
	Iter it = { 0 };
	return it;
}

inline Iter Find(ScatterTable& aTable, void* const& arKey)
{
	unsigned int hash;
	FUN_141b10830(&hash, arKey, 0);
	Entry* result = 0;
	if (aTable.entries)
	{
		Entry* e = &aTable.entries[hash & (aTable.capacity - 1)];
		if (e && e->next)
		{
			do
			{
				if (e->key == arKey)
				{
					result = e;
					break;
				}
				e = e->next;
			} while (e && e != aTable.sentinel);
		}
	}
	Iter it = { result };
	return it;
}

inline bool Get(ScatterTable& aTable, void* const& arKey, void*& arOut)
{
	Iter it = Find(aTable, arKey);
	const bool found = it != End();
	if (found)
		arOut = it->value;
	return found;
}

bool FUN_140813cc0(void** apThis, void* apArg1)
{
	void* v;
	return Get(DAT_14374bb70, *apThis, v) && FUN_140819940(v, apArg1);
}
}   // namespace f4m_140813cc0

// @f4 0x140813fd0
namespace f4m_140813fd0 {
struct Object_140813fd0
{
    char pad00[8];
    volatile long refCount;     // 0x08
    char pad0c[0x94];
    int count;                  // 0xa0
};

extern BSTArrayHeapAllocator DAT_145a588b8;
extern BSTArrayBase DAT_145a588c8;

void FUN_14080e110(Object_140813fd0* object);

int FUN_140813fd0(void* unused, Object_140813fd0** slot, bool* empty)
{
    *empty = (*slot)->count == 0;
    if (!*empty)
    {
        FUN_14080e110(*slot);
        return 1;
    }
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DAT_145a588b8);
    uint32_t capacity = DAT_145a588b8.capacity;
    uint32_t index = DAT_145a588c8.AddUninitialized(functor, capacity, 8);
    if (index != 0xffffffff)
    {
        Object_140813fd0** entry = (Object_140813fd0**)DAT_145a588b8.data + index;
        if (entry)
        {
            *entry = *slot;
            if (*slot)
                _InterlockedIncrement(&(*slot)->refCount);
        }
    }
    return 1;
}
}   // namespace f4m_140813fd0
