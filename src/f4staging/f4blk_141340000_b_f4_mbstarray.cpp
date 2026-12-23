// src/f4staging/f4blk_141340000_b_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14134b0d0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14134b0d0 {
#define BSTARRAY_SPECIAL_MEMBERS

extern char DAT_14380af44[];

template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

namespace BSScript {
class IVirtualMachine;
}

extern __declspec(thread) unsigned int DAT_146a8c9c0;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray();
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object)
            Manager::Release(object);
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
        if (object != previous) {
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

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

    const Entry* GetAt(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* found = 0;
        if (table) {
            const Entry* entry = table + (hash & (size - 1));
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
    bool GetAt(const Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        const Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    BSTScatterTableKernel(Entry* marker) : size(0), freeCount(0), lastFree(0), sentinel(marker) {}

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1413569e0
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

    BSTScatterTableBase() : Kernel(reinterpret_cast<typename Kernel::Entry*>(DAT_14380af44)) { this->entries = 0; }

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
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace BSScript {
class IVirtualMachine;
}

namespace GameScript {
namespace {
struct ScriptWithStage;
}
namespace QuestMgrInternal {
class WaitingOnQuestStartScripts : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }
    void AddWaitingScript(bool abSetStageOnStart, unsigned int auiStageToSet, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);
    BSTArray<ScriptWithStage, BSTArrayHeapAllocator> kWaitingScripts;
};
}

class QuestCallbackMgr {
private:
    void WaitForQuestStartImpl(unsigned int auiQuestFormID, bool abSetStageOnStart, unsigned int auiStageToSet, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);

    uint8_t pad00[0x1c];
    BSSpinLock kWaitingOnQuestStartLock;
    uint32_t pad24;
    BSTHashMap<unsigned int, BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStartScripts, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kWaitingOnQuestStart;
};

// src: PC_PDB_2019 0x14134b0d0
void QuestCallbackMgr::WaitForQuestStartImpl(unsigned int auiQuestFormID, bool abSetStageOnStart, unsigned int auiStageToSet, unsigned int auiStackID, BSScript::IVirtualMachine* apVM)
{
    AutoMemContext context(0x12);
    BSAutoLock<BSSpinLock> lock(kWaitingOnQuestStartLock);
    BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStartScripts, BSTSmartPointerIntrusiveRefCount> pwaitingScripts;
    if (!kWaitingOnQuestStart.GetAt(auiQuestFormID, pwaitingScripts) || !pwaitingScripts.pPtr) {
        pwaitingScripts = new QuestMgrInternal::WaitingOnQuestStartScripts;
        kWaitingOnQuestStart.SetAt(auiQuestFormID, pwaitingScripts);
    }
    if (pwaitingScripts.pPtr) {
        pwaitingScripts->AddWaitingScript(abSetStageOnStart, auiStageToSet, auiStackID, apVM);
    }
}

}
}   // namespace f4m_14134b0d0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14134b360
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14134b360 {
#define BSTARRAY_SPECIAL_MEMBERS

extern char DAT_14380af44[];

template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

namespace BSScript {
class IVirtualMachine;
}

extern __declspec(thread) unsigned int DAT_146a8c9c0;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray();
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object)
            Manager::Release(object);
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
        if (object != previous) {
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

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

    const Entry* GetAt(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* found = 0;
        if (table) {
            const Entry* entry = table + (hash & (size - 1));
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
    bool GetAt(const Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        const Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    BSTScatterTableKernel(Entry* marker) : size(0), freeCount(0), lastFree(0), sentinel(marker) {}

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1413569e0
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

    BSTScatterTableBase() : Kernel(reinterpret_cast<typename Kernel::Entry*>(DAT_14380af44)) { this->entries = 0; }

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
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace BSScript {
class IVirtualMachine;
}

namespace GameScript {
namespace {
struct ScriptWithStage;
}
namespace QuestMgrInternal {
class WaitingOnProcessEventScripts : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }
    void AddWaitingScript(unsigned int auiStackID, BSScript::IVirtualMachine* apVM);
    BSTArray<ScriptWithStage, BSTArrayHeapAllocator> kWaitingScripts;
};
}

class QuestCallbackMgr {
private:
    void WaitForProcessEventImpl(unsigned int auiEventID, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);

    uint8_t pad00[0x90];
    BSSpinLock kWaitingOnProcessEventLock;
    BSTHashMap<unsigned int, BSTSmartPointer<QuestMgrInternal::WaitingOnProcessEventScripts, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kWaitingOnProcessEvent;
};

// src: PC_PDB_2019 0x14134b360
void QuestCallbackMgr::WaitForProcessEventImpl(unsigned int auiEventID, unsigned int auiStackID, BSScript::IVirtualMachine* apVM)
{
    AutoMemContext context(0x12);
    BSAutoLock<BSSpinLock> lock(kWaitingOnProcessEventLock);
    BSTSmartPointer<QuestMgrInternal::WaitingOnProcessEventScripts, BSTSmartPointerIntrusiveRefCount> pwaitingScripts;
    if (!kWaitingOnProcessEvent.GetAt(auiEventID, pwaitingScripts) || !pwaitingScripts.pPtr) {
        pwaitingScripts = new QuestMgrInternal::WaitingOnProcessEventScripts;
        kWaitingOnProcessEvent.SetAt(auiEventID, pwaitingScripts);
    }
    if (pwaitingScripts.pPtr) {
        pwaitingScripts->AddWaitingScript(auiStackID, apVM);
    }
}

}
}   // namespace f4m_14134b360
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14134b820
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14134b820 {
#define BSTARRAY_SPECIAL_MEMBERS

extern unsigned int DAT_1436d5504; // deadbeef
namespace BSCRC32 {
    void GenerateCRC(unsigned int& result, unsigned int data, unsigned int seed);
}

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
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, akKey, 0);
        return hash;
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
    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiLastFree(0),
        pTerminator(reinterpret_cast<entry_type*>(&DAT_1436d5504)) {}
    struct NoOpPreviousValueFunctor {};

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& akKey,
               const typename Traits::value_type& akValue, F& afPrevious);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    BSTScatterTableBase() : pTable(0) {}
    void SetAt(const typename Traits::key_type& akKey, const typename Traits::value_type& akValue)
    {
        const unsigned int uiHash = this->hash_policy_type::operator()(akKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kPrevious;
        while (!BSTScatterTableKernel<Traits>::SetAt(pTable, uiHash, akKey, akValue, kPrevious))
            Rehash();
    }

private:
    void Rehash();

public:
    typename Traits::entry_type* pTable;
};

template <class K, class V>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> entry_type;
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<entry_type>, 8> > type;
};

