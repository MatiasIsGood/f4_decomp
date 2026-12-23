// src/f4staging/f4blk_1402b0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x1402be030
namespace f4m_1402be030 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, FinalizeDismembermentData*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, FinalizeDismembermentData*>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1402be030(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntryAllocator::FUN_1402be030(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry), 0, false);
}
}   // namespace f4m_1402be030

// @f4 0x1402be080
namespace f4m_1402be080 {
uint64_t FUN_141b11510(uint64_t, uint8_t, uint32_t, uint32_t);

uint64_t FUN_1402be080(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    return FUN_141b11510(value1, 16, static_cast<uint32_t>(arg2), static_cast<uint32_t>(arg3));
}
}   // namespace f4m_1402be080

// @f4 0x1402be1a0
namespace f4m_1402be1a0 {
struct BlockIterator1402be1a0 {
    char* current;
    void* block;

    BlockIterator1402be1a0(char* current, void* block) : current(current), block(block) {}
    BlockIterator1402be1a0(const BlockIterator1402be1a0& other) : current(other.current), block(other.block) {}
};

// A chain of fixed-size blocks; the last pointer of each block links to the next one.
struct BlockChain1402be1a0 {
    void* firstBlock;
    void* unknown08;
    char* currentBlock;
    void* unknown18;
    char* start;
    char* current;

    char* GetStart() const
    {
        char* at = start;
        if (currentBlock) {
            char** link = reinterpret_cast<char**>(currentBlock + 0x380);
            if (at >= reinterpret_cast<char*>(link) && *link)
                at = *link;
        }
        return at;
    }

    BlockIterator1402be1a0 GetPosition() const;
};

// src: reasoned name (returns the position of the chain's cursor, stepping into the next block at a block's end)
BlockIterator1402be1a0 BlockChain1402be1a0::GetPosition() const
{
    return current == start ? BlockIterator1402be1a0(GetStart(), 0)
                            : BlockIterator1402be1a0(firstBlock ? current : 0, firstBlock);
}
}   // namespace f4m_1402be1a0

// @f4 0x1402be210
namespace f4m_1402be210 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary700(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x700) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x700);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_1402be210

// @f4 0x1402be290
namespace f4m_1402be290 {
struct BSDismember_DismemberCSData;  // BSDismember::DismemberCSData

// BSTArray<BSDismember::DismemberCSData*, BSTArrayHeapAllocator>
struct BSDismember_DismemberCSDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSDismember_DismemberCSDataPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402be290

// @f4 0x1402be2c0
namespace f4m_1402be2c0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1402be2c0(bool enable);
};

void NiCamera::FUN_1402be2c0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1402be2c0

// @f4 0x1402be2f0
namespace f4m_1402be2f0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class RefCounted_1402be2f0
{
public:
    virtual void Unused();
    virtual void Destroy();         // vtable slot 1
    long refCount;                  // 0x08
};

struct Element_1402be2f0
{
    RefCounted_1402be2f0* object;   // 0x00
    char pad[0xb8];
};

void FUN_141b11720(void* array) throw();

struct Array_1402be2f0
{
    void FUN_1402be2f0(bool freeMemory);

    Element_1402be2f0* data;        // 0x00
    char pad[8];
    uint32_t size;                  // 0x10
};

void Array_1402be2f0::FUN_1402be2f0(bool freeMemory)
{
    Element_1402be2f0* it = data;
    if (it) {
        uint32_t count = size;
        if (count) {
            for (uint64_t n = count; n; --n, ++it) {
                RefCounted_1402be2f0* obj = it->object;
                if (obj && AtomicDecrement(&obj->refCount) == 0)
                    obj->Destroy();
            }
        }
        if (freeMemory)
            FUN_141b11720(this);
        size = 0;
    }
}
}   // namespace f4m_1402be2f0

