// src/f4staging/f4blk_140010000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <float.h>
#include "Setting.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x14001a300
namespace f4m_14001a300 {
// addr: 0x14001a300
// src: public symbol PC_PDB_2019 0x14001a300
// BGSRangeFormationsSingleton::QFollowerInfo(ahFollower)

class Actor_14001a300;

template <int ID, int Version>
class BSUntypedPointerHandle_14001a300 {
public:
    uint32_t m_value;
};

class BSReadWriteLock_14001a300;

// BSReadWriteLock::LockForRead, UnlockRead, BSCRC32::GenerateCRC
extern void FUN_141b10930(BSReadWriteLock_14001a300* self);
extern void FUN_141b10bf0(BSReadWriteLock_14001a300* self);
extern void FUN_141b107a0(uint32_t& result, uint32_t value, uint32_t seed);

class BSReadWriteLock_14001a300 {
public:
    void LockForRead() { FUN_141b10930(this); }
    void UnlockRead() { FUN_141b10bf0(this); }

    uint32_t m_lock;
    uint32_t m_readerCount;
    uint32_t m_writerThreadId;
};

class RangeFollowerInfo_14001a300 {
public:
    uint32_t fExpiration;
    int iGroup;
    float fRelativeRowSpacing;
    float fAbsoluteRowSpacing;
    float fNormalizedSideOffset;
};

struct BSTScatterTableEntry_14001a300 {
    uint32_t key;
    uint32_t pad04;
    RangeFollowerInfo_14001a300* value;
    BSTScatterTableEntry_14001a300* next;
};

struct BSTHashMap_14001a300 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t unk10;
    uint32_t unk14;
    BSTScatterTableEntry_14001a300* sentinel;
    uint32_t unk20;
    uint32_t unk24;
    BSTScatterTableEntry_14001a300* entries;

    BSTScatterTableEntry_14001a300* Find(uint32_t hash, const uint32_t& key) const {
        BSTScatterTableEntry_14001a300* result = nullptr;
        if (entries) {
            BSTScatterTableEntry_14001a300* entry = &entries[hash & (capacity - 1)];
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

class BSAutoReadLock_14001a300 {
public:
    BSAutoReadLock_14001a300(BSReadWriteLock_14001a300* l) : lock(l) { lock->LockForRead(); }
    ~BSAutoReadLock_14001a300() { if (lock) lock->UnlockRead(); }
    BSReadWriteLock_14001a300* lock;
};

class BGSRangeFormationsSingleton_14001a300 {
public:
    RangeFollowerInfo_14001a300* FUN_14001a300(BSUntypedPointerHandle_14001a300<21, 5>& ahFollower);

private:
    uint32_t m_base;
    BSReadWriteLock_14001a300 MapsLock;
    BSTHashMap_14001a300 FollowerInfoMap;
    BSTHashMap_14001a300 LeaderInfoMap;
};

RangeFollowerInfo_14001a300* BGSRangeFormationsSingleton_14001a300::FUN_14001a300(BSUntypedPointerHandle_14001a300<21, 5>& ahFollower)
{
    BSAutoReadLock_14001a300 guard(&MapsLock);
    uint32_t crc;
    RangeFollowerInfo_14001a300* result = nullptr;
    FUN_141b107a0(crc, ahFollower.m_value, 0);
    BSTScatterTableEntry_14001a300* entry = FollowerInfoMap.Find(crc, ahFollower.m_value);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_14001a300

// @f4 0x14001a3b0
namespace f4m_14001a3b0 {
// src: PC_PDB_2019 0x14001a3b0 (Shared/AI/BGSProcedureRange.cpp)

void FUN_141b10fd0(BSTArrayHeapAllocator* apAllocator);
void FUN_141b10d00(BSTArrayBase* apBase);

class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

// The memory context of the calling thread: allocations are tagged with it.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for the lifetime of the scope.
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& arCRC, uint32_t auiData, uint32_t auiSeed);
}

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    uint32_t uiLockCount;
};

// Holds a write lock for its scope.
class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

class Actor;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
    bool operator==(const BSPointerHandle& aRhs) const { return this->uiHandle == aRhs.uiHandle; }
};

typedef BSPointerHandle<Actor> ActorHandle;

// The allocator part of a BSTArray, built by its out-of-line constructor.
struct BSTArrayHeapAllocatorPart : BSTArrayHeapAllocator {
    BSTArrayHeapAllocatorPart() { FUN_141b10fd0(this); }
};

// The count part of a BSTArray, built by its out-of-line constructor.
struct BSTArrayBasePart : BSTArrayBase {
    BSTArrayBasePart() { FUN_141b10d00(this); }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocatorPart, BSTArrayBasePart {
};

struct RangeFollowerInfo;

class RangeLeaderInfo {
public:
    RangeLeaderInfo() : fMaxDistance(-FLT_MAX) {}

