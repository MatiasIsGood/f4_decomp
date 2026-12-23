// src/f4staging/f4blk_142800000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "NiRefObject.h"
#include <string.h>
#include <new>

// @f4 0x14280b0e0
namespace f4m_14280b0e0 {
struct CreationCallbackVisitor
{
};

struct ScatterValue14280b0e0
{
    void (__cdecl *First)(void*, bool);
    void* Second;
};

struct ScatterEntry14280b0e0
{
    unsigned int key;
    ScatterValue14280b0e0 value;
    ScatterEntry14280b0e0* pNext;
};

struct ScatterTable14280b0e0
{
    uint8_t pad00[4];
    uint32_t uiSize;
    uint8_t pad08[0x18];
    ScatterEntry14280b0e0* pTable;
};

// src: PC_PDB_2019 0x14280b0e0
void FUN_14280b0e0(const ScatterTable14280b0e0* table,
                   const CreationCallbackVisitor& aFunctor)
{
    (void)aFunctor;
    ScatterEntry14280b0e0* pTable = table->pTable;
    ScatterEntry14280b0e0* end = nullptr;
    ScatterEntry14280b0e0* current = nullptr;
    ScatterEntry14280b0e0* scanEnd = nullptr;
    if (pTable != nullptr)
    {
        current = table->pTable;
        scanEnd = pTable + table->uiSize;
        while (current < scanEnd ? current->pNext == nullptr : false)
            ++current;
    }
    if (table->pTable != nullptr)
        end = pTable + table->uiSize;
    else
        end = nullptr;
    while (current != end)
    {
        ScatterValue14280b0e0 value = current->value;
        value.First(value.Second, true);
        do
        {
            ++current;
        } while (current < scanEnd && current->pNext == nullptr);
    }
}
}   // namespace f4m_14280b0e0

// @f4 0x14280b180
namespace f4m_14280b180 {
struct ScatterEntry {
    void* key;
    void (*invoke)(void*, bool);
    void* context;
    uint64_t occupied;
};

struct ScatterTable {
    uint8_t pad00[4];
    uint32_t count;
    uint8_t pad08[0x18];
    ScatterEntry* entries;
};

struct HashEntry {
    uint64_t key;
    HashEntry* next;
};

extern HashEntry* DAT_1438c7988;
extern uint32_t DAT_1438c796c;
extern HashEntry* DAT_1438c7978;

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScanFunctor {};

void FUN_14280b180(const ScatterTable* table, const ScanFunctor& aFunctor)
{
    ScatterEntry* cur = 0;
    ScatterEntry* limit = 0;
    if (table->entries) {
        const uint32_t count = table->count;
        cur = table->entries;
        limit = cur + count;
        while (true) {
            if (cur >= limit) {
                // reached the end
            } else if (cur->occupied != 0) {
                break;
            }
            if (cur >= limit)
                break;
            ++cur;
        }
    }
    ScatterEntry* end = table->entries ? table->entries + table->count : 0;

    while (cur != end) {
        const uint64_t key = (uint64_t)cur->key;
        void (*const invoke)(void*, bool) = cur->invoke;
        void* const context = cur->context;

        uint32_t hash;
        FUN_141b10830(&hash, key, 0);

        HashEntry* found = 0;
        if (DAT_1438c7988) {
            HashEntry* entry = (HashEntry*)((uint8_t*)DAT_1438c7988
                + ((uint64_t)(hash & (DAT_1438c796c - 1)) << 4));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != DAT_1438c7978);
            }
        }
        invoke(context, found != 0);

        do {
            ++cur;
        } while (cur < limit && cur->occupied == 0);
    }
}
}   // namespace f4m_14280b180

// @f4 0x14280b290
namespace f4m_14280b290 {
typedef struct {
    unsigned int key;
    unsigned int unk04;
    void* next;
} GlobalEntry_14280b290;

typedef struct {
    unsigned int key;
    unsigned int unk04;
    void (*callback)(void* context, bool found);
    void* context;
    void* unk18;
} Listener_14280b290;

typedef struct {
    unsigned int unk00;
    unsigned int count;
    unsigned char unk08[0x18];
    Listener_14280b290* slots;
} Table_14280b290;

extern unsigned int DAT_1438c793c;
extern GlobalEntry_14280b290* DAT_1438c7948;
extern GlobalEntry_14280b290* DAT_1438c7958;

namespace BSCRC32 { void GenerateCRC(unsigned int& hash, unsigned int key, unsigned int seed); }

static inline GlobalEntry_14280b290* Find_14280b290(unsigned int key)
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    GlobalEntry_14280b290* found = 0;
    GlobalEntry_14280b290* base = DAT_1438c7958;
    if (base) {
        unsigned int count = DAT_1438c793c;
        GlobalEntry_14280b290* entry = &base[hash & (count - 1)];
        if (entry && entry->next) {
            GlobalEntry_14280b290* sentinel = DAT_1438c7948;
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = (GlobalEntry_14280b290*)entry->next;
                if (!entry)
                    break;
            } while (entry != sentinel);
        }
    }
    return found;
}

