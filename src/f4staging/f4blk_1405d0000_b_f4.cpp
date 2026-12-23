// src/f4staging/f4blk_1405d0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1405db3c0
namespace f4m_1405db3c0 {
class GlobalLock_14018ca80 {
public:
    GlobalLock_14018ca80();
};

void FUN_14018cb20(GlobalLock_14018ca80* lock);

class BSReadWriteLock {
public:
    void UnlockWrite();

    uint32_t writerThread;
    volatile int32_t lockValue;
};

void FUN_141b109b0(BSReadWriteLock* lock);

struct BSAutoWriteLock {
    __forceinline explicit BSAutoWriteLock(BSReadWriteLock* lock) : lock(lock) {
        FUN_141b109b0(lock);
    }
    __forceinline ~BSAutoWriteLock() {
        if (lock) {
            lock->UnlockWrite();
        }
    }

    BSReadWriteLock* lock;
};

struct Actor;
struct Package;
void FUN_140411410(Package* package, uint32_t* id);
void FUN_1405f8580(Actor* actor);

struct PackageRegistry {
    void FUN_1405db3c0(Actor* actor, Package* package);
    int32_t FUN_1405e2c50(Actor* actor);
    bool FUN_1405f2130(int32_t index, const uint32_t* id);
    void FUN_1405e0280(Actor* actor, Package* package);

    uint8_t unk00[0xd0];
    BSReadWriteLock lock;
};

// Re-registers the actor's package when its slot accepts the package ID.
void PackageRegistry::FUN_1405db3c0(Actor* actor, Package* package) {
    GlobalLock_14018ca80 global;
    {
        BSAutoWriteLock locker(&lock);
        int32_t index = FUN_1405e2c50(actor);
        if (index != -1) {
            uint32_t id;
            FUN_140411410(package, &id);
            uint32_t key = id;
            if (FUN_1405f2130(index, &key)) {
                FUN_1405e0280(actor, package);
            }
        }
        FUN_1405f8580(actor);
    }
    FUN_14018cb20(&global);
}
}   // namespace f4m_1405db3c0

// @f4 0x1405db540
namespace f4m_1405db540 {
// Read/write lock guarding the quest's alias tables.  // src: PDB 1.10.155
struct BSReadWriteLock {
    uint32_t writerThread;
    uint32_t lock;
};

// One aliased ref collection: a small array of object handles (24 bytes).  // src: PDB 1.10.155
struct RefCollectionEntry {
    uint32_t flags;
    uint32_t pad04;
    void* data;
    uint32_t iSize;
    uint32_t pad14;
};

// Array of ref collections indexed by alias index.  // src: PDB 1.10.155
struct RefCollectionArray {
    RefCollectionEntry* pBuffer;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t iSize;
    uint32_t pad14;
};

class BGSRefCollectionAlias;
class TESQuest;

// BSReadWriteLock::LockForRead
void FUN_141b10930(BSReadWriteLock* lock);
// BSReadWriteLock::UnlockRead
void FUN_141b10bf0(BSReadWriteLock* lock);
// TESQuest::GetAliasIndex  // src: PDB 1.10.155
unsigned int FUN_1405e2c50(TESQuest* quest, const BGSRefCollectionAlias* alias);

// Scoped read lock on a BSReadWriteLock.
struct AliasReadLock {
    AliasReadLock(BSReadWriteLock* lock) : lock(lock) { FUN_141b10930(lock); }
    ~AliasReadLock()
    {
        if (lock != nullptr) {
            FUN_141b10bf0(lock);
        }
    }

