// src/f4staging/f4blk_1416a0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x1416aa090
namespace f4m_1416aa090 {
struct BSFixedString {
    const char* data;
    ~BSFixedString();
};

class hkbAnimationBindingWithTriggers : public hkReferencedObject {};

class BSAnimationDBData;
namespace BShkbHkxDB { struct DBTraits {}; }

namespace BSResource {
    struct EntryBase;
    template <class T, class A> class Entry {};
    template <class D> class EntryDB;
    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };
    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };
    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };
    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType();
    };
}

typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs> AnimEntry;

namespace BSResource {
    template <> class EntryDB<BShkbHkxDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryQueue<AnimEntry> aQueues[32];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BShkbHkxDB::DBTraits>* DAT_1438ccfd0;

class LoadedIdleAnimData {
public:
    ~LoadedIdleAnimData();
    BSFixedString AnimationFilename;
    BSResource::RHandleType<AnimEntry, BSResource::EntryDB<BShkbHkxDB::DBTraits> > IdleHandle;
    hkRefPtr<hkbAnimationBindingWithTriggers> spBindingWithTriggers;
    uint64_t uiTemplate;
    const uint64_t uiAnimationGraph;
};

namespace BSResource {
    template <class T, class DB> inline RHandleType<T, DB>::~RHandleType() {
        T* pEnt = pEntry;
        if (pEnt) {
            DB* pDB = DAT_1438ccfd0;
            if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)pEnt)) {
                // The ring slot before the current one; kept as add/and like the shipped code.
                const uint32_t& ruiPrev = pDB->uiQueueIndex + 31;
                pDB->aQueues[ruiPrev & 31].Push(pEnt);
            }
        }
    }
}

// src: PC_PDB_2019 0x1416aa090
LoadedIdleAnimData::~LoadedIdleAnimData() {
}
}   // namespace f4m_1416aa090

// @f4 0x1416aa7c0
namespace f4m_1416aa7c0 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }
};

// src: PC_PDB_2019 (LoadingIdleAnimData, 0x28 bytes)
struct LoadingIdleAnimData
{
    char cData[0x28];
};

// src: PC_PDB_2019 (BSTScatterTable building blocks)
struct BSTSetKeyValuePolicy
{
};
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

// The end marker every empty scatter table points at.
extern char DAT_1436cfe80[];

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::EntryType Entry;

    BSTScatterTableBase()
        : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(reinterpret_cast<Entry*>(DAT_1436cfe80)), pEntries(0)
    {
    }

protected:
    ~BSTScatterTableBase();

public:
    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    Entry* pSentinel;           // 0x10
    void* pAllocatorPad;        // 0x18
    Entry* pEntries;            // 0x20
};

template <class Traits>
class BSTScatterTable : public BSTScatterTableBase<Traits>
{
};

// src: PC_PDB_2019 (BSTSet<K>: 8 bytes, then the scatter table)
template <class Key>
class BSTSet
{
public:
    void* pPad00;
    BSTScatterTable<BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >, 8> > kTable;   // 0x08
};

// The functor AddLoadedIdles hands to ConditionalRemove (body out of line).  src: PC_PDB_2019 (<lambda_1cc7119b1d08ea4692e995411f8301ce>)
struct lambda_1cc7119b1d08ea4692e995411f8301ce
{
    BSTSet<unsigned __int64>& loadedButNotBound;
    BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>& arCopyTo;

    BSContainer::ForEachResult operator()(LoadingIdleAnimData& arData, bool& abShouldDelete) const
    {
        return FUN_1416a7770(arData, abShouldDelete);
    }

    BSContainer::ForEachResult FUN_1416a7770(LoadingIdleAnimData& arData, bool& abShouldDelete) const;
};

namespace
{
// src: PC_PDB_2019 (`anonymous namespace'::LoadingHandleQueue)
class LoadingHandleQueue
{
public:
    void AddLoadedIdles(BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>& arCopyTo);

    BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator> kQueue;   // 0x00
};

// src: PC_PDB_2019 0x1416aa7c0
void LoadingHandleQueue::AddLoadedIdles(BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>& arCopyTo)
{
    BSTSet<unsigned __int64> loadedButNotBound;
    lambda_1cc7119b1d08ea4692e995411f8301ce kFunctor = { loadedButNotBound, arCopyTo };
    // Hand every queued idle to the functor, dropping the ones it marks, until it says stop.
    BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::iterator it = kQueue.begin();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    while (it != kQueue.end() && eResult == BSContainer::kContinue)
    {
        bool bshouldDelete = false;
        eResult = kFunctor(*it, bshouldDelete);
        if (bshouldDelete)
            it = kQueue.RemoveAt(it);
        else
            ++it;
    }
}
}
}   // namespace f4m_1416aa7c0
