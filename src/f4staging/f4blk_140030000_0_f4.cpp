// src/f4staging/f4blk_140030000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <cstdint>
#include "BSSpinLock.h"
#include <type_traits>

// @f4 0x140030140
namespace f4m_140030140 {
class BGSAnimationSubGraphDataSingleton;
extern BGSAnimationSubGraphDataSingleton* DAT_1458ced70;

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Policy> struct BSTSDMTraits { typedef Policy Storage; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Storage {};
template <class T, template <class> class Storage>
class BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T>>>
{
protected:
    BSTSingletonSDM() { Instance() = static_cast<T*>(this); }

private:
    static T*& Instance();
};

template <>
inline BGSAnimationSubGraphDataSingleton*&
BSTSingletonSDM<BGSAnimationSubGraphDataSingleton, BSTSingletonSDMOpStaticBuffer>::Instance()
{
    return DAT_1458ced70;
}

struct BSTScatterTableDefaultKVStorage {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Key, class Value, class Storage, class Hash> struct BSTScatterTableTraits {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

typedef BSTScatterTableEntry<unsigned, unsigned, BSTScatterTableDefaultKVStorage> SubGraphIndexEntry;
extern const SubGraphIndexEntry DAT_1436cdad4;

class SubGraphIndexKernel
    : BSTScatterTableTraits<unsigned, unsigned, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned>>,
      BSTScatterTableDefaultHashPolicy<unsigned>
{
protected:
    explicit SubGraphIndexKernel(const SubGraphIndexEntry* sentinel)
        : capacity(0), freeCount(0), lastFree(0), endEntry(sentinel) {}

private:
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    const SubGraphIndexEntry* endEntry;
};

class SubGraphIndexTable : SubGraphIndexKernel
{
public:
    SubGraphIndexTable() : SubGraphIndexKernel(&DAT_1436cdad4), entries(nullptr) {}

private:
    BSTScatterTableHeapAllocator<SubGraphIndexEntry> allocator;
    SubGraphIndexEntry* entries;
};

struct SubGraphIndexMap : BSTScatterTableDefaultKVStorage, SubGraphIndexTable {};

extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern "C" void FUN_141b10d00(BSTArrayBase*);

class ListTable;
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray
{
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&elements);
    }
    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase elements;
};

class BSReadWriteLock
{
public:
    BSReadWriteLock();

private:
    unsigned writerThread;
    volatile unsigned lockState;
};

class BGSAnimationSubGraphDataSingleton
    : public BSTSingletonSDM<BGSAnimationSubGraphDataSingleton, BSTSingletonSDMOpStaticBuffer>
{
public:
    BGSAnimationSubGraphDataSingleton();

private:
    SubGraphIndexMap raceIndex;
    BSTArray<ListTable> raceSubGraphs;
    BSReadWriteLock lock;
};

// src: PDB 1.10.155
BGSAnimationSubGraphDataSingleton::BGSAnimationSubGraphDataSingleton()
    : raceIndex(), raceSubGraphs(), lock(BSReadWriteLock())
{}
}   // namespace f4m_140030140

// @f4 0x140030420
namespace f4m_140030420 {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

extern __declspec(thread) unsigned int DAT_146a8c9c0;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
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
        entry.first = key;
        entry.second = value;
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

// @f4-second-body 0x1400345a0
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

class RaceSubGraphData {
public:
    void RemoveDataForRace(unsigned int auiRaceFormID);
    void DecrementUseCount();
    void IncrementUseCount() { ++cUseCount; }

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint8_t cUseCount;
};

class BGSAnimationSubGraphDataSingleton {
public:
    bool AddMatchedRace(unsigned int auiRaceFormID, unsigned int auiRaceToMatch);

private:
    unsigned int GetOrCreateSubGraphIndex(unsigned int auiRaceFormID, bool abCreate);

