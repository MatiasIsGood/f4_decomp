// src/f4staging/f4blk_140cc0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140ccb050
namespace f4m_140ccb050 {
struct BGSSaveGameBuffer
{
    char reserved0[8];
    char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiBufferPosition;
};

struct ScatterEntry
{
    float Item;
    float Value;
    ScatterEntry* pNext;
};

struct ScatterTable
{
    char reserved0[4];
    unsigned int uiSize;
    char reserved1[0x18];
    ScatterEntry* pTable;
};

struct SaveFunctor
{
    BGSSaveGameBuffer** ppSaveGameBuffer;
};

struct ForEachFunctor
{
    SaveFunctor* pFunctor;
};

extern "C" void FUN_140d0a110(BGSSaveGameBuffer* buffer, unsigned int newSize);

static bool IsEmpty(const ScatterEntry* cur, const ScatterEntry* end)
{
    return cur < end && cur->pNext == nullptr;
}

void FUN_140ccb050(ScatterTable* self, const ForEachFunctor* aFunctor)
{
    ScatterEntry* pTable = self->pTable;
    ScatterEntry* end = nullptr;
    ScatterEntry* entry = nullptr;
    ScatterEntry* last = nullptr;

    if (pTable != nullptr)
    {
        entry = pTable;
        last = pTable + self->uiSize;
        while (IsEmpty(entry, last))
            ++entry;
    }

    if (self->pTable != nullptr)
        end = pTable + self->uiSize;

    while (entry != end)
    {
        __m128 vItem = _mm_load_ss(&entry->Item);
        float item;
        _mm_store_ss(&item, vItem);
        BGSSaveGameBuffer* buffer = *aFunctor->pFunctor->ppSaveGameBuffer;
        unsigned int newPosition = buffer->uiBufferPosition + 4;
        if (newPosition > buffer->uiBufferSize)
            FUN_140d0a110(buffer, newPosition);
        float finalItem = _mm_cvtss_f32(vItem);
        *reinterpret_cast<float*>(buffer->pBuffer + buffer->uiBufferPosition) = finalItem;
        buffer->uiBufferPosition = newPosition;

        do
            ++entry;
        while (entry < last && entry->pNext == nullptr);
    }
}
}   // namespace f4m_140ccb050

// @f4 0x140ccb130
namespace f4m_140ccb130 {
// The registry.  src: reasoned name
extern "C" void* DAT_1437895d8;

// The registry iteration.  src: traced callee
extern "C" void FUN_140ccab50(void* a1, void* a2);

// The callback arguments.  src: reasoned name
struct CallbackArgs {
    void* m_pValue;    // +0x00
    void* m_pResult;   // +0x08
    void* m_pContext;  // +0x10
};

// Runs the registry once and returns the callback's result.  src: reasoned name
int FUN_140ccb130(float value, void* context, void* unused)
{
    int result = 1;
    CallbackArgs args;
    args.m_pValue = &value;
    args.m_pResult = &result;
    args.m_pContext = context;

    FUN_140ccab50(&DAT_1437895d8, &args);
    return result;
}
}   // namespace f4m_140ccb130

