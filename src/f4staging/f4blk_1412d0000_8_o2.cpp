// src/f4staging/f4blk_1412d0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x1412d8120
namespace f4m_1412d8120 {
struct BSFixedString_1412d8120 {
    const char* pData;
};

extern "C" {
    extern uint8_t DAT_1438cc980;
    extern uint32_t DAT_1438cce00;
    extern BSFixedString_1412d8120 DAT_1458d4170;
    extern uint32_t DAT_1458d4178;
    void FUN_141b0f450(void* mgr, uint32_t* state);
    void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
    void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
    void FUN_141b41d40(BSFixedString_1412d8120* dst, const char* str);
    BSFixedString_1412d8120& FUN_141b41ed0(BSFixedString_1412d8120* dst, const BSFixedString_1412d8120* src);
    void FUN_142b57d10();
    int atexit(void (*func)(void));
    void FUN_1412df4e0(const uint32_t& k, const void* v);
    void FUN_1412d9dc0(void* tbl, void (*fn)(const uint32_t&, const void*), bool freeBuf);
    void FUN_141b41e60(void* str);
}

struct InnerObj_1412d8120 {
    volatile long refCount;
    uint32_t pad04;
    BSFixedString_1412d8120 scriptName;
    BSFixedString_1412d8120 funcName;

    __forceinline void Destroy() {
        FUN_141b41e60(&funcName);
        FUN_141b41e60(&scriptName);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
};

template <class T>
struct SmartPtrXAdd_1412d8120 {
    T* ptr;
    __forceinline SmartPtrXAdd_1412d8120() : ptr(0) {}
    __forceinline ~SmartPtrXAdd_1412d8120() {
        if (ptr && (_InterlockedExchangeAdd(&ptr->refCount, -1) - 1) == 0) {
            ptr->Destroy();
        }
    }
};

template <class T>
struct SmartPtrDec_1412d8120 {
    T* ptr;
    __forceinline SmartPtrDec_1412d8120() : ptr(0) {}
    __forceinline ~SmartPtrDec_1412d8120() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Destroy();
        }
    }
};

template <class V>
struct MapEntry_1412d8120 {
    uint32_t key;
    uint32_t pad04;
    V* val;
    MapEntry_1412d8120* next;
};

template <class V, class SP>
struct FragMap_1412d8120 {
    uint8_t pad00[0x0c];
    uint32_t size;
    uint32_t freeCount;
    uint32_t freeOffset;
    MapEntry_1412d8120<V>* sentinel;
    uint64_t pad20;
    MapEntry_1412d8120<V>* entries;