    BSReadWriteLock* lock;
};

class TESQuest {
public:
    // TESQuest::GetRefCollectionCount  // src: PDB 1.10.155
    unsigned int FUN_1405db540(const BGSRefCollectionAlias* arAlias);

private:
    char pad0[0xb8];
    RefCollectionArray hAliasedHandlesA;  // src: PDB 1.10.155
    BSReadWriteLock AliasAccessLock;      // src: PDB 1.10.155
};

unsigned int TESQuest::FUN_1405db540(const BGSRefCollectionAlias* arAlias)
{
    AliasReadLock lock(&this->AliasAccessLock);
    unsigned int aliasIndex = FUN_1405e2c50(this, arAlias);
    unsigned int count;
    if (aliasIndex == -1) {
        count = 0;
    } else {
        count = this->hAliasedHandlesA.pBuffer[aliasIndex].iSize;
    }
    return count;
}
}   // namespace f4m_1405db540

// @f4 0x1405db5b0
namespace f4m_1405db5b0 {
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    volatile unsigned int uiWriterThread;
    volatile unsigned int uiLock;
};

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    H kHandle;
};

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arpSmartPointer);
};

template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int uiCapacity;
    union
    {
        T* pHeap;
        char cLocal[sizeof(T) * N];
    };
    T* GetBuffer() { return (uiCapacity & 0x80000000) ? (T*)cLocal : pHeap; }
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>, public BSTArrayBase
{
public:
    unsigned int GetSize() const { return size; }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int i) { return ((T*)data)[i]; }
};

class BGSBaseAlias;
class BGSRefAlias;
class BGSRefCollectionAlias;

extern BSPointerHandle<TESObjectREFR> DAT_1438cce04;

class TESQuest
{
public:
    void GetAtRefCollection(const BGSRefCollectionAlias& arAlias, unsigned int auiIndex, NiPointer<TESObjectREFR>& arpOutRef);
private:
    unsigned int GetAliasIndex(const BGSBaseAlias& arAlias) const;
public:
    char pad00[0xb8];
    BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR>, 1> > hAliasedHandlesA;
    BSReadWriteLock AliasAccessLock;
};

// src: PC_PDB_2019 0x1405db5b0
void TESQuest::GetAtRefCollection(const BGSRefCollectionAlias& arAlias, unsigned int auiIndex, NiPointer<TESObjectREFR>& arpOutRef)
{
    BSAutoReadLock lock(&AliasAccessLock);
    arpOutRef = 0;
    unsigned int uiIndex = GetAliasIndex((const BGSBaseAlias&)arAlias);
    if (uiIndex != 0xFFFFFFFF)
    {
        BSTSmallArray<BSPointerHandle<TESObjectREFR>, 1>& handles = hAliasedHandlesA[uiIndex];
        BSPointerHandle<TESObjectREFR> hRef = handles.GetSize() > auiIndex ? handles.GetBuffer()[auiIndex] : DAT_1438cce04;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, arpOutRef);
    }
}
}   // namespace f4m_1405db5b0

// @f4 0x1405db890
namespace f4m_1405db890 {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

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
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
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

// @f4-second-body 0x14049a130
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

    bool RemoveAt(const typename Kernel::Key& key, typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAndRemoveAt(this->entries, hash, key, value);
    }

