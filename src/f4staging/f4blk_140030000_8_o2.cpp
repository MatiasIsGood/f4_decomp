// src/f4staging/f4blk_140030000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSScrapArray.h"

// @f4 0x140038090
namespace f4m_140038090 {
struct FixedString {
  const void *entry;
  const char *FUN_141b41fe0() const;
  void FUN_141b41e60();
};
struct FileID {
  unsigned file;
  unsigned extension;
  void FUN_141b6efc0(const char *);
  bool operator==(unsigned other) const { return file == other; }
};
struct StringList;
struct StringIterator {
  FixedString *slot;
  StringIterator(FixedString *p) : slot(p) {}
  StringIterator(const StringList &a, unsigned index);
  ~StringIterator() {}
  bool operator!=(const StringIterator &it) const { return slot != it.slot; }
  StringIterator &operator++() {
    ++slot;
    return *this;
  }
};
struct StringList {
  void *header;
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  FixedString *data() const { return static_cast<FixedString *>(storage.data); }
  void clear() {
    if (data()) {
      FixedString *first = data();
      for (size_t i = count.size; i; --i, ++first)
        first->FUN_141b41e60();
      count.size = 0;
    }
  }
};

inline StringIterator::StringIterator(const StringList &a, unsigned index) {
  if (a.count.size == 0)
    slot = 0;
  else
    slot = a.data() + index;
}
struct NameFilter {
  const StringList *names;
  const unsigned *initialCount;
  const unsigned *hashes;
  const unsigned *index;
};
void FUN_140038090(StringList *list, const NameFilter &filter, bool unordered) {
  StringIterator it(!list->count.size ? 0 : list->data());
  unsigned status = 1;
  for (; it != StringIterator(*list, list->count.size) && status == 1;) {
    bool remove = false;
    if (filter.names->count.size <= (*filter.initialCount > 2 ? 2u : 1u)) {
      status = 0;
    } else {
      FileID hash;
      hash.FUN_141b6efc0(it.slot->FUN_141b41fe0());

      remove = hash.file == filter.hashes[*filter.index];
      status = 1;
    }
    if (remove) {
      if (unordered) {
        unsigned index = unsigned(it.slot - list->data());
        unsigned tail = list->count.size - index - 1;
        unsigned moved = tail < 1 ? tail : 1;
        list->data()[index].FUN_141b41e60();
        list->count.MoveItems(list->data(), index, list->count.size - moved,
                              moved, sizeof(FixedString));
        --list->count.size;
        it = StringIterator(!list->count.size ? 0 : list->data() + index);
      } else {
        unsigned index = unsigned(it.slot - list->data());
        if (list->count.size == 1) {
          list->clear();
        } else {
          list->data()[index].FUN_141b41e60();
          list->count.MoveItems(list->data(), index, index + 1,
                                list->count.size - index - 1,
                                sizeof(FixedString));
          --list->count.size;
        }
        it = StringIterator(!list->count.size ? 0 : list->data() + index);
      }
    } else {
      ++it;
    }
  }
}
}   // namespace f4m_140038090

// @f4 0x140038470
namespace f4m_140038470 {
struct SearchEntry
{
    void* value;
    uint8_t unknown008[0x8];
};

struct SearchArray
{
    SearchEntry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

int FUN_140038470(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].value == target->value)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace f4m_140038470

// @f4 0x1400384c0
namespace f4m_1400384c0 {
struct PointerEntry
{
    void* key;
    void* value;
};

struct PointerArray
{
    PointerEntry* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    int32_t FUN_1400384c0(void* const& key) const;
};

int32_t PointerArray::FUN_1400384c0(void* const& key) const
{
    int32_t result = -1;
    uint32_t index = 0;
    while (index < count && result == -1)
    {
        if (entries[index].key == key)
            result = static_cast<int32_t>(index);
        ++index;
    }
    return result;
}
}   // namespace f4m_1400384c0

// @f4 0x140038510
namespace f4m_140038510 {
struct Record
{
    uint64_t key;
    uint64_t value;
};

struct RecordArray
{
    Record* records;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
};

struct ArrayStorage
{
    void* heap;
    Record** records;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

extern const void* const DAT_142c49db8[];
extern const void* const DAT_142c496c8[];

struct AllocationFunctor
{
    const void* const* dispatch;
    ArrayStorage* storage;
};

uint32_t FUN_141b10d80(uint32_t* count, AllocationFunctor* allocator,
                      uint32_t capacity, uint32_t elementSize);
void FUN_141b41d70(Record** destination, const Record* record);

struct AppendVisitor
{
    ArrayStorage* destination;