    __forceinline bool Find(uint32_t key, SP& out) const {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        const MapEntry_1412d8120<V>* buckets = entries;
        const MapEntry_1412d8120<V>* found = 0;
        if (buckets) {
            const MapEntry_1412d8120<V>* cur = buckets + static_cast<size_t>(hash & (size - 1));
            if (cur && cur->next) {
                do {
                    if (cur->key == key) {
                        found = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        bool ok = (found != 0);
        if (ok) {
            V* p = found->val;
            if (p) {
                out.ptr = p;
                _InterlockedIncrement(&p->refCount);
            }
        }
        return ok;
    }
};

struct OuterObj_1412d8120 {
    volatile long refCount;
    uint32_t pad04;
    FragMap_1412d8120<InnerObj_1412d8120, SmartPtrXAdd_1412d8120<InnerObj_1412d8120> > subMap;

    __forceinline void Destroy() {
        FUN_1412d9dc0(reinterpret_cast<uint8_t*>(this) + 0x10, FUN_1412df4e0, true);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
};

static __forceinline const BSFixedString_1412d8120& GetEmptyString_1412d8120() {
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, "");
        atexit(FUN_142b57d10);
    }
    return DAT_1458d4170;
}

struct FragmentSystem_1412d8120 {
    uint8_t pad00[0x118];
    FragMap_1412d8120<OuterObj_1412d8120, SmartPtrDec_1412d8120<OuterObj_1412d8120> > fragMap;
    mutable BSSpinLock lock;

    // Looks up a nested script fragment entry under the fragment system spinlock.
    // src: PC_PDB_2019 0x1412d8120
    bool GetTerminalMenuItemFragment(uint32_t formId, uint32_t subId, BSFixedString_1412d8120& outScriptName, BSFixedString_1412d8120& outFuncName) const;
};

bool FragmentSystem_1412d8120::GetTerminalMenuItemFragment(uint32_t formId, uint32_t subId, BSFixedString_1412d8120& outScriptName, BSFixedString_1412d8120& outFuncName) const {
    BSAutoLock<BSSpinLock> guard(lock);
    SmartPtrDec_1412d8120<OuterObj_1412d8120> outer;
    bool hasOuter = fragMap.Find(formId, outer) && outer.ptr;
    SmartPtrXAdd_1412d8120<InnerObj_1412d8120> inner;
    bool ok = hasOuter && outer.ptr->subMap.Find(subId, inner) && inner.ptr;
    FUN_141b41ed0(&outScriptName, ok ? &inner.ptr->scriptName : &GetEmptyString_1412d8120());
    FUN_141b41ed0(&outFuncName, ok ? &inner.ptr->funcName : &GetEmptyString_1412d8120());
    return ok;
}
}   // namespace f4m_1412d8120

// @f4 0x1412d84d0
namespace f4m_1412d84d0 {
class MemoryManager {
public:
    void Deallocate(void*, bool) throw();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, uint32_t*) throw();

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

struct ScriptRecord {
    volatile long references;
    unsigned char alignment[4];
    BSFixedString name;
};

void FUN_1426ff320(ScriptRecord*) throw();

struct BSAutoLock_1412d84d0
{
    explicit BSAutoLock_1412d84d0(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock_1412d84d0() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct ScriptTable {};

bool FUN_1412de880(ScriptTable* table, uint32_t* id, ScriptRecord** out) throw();

struct Holder_1412d84d0
{
    bool FUN_1412d84d0(uint32_t id, ScriptRecord** out);

    char pad00[0x158];
    ScriptTable table;              // 0x158
    char pad159[0x180 - 0x159];
    BSSpinLock lock;                // 0x180
};

bool Holder_1412d84d0::FUN_1412d84d0(uint32_t id, ScriptRecord** out)
{
    BSAutoLock_1412d84d0 guard(&lock);
    bool result;
    if (FUN_1412de880(&table, &id, out) && *out != 0) {
        result = true;
    } else {
        result = false;
        ScriptRecord* entry = *out;
        if (entry) {
            *out = 0;
            if (_InterlockedDecrement(&entry->references) == 0) {
                FUN_1426ff320(entry);
                entry->name.~BSFixedString();
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                DAT_1438cc980.Deallocate(entry, false);
            }
        }
    }
    return result;
}
}   // namespace f4m_1412d84d0

// @f4 0x1412d85c0
namespace f4m_1412d85c0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer();
    T* pPtr;
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const Key& a, const Key& b) { return a == b; }
    static unsigned int Hash(const Key& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const Key& GetKey() const { return Storage::GetKey(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* e) { next = e; }
    void Destroy() { first.~Key(); second.~Value(); next = 0; }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    Key first;
    Value second;
    BSTScatterTableEntry* next;
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    Entry* entries;
};

template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int MinCapacity>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef Hash Hasher;
    typedef Allocator AllocatorType;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
};

template <class Key, class Value>
class BSTDefaultScatterTable;

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::Entry Entry;

    struct AlwaysMatchFunctor {
        bool operator()(const typename Traits::ValueType&) const { return true; }
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    template <class Predicate>
    bool ConditionalRemoveAt(Entry* entries, unsigned int hash, const Key& key, Predicate& predicate);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1412d95f0
// @f4-second-body 0x1412d9230
// @f4-second-body 0x1412d96e0
// @f4-second-body 0x1412d9410
// @f4-second-body 0x1412d9500
// @f4-second-body 0x1412d97d0
template <class Traits>
template <class Predicate>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(Entry* entries, unsigned int hash, const Key& key, Predicate& predicate)
{
    if (!entries)
        return false;
    Entry* entry = GetEntry(entries, hash);
    if (entry->IsEmpty())
        return false;
    Entry* prev = 0;
    Entry* curr = entry;
    do {
        if (Traits::Hasher::Equal(curr->GetKey(), key)) {
            if (!predicate(curr->second))
                return false;
            if (prev) {
                prev->SetNext(curr->GetNext());
                curr->Destroy();
            } else if (curr->GetNext() == sentinel) {
                curr->Destroy();
            } else {
                Entry* next = curr->GetNext();
                curr->Destroy();
                curr->Relocate(*next);
                next->SetNext(0);
            }
            ++freeCount;
            return true;
        }
        prev = curr;
        curr = curr->GetNext();
    } while (curr != sentinel);
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool RemoveAt(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::AlwaysMatchFunctor predicate;
        return Kernel::ConditionalRemoveAt(this->entries, hash, key, predicate);
    }
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap {
public:
    bool Remove(const Key& key) { return table.RemoveAt(key); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace BSScript {
class BoundScript;
}

namespace GameScript {
class FragmentSystem {
public:
    void ClearFragments(unsigned int auiFormID);

private:
    class QuestFragments;
    class BeginEndFragments;
    class SceneFragments;
    class PackageFragments;
    class PerkFragments;
    class TerminalFragments;

    BSTHashMap<unsigned int, BSTSmartPointer<QuestFragments> > kQuestFragments;
    BSSpinLock kQuestFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments> > kTopicInfoFragments;
    BSSpinLock kTopicInfoFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<SceneFragments> > kSceneFragments;
    BSSpinLock kSceneFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<PackageFragments> > kPackageFragments;
    BSSpinLock kPackageFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<PerkFragments> > kPerkFragments;
    BSSpinLock kPerkFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<TerminalFragments> > kTerminalFragments;
    BSSpinLock kTerminalFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<BSScript::BoundScript> > kBoundScripts;
    BSSpinLock kBindInfoSpinLock;
};

// src: PC_PDB_2019 0x1412d85c0
void FragmentSystem::ClearFragments(unsigned int auiFormID)
{
    kQuestFragmentSpinLock.Lock();
    kQuestFragments.Remove(auiFormID);
    kQuestFragmentSpinLock.Unlock();

    kTopicInfoFragmentSpinLock.Lock();
    kTopicInfoFragments.Remove(auiFormID);
    kTopicInfoFragmentSpinLock.Unlock();

    kSceneFragmentSpinLock.Lock();
    kSceneFragments.Remove(auiFormID);
    kSceneFragmentSpinLock.Unlock();

    kPackageFragmentSpinLock.Lock();
    kPackageFragments.Remove(auiFormID);
    kPackageFragmentSpinLock.Unlock();

    kPerkFragmentSpinLock.Lock();
    kPerkFragments.Remove(auiFormID);
    kPerkFragmentSpinLock.Unlock();

    kTerminalFragmentSpinLock.Lock();
    kTerminalFragments.Remove(auiFormID);
    kTerminalFragmentSpinLock.Unlock();
}
}
}   // namespace f4m_1412d85c0

// @f4 0x1412d89e0
namespace f4m_1412d89e0 {
extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern uint8_t DAT_1438cc980;
    extern uint32_t DAT_1438cce00;
    bool FUN_1412de7e0(void* map, uint32_t* key, void* outPtr);
    void FUN_141b0f450(void* mgr, uint32_t* state);
    void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool aligned);
    void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
    void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
    bool FUN_1412da000(void* map, void* entries, uint32_t hash, uint32_t* key, void* valPtr, void* outPos);
    void FUN_1412df790(void* map);
    void FUN_1412dc7f0(void* obj);
}

struct MemoryContextTracker_1412d89e0 {
    uint32_t prev;
    MemoryContextTracker_1412d89e0(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_1412d89e0() {
        DAT_146a8c9c0 = prev;
    }
};

struct FragObj_1412d89e0 {
    volatile long refCount;
    uint32_t pad04;
    uint64_t f08;
    uint64_t f10;

    __forceinline void Destroy() {
        FUN_1412dc7f0(this);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
};

struct SmartPtr_1412d89e0 {
    FragObj_1412d89e0* ptr;
    __forceinline SmartPtr_1412d89e0(FragObj_1412d89e0* p) : ptr(p) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }
    __forceinline ~SmartPtr_1412d89e0() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Destroy();
        }
    }
    __forceinline void Swap(SmartPtr_1412d89e0& other) {
        if (ptr != other.ptr) {
            FragObj_1412d89e0* t = ptr;
            ptr = other.ptr;
            other.ptr = t;
        }
    }
};

struct FragMap_1412d89e0 {
    uint8_t pad00[0x20];
    void* entries;
    __forceinline bool Insert(uint32_t& key, SmartPtr_1412d89e0& val, bool* inserted) {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        uint32_t h = hash;
        while (!FUN_1412da000(this, entries, h, &key, &val, inserted)) {
            FUN_1412df790(this);
        }
        return true;
    }
};

struct FragmentSystem_1412d89e0 {
    uint8_t pad00[0x40];
    FragMap_1412d89e0 fragMap;

    void GetOrCreateTopicInfoFragments(uint32_t formId, SmartPtr_1412d89e0& out);
};

// Looks up or allocates and inserts script fragments for the given form ID.
// src: PC_PDB_2019 0x1412d89e0
void FragmentSystem_1412d89e0::GetOrCreateTopicInfoFragments(uint32_t formId, SmartPtr_1412d89e0& out) {
    FragMap_1412d89e0* map = &fragMap;
    if (!FUN_1412de7e0(map, &formId, &out) || !out.ptr) {
        MemoryContextTracker_1412d89e0 tracker(0x16);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false);
        FragObj_1412d89e0* p;
        if (mem) {
            p = static_cast<FragObj_1412d89e0*>(mem);
            p->refCount = 0;
            p->f08 = 0;
            p->f10 = 0;
        } else {
            p = 0;
        }
        {
            SmartPtr_1412d89e0 tmp(p);
            out.Swap(tmp);
        }
        bool inserted;
        map->Insert(formId, out, &inserted);
    }
}
}   // namespace f4m_1412d89e0

// @f4 0x1412d8b70
namespace f4m_1412d8b70 {
extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern uint8_t DAT_1438cc980;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_14380b258[];
    extern uint8_t DAT_14380b260[];
    bool FUN_1412dec40(void* map, uint32_t* key, void* outPtr);
    void FUN_141b0f450(void* mgr, uint32_t* state);
    void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool aligned);
    void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
    void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
    bool FUN_1412dab90(void* map, void* entries, uint32_t hash, uint32_t* key, void* valPtr, void* outPos);
    void FUN_1412dff00(void* map);
    void FUN_1412dca40(void* obj);
}

struct MemoryContextTracker_1412d8b70 {
    uint32_t prev;
    MemoryContextTracker_1412d8b70(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_1412d8b70() {
        DAT_146a8c9c0 = prev;
    }
};

struct SubTable_1412d8b70 {
    uint8_t pad00[0x0c];
    uint32_t size;
    uint32_t freeCount;
    uint32_t freeOffset;
    void* sentinel;
    uint64_t pad20;
    void* entries;
    __forceinline SubTable_1412d8b70(void* s) : size(0), freeCount(0), freeOffset(0), sentinel(s), entries(0) {}
};

struct SceneFragments_1412d8b70 {
    volatile long refCount;
    uint32_t pad04;
    uint64_t f08;
    uint64_t f10;
    SubTable_1412d8b70 t1;
    SubTable_1412d8b70 t2;