// @f4 0x1402be370
namespace f4m_1402be370 {
struct RefBase_1402be370 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_1402be370 {
    RefBase_1402be370* obj;
};
struct Elem16_1402be370 {
    RefBase_1402be370* obj;
    uint64_t unk08;
};

struct ScrapArr_1402be370 {
    Elem8_1402be370* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_1402be370(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1402be370::FUN_1402be370(bool freeMem) {
    Elem8_1402be370* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            FUN_141b111f0();
        }
        size = 0;
    }
}
}   // namespace f4m_1402be370

// @f4 0x1402be3f0
namespace f4m_1402be3f0 {
struct RefObj_1402be3f0 {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem_1402be3f0 {
    RefObj_1402be3f0* ptr;
    uint64_t tailData[1];
    ~QueueElem_1402be3f0() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_1402be3f0 {
    QueueElem_1402be3f0 items[16];
    QueuePage_1402be3f0* next;
};

struct PagedQueue_1402be3f0 {
    QueuePage_1402be3f0* headPage;
    QueuePage_1402be3f0** tailNextPtr;
    QueuePage_1402be3f0* tailPage;
    QueuePage_1402be3f0* freePages;
    QueueElem_1402be3f0* writePtr;
    QueueElem_1402be3f0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_1402be3f0* queue, QueuePage_1402be3f0* page);

inline void PagedQueue_1402be3f0::ReleaseHeadPage(bool freeMem) {
    QueuePage_1402be3f0* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        FUN_141b137e0(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue_1402be3f0(PagedQueue_1402be3f0* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_1402be3f0();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 16) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_1402be3f0* next = q->freePages->next;
            FUN_141b137e0(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_1402be3f0

// @f4 0x1402be540
namespace f4m_1402be540 {
// addr: 0x1402be540
// src: reasoned name: pool clear / release

struct Node1402be540 {
    uint8_t data[0x380];
    Node1402be540* next;
};

struct Pool1402be540 {
    Node1402be540* head;      // 0x00
    void* sentinel;           // 0x08
    Node1402be540* end;       // 0x10
    Node1402be540* freeList;  // 0x18
    void* field20;            // 0x20
    uint8_t* cursor;          // 0x28
    int32_t count;            // 0x30
};

void FUN_141b137e0(Pool1402be540* self, Node1402be540* item);

void FUN_1402be540(Pool1402be540* self, bool flag)
{
    Node1402be540* node;
    Node1402be540* next;

    while (self->count != 0) {
        node = self->head;
        self->cursor += 0x38;
        Node1402be540** nextp = &node->next;
        if (self->cursor >= (uint8_t*)nextp) {
            next = *nextp;
            if (node == self->end) {
                self->field20 = 0;
                self->cursor = 0;
                self->sentinel = self;
                self->end = 0;
            } else {
                self->cursor = (uint8_t*)next;
            }
            if (flag) {
                FUN_141b137e0(self, node);
            } else {
                *nextp = self->freeList;
                self->freeList = self->head;
            }
            self->head = next;
        }
        --self->count;
    }

    while (self->head != 0) {
        next = self->head->next;
        if (self->head == self->end) {
            self->field20 = 0;
            self->cursor = 0;
            self->sentinel = self;
            self->end = 0;
        } else {
            self->cursor = (uint8_t*)next;
        }
        if (flag) {
            FUN_141b137e0(self, self->head);
        } else {
            self->head->next = self->freeList;
            self->freeList = self->head;
        }
        self->head = next;
    }

    self->end = 0;
    self->field20 = 0;
    self->cursor = 0;
    self->sentinel = self;

    if (flag && self->freeList != 0) {
        do {
            node = self->freeList;
            next = node->next;
            FUN_141b137e0(self, self->freeList);
            self->freeList = next;
        } while (self->freeList != 0);
    }
}
}   // namespace f4m_1402be540

// @f4 0x1402be670
namespace f4m_1402be670 {
struct RefObj_1402be670 {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem_1402be670 {
    RefObj_1402be670* ptr;
    ~QueueElem_1402be670() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_1402be670 {
    QueueElem_1402be670 items[16];
    QueuePage_1402be670* next;
};

struct PagedQueue_1402be670 {
    QueuePage_1402be670* headPage;
    QueuePage_1402be670** tailNextPtr;
    QueuePage_1402be670* tailPage;
    QueuePage_1402be670* freePages;
    QueueElem_1402be670* writePtr;
    QueueElem_1402be670* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_1402be670* queue, QueuePage_1402be670* page);

inline void PagedQueue_1402be670::ReleaseHeadPage(bool freeMem) {
    QueuePage_1402be670* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        FUN_141b137e0(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue_1402be670(PagedQueue_1402be670* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_1402be670();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 16) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_1402be670* next = q->freePages->next;
            FUN_141b137e0(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_1402be670

// @f4 0x1402be7c0
namespace f4m_1402be7c0 {
// FUN_1402be7c0: clears the object's 2 KB table and empties its four 128-byte buckets (their counts at +0x800,
// +0x880, +0x900 and +0x980).
// src: reasoned (name unknown)

struct Bucket_1402be7c0 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_1402be7c0 {
    void FUN_1402be7c0();

    uint64_t         table[0x100];  // 000
    Bucket_1402be7c0 buckets[4];    // 800
};

void Object_1402be7c0::FUN_1402be7c0()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_1402be7c0

// @f4 0x1402be800
namespace f4m_1402be800 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// One 16-byte entry of the queue: a reference-counted pointer and an 8-byte value.
struct PointerQueueEntryE800
{
	NiPointer<NiRefObject> m_object;  // 00
	void*                  m_value;   // 08
};

// One page of the queue: 16 entries, then the link to the next page.
struct PointerQueuePageE800
{
	PointerQueueEntryE800  m_items[16];  // 000
	PointerQueuePageE800*  m_next;       // 100
};

struct PointerQueueE800;

void FUN_1402bfe50(PointerQueueE800* a_queue, bool a_arg);

// A queue of 16-byte entries kept in pages; FUN_1402be800 drops the front entry.
struct PointerQueueE800
{
	PointerQueuePageE800*  m_frontPage;  // 00
	void*                  unk08;        // 08
	void*                  unk10;        // 10
	void*                  unk18;        // 18
	void*                  unk20;        // 20
	PointerQueueEntryE800* m_front;      // 28
	int                    m_count;      // 30

	void FUN_1402be800(bool a_arg);
};

void PointerQueueE800::FUN_1402be800(bool a_arg)
{
	m_front->m_object.Release();
	++m_front;
	if (m_front >= m_frontPage->m_items + 16) {
		FUN_1402bfe50(this, a_arg);
	}
	--m_count;
}
}   // namespace f4m_1402be800

// @f4 0x1402be860
namespace f4m_1402be860 {
struct MessageSlot
{
    uint64_t payload[7];
};

struct MessageBlock
{
    MessageSlot messages[16];
    MessageBlock* next;
};

struct MessageQueue
{
    MessageBlock* head;
    MessageBlock** tailLink;
    MessageBlock* tail;
    MessageBlock* reusable;
    MessageSlot* writeCursor;
    MessageSlot* readCursor;
    uint32_t size;
};

void FUN_141b137e0(MessageQueue* queue, MessageBlock* block);

void FUN_1402be860(MessageQueue* queue, bool releaseBlock)
{
    ++queue->readCursor;
    MessageBlock* block = queue->head;
    if (queue->readCursor >= block->messages + 16)
    {
        MessageBlock* next = block->next;
        if (block == queue->tail)
        {
            queue->tailLink = &queue->head;
            queue->writeCursor = 0;
            queue->readCursor = 0;
            queue->tail = 0;
        }
        else
        {
            queue->readCursor = next->messages;
        }

        if (releaseBlock)
        {
            FUN_141b137e0(queue, block);
        }
        else
        {
            block->next = queue->reusable;
            queue->reusable = queue->head;
        }
        queue->head = next;
    }
    --queue->size;
}
}   // namespace f4m_1402be860

// @f4 0x1402be8f0
namespace f4m_1402be8f0 {
uint64_t FUN_1402bff50(uint64_t, uint32_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1402be8f0_25 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_1402be8f0(uint64_t arg1, uint8_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    const uint64_t value201 = *reinterpret_cast<const uint64_t*>(value101);
    if (!(value201 == 0)) {
        const uint32_t atomicValue281 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value201)->value));
        if (!(atomicValue281 != 0)) {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(value201);
            reinterpret_cast<DispatchInterface1402be8f0_25*>(value201)->Invoke();
        }
    }
    const uint64_t value401 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x28) + 8);
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (value521 < (value401 - 0xffffffffffffff80ULL)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x30) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x30) - 1);
        return (value401 - 0xffffffffffffff80ULL);
    } else {
        const uint64_t callResult651 = FUN_1402bff50(arg1, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(arg2))));
        *reinterpret_cast<uint32_t*>(arg1 + 0x30) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x30) - 1);
        return callResult651;
    }
}
}   // namespace f4m_1402be8f0

// @f4 0x1402be950
namespace f4m_1402be950 {
struct Chunk
{
    void* entries[6];
    Chunk* nextFree;
};

struct ChunkPool
{
    void* allocator;
    uint32_t liveCount;
    uint32_t allocatedCount;
    Chunk* root;
    Chunk* freeList;
};

void FUN_1402b7ee0(ChunkPool* pool, Chunk** root, uint32_t* traversalState, bool releaseStorage);
void FUN_141b138c0(ChunkPool* pool, Chunk* chunk);

void FUN_1402be950(ChunkPool* pool, bool releaseStorage)
{
    uint32_t traversalState;
    FUN_1402b7ee0(pool, &pool->root, &traversalState, releaseStorage);
    if (releaseStorage)
    {
        Chunk* chunk = pool->freeList;
        while (chunk)
        {
            Chunk* released = chunk;
            chunk = chunk->nextFree;
            FUN_141b138c0(pool, released);
        }
    }
    pool->liveCount = 0;
}
}   // namespace f4m_1402be950

// @f4 0x1402be9b0
namespace f4m_1402be9b0 {
extern void FUN_1402b7fe0(void* self, void* a2, uint32_t* a3, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_1402be9b0(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    FUN_1402b7fe0(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_1402be9b0

// @f4 0x1402bea50
namespace f4m_1402bea50 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1402bea50(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1402bea50

// @f4 0x1402beaa0
namespace f4m_1402beaa0 {
class PinnedArrayAllocator;
void FUN_141b11720(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_1402beaa0();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_1402beaa0()
{
    FUN_141b11720(allocator);
}
}   // namespace f4m_1402beaa0

// @f4 0x1402beab0
namespace f4m_1402beab0 {
extern void FUN_140fbfd40(void *state);
// src: reasoned release of a self-owned reference and its atomic count.
long ReleaseSelfOwnedReference(void *state) {
  uint8_t *data = static_cast<uint8_t *>(state);
  if (*reinterpret_cast<const uint32_t *>(data) == 2 &&
      *reinterpret_cast<void *const *>(data + 0x98) == state)
    FUN_140fbfd40(data + 0x20);
  return _InterlockedDecrement(reinterpret_cast<long *>(data));
}
}   // namespace f4m_1402beab0

// @f4 0x1402beaf0
namespace f4m_1402beaf0 {
struct Entry
{
    uint8_t unknown000[0x30];
    Entry* unknown030;
    uint8_t unknown038[0x30];
    int32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0xc];
    int32_t unknown00c;
    uint8_t unknown010[0x8];
    Entry* unknown018;
};

void FUN_141b138c0(Object*, Entry*, bool);

void FUN_1402beaf0(Object* object, Entry* entry, bool flag)
{
    if (flag)
    {
        FUN_141b138c0(object, entry, flag);
        object->unknown00c -= 6;
        return;
    }
    Entry* previous = object->unknown018;
    entry->unknown068 = 0;
    entry->unknown030 = previous;
    object->unknown018 = entry;
}
}   // namespace f4m_1402beaf0

// @f4 0x1402beb30
namespace f4m_1402beb30 {
void FUN_141b138c0(void);

void FUN_1402beb30(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        FUN_141b138c0();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace f4m_1402beb30

// @f4 0x1402beba0
namespace f4m_1402beba0 {
struct RefCountedObject
{
    virtual void unk00();
    virtual void unk08();

    uint32_t refCount;
};

struct Slot_1402beba0
{
    RefCountedObject* object;
    uint8_t refCount[0xb8];
};

struct SlotArray_1402beba0
{
    Slot_1402beba0* slots;
};

void FUN_1402beba0(SlotArray_1402beba0* array, uint32_t index, uint32_t count)
{
    Slot_1402beba0* slot = &array->slots[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCountedObject* object = slot->object;
        if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
            object->unk08();
        ++slot;
    }
}
}   // namespace f4m_1402beba0

// @f4 0x1402bebf0
namespace f4m_1402bebf0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_1402bebf0(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1402bebf0

// @f4 0x1402bee90
namespace f4m_1402bee90 {
class NiNode;
class NiRTTI;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class ScrapHeap;

template<class T> class NiPointer
{
public:
    T* m_pObject;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pkExtraData;
};

struct NiMatrix3 { float m_pEntry[3][4]; };  // three four-float rows
struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
struct NiBound { NiPoint3 m_kCenter; float m_fRadius; };

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

template<class T> class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
};

namespace BSContainer { enum ForEachResult { Stop, Continue }; }

class NiNode : public NiAVObject
{
public:
    template<class F> BSContainer::ForEachResult ForEachChild(const F& visit) const
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (unsigned int i = 0; result == BSContainer::Continue && i < m_kChildren.m_usSize; ++i)
        {
            NiAVObject* child = m_kChildren.m_pBase[i].m_pObject;
            if (child)
                result = visit(child);
        }
        return result;
    }
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

struct BSTObjectArenaScrapAlloc
{
    ScrapHeap* pHeap;  // inferred allocator state
};

template<class K, class V, class Entry, class Alloc, unsigned int MaxSize, unsigned int Flags>
class BSTBTreePolicy : public Alloc
{
    struct Node;
    struct NoOpFunctor {};
    unsigned int size;  // inferred entry count
    unsigned int capacity;  // inferred allocated entry capacity
    Node* pRoot;
    template<class F> static bool Search(const Node*, const K&, F&);
public:
    bool Contains(const K& key) const
    {
        NoOpFunctor f;
        if (pRoot)
            return Search(pRoot, key, f);
        return false;
    }
};

template<class K, class V, class Entry, class Alloc, unsigned int MaxSize, unsigned int Flags>
class BSTBTree : public BSTBTreePolicy<K,V,Entry,Alloc,MaxSize,Flags> {};

namespace BSDismember
{
    struct BoneMapEntry;
    class FindRootFunctor
    {
        BSTBTree<BSFixedString,unsigned int,BoneMapEntry,BSTObjectArenaScrapAlloc,128,0>& rMap;
        NiNode* pRoot;
        unsigned int RootCount;
        bool DoFind(NiNode* apNode);
    };
}

// src: PC_PDB_2019 0x1402bee90
bool BSDismember::FindRootFunctor::DoFind(NiNode* apNode)
{
    unsigned int count = 0;
    apNode->ForEachChild([&](NiAVObject* child)
    {
        NiNode* node = child->IsNode();
        if (node && DoFind(node))
            ++count;
        return BSContainer::Continue;
    });

    bool found = rMap.Contains(apNode->m_kName);
    if (found || count > 1 || (count == 1 && RootCount == 0))
    {
        pRoot = apNode;
        RootCount = count;
    }
    return found;
}
}   // namespace f4m_1402bee90
