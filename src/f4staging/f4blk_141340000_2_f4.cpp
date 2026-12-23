// src/f4staging/f4blk_141340000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <ctype.h>
#include <new>
#include <BSSpinLock.h>
#include <string.h>

// @f4 0x1413423b0
namespace f4m_1413423b0 {
// src: PC_PDB_2019 (class BSFixedString, 8 bytes); the destructor is bound in the shared symbol map
class BSFixedString
{
public:
    ~BSFixedString();

    void* pData;
};

// src: PC_PDB_2019 (class name); only the destructor is called here
class BSLog
{
public:
    ~BSLog();

    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

// src: PC_PDB_2019 (struct BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear()
    {
        if (this->data)
        {
            DestructItems(0, size);
            Allocator::Deallocate();
            size = 0;
        }
    }

private:
    // src: PC_PDB_2019 private BSTArray<T>::DestructItems(unsigned int, unsigned int) (kept copies e.g. 0x140035cb0)
    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pItems = static_cast<T*>(this->data) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i)
            pItems[i].~T();
    }
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::entry_type entry_type;

    // Empties the table, handing every entry to the functor first.
    template <class F>
    void Clear(F& arFunctor, bool abFreeMemory)
    {
        KillTable(arFunctor, abFreeMemory);
    }

private:
    void Deallocate(entry_type* apEntries);

    // src: PC_PDB_2019 private template KillTable<F>(F&, bool) (kept copies e.g. 0x14016e430)
    template <class F>
    void KillTable(F& aFunctor, bool abFreeMemory)
    {
        entry_type* pEntry = pTable;
        if (pEntry)
        {
            unsigned int uiCount = uiSize;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    aFunctor(pEntry->key, pEntry->value);
                    pEntry->pNext = 0;
                    pEntry->~entry_type();
                }
                ++pEntry;
            }
            if (abFreeMemory)
            {
                Deallocate(pTable);
                uiSize = 0;
                pTable = 0;
            }
        }
        else
        {
            uiSize = 0;
        }
        uiFree = uiSize;
        uiLastFree = uiSize;
    }

    unsigned int uiUnk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
    uint64_t uiUnk18;
    entry_type* pTable;
};

template <class Key, class Value>
struct BSTHashMapTraits
{
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> entry_type;
};

// The word in front of a hash map's scatter table.  src: reasoned (8 bytes)
struct BSTHashMapHead
{
    uint64_t uiUnk00;
};

// src: PC_PDB_2019 (BSTHashMap, 48 bytes: an 8-byte head, then the scatter table)
template <class Key, class Value>
class BSTHashMap : public BSTHashMapHead, public BSTScatterTableBase<BSTHashMapTraits<Key, Value> >
{
};

namespace GameScript
{
class Profiler
{
public:
    void DropAllRunningData();

private:
    // Deletes the log a watch entry owns.
    struct DeleteLogFunctor
    {
        template <class Key>
        void operator()(const Key& akKey, BSLog* const& apLog) const
        {
            delete apLog;
        }
    };

    void* pVtable;                                                                     // 0x00 (BSScript::IProfilePolicy)
    BSSpinLock kDataLock;                                                              // 0x08
    BSLog* pGlobalProfilingLog;                                                        // 0x10
    BSTHashMap<unsigned int, BSLog*> kWatchedStacks;                                   // 0x18
    BSTHashMap<BSFixedString, BSLog*> kWatchedScripts;                                 // 0x48
    BSTHashMap<unsigned __int64, BSLog*> kWatchedObjects;                              // 0x78
    BSTArray<BSTTuple<BSFixedString, unsigned __int64>, BSTArrayHeapAllocator> WatchedStackRoots;  // 0xA8
};

// src: PC_PDB_2019 0x1413423b0
void Profiler::DropAllRunningData()
{
    BSAutoLock<BSSpinLock> kLocker(kDataLock);
    delete pGlobalProfilingLog;
    pGlobalProfilingLog = 0;
    DeleteLogFunctor kDeleteLog;
    kWatchedStacks.Clear(kDeleteLog, false);
    kWatchedScripts.Clear(kDeleteLog, false);
    kWatchedObjects.Clear(kDeleteLog, false);
    WatchedStackRoots.Clear();
}
}
}   // namespace f4m_1413423b0

