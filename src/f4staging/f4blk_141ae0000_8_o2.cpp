// src/f4staging/f4blk_141ae0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x141ae8040
namespace f4m_141ae8040 {
extern "C" void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" bool FUN_141ad5d30(void* map, void* table, uint32_t hash, const uint32_t& key, void** pVal);
struct Map { uint64_t unk00[4]; void* m_table; };
bool FUN_141ae8040(Map* self, const uint32_t& key, void* val) {
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    void* tmp = val;
    return FUN_141ad5d30(self, self->m_table, hash, key, &tmp);
}
}   // namespace f4m_141ae8040

// @f4 0x141ae80a0
namespace f4m_141ae80a0 {
extern "C" {
    void FUN_141b107a0(uint32_t* outHash, uint32_t key, int seed);
    void FUN_141adf3c0(void* dst, const void* src);
}

struct ValObj_141ae80a0 {
    void (**vtbl)(...);
    volatile long uiRefCount;
    void Destroy() {
        reinterpret_cast<void (*)(ValObj_141ae80a0*)>(vtbl[1])(this);
    }
};
struct Entry_141ae80a0 {
    uint32_t key;
    uint32_t pad04;
    ValObj_141ae80a0* val;
    Entry_141ae80a0* next;
};

struct Iter_141ae80a0 {
    Entry_141ae80a0* cur;
    Entry_141ae80a0* end;
};

struct Table_141ae80a0 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry_141ae80a0* sentinel;
    uint64_t pad18;
    Entry_141ae80a0* entries;

    Iter_141ae80a0 RemoveAtImpl(Iter_141ae80a0 pos);
};

// Erases an occupied entry from the scatter table and returns the next valid iterator.
// src: PC_PDB_2019 0x141ae80a0
Iter_141ae80a0 Table_141ae80a0::RemoveAtImpl(Iter_141ae80a0 pos)
{
    Entry_141ae80a0* cur = pos.cur;
    if (cur) {
        Entry_141ae80a0* next = cur->next;
        if (next) {
            Entry_141ae80a0* toFree;
            if (next == sentinel) {
                uint32_t h;
                FUN_141b107a0(&h, cur->key, 0);
                Entry_141ae80a0* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    if (bucket->next != cur) {
                        do {
                            bucket = bucket->next;
                        } while (bucket->next != cur);
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                FUN_141adf3c0(cur, next);
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            ValObj_141ae80a0* v = toFree->val;
            toFree->next = 0;
            if (v && _InterlockedDecrement(&v->uiRefCount) == 0) {
                v->Destroy();
            }
            ++freeCount;
        }
        bool go = true;
        Entry_141ae80a0* end = pos.end;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Iter_141ae80a0 ret;
    ret.cur = cur;
    ret.end = pos.end;
    return ret;
}
}   // namespace f4m_141ae80a0

// @f4 0x141ae81a0
namespace f4m_141ae81a0 {
extern "C" void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" bool FUN_141ad5e80(void* map, void* table, uint32_t hash, const uint32_t& key, void** pVal);
struct Map { uint64_t unk00[4]; void* m_table; };
bool FUN_141ae81a0(Map* self, const uint32_t& key, void* val) {
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    void* tmp = val;
    return FUN_141ad5e80(self, self->m_table, hash, key, &tmp);
}
}   // namespace f4m_141ae81a0

// @f4 0x141ae8200
namespace f4m_141ae8200 {
struct Value
{
    uint64_t data;
};

struct HashEntry
{
    uint64_t key;
    Value value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

struct HashIterator
{
    HashEntry* current;
    HashEntry* end;
};

extern void FUN_141adea20(HashEntry* entry);
extern void FUN_141adf640(Value* destination, Value* source);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

static inline bool IsEmpty(const HashEntry* current, const HashEntry* end)
{
    return current < end && current->next == 0;
}

// Removes the entry an iterator refers to and returns an iterator at the next occupied entry.
HashIterator* FUN_141ae8200(HashTable* table, HashIterator* result, HashIterator* position)
{
    HashEntry* entry = position->current;
    if (entry) {
        HashEntry* next = entry->next;
        if (next) {
            HashEntry* removed;
            if (next == table->chainEnd) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                HashEntry* bucket = &table->entries[size_t(hash) & (table->capacity - 1)];
                if (bucket != entry) {
                    HashEntry* previous = bucket;
                    while (previous->next != entry)
                        previous = previous->next;
                    previous->next = table->chainEnd;
                }
                removed = entry;
                ++entry;
            } else {
                entry->key = next->key;
                FUN_141adf640(&entry->value, &next->value);
                entry->next = next->next;
                if (next < entry)
                    ++entry;
                removed = next;
            }
            FUN_141adea20(removed);
            ++table->freeCount;
        }
        while (IsEmpty(entry, position->end))
            ++entry;
    }
    HashEntry* last = position->end;
    result->current = entry;
    result->end = last;
    return result;
}
}   // namespace f4m_141ae8200

// @f4 0x141ae8300
namespace f4m_141ae8300 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    HashEntry* field_18;
    HashEntry* entries;
};

static bool IsEmptySlot(const HashEntry* current, const HashEntry* end) { return current < end && current->next == 0; }

struct HashIterator
{
    HashEntry* current;
    HashEntry* end;
};

extern void FUN_141adf460(HashEntry* destination, HashEntry* source);
extern void FUN_141ae2f50(HashEntry* entry);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

HashIterator* FUN_141ae8300(HashTable* table, HashIterator* result, HashIterator* position)
{
    HashEntry* current = position->current;
    if (current) {
        HashEntry* next = current->next;
        if (next) {
            if (next == table->chainEnd) {
                uint32_t hash;
                FUN_141b107a0(&hash, current->key, 0);
                HashEntry* home = &table->entries[size_t(hash) & (table->capacity - 1)];
                if (home != current) {
                    HashEntry* previous = home;
                    while (previous->next != current)
                        previous = previous->next;
                    previous->next = table->chainEnd;
                }
                next = current;
                ++current;
            } else {
                FUN_141adf460(current, next);
                if (next < current)
                    ++current;
            }
            FUN_141ae2f50(next);
            ++table->freeCount;
        }
        while (IsEmptySlot(current, position->end))
            ++current;
    }
    result->end = position->end;
    result->current = current;
    return result;
}
}   // namespace f4m_141ae8300

