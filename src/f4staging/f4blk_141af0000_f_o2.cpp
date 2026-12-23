// src/f4staging/f4blk_141af0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTEventSink.h"
#include <type_traits>
#include "MemoryManager.h"

// @f4 0x141aff040
namespace f4m_141aff040 {
struct ScatterEntry
{
    uint32_t key;    // 00
    uint32_t value;  // 04
    ScatterEntry* next;  // 08
};

struct ScatterTable
{
    uint32_t unk00;          // 00
    uint32_t capacity;       // 04
    uint32_t freeCount;      // 08
    uint32_t freeOffset;     // 0C
    uint64_t unk10;          // 10
    void* allocator;         // 18
    ScatterEntry* entries;   // 20
};

typedef void (*ScatterEntryFunc)(ScatterEntry* entry, uint32_t* value);

void FUN_141b14580(void* allocator, void* memory);

void FUN_141aff040(ScatterTable* table, ScatterEntryFunc func, bool release)
{
    ScatterEntry* entry = table->entries;
    if (entry) {
        uint32_t count = table->capacity;
        while (count--) {
            if (entry->next) {
                func(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (release) {
            FUN_141b14580(table->allocator, table->entries);
            table->capacity = 0;
            table->entries = 0;
        }
    } else {
        table->capacity = 0;
    }
    table->freeCount = table->capacity;
    table->freeOffset = table->capacity;
}
}   // namespace f4m_141aff040

// @f4 0x141aff0e0
namespace f4m_141aff0e0 {
struct HashEntry
{
    uint32_t key;
    uint32_t value;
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

extern HashEntry* FUN_141b00220(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uint32_t* value)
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
bool FUN_141aff0e0(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uint32_t* value)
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
                HashEntry* freeEntry = FUN_141b00220(table, entries);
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
}   // namespace f4m_141aff0e0

// @f4 0x141aff250
namespace f4m_141aff250 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_141aff0e0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_141b00500(Object* object);

// Retries an operation until it succeeds.
void FUN_141aff250(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_141aff0e0(object, object->field_20, value, id, arg, extra))
        FUN_141b00500(object);
}
}   // namespace f4m_141aff250

// @f4 0x141aff350
namespace f4m_141aff350 {
struct InitializedOwner141aff350 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner141aff350* FUN_141aff350(InitializedOwner141aff350* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_141aff350

// @f4 0x141aff380
namespace f4m_141aff380 {
struct InitializedOwner141aff380 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner141aff380* FUN_141aff380(InitializedOwner141aff380* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_141aff380

// @f4 0x141aff3e0
namespace f4m_141aff3e0 {
void FUN_141aff470(void* apThis);

void* FUN_141aff3e0(void* apThis)
{
	FUN_141aff470(apThis);
	return apThis;
}
}   // namespace f4m_141aff3e0

// @f4 0x141aff410
namespace f4m_141aff410 {
void FUN_141aff470(void*);

void* FUN_141aff410(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_141aff470(ptr);
    return apArg1;
}
}   // namespace f4m_141aff410

// @f4 0x141aff430
namespace f4m_141aff430 {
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

void* FUN_141aff430(void* apArg1)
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
}   // namespace f4m_141aff430

// @f4 0x141aff470
namespace f4m_141aff470 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_143842ed8;
extern void FUN_141b0f450(MemoryManager* mgr, int32_t* initFlag);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_141aff470 {
    uint64_t payload[1];
    ScrapEntry_141aff470* next;
};

struct ScrapStorage_141aff470 {
    ScrapHeap* heap;
    ScrapEntry_141aff470* entries;

    ScrapStorage_141aff470() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_141aff470 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_141aff470 storage;

    void ClearEntries() {
        ScrapEntry_141aff470* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x10)
    ScrapTable_141aff470(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_141aff470(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_141aff470::ScrapTable_141aff470(uint32_t initialSize)
    : capacity(CalcPow2Cap_141aff470(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_143842ed8),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_141aff470*>(FUN_141b13f70(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_141aff470), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_141aff470

// @f4 0x141aff5b0
namespace f4m_141aff5b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_141aff5b0(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_141aff5b0

// @f4 0x141aff5f0
namespace f4m_141aff5f0 {
void FUN_141aff470(void*);

void* FUN_141aff5f0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_141aff470(ptr);
    return apArg1;
}
}   // namespace f4m_141aff5f0

// @f4 0x141aff6e0
namespace f4m_141aff6e0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_141aff6e0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_141aff6e0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_141aff6e0

// @f4 0x141aff710
namespace f4m_141aff710 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_141aff710();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_141aff710()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_141aff710

// @f4 0x141aff7a0
namespace f4m_141aff7a0 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);
void FUN_141b13890(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    FUN_141b138c0(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void FUN_141aff7a0(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    FUN_141b13890(arena);
}
}   // namespace f4m_141aff7a0

// @f4 0x141aff8c0
namespace f4m_141aff8c0 {
struct HashEntry
{
	uint32_t key;
	uint32_t value;
	HashEntry* next;
};

struct HashTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	HashEntry* sentinel;
	void* allocator;
	HashEntry* entries;
};

void FUN_141b00370(HashEntry* entry, uint32_t* value);
void FUN_141b14580(void* allocator, HashEntry* entries);

// Destroys every used entry, frees the entry block and resets the counts.
void FUN_141aff8c0(HashTable* table)
{
	HashEntry* entry = table->entries;
	if (entry)
	{
		uint32_t remaining = table->capacity;
		while (remaining)
		{
			--remaining;
			if (entry->next)
			{
				FUN_141b00370(entry, &entry->value);
				entry->next = NULL;
			}
			++entry;
		}
		FUN_141b14580(table->allocator, table->entries);
		table->capacity = 0;
		table->freeCount = 0;
		table->entries = NULL;
	}
	else
	{
		table->capacity = 0;
		table->freeCount = 0;
	}
	table->freeOffset = 0;
}
}   // namespace f4m_141aff8c0

// @f4 0x141aff990
namespace f4m_141aff990 {
struct MemoryManager;
struct AudioResource
{
    long references;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141af7390(AudioResource* resource);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* buffer, bool aligned);

struct AudioResourceReference
{
    AudioResource* resource;

    void FUN_141aff990();
};

void AudioResourceReference::FUN_141aff990()
{
    AudioResource* held = resource;
    if (held && !_InterlockedDecrement(&held->references))
    {
        FUN_141af7390(held);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, held, false);
    }
}
}   // namespace f4m_141aff990

// @f4 0x141aff9f0
namespace f4m_141aff9f0 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted141aff9f0 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer141aff9f0 {
    RefCounted141aff9f0* object;

    SmartPointer141aff9f0* FUN_141aff9f0(const SmartPointer141aff9f0& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer141aff9f0* SmartPointer141aff9f0::FUN_141aff9f0(const SmartPointer141aff9f0& other)
{
    RefCounted141aff9f0* newObject = other.object;
    RefCounted141aff9f0* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_141aff9f0

// @f4 0x141affa30
namespace f4m_141affa30 {
struct SharedResource
{
    volatile long references;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int32_t*);
void FUN_141b0f2e0(MemoryManager*, void*, bool);
void FUN_141af7390(SharedResource* resource);

struct ResourcePtr
{
    SharedResource* resource;

    ResourcePtr& FUN_141affa30(const ResourcePtr& source);
};

ResourcePtr& ResourcePtr::FUN_141affa30(const ResourcePtr& source)
{
    SharedResource* replacement = source.resource;
    SharedResource* previous = resource;
    if (replacement != previous)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->references);
        resource = replacement;
        if (previous && !_InterlockedDecrement(&previous->references))
        {
            FUN_141af7390(previous);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, previous, false);
        }
    }
    return *this;
}
}   // namespace f4m_141affa30

// @f4 0x141affab0
namespace f4m_141affab0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

struct Shared_FUN_141af7390 {
    ~Shared_FUN_141af7390() throw();
    volatile long refCount;
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }
};

struct Ptr_FUN_141affab0 {
    Shared_FUN_141af7390* object;
    Ptr_FUN_141affab0* FUN_141affab0(Shared_FUN_141af7390* other);
};

Ptr_FUN_141affab0* Ptr_FUN_141affab0::FUN_141affab0(Shared_FUN_141af7390* other)
{
    Shared_FUN_141af7390* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            delete old;
        }
    }
    return this;
}
}   // namespace f4m_141affab0

// @f4 0x141affc70
namespace f4m_141affc70 {
uint64_t FUN_141afef00(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_141affc70(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    return FUN_141afef00(value2, arg2, arg3, arg4);
}
}   // namespace f4m_141affc70

// @f4 0x141affc7c
namespace f4m_141affc7c {
// src: RTTI BSXAudio2GameSound base classes
struct BSXAudio2StreamEvent;

class BSGameSound
{
public:
    virtual ~BSGameSound();

private:
    // The stream event sink follows the primary sound object.
    std::aligned_storage<0xD0 - sizeof(void*), 8>::type soundState;
};

static_assert(sizeof(BSGameSound) == 0xD0, "Unexpected size of the primary sound base");

// src: RTTI BSXAudio2GameSound
// src: PC_PDB_2019 0x141affc7c
// The secondary destructor adjusts the sink to the complete sound object.
class BSXAudio2GameSound : public BSGameSound, public BSTEventSink<BSXAudio2StreamEvent>
{
public:
    virtual ~BSXAudio2GameSound();
};

BSXAudio2GameSound::~BSXAudio2GameSound()
{
}
}   // namespace f4m_141affc7c

// @f4 0x141affc90
namespace f4m_141affc90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct BSXAudio2StreamEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBSXAudio2StreamEvent@@@@)
template <>
class BSTEventSink<BSXAudio2StreamEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSXAudio2StreamEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSXAudio2StreamEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BSXAudio2StreamEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141affc90

// @f4 0x141affce0
namespace f4m_141affce0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141afad90(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141affce0(void* apArg1, int apArg2)
{
    FUN_141afad90(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141affce0

// @f4 0x141affd40
namespace f4m_141affd40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141af7390(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141affd40(void* apArg1, int apArg2)
{
    FUN_141af7390(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141affd40

// @f4 0x141affdb0
namespace f4m_141affdb0 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** FUN_141b006a0(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t FUN_141affdb0(PointerBlockPool* pool, void* const* value)
{
    void** slot = FUN_141b006a0(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_141affdb0

// @f4 0x141affe00
namespace f4m_141affe00 {
struct Cls_141affe00 {
    void** vtable;
};

extern "C" void FUN_141affe00(Cls_141affe00* self, void* arg)
{
    void** argVtable = *reinterpret_cast<void***>(arg);
    uint32_t eax = reinterpret_cast<uint32_t(*)(void*)>(argVtable[1])(arg);
    void** selfVtable = self->vtable;
    uint32_t ebx = eax;
    uint32_t eax2 = reinterpret_cast<uint32_t(*)(void*)>(selfVtable[0x78 / 8])(self);
    if (eax2 == ebx) {
        void** selfVtable2 = self->vtable;
        reinterpret_cast<void(*)(void*, void*)>(selfVtable2[0x90 / 8])(self, arg);
    }
}
}   // namespace f4m_141affe00

// @f4 0x141affe50
namespace f4m_141affe50 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_141affe50(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_141affe50

// @f4 0x141affec0
namespace f4m_141affec0 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        FUN_141b138c0(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void FUN_141affec0(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_141affec0