    uint64_t unk00;
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> RaceToSubGraphDataIndexMap;
    RaceSubGraphData* pRaceSubGraphData;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t uiRaceSubGraphDataCount;
    uint32_t unk4C;
    BSReadWriteLock DataLock;
};

// src: PC_PDB_2019 0x140030420
bool BGSAnimationSubGraphDataSingleton::AddMatchedRace(unsigned int auiRaceFormID, unsigned int auiRaceToMatch)
{
    AutoMemContext context(0x73);
    BSAutoWriteLock lock(DataLock);

    unsigned int uiindexToWrite = GetOrCreateSubGraphIndex(auiRaceToMatch, false);
    unsigned int uiindex;
    if (RaceToSubGraphDataIndexMap.GetAt(auiRaceFormID, uiindex) && uiindex < uiRaceSubGraphDataCount) {
        pRaceSubGraphData[uiindex].RemoveDataForRace(auiRaceFormID);
        pRaceSubGraphData[uiindex].DecrementUseCount();
    }

    if (uiindexToWrite != 0xffffffff) {
        RaceToSubGraphDataIndexMap.SetAt(auiRaceFormID, uiindexToWrite);
        pRaceSubGraphData[uiindexToWrite].IncrementUseCount();
    }
    return uiindexToWrite != 0xffffffff;
}
}   // namespace f4m_140030420

// @f4 0x140030600
namespace f4m_140030600 {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

extern __declspec(thread) unsigned int DAT_146a8c9c0;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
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
        entry.first = key;
        entry.second = value;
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

    template <class T>
    bool GetAndRemoveAt(Entry* table, unsigned int hash, const Key& key, T& value)
    {
        bool removed = false;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (!entry->IsEmpty()) {
                Entry* previous = 0;
                do {
                    if (Traits::Hasher::Equal(entry->GetKey(), key)) {
                        Entry* next = entry->GetNext();
                        value = entry->GetValue();
                        if (next == sentinel) {
                            if (previous)
                                previous->SetNext(sentinel);
                            entry->SetNext(0);
                        } else {
                            entry->SetNext(0);
                            entry->Relocate(*next);
                            next->SetNext(0);
                        }
                        ++freeCount;
                        removed = true;
                        break;
                    }
                    previous = entry;
                    entry = entry->GetNext();
                } while (entry != sentinel);
            }
        }
        return removed;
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

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool RemoveAt(const typename Kernel::Key& key, typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAndRemoveAt(this->entries, hash, key, value);
    }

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
    bool RemoveAt(const K& key, V& value) { return table.RemoveAt(key, value); }
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class RaceSubGraphData {
public:
    void RemoveDataForRace(unsigned int auiRaceFormID);
    void DecrementUseCount();
    void IncrementUseCount() { ++cUseCount; }

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint8_t cUseCount;
};

class BGSAnimationSubGraphDataSingleton {
public:
    void ClearSubGraphData(unsigned int aRaceFormIDC);

private:
    unsigned int GetOrCreateSubGraphIndex(unsigned int auiRaceFormID, bool abCreate);

    uint64_t unk00;
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> RaceToSubGraphDataIndexMap;
    RaceSubGraphData* pRaceSubGraphData;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t uiRaceSubGraphDataCount;
    uint32_t unk4C;
    BSReadWriteLock DataLock;
};

// src: PC_PDB_2019 0x140030600
void BGSAnimationSubGraphDataSingleton::ClearSubGraphData(unsigned int aRaceFormIDC)
{
    AutoMemContext context(0x73);
    BSAutoWriteLock lock(DataLock);

    unsigned int uiindex;
    if (RaceToSubGraphDataIndexMap.RemoveAt(aRaceFormIDC, uiindex) && uiindex < uiRaceSubGraphDataCount) {
        pRaceSubGraphData[uiindex].RemoveDataForRace(aRaceFormIDC);
        pRaceSubGraphData[uiindex].DecrementUseCount();
    }
}
}   // namespace f4m_140030600

// @f4 0x1400307b0
namespace f4m_1400307b0 {
struct Slot_1400307b0 {
    uint32_t key;                
    uint32_t index;              
    Slot_1400307b0* next;        
};

struct Element_1400307b0 {
    uint8_t unk00[0x200];        
};

struct LockedTable_1400307b0 {
    uint8_t unk00[0x14];         
    uint32_t size;               
    uint64_t unk18;              
    Slot_1400307b0* end;         
    uint64_t unk28;              
    Slot_1400307b0* slots;       
    Element_1400307b0* elements; 
    uint64_t unk40;              
    uint32_t maxIndex;           
    uint32_t unk4c;              
    uint64_t lock;               
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);
bool FUN_140031f30(Element_1400307b0* element, void* arg1, void* arg2, void* arg3, uint8_t flag, uint64_t value1, uint64_t value2, uint64_t value3);

static inline bool Find_1400307b0(LockedTable_1400307b0* table, uint32_t key, uint32_t* index)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);