    bool GetAtImpl(typename Kernel::Key key, typename Kernel::Value& value) const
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
    __forceinline bool RemoveAt(const K& key, V& value) { return table.RemoveAt(key, value); }
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    __forceinline void SetAtVal(K key, const V& value) { table.SetAt(key, value); }
    __forceinline bool GetAt(K key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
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

class BGSLocation {
public:
    uint8_t unk00[0x14];
    uint32_t uiFormID;
};

class TESQuest;

class BGSBaseAlias {
public:
    struct ClassInfo {
        const void* pType;
    };

    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual ClassInfo* GetType() const;

    bool TestBoolFlag(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }
    void UpdateLinkedAliases() const;

    uint8_t unk08[0x14];
    uint32_t uiFlags;
};

class BGSLocAlias : public BGSBaseAlias {
};

class BGSQuestInstanceText {
public:
    void UpdateValueForAlias(const BGSBaseAlias* apAlias, const TESQuest* apQuest);
};

extern BGSBaseAlias* DAT_1459dafb8;
extern const void* DAT_1459da588;
extern BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> DAT_143715a20;

class TESQuest {
public:
    void ForceLocIntoAlias(unsigned int auiAliasID, BGSLocation* apLoc);

private:
    unsigned int GetAliasIndex(unsigned int auiAliasID) const;
    void OnLocAliasRemoved(BGSLocation* apLoc, const BGSLocAlias& arAlias);

public:
    BGSQuestInstanceText* GetInstanceData(unsigned int auiInstanceID);
    void ClearCachedTextDataOnAliases();

    uint8_t unk00[0x50];
    unsigned int uiCurrentInstanceID;
    uint8_t unk54[0x1c];
    BGSBaseAlias** pAliasesA;
    uint8_t unk78[0x10];
    BSTHashMap<unsigned int, BGSLocation*, BSTDefaultScatterTable> pAliasedLocMap;
    uint8_t unkB8[0x18];
    BSReadWriteLock AliasAccessLock;
};

// src: PC_PDB_2019 0x1405db890
void TESQuest::ForceLocIntoAlias(unsigned int auiAliasID, BGSLocation* apLoc)
{
    BGSBaseAlias* pAlias = 0;
    if (auiAliasID == 0xFFFFFFFE)
        pAlias = DAT_1459dafb8;
    else {
        unsigned int uiIndex = GetAliasIndex(auiAliasID);
        if (uiIndex != 0xFFFFFFFF)
            pAlias = pAliasesA[uiIndex];
    }
    unsigned int uicount = 0;
    if (pAlias && pAlias->GetType()->pType == DAT_1459da588 && apLoc) {
        BSAutoWriteLock kLock(AliasAccessLock);
        BGSLocation* pOldLoc = 0;
        pAliasedLocMap.RemoveAt(auiAliasID, pOldLoc);
        OnLocAliasRemoved(pOldLoc, *static_cast<BGSLocAlias*>(pAlias));
        pAliasedLocMap.SetAt(auiAliasID, apLoc);
        if (pAlias->TestBoolFlag(0)) {
            DAT_143715a20.GetAt(apLoc->uiFormID, uicount);
            ++uicount;
            DAT_143715a20.SetAtVal(apLoc->uiFormID, uicount);
        }
        if (pAlias->TestBoolFlag(8)) {
            BGSQuestInstanceText* pInstance = GetInstanceData(uiCurrentInstanceID);
            if (pInstance) {
                pInstance->UpdateValueForAlias(pAlias, this);
                ClearCachedTextDataOnAliases();
            }
        }
        pAlias->UpdateLinkedAliases();
    }
}
}   // namespace f4m_1405db890

// @f4 0x1405dbf30
namespace f4m_1405dbf30 {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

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
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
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

// @f4-second-body 0x14049a130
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

    bool RemoveAt(const typename Kernel::Key& key, typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAndRemoveAt(this->entries, hash, key, value);
    }

    bool GetAtImpl(typename Kernel::Key key, typename Kernel::Value& value) const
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
    __forceinline bool RemoveAt(const K& key, V& value) { return table.RemoveAt(key, value); }
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    __forceinline void SetAtVal(K key, const V& value) { table.SetAt(key, value); }
    __forceinline bool GetAt(K key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    uint32_t QHandleIndex() const { return static_cast<uint32_t>(refCount) >> 11; }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* object)
    {
        if (m_pObject != object) {
            if (object)
                object->IncRefCount();
            T* previous = m_pObject;
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& smartPointer);
};

struct HandleEntry {
    uint32_t bits;
    BSHandleRefObject* object;
};

extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& smartPointer)
{
    uint32_t bits = handle.handle;
    if (bits) {
        uint32_t index = bits & 0x1fffff;
        uint32_t age = bits & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[index];
        smartPointer = static_cast<T*>(entry.object);
        uint32_t entryBits = entry.bits;
        if (!(entryBits & 0x4000000) || (entryBits & 0x3e00000) != age || smartPointer->QHandleIndex() != index)
            smartPointer = 0;
    } else {
        smartPointer = 0;
    }
    return smartPointer != 0;
}


class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char cLocal[8];
    };
};

