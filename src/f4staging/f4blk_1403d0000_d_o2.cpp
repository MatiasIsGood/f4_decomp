// src/f4staging/f4blk_1403d0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>
#include "BSTArray.h"

// @f4 0x1403dd010
namespace f4m_1403dd010 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void FUN_141b138c0(Object* object, Node* node);

void FUN_1403dd010(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        FUN_141b138c0(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_1403dd010

// @f4 0x1403dd090
namespace f4m_1403dd090 {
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
void FUN_1403dd090(NodeQueue* queue, bool release)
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
}   // namespace f4m_1403dd090

// @f4 0x1403dd110
namespace f4m_1403dd110 {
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
void FUN_1403dd110(NodeQueue* queue, bool release)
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
}   // namespace f4m_1403dd110

// @f4 0x1403dd190
namespace f4m_1403dd190 {
struct QueueBlock
{
    uint8_t payload[0x100];
    QueueBlock* next;
};

struct QueueBlockPool;

struct BlockQueue
{
    QueueBlockPool* pool;
    QueueBlock* head;
    QueueBlock** tailLink;
    QueueBlock* tail;
    QueueBlock* recycled;
    QueueBlock* writeBlock;
    QueueBlock* readBlock;
};

void FUN_141b138c0(BlockQueue* queue, QueueBlock* block);

void FUN_1403dd190(BlockQueue* queue, bool releaseBlock)
{
    QueueBlock*& head = queue->head;
    QueueBlock* block = head;
    QueueBlock* next = block->next;

    if (block == queue->tail)
    {
        queue->tailLink = &head;
        queue->writeBlock = 0;
        queue->readBlock = 0;
        queue->tail = 0;
    }
    else
    {
        queue->readBlock = next;
    }

    if (releaseBlock)
    {
        FUN_141b138c0(queue, block);
        head = next;
    }
    else
    {
        block->next = queue->recycled;
        QueueBlock* removed = next;
        std::swap(head, removed);
        queue->recycled = removed;
    }
}
}   // namespace f4m_1403dd190

// @f4 0x1403dd210
namespace f4m_1403dd210 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void FUN_141b138c0(Object* object, Node* node);

void FUN_1403dd210(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        FUN_141b138c0(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_1403dd210

// @f4 0x1403dd290
namespace f4m_1403dd290 {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void FUN_141b10830(unsigned* hashOut, const char* name, int flags);
extern void FUN_1403cdf00(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName_1403dd290(HashedNameTable* table, const char** name)
{
    unsigned hash;
    FUN_141b10830(&hash, *name, 0);
    bool inserted;
    FUN_1403cdf00(table, table->buckets, hash, name, &inserted);
}
}   // namespace f4m_1403dd290

// @f4 0x1403dd2e0
namespace f4m_1403dd2e0 {
struct PoolBlock_1403dd2e0
{
    void* items[32];
    PoolBlock_1403dd2e0* next;
};

struct BlockPool_1403dd2e0
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_1403dd2e0** tailLink;
    PoolBlock_1403dd2e0* current;
    PoolBlock_1403dd2e0* freeList;
    void** cursor;
    PoolBlock_1403dd2e0* first;
    uint32_t count;
};

void* FUN_141b138a0(BlockPool_1403dd2e0* pool, size_t size);

void** FUN_1403dd2e0(BlockPool_1403dd2e0* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_1403dd2e0* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_1403dd2e0*)FUN_141b138a0(pool, sizeof(PoolBlock_1403dd2e0));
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
}   // namespace f4m_1403dd2e0

// @f4 0x1403dd370
namespace f4m_1403dd370 {
extern "C" void* FUN_141b138a0(void*, uint32_t sz);
struct Block {
    char data[0x200];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* FUN_1403dd370(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)FUN_141b138a0(q, 0x208);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace f4m_1403dd370

// @f4 0x1403dd400
namespace f4m_1403dd400 {
struct Pool_1403dd400;

extern "C" void* FUN_141b138a0(Pool_1403dd400* pool, unsigned int size);

struct Block_1403dd400
{
    unsigned char data[0x3000];
    Block_1403dd400* next;
};

struct Pool_1403dd400
{
    unsigned char pad_0[0x10];
    Block_1403dd400** tail;
    Block_1403dd400* current;
    Block_1403dd400* recycled;
    unsigned char* cursor;
    Block_1403dd400* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc_1403dd400(Pool_1403dd400* pool)
{
    Block_1403dd400* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x3000)
    {
        Block_1403dd400* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block_1403dd400*)FUN_141b138a0(pool, 0x3008);
        }
        if (fresh != 0)
        {
            Block_1403dd400** link = &fresh->next;
            *link = 0;
            Block_1403dd400** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0xc0;
    return result;
}
}   // namespace f4m_1403dd400

// @f4 0x1403dd490
namespace f4m_1403dd490 {
void* FUN_141b13f70(void* heap, size_t size, size_t align);

struct Pool {
    void* heap;
    uint64_t unk08;
    uint8_t** tail;
    uint8_t* curBlock;
    uint8_t* freeList;
    uint8_t* cursor;
    uint8_t* first;
    int32_t count;

    uint8_t* Next();
};

uint8_t* Pool::Next()
{
    if (!curBlock || cursor == curBlock + 0xc00) {
        uint8_t* block = freeList;
        if (block) {
            freeList = *(uint8_t**)(block + 0xc00);
        } else {
            block = (uint8_t*)FUN_141b13f70(heap, 0xc08, 0x10);
        }
        if (block) {
            uint8_t** link = (uint8_t**)(block + 0xc00);
            *link = 0;
            *tail = block;
            tail = link;
        }
        curBlock = block;
        cursor = block;
        if (!first) {
            first = block;
        }
    }
    uint8_t* result = cursor;
    ++count;
    cursor = result + 0x60;
    return result;
}
}   // namespace f4m_1403dd490

// @f4 0x1403dd520
namespace f4m_1403dd520 {
extern "C" void* FUN_141b138a0(void*, uint32_t sz);
struct Block {
    char data[0x200];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* FUN_1403dd520(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)FUN_141b138a0(q, 0x208);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace f4m_1403dd520

// @f4 0x1403dd5b0
namespace f4m_1403dd5b0 {
struct Entry
{
    uintptr_t value;
};

struct EntryBlock
{
    Entry entries[32];
    EntryBlock* next;
};

struct EntryPool
{
    void* vtable;
    EntryBlock* firstBlock;
    EntryBlock** appendLink;
    EntryBlock* currentBlock;
    EntryBlock* freeBlocks;
    Entry* nextEntry;
    EntryBlock* firstActiveBlock;
    uint32_t entryCount;
};

EntryBlock* FUN_141b138a0(EntryPool* pool, size_t size);

Entry* FUN_1403dd5b0(EntryPool* pool)
{
    if (!pool->currentBlock || pool->nextEntry == pool->currentBlock->entries + 32)
    {
        EntryBlock* block = pool->freeBlocks;
        if (block)
            pool->freeBlocks = block->next;
        else
            block = FUN_141b138a0(pool, sizeof(EntryBlock));

        if (block)
        {
            block->next = 0;
            *pool->appendLink = block;
            pool->appendLink = &block->next;
        }

        pool->currentBlock = block;
        pool->nextEntry = block ? block->entries : 0;
        if (!pool->firstActiveBlock)
            pool->firstActiveBlock = block;
    }

    ++pool->entryCount;
    return pool->nextEntry++;
}
}   // namespace f4m_1403dd5b0

// @f4 0x1403dd640
namespace f4m_1403dd640 {
struct Chunk_1403dd640
{
    void* items[32];            // 0x00
    Chunk_1403dd640* next;      // 0x100
};

void* FUN_141b138a0(void* self, size_t size);

class ChunkList_1403dd640
{
public:
    void** FUN_1403dd640();

    char pad00[0x10];
    Chunk_1403dd640** tail;     // 0x10
    Chunk_1403dd640* current;   // 0x18
    Chunk_1403dd640* freeList;  // 0x20
    void** cursor;              // 0x28
    Chunk_1403dd640* first;     // 0x30
    uint32_t count;             // 0x38
};

void** ChunkList_1403dd640::FUN_1403dd640()
{
    if (!current || cursor == (void**)&current->next)
    {
        Chunk_1403dd640* chunk = freeList;
        if (chunk)
            freeList = chunk->next;
        else
            chunk = (Chunk_1403dd640*)FUN_141b138a0(this, sizeof(Chunk_1403dd640));
        if (chunk)
        {
            chunk->next = 0;
            *tail = chunk;
            tail = &chunk->next;
        }
        current = chunk;
        cursor = (void**)chunk;
        if (!first)
            first = chunk;
    }
    void** slot = cursor;
    ++count;
    cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1403dd640

// @f4 0x1403dd6d0
namespace f4m_1403dd6d0 {
// A block of a block queue: 32 slots, then the link to the next block.
struct QueueBlock {
    void* slots[32];
    QueueBlock* next;
};

// A queue stored in a chain of fixed-size blocks, with used blocks kept for reuse.
struct BlockQueue {
    void* FUN_141b138a0(uint32_t size);
    void** FUN_1403dd6d0();

    void* unk00;
    void* unk08;
    QueueBlock** tailLink;
    QueueBlock* currentBlock;
    QueueBlock* spareBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

// Reserves the next slot at the back of the queue and returns it. When the current block is full (or there is
// none yet) a spare block is reused or a new one allocated and linked to the end of the chain.
void** BlockQueue::FUN_1403dd6d0()
{
    if (!currentBlock || writeCursor == currentBlock->slots + 32) {
        QueueBlock* block = spareBlocks;
        if (block) {
            spareBlocks = block->next;
        } else {
            block = static_cast<QueueBlock*>(FUN_141b138a0(sizeof(QueueBlock)));
        }
        if (block) {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }
        currentBlock = block;
        writeCursor = block->slots;
        if (!readCursor) {
            readCursor = block->slots;
        }
    }
    void** slot = writeCursor;
    ++count;
    writeCursor = slot + 1;
    return slot;
}
}   // namespace f4m_1403dd6d0

// @f4 0x1403dd760
namespace f4m_1403dd760 {
extern "C" void* FUN_141b138a0(void*, uint32_t sz);
struct Block {
    char data[0x200];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* FUN_1403dd760(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)FUN_141b138a0(q, 0x208);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace f4m_1403dd760

// @f4 0x1403dd840
namespace f4m_1403dd840 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1403dd840(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1403dd840(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 24);
}
}   // namespace f4m_1403dd840

// @f4 0x1403dd880
namespace f4m_1403dd880 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_1403dd880(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1403dd880(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_1403dd880

// @f4 0x1403dd8c0
namespace f4m_1403dd8c0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1403dd8c0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1403dd8c0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_1403dd8c0

// @f4 0x1403dd940
namespace f4m_1403dd940 {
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

extern HashEntry* FUN_1403db0f0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1403dd940(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1403db0f0(table, entries);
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
}   // namespace f4m_1403dd940

// @f4 0x1403dda90
namespace f4m_1403dda90 {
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

extern HashEntry* FUN_1403db150(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1403dda90(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1403db150(table, entries);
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
}   // namespace f4m_1403dda90

// @f4 0x1403ddbe0
namespace f4m_1403ddbe0 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool FUN_1403ddbe0(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    FUN_141b10830(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_1403ddbe0

// @f4 0x1403ddd80
namespace f4m_1403ddd80 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    int m8;
    int mc;
    void* m10;
    Object2* m18;
};

struct Object2
{
    uint8_t pad0[0xa0];
    void* ma0;
};

struct Object3
{
    uint8_t pad0[0xa0];
    void* ma0;
    uint8_t pada8[0x50];
    int mf8;
};

struct Object4
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    uint8_t pad10[0x90];
    void* ma0;
    void* ma8;
    uint8_t padb0[0x48];
    int mf8;
};

struct StackObj50
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
};

struct StackObj40
{
    void* m0;
    int m8;
};

unsigned char FUN_1403d0890(void*, void*, void*, void*, void*, void*, void*, unsigned char);
void* FUN_141b138a0(void*, int);

int FUN_1403ddd80(Object* arKey, void* arValue, void* apArg1)
{
    int tmp4;
    StackObj40 tmp2;
    StackObj50 tmp3;
    char tmp;
    if (arKey->m10 == 0)
    {
        Object3* value4;
        if (arKey->m18 != 0)
        {
            void* value = arKey->m18;
            arKey->m18 = (Object2*)arKey->m18->ma0;
            value4 = (Object3*)value;
        }
        else
        {
            void* result = FUN_141b138a0(arKey, 0x100);
            arKey->mc += 0xa;
            value4 = (Object3*)result;
        }
        value4->mf8 = 0;
        arKey->m10 = value4;
        value4->ma0 = 0;
    }
    void* value5 = arKey->m10;
    tmp2.m0 = &tmp;
    tmp3.m0 = 0;
    tmp3.m8 = 0;
    tmp3.m10 = 0;
    tmp4 = 0;
    tmp2.m8 = 1;
    unsigned char result2 = FUN_1403d0890(arKey, value5, &tmp4, &tmp3, arValue, apArg1, &tmp2, 0);
    if (tmp4 != 0)
    {
        Object4* value9;
        if (arKey->m18 != 0)
        {
            void* value7 = arKey->m18;
            arKey->m18 = (Object2*)arKey->m18->ma0;
            value9 = (Object4*)value7;
        }
        else
        {
            void* result3 = FUN_141b138a0(arKey, 0x100);
            arKey->mc += 0xa;
            value9 = (Object4*)result3;
        }
        value9->mf8 = 1;
        value9->ma0 = value5;
        value9->m0 = tmp3.m0;
        value9->m8 = tmp3.m8;
        value9->ma8 = tmp3.m10;
        arKey->m10 = value9;
    }
    arKey->m8 += tmp2.m8;
    return result2;
}
}   // namespace f4m_1403ddd80

// @f4 0x1403dded0
namespace f4m_1403dded0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x40];
    int m68; // +0x68
};

struct Object4
{
    int m0; // +0x0
    uint8_t pad4[0x1c];
    void* m20; // +0x20
    void* m28; // +0x28
    uint8_t pad30[0x38];
    int m68; // +0x68
};

struct StackObj40
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct StackObj50
{
    void* m0; // +0x0
    int m8; // +0x8
};

unsigned char FUN_1400a6530(void*, void*, void*, void*, void*, void*, void*, unsigned char);
void* FUN_141b138a0(void*, int);

int FUN_1403dded0(Object* arKey, void* arValue, void* apArg1)
{
    char tmp;
    StackObj50 tmp2;
    StackObj40 tmp3;
    int tmp4;
    if (arKey->m10 == 0)
    {
        Object3* value4;
        if (arKey->m18 != 0)
        {
            void* value = arKey->m18;
            arKey->m18 = (Object2*)arKey->m18->m20;
            value4 = (Object3*)value;
        }
        else
        {
            void* result = FUN_141b138a0(arKey, 0x80);
            arKey->mc += 8;
            value4 = (Object3*)result;
        }
        value4->m68 = 0;
        arKey->m10 = value4;
        value4->m20 = 0;
    }
    void* value5 = arKey->m10;
    tmp2.m0 = &tmp;
    tmp3.m0 = 0;
    tmp3.m8 = 0;
    tmp4 = 0;
    tmp2.m8 = 1;
    unsigned char result2 = FUN_1400a6530(arKey, value5, &tmp4, &tmp3, arValue, apArg1, &tmp2, 0);
    if (tmp4 != 0)
    {
        Object4* value9;
        if (arKey->m18 != 0)
        {
            void* value7 = arKey->m18;
            arKey->m18 = (Object2*)arKey->m18->m20;
            value9 = (Object4*)value7;
        }
        else
        {
            void* result3 = FUN_141b138a0(arKey, 0x80);
            arKey->mc += 8;
            value9 = (Object4*)result3;
        }
        value9->m68 = 1;
        value9->m20 = value5;
        value9->m0 = tmp3.m0;
        value9->m28 = tmp3.m8;
        arKey->m10 = value9;
    }
    arKey->m8 += tmp2.m8;
    return result2;
}
}   // namespace f4m_1403dded0