    Slot_1400307b0* found = 0;
    if (table->slots) {
        Slot_1400307b0* slot = &table->slots[hash & (table->size - 1)];
        if (slot && slot->next) {
            do {
                if (slot->key == key) {
                    found = slot;
                    break;
                }
                slot = slot->next;
                if (!slot)
                    break;
            } while (slot != table->end);
        }
    }
    bool any = found != 0;
    if (any)
        *index = found->index;
    return any;
}

struct ReadGuard_1400307b0 {
    void* lock;
    explicit ReadGuard_1400307b0(void* l) : lock(l) { FUN_141b10930(lock); }
    ~ReadGuard_1400307b0() { if (lock) FUN_141b10bf0(lock); }
};

bool FUN_1400307b0(LockedTable_1400307b0* table, uint32_t key, void* arg1, void* arg2, void* arg3, uint8_t flag, uint64_t value1, uint64_t value2, uint64_t value3)
{
    bool result = false;
    ReadGuard_1400307b0 guard(&table->lock);
    uint32_t index;
    if (Find_1400307b0(table, key, &index)) {
        if (index < table->maxIndex) {
            Element_1400307b0* element = &table->elements[index];
            result = FUN_140031f30(element, arg1, arg2, arg3, flag, value1, value2, value3);
        }
    }
    return result;
}
}   // namespace f4m_1400307b0

// @f4 0x1400309c0
namespace f4m_1400309c0 {
struct Object_1400309c0 {
    uint8_t unk00[0x10];              
    uint32_t count;                   
    uint8_t unk14[0x1c];              
};

struct Block_1400309c0 {
    Object_1400309c0 entries[10];      
    uint8_t unk1e0[0x20];             
};

struct Slot_1400309c0 {
    uint32_t key;                     
    uint32_t index;                   
    Slot_1400309c0* next;             
};

struct Table_1400309c0 {
    uint8_t unk00[0x14];              
    uint32_t size;                    
    uint8_t unk18[8];                 
    Slot_1400309c0* end;              
    uint8_t unk28[8];                 
    Slot_1400309c0* slots;            
    Block_1400309c0* dataBase;        
    uint8_t unk40[8];                 
    uint32_t limit;                   
    uint8_t unk4c[4];                 
    uint64_t lock;                    
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);

struct ReadGuard_1400309c0 {
    void* lock;
    explicit ReadGuard_1400309c0(void* l) : lock(l) { FUN_141b10930(lock); }
    ~ReadGuard_1400309c0() { if (lock) FUN_141b10bf0(lock); }
};

static inline bool Find_1400309c0(Table_1400309c0* table, uint32_t key, uint32_t* indexOut)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);

    Slot_1400309c0* found = 0;
    if (table->slots) {
        Slot_1400309c0* slot = &table->slots[hash & (table->size - 1)];
        if (slot && slot->next) {
            do {
                if (slot->key == key) {
                    found = slot;
                    break;
                }
                slot = slot->next;
                if (!slot)
                    break;
            } while (slot != table->end);
        }
    }

    bool any = found != 0;
    if (any)
        *indexOut = found->index;
    return any;
}

bool FUN_1400309c0(Table_1400309c0* table, uint32_t key, uint32_t* valuePtr, bool flag)
{
    bool result = false;
    ReadGuard_1400309c0 guard(&table->lock);
    uint32_t index;
    if (Find_1400309c0(table, key, &index)) {
        if (index < table->limit) {
            uint32_t value = *valuePtr;
            uint64_t combined = (uint64_t)(value * 2) | (uint64_t)flag;
            result = table->dataBase[index].entries[combined].count > 0;
        }
    }
    return result;
}
}   // namespace f4m_1400309c0