// @f4 0x141ae83f0
namespace f4m_141ae83f0 {
struct BSTSmallArrayCore {
    uint32_t uiUsingInternalBuffer;
    union {
        void* pExternal;
        unsigned int Buffer[1];
    } Buffer;
};

struct BSTSmallArrayExtendedBuffer {
    BSTSmallArrayCore Core;
    BSTArrayBase Base;
};

// BSTArray<unsigned int,BSTSmallArrayHeapAllocator<8> >::RemoveFast  // src: PDB 1.10.155
void FUN_141ae83f0(BSTSmallArrayExtendedBuffer* pThis, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t uOriginalCount = aiHowMany;
    uint32_t uRemaining = pThis->Base.size - aiIndex;
    uint32_t uAvailable = uRemaining - aiHowMany;
    if (uAvailable < aiHowMany)
        aiHowMany = uAvailable;
    uint32_t uSrcIndex = pThis->Base.size - aiHowMany;

    void* pBuffer;
    if (pThis->Core.uiUsingInternalBuffer & 0x80000000)
        pBuffer = (void*)&pThis->Core.Buffer;
    else
        pBuffer = pThis->Core.Buffer.pExternal;

    pThis->Base.MoveItems(pBuffer, aiIndex, uSrcIndex, aiHowMany, 4u);
    pThis->Base.size -= uOriginalCount;
}
}   // namespace f4m_141ae83f0

