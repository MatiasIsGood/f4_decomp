// src/f4staging/f4blk_140c00000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x140c04000
namespace f4m_140c04000 {
extern uint64_t DAT_145a69250;
extern uint64_t DAT_145a69258;
extern uint32_t DAT_145a69260;
extern const char DAT_142bd23c0;

void FUN_142936bcc(const char* name);

uint64_t* FUN_140c04000()
{
    if ((DAT_145a69260 & 1) == 0)
    {
        DAT_145a69260 |= 1;
        DAT_145a69250 = 0;
        *(uint32_t*)&DAT_145a69250 = 0;
        DAT_145a69258 = 0;
        FUN_142936bcc(&DAT_142bd23c0);
    }
    return &DAT_145a69250;
}
}   // namespace f4m_140c04000

// @f4 0x140c04050
namespace f4m_140c04050 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_140c04050(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[0x48 / 8](obj, 0x6b, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_140c04050

// @f4 0x140c04260
namespace f4m_140c04260 {
struct ObjectWithValue28 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  void *unk20;
  uint32_t value28;
};

// src: reasoned name: reads the 32-bit value at offset 0x28.
uint32_t ReadValue28(const ObjectWithValue28 *object) {
  return object->value28;
}
}   // namespace f4m_140c04260

// @f4 0x140c04270
namespace f4m_140c04270 {
extern "C" uint32_t FUN_140c47b10(void* self);
extern "C" void FUN_140c04b40(void* self, uint32_t index);

struct Cls_140c04270 {
    uint8_t unk00[0x18];
    void** unk18;
    uint8_t unk20[8];
    uint32_t unk28;
};

extern "C" void FUN_140c04270(Cls_140c04270* self, uint32_t index)
{
    void* item = self->unk18[index];
    if (self->unk28 == 1) {
        if (self->unk18 != nullptr) {
            self->unk28 = 0;
        }
    } else {
        uint32_t count = self->unk28 - index - 1;
        BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(&self->unk28);
        base->MoveItems(self->unk18, index, index + 1, count, 8);
        --self->unk28;
    }
    uint32_t r = FUN_140c47b10(item);
    FUN_140c04b40(self, r);
    if (item != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(item);
        reinterpret_cast<void(*)(void*, int)>(vtbl[0])(item, 1);
    }
}
}   // namespace f4m_140c04270

// @f4 0x140c04300
namespace f4m_140c04300 {
extern "C" int FUN_140c47b10(void* self);
extern "C" void FUN_140c04b40(void* self, int value);

struct Cls_140c04300 {
    uint8_t unk00[0x18];
    void** data;
    uint8_t unk20[8];
    uint32_t count;
};

extern "C" void FUN_140c04300(Cls_140c04300* self)
{
    uint32_t i = 0;
    if (self->count > 0) {
        do {
            void* item = self->data[i];
            int v = FUN_140c47b10(item);
            FUN_140c04b40(self, v);
            if (item != nullptr) {
                void** vtbl = *reinterpret_cast<void***>(item);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(item, 1);
            }
            ++i;
        } while (i < self->count);
    }
    if (self->data != nullptr) {
        self->count = 0;
    }
}
}   // namespace f4m_140c04300

// @f4 0x140c04380
namespace f4m_140c04380 {
struct Task_140c04380 {
    virtual void unk00();
    virtual void unk08();
    uint8_t field08[4];
    uint8_t pending;
};

struct TaskQueue_140c04380 {
    uint64_t unk00;
    uint32_t field08;
    uint8_t pending;
    uint8_t unk0d[3];
    uint64_t unk10;
    Task_140c04380** tasks;
    uint64_t unk20;
    uint32_t count;
};

void FUN_140c04380(TaskQueue_140c04380* queue)
{
    queue->pending = 0;
    for (uint32_t i = 0; i < queue->count; ++i)
    {
        Task_140c04380* task = queue->tasks[i];
        if (task->pending != 0)
            task->unk08();
    }
}
}   // namespace f4m_140c04380

// @f4 0x140c043d0
namespace f4m_140c043d0 {
struct Source_140c043d0 {
    uint8_t unk00[0x18];
    void** items;
    uint8_t unk20[8];
    uint32_t count;
};

struct Unknown_140c043d0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* out);
};