// @f4 0x140030b50
namespace f4m_140030b50 {
// Looks up the animation subgraph data of a race and identifier under the singleton's read lock; when found, copies
// its graph name out and appends its animation paths to the caller's array, and answers whether it was found.
// Class, function and member names from the PDB (src: PDB 1.10.155); the lock scope after CommonLibF4 BSLock.h
// (BSAutoReadLock); the types are private stand-ins with offset names for the ranges this function does not touch.

struct BSReadWriteLock
{
    uint8_t unknown000[8];
};

void FUN_141b10930(BSReadWriteLock* lock);  // BSReadWriteLock::LockForRead (src: F4SE 0.6.23 GameTypes.h)
void FUN_141b10bf0(BSReadWriteLock* lock);  // BSReadWriteLock::UnlockRead (src: F4SE 0.6.23 GameTypes.h)

// src: CommonLibF4 BSLock.h (BSAutoReadLock: takes the read lock, releases it when the scope ends)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock)
    {
        FUN_141b10930(lock);
    }

    ~BSAutoReadLock()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }

private:
    BSReadWriteLock* lock;
};

class BSFixedString
{
public:
    BSFixedString& FUN_141b41ed0(const BSFixedString& other);   // BSFixedString::operator= (src: PDB 1.10.155)

    uint8_t unknown000[8];
};

template <class T> class BSScrapArray;

// The subgraph's array of animation paths.
class AnimationPathArray
{
public:
    bool FUN_1400332a0(BSScrapArray<BSFixedString>& destination) const;   // AppendTo (src: PDB 1.10.155)

    uint8_t unknown000[0x18];
};

struct SubgraphIdentifier;   // src: PDB 1.10.155

// src: PDB 1.10.155 (type and member names)
struct SubGraphData
{
    uint8_t            unknown000[0x38];
    AnimationPathArray AnimationPathA;   // 38
    uint8_t            unknown050[0x8];
    BSFixedString      GraphName;        // 58
};

// src: PDB 1.10.155 (class, function and member names)
class BGSAnimationSubGraphDataSingleton
{
public:
    bool RetrieveSubGraphData(uint32_t raceFormID, const SubgraphIdentifier& identifier, BSFixedString& graphName,
                              BSScrapArray<BSFixedString>& animationPaths) const;

    // RetrieveSubGraphDataHelper (src: PDB 1.10.155)
    const SubGraphData* FUN_140031240(uint32_t raceFormID, const SubgraphIdentifier& identifier) const;

    uint8_t                 unknown000[0x50];
    mutable BSReadWriteLock DataLock;   // 50
};

bool BGSAnimationSubGraphDataSingleton::RetrieveSubGraphData(uint32_t raceFormID, const SubgraphIdentifier& identifier,
                                                             BSFixedString& graphName,
                                                             BSScrapArray<BSFixedString>& animationPaths) const
{
    bool found = false;
    BSAutoReadLock lock(&DataLock);
    const SubGraphData* data = FUN_140031240(raceFormID, identifier);
    if (data)
    {
        found = true;
        graphName.FUN_141b41ed0(data->GraphName);
        data->AnimationPathA.FUN_1400332a0(animationPaths);
    }
    return found;
}
}   // namespace f4m_140030b50

// @f4 0x140030bf0
namespace f4m_140030bf0 {
struct BSReadWriteLock {
    uint32_t data[2];
};

extern void FUN_141b10930(BSReadWriteLock* lock);
extern void FUN_141b10bf0(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    explicit ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        FUN_141b10930(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            FUN_141b10bf0(m_lock);
        }
    }
};

struct Obj0030bf0 {
    uint8_t unk00[0x50];
    BSReadWriteLock lock50;
};

extern void* FUN_140031240(Obj0030bf0* self, uint32_t a2, void* a3);
extern void FUN_1400314b0(void* a4, void* p);