// @f4 0x1413427d0
namespace f4m_1413427d0 {
// src: PC_PDB_2019 0x1400431d0
int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);

namespace BSCRC32 {
// src: PC_PDB_2019 0x141b107a0
void GenerateCRC(unsigned int& crc, unsigned int key, unsigned int seed);
}

// src: PC_PDB_2019 0x141cf37f0, 0x141cf3d20
class BSLog {
public:
    BSLog(const char* name, const char* directory, bool append, unsigned int count, unsigned int bufferSize);
    bool WriteEntry(const char* entry, bool flush);
};

// src: PC_PDB_2019 0x141345e60, 0x141348280
struct BSTScatterTableDefaultKVStorage {};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    void* heap;
    Entry* entries;
};

template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int MinimumSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
    typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel {
protected:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::Entry Entry;

public:
    struct NoOpPreviousValueFunctor {};

    template <class PreviousValueFunctor>
    bool SetAt(Entry* entries, unsigned int hash, const Key& key, const Value& value,
        PreviousValueFunctor& previousValue);

protected:
    unsigned int allocatorState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    Entry* sentinel;
    typename Traits::AllocatorType allocator;

    const Entry* GetAt(const Entry* entries, unsigned int hash, const Key& key) const
    {
        const Entry* result = nullptr;
        if (entries) {
            const size_t bucketIndex = hash & (capacity - 1);
            const Entry* entry = entries + bucketIndex;
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    void Rehash();

    static unsigned int HashKey(unsigned int key)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        return crc;
    }

public:
    bool Find(typename Traits::KeyType key, typename Traits::ValueType& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        const typename Traits::Entry* entry = this->GetAt(this->allocator.entries, hash, key);
        bool found = entry != nullptr;
        if (found)
            value = entry->value;
        return found;
    }

    void SetAt(const typename Traits::KeyType& key, const typename Traits::ValueType& value, unsigned int keyValue)
    {
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previousValue;
        const unsigned int hash = HashKey(keyValue);
        while (!BSTScatterTableKernel<Traits>::SetAt(this->allocator.entries, hash, key, value, previousValue))
            Rehash();
    }
};

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage>>, 8>> {
public:
    virtual ~BSTHashMap();
};

// src: PC_PDB_2019 profiler layout
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

template <class Element, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

namespace BSScript {
class IProfilePolicy {
public:
    virtual ~IProfilePolicy();
};
}

// src: PC_PDB_2019 0x141b1a1a0
extern const unsigned __int64 DAT_145b5b6b0;

class BSTimer {
protected:
    __int64 GetHighPrecisionTime() const;

public:
    unsigned __int64 ElapsedMicroseconds() const
    {
        return (static_cast<unsigned __int64>(GetHighPrecisionTime()) - startTime) * 1000000 / DAT_145b5b6b0;
    }

private:
    unsigned __int64 startTime;
};

// src: PC_PDB_2019 callee specialization
struct FixedLengthString {
    char buffer[37];
    char* text;
    unsigned short length;
    unsigned short capacity;

    FixedLengthString() : text(nullptr), length(0), capacity(0) {}
    ~FixedLengthString() {}
    const char* c_str() const { return text ? text : ""; }
};

void FUN_141348a90(FixedLengthString* buffer, const char* format, ...);

namespace GameScript {
class Profiler : public BSScript::IProfilePolicy {
public:
    void RegisterStackForProfile(unsigned int auiStackID);

private:
    BSSpinLock kDataLock;
    BSLog* pGlobalProfilingLog;
    BSTHashMap<unsigned int, BSLog*> kWatchedStacks;
    BSTHashMap<BSFixedString, BSLog*> kWatchedScripts;
    BSTHashMap<unsigned __int64, BSLog*> kWatchedObjects;
    BSTArray<BSTTuple<BSFixedString, unsigned __int64>, BSTArrayHeapAllocator> WatchedStackRoots;
    BSTimer ktimer;
};
}

// src: reasoned name for the filename character filtering.
static inline void SanitizeLogName(char* name, unsigned int maximumLength)
{
    unsigned int length = static_cast<unsigned int>(strlen(name));
    if (length >= maximumLength) {
        name[maximumLength] = '\0';
        length = maximumLength;
    }
    for (unsigned int i = 0; i < length; ++i) {
        if (name[i] != '_' && !isalnum(name[i]))
            name[i] = '_';
    }
}

// src: PC_PDB_2019 0x1413427d0
void GameScript::Profiler::RegisterStackForProfile(unsigned int auiStackID)
{
    const unsigned int stackID = auiStackID;
    BSAutoLock<BSSpinLock> lock(kDataLock);
    BSLog* plog;
    if (!kWatchedStacks.Find(stackID, plog) || !plog) {
        char slogNameBuffer[260];
        FormatTextBuffer(slogNameBuffer, sizeof(slogNameBuffer), "Stack_%u", stackID);

        SanitizeLogName(slogNameBuffer, 36);

        const size_t logSize = 88;
        void* storage = MemoryManager::Instance().Allocate(logSize, 0, false);
        plog = storage ? new (storage) BSLog(slogNameBuffer, "Logs/Script/Profiling", false, 4, 2048) : nullptr;
        BSLog* const newLog = plog;
        kWatchedStacks.SetAt(auiStackID, plog, stackID);

        FixedLengthString sbuffer;
        FUN_141348a90(&sbuffer, "%I64u^START^%u", ktimer.ElapsedMicroseconds(), stackID);
        newLog->WriteEntry(sbuffer.c_str(), false);
    }
}
}   // namespace f4m_1413427d0