    void AddFollower(ActorHandle ahFollower, ActorHandle ahLeader, int aiGroup, float afRowSpacing);

    float fMaxDistance;                       // 00
    BSTArray<RangeFollowerInfo*> Followers;   // 08
};

template <class Key, class Value>
struct BSTScatterTableEntry {
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* pNext;    // 10
};

struct NoOpPreviousValueFunctor {
};

template <class Key, class Value>
class BSTScatterTableKernel {
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, const Key& aKey) const
    {
        const Entry* result = 0;
        if (apTable) {
            const Entry* entry = &apTable[aHashValue & (uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->key == aKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }
    bool FUN_14001e4e0(Entry* apTable, unsigned int aHashValue, const Key& aKey, const Value& aValue, const NoOpPreviousValueFunctor& arFunctor);
    void FUN_140025300();

    uint32_t unk00;        // 00
    uint32_t uiSize;       // 04
    uint32_t uiFree;       // 08
    uint32_t uiLastFree;   // 0C
    Entry* pTerminator;    // 10
    uint64_t unk18;        // 18
    Entry* pTable;         // 20
};

// The value-level operations of a scatter table.
template <class Key, class Value>
class BSTScatterTable : public BSTScatterTableKernel<Key, Value> {
public:
    typedef BSTScatterTableKernel<Key, Value> Kernel;

    static unsigned int CalculateHash(const Key& aKey)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, aKey.uiHandle, 0);
        return hash;
    }
    bool GetAt(const Key& aKey, Value& arValue) const
    {
        unsigned int hash = CalculateHash(aKey);
        const typename Kernel::Entry* entry = Kernel::GetAt(this->pTable, hash, aKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    __forceinline void SetAt(const Key& aKey, Value aValue)
    {
        unsigned int hash = CalculateHash(aKey);
        NoOpPreviousValueFunctor functor;
        while (!this->FUN_14001e4e0(this->pTable, hash, aKey, aValue, functor))
            this->FUN_140025300();
    }
};

struct BSTHashMapHeader {
    uint64_t unk00;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapHeader, public BSTScatterTable<Key, Value> {
};

template <class T, class Buffer>
struct BSTSingletonSDM {
    uint32_t unk00;
};

struct BSTSingletonSDMOpStaticBuffer;

class BGSRangeFormationsSingleton : public BSTSingletonSDM<BGSRangeFormationsSingleton, BSTSingletonSDMOpStaticBuffer> {
public:
    void AddFollower(ActorHandle ahFollower, ActorHandle ahLeader, int aiGroup, float afRowSpacing);

    BSReadWriteLock MapsLock;                                      // 04
    uint32_t unk0c;
    BSTHashMap<ActorHandle, RangeFollowerInfo*> FollowerInfoMap;   // 10
    BSTHashMap<ActorHandle, RangeLeaderInfo*> LeaderInfoMap;       // 40
};

// src: PC_PDB_2019 0x14001a3b0
void BGSRangeFormationsSingleton::AddFollower(ActorHandle ahFollower, ActorHandle ahLeader, int aiGroup, float afRowSpacing)
{
    MemoryContextScope context(0x6d);
    BSAutoWriteLock lock(&MapsLock);
    RangeLeaderInfo* pinfo = 0;
    LeaderInfoMap.GetAt(ahLeader, pinfo);
    if (!pinfo) {
        void* memory = MemoryManager::GetSingleton().Allocate(sizeof(RangeLeaderInfo), 0, false);
        pinfo = memory ? new (memory) RangeLeaderInfo : 0;
        LeaderInfoMap.SetAt(ahLeader, pinfo);
    }
    pinfo->AddFollower(ahFollower, ahLeader, aiGroup, afRowSpacing);
}
}   // namespace f4m_14001a3b0

// @f4 0x14001a5d0
namespace f4m_14001a5d0 {
class Actor;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiSeed);
}

extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    bool operator==(const BSUntypedPointerHandle& arHandle) const { return uiHandle == arHandle.uiHandle; }

    unsigned int uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// src: PC_PDB_2019 (class AITimeStamp, 4 bytes)
class AITimeStamp
{
public:
    float fTimeStamp;
};

// src: PC_PDB_2019 (class RangeFollowerInfo, 20 bytes)
class RangeFollowerInfo
{
public:
    static void operator delete(void* pMemory) { MemoryManager::GetSingleton().Deallocate(pMemory, false); }

    AITimeStamp fExpiration;
    int iGroup;
    float fRelativeRowSpacing;
    float fAbsoluteRowSpacing;
    float fNormalizedSideOffset;
};

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K, V>
{
    BSTScatterTableEntry* pNext;
};
template <class K> struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const K& akKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, akKey.uiHandle, 0);
        return uiCRC;
    }
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;
    struct AlwaysMatchFunctor {};

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& akKey, F& afMatch);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type entry_type;

    // Name is a guess: the entry that holds akKey, or null.
    entry_type* Find(unsigned int auiHash, const typename Traits::key_type& akKey) const
    {
        entry_type* pFound = 0;
        if (pTable)
        {
            entry_type* pEntry = &pTable[auiHash & (this->uiSize - 1)];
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
                } while (pEntry && pEntry != this->pTerminator);
            }
        }
        return pFound;
    }

    // Name is a guess: removes the entry that holds akKey.
    bool RemoveAt(const typename Traits::key_type& akKey)
    {
        const unsigned int uiHash = this->hash_policy_type::operator()(akKey);
        typename BSTScatterTableKernel<Traits>::AlwaysMatchFunctor kMatch;
        return BSTScatterTableKernel<Traits>::ConditionalRemoveAt(pTable, uiHash, akKey, kMatch);
    }

    entry_type* pTable;
};

