// src/f4staging/f4blk_140240000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14024b050
namespace f4m_14024b050 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_14024b050(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_14024b050(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_14024b050

// @f4 0x14024b0e0
namespace f4m_14024b0e0 {
struct PowerUtils_PowerGrid;  // PowerUtils::PowerGrid

// BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator>
struct PowerUtils_PowerGridPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14024b0e0(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void PowerUtils_PowerGridPtrArray::FUN_14024b0e0(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(PowerUtils_PowerGrid*));
    size -= count;
}
}   // namespace f4m_14024b0e0

// @f4 0x14024b140
namespace f4m_14024b140 {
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
void FUN_14024b140(NodeQueue* queue, bool release)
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
}   // namespace f4m_14024b140

// @f4 0x14024b1c0
namespace f4m_14024b1c0 {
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
void FUN_14024b1c0(NodeQueue* queue, bool release)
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
}   // namespace f4m_14024b1c0

// @f4 0x14024b240
namespace f4m_14024b240 {
struct Block_14024b240 {
    uint64_t raw[0x180 / 8];
    Block_14024b240* next;
};

struct BlockQueue_14024b240 {
    uint64_t unk00;
    Block_14024b240* head;
    Block_14024b240** tailPtr;
    Block_14024b240* tail;
    Block_14024b240* freeList;
    uint64_t unk28;
    Block_14024b240* cur;

    void FUN_141b138c0(Block_14024b240* blk);
    void FUN_14024b240(bool freeBlock);
};

// src: reasoned name (pop head block from queue and free or recycle)
void BlockQueue_14024b240::FUN_14024b240(bool freeBlock) {
    Block_14024b240* blk = head;
    Block_14024b240* next = blk->next;
    if (blk == tail) {
        tailPtr = &head;
        unk28 = 0;
        cur = 0;
        tail = 0;
    } else {
        cur = next;
    }
    if (freeBlock) {
        FUN_141b138c0(blk);
        head = next;
        return;
    }
    blk->next = freeList;
    freeList = head;
    head = next;
}
}   // namespace f4m_14024b240

// @f4 0x14024b2c0
namespace f4m_14024b2c0 {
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

void FUN_14024b2c0(Object* object, bool removeNow)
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
}   // namespace f4m_14024b2c0

// @f4 0x14024b340
namespace f4m_14024b340 {
class TESObjectREFR;

struct BSTObjectArenaScrapAlloc
{
    void* heap;  // 00
};

template <class T>
class BSTScrapSet
{
public:
    struct Entry
    {
        T key;
    };
};

template <class Key, class Value, class Entry, class Allocator, unsigned int NodeCount, unsigned int Flags>
class BSTBTreePolicy
{
public:
    struct Node
    {
        Entry entries[6];     // 00
        Node* children[7];    // 30
        uint32_t count;       // 68
    };

    struct NoOpFunctor
    {
    };

    bool RemoveImpl(const Key& arKey);

private:
    template <class Functor>
    bool RemoveEntry(Node* apNode, unsigned int& aruiUnderflow, const Key& arKey, Functor& arFunctor);

public:
    Allocator allocator;    // 00
    uint32_t uiSize;        // 08
    Node* pRoot;            // 10
    Node* pFreeNodes;       // 18
};

// src: PC_PDB_2019 0x14024b340
template <>
bool BSTBTreePolicy<TESObjectREFR*, TESObjectREFR*, BSTScrapSet<TESObjectREFR*>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::RemoveImpl(TESObjectREFR* const& arKey)
{
    Node* root = pRoot;
    if (root)
    {
        NoOpFunctor functor;
        unsigned int underflow = 0;
        bool removed = RemoveEntry(root, underflow, arKey, functor);
        if (underflow && root->count == 0 && root->children[0])
        {
            pRoot = root->children[0];
            root->children[0] = pFreeNodes;
            root->count = 0;
            pFreeNodes = root;
        }
        uiSize -= removed;
        return removed;
    }
    return false;
}
}   // namespace f4m_14024b340

// @f4 0x14024b3d0
namespace f4m_14024b3d0 {
struct UnkMap_14024b3d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_14021f8e0(UnkMap_14024b3d0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_14024b3d0(UnkMap_14024b3d0* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_14021f8e0(map, map->entries, hash, key, &found);
}
}   // namespace f4m_14024b3d0

// @f4 0x14024b420
namespace f4m_14024b420 {
// FUN_14024b420: reports whether the map holds an entry for *a_key (the lookup also returns a flag that is not used here).

struct HashCode
{
    uint32_t value;
};

void FUN_141b10830(HashCode* a_out, void* a_key, int a_unk);

struct PointerKeyMap
{
    bool FUN_14024b420(void** a_key);
    bool FUN_14021f9b0(void* a_entries, uint32_t a_hash, void** a_key, bool* a_value);

    unsigned char pad00[0x20];
    void* entries;
};

bool PointerKeyMap::FUN_14024b420(void** a_key)
{
    bool value;
    HashCode hash;
    FUN_141b10830(&hash, *a_key, 0);
    return FUN_14021f9b0(entries, hash.value, a_key, &value);
}
}   // namespace f4m_14024b420

// @f4 0x14024b470
namespace f4m_14024b470 {
struct PoolBlock_14024b470
{
    void* items[32];
    PoolBlock_14024b470* next;
};

struct BlockPool_14024b470
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_14024b470** tailLink;
    PoolBlock_14024b470* current;
    PoolBlock_14024b470* freeList;
    void** cursor;
    PoolBlock_14024b470* first;
    uint32_t count;
};

void* FUN_141b138a0(BlockPool_14024b470* pool, size_t size);

void** FUN_14024b470(BlockPool_14024b470* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_14024b470* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_14024b470*)FUN_141b138a0(pool, sizeof(PoolBlock_14024b470));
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
}   // namespace f4m_14024b470

// @f4 0x14024b500
namespace f4m_14024b500 {
extern "C" void* FUN_141b138a0(void*, uint32_t sz);
struct Block {
    char data[0x180];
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
void* FUN_14024b500(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x180) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)FUN_141b138a0(q, 0x188);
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
    q->cur += 0xc;
    return slot;
}
}   // namespace f4m_14024b500

// @f4 0x14024b590
namespace f4m_14024b590 {
// One 32-entry block of a ChunkedQueue14024b590.
struct ChunkedQueueBlock14024b590 {
    uint32_t items[32];
    ChunkedQueueBlock14024b590* next;
};

// The block allocator at the start of the queue.
struct ChunkedQueueAllocator14024b590 {
    void* FUN_141b138a0(size_t size);

    char unknown00[0x10];
};

// A queue of 4-byte entries stored in linked fixed-size blocks, with a free list of recycled blocks.
struct ChunkedQueue14024b590 {
    ChunkedQueueAllocator14024b590 allocator;
    ChunkedQueueBlock14024b590** tailLink;
    ChunkedQueueBlock14024b590* writeBlock;
    ChunkedQueueBlock14024b590* freeBlocks;
    uint32_t* writePos;
    ChunkedQueueBlock14024b590* headBlock;
    uint32_t count;

    uint32_t* AddEntry();
};

// src: reasoned name (reserves the next entry, starting a new block when the current one is full)
uint32_t* ChunkedQueue14024b590::AddEntry()
{
    if (!writeBlock || writePos == writeBlock->items + 32) {
        ChunkedQueueBlock14024b590* block;
        if (freeBlocks) {
            block = freeBlocks;
            freeBlocks = block->next;
        } else {
            block = static_cast<ChunkedQueueBlock14024b590*>(allocator.FUN_141b138a0(sizeof(ChunkedQueueBlock14024b590)));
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
}   // namespace f4m_14024b590