// @f4 0x141ae8450
namespace f4m_141ae8450 {
void FUN_141ae8450(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_141ae8450

// @f4 0x141ae84b0
namespace f4m_141ae84b0 {
void FUN_141ae84b0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_141ae84b0

// @f4 0x141ae8510
namespace f4m_141ae8510 {
uint8_t FUN_141ae8580(int64_t *, uint32_t, uint64_t);

int64_t * FUN_141ae8510(int64_t *a1,int64_t *a2,int64_t *a3)
{
    struct { uint64_t v; } w_v1;

    w_v1.v = (*a3 - *a1) >> 6;
    FUN_141ae8580(a1,w_v1.v & 0xffffffff,1);
    if ((int)a1[2] == 0) {
        *a2 = 0;
        return a2;
    }
    *a2 = (w_v1.v & 0xffffffff) * 0x40 + *a1;
    return a2;
}
}   // namespace f4m_141ae8510

// @f4 0x141ae8580
namespace f4m_141ae8580 {
extern void FUN_141ae3070(void* self, uint32_t index, uint32_t count);

void FUN_141ae8580(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    FUN_141ae3070(self, index, count);
    base->MoveItems(*reinterpret_cast<void**>(raw), index, base->size - moveCount, moveCount, 0x40);
    base->size -= count;
}
}   // namespace f4m_141ae8580

// @f4 0x141ae8600
namespace f4m_141ae8600 {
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
void FUN_141ae8600(NodeQueue* queue, bool release)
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
}   // namespace f4m_141ae8600

// @f4 0x141ae8680
namespace f4m_141ae8680 {
struct UnkMap_141ae8680
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_141ad5fd0(UnkMap_141ae8680* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_141ae8680(UnkMap_141ae8680* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_141ad5fd0(map, map->entries, hash, key, &found);
}
}   // namespace f4m_141ae8680

// @f4 0x141ae86d0
namespace f4m_141ae86d0 {
struct UnkMap_141ae86d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_141ad60a0(UnkMap_141ae86d0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_141ae86d0(UnkMap_141ae86d0* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_141ad60a0(map, map->entries, hash, key, &found);
}
}   // namespace f4m_141ae86d0

// @f4 0x141ae8720
namespace f4m_141ae8720 {
struct UnkMap_141ae8720
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_141ad6160(UnkMap_141ae8720* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_141ae8720(UnkMap_141ae8720* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_141ad6160(map, map->entries, hash, key, &found);
}
}   // namespace f4m_141ae8720

// @f4 0x141ae8770
namespace f4m_141ae8770 {
struct HashMap_141ae8770
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_141ad6280(HashMap_141ae8770* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_141ae8770(HashMap_141ae8770* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_141ad6280(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_141ae8770

// @f4 0x141ae87c0
namespace f4m_141ae87c0 {
struct HashMap_141ae87c0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_141ad6350(HashMap_141ae87c0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_141ae87c0(HashMap_141ae87c0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_141ad6350(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_141ae87c0

// @f4 0x141ae8810
namespace f4m_141ae8810 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Node_141ae8810 {
    Node_141ae8810* prev;
    Node_141ae8810* next;
};

extern "C" void FUN_141ae8810(void* self)
{
    Node_141ae8810* node = *reinterpret_cast<Node_141ae8810**>(static_cast<uint8_t*>(*reinterpret_cast<void**>(self)) + 8);
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = nullptr;
    node->prev = nullptr;
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, node, false);
}
}   // namespace f4m_141ae8810

// @f4 0x141ae8870
namespace f4m_141ae8870 {
struct PoolBlock_141ae8870
{
    void* items[32];
    PoolBlock_141ae8870* next;
};

struct BlockPool_141ae8870
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_141ae8870** tailLink;
    PoolBlock_141ae8870* current;
    PoolBlock_141ae8870* freeList;
    void** cursor;
    PoolBlock_141ae8870* first;
    uint32_t count;
};

void* FUN_141b138a0(BlockPool_141ae8870* pool, size_t size);

void** FUN_141ae8870(BlockPool_141ae8870* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_141ae8870* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_141ae8870*)FUN_141b138a0(pool, sizeof(PoolBlock_141ae8870));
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
}   // namespace f4m_141ae8870

// @f4 0x141ae8940
namespace f4m_141ae8940 {
struct Target
{
    uint8_t unknown000[8];
    void* unknown008;
    float unknown010;
    float unknown014;
    float unknown018;
    uint32_t unknown01c;
    uint32_t unknown020;
    uint32_t unknown024;
};

void FUN_141ae8940(Target* object, float first, float second, uint16_t countA, uint16_t countB, uint16_t countC, float threshold)
{
    object->unknown010 = first;
    object->unknown008 = nullptr;
    object->unknown020 = 0;
    object->unknown024 = 0;
    uint16_t primaryCount = countB;
    object->unknown014 = second;
    object->unknown018 = first;
    object->unknown01c = countA;
    if (primaryCount == 0)
        return;
    uint16_t extraCount = countC;
    uint32_t sum = (uint32_t)primaryCount + (uint32_t)countA;
    uint32_t total;
    if (extraCount != 0)
        total = (uint32_t)extraCount + sum;
    else
        total = (uint32_t)countA + sum;
    object->unknown020 = sum;
    object->unknown024 = total;
    if (threshold >= 0.0f)
        object->unknown018 = threshold;
}
}   // namespace f4m_141ae8940

// @f4 0x141ae89b0
namespace f4m_141ae89b0 {
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* semaphore, long count, long* previous);

// src: reasoned layout: a semaphore handle at +0x50 and a flag at +0x61
struct Object_141ae89b0 {
    char unk00[0x50];
    void* semaphore;   // 50
    char unk58[9];
    bool waiting;      // 61
};

// src: Windows import (ReleaseSemaphore); releases the semaphore once when the flag is set. Name unknown.
void FUN_141ae89b0(const Object_141ae89b0* object)
{
    if (object->waiting) {
        ReleaseSemaphore(object->semaphore, 1, 0);
    }
}
}   // namespace f4m_141ae89b0

// @f4 0x141ae89d0
namespace f4m_141ae89d0 {
// FUN_141ae89d0
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);

struct Shared_141ae89d0
{
    volatile long refCount;
};

struct SharedPtr_141ae89d0
{
    Shared_141ae89d0* ptr;

    SharedPtr_141ae89d0& operator=(const SharedPtr_141ae89d0& other)
    {
        Shared_141ae89d0* incoming = other.ptr;
        Shared_141ae89d0* old = ptr;
        if (incoming != old) {
            if (incoming)
                _InterlockedIncrement(&incoming->refCount);
            ptr = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                ((MemoryManager*)&DAT_1438cc980)->Deallocate(old, false);
            }
        }
        return *this;
    }
};

struct Holder_141ae89d0
{
    int value;
    SharedPtr_141ae89d0 shared;
};

void FUN_141ae89d0(Holder_141ae89d0* self, const int& value, const SharedPtr_141ae89d0& source)
{
    self->value = value;
    self->shared = source;
}
}   // namespace f4m_141ae89d0

// @f4 0x141ae8a40
namespace f4m_141ae8a40 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(MemoryManager* mm, uint32_t* pState);

struct Ref_141ae8a40 {
    volatile long refCount;
};

struct SmartPtr_141ae8a40 {
    Ref_141ae8a40* ptr;

    SmartPtr_141ae8a40& operator=(const SmartPtr_141ae8a40& rhs) {
        Ref_141ae8a40* r = rhs.ptr;
        Ref_141ae8a40* old = ptr;
        if (r != old) {
            if (r) {
                _InterlockedIncrement(&r->refCount);
            }
            ptr = r;
            if (old) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    if (DAT_1438cce00 != 2) {
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    }
                    DAT_1438cc980.Deallocate(old, false);
                }
            }
        }
        return *this;
    }
};

struct Pair_141ae8a40 {
    uint32_t val;
    uint32_t unk04;
    SmartPtr_141ae8a40 ptr;
};

void target_141ae8a40(Pair_141ae8a40* self, const Pair_141ae8a40& rhs) {
    self->val = rhs.val;
    self->ptr = rhs.ptr;
}
}   // namespace f4m_141ae8a40

// @f4 0x141ae8ab0
namespace f4m_141ae8ab0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_manager, int32_t* a_state);

struct SharedData
{
    long refCount;  // 00
};

class SharedDataPtr
{
public:
    SharedDataPtr& operator=(const SharedDataPtr& a_rhs)
    {
        SharedData* newData = a_rhs.data;
        SharedData* oldData = data;
        if (newData != oldData) {
            if (newData) {
                _InterlockedIncrement(&newData->refCount);
            }
            data = newData;
            if (oldData && _InterlockedDecrement(&oldData->refCount) == 0) {
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(oldData, false);
            }
        }
        return *this;
    }

private:
    SharedData* data;  // 00
};

struct KeyedHandle
{
    uint32_t key;         // 00
    SharedDataPtr data;   // 08

    void FUN_141ae8ab0(const uint32_t& a_key, const SharedDataPtr& a_data);
};

void KeyedHandle::FUN_141ae8ab0(const uint32_t& a_key, const SharedDataPtr& a_data)
{
    key = a_key;
    data = a_data;
}
}   // namespace f4m_141ae8ab0

// @f4 0x141ae8b20
namespace f4m_141ae8b20 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(MemoryManager* mm, uint32_t* pState);

struct Ref_141ae8a40 {
    volatile long refCount;
};

struct SmartPtr_141ae8a40 {
    Ref_141ae8a40* ptr;

    SmartPtr_141ae8a40& operator=(const SmartPtr_141ae8a40& rhs) {
        Ref_141ae8a40* r = rhs.ptr;
        Ref_141ae8a40* old = ptr;
        if (r != old) {
            if (r) {
                _InterlockedIncrement(&r->refCount);
            }
            ptr = r;
            if (old) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    if (DAT_1438cce00 != 2) {
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    }
                    DAT_1438cc980.Deallocate(old, false);
                }
            }
        }
        return *this;
    }
};

struct Pair_141ae8a40 {
    uint32_t val;
    uint32_t unk04;
    SmartPtr_141ae8a40 ptr;
};

void FUN_141ae8b20(Pair_141ae8a40* self, const Pair_141ae8a40& rhs) {
    self->val = rhs.val;
    self->ptr = rhs.ptr;
}
}   // namespace f4m_141ae8b20