// @f4 0x141342cf0
namespace f4m_141342cf0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141342cf0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const char* data;
};

// A pair of values.  src: PC_PDB_2019 BSTTuple<BSFixedString,unsigned __int64>
template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const T1& aFirst, const T2& aSecond) : first(aFirst), second(aSecond) {}

    bool operator==(const BSTTuple& other) const { return first == other.first && second == other.second; }

    T1 first;
    T2 second;
};

typedef BSTTuple<BSFixedString, uint64_t> Unknown141342cf0Root;

// A BSTArray<BSTTuple<BSFixedString, unsigned __int64> >.
class Unknown141342cf0RootArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t GetItemIndex(const Unknown141342cf0Root& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<Unknown141342cf0Root*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const Unknown141342cf0Root& item)
    {
        Unknown141342cf0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown141342cf0Root));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown141342cf0Root*>(data) + index) Unknown141342cf0Root(item);
        }
    }
};

class BSLog;

// A hash map, not used here.
struct Unknown141342cf0HashMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

namespace GameScript {

// src: PC_PDB_2019 GameScript::Profiler
class Profiler {
public:
    virtual ~Profiler();

    void RegisterStackRootForProfile(const BSFixedString& aScriptName, uint64_t aObject);

    BSSpinLock kDataLock;
    BSLog* pGlobalProfilingLog;
    Unknown141342cf0HashMap kWatchedStacks;
    Unknown141342cf0HashMap kWatchedScripts;
    Unknown141342cf0HashMap kWatchedObjects;
    Unknown141342cf0RootArray WatchedStackRoots;
};

// src: PC_PDB_2019 0x141342cf0
void Profiler::RegisterStackRootForProfile(const BSFixedString& aScriptName, uint64_t aObject)
{
    BSAutoLock<BSSpinLock> guard(kDataLock);
    Unknown141342cf0Root root(aScriptName, aObject);
    if (WatchedStackRoots.GetItemIndex(root) == (uint32_t)-1) {
        WatchedStackRoots.Add(root);
    }
}

}
}   // namespace f4m_141342cf0

// @f4 0x141342f60
namespace f4m_141342f60 {
extern int FormatTextBuffer(char* apBuffer, size_t aBufferSize, const char* apFormat, ...);

extern "C" {
    extern char DAT_1438cc980;
    extern unsigned int DAT_1438cce00;
}

class MemoryManager {
protected:
    static void UpdateInitState(char* apInstance, unsigned int* apState);
public:
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
    }
    void* Allocate(size_t aSize, unsigned int aAlign, bool abAligned);
};