extern BSPointerHandle<TESObjectREFR> DAT_1438cce04;

struct ReserveFunctor {
    bool& abReserve;
    void FUN_1405e32d0(unsigned int auiFormID) const;
};

struct ReserveHandleFunctor {
    const ReserveFunctor& reserver;
};

template <class T, int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocatorCore {
public:
    T* GetData() { return bLocal ? reinterpret_cast<T*>(cLocal) : static_cast<T*>(pHeap); }
    const T& GetFirst()
    {
        if (0 < uiSize)
            return GetData()[0];
        return DAT_1438cce04;
    }

    void FUN_1405e81e0(const ReserveHandleFunctor& functor);

    uint32_t uiSize;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& target) : lock(&target) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

class BGSLocation {
public:
    uint8_t unk00[0x14];
    uint32_t uiFormID;
};

class BGSBaseAlias {
public:
    struct ClassInfo {
        const void* pType;
    };

    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual ClassInfo* GetType() const;

    bool TestBoolFlag(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }

    uint8_t unk08[0x10];
    uint32_t uiAliasID;
    uint32_t uiFlags;
    unsigned short usFillType;
};

extern const void* DAT_1458e29a8;
extern const void* DAT_1459da838;
extern const void* DAT_1459da588;

template <class T>
class BSTArray {
public:
    T& operator[](uint32_t i) { return data[i]; }
    const T& operator[](uint32_t i) const { return data[i]; }

    T* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
};


class TESQuest {
public:
    void ReserveAliasedForms(bool abReserve) const;

    uint8_t unk00[0x70];
    BSTArray<BGSBaseAlias*> pAliasesA;
    BSTHashMap<unsigned int, BGSLocation*, BSTDefaultScatterTable> pAliasedLocMap;
    BSTSmallArray<BSPointerHandle<TESObjectREFR>, 1>* hAliasedHandlesA;
    uint8_t unkC0[0x10];
    mutable BSReadWriteLock AliasAccessLock;
};

inline bool IsFlag14(const TESForm* apForm) { return (apForm->iFormFlags >> 14) & 1; }
inline bool IsRefAlias(const BGSBaseAlias* apAlias)
{
    return apAlias && (apAlias->GetType()->pType == DAT_1459da838 || apAlias->GetType()->pType == DAT_1458e29a8);
}

// src: PC_PDB_2019 0x1405dbf30
void TESQuest::ReserveAliasedForms(bool abReserve) const
{
    BSAutoReadLock kLock(AliasAccessLock);
    ReserveFunctor reserver = { abReserve };
    const BSTArray<BGSBaseAlias*>& aliases = pAliasesA;
    uint32_t uiCount = aliases.size;
    for (uint32_t i = 0; i < uiCount; ++i) {
        if (aliases[i]->TestBoolFlag(0)) {
            if (aliases[i] && aliases[i]->GetType()->pType == DAT_1458e29a8) {
                ReserveHandleFunctor functor = { reserver };
                hAliasedHandlesA[i].FUN_1405e81e0(functor);
            } else if (IsRefAlias(aliases[i])) {
                BSPointerHandle<TESObjectREFR> href = 0 < hAliasedHandlesA[i].uiSize ? hAliasedHandlesA[i].GetData()[0] : DAT_1438cce04;
                NiPointer<TESObjectREFR> spref;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spref);
                if (spref) {
                    if (aliases[i]->usFillType != 4 || !IsFlag14(spref))
                        reserver.FUN_1405e32d0(spref->iFormID);
                }
            } else if (aliases[i] && aliases[i]->GetType()->pType == DAT_1459da588) {
                BGSLocation* pLoc;
                if (pAliasedLocMap.GetAt(aliases[i]->uiAliasID, pLoc) && pLoc)
                    reserver.FUN_1405e32d0(pLoc->uiFormID);
            }
        }
    }
}
}   // namespace f4m_1405dbf30