void FUN_141489d80(void* out, uint32_t index);
void* FUN_141489a10(void* out, void* out2);
void* FUN_14148b470(void* array, uint32_t index);
void FUN_14148aae0(void* array, void* value);
void FUN_14148a8b0(void* out);

void FUN_140c043d0(Source_140c043d0* source, void* output)
{
    char parsed[0x28];
    char other[0x28];

    for (uint32_t i = 0; i < source->count; ++i)
    {
        FUN_141489d80(parsed, 0);

        Unknown_140c043d0* item = (Unknown_140c043d0*)source->items[i];
        item->unk10(parsed);

        void* value = FUN_141489a10(other, parsed);
        FUN_14148aae0(FUN_14148b470(output, i), value);
        FUN_14148a8b0(parsed);
    }
}
}   // namespace f4m_140c043d0

// @f4 0x140c04470
namespace f4m_140c04470 {
class BSByteBuffer {
public:
    void Write(const void* data, size_t count);
};

class BSBinarySerializer {
public:
    template <class T>
    void Write(T value)
    {
        buffer->Write(&value, sizeof(value));
    }

private:
    BSByteBuffer* buffer;
};

class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize(class JsonValue&) const;
    virtual void SerializeChanges(BSBinarySerializer& serializer, bool full);

    uint32_t GetId() const;
    bool IsDirtyToPipboy() const { return dirtyToPipboy; }

protected:
    uint32_t id;
    bool dirtyToGame;
    bool dirtyToPipboy;
    PipboyValue* parent;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    uint32_t size() const { return elements.size; }
    T& operator[](uint32_t index) { return static_cast<T*>(allocator.data)[index]; }

    void ClearAndRelease()
    {
        if (allocator.data) {
            allocator.Deallocate();
            elements.size = 0;
        }
    }

private:
    Allocator allocator;
    BSTArrayBase elements;
};

struct BSTSetKeyValuePolicy;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage> struct BSTScatterTableEntry;
template <class K, class V> struct BSTScatterTableEntry<K, V, BSTSetKeyValuePolicy> {
    K key;
    BSTScatterTableEntry* next;
};
template <class Entry> struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Allocator, unsigned MinimumBits> struct BSTScatterTableTraits;

template <class Traits> class BSTScatterTableKernel;
template <class K, class V, class Storage, class Hash, class Allocator, unsigned MinimumBits>
class BSTScatterTableKernel<BSTScatterTableTraits<K, V, Storage, Hash, Allocator, MinimumBits>> {
public:
    static void NoOpFunctor(const K& key, const V& value);

    bool Empty() const { return capacity - freeEntries == 0; }
    void Clear()
    {
        Entry* current = entries;
        if (current) {
            uint32_t remaining = capacity;
            while (remaining) {
                --remaining;
                if (current->next) {
                    NoOpFunctor(current->key, current->key);
                    current->next = nullptr;
                }
                ++current;
            }
        } else {
            capacity = 0;
        }
        freeEntries = capacity;
        freeIndex = capacity;
    }

private:
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeEntries;
    uint32_t freeIndex;
    Entry* chainEnd;
    uint64_t allocatorState;
    Entry* entries;
};

typedef BSTScatterTableEntry<uint32_t, uint32_t, BSTSetKeyValuePolicy> PipboyIdEntry;
typedef BSTScatterTableTraits<uint32_t, uint32_t, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<uint32_t>, BSTScatterTableHeapAllocator<PipboyIdEntry>, 8> PipboyIdSetTraits;

class PipboyArray : public PipboyValue {
public:
    virtual void SerializeChanges(BSBinarySerializer& serializer, bool full);

private:
    BSTArray<PipboyValue*> children;
    char arrayState[8];
    BSTScatterTableKernel<PipboyIdSetTraits> addedIds;
    BSTArray<uint32_t> removedIds;
    bool orderChanged;
};