    __forceinline SceneFragments_1412d8b70() : refCount(0), f08(0), f10(0), t1(DAT_14380b258), t2(DAT_14380b260) {}

    __forceinline void Destroy() {
        FUN_1412dca40(this);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
};

struct SmartPtr_1412d8b70 {
    SceneFragments_1412d8b70* ptr;
    __forceinline SmartPtr_1412d8b70(SceneFragments_1412d8b70* p) : ptr(p) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }
    __forceinline ~SmartPtr_1412d8b70() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Destroy();
        }
    }
    __forceinline void Swap(SmartPtr_1412d8b70& other) {
        if (ptr != other.ptr) {
            SceneFragments_1412d8b70* t = ptr;
            ptr = other.ptr;
            other.ptr = t;
        }
    }
};

struct FragMap_1412d8b70 {
    uint8_t pad00[0x20];
    void* entries;
    __forceinline bool Insert(uint32_t& key, SmartPtr_1412d8b70& val, bool* inserted) {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        uint32_t h = hash;
        while (!FUN_1412dab90(this, entries, h, &key, &val, inserted)) {
            FUN_1412dff00(this);
        }
        return true;
    }
};

struct FragmentSystem_1412d8b70 {
    uint8_t pad00[0x78];
    FragMap_1412d8b70 fragMap;

