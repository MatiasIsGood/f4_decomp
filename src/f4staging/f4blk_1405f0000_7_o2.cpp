// src/f4staging/f4blk_1405f0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <xmmintrin.h>

// @f4 0x1405f7040
namespace f4m_1405f7040 {
struct SlotChunk
{
    void* slots[32];
    SlotChunk** next;
};

struct SlotPool;
SlotChunk* FUN_141b138a0(SlotPool* pool, size_t size);

// Hands out 8-byte slots from a chain of 0x100-byte chunks.
struct SlotPool
{
    uint64_t unk00;
    uint64_t unk08;
    SlotChunk** tailLink;
    SlotChunk* currentChunk;
    SlotChunk* freeChunks;
    void** cursor;
    SlotChunk* firstChunk;
    uint32_t slotCount;

    void** FUN_1405f7040();
};

void** SlotPool::FUN_1405f7040()
{
    if (!currentChunk || cursor == currentChunk->slots + 32)
    {
        SlotChunk* chunk = freeChunks;
        if (chunk)
        {
            freeChunks = (SlotChunk*)chunk->next;
        }
        else
        {
            chunk = FUN_141b138a0(this, sizeof(SlotChunk));
        }
        if (chunk)
        {
            chunk->next = 0;
            *tailLink = chunk;
            tailLink = (SlotChunk**)&chunk->next;
        }
        currentChunk = chunk;
        cursor = chunk->slots;
        if (!firstChunk)
            firstChunk = chunk;
    }
    void** slot = cursor;
    ++slotCount;
    cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1405f7040

// @f4 0x1405f70d0
namespace f4m_1405f70d0 {
struct SlotBlock {
    void* slots[128];
    SlotBlock* next;
};

struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* FUN_141b138a0(SlotQueue* queue, unsigned long long size);

void** FUN_1405f70d0(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(FUN_141b138a0(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1405f70d0

// @f4 0x1405f7160
namespace f4m_1405f7160 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    inline void Clear()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

struct FindRefConditionalStateData
{
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98;
    BSTArray<uint32_t> refsA; // 0xa0
    BSTArray<uint32_t> refsB; // 0xb8
    uint64_t unkD0;
    bool bFlagD8;
    bool bFlagD9;
    bool bFlagDA;
    bool bFlagDB;

    void Reset();
};

// src: PC_PDB_2019 0x1405f7160
void FindRefConditionalStateData::Reset()
{
    bFlagD9 = false;
    bFlagDA = false;
    bFlagD8 = false;
    bFlagDB = false;
    refsA.Clear();
    refsB.Clear();
}
}   // namespace f4m_1405f7160

// @f4 0x1405f7450
namespace f4m_1405f7450 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1405f7450(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1405f7450(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 32);
}
}   // namespace f4m_1405f7450

// @f4 0x1405f7490
namespace f4m_1405f7490 {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTSmallArrayHeapAllocator<4>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArraySmall4 : BSTSmallArrayHeapAllocator<4>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArraySmall4::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4>> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 4  /* sizeof(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace f4m_1405f7490

// @f4 0x1405f7510
namespace f4m_1405f7510 {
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

extern HashEntry* FUN_1405f3f40(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1405f7510(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1405f3f40(table, entries);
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
}   // namespace f4m_1405f7510

// @f4 0x1405f7660
namespace f4m_1405f7660 {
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

extern HashEntry* FUN_1405f3fa0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1405f7660(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1405f3fa0(table, entries);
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
}   // namespace f4m_1405f7660

// @f4 0x1405f77b0
namespace f4m_1405f77b0 {
struct Item_1405f77b0 {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry_1405f77b0 {
    uint64_t key;
    uint64_t val;
    Entry_1405f77b0* next;
};

extern "C" {
    Entry_1405f77b0* FUN_1405f4000(void* table, Entry_1405f77b0* entries);
}

struct Table_1405f77b0 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry_1405f77b0* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert_1405f77b0(Entry_1405f77b0* entries, uint32_t hash, const Item_1405f77b0& item);
};

bool Table_1405f77b0::Insert_1405f77b0(Entry_1405f77b0* entries, uint32_t hash, const Item_1405f77b0& item) {
    bool inserted = false;
    if (entries) {
        Entry_1405f77b0* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry_1405f77b0), &item, sizeof(Item_1405f77b0));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry_1405f77b0* spare = FUN_1405f4000(this, entries);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry_1405f77b0* home = &entries[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry_1405f77b0), &item, sizeof(Item_1405f77b0));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry_1405f77b0* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry_1405f77b0), slot, sizeof(Entry_1405f77b0));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry_1405f77b0), &item, sizeof(Item_1405f77b0));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1405f77b0

// @f4 0x1405f7910
namespace f4m_1405f7910 {
struct TreeNode_1405f7910 {
    uint64_t keys[6];
    TreeNode_1405f7910* children[7];
    uint32_t keyCount;
};

struct TreeSplit_1405f7910 {
    uint64_t key;
    TreeNode_1405f7910* right;
    TreeSplit_1405f7910() : right(0) {}
};

struct TreePosition_1405f7910 {
    uint8_t* slot;
    uint32_t added;
    TreePosition_1405f7910(uint8_t* where) : slot(where), added(1) {}
};

struct Tree_1405f7910;
void* FUN_141b138a0(Tree_1405f7910* tree, uint32_t blockSize);
bool FUN_1405eb6f0(Tree_1405f7910* tree, TreeNode_1405f7910* node, uint32_t& splitNeeded,
                   TreeSplit_1405f7910& split, const uint64_t& key, const uint64_t& value,
                   TreePosition_1405f7910& position, bool replace);

struct Tree_1405f7910 {
    uint64_t unk00;
    uint32_t count;
    uint32_t capacity;
    TreeNode_1405f7910* root;
    TreeNode_1405f7910* freeList;

    TreeNode_1405f7910* AllocNode() {
        TreeNode_1405f7910* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode_1405f7910*)FUN_141b138a0(this, 0x80);
            capacity += 6;
        }
        return node;
    }
};

bool FUN_1405f7910(Tree_1405f7910* tree, const uint64_t& key, const uint64_t& value) {
    if (tree->root == 0) {
        TreeNode_1405f7910* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode_1405f7910* oldRoot = tree->root;
    TreeSplit_1405f7910 split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition_1405f7910 position(&found);
    bool inserted = FUN_1405eb6f0(tree, oldRoot, splitNeeded, split, key, value, position, true);
    if (splitNeeded) {
        TreeNode_1405f7910* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace f4m_1405f7910

// @f4 0x1405f7a30
namespace f4m_1405f7a30 {
struct HashMap_1405f7a30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1405ec410(HashMap_1405f7a30* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1405f61e0(HashMap_1405f7a30* map);

void FUN_1405f7a30(HashMap_1405f7a30* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1405ec410(map, map->entries, keyHash, key, value, &result))
        FUN_1405f61e0(map);
}
}   // namespace f4m_1405f7a30

// @f4 0x1405f7ac0
namespace f4m_1405f7ac0 {
struct HashMap_1405f7ac0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1405ec580(HashMap_1405f7ac0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1405f62f0(HashMap_1405f7ac0* map);

void FUN_1405f7ac0(HashMap_1405f7ac0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1405ec580(map, map->entries, keyHash, key, value, &result))
        FUN_1405f62f0(map);
}
}   // namespace f4m_1405f7ac0

// @f4 0x1405f7b50
namespace f4m_1405f7b50 {
struct Table {
    char header[0x20];
    void* entries;
};

bool FUN_1405ec6f0(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void FUN_1405f6400(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void FUN_1405f7b50(Table* table, const uint64_t* key, void* value)
{
    void* slot;
    uint32_t hash = (uint32_t)(*key >> 3);
    while (!FUN_1405ec6f0(table, table->entries, hash, key, value, &slot)) {
        FUN_1405f6400(table);
    }
}
}   // namespace f4m_1405f7b50

// @f4 0x1405f7c10
namespace f4m_1405f7c10 {
struct Object;

struct Member8_Object
{
	char data[0x78];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned __int64 u80;
	unsigned __int64 u88;
	unsigned int u90;
	unsigned char u94;
	unsigned char u95;
	unsigned char u96;
	unsigned char u97;
	unsigned char u98;
};

void FUN_14072a820(void*, unsigned __int64);

void FUN_1405f7c10(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned char auiArg4, unsigned char auiArg5, unsigned char auiArg6)
{
	apThis->u80 = auiArg1;
	apThis->u94 = (unsigned char)auiArg3;
	apThis->u95 = (unsigned char)((unsigned char)auiArg4);
	apThis->u96 = (unsigned char)((unsigned char)auiArg5);
	apThis->u97 = (unsigned char)((unsigned char)auiArg6);
	apThis->u90 = 0;
	apThis->u88 = 0;
	apThis->u98 = 0;
	FUN_14072a820(&apThis->k8, auiArg2);
}
}   // namespace f4m_1405f7c10

// @f4 0x1405f7c60
namespace f4m_1405f7c60 {
// Reasoned: sets or clears flag bits in the byte at 0x2.
struct FUN_1405f7c60_Object
{
    void FUN_1405f7c60(uint8_t mask, bool on);

    uint8_t unk00[0x2];
    uint8_t flags; // 0x2
};

void FUN_1405f7c60_Object::FUN_1405f7c60(uint8_t mask, bool on)
{
    if (on)
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_1405f7c60

// @f4 0x1405f7c70
namespace f4m_1405f7c70 {
struct ValuePair
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Container
{
    uint64_t unknown000[1];
    uint8_t unknown008[0x28];
    uint64_t unknown030[1];
};

void FUN_1405f7c70(Container* container, uint32_t index, const ValuePair* pair)
{
    uint64_t* slot = container->unknown000 + index;
    if (slot != nullptr)
    {
        *slot = pair->unknown000;
    }
    uint64_t value = pair->unknown008;
    ++index;
    container->unknown030[index] = value;
}
}   // namespace f4m_1405f7c70

// @f4 0x1405f7c90
namespace f4m_1405f7c90 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1405f7c90 {
    uint8_t unknown0[22];
    bool value;
};

// Stores the incoming value into the object's field.
void FUN_1405f7c90(Owner_1405f7c90* p, bool value) { p->value = value; }
}   // namespace f4m_1405f7c90

// @f4 0x1405f7ca0
namespace f4m_1405f7ca0 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1405f7ca0 {
    uint8_t unknown0[21];
    bool value;
};

// Stores the incoming value into the object's field.
void FUN_1405f7ca0(Owner_1405f7ca0* p, bool value) { p->value = value; }
}   // namespace f4m_1405f7ca0

// @f4 0x1405f7cb0
namespace f4m_1405f7cb0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt1CMask800(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[7] |= 0x800;
    } else {
        fields[7] &= ~0x800;
    }
}
}   // namespace f4m_1405f7cb0

// @f4 0x1405f7cd0
namespace f4m_1405f7cd0 {
// The owning class is not identified yet: six 8-byte fields, then an inline
// array of 8-byte elements.
class Unk1405f7cd0Array
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30[1];

    void FUN_1405f7cd0(uint32_t index, uint64_t value);
};

static_assert(offsetof(Unk1405f7cd0Array, unk30) == 0x30, "");

void Unk1405f7cd0Array::FUN_1405f7cd0(uint32_t index, uint64_t value)
{
    unk30[index] = value;
}
}   // namespace f4m_1405f7cd0

// @f4 0x1405f7ce0
namespace f4m_1405f7ce0 {
// src: REASONED copies the observed fields in order.
void CopyDword0ToD0And4ToD4And8ToD8(uint32_t* dest, const uint32_t* src) {
    dest[52] = src[0];
    dest[53] = src[1];
    dest[54] = src[2];
}
}   // namespace f4m_1405f7ce0

// @f4 0x1405f7d00
namespace f4m_1405f7d00 {
class bhkCharRigidBodyControllerCinfo;

// src: RTTI (slot 1 of bhkCharRigidBodyControllerCinfo's vtable); the function's name is not known. Stores the 16-byte
// vector it is given at +0xD0.
void FUN_1405f7d00(bhkCharRigidBodyControllerCinfo* object, const __m128* value)
{
    *reinterpret_cast<__m128*>(reinterpret_cast<char*>(object) + 0xD0) = *value;
}
}   // namespace f4m_1405f7d00

// @f4 0x1405f7d10
namespace f4m_1405f7d10 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141b41ed0(void*);

void FUN_1405f7d10(Object* apArg1)
{
    FUN_141b41ed0(&apArg1->m8);
}
}   // namespace f4m_1405f7d10

// @f4 0x1405f7d20
namespace f4m_1405f7d20 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    void* unk70;
};

void FUN_1405f7d20(UnkObject* self, void* value) {
    self->unk70 = value;
}
}   // namespace f4m_1405f7d20

// @f4 0x1405f7d30
namespace f4m_1405f7d30 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void FUN_1405f7d30(UnkObject* self, void* value) {
    self->unk08 = value;
}
}   // namespace f4m_1405f7d30

// @f4 0x1405f7d40
namespace f4m_1405f7d40 {
// FUN_1405f7d40: sets or clears flag 0x1000 of the 16-bit flags at +0xF4.
// src: reasoned (name unknown)
struct Object_1405f7d40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint32_t unkF0;  // F0
    uint16_t flags;  // F4

    void FUN_1405f7d40(bool a_set);
};

void Object_1405f7d40::FUN_1405f7d40(bool a_set)
{
    if (a_set) {
        flags |= 0x1000;
    } else {
        flags &= ~0x1000;
    }
}
}   // namespace f4m_1405f7d40

// @f4 0x1405f7d60
namespace f4m_1405f7d60 {
void FUN_1405f7d60(unsigned __int64* values, unsigned int index, unsigned __int64 value)
{
    values[static_cast<unsigned __int64>(index + 1u) + 6] = value;
}
}   // namespace f4m_1405f7d60

// @f4 0x1405f7d70
namespace f4m_1405f7d70 {
// FUN_1405f7d70: sets or clears flag 0x100 of the 16-bit flags at +0xF4.
// src: reasoned (name unknown)
struct Object_1405f7d70 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint32_t unkF0;  // F0
    uint16_t flags;  // F4

    void FUN_1405f7d70(bool a_set);
};

void Object_1405f7d70::FUN_1405f7d70(bool a_set)
{
    if (a_set) {
        flags |= 0x100;
    } else {
        flags &= ~0x100;
    }
}
}   // namespace f4m_1405f7d70

// @f4 0x1405f7d90
namespace f4m_1405f7d90 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_1405f7d90 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_1405f7d90(PointerArray_1405f7d90* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_1405f7d90

// @f4 0x1405f7e20
namespace f4m_1405f7e20 {
struct Anonymous_namespace_UNLOADED_NPC_DATA;  // `anonymous_namespace'::UNLOADED_NPC_DATA
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<`anonymous_namespace'::UNLOADED_NPC_DATA, BSTArrayHeapAllocator>
struct Anonymous_namespace_UNLOADED_NPC_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void FUN_1405f3330(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool Anonymous_namespace_UNLOADED_NPC_DATAArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 32  /* sizeof(`anonymous_namespace'::UNLOADED_NPC_DATA) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 32  /* sizeof(`anonymous_namespace'::UNLOADED_NPC_DATA) */);
        }
        if (result) {
            FUN_1405f3330(size, newSize - size);
        }
    } else if (newSize >= size) {
        FUN_1405f3330(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1405f7e20