// src: PC_PDB_2019 0x140c04470
void PipboyArray::SerializeChanges(BSBinarySerializer& serializer, bool full)
{
    for (uint32_t i = 0; i < children.size(); ++i) {
        if (full || children[i]->IsDirtyToPipboy())
            children[i]->SerializeChanges(serializer, full);
    }

    if (!addedIds.Empty() || removedIds.size() || full || orderChanged) {
        PipboyValue::SerializeChanges(serializer, full);
        serializer.Write(static_cast<uint16_t>(children.size()));
        for (uint32_t i = 0; i < children.size(); ++i)
            serializer.Write(children[i]->GetId());
        addedIds.Clear();
        removedIds.ClearAndRelease();
        orderChanged = false;
    } else {
        dirtyToPipboy = false;
    }
}
}   // namespace f4m_140c04470

// @f4 0x140c045c0
namespace f4m_140c045c0 {
namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint32_t value, uint32_t seed);
}

class PipboyArray;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, public BSTArrayBase {
    uint32_t AddUninitialized() {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return BSTArrayBase::AddUninitialized(allocator, this->capacity, sizeof(T));
    }

public:
    void PushBack(T value) {
        const uint32_t index = AddUninitialized();
        if (index != static_cast<uint32_t>(-1)) {
            new (static_cast<T*>(this->data) + index) T(value);
        }
    }
};

struct BSTSetKeyValuePolicy;

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static uint32_t Hash(Key key) {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry;

template <class Key>
struct BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> {
    Key key;
    BSTScatterTableEntry* next;
};

template <class Entry>
struct BSTScatterTableHeapAllocator;

template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int InitialCapacity>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
    friend class PipboyArray;
protected:
    typedef typename Traits::Entry Entry;

    uint32_t reserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* end;

public:
    Entry* HashToEntry(Entry* table, uint32_t hash) {
        return table + (static_cast<size_t>(capacity - 1) & hash);
    }

    Entry* GetNewEntry(Entry* table) {
        Entry* result = nullptr;
        if (const uint32_t available = freeCount) {
            const uint32_t mask = capacity - 1;
            do {
                freeOffset = (freeOffset - 1) & mask;
                Entry* slot = table + freeOffset;
                if (!slot->next) {
                    result = slot;
                }
            } while (!result);
            freeCount = available - 1;
        }
        return result;
    }
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    friend class PipboyArray;
    typedef typename Traits::Entry Entry;

    uint64_t allocatorState;
    Entry* entries;

    void Rehash();
};

template <class T, template <class> class Hash = BSTScatterTableDefaultHashPolicy>
class BSTSet
    : public BSTScatterTableBase<
          BSTScatterTableTraits<T, T, BSTSetKeyValuePolicy, Hash<T>,
                               BSTScatterTableHeapAllocator<BSTScatterTableEntry<T, T, BSTSetKeyValuePolicy>>, 8>> {};

class PipboyValue {
public:
    virtual ~PipboyValue();
    uint32_t GetId() const;

protected:
    void SetDirty();

private:
    uint32_t id;
    bool dirty;
    bool dirtyForSerialization;
    PipboyValue* parent;
};

class PipboyArray : public PipboyValue {
    BSTArray<PipboyValue*> elements;
    uint64_t reserved;
    BSTSet<uint32_t> addedElements;

    void AddElement(PipboyValue* value);
};