class BSFixedString {
public:
    const char* data;
    const char* QString() const;
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, uint64_t aData, unsigned int aInitial);
}

class BSLog {
public:
    uint64_t m_fields[11];

    static void* operator new(size_t aSize) {
        return MemoryManager::GetSingleton()->Allocate(aSize, 0, false);
    }

    BSLog(const char* apName, const char* apDir, bool abAppend, unsigned int auiFlags, unsigned int auiBufferSize);
};

struct BSTScatterTableDefaultKVStorage {};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const K& arKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const uint64_t*>(&arKey), 0);
        return uiHash;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    uint64_t m_allocState;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    struct NoOpPreviousValueFunctor {
        uint8_t dummy;
    };

    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    uint32_t m_size;
    uint32_t m_capacity;
    uint32_t m_freeCount;
    uint32_t m_freeIdx;
    entry_type* m_sentinel;
    uint64_t m_allocator;
    entry_type* m_entries;

    template <class PrevFunctor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const mapped_type& arVal, PrevFunctor& arPrev);
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    void Rehash();
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    bool GetAt(const key_type& arKey, mapped_type& arOut) const {
        unsigned int uiHash = BSTScatterTableDefaultHashPolicy<key_type>::Hash(arKey);
        entry_type* pEntries = this->m_entries;
        entry_type* pFound = nullptr;
        if (pEntries) {
            unsigned int uiIdx = uiHash & (this->m_capacity - 1);
            entry_type* pCur = &pEntries[uiIdx];
            if (pCur && pCur->next != pFound) {
                do {
                    if (pCur->key.data == arKey.data) {
                        pFound = pCur;
                        break;
                    }
                    pCur = pCur->next;
                } while (pCur && pCur != this->m_sentinel);
            }
        }
        bool bFound = (pFound != nullptr);
        if (bFound) {
            arOut = pFound->value;
        }
        return bFound;
    }

    void SetAt(const key_type& arKey, const mapped_type& arVal) {
        unsigned int uiHash = BSTScatterTableDefaultHashPolicy<key_type>::Hash(arKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor noop;
        while (!BSTScatterTableKernel<Traits>::SetAt(this->m_entries, uiHash, arKey, arVal, noop)) {
            Rehash();
        }
    }
};

typedef BSTScatterTableBase<
    BSTScatterTableTraits<
        BSFixedString,
        BSLog*,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<BSFixedString>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSLog*, BSTScatterTableDefaultKVStorage>>,
        8>> WatchedScriptsTable;

namespace GameScript {

// src: PC_PDB_2019 0x141342f60
class Profiler {
public:
    void* vftable;
    BSSpinLock kDataLock;
    BSLog* pGlobalProfilingLog;
    uint64_t kWatchedStacks[6];
    uint64_t kWatchedScriptsHeader;
    WatchedScriptsTable kWatchedScripts;

    void RegisterScriptForProfile(const BSFixedString& asScriptName);
};

// src: PC_PDB_2019 0x141342f60
void Profiler::RegisterScriptForProfile(const BSFixedString& asScriptName) {
    BSAutoLock<BSSpinLock> lock(kDataLock);

    BSLog* plog;
    if (kWatchedScripts.GetAt(asScriptName, plog) && plog != nullptr) {
        return;
    }

    char slogNameBuffer[260];
    FormatTextBuffer(slogNameBuffer, sizeof(slogNameBuffer), "Script_%s", asScriptName.QString());

    unsigned int uiLen = static_cast<unsigned int>(strlen(slogNameBuffer));
    if (uiLen >= 36) {
        slogNameBuffer[36] = '\0';
        uiLen = 36;
    }

    for (unsigned int i = 0; i < uiLen; ++i) {
        if (slogNameBuffer[i] != '_' && !isalnum(slogNameBuffer[i])) {
            slogNameBuffer[i] = '_';
        }
    }

    plog = new BSLog(slogNameBuffer, "Logs/Script/Profiling", false, 4, 0x800);
    kWatchedScripts.SetAt(asScriptName, plog);
}

} // namespace GameScript
}   // namespace f4m_141342f60
