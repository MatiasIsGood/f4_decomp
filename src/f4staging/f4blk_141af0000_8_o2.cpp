// src/f4staging/f4blk_141af0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <intrin.h>

// @f4 0x141af8060
namespace f4m_141af8060 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool FUN_141af8060(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_141af8060

// @f4 0x141af80d0
namespace f4m_141af80d0 {
struct BSTEventSinkBSXAudio2StreamEvent;  // BSTEventSink<BSXAudio2StreamEvent>

// BSTArray<BSTEventSink<BSXAudio2StreamEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSXAudio2StreamEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSXAudio2StreamEvent>*, BSTEventSink<BSXAudio2StreamEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSXAudio2StreamEventEqualFunctor {
    bool operator()(const BSTEventSinkBSXAudio2StreamEvent* a, const BSTEventSinkBSXAudio2StreamEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSXAudio2StreamEventPtrArray& array, BSTEventSinkBSXAudio2StreamEvent*& key, BSTEventSinkBSXAudio2StreamEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSXAudio2StreamEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141af80d0

// @f4 0x141af8130
namespace f4m_141af8130 {
struct BSTEventSinkBSXAudio2StreamEvent;  // BSTEventSink<BSXAudio2StreamEvent>

// BSTArray<BSTEventSink<BSXAudio2StreamEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSXAudio2StreamEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSXAudio2StreamEventPtrArray& array, BSTEventSinkBSXAudio2StreamEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSXAudio2StreamEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141af8130

// @f4 0x141af8190
namespace f4m_141af8190 {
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

void FUN_141af8190(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_141af8190

// @f4 0x141af8250
namespace f4m_141af8250 {
struct OwnedObject;
void FUN_141b0f2e0(uint64_t*,OwnedObject*,int);
void FUN_141b0f450(uint64_t*, int*);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

struct PairObject_141af8250 {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

struct PairEntry_141af8250 {
    void* key;
    PairObject_141af8250* object;
    int64_t unk10;
};

struct PairTable_141af8250 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    PairEntry_141af8250* entries;
};

int FUN_141af8250(PairTable_141af8250* self, void* unused, bool freeAll)
{
    PairEntry_141af8250* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                PairObject_141af8250* object = entry->object;
                void* inner = object->unk10;
                if (DAT_1438cce00 != 2)
                {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, (OwnedObject*)inner, 0);
                if (DAT_1438cce00 != 2)
                {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, (OwnedObject*)object, 0);
                entry->unk10 = 0;
            }
            ++entry;
        }
        if (freeAll)
        {
            PairEntry_141af8250* released = self->entries;
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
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
}   // namespace f4m_141af8250

// @f4 0x141af8380
namespace f4m_141af8380 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_141af99e0(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_141af8380(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_141af8380(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_141af99e0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141af8380

// @f4 0x141af84f0
namespace f4m_141af84f0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141afa3a0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141af8380(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141af84f0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141af8380(table, table->entries, keyHash, key, value, extra)) {
        FUN_141afa3a0(table);
    }
}
}   // namespace f4m_141af84f0

// @f4 0x141af8580
namespace f4m_141af8580 {
int FUN_141af7d10(void* object, void* value);
void FUN_141af9af0(void* object, int index, void* value);

int FUN_141af8580(void* object, void* value)
{
    int index = FUN_141af7d10(object, value);
    if (index != -1)
        FUN_141af9af0(object, index, value);
    return index;
}
}   // namespace f4m_141af8580

// @f4 0x141af85e0
namespace f4m_141af85e0 {
void FUN_141b10d00(void*);

void* FUN_141af85e0(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace f4m_141af85e0

// @f4 0x141af8610
namespace f4m_141af8610 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141af8610: construct the array allocator and base, then return it.
void* FUN_141af8610(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141af8610

// @f4 0x141af8630
namespace f4m_141af8630 {
extern "C" {
    void FUN_141b10d00(void* param);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint32_t unk_field_6;
};

TargetObject* FUN_141af8630(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    FUN_141b10d00((uint8_t*)self + 0x30);
    return self;
}
}   // namespace f4m_141af8630

// @f4 0x141af86d0
namespace f4m_141af86d0 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141AF86D0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141AF86D0();
};

// Starts unlocked with empty lists.
LockedLists141AF86D0::LockedLists141AF86D0() : flag(false)
{
}
}   // namespace f4m_141af86d0

// @f4 0x141af8840
namespace f4m_141af8840 {
void FUN_141b10d00(void*);

void* FUN_141af8840(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace f4m_141af8840

// @f4 0x141af8870
namespace f4m_141af8870 {
extern "C" {
    void FUN_141b10d00(void* param);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint32_t unk_field_6;
};

TargetObject* FUN_141af8870(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    FUN_141b10d00((uint8_t*)self + 0x30);
    return self;
}
}   // namespace f4m_141af8870

// @f4 0x141af89b0
namespace f4m_141af89b0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace RiffFile {
struct XAudio2CompatibleFormat;
}

namespace RiffFile {
// The chunks read from the header of a RIFF sound file.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class RiffMetaData {
public:
    RiffMetaData(XAudio2CompatibleFormat& format);

    XAudio2CompatibleFormat* format;
    BSTArray cuePoints;
    void* data;
    uint64_t dataSize;
    void* loopData;
    uint32_t loopCount;
};

// src: modding community (Buffout 4 PDB)
RiffMetaData::RiffMetaData(XAudio2CompatibleFormat& format) : format(&format), data(0), dataSize(0), loopData(0), loopCount(0)
{
}
}
}   // namespace f4m_141af89b0

// @f4 0x141af8a40
namespace f4m_141af8a40 {
namespace BSResource {
class ID
{
public:
	ID(const char* a_name);
	uint32_t file;
	uint32_t extension;
	uint32_t directory;
};
}

template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
	uint32_t capacity : 31;
	uint32_t local : 1;
	union {
		void* heap;
		char buffer[N];
	};
	BSTSmallArrayHeapAllocator() : capacity(0), local(1) {}
	void* GetData() { return local ? (void*)buffer : heap; }
};

struct IdArray
{
	BSTSmallArrayHeapAllocator<36> allocator;
	BSTArrayBase base;
};

extern IdArray DAT_143842d08;

// src: reasoned name (constructor at 0x141af8a40): a resource id that records itself in the global id list when it is made.
class RegisteredId : public BSResource::ID
{
public:
	RegisteredId(const char* a_name);
};

RegisteredId::RegisteredId(const char* a_name) : BSResource::ID(a_name)
{
	BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<36> > functor(&DAT_143842d08.allocator);
	uint32_t index = DAT_143842d08.base.AddUninitialized(functor, DAT_143842d08.allocator.capacity, sizeof(BSResource::ID));
	if (index != 0xffffffff) {
		BSResource::ID* slot = (BSResource::ID*)DAT_143842d08.allocator.GetData() + index;
		if (slot)
			*slot = *this;
	}
}
}   // namespace f4m_141af8a40

// @f4 0x141af8b70
namespace f4m_141af8b70 {
// The storage of a small array: inline while the top capacity bit is set, otherwise on the heap.
struct SmallArrayAllocator141af8b70 {
    uint32_t capacity;
    union {
        void* heapData;
        uint8_t localData[0x20];
    };

    void* GetData() { return (capacity & 0x80000000) ? localData : heapData; }
};

struct SmallArray141af8b70 {
    SmallArrayAllocator141af8b70 allocator;
    BSTArrayBase count;
};

void FUN_141b11be0(SmallArrayAllocator141af8b70* allocator);
void FUN_141b10fc0(BSTArrayBase* array);

// src: reasoned name (destroys a small array of trivially destructible items)
void FUN_141af8b70(SmallArray141af8b70* array)
{
    if (array->allocator.GetData()) {
        FUN_141b11be0(&array->allocator);
        array->count.size = 0;
    }
    FUN_141b10fc0(&array->count);
}
}   // namespace f4m_141af8b70

// @f4 0x141af8bb0
namespace f4m_141af8bb0 {
struct BSTEventSinkBSXAudio2StreamEvent;  // BSTEventSink<BSXAudio2StreamEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSXAudio2StreamEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSXAudio2StreamEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141af8bb0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSXAudio2StreamEventPtrArray::FUN_141af8bb0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141af8bb0

// @f4 0x141af8bf0
namespace f4m_141af8bf0 {
// FUN_141af8bf0: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141af8bf0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141af8bf0 {
    void FUN_141af8bf0();

    SmallArrayAllocator_141af8bf0 allocator;  // 00
    BSTArrayBase              base;       // 30
};

void SmallArray_141af8bf0::FUN_141af8bf0()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_141af8bf0

// @f4 0x141af8c80
namespace f4m_141af8c80 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_141af8c80(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_141af8c80

// @f4 0x141af8d50
namespace f4m_141af8d50 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_141af9be0(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_141af8d50(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_141af9be0(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_141af8d50

// @f4 0x141af8e50
namespace f4m_141af8e50 {
// FUN_141af8e50: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141af8e50 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141af8e50 {
    void FUN_141af8e50();

    SmallArrayAllocator_141af8e50 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_141af8e50::FUN_141af8e50()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_141af8e50

// @f4 0x141af8e90
namespace f4m_141af8e90 {
// FUN_141af8e90: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141af8e90 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141af8e90 {
    void FUN_141af8e90();

    SmallArrayAllocator_141af8e90 allocator;  // 00
    BSTArrayBase              base;       // 30
};

void SmallArray_141af8e90::FUN_141af8e90()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_141af8e90

// @f4 0x141af8ee0
namespace f4m_141af8ee0 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void FUN_141b10fc0(BSTArrayBase* apThis);
void FUN_141b11250(BSTArrayHeapAllocator* apThis);

void FUN_141af8ee0(char* apThis)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	if (pArray->kAlloc.data)
	{
		pArray->kAlloc.Deallocate();
		pArray->kBase.size = 0;
	}
	FUN_141b10fc0(&pArray->kBase);
	FUN_141b11250(&pArray->kAlloc);
}
}   // namespace f4m_141af8ee0

// @f4 0x141af8f30
namespace f4m_141af8f30 {
// BSResource::StreamBase layout and vftable.  // src: PDB 1.10.155
struct StreamVftable
{
    void (__fastcall *dtr)(void *pThis, int deleteFlag);
};

struct AsyncStream
{
    StreamVftable *vftable; // +0x0
    long           uiTotalSize; // +0x8
    long           uiFlags;     // +0xc
};

struct SmartPtr
{
    AsyncStream *pPtr; // +0x0
};

// BSTSmartPointer<BSResource::AsyncStream,BSTSmartPointerIntrusiveRefCount>::operator=  // src: PDB 1.10.155
SmartPtr *FUN_141af8f30(SmartPtr *pThis, AsyncStream *apRhs)
{
    AsyncStream *pOld = pThis->pPtr;
    if (apRhs != pOld)
    {
        if (apRhs != nullptr)
        {
            long uiFlags = apRhs->uiFlags;
            long prevFlags;
            do
            {
                prevFlags = uiFlags;
                uiFlags = _InterlockedCompareExchange(&apRhs->uiFlags, uiFlags + 0x1000, uiFlags);
            } while (uiFlags != prevFlags);
        }
        pThis->pPtr = apRhs;
        if (pOld != nullptr)
        {
            long uiFlags = pOld->uiFlags;
            long prevFlags;
            long newFlags;
            do
            {
                prevFlags = uiFlags;
                newFlags = uiFlags - 0x1000;
                uiFlags = _InterlockedCompareExchange(&pOld->uiFlags, newFlags, uiFlags);
            } while (uiFlags != prevFlags);
            if ((newFlags & 0xfffff000) == 0)
            {
                pOld->vftable->dtr(pOld, 1);
            }
        }
    }
    return pThis;
}
}   // namespace f4m_141af8f30