// src: shared symbol map
void PipboyArray::AddElement(PipboyValue* value) {
    elements.PushBack(value);
    typedef BSTSet<uint32_t>::Entry Entry;

    const uint32_t key = value->GetId();
    const size_t hash = BSTScatterTableDefaultHashPolicy<uint32_t>::Hash(key);
    BSTSet<uint32_t>& ids = addedElements;
    for (;;) {
        if (Entry* const table = ids.entries) {
            const uint32_t mask = ids.capacity - 1;
            Entry* const bucket = table + (mask & hash);
            if (!bucket->next) {
                Entry* const end = ids.end;
                bucket->key = key;
                bucket->next = end;
                --ids.freeCount;
                break;
            }

            Entry* entry = bucket;
            do {
                if (entry->key == key) {
                    goto done;
                }
                entry = entry->next;
            } while (entry != ids.end);

            if (Entry* freeEntry = ids.GetNewEntry(table)) {
                const uint32_t bucketHash = BSTScatterTableDefaultHashPolicy<uint32_t>::Hash(bucket->key);
                Entry* home = ids.HashToEntry(table, bucketHash);
                if (bucket == home) {
                    Entry* const successor = bucket->next;
                    freeEntry->key = key;
                    freeEntry->next = successor;
                    bucket->next = freeEntry;
                } else {
                    while (home->next != bucket) {
                        home = home->next;
                    }
                    memcpy_s(freeEntry, sizeof(Entry), bucket, sizeof(Entry));
                    home->next = freeEntry;
                    bucket->next = ids.end;
                    bucket->key = key;
                }
                break;
            }
        }
        ids.Rehash();
    }
done:
    return SetDirty();
}
}   // namespace f4m_140c045c0

// @f4 0x140c04780
namespace f4m_140c04780 {
// PipboyArray::InsertElement (0x140c04780): inserts a value into the array at an index, records its id as added,
// and marks the array dirty.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void Insert(uint32_t auiIndex, const T& arItem)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(this);
        if (InsertUninitialized(kFunctor, data, capacity, auiIndex, sizeof(T)))
        {
            T* pItem = &static_cast<T*>(data)[auiIndex];
            if (pItem)
                *pItem = arItem;
        }
    }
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

struct BSTSetKeyValuePolicy
{
};

template <class Key>
struct BSTSetEntry
{
    Key kKey;
    BSTSetEntry* pNext;
};

// The scatter table of a BSTSet.
template <class Key>
class BSTSetTable
{
public:
    typedef BSTSetEntry<Key> entry_type;

    void FUN_1400b3e50();   // Rehash

    // Adds the key unless it is already there; false if it was.
    __forceinline bool Insert(const Key& kKey)
    {
        unsigned int uiHash = BSTScatterTableDefaultHashPolicy<Key>()(kKey);
        entry_type* pFree = 0;
        for (;;)
        {
            entry_type* pTable = pEntries;
            if (pTable)
            {
                const unsigned int uiMask = uiCapacity - 1;
                entry_type* pBucket = &pTable[uiHash & (uiCapacity - 1)];
                if (!pBucket->pNext)
                {
                    pBucket->pNext = pSentinel;
                    pBucket->kKey = kKey;
                    --uiFree;
                    return true;
                }
                entry_type* pEntry = pBucket;
                do
                {
                    if (pEntry->kKey == kKey)
                        return false;
                    pEntry = pEntry->pNext;
                } while (pEntry != pSentinel);

                const unsigned int uiFreeCount = uiFree;
                if (uiFreeCount)
                {
                    do
                    {
                        uiGood = (uiGood - 1) & uiMask;
                        entry_type* pCandidate = &pTable[uiGood];
                        if (!pCandidate->pNext)
                            pFree = pCandidate;
                    } while (!pFree);
                    uiFree = uiFreeCount - 1;

                    entry_type* pHome = &pTable[BSTScatterTableDefaultHashPolicy<Key>()(pBucket->kKey) & (uiCapacity - 1)];
                    if (pBucket == pHome)
                    {
                        pFree->pNext = pBucket->pNext;
                        pFree->kKey = kKey;
                        pBucket->pNext = pFree;
                    }
                    else
                    {
                        entry_type* pPrev = pHome;
                        while (pPrev->pNext != pBucket)
                            pPrev = pPrev->pNext;
                        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
                        pPrev->pNext = pFree;
                        pBucket->pNext = pSentinel;
                        pBucket->kKey = kKey;
                    }
                    return true;
                }
            }
            FUN_1400b3e50();
        }
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;    // 04
    unsigned int uiFree;        // 08
    unsigned int uiGood;        // 0c
    entry_type* pSentinel;      // 10
    unsigned __int64 uiAllocatorPad;    // 18
    entry_type* pEntries;       // 20
};

template <class Key, template <class> class HashPolicy>
class BSTSet : public HashPolicy<Key>, public BSTSetKeyValuePolicy, public BSTSetTable<Key>
{
};

class PipboyValue
{
public:
    virtual ~PipboyValue();