// src: PC_PDB_2019 0x140030bf0
bool fn_140030bf0(Obj0030bf0* self, uint32_t a2, void* a3, void* a4) {
    bool ok = false;
    ScopedReadLock guard(&self->lock50);
    void* p = FUN_140031240(self, a2, a3);
    if (p) {
        FUN_1400314b0(a4, p);
        ok = true;
    }
    return ok;
}
}   // namespace f4m_140030bf0

// @f4 0x140030c80
namespace f4m_140030c80 {
namespace BSCRC32 {
void GenerateCRC(uint32_t& arCRC, uint32_t auiData, uint32_t auiSeed);
}

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};

template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;          // 00
        V value;        // 04
        Entry* pNext;   // 08
    };
    bool GetAt(const K& arKey, V& arValue) const {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        Entry* pFound = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == arKey) {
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

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiCapacity;    // 0c
    uint32_t uiFree;        // 10
    uint32_t uiGood;        // 14
    Entry* pSentinel;       // 18
    uint64_t unk20;
    Entry* pEntries;        // 28
};

class IRaceSubGraphDataFunctor {
public:
    virtual ~IRaceSubGraphDataFunctor();
};

class RaceSubGraphData {
public:
    void FUN_140035e80(IRaceSubGraphDataFunctor& arFunctor) const;   // RaceSubGraphData::ForEachData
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
};

class BGSAnimationSubGraphDataSingleton {
public:
    void ForEachDataOfRace(uint32_t auiRaceFormID, IRaceSubGraphDataFunctor& arFunctor) const;

    uint64_t unk00;
    BSTHashMap<uint32_t, uint32_t> RaceToSubGraphDataIndexMap;   // 08
    BSTArray<RaceSubGraphData> RaceSubGraphDataA;                // 38
    mutable BSReadWriteLock DataLock;                            // 50
};

// src: PC_PDB_2019 0x140030c80
void BGSAnimationSubGraphDataSingleton::ForEachDataOfRace(uint32_t auiRaceFormID, IRaceSubGraphDataFunctor& arFunctor) const {
    BSAutoReadLock lock(&DataLock);
    uint32_t uiIndex;
    if (RaceToSubGraphDataIndexMap.GetAt(auiRaceFormID, uiIndex) && uiIndex < RaceSubGraphDataA.size)
        RaceSubGraphDataA[uiIndex].FUN_140035e80(arFunctor);
}
}   // namespace f4m_140030c80

