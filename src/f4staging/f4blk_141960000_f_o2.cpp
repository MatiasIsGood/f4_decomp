// src/f4staging/f4blk_141960000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14196f020
namespace f4m_14196f020 {
int FUN_1416dc770(void* object, long long key);

struct Object_14196f020 {
    char unk00[0xc];
    int limit;  // 0c
};

// src: reasoned; writes whether FUN_1416dc770's value stays within the limit to *result and returns result (a second copy). Name unknown.
bool* FUN_14196f020(Object_14196f020* object, bool* result, long long key)
{
    *result = FUN_1416dc770(object, key) <= object->limit;
    return result;
}
}   // namespace f4m_14196f020

// @f4 0x14196f0f0
namespace f4m_14196f0f0 {
struct Entry_14196f0f0 {
    void* object;      
    uint32_t flags;    
    uint32_t unk0c;    
};

struct Container_14196f0f0 {
    Entry_14196f0f0* entries;  
    int count;                 
};

struct Target_14196f0f0 {
    char unk00[0x54];
    int value;                 
};

void FUN_14196f0f0(Container_14196f0f0* container, int amount)
{
    int index = 0;
    if (container->count > 0) {
        uint64_t offset = 0;
        do {
            Entry_14196f0f0* base = container->entries;
            uint32_t shift = *(uint32_t*)((char*)base + offset + 8) * 2;
            int slot = (9 >> shift) & 3;
            void* object = *(void**)((char*)base + offset);
            Target_14196f0f0* target = *(Target_14196f0f0**)((char*)object + slot * 8 + 0x10);
            target->value += amount;
            ++index;
            offset += 0x10;
        } while (index < container->count);
    }
}
}   // namespace f4m_14196f0f0

// @f4 0x14196f200
namespace f4m_14196f200 {
// Source-level names for the lookup structures.

struct LookupKey
{
    uint64_t first;
    uint64_t second;
};

struct LookupEntry
{
    uint64_t first;
    uint64_t second;
    uint64_t unused0;
    uint64_t unused1;
    uint64_t unused2;
};

struct LookupList
{
    LookupEntry* data;
    int32_t count;
};

// FUN_14196f200: linear search for a key that matches an entry's two
// quadwords in either order, starting at the given index.
int FUN_14196f200(LookupList* list, const LookupKey* key, int start, int end)
{
    if (end < 0)
        end = list->count;

    for (int i = start; i < end; ++i)
    {
        const LookupEntry& entry = list->data[i];
        if (key->first == entry.first && key->second == entry.second)
            return i;
        if (key->first == entry.second && key->second == entry.first)
            return i;
    }
    return -1;
}
}   // namespace f4m_14196f200

// @f4 0x14196f310
namespace f4m_14196f310 {
extern uint8_t DAT_14382a4d0[]; // the heap allocator

// src: reasoned (a 32-byte entry keyed at 0x10)
struct Entry_14196f310
{
    Entry_14196f310()
    {
        unk18 = NULL;
        unk08 = NULL;
        unk00 = NULL;
    }

    void*    unk00; // 0x00
    void*    unk08; // 0x08
    void*    key;   // 0x10
    void*    unk18; // 0x18
};

// src: modding community (hkArray)
struct hkArray_14196f310
{
    Entry_14196f310* data;             // 0x00
    int32_t          size;             // 0x08
    int32_t          capacityAndFlags; // 0x0C
};

void FUN_1414d7200(void* allocator, hkArray_14196f310* array, int32_t itemSize); // grows the array

// src: reasoned (buckets of entries)
struct BucketMap_14196f310
{
    Entry_14196f310* FUN_14196f310(const Entry_14196f310& entry);

    hkArray_14196f310* buckets;    // 0x00
    uint32_t           numBuckets; // 0x08
    uint32_t           unk0C;
    int32_t            count;      // 0x10
};

// Adds the entry to its key's bucket; returns the stored copy.
Entry_14196f310* BucketMap_14196f310::FUN_14196f310(const Entry_14196f310& entry)
{
    void* key = entry.key;
    ++count;
    int32_t index = (uint32_t)(uintptr_t)key % numBuckets;
    hkArray_14196f310& bucket = buckets[index];
    if (bucket.size == (bucket.capacityAndFlags & 0x3FFFFFFF))
        FUN_1414d7200(DAT_14382a4d0, &bucket, sizeof(Entry_14196f310));
    new (&bucket.data[bucket.size]) Entry_14196f310();
    Entry_14196f310& dest = bucket.data[bucket.size++];
    dest = entry;
    return &bucket.data[bucket.size - 1];
}
}   // namespace f4m_14196f310

