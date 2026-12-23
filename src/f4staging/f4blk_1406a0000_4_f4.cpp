// src/f4staging/f4blk_1406a0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <new>
#include <string.h>

// @f4 0x1406a4750
namespace f4m_1406a4750 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    BSFixedString& operator=(const BSFixedString& other);
    ~BSFixedString();

    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

    BSStringPool::Entry* pData;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* object = 0) : m_pObject(object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& other)
    {
        if (m_pObject != other.m_pObject) {
            T* previous = m_pObject;
            m_pObject = other.m_pObject;
            if (m_pObject)
                m_pObject->IncRefCount();
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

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
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pData), 0);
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

// @f4-second-body 0x1406a54f0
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

    struct iterator {
        iterator& operator++()
        {
            do {
                ++entry;
            } while (entry < end && entry->IsEmpty());
            return *this;
        }

        typename Kernel::Entry* entry;
        typename Kernel::Entry* end;
    };

    iterator begin() const
    {
        iterator it;
        it.entry = 0;
        it.end = 0;
        typename Kernel::Entry* table = this->entries;
        if (table) {
            it.entry = table;
            it.end = table + this->size;
            while (table && it.entry < it.end && it.entry->IsEmpty())
                ++it.entry;
        }
        return it;
    }
    typename Kernel::Entry* end() const { return this->entries ? this->entries + this->size : 0; }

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

template <class K, class V>
class BSTHashMap {
public:
    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class BGSEquipSlot;
class TESRace;
class TESForm;

struct AttackData {
    uint32_t unk00[14];
};

class BGSAttackData : public NiRefObject {
public:
    BGSAttackData();

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BGSAttackData& operator=(const BGSAttackData& other)
    {
        eventName = other.eventName;
        memcpy_s(&data, sizeof(data), &other.data, sizeof(data));
        pWeaponEquipSlot = other.pWeaponEquipSlot;
        pRequiredEquipSlot = other.pRequiredEquipSlot;
        return *this;
    }

    BSFixedString eventName;
    AttackData data;
    BGSEquipSlot* pWeaponEquipSlot;
    BGSEquipSlot* pRequiredEquipSlot;
};

class BGSAttackDataMap : public NiRefObject {
public:
    void Copy(BGSAttackDataMap* apCopy, TESForm* apOwner);
    void Clear();

    BSTHashMap<BSFixedString, NiPointer<BGSAttackData> > AttackDataMap;
    TESRace* pDefaultDataRace;
};

// src: PC_PDB_2019 0x1406a4750
void BGSAttackDataMap::Copy(BGSAttackDataMap* apCopy, TESForm* apOwner)
{
    if (this != apCopy) {
        Clear();
        pDefaultDataRace = apCopy->pDefaultDataRace;
        auto it = apCopy->AttackDataMap.table.begin();
        while (it.entry != apCopy->AttackDataMap.table.end()) {
            NiPointer<BGSAttackData> spsource;
            if (it.entry)
                spsource = it.entry->second;
            ++it;

            NiPointer<BGSAttackData> spattackData(new BGSAttackData);
            *spattackData = *spsource;
            AttackDataMap.table.SetAt(spattackData->eventName, spattackData);
        }
    }
}
}   // namespace f4m_1406a4750

// @f4 0x1406a4990
namespace f4m_1406a4990 {
// src: PC_PDB_2019 0x1406a4990
// Shared/AI/BGSAttackData.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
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

protected:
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

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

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

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& ptr)
    {
        if (m_pObject != ptr.m_pObject)
        {
            if (m_pObject)
                m_pObject->DecRefCount();
            m_pObject = ptr.m_pObject;
            if (m_pObject)
                m_pObject->IncRefCount();
        }
        return *this;
    }
    bool operator==(const NiPointer& ptr) const { return m_pObject == ptr.m_pObject; }

    T* m_pObject;
};

class BSFixedString
{
public:
    bool operator==(const BSFixedString& kOther) const { return pData == kOther.pData; }

    void* pData;  // BSStringPool::Entry*
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};

class BGSAttackData : public NiRefObject
{
};

class TESRace;

class BGSAttackDataMap : public NiRefObject
{
public:
    bool HasAttackData(const BSFixedString& arEvent) const;

    BSTHashMap<BSFixedString, NiPointer<BGSAttackData>, BSTDefaultScatterTable> AttackDataMap;
    TESRace* pDefaultDataRace;
};

bool BGSAttackDataMap::HasAttackData(const BSFixedString& arEvent) const
{
    NiPointer<BGSAttackData> spAttackData;
    return AttackDataMap.GetValue(arEvent, spAttackData);
}
}   // namespace f4m_1406a4990

// @f4 0x1406a4a90
namespace f4m_1406a4a90 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    BSFixedString& operator=(const BSFixedString& other);
    ~BSFixedString();

    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

    BSStringPool::Entry* pData;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* object = 0) : m_pObject(object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& other)
    {
        T* previous = m_pObject;
        if (previous != other.m_pObject) {
            T* object = other.m_pObject;
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(T* object)
    {
        T* previous = m_pObject;
        if (previous != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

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
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pData), 0);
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

    struct iterator {
        iterator& operator++()
        {
            do {
                ++entry;
            } while (entry < end && entry->IsEmpty());
            return *this;
        }

        typename Kernel::Entry* entry;
        typename Kernel::Entry* end;
    };

    iterator begin() const
    {
        iterator it;
        it.entry = 0;
        it.end = 0;
        typename Kernel::Entry* table = this->entries;
        if (table) {
            it.entry = table;
            it.end = table + this->size;
            while (table && it.entry < it.end && it.entry->IsEmpty())
                ++it.entry;
        }
        return it;
    }
    typename Kernel::Entry* end() const { return this->entries ? this->entries + this->size : 0; }

};

template <class K, class V>
class BSTHashMap {
public:
    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class BGSEquipSlot;
class TESRace;
class TESForm;

struct AttackData {
    float fDamageMult;
    uint32_t unk04[13];
};

class BGSAttackData : public NiRefObject {
public:
    BSFixedString eventName;
    AttackData data;
    BGSEquipSlot* pWeaponEquipSlot;
    BGSEquipSlot* pRequiredEquipSlot;
};

class BGSAttackDataMap : public NiRefObject {
public:
    bool GetBestAttackData(NiPointer<BGSAttackData>& arspAttackData) const;

    BSTHashMap<BSFixedString, NiPointer<BGSAttackData> > AttackDataMap;
    TESRace* pDefaultDataRace;
};

// src: PC_PDB_2019 0x1406a4a90
bool BGSAttackDataMap::GetBestAttackData(NiPointer<BGSAttackData>& arspAttackData) const
{
    arspAttackData = 0;
    auto it = AttackDataMap.table.begin();
    while (it.entry != AttackDataMap.table.end()) {
        NiPointer<BGSAttackData> spdata;
        if (it.entry)
            spdata = it.entry->second;
        ++it;

        if (!arspAttackData.m_pObject || spdata->data.fDamageMult > arspAttackData->data.fDamageMult)
            arspAttackData = spdata;
    }
    return arspAttackData.m_pObject != 0;
}
}   // namespace f4m_1406a4a90
