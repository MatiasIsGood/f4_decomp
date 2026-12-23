// src/f4staging/f4blk_140c30000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140c3a120
namespace f4m_140c3a120 {
// FUN_140c3a120: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void FUN_140c3a120(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void FUN_141b138c0(SlotPool* pool, SlotBlock* block);

void SlotPool::FUN_140c3a120(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            FUN_141b138c0(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_140c3a120

// @f4 0x140c3a290
namespace f4m_140c3a290 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& aCRC, const void* __restrict apData, unsigned int auiSize, unsigned int auiSeed);
}  // namespace BSCRC32

class TESQuest;
class BGSInstancedQuestObjective;

template <class T, class Allocator>
class BSTArray;

template <class T1, class T2>
struct BSTTuple {
    bool operator==(const BSTTuple& arOther) const { return first == arOther.first && second == arOther.second; }

    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage {
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

// Hashes the key's bytes with BSCRC32.
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const Key& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, &aKey, sizeof(Key), 0);
        return uiHash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    void* pUnknown00;
    Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int MinSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hasher;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

protected:
    bool GetAtImpl(const key_type& aKey, mapped_type& aValue) const;

    __forceinline entry_type* Find(const key_type& aKey) const
    {
        const unsigned int uiHash = typename Traits::hasher()(aKey);
        entry_type* pFound = nullptr;
        if (Allocator.pEntries) {
            entry_type* pEntry = &Allocator.pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == aKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    unsigned int uiUnknown00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pSentinel;
    typename Traits::allocator_type Allocator;
};

typedef BSTTuple<TESQuest*, unsigned __int64> QuestKey;
typedef BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>* QuestObjectives;
typedef BSTScatterTableTraits<QuestKey, QuestObjectives, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<QuestKey>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<QuestKey, QuestObjectives, BSTScatterTableDefaultKVStorage> >,
                              8>
    QuestObjectiveTraits;

// src: PC_PDB_2019 0x140c3a290
template <>
bool BSTScatterTableBase<QuestObjectiveTraits>::GetAtImpl(const key_type& aKey, mapped_type& aValue) const
{
    entry_type* pFound = Find(aKey);
    const bool bFound = pFound != nullptr;
    if (bFound)
        aValue = pFound->value;
    return bFound;
}
}   // namespace f4m_140c3a290

// @f4 0x140c3a340
namespace f4m_140c3a340 {
struct Entry {
    uint64_t u0, u8, u10;
    Entry* next;
};
struct Table {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
};
Entry* FUN_140c3a340(Table* t, Entry* entries) {
    Entry* found = 0;
    if (t->freeCount) {
        uint32_t mask = t->cap - 1;
        do {
            t->cursor = (t->cursor - 1) & mask;
            Entry* e = &entries[t->cursor];
            if (!e->next) {
                found = e;
            }
        } while (!found);
        t->freeCount--;
    }
    return found;
}
}   // namespace f4m_140c3a340

// @f4 0x140c3a390
namespace f4m_140c3a390 {
// FUN_140c3a390: the first entry in [a_begin, a_end) whose pointer at +0x18 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_140c3a390 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_140c3a390(const Entry_140c3a390* a_it, const Entry_140c3a390* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_140c3a390* FUN_140c3a390(Entry_140c3a390* a_begin, Entry_140c3a390* a_end)
{
    while (IsEmpty_140c3a390(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_140c3a390

// @f4 0x140c3a3b0
namespace f4m_140c3a3b0 {
// Type code reported by the fixed-string pipboy primitive value: the string
// kind is 6. The value is a compile-time constant, so no state is read.
unsigned char FUN_140c3a3b0()
{
    return 6;
}
}   // namespace f4m_140c3a3b0

// @f4 0x140c3a3c0
namespace f4m_140c3a3c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

unsigned int FUN_140c3a3c0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140c3a3c0

// @f4 0x140c3a3d0
namespace f4m_140c3a3d0 {
uint64_t FUN_141b10740(uint64_t, uint64_t, uint32_t, uint32_t);

uint32_t FUN_140c3a3d0(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    FUN_141b10740(reinterpret_cast<uintptr_t>(&outputValue1), arg2, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x10), 0);
    const uint32_t value2 = outputValue1;
    return value2;
}
}   // namespace f4m_140c3a3d0

// @f4 0x140c3a460
namespace f4m_140c3a460 {
// FUN_140c3a460: inserts a 16-byte element at a given index of an engine array.
// src: RTTI (?$BSTArrayAllocatorFunctor@VBSTArrayHeapAllocator@@@@6B@)

struct ArrayElement {
    void* first;
    void* second;
};

class ElementArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool FUN_140c3a460(ElementArray* array, uint32_t index, const ArrayElement& value)
{
    void* data = array->allocator.data;
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool inserted = FUN_141b10e10(&array->base, &functor, data, capacity, index, sizeof(ArrayElement));
    if (inserted) {
        ArrayElement* slot = static_cast<ArrayElement*>(array->allocator.data) + index;
        if (slot)
            *slot = value;
    }
    return inserted;
}
}   // namespace f4m_140c3a460

// @f4 0x140c3a4e0
namespace f4m_140c3a4e0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140c3a4e0(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_140c3a4e0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 16);
}
}   // namespace f4m_140c3a4e0

// @f4 0x140c3a520
namespace f4m_140c3a520 {
struct BGSInstancedQuestObjective;  // BGSInstancedQuestObjective

// BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>
struct BGSInstancedQuestObjectiveArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSInstancedQuestObjectiveArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BGSInstancedQuestObjective) */);
}
}   // namespace f4m_140c3a520