// @f4 0x14196f3c0
namespace f4m_14196f3c0 {
struct Elem_14196f3c0
{
    uint64_t a;     // 0x00
    uint64_t b;     // 0x08
    uint64_t c;     // 0x10
    uint64_t d;     // 0x18

    Elem_14196f3c0() throw() { d = 0; b = 0; a = 0; }
};

struct Bucket_14196f3c0
{
    Elem_14196f3c0* data;       // 0x00
    int size;                   // 0x08
    uint32_t capacityAndFlags;  // 0x0c
};

extern char DAT_14382a4d0;
void FUN_1414d7200(void* allocator, Bucket_14196f3c0* bucket, int elemSize);

struct Table_14196f3c0
{
    Bucket_14196f3c0* buckets;  // 0x00
    uint32_t bucketCount;       // 0x08
    uint32_t count;             // 0x0c
    uint32_t pad10;

    Elem_14196f3c0* FUN_14196f3c0(uint32_t hash, const Elem_14196f3c0* item);
};

Elem_14196f3c0* Table_14196f3c0::FUN_14196f3c0(uint32_t hash, const Elem_14196f3c0* item)
{
    ++pad10;
    Bucket_14196f3c0* bucket = &buckets[(int)(hash % bucketCount)];
    if (bucket->size == (int)(bucket->capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, bucket, 0x20);
    Elem_14196f3c0* slot = &bucket->data[bucket->size];
    if (slot)
        new (slot) Elem_14196f3c0();
    Elem_14196f3c0* dst = &bucket->data[bucket->size];
    ++bucket->size;
    *dst = *item;
    return &bucket->data[bucket->size - 1];
}
}   // namespace f4m_14196f3c0

// @f4 0x14196f470
namespace f4m_14196f470 {
extern "C" unsigned char DAT_14382a4d0[];
extern "C" void FUN_1414d7200(void*, void*, int);

struct Object {
    void* buckets;
    int32_t bucketCount;
    int32_t padC;
    int32_t numItems;
};

struct Entry {
    uint64_t m0;
    uint64_t m8;
    uint64_t m10;
    uint64_t m18;
    uint64_t m20;
};

struct Bucket {
    Entry* data;
    int32_t size;
    uint32_t capacityAndFlags;
};

Entry* FUN_14196f470(Object* table, uint32_t hash, const Entry* value)
{
    table->numItems++;
    Bucket* bucket = (Bucket*)((uint8_t*)table->buckets + (uint64_t)(int64_t)(int32_t)(hash % (uint32_t)table->bucketCount) * 16);
    if (bucket->size == (int32_t)(bucket->capacityAndFlags & 0x3fffffff)) {
        FUN_1414d7200(&DAT_14382a4d0, bucket, 40);
    }
    Entry* newEntry = (Entry*)((uint8_t*)bucket->data + (uint64_t)(int64_t)bucket->size * 40);
    if (newEntry != nullptr) {
        newEntry->m0 = 0;
        newEntry->m8 = 0;
        newEntry->m10 = 0;
        *(uint32_t*)((uint8_t*)newEntry + 0x18) = 0;
        *(uint32_t*)((uint8_t*)newEntry + 0x20) = 0;
    }
    Entry* dst = (Entry*)((uint8_t*)bucket->data + (uint64_t)(int64_t)bucket->size * 40);
    bucket->size = bucket->size + 1;
    dst->m0 = value->m0;
    dst->m8 = value->m8;
    dst->m10 = value->m10;
    dst->m18 = value->m18;
    dst->m20 = value->m20;
    return (Entry*)((uint8_t*)bucket->data + (uint64_t)(int64_t)(bucket->size - 1) * 40);
}
}   // namespace f4m_14196f470

// @f4 0x14196f540
namespace f4m_14196f540 {
// Spatial hash insert: hashes the item's position (bit patterns of x, y, z) to a bucket, appends the 16-byte item to
// that bucket's array (growing it through the container heap allocator when full) and returns the stored copy.

struct HashItem
{
	const float* position;  // 00
	uint64_t data;          // 08
};

struct Bucket
{
	HashItem& ExpandOne() { return data[size++]; }

	HashItem* data;              // 00
	int32_t size;                // 08
	int32_t capacityAndFlags;    // 0C
};

struct hkContainerHeapAllocator;
extern hkContainerHeapAllocator DAT_14382a4d0;

void FUN_1414d7200(hkContainerHeapAllocator* a_allocator, Bucket* a_array, int32_t a_elementSize);

union PositionKey
{
	float f[3];
	uint32_t bits[3];
};

struct SpatialHash
{
	HashItem* FUN_14196f540(const HashItem& a_item);