// @f4 0x140030d50
namespace f4m_140030d50 {
class BSReadWriteLock {
public:
    unsigned __int64 state;
    void LockForRead();
    void UnlockRead();
};
template<class T> struct BSAutoReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};
namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned int, unsigned int); }
template<class T, class A = BSTArrayHeapAllocator> class BSTArray : public A, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};
class SubGraphData;
class SubGraphDataArray : public BSTArray<SubGraphData> {
    BSTArray<unsigned int> ActorKeywordCountStartIndexA;
};
class SmallRaceArrayAllocator {
    std::aligned_storage<16,8>::type ExtendedBuffer;
};
class RaceSubGraphData {
public:
    SubGraphDataArray SubGraphDataArrayA[10];
    BSTArray<unsigned int,SmallRaceArrayAllocator> OwnedRaceA;
    unsigned char ucUseCount;
};
class IRaceSubGraphDataFunctor;
struct RaceFunctorClosure { IRaceSubGraphDataFunctor* functor; };
// src: PC_PDB_2019 RaceSubGraphData::ForEachSubGraphData, specialized for this callback.
extern "C" void FUN_1400342a0(const RaceSubGraphData*, unsigned int, const RaceFunctorClosure*);
struct RaceIndexEntry {
    unsigned int key, value;
    RaceIndexEntry* pNext;
};
class RaceMapTraits {};
class RaceScatterTraits {};
class RaceHashPolicy {};
class RaceScatterAllocator {};
class RaceScatterKernel : public RaceScatterTraits, public RaceHashPolicy {
public:
    unsigned int uiSize, uiFree, uiLastFree;
    RaceIndexEntry* pTerminator;
};
class RaceScatterTable : public RaceScatterKernel, public RaceScatterAllocator {
public:
    RaceIndexEntry* pTable;
};
class RaceIndexMap : public RaceMapTraits, public RaceScatterTable {
    const RaceIndexEntry* GetEntry(const unsigned int& key) const {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        RaceIndexEntry* result = 0;
        if (pTable) {
            RaceIndexEntry* entry = pTable + (hash & (uiSize - 1));
            if (entry && entry->pNext) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }

public:
    bool GetAt(const unsigned int& key, unsigned int& index) const {
        const RaceIndexEntry* entry = GetEntry(key);
        const bool found = entry != 0;
        if (found) index = entry->value;
        return found;
    }
};
class SingletonStorage { unsigned __int64 singletonState; };
class BGSAnimationSubGraphDataSingleton : public SingletonStorage {
public:
    RaceIndexMap RaceToSubGraphDataIndexMap;
    BSTArray<RaceSubGraphData> RaceSubGraphDataA;
    mutable BSReadWriteLock DataLock;
    void ForEachDataOfRace(unsigned int aRaceFormID, unsigned int aAddedRaceFilterID,
        IRaceSubGraphDataFunctor& arFunctor) const;
};

// src: PC_PDB_2019 0x140030d50
void BGSAnimationSubGraphDataSingleton::ForEachDataOfRace(unsigned int aRaceFormID,
    unsigned int aAddedRaceFilterID, IRaceSubGraphDataFunctor& arFunctor) const {
    BSAutoLock<BSReadWriteLock,BSAutoReadLockPolicy> guard(DataLock);
    unsigned int index;
    if (RaceToSubGraphDataIndexMap.GetAt(aRaceFormID, index) && index < RaceSubGraphDataA.size) {
        RaceFunctorClosure callback = { &arFunctor };
        FUN_1400342a0(&RaceSubGraphDataA[index], aAddedRaceFilterID, &callback);
    }
}
}   // namespace f4m_140030d50

// @f4 0x140030e20
namespace f4m_140030e20 {
struct Slot_140030e20 {
    uint32_t key;                
    uint32_t index;              
    Slot_140030e20* next;        
};

struct Table_140030e20 {
    uint8_t unk00[0x14];         
    uint32_t size;               
    uint8_t unk18[8];            
    Slot_140030e20* end;         
    uint8_t unk28[8];            
    Slot_140030e20* slots;       
    uint8_t* base;               
    uint8_t unk40[8];            
    uint32_t count;              
    uint8_t unk4c[4];            
    uint8_t lock[8];             
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);
void FUN_1400341c0(void* ptr, void* extra);

static inline bool Find_140030e20(Table_140030e20* table, uint32_t key, uint32_t* index)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);

    Slot_140030e20* found = 0;
    if (table->slots) {
        Slot_140030e20* slot = &table->slots[hash & (table->size - 1)];
        if (slot && slot->next) {
            do {
                if (slot->key == key) {
                    found = slot;
                    break;
                }
                slot = slot->next;
                if (!slot)
                    break;
            } while (slot != table->end);
        }
    }

    bool any = found != 0;
    if (any)
        *index = found->index;
    return any;
}

struct ReadGuard_140030e20 {
    void* lock;
    explicit ReadGuard_140030e20(void* l) : lock(l) { FUN_141b10930(lock); }
    ~ReadGuard_140030e20() { if (lock) FUN_141b10bf0(lock); }
};

void FUN_140030e20(Table_140030e20* table, uint32_t key, uint32_t* values, bool flag, void* extra)
{
    ReadGuard_140030e20 guard(table->lock);
    uint32_t index;
    if (Find_140030e20(table, key, &index)) {
        if (index < table->count) {
            uint32_t v = *values;
            uint64_t selector = (uint64_t)(v + v) | (uint64_t)flag;
            uint8_t* ptr = table->base + (selector * 48 + (uint64_t)index * 512);
            FUN_1400341c0(ptr, extra);
        }
    }
}
}   // namespace f4m_140030e20
