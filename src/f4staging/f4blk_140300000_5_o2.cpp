// src/f4staging/f4blk_140300000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSimpleList.h"

// @f4 0x140305000
namespace f4m_140305000 {
void* FUN_140305000(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_140305000

// @f4 0x140305010
namespace f4m_140305010 {
struct Obj { char m_pad[1]; };
Obj* FUN_140305010(Obj* self) { return (Obj*)((char*)self + 0x80); }
}   // namespace f4m_140305010

// @f4 0x140305020
namespace f4m_140305020 {
void* FUN_140305020(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_140305020

// @f4 0x140305030
namespace f4m_140305030 {
struct Obj { char m_pad[1]; };
Obj* FUN_140305030(Obj* self) { return (Obj*)((char*)self + 0x80); }
}   // namespace f4m_140305030

// @f4 0x140305040
namespace f4m_140305040 {
class NiAVObject {
public:
    bool FUN_140305040();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::FUN_140305040()
{
    return flags == 0;
}
}   // namespace f4m_140305040

// @f4 0x140305050
namespace f4m_140305050 {
class NiAVObject {
public:
    bool FUN_140305050();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::FUN_140305050()
{
    return flags == 0;
}
}   // namespace f4m_140305050

// @f4 0x140305060
namespace f4m_140305060 {
class NiAVObject {
public:
    bool FUN_140305060();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::FUN_140305060()
{
    return flags == 0;
}
}   // namespace f4m_140305060

// @f4 0x140305070
namespace f4m_140305070 {
// An object with packed flags at +0x108.  src: reasoned name
struct Flags {
    char unknown000[0x108];
    uint64_t bits;

    uint32_t FUN_140305070() const;
};

// The 1-bit field at bit 12.
uint32_t Flags::FUN_140305070() const
{
    return (bits >> 12) & 1;
}
}   // namespace f4m_140305070

// @f4 0x140305080
namespace f4m_140305080 {
// Returns the object itself.
void* FUN_140305080(void* self) { return self; }
}   // namespace f4m_140305080

// @f4 0x140305090
namespace f4m_140305090 {
// Returns the object itself.
void* FUN_140305090(void* self) { return self; }
}   // namespace f4m_140305090

// @f4 0x1403050a0
namespace f4m_1403050a0 {
struct Object_1403050a0
{
    uint8_t unk00[0x20];
    uint64_t value; // 0x20
};

// Returns the 64-bit field at offset 0x20.
uint64_t FUN_1403050a0(const Object_1403050a0* object)
{
    return object->value;
}
}   // namespace f4m_1403050a0

// @f4 0x1403050b0
namespace f4m_1403050b0 {
// A record of 32-bit values; only the field at offset 0x68 is read here.
struct ScaledRecord {
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    float unk24;
    float unk28;
    float unk2C;
    float unk30;
    float unk34;
    float unk38;
    float unk3C;
    float unk40;
    float unk44;
    float unk48;
    float unk4C;
    float unk50;
    float unk54;
    float unk58;
    float unk5C;
    float unk60;
    float unk64;
    float unk68;
};

// Returns the record's field at offset 0x68.
float FUN_1403050b0(ScaledRecord* record)
{
    return record->unk68;
}
}   // namespace f4m_1403050b0

// @f4 0x1403050c0
namespace f4m_1403050c0 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int FUN_1403050c0(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_1403050c0

// @f4 0x1403050d0
namespace f4m_1403050d0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1403050d0 {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int FUN_1403050d0(Owner_1403050d0* p) { return p->value; }
}   // namespace f4m_1403050d0

// @f4 0x1403050e0
namespace f4m_1403050e0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1403050e0 {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int FUN_1403050e0(Owner_1403050e0* p) { return p->value; }
}   // namespace f4m_1403050e0

// @f4 0x1403050f0
namespace f4m_1403050f0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1403050f0 {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int FUN_1403050f0(Owner_1403050f0* p) { return p->value; }
}   // namespace f4m_1403050f0

// @f4 0x140305100
namespace f4m_140305100 {
struct Record_140305100
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_140305100(const Record_140305100* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_140305100

// @f4 0x140305110
namespace f4m_140305110 {
// src: reasoned name

extern unsigned char DAT_1436e25e0[];

void* FUN_140305110()
{
    return DAT_1436e25e0;
}
}   // namespace f4m_140305110

// @f4 0x140305120
namespace f4m_140305120 {
struct Object_140305120
{
    uint8_t unk00[0x8];
    uint8_t value; // 0x08
};

// Returns the address of the member at offset 0x8.
uint8_t* FUN_140305120(Object_140305120* object)
{
    return &object->value;
}
}   // namespace f4m_140305120

// @f4 0x140305130
namespace f4m_140305130 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140305130(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140305130

// @f4 0x140305140
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140305140 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_1403058a0(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_140305140(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                FUN_141b10830(&hash, slot->key, 0);
                FUN_1403058a0(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140305140
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140305270
namespace f4m_140305270 {
// FUN_140305270: drops one reference to a shared array block. The last reference clears the
// array, tears down its count and allocator, and returns the block to the pool.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

struct ArrayAllocator
{
    void* data;
    unsigned int capacity;
};

struct ArrayCount
{
    unsigned int size;
};

void FUN_141b11250(ArrayAllocator* a_alloc);
void FUN_141b10fc0(ArrayCount* a_count);

struct SharedArray
{
    ArrayAllocator alloc;
    ArrayCount count;
};

void FUN_140304270(SharedArray* a_array, bool a_freeMemory);

struct SharedArrayBlock
{
    volatile long refCount;
    SharedArray array;
};

void FUN_140305270(SharedArrayBlock* a_block)
{
    if (a_block && _InterlockedDecrement(&a_block->refCount) == 0) {
        FUN_140304270(&a_block->array, true);
        FUN_141b10fc0(&a_block->array.count);
        FUN_141b11250(&a_block->array.alloc);
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, a_block, 0);
    }
}
}   // namespace f4m_140305270

// @f4 0x1403052e0
namespace f4m_1403052e0 {
struct UnkTable_1403052e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1403052e0
{
    uint64_t unk00;
    UnkTable_1403052e0 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_140300910(UnkTable_1403052e0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_1403052e0(UnkOwner_1403052e0* owner, uint64_t* key)
{
    UnkTable_1403052e0* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_140300910(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1403052e0

// @f4 0x140305330
namespace f4m_140305330 {
uintptr_t FUN_140300910(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_140305330(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_140300910(self, a, b, c, scratch);
}
}   // namespace f4m_140305330

// @f4 0x140305350
namespace f4m_140305350 {
// src: PC_PDB_2019 0x140305350

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    NiPoint3& operator=(const NiPoint3& kPt) { x = kPt.x; y = kPt.y; z = kPt.z; return *this; }

    float x;
    float y;
    float z;

};

// NiPoint3::ZERO (built at startup)
extern const NiPoint3 DAT_145c08da0;

class BGSStaticCollection
{
public:
    struct REF_COL_DATA
    {
        REF_COL_DATA() : kLocation(DAT_145c08da0), kAngle(DAT_145c08da0), fScale(-1.0f) {}

        NiPoint3 kLocation;
        NiPoint3 kAngle;
        float    fScale;
    };
};

void FUN_140303530(BSSimpleList<BGSStaticCollection::REF_COL_DATA>* apNode, unsigned int auiFlags);

// BSSimpleList<BGSStaticCollection::REF_COL_DATA>::RemoveAll (member of the shared template, written free)
void FUN_140305350(BSSimpleList<BGSStaticCollection::REF_COL_DATA>* apList, void (*apDeallocateFn)(BSSimpleList<BGSStaticCollection::REF_COL_DATA>*, void*), void* apArg)
{
    while (apList->m_pkNext)
    {
        BSSimpleList<BGSStaticCollection::REF_COL_DATA>* pNext = apList->m_pkNext->m_pkNext;
        apList->m_pkNext->m_pkNext = 0;
        if (apDeallocateFn)
            apDeallocateFn(apList->m_pkNext, apArg);
        else if (apList->m_pkNext)
            FUN_140303530(apList->m_pkNext, 1);
        apList->m_pkNext = pNext;
    }
    apList->m_item = BGSStaticCollection::REF_COL_DATA();
}
}   // namespace f4m_140305350

// @f4 0x140305410
namespace f4m_140305410 {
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
void FUN_140305410(NodeQueue* queue, bool release)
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
}   // namespace f4m_140305410

// @f4 0x140305490
namespace f4m_140305490 {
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
void FUN_140305490(NodeQueue* queue, bool release)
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
}   // namespace f4m_140305490

// @f4 0x140305510
namespace f4m_140305510 {
struct Node
{
    uint8_t unknown000[0x80];
    Node* parent;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    Node* unknown028;
    Node* unknown030;
};

void FUN_141b138c0(Object* object, Node* node);

void FUN_140305510(Object* object, bool removeNow)
{
    Node** headLink = &object->head;
    Node* head = *headLink;
    Node* parent = head->parent;
    if (head == object->tail)
    {
        object->headLink = headLink;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = parent;
    }
    if (removeNow)
    {
        FUN_141b138c0(object, head);
        *headLink = parent;
    }
    else
    {
        Node* stored = object->unknown020;
        head->parent = stored;
        Node* previousHead = *headLink;
        *headLink = parent;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_140305510

// @f4 0x140305590
namespace f4m_140305590 {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void FUN_141b10830(unsigned* hashOut, const char* name, int flags);
extern void FUN_140300910(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName_140305590(HashedNameTable* table, const char** name)
{
    unsigned hash;
    FUN_141b10830(&hash, *name, 0);
    bool inserted;
    FUN_140300910(table, table->buckets, hash, name, &inserted);
}
}   // namespace f4m_140305590

// @f4 0x1403055e0
namespace f4m_1403055e0 {
struct Resource;
struct ResourceKey;
struct ResourceCache;
struct ResourcePtr
{
    Resource* resource;
};

typedef void (*ResourceInitializer)(Resource* resource);

Resource* FUN_1401936c0(ResourceCache* cache, const ResourceKey& key, ResourceInitializer initialize);
void FUN_140197380(Resource* resource);
ResourcePtr* FUN_140195840(ResourcePtr* pointer, Resource* replacement);
uint32_t FUN_141b6e170(Resource* resource);

struct ResourceManager
{
    ResourceCache* Cache()
    {
        const size_t cacheOffset = 0x180;
        return reinterpret_cast<ResourceCache*>(reinterpret_cast<char*>(this) + cacheOffset);
    }

    uint32_t FUN_1403055e0(const ResourceKey& key, ResourcePtr& output);
};

uint32_t ResourceManager::FUN_1403055e0(const ResourceKey& key, ResourcePtr& output)
{
    const uint32_t missingResource = 8;
    uint32_t status = missingResource;
    Resource* resource = FUN_1401936c0(Cache(), key, FUN_140197380);
    if (resource)
    {
        if (output.resource == resource)
            FUN_140195840(&output, 0);
        status = FUN_141b6e170(resource);
    }
    FUN_140195840(&output, resource);
    return status;
}
}   // namespace f4m_1403055e0

// @f4 0x140305650
namespace f4m_140305650 {
struct PoolBlock_140305650
{
    void* items[32];
    PoolBlock_140305650* next;
};

struct BlockPool_140305650
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_140305650** tailLink;
    PoolBlock_140305650* current;
    PoolBlock_140305650* freeList;
    void** cursor;
    PoolBlock_140305650* first;
    uint32_t count;
};

void* FUN_141b138a0(BlockPool_140305650* pool, size_t size);

void** FUN_140305650(BlockPool_140305650* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_140305650* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_140305650*)FUN_141b138a0(pool, sizeof(PoolBlock_140305650));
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
}   // namespace f4m_140305650

// @f4 0x1403056e0
namespace f4m_1403056e0 {
struct PoolBlock_1403056e0
{
    void* items[32];
    PoolBlock_1403056e0* next;
};

struct BlockPool_1403056e0
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_1403056e0** tailLink;
    PoolBlock_1403056e0* current;
    PoolBlock_1403056e0* freeList;
    void** cursor;
    PoolBlock_1403056e0* first;
    uint32_t count;
};

void* FUN_141b138a0(BlockPool_1403056e0* pool, size_t size);

void** FUN_1403056e0(BlockPool_1403056e0* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_1403056e0* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_1403056e0*)FUN_141b138a0(pool, sizeof(PoolBlock_1403056e0));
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
}   // namespace f4m_1403056e0

// @f4 0x140305770
namespace f4m_140305770 {
struct PoolBlock_140305770
{
    void* items[32];
    PoolBlock_140305770* next;
};

struct BlockPool_140305770
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_140305770** tailLink;
    PoolBlock_140305770* current;
    PoolBlock_140305770* freeList;
    void** cursor;
    PoolBlock_140305770* first;
    uint32_t count;
};

void* FUN_141b138a0(BlockPool_140305770* pool, size_t size);

void** FUN_140305770(BlockPool_140305770* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_140305770* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_140305770*)FUN_141b138a0(pool, sizeof(PoolBlock_140305770));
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
}   // namespace f4m_140305770

// @f4 0x140305800
namespace f4m_140305800 {
// One 32-entry block of a ChunkedQueue140305800.
struct ChunkedQueueBlock140305800 {
    uint32_t items[32];
    ChunkedQueueBlock140305800* next;
};

// The block allocator at the start of the queue.
struct ChunkedQueueAllocator140305800 {
    void* FUN_141b138a0(size_t size);

    char unknown00[0x10];
};

// A queue of 4-byte entries stored in linked fixed-size blocks, with a free list of recycled blocks.
struct ChunkedQueue140305800 {
    ChunkedQueueAllocator140305800 allocator;
    ChunkedQueueBlock140305800** tailLink;
    ChunkedQueueBlock140305800* writeBlock;
    ChunkedQueueBlock140305800* freeBlocks;
    uint32_t* writePos;
    ChunkedQueueBlock140305800* headBlock;
    uint32_t count;

    uint32_t* AddEntry_140305800();
};

// src: reasoned name (reserves the next entry, starting a new block when the current one is full)
uint32_t* ChunkedQueue140305800::AddEntry_140305800()
{
    if (!writeBlock || writePos == writeBlock->items + 32) {
        ChunkedQueueBlock140305800* block;
        if (freeBlocks) {
            block = freeBlocks;
            freeBlocks = block->next;
        } else {
            block = static_cast<ChunkedQueueBlock140305800*>(allocator.FUN_141b138a0(sizeof(ChunkedQueueBlock140305800)));
        }
        if (block) {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }
        writeBlock = block;
        writePos = block->items;
        if (!headBlock)
            headBlock = block;
    }
    ++count;
    return writePos++;
}
}   // namespace f4m_140305800

// @f4 0x1403058a0
namespace f4m_1403058a0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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

extern HashEntry* FUN_140304df0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1403058a0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_140304df0(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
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
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1403058a0

// @f4 0x1403059f0
namespace f4m_1403059f0 {
struct HashMap_1403059f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140301490(HashMap_1403059f0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140305140(HashMap_1403059f0* map);

void FUN_1403059f0(HashMap_1403059f0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140301490(map, map->entries, keyHash, key, value, &result))
        FUN_140305140(map);
}
}   // namespace f4m_1403059f0

// @f4 0x140305ba0
namespace f4m_140305ba0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_140305ba0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140305ba0

// @f4 0x140305bd0
namespace f4m_140305bd0 {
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
Cursor* FUN_140305bd0(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140305bd0

// @f4 0x140305d60
namespace f4m_140305d60 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140305d60(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140305d60

// @f4 0x140305db0
namespace f4m_140305db0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140305db0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140305db0

// @f4 0x140305e00
namespace f4m_140305e00 {
extern const void* DAT_142c73778;
extern const void* DAT_142c73ac8;
extern const void* DAT_142c73b18;
extern const void* DAT_142c73b78;
extern const void* DAT_142c73bb8;
extern const void* DAT_142c73be8;
extern const void* DAT_142c73c30;
extern const void* DAT_142c73c58;
extern const void* DAT_142c73c98;
extern const void* DAT_142c73cd8;

struct TalkingActivator
{
    const void* const* formVtable;
    uint64_t sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t formType;
    uint64_t objectData;
    uint64_t bounds;
    uint64_t modelData;
    uint64_t instanceData;
    uint64_t keywords;
    uint64_t keywordCount;
    uint64_t properties;
    uint64_t interactionData;
    uint64_t objectFlags;
    const void* const* nameVtable;
    const char* fullName;
    const void* const* modelVtable;
    const char* modelPath;
    void* modelMaterials;
    void* modelTextures;
    void* modelAddons;
    uint32_t modelFlags;
    uint32_t modelTextureCount;
    void* destructionData;
    void* modelSwapData;
    const void* const* destructionVtable;
    void* destructionStages;
    const void* const* openCloseVtable;
    const void* const* keywordVtable;
    const void* const* propertyVtable;
    void* propertySheet;
    uint32_t propertyCount;
    const void* const* soundVtable;
    void* loopingSound;
    const void* const* activationVtable;
    const char* activationText;
    const void* const* interactionVtable;
    void* interactionKeyword;
    void* waterType;
    void* activateSound;
    void* dialogueTopic;
    void* activationConditions;
    uint64_t activationFlags;
    uint64_t dialogueFlags;
    void* voiceType;
};

void FUN_140327b50(TalkingActivator* activator);
void FUN_140327e10(TalkingActivator* activator);

TalkingActivator* FUN_140305e00(TalkingActivator* activator)
{
    FUN_140327b50(activator);
    activator->formVtable = &DAT_142c73778;
    activator->nameVtable = &DAT_142c73ac8;
    activator->formType = 0x1c;
    activator->modelVtable = &DAT_142c73b18;
    activator->voiceType = 0;
    activator->destructionVtable = &DAT_142c73b78;
    activator->openCloseVtable = &DAT_142c73bb8;
    activator->keywordVtable = &DAT_142c73be8;
    activator->propertyVtable = &DAT_142c73c30;
    activator->soundVtable = &DAT_142c73c58;
    activator->activationVtable = &DAT_142c73c98;
    activator->interactionVtable = &DAT_142c73cd8;
    FUN_140327e10(activator);
    return activator;
}
}   // namespace f4m_140305e00

// @f4 0x140305ec0
namespace f4m_140305ec0 {
// Reference: saved FNV teskey.cpp destructor ordering; ABI storage-view approach from own task0988.
// src: original RTTI vtable groups identify BGSTalkingActivator and component offsets.
extern const unsigned char DAT_142c73778[];
extern const unsigned char DAT_142c73ac8[];
extern const unsigned char DAT_142c73b18[];
extern const unsigned char DAT_142c73b78[];
extern const unsigned char DAT_142c73bb8[];
extern const unsigned char DAT_142c73be8[];
extern const unsigned char DAT_142c73c30[];
extern const unsigned char DAT_142c73c58[];
extern const unsigned char DAT_142c73c98[];
extern const unsigned char DAT_142c73cd8[];
struct BGSTalkingActivator;void FUN_140327cd0(BGSTalkingActivator*);
struct BGSTalkingActivator {
const void* vtable0;
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
const void* vtable68;
unsigned __int64 field70;
const void* vtable78;
unsigned __int64 field80;
unsigned __int64 field88;
unsigned __int64 field90;
unsigned __int64 field98;
unsigned __int64 fielda0;
unsigned __int64 fielda8;
unsigned __int64 fieldb0;
const void* vtableb8;
unsigned __int64 fieldc0;
const void* vtablec8;
const void* vtabled0;
const void* vtabled8;
unsigned __int64 fielde0;
unsigned __int64 fielde8;
const void* vtablef0;
unsigned __int64 fieldf8;
const void* vtable100;
unsigned __int64 field108;
const void* vtable110;
void FUN_140327e40();~BGSTalkingActivator();};
BGSTalkingActivator::~BGSTalkingActivator(){
vtable0=DAT_142c73778;
vtable68=DAT_142c73ac8;
vtable78=DAT_142c73b18;
vtableb8=DAT_142c73b78;
vtablec8=DAT_142c73bb8;
vtabled0=DAT_142c73be8;
vtabled8=DAT_142c73c30;
vtablef0=DAT_142c73c58;
vtable100=DAT_142c73c98;
vtable110=DAT_142c73cd8;
FUN_140327e40();FUN_140327cd0(this);}
}   // namespace f4m_140305ec0

// @f4 0x140305f70
namespace f4m_140305f70 {
// BGSTalkingActivator virtual slot 7: clears a field then delegates. // src: RTTI (owner in pack.json)

extern "C" {
    void FUN_140327e10(void*);
}

void BGSTalkingActivator_Clear(void* self)
{
    *(void**)((char*)self + 0x150) = 0;
    FUN_140327e10(self);
}
}   // namespace f4m_140305f70

// @f4 0x140305f90
namespace f4m_140305f90 {
class TESFile;
class BGSVoiceType;

// src: RTTI BGSTalkingActivator
struct BGSTalkingActivator {
    uint8_t activatorData[0x150];
    BGSVoiceType* voiceType;   // holds the form id until the form is resolved
};

void FUN_140154520(BGSTalkingActivator* form, TESFile* file);    // base class Load
void FUN_140153d70(BGSTalkingActivator* form, int flags);
uint32_t FUN_1401316e0(TESFile* file);                           // current chunk id
bool FUN_140131730(TESFile* file);                               // advances to the next chunk
void FUN_1401317f0(TESFile* file, void* buffer, uint32_t size);  // reads the chunk data
void FUN_140328160(BGSTalkingActivator* form, TESFile* file);    // activator chunk handler

// src: RTTI (BGSTalkingActivator vtable slot 9, TESForm::Load)
bool BGSTalkingActivator_Load(BGSTalkingActivator* form, TESFile* file)
{
    FUN_140154520(form, file);
    FUN_140153d70(form, 0);
    for (uint32_t chunk = FUN_1401316e0(file); chunk != 0; chunk = FUN_1401316e0(file)) {
        switch (chunk) {
        case 0x4D414E56: {   // 'VNAM'
            uint32_t voiceTypeID = 0;
            FUN_1401317f0(file, &voiceTypeID, 4);
            form->voiceType = (BGSVoiceType*)(uintptr_t)voiceTypeID;
            break;
        }
        default:
            FUN_140328160(form, file);
            break;
        }
        if (!FUN_140131730(file)) {
            break;
        }
    }
    return true;
}
}   // namespace f4m_140305f90