    void GetOrCreateSceneFragments(uint32_t formId, SmartPtr_1412d8b70& out);
};

// Looks up or allocates and inserts scene script fragments for the given form ID.
// src: PC_PDB_2019 0x1412d8b70
void FragmentSystem_1412d8b70::GetOrCreateSceneFragments(uint32_t formId, SmartPtr_1412d8b70& out) {
    FragMap_1412d8b70* map = &fragMap;
    if (!FUN_1412dec40(map, &formId, &out) || !out.ptr) {
        MemoryContextTracker_1412d8b70 tracker(0x16);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x78, 0, false);
        SceneFragments_1412d8b70* p;
        if (mem) {
            p = new (mem) SceneFragments_1412d8b70();
        } else {
            p = 0;
        }
        {
            SmartPtr_1412d8b70 tmp(p);
            out.Swap(tmp);
        }
        bool inserted;
        map->Insert(formId, out, &inserted);
    }
}
}   // namespace f4m_1412d8b70

// @f4 0x1412d8d30
namespace f4m_1412d8d30 {
extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern uint8_t DAT_1438cc980;
    extern uint32_t DAT_1438cce00;
    bool FUN_1412de9c0(void* map, uint32_t* key, void* outPtr);
    void FUN_141b0f450(void* mgr, uint32_t* state);
    void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool aligned);
    void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
    void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
    bool FUN_1412da500(void* map, void* entries, uint32_t hash, uint32_t* key, void* valPtr, void* outPos);
    void FUN_1412dfac0(void* map);
    void FUN_1412dc8d0(void* obj);
}