// @f4 0x140ccb1f0
namespace f4m_140ccb1f0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_140ccb1f0(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140ccb1f0

// @f4 0x140ccb260
namespace f4m_140ccb260 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_140ccb260(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140ccb260

// @f4 0x140ccb2d0
namespace f4m_140ccb2d0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_140ccb2d0(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140ccb2d0

// @f4 0x140ccb340
namespace f4m_140ccb340 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_140ccb340(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140ccb340

// @f4 0x140ccb3b0
namespace f4m_140ccb3b0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_140ccb3b0(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140ccb3b0

// @f4 0x140ccb490
namespace f4m_140ccb490 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool FUN_140ccb490(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140ccb490

// @f4 0x140ccb4f0
namespace f4m_140ccb4f0 {
// The same machine code as IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>&) (0x14001d910); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140ccb4f0(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ccb4f0

// @f4 0x140ccb550
namespace f4m_140ccb550 {
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent;  // BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray& array, BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ccb550

// @f4 0x140ccb5b0
namespace f4m_140ccb5b0 {
struct BSTEventSinkRadioManager_PipboyRadioTuningEvent;  // BSTEventSink<RadioManager::PipboyRadioTuningEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<RadioManager::PipboyRadioTuningEvent>*, BSTEventSink<RadioManager::PipboyRadioTuningEvent>*>: tells whether two items are the same.
struct BSTEventSinkRadioManager_PipboyRadioTuningEventEqualFunctor {
    bool operator()(const BSTEventSinkRadioManager_PipboyRadioTuningEvent* a, const BSTEventSinkRadioManager_PipboyRadioTuningEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray& array, BSTEventSinkRadioManager_PipboyRadioTuningEvent*& key, BSTEventSinkRadioManager_PipboyRadioTuningEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkRadioManager_PipboyRadioTuningEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ccb5b0

// @f4 0x140ccb610
namespace f4m_140ccb610 {
// Private type for FUN_140ccb610 (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool FUN_140ccb610(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace f4m_140ccb610

// @f4 0x140ccb670
namespace f4m_140ccb670 {
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent;  // BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*, BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*>: tells whether two items are the same.
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEventEqualFunctor {
    bool operator()(const BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent* a, const BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray& array, BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent*& key, BSTEventSinkRadioManager_PipboyTransmitterDetectionEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ccb670

// @f4 0x140ccb6d0
namespace f4m_140ccb6d0 {
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent;  // BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray& array, BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ccb6d0

// @f4 0x140ccb730
namespace f4m_140ccb730 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_140ccb730(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140ccb730

// @f4 0x140ccb7f0
namespace f4m_140ccb7f0 {
extern "C" void FUN_141b0f450(void *pool, int *state);
extern "C" void FUN_141b0f2e0(void *pool, void *block, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];

struct NodeStub
{
    unsigned int unk00;
    unsigned int field4;
    void *field8;
};

struct OwnerStub
{
    unsigned int unk00;
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    void *unk10;
    void *unk18;
    NodeStub *list;

    void FUN_140ccb7f0(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag);
};

// src: reasoned name - runs a callback over each list node, optionally frees the block, and resets the counts.
void OwnerStub::FUN_140ccb7f0(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag)
{
    NodeStub *node = this->list;

    if (node != 0) {
        unsigned int count = this->count;
        while (count != 0) {
            --count;
            if (node->field8 != 0) {
                callback(node, &node->field4);
                node->field8 = 0;
            }
            ++node;
        }

        if (freeFlag) {
            void *block = this->list;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            this->count = 0;
            this->list = 0;
        }
    } else {
        this->count = 0;
    }

    unsigned int c = this->count;
    this->field8 = c;
    this->fieldC = c;
}
}   // namespace f4m_140ccb7f0

// @f4 0x140ccb8b0
namespace f4m_140ccb8b0 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void FUN_140ccb8b0(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140ccb8b0

// @f4 0x140ccb970
namespace f4m_140ccb970 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void FUN_140ccb970(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140ccb970

// @f4 0x140ccba30
namespace f4m_140ccba30 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void FUN_140ccba30(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140ccba30

// @f4 0x140ccbaf0
namespace f4m_140ccbaf0 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void FUN_140ccbaf0(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140ccbaf0

// @f4 0x140ccbbb0
namespace f4m_140ccbbb0 {
struct OwnedObject;

// One chained hash-table slot.
struct HashEntry_140ccbbb0 {
	uint32_t key;               // 00
	uint32_t value[5];          // 04
	HashEntry_140ccbbb0* next;  // 18
};

// The table: bucket array at 0x20.
struct HashTable_140ccbbb0 {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int unk18;
	HashEntry_140ccbbb0* buckets; // 20
};

typedef void (*ReleaseCallback_140ccbbb0)(uint32_t* key, uint32_t* value);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* block, int mode);

// Hands every node to the callback, optionally frees the bucket array, and resets the counters.
void FUN_140ccbbb0(HashTable_140ccbbb0* table, ReleaseCallback_140ccbbb0 release, bool freeBuckets)
{
	HashEntry_140ccbbb0* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				uint32_t key = entry->key;
				release(&key, entry->value);
				entry->next = 0;
			}
			++entry;
		}
		if (freeBuckets) {
			entry = table->buckets;
			if (DAT_1438cce00 != 2)
				FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
			FUN_141b0f2e0(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace f4m_140ccbbb0

// @f4 0x140ccbc70
namespace f4m_140ccbc70 {
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern "C" unsigned char FUN_141ac81f0(void*);
extern "C" void FUN_141ac88c0(void*, unsigned char);
extern "C" void FUN_141b0f450(void*, void*);
extern "C" void FUN_141b0f2e0(void*, void*, int);

int FUN_140ccbc70(__int64 a0, __int64 a1, unsigned char a2)
{
    __m128 lframe;
    __int64 v1007;
    __int64 v1008;
    unsigned char v1009;
    __int64 v1010;
    unsigned int v1011;
    __int64 v1012;
    __m128 v1013;
    __int64 v1014;
    unsigned char v1019;
    __int64 v1028;
    unsigned int v1029;
    __int64 v1043;
    unsigned char v1048;
    __int64 v1057;
    unsigned int v1058;
    __int64 v1073;
    __int64 v1074;
    __int64 v1075;
    __int64 v1089;
    unsigned int v1090;
    __int64 v1091;
    unsigned int v1105;
    v1007 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 32));
    v1008 = (unsigned int)((unsigned int)0);
    v1009 = (unsigned int)((unsigned char)(a2));
    (&v1010)[0] = (__int64)((__int64)(a0));
    if (v1007 != (__int64)0) {
        v1011 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 4));
        if (v1011 != (unsigned int)0) {
            v1012 = (__int64)(v1007 + (__int64)24);
            do {
                v1011 = (unsigned int)(v1011 - (unsigned int)1);
                if ((__int64)*(__int64*)((char*)(v1012)) != v1008) {
                    v1013 = _mm_loadu_ps((float*)((__int64)&*(float*)((char*)(v1012) - 20)));
                    v1014 = (__int64)((char*)&lframe + 8);
                    *(__m128*)(&lframe) = (__m128)(v1013);
                    v1019 = (unsigned char)FUN_141ac81f0((void*)(v1014));
                    if (v1019 != (unsigned char)0) {
                        v1028 = (__int64)((char*)&lframe + 8);
                        v1029 = (unsigned int)((unsigned int)0);
                        FUN_141ac88c0((void*)(v1028), (unsigned char)(v1029));
                    }
                    v1043 = (__int64)&lframe;
                    v1048 = (unsigned char)FUN_141ac81f0((void*)(v1043));
                    if (v1048 != (unsigned char)0) {
                        v1057 = (__int64)&lframe;
                        v1058 = (unsigned int)((unsigned int)0);
                        FUN_141ac88c0((void*)(v1057), (unsigned char)(v1058));
                    }
                    *(__int64*)((char*)(v1012)) = (__int64)(v1008);
                }
                v1012 = (__int64)(v1012 + (__int64)32);
            } while (v1011 != (unsigned int)0);
        }
        if ((unsigned char)(v1009) == (unsigned char)0) goto L140ccbd47;
        v1073 = (__int64)(*(__int64*)((char*)(v1010) + 32));
        if ((int)(*(int*)DAT_1438cce00) != (int)2) {
            v1074 = (__int64)((__int64)DAT_1438cce00);
            v1075 = (__int64)((__int64)DAT_1438cc980);
            FUN_141b0f450((void*)(v1075), (void*)(v1074));
        }
        v1089 = (__int64)((__int64)DAT_1438cc980);
        v1090 = (unsigned int)((unsigned int)0);
        v1091 = (__int64)(v1073);
        FUN_141b0f2e0((void*)(v1089), (void*)(v1091), (int)(v1090));
        *(int*)((char*)(v1010) + 4) = (int)((unsigned int)(v1008));
        *(__int64*)((char*)(v1010) + 32) = (__int64)(v1008);
        goto L140ccbd47;
    }
    *(int*)((char*)((__int64)(a0)) + 4) = (int)((unsigned int)(v1008));
    L140ccbd47:;
    v1105 = (unsigned int)(*(int*)((char*)(v1010) + 4));
    *(int*)((char*)(v1010) + 8) = (int)(v1105);
    *(int*)((char*)(v1010) + 12) = (int)(v1105);
    return (int)((int)(v1105));
}
}   // namespace f4m_140ccbc70

// @f4 0x140ccbd70
namespace f4m_140ccbd70 {
struct OwnedObject;

// One chained hash-table slot.
struct HashEntry_140ccbd70 {
	void* key;                  // 00
	void* value;                // 08
	HashEntry_140ccbd70* next;  // 10
};

// The table: bucket array at 0x20.
struct HashTable_140ccbd70 {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int unk18;
	HashEntry_140ccbd70* buckets; // 20
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint8_t DAT_145a6d680;

void FUN_140cd43b0(uint8_t* owner, void* value);
void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table, optionally frees its bucket array, and resets the counters.
void FUN_140ccbd70(HashTable_140ccbd70* table, void* unused, bool freeBuckets)
{
	HashEntry_140ccbd70* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				FUN_140cd43b0(&DAT_145a6d680, entry->value);
				entry->next = 0;
			}
			++entry;
		}
		if (freeBuckets) {
			entry = table->buckets;
			if (DAT_1438cce00 != 2)
				FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
			FUN_141b0f2e0(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace f4m_140ccbd70

// @f4 0x140ccbe30
namespace f4m_140ccbe30 {
struct OwnedObject;

// One chained hash-table slot.
struct HashEntry_140ccbe30 {
	void* key;                  // 00
	void* value;                // 08
	HashEntry_140ccbe30* next;  // 10
};

// The table: bucket array at 0x20.
struct HashTable_140ccbe30 {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int unk18;
	HashEntry_140ccbe30* buckets; // 20
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint8_t DAT_145a72ec0;

void FUN_140cd4570(uint8_t* owner, void* value);
void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table, optionally frees its bucket array, and resets the counters.
void FUN_140ccbe30(HashTable_140ccbe30* table, void* unused, bool freeBuckets)
{
	HashEntry_140ccbe30* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				FUN_140cd4570(&DAT_145a72ec0, entry->value);
				entry->next = 0;
			}
			++entry;
		}
		if (freeBuckets) {
			entry = table->buckets;
			if (DAT_1438cce00 != 2)
				FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
			FUN_141b0f2e0(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace f4m_140ccbe30

// @f4 0x140ccbef0
namespace f4m_140ccbef0 {
struct OwnedObject;

struct PoolObject_140ccbef0
{
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    uint64_t unk20;              
    uint64_t unk28;              
    uint64_t unk30;              
};

struct PoolEntry_140ccbef0
{
    uint64_t unk00;              
    PoolObject_140ccbef0* object; 
    uint64_t unk10;              
};

struct PoolTable_140ccbef0
{
    uint32_t unk00;              
    uint32_t count;              
    uint32_t unk08;              
    uint32_t unk0c;              
    uint64_t unk10;              
    uint64_t unk18;              
    PoolEntry_140ccbef0* entries; 
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint8_t DAT_145a716b0;

bool FUN_141ac81f0(uint64_t* item);
void FUN_141ac88c0(uint64_t* item, int arg);
void FUN_140cd4490(void* global, PoolObject_140ccbef0* object);
void FUN_141b0f450(uint64_t* allocator, int* lockState);
void FUN_141b0f2e0(uint64_t*,OwnedObject*,int);

int FUN_140ccbef0(PoolTable_140ccbef0* self, void* unused, bool freeAll)
{
    PoolEntry_140ccbef0* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                PoolObject_140ccbef0* object = entry->object;
                if (FUN_141ac81f0(&object->unk30))
                    FUN_141ac88c0(&object->unk30, 0);
                FUN_140cd4490(&DAT_145a716b0, object);
                entry->unk10 = 0;
            }
            ++entry;
        }
        if (freeAll)
        {
            PoolEntry_140ccbef0* released = self->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, (OwnedObject*)released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace f4m_140ccbef0

// @f4 0x140ccbfe0
namespace f4m_140ccbfe0 {
extern "C" {
extern uint8_t DAT_145a6be60[];
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_140cd4720(void* manager, void* owner);
void FUN_141b0f450(void* queue, void* state);
void FUN_141b0f2e0(void* queue, void* items, void* reserved);
}

struct ClearableElement {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct ClearableArray {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    ClearableElement* elements;
};

void FUN_140ccbfe0(ClearableArray* self, void* context, bool freeStorage)
{
    (void)context;
    ClearableElement* element = self->elements;
    if (element) {
        uint32_t remaining = self->count;
        while (remaining--) {
            if (element->unk10) {
                FUN_140cd4720(DAT_145a6be60, element->unk08);
                element->unk10 = nullptr;
            }
            ++element;
        }
        if (freeStorage) {
            void* storage = self->elements;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, storage, 0);
            self->count = 0;
            self->elements = nullptr;
        }
    } else {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0C = self->count;
}
}   // namespace f4m_140ccbfe0