// @f4 0x141ae8c50
namespace f4m_141ae8c50 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(MemoryManager* mm, uint32_t* pState);

struct Ref_141ae8a40 {
    volatile long refCount;
};

struct SmartPtr_141ae8a40 {
    Ref_141ae8a40* ptr;

    SmartPtr_141ae8a40& operator=(const SmartPtr_141ae8a40& rhs) {
        Ref_141ae8a40* r = rhs.ptr;
        Ref_141ae8a40* old = ptr;
        if (r != old) {
            if (r) {
                _InterlockedIncrement(&r->refCount);
            }
            ptr = r;
            if (old) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    if (DAT_1438cce00 != 2) {
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    }
                    DAT_1438cc980.Deallocate(old, false);
                }
            }
        }
        return *this;
    }
};

struct Pair_141ae8a40 {
    uint32_t val;
    uint32_t unk04;
    SmartPtr_141ae8a40 ptr;
};

void FUN_141ae8c50(Pair_141ae8a40* self, const Pair_141ae8a40& rhs) {
    self->val = rhs.val;
    self->ptr = rhs.ptr;
}
}   // namespace f4m_141ae8c50

// @f4 0x141ae8cc0
namespace f4m_141ae8cc0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_manager, int32_t* a_state);

struct SharedData_141ae8cc0
{
    long refCount;  // 00
};