// src: PC_PDB_2019 0x14280b290
void ForEachImpl_14280b290(Table_14280b290* table)
{
    Listener_14280b290* slot = 0;
    Listener_14280b290* scanEnd = 0;
    if (table->slots) {
        slot = table->slots;
        unsigned int count = table->count;
        scanEnd = slot + count;
        bool done = false;
        do {
            if (slot >= scanEnd) { done = true; break; }
            if (slot->unk18 != 0) { done = true; break; }
            ++slot;
        } while (!done);
    }

    Listener_14280b290* end = table->slots ? (table->slots + table->count) : 0;

    if (slot == end)
        return;

    do {
        unsigned int key = slot->key;
        void (*callback)(void*, bool) = slot->callback;
        void* context = slot->context;

        callback(context, Find_14280b290(key) != 0);

        do {
            ++slot;
        } while (slot < scanEnd && slot->unk18 == 0);
    } while (slot != end);
}
}   // namespace f4m_14280b290

// @f4 0x14280b3a0
namespace f4m_14280b3a0 {
struct LambdaF17fd0875af3c42c353a9ba7efa7c71b
{
};

struct ScatterValue14280b3a0
{
    void (__cdecl *First)(void*, bool);
    void* Second;
};

struct ScatterEntry14280b3a0
{
    void* key;
    ScatterValue14280b3a0 value;
    ScatterEntry14280b3a0* pNext;
};

struct ScatterTable14280b3a0
{
    uint8_t pad00[4];
    uint32_t uiSize;
    uint8_t pad08[0x18];
    ScatterEntry14280b3a0* pTable;
};

// src: PC_PDB_2019 0x14280b3a0
void FUN_14280b3a0(const ScatterTable14280b3a0* table,
                   const LambdaF17fd0875af3c42c353a9ba7efa7c71b& aFunctor)
{
    (void)aFunctor;
    ScatterEntry14280b3a0* pTable = table->pTable;
    ScatterEntry14280b3a0* end = nullptr;
    ScatterEntry14280b3a0* current = nullptr;
    ScatterEntry14280b3a0* scanEnd = nullptr;
    if (pTable != nullptr)
    {
        current = table->pTable;
        scanEnd = pTable + table->uiSize;
        while (current < scanEnd ? current->pNext == nullptr : false)
            ++current;
    }
    if (table->pTable != nullptr)
        end = pTable + table->uiSize;
    else
        end = nullptr;
    while (current != end)
    {
        ScatterValue14280b3a0 value = current->value;
        value.First(value.Second, true);
        do
        {
            ++current;
        } while (current < scanEnd && current->pNext == nullptr);
    }
}
}   // namespace f4m_14280b3a0

// @f4 0x14280b550
namespace f4m_14280b550 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_14280b550(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 24) != nullptr) {
                fn(table, table + 8);
                *reinterpret_cast<void**>(table + 24) = nullptr;
            }
            table += 32;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace f4m_14280b550

// @f4 0x14280b610
namespace f4m_14280b610 {
// FUN_14280b610: empties a scatter table with pointer keys and 16-byte values: every entry in use is handed (key and
// value) to the given function and marked free; when asked, the entry block goes back
// to the heap and the table is left without entries and capacity (a table without entries just loses its capacity);
// the free count and the free index then take the capacity. The table is a private stand-in of BSTScatterTable
// (CommonLibF4 BSTHashMap.h) with field names in own words; MemoryManager::Deallocate is bound by name.

extern MemoryManager DAT_1438cc980;   // the main heap
extern int32_t DAT_1438cce00;         // its initialization state
void FUN_141b0f450(MemoryManager* heap, int32_t* state);   // initializes the heap

inline void FreeMemory(void* pointer)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(pointer, false);
}

class ScatterTable
{
public:
    struct Value
    {
        uint8_t unknown000[0x10];
    };