    void Append(Record* source) const
    {
        ArrayStorage* storage = destination;
        uint32_t capacity = storage->capacity;
        uint32_t* count = &storage->count;
        AllocationFunctor allocator = { DAT_142c49db8, storage };
        uint32_t slot = FUN_141b10d80(count, &allocator, capacity, sizeof(Record*));
        allocator.dispatch = DAT_142c496c8;
        if (slot != uint32_t(-1))
        {
            if (Record** entry = storage->records + slot)
                FUN_141b41d70(entry, source);
        }
    }
};

uint32_t FUN_140038510(const RecordArray* source, const AppendVisitor* visitor)
{
    Record* first = 0;
    if (source->count)
        first = source->records;
    Record* end = 0;
    if (source->count)
        end = source->records + source->count;
    for (; first != end; ++first)
        visitor->Append(first);
    return 1;
}
}   // namespace f4m_140038510

// @f4 0x1400385d0
namespace f4m_1400385d0 {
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
bool FUN_1400385d0(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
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
}   // namespace f4m_1400385d0

// @f4 0x140038640
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140038640 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_140038640(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_140038640
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140038700
namespace f4m_140038700 {
struct Entry {
    void* field_00;
    void* data;
    void* flag;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

extern void FUN_140038f90(void* object);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void FUN_141b0f450(void* heap, void* state);
extern void FUN_141b0f2e0(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void FUN_140038700(Container* container, int unused, bool freeStorage)
{
    Entry* entries = container->entries;
    if (entries) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                --remaining;
                if (entry->flag) {
                    void* data = entry->data;
                    if (data) {
                        FUN_140038f90(data);
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        FUN_141b0f2e0(&DAT_1438cc980, data, false);
                    }
                    entry->flag = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* storage = container->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, storage, false);
            container->count = 0;
            container->entries = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_140038700

// @f4 0x140038800
namespace f4m_140038800 {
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
};

extern HashEntry* FUN_14003a580(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_140038800(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_14003a580(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b107a0(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140038800

// @f4 0x140038970
namespace f4m_140038970 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140038800(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_14003ac90(Object* object);

// Retries an operation until it succeeds.
void FUN_140038970(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140038800(object, object->field_20, value, id, arg, extra))
        FUN_14003ac90(object);
}
}   // namespace f4m_140038970

// @f4 0x140038a00
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_140038a00 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_140038a00(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_140038a00
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140038a70
namespace f4m_140038a70 {
extern "C" void FUN_14003b0a0(void* self, void* arg2, int zero);

void* FUN_140038a70(void* self, void* arg2)
{
    void* a2 = arg2;
    *(uint64_t*)((char*)self + 0x108) = 0;
    *(uint32_t*)((char*)self + 0x110) = 0;
    FUN_14003b0a0(self, a2, 0);
    return self;
}
}   // namespace f4m_140038a70

// @f4 0x140038ac0
namespace f4m_140038ac0 {
extern "C" void FUN_14003b0a0(void* self, void* arg2, int zero);

void* FUN_140038ac0(void* self, void* arg2)
{
    void* a2 = arg2;
    *(uint64_t*)((char*)self + 0x108) = 0;
    *(uint32_t*)((char*)self + 0x110) = 0;
    FUN_14003b0a0(self, a2, 0);
    return self;
}
}   // namespace f4m_140038ac0

// @f4 0x140038b10
namespace f4m_140038b10 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140038b10(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140038b10

// @f4 0x140038b30
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_140038b30 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_140038b30(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_140038b30
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140038c50
namespace f4m_140038c50 {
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

void* FUN_140038c50(void* apArg1)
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
}   // namespace f4m_140038c50

// @f4 0x140038e90
namespace f4m_140038e90 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
};

void FUN_141b41d70(void* object, void* source);

Object* FUN_140038e90(Object* object, Object* source)
{
    FUN_141b41d70(object, source);
    FUN_141b41d70(&object->unknown008, &source->unknown008);
    return object;
}
}   // namespace f4m_140038e90

// @f4 0x140038ec0
namespace f4m_140038ec0 {
extern "C" void FUN_141b41d70(void* a, void* b, void* c);
extern "C" void FUN_141b41d40(void* a, void* b);
void* FUN_140038ec0(void* a, void* b, void* c)
{
    FUN_141b41d70(a, b, c);
    FUN_141b41d40((char*)a + 8, c);
    return a;
}
}   // namespace f4m_140038ec0

// @f4 0x140038ef0
namespace f4m_140038ef0 {
struct Object
{
    uint8_t unknown000[8];
    void** elements;
    uint8_t unknown010[8];
    uint32_t count;
};

void FUN_141b41e60(void** element);
void FUN_141b114b0(Object* object);
void FUN_141b10fc0(uint32_t* field);

void FUN_140038ef0(Object* object)
{
    void** element = object->elements;
    if (element != NULL)
    {
        uint32_t count = object->count;
        for (uint32_t i = 0; i < count; ++i)
        {
            FUN_141b41e60(element);
            ++element;
        }
        FUN_141b114b0(object);
        object->count = 0;
    }
    FUN_141b10fc0(&object->count);
}
}   // namespace f4m_140038ef0

// @f4 0x140038f50
namespace f4m_140038f50 {
struct ObjectState_140038f50
{
    char pad00[0x108];
    uint64_t unk108;
};

void FUN_140038f50(ObjectState_140038f50* state)
{
    if (state->unk108 != 0)
        state->unk108 = 0;
}
}   // namespace f4m_140038f50

// @f4 0x140038f70
namespace f4m_140038f70 {
struct ObjectState
{
    char pad00[0x108];
    uint64_t unk108;
};

void FUN_140038f70(ObjectState* state)
{
    if (state->unk108 != 0)
        state->unk108 = 0;
}
}   // namespace f4m_140038f70

// @f4 0x140038f90
namespace f4m_140038f90 {
typedef void* ArrayEntry[2];

struct ArrayStorage : BSTArrayHeapAllocator, BSTArrayBase {};

extern "C" {
void FUN_141b41e60(void** entry);
void FUN_141b10fc0(BSTArrayBase* array);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);
}

// src: BSTArray allocator and base layout
void DestroyArrayStorage(ArrayStorage* self)
{
    ArrayEntry* entries = static_cast<ArrayEntry*>(self->data);
    if (entries) {
        uint32_t count = self->size;
        if (count) {
            size_t remaining = count;
            do {
                FUN_141b41e60(&(*entries)[1]);
                FUN_141b41e60(&(*entries)[0]);
                ++entries;
            } while (--remaining);
        }
        self->Deallocate();
        self->size = 0;
    }
    FUN_141b10fc0(self);
    FUN_141b11250(self);
}
}   // namespace f4m_140038f90