    unsigned int GetId() const;

protected:
    void SetDirty();

public:
    unsigned int uiId;              // 08
    bool IsDirtyToGame;             // 0c
    bool IsDirtyToCompanion;        // 0d
    PipboyValue* pParentValue;      // 10
};

class PipboyArray : public PipboyValue
{
private:
    void InsertElement(PipboyValue* apElement, int aiIndex);

public:
    BSTArray<PipboyValue*> Elements;                                        // 18
    BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> AddedElementsIds; // 30
    BSTArray<unsigned int> RemovedElementIds;                               // 60
    bool bNewlyCreated;                                                     // 78
};

// src: PC_PDB_2019 0x140c04780
void PipboyArray::InsertElement(PipboyValue* apElement, int aiIndex)
{
    Elements.Insert(aiIndex, apElement);
    AddedElementsIds.Insert(apElement->GetId());
    SetDirty();
}
}   // namespace f4m_140c04780

// @f4 0x140c04950
namespace f4m_140c04950 {
// PipboyArray::SetElement (0x140c04950): replaces the value at an index: the old value is recorded as removed and
// deleted, the new one is stored and recorded as added, and the array is marked dirty.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }

    void RemoveAt(uint32_t auiIndex)
    {
        if (size == 1)
        {
            if (data)
                size = 0;
        }
        else
        {
            MoveItems(data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }

    void Insert(uint32_t auiIndex, const T& arItem)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(this);
        if (InsertUninitialized(kFunctor, data, capacity, auiIndex, sizeof(T)))
        {
            T* pItem = &static_cast<T*>(data)[auiIndex];
            if (pItem)
                *pItem = arItem;
        }
    }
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

struct BSTSetKeyValuePolicy
{
};

template <class Key>
struct BSTSetEntry
{
    Key kKey;
    BSTSetEntry* pNext;
};

// The scatter table of a BSTSet.
template <class Key>
class BSTSetTable
{
public:
    typedef BSTSetEntry<Key> entry_type;

    void FUN_1400b3e50();   // Rehash

    // Adds the key unless it is already there; false if it was.
    __forceinline bool Insert(const Key& kKey)
    {
        unsigned int uiHash = BSTScatterTableDefaultHashPolicy<Key>()(kKey);
        entry_type* pFree = 0;
        for (;;)
        {
            entry_type* pTable = pEntries;
            if (pTable)
            {
                const unsigned int uiMask = uiCapacity - 1;
                entry_type* pBucket = &pTable[uiHash & (uiCapacity - 1)];
                if (!pBucket->pNext)
                {
                    pBucket->pNext = pSentinel;
                    pBucket->kKey = kKey;
                    --uiFree;
                    return true;
                }
                entry_type* pEntry = pBucket;
                do
                {
                    if (pEntry->kKey == kKey)
                        return false;
                    pEntry = pEntry->pNext;
                } while (pEntry != pSentinel);

                const unsigned int uiFreeCount = uiFree;
                if (uiFreeCount)
                {
                    do
                    {
                        uiGood = (uiGood - 1) & uiMask;
                        entry_type* pCandidate = &pTable[uiGood];
                        if (!pCandidate->pNext)
                            pFree = pCandidate;
                    } while (!pFree);
                    uiFree = uiFreeCount - 1;

                    entry_type* pHome = &pTable[BSTScatterTableDefaultHashPolicy<Key>()(pBucket->kKey) & (uiCapacity - 1)];
                    if (pBucket == pHome)
                    {
                        pFree->pNext = pBucket->pNext;
                        pFree->kKey = kKey;
                        pBucket->pNext = pFree;
                    }
                    else
                    {
                        entry_type* pPrev = pHome;
                        while (pPrev->pNext != pBucket)
                            pPrev = pPrev->pNext;
                        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
                        pPrev->pNext = pFree;
                        pBucket->pNext = pSentinel;
                        pBucket->kKey = kKey;
                    }
                    return true;
                }
            }
            FUN_1400b3e50();
        }
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;    // 04
    unsigned int uiFree;        // 08
    unsigned int uiGood;        // 0c
    entry_type* pSentinel;      // 10
    unsigned __int64 uiAllocatorPad;    // 18
    entry_type* pEntries;       // 20
};

template <class Key, template <class> class HashPolicy>
class BSTSet : public HashPolicy<Key>, public BSTSetKeyValuePolicy, public BSTSetTable<Key>
{
};

class PipboyValue
{
public:
    virtual ~PipboyValue();

    unsigned int GetId() const;

protected:
    void SetDirty();

public:
    unsigned int uiId;              // 08
    bool IsDirtyToGame;             // 0c
    bool IsDirtyToCompanion;        // 0d
    PipboyValue* pParentValue;      // 10
};

class PipboyArray : public PipboyValue
{
private:
    void SetElement(unsigned int aiIndex, PipboyValue* apElement);
    void RecordRemovedElement(unsigned int auiId);

public:
    BSTArray<PipboyValue*> Elements;                                        // 18
    BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> AddedElementsIds; // 30
    BSTArray<unsigned int> RemovedElementIds;                               // 60
    bool bNewlyCreated;                                                     // 78
};

// src: PC_PDB_2019 0x140c04950
void PipboyArray::SetElement(unsigned int aiIndex, PipboyValue* apElement)
{
    PipboyValue* pOldElement = Elements[aiIndex];
    Elements.RemoveAt(aiIndex);
    RecordRemovedElement(pOldElement->GetId());
    delete pOldElement;
    Elements[aiIndex] = apElement;
    AddedElementsIds.Insert(apElement->GetId());
    SetDirty();
}
}   // namespace f4m_140c04950

// @f4 0x140c04b40
namespace f4m_140c04b40 {
namespace BSCRC32 {
void GenerateCRC(unsigned& crc, unsigned value, unsigned seed);
}

class PipboyValue {
public:
    virtual ~PipboyValue();

protected:
    void SetDirty();

private:
    unsigned uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

template <class Key>
struct BSTSet {
    struct Entry {
        Key id;
        Entry* next;
    };

    uintptr_t traitsState;
    unsigned reserved;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    Entry* sentinel;
    uintptr_t allocatorState;
    Entry* entries;

    Entry* GetBucket(unsigned crc) const
    {
        Entry* buckets = entries;
        return buckets ? buckets + (crc & (capacity - 1)) : nullptr;
    }

    bool Contains(Entry* entry, Key id) const
    {
        if (entry && entry->next) {
            do {
                if (entry->id == id)
                    return true;
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return false;
    }
};

template <class T>
class BSTArray {
    BSTArrayHeapAllocator storage;
    BSTArrayBase array;

public:
    void PushBack(const T& value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&storage);
        unsigned index = array.AddUninitialized(allocator, storage.capacity, sizeof(T));
        if (index != static_cast<unsigned>(-1))
            new (static_cast<T*>(storage.data) + index) T(value);
    }
};

class PipboyArray : public PipboyValue {
    void RecordRemovedElement(unsigned id);

    BSTArray<PipboyValue*> Elements;
    BSTSet<unsigned> AddedElementsIds;
    BSTArray<unsigned> RemovedElementIds;
    bool bNewlyCreated;
};

// src: PC_PDB_2019 0x140c04b40
void PipboyArray::RecordRemovedElement(unsigned id)
{
    {
        BSTSet<unsigned>& addedIds = AddedElementsIds;
        unsigned crc;
        BSCRC32::GenerateCRC(crc, id, 0);
        BSTSet<unsigned>::Entry* entry;
        if (addedIds.entries && addedIds.Contains(entry = addedIds.GetBucket(crc), id)) {
            BSCRC32::GenerateCRC(crc, id, 0);
            if (addedIds.entries) {
                entry = addedIds.GetBucket(crc);
                if (entry->next) {
                    decltype(entry) previous = nullptr;
                    do {
                        if (entry->id == id) {
                            auto next = entry->next;
                            if (next == addedIds.sentinel) {
                                if (previous)
                                    previous->next = addedIds.sentinel;
                                entry->next = nullptr;
                                ++addedIds.freeCount;
                                break;
                            }

                            entry->next = nullptr;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                            next->next = nullptr;
                            ++addedIds.freeCount;
                            break;
                        }
                        previous = entry;
                        entry = entry->next;
                    } while (entry != addedIds.sentinel);
                }
            }
        } else {
            RemovedElementIds.PushBack(id);
        }
    }

    SetDirty();
}
}   // namespace f4m_140c04b40

// @f4 0x140c04cb0
namespace f4m_140c04cb0 {
void FUN_141b0a730(void* target, void* argument, uint32_t mode);

// src: reasoned name (passes the object held at offset 0 and its argument to FUN_141b0a730 with mode 2, then answers 2).
uint32_t FUN_140c04cb0(void** holder, void* argument)
{
    FUN_141b0a730(*holder, argument, 2);
    return 2;
}
}   // namespace f4m_140c04cb0

// @f4 0x140c04cd0
namespace f4m_140c04cd0 {
void FUN_141b0a730(void* target, void* argument, uint32_t mode);

// src: reasoned name (passes the object held at offset 0 and its argument to FUN_141b0a730 with mode 4, then answers 4).
uint32_t FUN_140c04cd0(void** holder, void* argument)
{
    FUN_141b0a730(*holder, argument, 4);
    return 4;
}
}   // namespace f4m_140c04cd0

// @f4 0x140c04cf0
namespace f4m_140c04cf0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140c04cf0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140c04cf0

// @f4 0x140c04d10
namespace f4m_140c04d10 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_140c04d10(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_140c04d10

// @f4 0x140c04d50
namespace f4m_140c04d50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class PipboyArray;

void FUN_140c041d0(PipboyArray* object);  // PipboyArray's destructor

// src: RTTI (slot 0 of PipboyArray's vtable, .?AVPipboyArray@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyArray* object, unsigned int flags)
{
    FUN_140c041d0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c04d50

// @f4 0x140c04db0
namespace f4m_140c04db0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140c04db0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140c04db0

// @f4 0x140c04e10
namespace f4m_140c04e10 {
struct PipboyValue;  // PipboyValue

// BSTArray<PipboyValue*, BSTArrayHeapAllocator>
struct PipboyValuePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t PipboyValuePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(PipboyValue*));
}
}   // namespace f4m_140c04e10

// @f4 0x140c04e50
namespace f4m_140c04e50 {
struct PipboyValue;  // PipboyValue

// BSTArray<PipboyValue*, BSTArrayHeapAllocator>
struct PipboyValuePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void PipboyValuePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140c04e50

// @f4 0x140c04e90
namespace f4m_140c04e90 {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0C;
};

void FUN_140c04e90(UnkObject* self) {
    self->unk0C = 0;
}
}   // namespace f4m_140c04e90

// @f4 0x140c04ea0
namespace f4m_140c04ea0 {
// Does nothing (an empty override or callback).
void FUN_140c04ea0()
{
}
}   // namespace f4m_140c04ea0

// @f4 0x140c04eb0
namespace f4m_140c04eb0 {
// Returns the constant byte value.
uint8_t FUN_140c04eb0()
{
    return 7;
}
}   // namespace f4m_140c04eb0

// @f4 0x140c04ec0
namespace f4m_140c04ec0 {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool FUN_140c04ec0(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = FUN_141b10e10(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace f4m_140c04ec0

// @f4 0x140c04f30
namespace f4m_140c04f30 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140c04f30(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_140c04f30(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_140c04f30

// @f4 0x140c04f70
namespace f4m_140c04f70 {
struct PipboyValue;  // PipboyValue

// BSTArray<PipboyValue*, BSTArrayHeapAllocator>
struct PipboyValuePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void PipboyValuePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(PipboyValue*));
}
}   // namespace f4m_140c04f70

// @f4 0x140c04fb0
namespace f4m_140c04fb0 {
void FUN_140c04fb0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140c04fb0