template <class K, class V, class Table>
struct BSTHashMapTraits
{
    typedef typename Table::type table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type {};

template <class K, class V, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, Table<K, V> > > {};

template <class T> class BSTArrayIterator {
public:
    BSTArrayIterator(T* entry) : current(entry) {}
    T& operator*() const { return *current; }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
private:
    T* current;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() {
        T* first = 0;
        if (size)
            first = static_cast<T*>(data);
        return first;
    }
    BSTArrayIterator<T> end() {
        T* last = 0;
        if (size)
            last = static_cast<T*>(data) + size;
        return last;
    }
};


class TESQuest;
class TESCondition { class TESConditionItem* head; };
class BGSLocalizedStringDL { unsigned int stringID; };

// Field names inferred from stage-item construction, loading and lookup.
class TESQuestStageItem {
public:
    TESCondition conditions;
    TESQuest* nextQuest;
    BGSLocalizedStringDL logEntry;
    unsigned char flags;
    unsigned char itemID;
};

class TESQuestStage {
public:
    BSTArray<TESQuestStageItem*> items;
};

class TESQuest {
public:
    TESQuestStage* GetStage(unsigned short stageID) const;
};

struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    long uiRefCount;
};

namespace GameScript {
struct SuspendedScript;
namespace {
class WaitingOnQuestStageItemScripts : public BSIntrusiveRefCounted {
public:
    WaitingOnQuestStageItemScripts(TESQuest* apQuest, unsigned int auiStageID);

    // Names inferred from construction and loading.
    BSTArray<SuspendedScript> scripts;
    BSTHashMap<unsigned int, bool, BSTDefaultScatterTable> stageItems;
    unsigned int waitingCount;
};

// src: PC_PDB_2019 0x14134b820
WaitingOnQuestStageItemScripts::WaitingOnQuestStageItemScripts(TESQuest* apQuest, unsigned int auiStageID)
    : waitingCount(0)
{
    TESQuestStage* stage = apQuest->GetStage(static_cast<unsigned short>(auiStageID));
    if (stage) {
        BSTArray<TESQuestStageItem*>& items = stage->items;
        auto item = items.begin();
        auto end = items.end();
        if (item != end) {
            const bool done = false;
            do {
                TESQuestStageItem* stageItem = *item;
                ++waitingCount;
                stageItems.SetAt(stageItem->itemID, done);
            } while (++item != end);
        }
    }
}
}
}
}   // namespace f4m_14134b820
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