// @f4 0x140c3a550
namespace f4m_140c3a550 {
void FUN_140c47b80();

void FUN_140c3a550(void)
{
    FUN_140c47b80();
    return;
}
}   // namespace f4m_140c3a550

// @f4 0x140c3a560
namespace f4m_140c3a560 {
void* FUN_140c3a560(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_140c3a560

// @f4 0x140c3a570
namespace f4m_140c3a570 {
void* FUN_140c3a570(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_140c3a570

// @f4 0x140c3a580
namespace f4m_140c3a580 {
class NiAVObject {
public:
    bool FUN_140c3a580();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::FUN_140c3a580()
{
    return flags == 0;
}
}   // namespace f4m_140c3a580

// @f4 0x140c3a590
namespace f4m_140c3a590 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140c3a590(char* arg0)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0xC));
    uint32_t value2 = value1 - 4;
    bool value3 = value2 <= 1;
    return value3;
}
}   // namespace f4m_140c3a590

// @f4 0x140c3a5a0
namespace f4m_140c3a5a0 {
// Stand-in for the object this accessor reads its first field from.
struct PointerObject
{
    void *unk00;
};

void *FUN_140c3a5a0(PointerObject *self)
{
    return self->unk00;
}
}   // namespace f4m_140c3a5a0

// @f4 0x140c3a5b0
namespace f4m_140c3a5b0 {
// Stand-in for the object this accessor reads a counter from.
struct SizedObject
{
    void *unk00;
    void *unk08;
    void *unk10;
    void *unk18;
    void *unk20;
    void *unk28;
    void *unk30;
    int unk38;
};

int FUN_140c3a5b0(SizedObject *self)
{
    return self->unk38;
}
}   // namespace f4m_140c3a5b0

// @f4 0x140c3a5c0
namespace f4m_140c3a5c0 {
extern char DAT_143785ae0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140c3a5c0() const;
};

const void* BGSProcedureRangeExecState::FUN_140c3a5c0() const
{
    return &DAT_143785ae0;
}
}   // namespace f4m_140c3a5c0

// @f4 0x140c3a5d0
namespace f4m_140c3a5d0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b10740(unsigned int* hash, const void* data, unsigned int size, unsigned int seed);

struct Entry_FUN_140c3a5d0
{
    unsigned int key[4];
    void* value[1];
    Entry_FUN_140c3a5d0* next;
};

struct Table_FUN_140c3a5d0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140c3a5d0* entries;
};