    struct Entry
    {
        void* key;
        Value value;
        Entry* next;
    };

    typedef void (*Visit)(void* const& key, const Value& value);

    void FUN_14280b610(Visit visit, bool freeMemory);

    uint8_t unknown000[0x4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    uint8_t unknown010[0x10];
    Entry* entries;
};

void ScatterTable::FUN_14280b610(Visit visit, bool freeMemory)
{
    if (entries)
    {
        Entry* entry = entries;
        uint32_t count = capacity;
        while (count--)
        {
            if (entry->next)
            {
                visit(entry->key, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (freeMemory)
        {
            FreeMemory(entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeIndex = capacity;
}
}   // namespace f4m_14280b610

// @f4 0x14280ba10
namespace f4m_14280ba10 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiSeed);
}

class NiAVObject : public NiRefObject
{
};

// src: PC_PDB_2019 (NiPointer<T>: the Gamebryo intrusive smart pointer)
template <class T>
class NiPointer
{
public:
    // Q14: the initializer's store is repeated after the count, as in the game's copies (verified form of 0x14075fae0)
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        T* pObject = arOther.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& ptr)
    {
        return operator=(ptr.m_pObject);
    }

    T* m_pObject;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : key(akKey), value(akValue), pNext(apNext) {}

    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, 0);
        return uiHash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler = pCurrent->value;
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<unsigned int, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage> >, 8>
    NodeMapTraits_t;
typedef BSTScatterTableKernel<NodeMapTraits_t> NodeMapKernel_t;

// src: PC_PDB_2019 0x14280ba10
template bool NodeMapKernel_t::SetAt<NiPointer<NiAVObject> >(
    NodeMapKernel_t::Entry* apTable, unsigned int auiHashValue, const NodeMapKernel_t::Key& aKey, const NodeMapKernel_t::Value& aValue,
    NiPointer<NiAVObject>& arPreviousValueHandler);
}   // namespace f4m_14280ba10

// @f4 0x14280bc00
namespace f4m_14280bc00 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_14280b6d0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_14280d2d0(Object* object);

// Retries an operation until it succeeds.
void FUN_14280bc00(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_14280b6d0(object, object->field_20, value, id, arg, extra))
        FUN_14280d2d0(object);
}
}   // namespace f4m_14280bc00

// @f4 0x14280bc90
namespace f4m_14280bc90 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_14280d3e0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14280b870(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14280bc90(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14280b870(table, table->entries, keyHash, key, value, extra)) {
        FUN_14280d3e0(table);
    }
}
}   // namespace f4m_14280bc90

// @f4 0x14280bd20
namespace f4m_14280bd20 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_14280ba10(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_141ae6ed0(Object* object);

// Retries an operation until it succeeds.
void FUN_14280bd20(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_14280ba10(object, object->field_20, value, id, arg, extra))
        FUN_141ae6ed0(object);
}
}   // namespace f4m_14280bd20

// @f4 0x14280bdd0
namespace f4m_14280bdd0 {
void FUN_14280bf90(void* apThis);

void* FUN_14280bdd0(void* apThis)
{
	FUN_14280bf90(apThis);
	return apThis;
}
}   // namespace f4m_14280bdd0

// @f4 0x14280be30
namespace f4m_14280be30 {
void FUN_14280bf90(void*);

void* FUN_14280be30(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_14280bf90(ptr);
    return apArg1;
}
}   // namespace f4m_14280be30

// @f4 0x14280be90
namespace f4m_14280be90 {
void FUN_14280bf90(void*);

void* FUN_14280be90(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_14280bf90(ptr);
    return apArg1;
}
}   // namespace f4m_14280be90

// @f4 0x14280bed0
namespace f4m_14280bed0 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_14280bed0(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_14280bed0

// @f4 0x14280bf30
namespace f4m_14280bf30 {
void FUN_14280bf90();

void *FUN_14280bf30(void *object) {
  FUN_14280bf90();
  return object;
}
}   // namespace f4m_14280bf30

// @f4 0x14280bf90
namespace f4m_14280bf90 {
extern char DAT_143841bb8;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* manager, void* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* FUN_14280bf90(Table* table, uint32_t requested)
{
    uint32_t capacity;
    if (requested != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < requested) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &DAT_143841bb8;
    Entry* entries;
    if (requested != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<Entry*>(FUN_141b0efd0(&DAT_1438cc980, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (requested != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace f4m_14280bf90