template <class K, class V>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> entry_type;
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<entry_type>, 8> > type;
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap
{
public:
    unsigned long long uiUnknown00;   // meaning unknown
    typename Table<K, V>::type kTable;   // name is a guess
};

class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;   // name is a guess
    volatile unsigned int uiLock;   // name is a guess
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

class RangeLeaderInfo;

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};

class BGSRangeFormationsSingleton : public BSTSingletonSDM<BGSRangeFormationsSingleton, BSTSingletonSDMOpStaticBuffer>
{
public:
    void RemoveFollower(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahFollower);

private:
    BSReadWriteLock MapsLock;   // +04
    BSTHashMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, RangeFollowerInfo*, BSTDefaultScatterTable> FollowerInfoMap;   // +10
    BSTHashMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, RangeLeaderInfo*, BSTDefaultScatterTable> LeaderInfoMap;   // +40
};

// src: PC_PDB_2019 0x14001a5d0
void BGSRangeFormationsSingleton::RemoveFollower(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahFollower)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x6d), false, 0, 0);
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLock(MapsLock);
    BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, RangeFollowerInfo*>::type& kMap = FollowerInfoMap.kTable;
    BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, RangeFollowerInfo*, BSTScatterTableDefaultKVStorage>* pEntry =
        kMap.Find(kMap(ahFollower), ahFollower);
    if (pEntry && pEntry->value)
        delete pEntry->value;
    kMap.RemoveAt(ahFollower);
}
}   // namespace f4m_14001a5d0

// @f4 0x14001af00
namespace f4m_14001af00 {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

class Actor;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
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
        BSCRC32::GenerateCRC(hash, key.handle, 0);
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
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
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

// @f4-second-body 0x14001e370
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

class AITimeStamp {
public:
    AITimeStamp() : fTime(-FLT_MAX) {}

    float fTime;
};

class RangeFollowerInfo {
public:
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    RangeFollowerInfo() : iGroup(0), fRelativeRowSpacing(0.0f), fAbsoluteRowSpacing(0.0f), fNormalizedSideOffset(1.0f) {}

    AITimeStamp fExpiration;
    int iGroup;
    float fRelativeRowSpacing;
    float fAbsoluteRowSpacing;
    float fNormalizedSideOffset;
};

class RangeLeaderInfo;

class BSReadWriteLock {
public:
    uint32_t writerThread;
    uint32_t lockCount;
};

class BGSRangeFormationsSingleton {
public:
    RangeFollowerInfo& GetOrCreateFollowerInfo(BSPointerHandle<Actor> ahFollower);

    char cSingleton;
    BSReadWriteLock MapsLock;
    BSTHashMap<BSPointerHandle<Actor>, RangeFollowerInfo*, BSTDefaultScatterTable> FollowerInfoMap;
    BSTHashMap<BSPointerHandle<Actor>, RangeLeaderInfo*, BSTDefaultScatterTable> LeaderInfoMap;
};

// src: PC_PDB_2019 0x14001af00
// Returns the formation data of a follower, creating it (with default spacing) the first time.
RangeFollowerInfo& BGSRangeFormationsSingleton::GetOrCreateFollowerInfo(BSPointerHandle<Actor> ahFollower)
{
    AutoMemContext kContext(0x6d);
    RangeFollowerInfo* pinfo = 0;
    FollowerInfoMap.GetAt(ahFollower, pinfo);
    if (!pinfo) {
        pinfo = new RangeFollowerInfo;
        FollowerInfoMap.SetAt(ahFollower, pinfo);
    }
    return *pinfo;
}
}   // namespace f4m_14001af00