void FUN_140c3aad0(Table_FUN_140c3a5d0* table, Entry_FUN_140c3a5d0* entries, unsigned int hash, Entry_FUN_140c3a5d0* source);

void FUN_140c3a5d0(Table_FUN_140c3a5d0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140c3a5d0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140c3a5d0* entries = (Entry_FUN_140c3a5d0*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140c3a5d0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_140c3a5d0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b10740(&hash, e->key, sizeof(e->key), 0);
                FUN_140c3aad0(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140c3a5d0

// @f4 0x140c3a6f0
namespace f4m_140c3a6f0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

void FUN_140c3a6f0(ArrayStorage* array, uint32_t first, uint32_t count)
{
    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140c3a6f0

// @f4 0x140c3a750
namespace f4m_140c3a750 {
void FUN_141b10740(uint32_t* hash, const void* key, uint32_t size, uint32_t seed);

struct Table {
    void FUN_140c387c0(void* buckets, uint32_t hash, const void* key, void** value);

    uint8_t unk00[0x20];
    void* buckets;
};

struct Registry {
    void FUN_140c3a750(const void* key, void* value);

    uint64_t unk00;
    Table table;
};

// Inserts value under the 16-byte key.
void Registry::FUN_140c3a750(const void* key, void* value) {
    Table* target = &table;
    uint32_t hash;
    FUN_141b10740(&hash, key, 0x10, 0);
    void* stored = value;
    target->FUN_140c387c0(target->buckets, hash, key, &stored);
}
}   // namespace f4m_140c3a750

// @f4 0x140c3a7b0
namespace f4m_140c3a7b0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_140c387c0(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_140c3a7b0(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_140c387c0(a, b, c, d, &value);
}
}   // namespace f4m_140c3a7b0

// @f4 0x140c3a7e0
namespace f4m_140c3a7e0 {
uint64_t FUN_141b10740(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t FUN_140c387c0(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);

uint64_t FUN_140c3a7e0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint32_t outputValue1;
    uint64_t outputValue2;
    FUN_141b10740(reinterpret_cast<uintptr_t>(&outputValue1), arg2, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x10), 0);
    const uint32_t value2 = outputValue1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    outputValue2 = arg3;
    const uint64_t callResult2 = FUN_140c387c0(arg1, value3, value2, arg2, reinterpret_cast<uintptr_t>(&outputValue2));
    return callResult2;
}
}   // namespace f4m_140c3a7e0

// @f4 0x140c3a840
namespace f4m_140c3a840 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void FUN_141b138c0(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void FUN_140c3a840(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		FUN_141b138c0(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_140c3a840

// @f4 0x140c3a8c0
namespace f4m_140c3a8c0 {
struct PoolBlock_140c3a8c0
{
    void* items[32];
    PoolBlock_140c3a8c0* next;
};

struct BlockPool_140c3a8c0
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_140c3a8c0** tailLink;
    PoolBlock_140c3a8c0* current;
    PoolBlock_140c3a8c0* freeList;
    void** cursor;
    PoolBlock_140c3a8c0* first;
    uint32_t count;
};

void* FUN_141b138a0(BlockPool_140c3a8c0* pool, size_t size);

void** FUN_140c3a8c0(BlockPool_140c3a8c0* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_140c3a8c0* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_140c3a8c0*)FUN_141b138a0(pool, sizeof(PoolBlock_140c3a8c0));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_140c3a8c0

// @f4 0x140c3a950
namespace f4m_140c3a950 {
struct ObjectData {
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

uint32_t FUN_141b42170(void* data);
void* FUN_141b41fe0(void* data);
void FUN_141b0cae0(void* source, void* data, uint32_t count);

void FUN_140c3a950(ObjectData* object, void* source)
{
    uint32_t count = FUN_141b42170(&object->unknown018);
    void* data = FUN_141b41fe0(&object->unknown018);
    FUN_141b0cae0(source, data, count);
}
}   // namespace f4m_140c3a950

// @f4 0x140c3a9a0
namespace f4m_140c3a9a0 {
// Resolves the owner's sub-object value.  src: reasoned name
extern "C" void* FUN_141b41fe0(void* aSub);

// Builds the value record from the pointer.  src: reasoned name
extern "C" void* FUN_141489c30(void* aOut, void** aValue);

// Moves the record into the destination.  src: reasoned name
extern "C" void FUN_14148aae0(void* aDest, void* aValue);

// The value record.  src: reasoned name
struct Value
{
    char m_auData[0x30];
};

// Builds a value from the owner's sub-object and moves it to the destination.
// src: reasoned name
void FUN_140c3a9a0(void* self, void* a2)
{
    void* value = FUN_141b41fe0((char*)self + 0x18);
    Value local;
    Value* record = (Value*)FUN_141489c30(&local, &value);
    FUN_14148aae0(a2, record);
}
}   // namespace f4m_140c3a9a0

// @f4 0x140c3a9e0
namespace f4m_140c3a9e0 {
struct ObjectData {
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

uint32_t FUN_141b42170(void* data);
void* FUN_141b41fe0(void* data);
void FUN_141b0cae0(void* source, void* data, uint32_t count);

void FUN_140c3a9e0(ObjectData* object, void* source)
{
    uint32_t count = FUN_141b42170(&object->unknown018);
    void* data = FUN_141b41fe0(&object->unknown018);
    FUN_141b0cae0(source, data, count);
}
}   // namespace f4m_140c3a9e0

// @f4 0x140c3aa30
namespace f4m_140c3aa30 {
// Resolves the owner's sub-object value.  src: reasoned name
extern "C" void* FUN_141b41fe0(void* aSub);

// Builds the value record from the pointer.  src: reasoned name
extern "C" void* FUN_141489c30(void* aOut, void** aValue);

// Moves the record into the destination.  src: reasoned name
extern "C" void FUN_14148aae0(void* aDest, void* aValue);

// The value record.  src: reasoned name
struct Value
{
    char m_auData[0x30];
};

// Builds a value from the owner's sub-object and moves it to the destination.
// src: reasoned name
void FUN_140c3aa30(void* self, void* a2)
{
    void* value = FUN_141b41fe0((char*)self + 0x18);
    Value local;
    Value* record = (Value*)FUN_141489c30(&local, &value);
    FUN_14148aae0(a2, record);
}
}   // namespace f4m_140c3aa30

// @f4 0x140c3aa70
namespace f4m_140c3aa70 {
extern "C" void FUN_140c47b20(void* self);
extern "C" uint32_t FUN_141b42170(void* self);
extern "C" void* FUN_141b41fe0(void* self);
extern "C" void FUN_141b0cae0(void* dst, void* src, uint32_t size);

struct Obj_140c1c370 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void FUN_140c3aa70(Obj_140c1c370* self, void* dst)
{
    FUN_140c47b20(self);
    uint32_t size = FUN_141b42170(&self->unk18);
    void* src = FUN_141b41fe0(&self->unk18);
    FUN_141b0cae0(dst, src, size);
}
}   // namespace f4m_140c3aa70

// @f4 0x140c3aad0
namespace f4m_140c3aad0 {
struct HashEntry
{
    uint32_t key;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern void FUN_141b10740(uint32_t* result, const HashEntry* key, uint32_t size, uint32_t seed);

// Inserts an entry into a chained scatter table that uses a free-slot cursor.
bool FUN_140c3aad0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    if (entries) {
        uint32_t mask = table->capacity - 1;
        HashEntry* bucket = &entries[size_t(hash) & mask];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            return true;
        }
        HashEntry* freeEntry = 0;
        uint32_t count = table->freeCount;
        if (count) {
            do {
                table->freeCursor = (table->freeCursor - 1) & mask;
                HashEntry* candidate = &entries[table->freeCursor];
                if (!candidate->next)
                    freeEntry = candidate;
            } while (!freeEntry);
            table->freeCount = count - 1;
        }
        uint32_t residentHash;
        FUN_141b10740(&residentHash, bucket, 0x10, 0);
        HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
        if (bucket == home) {
            memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
            freeEntry->next = bucket->next;
            bucket->next = freeEntry;
        } else {
            while (home->next != bucket)
                home = home->next;
            memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
            home->next = freeEntry;
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140c3aad0

// @f4 0x140c3ac70
namespace f4m_140c3ac70 {
struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

extern void FUN_141b10740(uint32_t* result, void* key, uint32_t size, void* extra);
extern void FUN_140c3a5d0(Owner* owner);
extern bool FUN_140c39080(Owner* owner, void* link, uint32_t checksum, void* key, void* buffer, void* out);

// The transform fills a local checksum; the discarded out-value is a byte.
bool FUN_140c3ac70(Owner* owner, void* key, void* buffer) {
    uint32_t checksum;
    FUN_141b10740(&checksum, key, 16, 0);
    const uint32_t value = checksum;
    uint8_t result;
    bool done = FUN_140c39080(owner, owner->field_20, value, key, buffer, &result);
    while (!done) {
        FUN_140c3a5d0(owner);
        done = FUN_140c39080(owner, owner->field_20, value, key, buffer, &result);
    }
    return done;
}
}   // namespace f4m_140c3ac70

// @f4 0x140c3ada0
namespace f4m_140c3ada0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c3ada0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c3ada0

// @f4 0x140c3adf0
namespace f4m_140c3adf0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c3adf0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c3adf0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c3adf0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c3adf0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c3adf0(void* context, Entry140c3adf0** item)
{
    EntryManager140c3adf0* manager = DAT_1458cd0a0;
    Entry140c3adf0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c3adf0

// @f4 0x140c3ae40
namespace f4m_140c3ae40 {
struct PipboyObject;
struct PipboyDataGroupArg_FUN_140c05010;

class PipboyDataGroup {
public:
    PipboyDataGroup(PipboyDataGroupArg_FUN_140c05010* manager, PipboyObject* parent);
    virtual ~PipboyDataGroup();
    char groupData[0x90];
};

template <class Event> struct BSTEventSource;
template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source);
};

struct ActorValueEvents { struct ActorValueChangedEvent; };
struct BGSInventoryListEvent { struct Event; };
struct ActorEquipManagerEvent { struct Event; };
struct LevelIncrease { struct Event; };
struct PerkPointIncreaseEvent;
struct PerkValueEvents { struct PerkEntryUpdatedEvent; };
struct HourPassed { struct Event; };
struct SPECIALMenuEvent { struct NameChangedEvent; };
struct PlayerUpdateEvent;
struct BGSInventoryItemEvent { struct Event; };
struct PlayerActiveEffectChanged { struct Event; };
struct PlayerCharacterQuestEvent { struct Event; };
struct PlayerDifficultySettingChanged { struct Event; };

// src: RTTI (PipboyPlayerInfoData and its event sink vtables)
class PipboyPlayerInfoData : public PipboyDataGroup,
                             public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
                             public BSTEventSink<BGSInventoryListEvent::Event>,
                             public BSTEventSink<ActorEquipManagerEvent::Event>,
                             public BSTEventSink<LevelIncrease::Event>,
                             public BSTEventSink<PerkPointIncreaseEvent>,
                             public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
                             public BSTEventSink<HourPassed::Event>,
                             public BSTEventSink<SPECIALMenuEvent::NameChangedEvent>,
                             public BSTEventSink<PlayerUpdateEvent>,
                             public BSTEventSink<BGSInventoryItemEvent::Event>,
                             public BSTEventSink<PlayerActiveEffectChanged::Event>,
                             public BSTEventSink<PlayerCharacterQuestEvent::Event>,
                             public BSTEventSink<PlayerDifficultySettingChanged::Event> {
public:
    PipboyPlayerInfoData(PipboyDataGroupArg_FUN_140c05010* manager, PipboyObject* parent);
    virtual ~PipboyPlayerInfoData();
    PipboyObject* playerInfoObject;
};

PipboyPlayerInfoData::PipboyPlayerInfoData(PipboyDataGroupArg_FUN_140c05010* manager, PipboyObject* parent)
    : PipboyDataGroup(manager, parent), playerInfoObject(parent)
{
}
}   // namespace f4m_140c3ae40