struct MemoryContextTracker_1412d8d30 {
    uint32_t prev;
    MemoryContextTracker_1412d8d30(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~MemoryContextTracker_1412d8d30() {
        DAT_146a8c9c0 = prev;
    }
};

struct FragObj_1412d8d30 {
    volatile long refCount;
    uint32_t pad04;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;

    __forceinline void Destroy() {
        FUN_1412dc8d0(this);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
};

struct SmartPtr_1412d8d30 {
    FragObj_1412d8d30* ptr;
    __forceinline SmartPtr_1412d8d30(FragObj_1412d8d30* p) : ptr(p) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }
    __forceinline ~SmartPtr_1412d8d30() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Destroy();
        }
    }
    __forceinline void Swap(SmartPtr_1412d8d30& other) {
        if (ptr != other.ptr) {
            FragObj_1412d8d30* t = ptr;
            ptr = other.ptr;
            other.ptr = t;
        }
    }
};

struct FragMap_1412d8d30 {
    uint8_t pad00[0x20];
    void* entries;
    __forceinline bool Insert(uint32_t& key, SmartPtr_1412d8d30& val, bool* inserted) {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        uint32_t h = hash;
        while (!FUN_1412da500(this, entries, h, &key, &val, inserted)) {
            FUN_1412dfac0(this);
        }
        return true;
    }
};

struct FragmentSystem_1412d8d30 {
    uint8_t pad00[0xb0];
    FragMap_1412d8d30 fragMap;

    void GetOrCreatePackageFragments(uint32_t formId, SmartPtr_1412d8d30& out);
};

// Looks up or allocates and inserts script fragments for the given form ID.
// src: PC_PDB_2019 0x1412d8d30
void FragmentSystem_1412d8d30::GetOrCreatePackageFragments(uint32_t formId, SmartPtr_1412d8d30& out) {
    FragMap_1412d8d30* map = &fragMap;
    if (!FUN_1412de9c0(map, &formId, &out) || !out.ptr) {
        MemoryContextTracker_1412d8d30 tracker(0x16);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
        FragObj_1412d8d30* p;
        if (mem) {
            p = static_cast<FragObj_1412d8d30*>(mem);
            p->refCount = 0;
            p->f08 = 0;
            p->f10 = 0;
            p->f18 = 0;
        } else {
            p = 0;
        }
        {
            SmartPtr_1412d8d30 tmp(p);
            out.Swap(tmp);
        }
        bool inserted;
        map->Insert(formId, out, &inserted);
    }
}
}   // namespace f4m_1412d8d30
