// src/f4staging/f4blk_142750000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x142752040
namespace f4m_142752040 {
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

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(F& aFunctor) const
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

struct BSTSmartPointerIntrusiveRefCount
{
};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    T* pObject;
};

namespace BSScript
{
    class Stack
    {
    public:
        // src: reasoned names (the run state and the freeze state, both 0 when running/thawed)
        enum State
        {
            kRunning = 0
        };
        enum FreezeState
        {
            kUnfrozen = 0
        };
        char cStackData[0x68];
        State eState;
        FreezeState eFreezeState;
    };

    namespace Internal
    {
        namespace
        {
            class ThawStacksFunctor
            {
            public:
                BSContainer::ForEachResult operator()(const unsigned int&, const BSTSmartPointer<Stack>& arspStack)
                {
                    if (arspStack->eState != Stack::kRunning)
                        arspStack->eFreezeState = Stack::kUnfrozen;
                    return BSContainer::kContinue;
                }
            };
        }
    }
}

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<BSScript::Stack>, BSTScatterTableDefaultKVStorage,
                                                  BSTScatterTableDefaultHashPolicy<unsigned int>,
                                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSScript::Stack>, BSTScatterTableDefaultKVStorage> >,
                                                  8> >
    StackTable;

// BSTScatterTableBase<...>::ForEachImpl<BSScript::Internal::`anonymous namespace'::ThawStacksFunctor>; the
// anonymous-namespace functor cannot be named in a matching symbol, so the instantiation is written out here.
// src: PC_PDB_2019 0x142752040
void FUN_142752040(const StackTable* apTable, BSScript::Internal::ThawStacksFunctor& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace f4m_142752040

// @f4 0x1427520c0
namespace f4m_1427520c0 {
extern "C" {
    bool __fastcall FUN_1427956d0(uint64_t val, void* stream, void* ctx);
}

struct KeyWriter_1427520c0 {
    virtual void pad0();
    virtual void pad1();
    virtual bool WriteKey(void* stream, uint64_t key);
};

struct Visitor_1427520c0 {
    void* f00;
    KeyWriter_1427520c0* f08;
    void* f10;
    bool ok;
};

struct IterEntry_1427520c0 {
    uint64_t key;
    uint64_t val;
    IterEntry_1427520c0* next;
};

struct Iter_1427520c0 {
    IterEntry_1427520c0* cur;
    IterEntry_1427520c0* end;

    __forceinline Iter_1427520c0(IterEntry_1427520c0* e, uint32_t cap) : cur(0), end(0) {
        if (e) {
            cur = e;
            end = e + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    __forceinline void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct IterTable_1427520c0 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    IterEntry_1427520c0* entries;

    // Iterates all occupied scatter table entries and serializes each key-value pair through the visitor.
    // src: PC_PDB_2019 0x1427520c0
    void ForEach(Visitor_1427520c0* vis);
};

void IterTable_1427520c0::ForEach(Visitor_1427520c0* vis) {
    Iter_1427520c0 it(entries, capacity);
    IterEntry_1427520c0* endPtr = entries ? entries + capacity : 0;
    int32_t cont = 1;
    while (it.cur != endPtr && cont == 1) {
        vis->ok = vis->ok && vis->f08->WriteKey(vis->f00, it.cur->key);
        vis->ok = vis->ok && FUN_1427956d0(it.cur->val, vis->f00, vis->f10);
        cont = vis->ok ? 1 : 0;
        it.Advance();
    }
}
}   // namespace f4m_1427520c0

// @f4 0x1427521b0
namespace f4m_1427521b0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace BSScript {
namespace Internal {
// A script attached to an object.  src: modding community (Buffout 4 PDB, name)
struct AttachedScript;
}
}

// A small array that can share its storage.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16
// bytes)
template <class T>
struct BSTSmallSharedArray {
    uint64_t data[2];
};

// A hash table: object handles to attached scripts.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ObjectTable {
public:
    struct Entry {
        uint64_t key;
        BSTSmallSharedArray<BSScript::Internal::AttachedScript> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSScript::Internal::`anonymous_namespace'::WriteObjectTableFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1427521b0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace BSScript {
namespace Internal {
namespace {
// Writes each object to the save.  src: modding community (Buffout 4 PDB, name)
struct WriteObjectTableFunctor {
    // WriteObjectTableFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult FUN_14275f150(uint64_t key, BSTSmallSharedArray<AttachedScript>& value);

    BSContainer::ForEachResult operator()(uint64_t& key, BSTSmallSharedArray<AttachedScript>& value) { return FUN_14275f150(key, value); }
};
}
}
}

// Calls the functor on each used entry until it says to stop.
template <>
void ObjectTable::FUN_1427521b0<BSScript::Internal::WriteObjectTableFunctor>(BSScript::Internal::WriteObjectTableFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1427521b0

// @f4 0x142752250
namespace f4m_142752250 {
extern "C" uint32_t FUN_14275f220(void* visitor, uint64_t key, void* val);
struct _142752250_Entry {
    uint64_t key;
    uint64_t val[2];
    _142752250_Entry* next;
};

struct _142752250_Iter {
    _142752250_Entry* cur;
    _142752250_Entry* end;

    _142752250_Iter(_142752250_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _142752250_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _142752250_Entry* entries;

    _142752250_Iter Begin() const {
        return _142752250_Iter(entries, cap);
    }

    _142752250_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x142752250
void _142752250_TraverseEntries(_142752250_Table* table, void* visitor) {
    _142752250_Iter it = table->Begin();
    _142752250_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_14275f220(visitor, it.cur->key, &it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_142752250

// @f4 0x1427522f0
namespace f4m_1427522f0 {
int FUN_14275f340(void* context, uint32_t id, void* value);
struct ListEntry { uint32_t id; uint32_t hint; void* value; void* owner; };
class EntryTable { public:
    uint32_t flag; uint32_t count; uint64_t reserved08; uint64_t reserved10; uint64_t reserved18; ListEntry* entries; };
struct Iter { ListEntry* cur; ListEntry* end;
  bool atEmpty() const { return cur < end && cur->owner == 0; } };
int FUN_1427522f0(EntryTable* table, void* context)
{
    ListEntry* it = 0; ListEntry* end = 0;
    if (table->entries) {
        Iter i; i.cur = table->entries; i.end = i.cur + table->count;
        while (i.atEmpty()) ++i.cur;
        it = i.cur; end = i.end;
    }

    ListEntry* stop = 0;
    if (table->entries)
        stop = table->entries + table->count;
    int result = 1;
    while (it != stop) {
        if (result != 1)
            break;
        result = FUN_14275f340(context, it->id, &it->value);
        do {
            ++it;
        } while (it < end && it->owner == 0);
    }
    return result;
}
}   // namespace f4m_1427522f0

// @f4 0x142752390
namespace f4m_142752390 {
int FUN_14275f520(void* context, uint32_t id, void* value);
struct ListEntry { uint32_t id; uint32_t hint; void* value; void* owner; };
class EntryTable { public:
    uint32_t flag; uint32_t count; uint64_t reserved08; uint64_t reserved10; uint64_t reserved18; ListEntry* entries; };
struct Iter { ListEntry* cur; ListEntry* end;
  bool atEmpty() const { return cur < end && cur->owner == 0; } };
int FUN_142752390(EntryTable* table, void* context)
{
    ListEntry* it = 0; ListEntry* end = 0;
    if (table->entries) {
        Iter i; i.cur = table->entries; i.end = i.cur + table->count;
        while (i.atEmpty()) ++i.cur;
        it = i.cur; end = i.end;
    }

    ListEntry* stop = 0;
    if (table->entries)
        stop = table->entries + table->count;
    int result = 1;
    while (it != stop) {
        if (result != 1)
            break;
        result = FUN_14275f520(context, it->id, &it->value);
        do {
            ++it;
        } while (it < end && it->owner == 0);
    }
    return result;
}
}   // namespace f4m_142752390

// @f4 0x142752430
namespace f4m_142752430 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, uint32_t arg);
void FUN_142751b70(void* sub, void* arg);
}

struct _142752430_AutoLock {
    BSSpinLock* lock;
    _142752430_AutoLock(BSSpinLock* l) : lock(l) { FUN_1400244d0(l, 0); }
    ~_142752430_AutoLock() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct _LockedUpdater_142752430 {
    uint8_t pad00[0xc0];
    BSSpinLock lock;
    uint8_t pad_mid[0xa8];
    uint8_t sub[8];

    void UpdateMember_142752430(void* arg);
};

// Acquires member spin-lock and updates subobject via FUN_142751b70.
// src: reasoned name
void _LockedUpdater_142752430::UpdateMember_142752430(void* arg) {
    _142752430_AutoLock guard(&lock);
    FUN_142751b70(sub, arg);
}
}   // namespace f4m_142752430

// @f4 0x1427524b0
namespace f4m_1427524b0 {
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefPolicy>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer&);

private:
    T* ptr;
};

namespace BSScript
{
    class Array;

    namespace Internal
    {
        class VirtualMachine
        {
        public:
            struct LoadedArrayEntry
            {
                BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount> array;
                unsigned int elementCount;
            };
        };
    }
}

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* next;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator;

template <class K, class V, template <class, class> class Storage,
          class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableTraits
{
    typedef K Key;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
    typedef HashPolicy Hash;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::Hash
{
    typedef typename Traits::Key Key;
    typedef typename Traits::Entry Entry;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;

    const Entry* FindEntry(const Entry* table, unsigned int hashValue, const Key& key) const
    {
        const Entry* found = 0;
        if (table) {
            const Entry* entry = table + (size_t(hashValue) & (uiSize - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pTerminator);
            }
        }
        return found;
    }

public:
    template <class Out>
    bool GetAt(const Entry* table, unsigned int hashValue, const Key& key, Out& out) const
    {
        const Entry* entry = FindEntry(table, hashValue, key);
        const bool found = entry != 0;
        if (found)
            out = entry->value;
        return found;
    }
};

typedef BSScript::Internal::VirtualMachine::LoadedArrayEntry LoadedArrayEntry;
typedef BSTScatterTableEntry<uint64_t, LoadedArrayEntry, BSTScatterTableDefaultKVStorage> ArrayEntry;
typedef BSTScatterTableTraits<uint64_t, LoadedArrayEntry, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<uint64_t>,
                              BSTScatterTableHeapAllocator<ArrayEntry>, 8> ArrayTraits;

// src: PC_PDB_2019 0x1427524b0
template bool BSTScatterTableKernel<ArrayTraits>::GetAt<LoadedArrayEntry>(
    const ArrayEntry*, unsigned int, const uint64_t&, LoadedArrayEntry&) const;
}   // namespace f4m_1427524b0

// @f4 0x142752540
namespace f4m_142752540 {
struct ScatterValue142752540 {
    void* first;
    void* second;
};

void FUN_14275cef0(ScatterValue142752540& out, const ScatterValue142752540* value);

struct ScatterEntry142752540 {
    uint64_t key;
    ScatterValue142752540 value;
    ScatterEntry142752540* next;
};

struct ScatterTable142752540 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    ScatterEntry142752540* sentinel;

    bool GetImpl_142752540(ScatterEntry142752540* entries, uint32_t hash, const uint64_t& key, ScatterValue142752540& out);
};

// src: reasoned name (scatter-table lookup that copies the value out when the key is found)
bool ScatterTable142752540::GetImpl_142752540(ScatterEntry142752540* entries, uint32_t hash, const uint64_t& key,
                                    ScatterValue142752540& out)
{
    ScatterEntry142752540* result = 0;
    if (entries) {
        ScatterEntry142752540* e = &entries[hash & (capacity - 1)];
        if (e && e->next) {
            do {
                if (e->key == key) {
                    result = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    bool found = result != 0;
    if (found)
        FUN_14275cef0(out, &result->value);
    return found;
}
}   // namespace f4m_142752540

// @f4 0x1427525b0
namespace f4m_1427525b0 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void FUN_14275d0e0(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool FUN_1427525b0(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        FUN_14275d0e0(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_1427525b0

// @f4 0x142752620
namespace f4m_142752620 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void FUN_1412d07d0(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool FUN_142752620(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        FUN_1412d07d0(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_142752620

// @f4 0x142752690
namespace f4m_142752690 {
// FUN_142752690: looks a 64-bit key up in the chain of the bucket of the given hash in a scatter table; when it is
// there, assigns its value (a reference-counted pointer) to the caller's. Returns whether it was found.
// The table is a private stand-in of BSTScatterTable (field names after CommonLibF4 BSTHashMap.h); the counted object
// and its pointer are private stand-ins (BSTSmartPointer-style: the last release deletes the object).

class RefCounted
{
public:
    virtual ~RefCounted();

    long refCount;
};

template <class T>
class CountedPointer
{
public:
    CountedPointer& operator=(T* ptr)
    {
        T* old = _ptr;
        if (ptr != old)
        {
            if (ptr)
                _InterlockedIncrement(&ptr->refCount);
            _ptr = ptr;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }

    CountedPointer& operator=(const CountedPointer& other) { return *this = other._ptr; }

    T* _ptr;
};

class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        CountedPointer<RefCounted> value;
        Entry* next;
    };

    bool FUN_142752690(Entry* table, uint32_t hash, const uint64_t& key, CountedPointer<RefCounted>& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
};

bool ScatterTable::FUN_142752690(Entry* table, uint32_t hash, const uint64_t& key,
                                 CountedPointer<RefCounted>& value) const
{
    Entry* result = 0;
    if (table)
    {
        Entry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace f4m_142752690

// @f4 0x142752730
namespace f4m_142752730 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void FUN_14275d240(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool FUN_142752730(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        FUN_14275d240(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_142752730

// @f4 0x1427527a0
namespace f4m_1427527a0 {
struct Entry {
    int key;
    int pad_a;
    uint64_t value;
    Entry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    Entry* end;
};

extern void FUN_14275d2c0(void* destination, uint64_t* source);

// Looks up a key in a chained hash table and copies the value out when found.
bool FUN_1427527a0(Table* table, Entry* entries, unsigned int hash, const int* key, void* destination)
{
    Entry* found = 0;
    if (entries) {
        Entry* entry = &entries[(table->size - 1) & hash];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        FUN_14275d2c0(destination, &found->value);
    }
    return result;
}
}   // namespace f4m_1427527a0

// @f4 0x142752810
namespace f4m_142752810 {
struct ManagedObject;

struct ManagedPointer
{
    ManagedObject* object;
};

ManagedPointer* FUN_14275d3b0(ManagedPointer* destination, const ManagedPointer& source);
struct HashEntry
{
    uint64_t key;
    ManagedPointer value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t count;
    uint32_t capacity;
    HashEntry* entries;
    HashEntry* end;

    void Find(HashEntry*& found, HashEntry* buckets, uint32_t hash, const uint64_t& key) const
    {
        found = 0;
        if (buckets)
        {
            HashEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
    }

    bool FUN_142752810(HashEntry* buckets, uint32_t hash, const uint64_t& key, ManagedPointer& value) const;
};

bool HashTable::FUN_142752810(HashEntry* buckets, uint32_t hash, const uint64_t& key, ManagedPointer& value) const
{
    HashEntry* entry;
    Find(entry, buckets, hash, key);
    bool found = entry != 0;
    if (found)
        FUN_14275d3b0(&value, entry->value);
    return found;
}
}   // namespace f4m_142752810

// @f4 0x142752880
namespace f4m_142752880 {
// FUN_142752880: looks a 64-bit key up in the chain of the bucket of the given hash in a scatter table; when it is
// there, assigns its value (a reference-counted pointer) to the caller's. Returns whether it was found.
// The table is a private stand-in of BSTScatterTable (field names after CommonLibF4 BSTHashMap.h); the counted object
// and its pointer are private stand-ins (BSTSmartPointer-style: the last release deletes the object).

class RefCounted
{
public:
    virtual ~RefCounted();

    long refCount;
};

template <class T>
class CountedPointer
{
public:
    CountedPointer& operator=(T* ptr)
    {
        T* old = _ptr;
        if (ptr != old)
        {
            if (ptr)
                _InterlockedIncrement(&ptr->refCount);
            _ptr = ptr;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }

    CountedPointer& operator=(const CountedPointer& other) { return *this = other._ptr; }

    T* _ptr;
};

class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        CountedPointer<RefCounted> value;
        Entry* next;
    };

    bool FUN_142752880(Entry* table, uint32_t hash, const uint64_t& key, CountedPointer<RefCounted>& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
};

bool ScatterTable::FUN_142752880(Entry* table, uint32_t hash, const uint64_t& key,
                                 CountedPointer<RefCounted>& value) const
{
    Entry* result = 0;
    if (table)
    {
        Entry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace f4m_142752880

// @f4 0x142752920
namespace f4m_142752920 {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool FUN_142752920(HashTable* table, HashEntry* buckets, uint32_t hash, void** key, void** out)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace f4m_142752920

// @f4 0x142752e50
namespace f4m_142752e50 {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* FUN_141b138a0(Pool* pool, uint32_t size);
bool FUN_142752d10(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool FUN_142752e50(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = FUN_141b138a0(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return FUN_142752d10(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_142752e50

// @f4 0x142752ef0
namespace f4m_142752ef0 {
struct BSTEventSinkBSScript_StatsEvent;  // BSTEventSink<BSScript::StatsEvent>

// BSTArray<BSTEventSink<BSScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSScript::StatsEvent>*, BSTEventSink<BSScript::StatsEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSScript_StatsEventEqualFunctor {
    bool operator()(const BSTEventSinkBSScript_StatsEvent* a, const BSTEventSinkBSScript_StatsEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSScript_StatsEventPtrArray& array, BSTEventSinkBSScript_StatsEvent*& key, BSTEventSinkBSScript_StatsEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSScript_StatsEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_142752ef0

// @f4 0x142752f50
namespace f4m_142752f50 {
struct BSTEventSinkBSScript_StatsEvent;  // BSTEventSink<BSScript::StatsEvent>

// BSTArray<BSTEventSink<BSScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSScript_StatsEventPtrArray& array, BSTEventSinkBSScript_StatsEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSScript_StatsEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_142752f50

// @f4 0x142752fb0
namespace f4m_142752fb0 {
struct Node;
struct NodeCallback
{
    virtual void Reset();
    virtual void Visit(Node* node);
};

struct VisitBindings
{
    NodeCallback* callbacks[20];
};

struct VisitContext
{
    VisitBindings** bindings;
};

struct Node
{
    Node* values[6];
    Node* children[7];
    uint32_t count;

    int FUN_142752fb0(VisitContext* context);
};

int Node::FUN_142752fb0(VisitContext* context)
{
    uint32_t remaining = count;
    if (remaining)
    {
        Node** child = children;
        Node** value = values;
        do
        {
            if (*child)
            {
                int result = (*child)->FUN_142752fb0(context);
                if (result != 1)
                    return result;
            }
            (*context->bindings)->callbacks[19]->Visit(*value);
            ++child;
            ++value;
        } while (--remaining);
        int result = *child ? (*child)->FUN_142752fb0(context) : 1;
        return result;
    }
    return 1;
}
}   // namespace f4m_142752fb0