	Bucket* buckets;      // 00
	uint32_t numBuckets;  // 08
	uint32_t unk0C;       // 0C
	int32_t count;        // 10
};

HashItem* SpatialHash::FUN_14196f540(const HashItem& a_item)
{
	PositionKey key;
	key.f[0] = a_item.position[0];
	key.f[1] = a_item.position[1];
	key.f[2] = a_item.position[2];
	++count;
	uint32_t hash = (key.bits[0] * 0x402E2F4B) ^ (key.bits[1] * 0x4037BAD5) ^ (key.bits[2] * 0x728EEBF3);
	Bucket* bucket = &buckets[static_cast<int32_t>(hash % numBuckets)];
	if (bucket->size == (bucket->capacityAndFlags & 0x3FFFFFFF))
		FUN_1414d7200(&DAT_14382a4d0, bucket, sizeof(HashItem));
	bucket->ExpandOne() = a_item;
	return &bucket->data[bucket->size - 1];
}
}   // namespace f4m_14196f540

// @f4 0x14196f610
namespace f4m_14196f610 {
extern "C" void FUN_1414d7200(void* a, void* b, uint32_t c);
extern "C" float DAT_14382a4d0;

struct Cls_14196f610 {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

struct Entry_14196f610 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Bucket_14196f610 {
    Entry_14196f610* data;
    uint32_t count;
    uint32_t flags;
};

extern "C" Entry_14196f610* FUN_14196f610(Cls_14196f610* self, uint32_t key, Entry_14196f610* value)
{
    ++self->unk10;
    uint32_t idx = key % self->unk08;
    int64_t off = static_cast<int64_t>(static_cast<int32_t>(idx)) * 16;
    Bucket_14196f610* bucket = reinterpret_cast<Bucket_14196f610*>(
        static_cast<uint8_t*>(self->unk00) + off);
    uint32_t masked = bucket->flags & 0x3FFFFFFF;
    if (bucket->count == masked) {
        FUN_1414d7200(&DAT_14382a4d0, bucket, 0x10);
    }
    int32_t n = static_cast<int32_t>(bucket->count);
    Entry_14196f610* slot = reinterpret_cast<Entry_14196f610*>(
        reinterpret_cast<uint8_t*>(bucket->data) + static_cast<int64_t>(n) * 16);
    bucket->count = static_cast<uint32_t>(n + 1);
    slot->unk00 = value->unk00;
    slot->unk08 = value->unk08;
    int32_t last = static_cast<int32_t>(bucket->count) - 1;
    return reinterpret_cast<Entry_14196f610*>(
        reinterpret_cast<uint8_t*>(bucket->data) + static_cast<int64_t>(last) * 16);
}
}   // namespace f4m_14196f610

// @f4 0x14196f6f0
namespace f4m_14196f6f0 {
struct Arg3;
struct Arg2;

struct Arg3
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
};

struct Arg2
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
};

void FUN_14196f790(unsigned __int64, unsigned __int64, unsigned int, unsigned int, unsigned int, unsigned int, unsigned char, unsigned __int64);

unsigned __int64 FUN_14196f6f0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* apArg2, Arg3* apArg3, unsigned char auiArg4, unsigned __int64 auiArg5)
{
	FUN_14196f790(auiArg0, auiArg1, apArg2->u10, apArg2->u14, apArg3->u10, apArg3->u14, (unsigned char)((unsigned char)auiArg4), auiArg5);
	return auiArg1;
}
}   // namespace f4m_14196f6f0

// @f4 0x14196f740
namespace f4m_14196f740 {
struct QueryResult;
struct QueryOptions;

struct GridPosition
{
    struct Coordinates
    {
        int32_t x;
        int32_t y;
    };

    static const size_t CoordinatesOffset = 0x10;

    const Coordinates& GetCoordinates() const
    {
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<const Coordinates*>(storage + CoordinatesOffset);
    }
};

struct GridQuery
{
    QueryResult* FUN_14196f740(QueryResult* result, const GridPosition* start,
                              const GridPosition* destination, bool allowPartial,
                              const QueryOptions* options);
};

void FUN_14196f790(GridQuery* query, QueryResult* result, int32_t startX, int32_t startY,
                   int32_t destinationX, int32_t destinationY, bool allowPartial,
                   const QueryOptions* options);

QueryResult* GridQuery::FUN_14196f740(QueryResult* result, const GridPosition* start,
                                     const GridPosition* destination, bool allowPartial,
                                     const QueryOptions* options)
{
    FUN_14196f790(this, result, start->GetCoordinates().x, start->GetCoordinates().y,
                  destination->GetCoordinates().x, destination->GetCoordinates().y,
                  allowPartial, options);
    return result;
}
}   // namespace f4m_14196f740