class SharedDataPtr_141ae8cc0
{
public:
    SharedDataPtr_141ae8cc0& operator=(const SharedDataPtr_141ae8cc0& a_rhs)
    {
        SharedData_141ae8cc0* newData = a_rhs.data;
        SharedData_141ae8cc0* oldData = data;
        if (newData != oldData) {
            if (newData) {
                _InterlockedIncrement(&newData->refCount);
            }
            data = newData;
            if (oldData && _InterlockedDecrement(&oldData->refCount) == 0) {
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(oldData, false);
            }
        }
        return *this;
    }

private:
    SharedData_141ae8cc0* data;  // 00
};

struct KeyedHandle_141ae8cc0
{
    uint32_t key;         // 00
    SharedDataPtr_141ae8cc0 data;   // 08

    void FUN_141ae8cc0(const uint32_t& a_key, const SharedDataPtr_141ae8cc0& a_data);
};

void KeyedHandle_141ae8cc0::FUN_141ae8cc0(const uint32_t& a_key, const SharedDataPtr_141ae8cc0& a_data)
{
    key = a_key;
    data = a_data;
}
}   // namespace f4m_141ae8cc0

// @f4 0x141ae8e70
namespace f4m_141ae8e70 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_141ae4510(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_141ae8e70(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_141ae4510(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_141ae8e70

// @f4 0x141ae8fc0
namespace f4m_141ae8fc0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_141ae4570(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_141ae8fc0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_141ae4570(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_141ae8fc0
