// src/f4staging/f4blk_1407a0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>
#include <string.h>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1407ae0d0
namespace f4m_1407ae0d0 {
struct TaggedRBNode_1407ae0d0 {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode_1407ae0d0* left;
    TaggedRBNode_1407ae0d0* right;
    TaggedRBNode_1407ae0d0** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode_1407ae0d0* GetParent() const {
        return reinterpret_cast<TaggedRBNode_1407ae0d0*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_1407ae0d0* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool FUN_1407a9ea0(TaggedRBNode_1407ae0d0** rootPtr, TaggedRBNode_1407ae0d0*& x, TaggedRBNode_1407ae0d0*& xParent);
extern bool FUN_1407a9fe0(TaggedRBNode_1407ae0d0** rootPtr, TaggedRBNode_1407ae0d0*& x, TaggedRBNode_1407ae0d0*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_1407ae0d0(TaggedRBNode_1407ae0d0* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_1407ae0d0** rootPtr = node->rootPtr;
    TaggedRBNode_1407ae0d0* x;
    TaggedRBNode_1407ae0d0* xParent;
    TaggedRBNode_1407ae0d0* y = node;
    TaggedRBNode_1407ae0d0* cx;
    TaggedRBNode_1407ae0d0* cp;

    TaggedRBNode_1407ae0d0* left = node->left;
    TaggedRBNode_1407ae0d0* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode_1407ae0d0* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = FUN_1407a9ea0(rootPtr, x, xParent);
            } else {
                done = FUN_1407a9fe0(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace f4m_1407ae0d0

// @f4 0x1407ae270
namespace f4m_1407ae270 {
struct QueueBlock
{
    uint8_t payload[0x400];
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

void FUN_1407ae270(BlockQueue* queue, bool releaseBlock)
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
}   // namespace f4m_1407ae270

// @f4 0x1407ae2f0
namespace f4m_1407ae2f0 {
extern "C" void FUN_141b13830(void* q);
extern "C" void* FUN_141b138a0(void* q, size_t size);
extern "C" void FUN_1407aad40(void* q);
extern "C" uint8_t DAT_1436d4fc8;

struct _1407ae2f0_Entry {
    uint32_t hash;
};

struct BSTScatterTable_1407ae2f0 {
    uint64_t f00;
    _1407ae2f0_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _1407ae2f0_Page {
    _1407ae2f0_Entry* items[128];
    _1407ae2f0_Page* next;
};

struct _1407ae2f0_Iter {
    _1407ae2f0_Entry** cur;
    _1407ae2f0_Page* page;

    _1407ae2f0_Iter(_1407ae2f0_Entry** c, _1407ae2f0_Page* p) : cur(c), page(p) {}
    bool operator!=(const _1407ae2f0_Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->items + 128) {
            page = page->next;
            if (page) {
                cur = page->items;
            }
        }
    }
};

struct _1407ae2f0_Alloc {
    uint64_t unk00;
    _1407ae2f0_Alloc() { FUN_141b13830(this); }
};

struct _1407ae2f0_ChunkQueue {
    _1407ae2f0_Alloc alloc;
    _1407ae2f0_Page* head;
    _1407ae2f0_Page** tailNext;
    _1407ae2f0_Page* tail;
    _1407ae2f0_Page* freeList;
    _1407ae2f0_Entry** tailEnd;
    _1407ae2f0_Entry** headPtr;
    uint32_t count;

    _1407ae2f0_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_1407ae2f0_ChunkQueue() {
        FUN_1407aad40(this);
    }

    _1407ae2f0_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _1407ae2f0_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_1407ae2f0_Page*)FUN_141b138a0(this, sizeof(_1407ae2f0_Page));
            }
            if (page) {
                page->next = NULL;
                *tailNext = page;
                tailNext = &page->next;
                tail = page;
            } else {
                tail = NULL;
            }
            if (!headPtr) {
                headPtr = (_1407ae2f0_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _1407ae2f0_Entry** EndPtr() const {
        _1407ae2f0_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _1407ae2f0_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _1407ae2f0_Iter(EndPtr(), NULL)
            : _1407ae2f0_Iter(head ? headPtr : NULL, head);
    }

    _1407ae2f0_Iter End() const {
        return _1407ae2f0_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable_1407ae2f0::RehashClearTombstones() {
    if (count != 0) {
        _1407ae2f0_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _1407ae2f0_Entry* const* slot = &buckets[i];
            _1407ae2f0_Entry* e = *slot;
            if (e && e != (_1407ae2f0_Entry*)&DAT_1436d4fc8) {
                _1407ae2f0_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _1407ae2f0_Iter it = queue.Begin();
        _1407ae2f0_Iter end = queue.End();
        while (it != end) {
            _1407ae2f0_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _1407ae2f0_Entry** b = buckets;
            uint32_t idx = e->hash & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;
    }
}
}   // namespace f4m_1407ae2f0

// @f4 0x1407ae5c0
namespace f4m_1407ae5c0 {
struct Token_1407ae5c0 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Owner_1407ae5c0 {
    uint8_t unk00[0x100];
    uint8_t inner[8];
};

extern void (*DAT_1436d8c38)();

Token_1407ae5c0* FUN_141b6f0e0(Token_1407ae5c0* output);
int FUN_1407ae650(void* inner, void* first, Token_1407ae5c0* token, void* second, uint8_t flag, uint32_t count, uint64_t value);

int FUN_1407ae5c0(Owner_1407ae5c0* owner, void* first, void* second, uint8_t flag, uint32_t count, uint64_t value)
{
    Token_1407ae5c0 token;
    int result = FUN_1407ae650(owner->inner, first, FUN_141b6f0e0(&token), second, flag, count, value);
    if (result == 6)
        DAT_1436d8c38();
    return result;
}
}   // namespace f4m_1407ae5c0

// @f4 0x1407ae650
namespace f4m_1407ae650 {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* FUN_1407a8b50(void* table, void* key, void* callback);
void* FUN_1407a8ee0(void* table, void* key, void*** ref);
void FUN_1407ab230(void* slot, int value);
void* FUN_1407aba60(void* table, void* key);
int FUN_1407ae8b0(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void FUN_141b71700(void** handle);
void FUN_141b715e0(void* handle);
bool FUN_141b72000(void* handle, void* key);
void FUN_1407ad0c0();

// Finds or creates an entry for a key, then hands it on.
int FUN_1407ae650(Container* container, void* arg, void* key, void** slot, bool flag, int number, void* extra)
{
    void* item;
    if (flag) {
        item = FUN_1407a8b50(container->sub_80, key, &FUN_1407ad0c0);
    } else {
        item = FUN_1407aba60(container->sub_80, key);
        if (!item) {
            void* handle;
            FUN_141b71700(&handle);
            if (FUN_141b72000(handle, key)) {
                void** handleRef = &handle;
                item = FUN_1407a8ee0(container->sub_80, key, &handleRef);
            }
            FUN_141b715e0(handle);
        }
    }
    if (!item)
        return 1;
    if (*slot == item)
        FUN_1407ab230(slot, 0);
    return FUN_1407ae8b0(container, arg, item, slot, number, extra);
}
}   // namespace f4m_1407ae650

// @f4 0x1407ae750
namespace f4m_1407ae750 {
struct Object;

struct Local
{
    uint8_t unknown000[0x10];
};

Local* FUN_141b6f0e0(Local* local);

void FUN_1407ae650(Object* object, void* source, Local* local, void* context, bool flag, uint32_t value, uint64_t extra);

void FUN_1407ae750(Object* object, void* source, void* context, bool flag, uint32_t value, uint64_t extra)
{
    Local local;
    FUN_1407ae650(object, source, FUN_141b6f0e0(&local), context, flag, value, extra);
}
}   // namespace f4m_1407ae750

// @f4 0x1407ae8b0
namespace f4m_1407ae8b0 {
int FUN_141b6d750(void* object, uint64_t key, int* status, int value);
void FUN_1407ab230(void* other, uint64_t key);
int FUN_1407adcc0(void* object, void* first, uint64_t key, int value, void* extra);

// Generic: forwards to a helper, then takes the second helper's result when the status is 1.
int FUN_1407ae8b0(void* object, void* first, uint64_t key, void* other, int value, void* extra) {
    int status = 0;
    int result = FUN_141b6d750(object, key, &status, value);
    FUN_1407ab230(other, key);
    if (status == 1) {
        return FUN_1407adcc0(object, first, key, value, extra);
    }
    return result;
}
}   // namespace f4m_1407ae8b0

// @f4 0x1407ae940
namespace f4m_1407ae940 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace BtoStreaming {

enum { RequestCapacity = 512, TableCapacity = 2 * RequestCapacity };

struct ResourceEntry {
    unsigned file, extension, directory;
    volatile unsigned control;
    bool queued() const {
        unsigned state = control & 0x70000000;
        return state != 0x30000000 && state != 0x40000000 && state != 0x50000000;
    }
};

struct StreamRequest {
    uint64_t keyHigh, keyLow;
    unsigned priority() const { return unsigned(keyHigh >> 32); }
    void setPriority(unsigned value) {
        keyHigh = (keyHigh & 0xffffffffULL) | (uint64_t(value) << 32);
    }

    StreamRequest *left, *right, **root;
    uintptr_t parentAndBlack;
    StreamRequest** slot;
    ResourceEntry* entry;

    StreamRequest* parent() const {
        return reinterpret_cast<StreamRequest*>(parentAndBlack & ~uintptr_t(1));
    }
    StreamRequest* successor() {
        StreamRequest* child = this;
        StreamRequest* result = 0;
        if (right) {
            result = right;
            while (result->left) {
                result = result->left;
            }
        } else {
            for (StreamRequest* up = parent(); up && !result;) {
                if (up->left == child) {
                    result = up;
                } else {
                    child = up;
                    up = up->parent();
                }
            }
        }
        return result;
    }
    bool active() const { return entry && entry->queued(); }
};

struct RequestList {
    StreamRequest* head;
    RequestList() : head(0) {}
    void push(StreamRequest* r) {
        StreamRequest* previous = head;
        head = r;
        r->right = previous;
    }
};

struct SpinWait {
    unsigned count;
    SpinWait() : count(0) {}
    void wait() {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    long value;
    void acquire() {
        SpinWait spin;
        while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
            spin.wait();
        }
        _mm_mfence();
    }
    void release() {
        _mm_mfence();
        _InterlockedExchange(&value, 0);
    }
};

struct QueueGuard {
    BSNonReentrantSpinLock* lock;
    QueueGuard(BSNonReentrantSpinLock& mutex) : lock(&mutex) { lock->acquire(); }
    void release() {
        if (lock) {
            lock->release();
        }
    }
};

struct IncomingQueue {
    StreamRequest* entries[TableCapacity];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;
};

struct StreamRequestKey {
    const StreamRequest* req;
    StreamRequestKey(const StreamRequest* p) : req(p) {}
    bool operator<(const StreamRequestKey& other) const {
        return (req->keyHigh < other.req->keyHigh) |
               ((req->keyHigh == other.req->keyHigh) & (req->keyLow < other.req->keyLow));
    }
};
struct Streamer;
extern StreamRequest DAT_1436d4f40;
extern StreamRequest* FUN_1407aef10(StreamRequest*, const StreamRequestKey&);
extern void FUN_1407ae0d0(StreamRequest*);
extern void FUN_1407acbc0(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* FUN_1407ad000(IncomingQueue*);
extern void FUN_1407adfc0(Streamer*, StreamRequest**);

struct Streamer {
    StreamRequest* slots[TableCapacity];
    StreamRequest requestPool[RequestCapacity];
    IncomingQueue incoming, freeRequests;
    unsigned char arguments[RequestCapacity][48];
    BSNonReentrantSpinLock lock;
    __declspec(align(64)) StreamRequest searchRequest;
    unsigned idGen;
    StreamRequest *root, *first, *removed;
    unsigned count;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&DAT_1436d4f40);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        FUN_1407acbc0(&root, item, &result);
    }
    void retire(StreamRequest* item, RequestList& discard) {
        StreamRequest* const& tombstone = removed;
        StreamRequest** slot = item->slot;
        *slot = tombstone;
        StreamRequest* previous = discard.head;
        item->slot = 0;
        --count;
        discard.head = item;
        item->right = previous;
    }
    unsigned findFreeSlot(unsigned probe) const {
        unsigned slot = TableCapacity;
        unsigned remaining = TableCapacity;
        while (slot == TableCapacity) {
            if (!remaining) {
                break;
            }
            if (!slots[probe] || slots[probe] == removed) {
                slot = probe;
            }
            --remaining;
            probe = (5 * probe + 1) & (TableCapacity - 1);
        }
        return slot;
    }
    void indexRequest(StreamRequest* item) {
        unsigned slot =
            findFreeSlot((reinterpret_cast<uintptr_t>(item->entry) >> 4) & (TableCapacity - 1));
        item->slot = &slots[slot];
        *item->slot = item;
        ++count;
    }
};

// src: RTTI and modding community. The BGSBtoDB entry database forwards its load-priority merge to
// this streamer.
void FUN_1407ae940(Streamer* queue, unsigned fromPriority, unsigned toPriority) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(toPriority + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = FUN_1407aef10(queue->root, &queue->searchRequest);
        while (item && item->priority() <= fromPriority) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            FUN_1407ae0d0(item);
            if (item->active()) {
                item->setPriority(toPriority);
                item->right = pending;
                pending = item;
            } else {
                queue->retire(item, discard);
            }
            item = next;
        }
        StreamRequest* node = pending;
        while (node) {
            StreamRequest* next = node->right;
            queue->insert(node);
            node = next;
        }
        while (StreamRequest* entry = FUN_1407ad000(&queue->incoming)) {
            _mm_mfence();
            if (entry->active()) {
                unsigned priority = entry->priority();
                if (priority > toPriority && priority <= fromPriority) {
                    entry->setPriority(toPriority);
                }
                queue->insert(entry);
                queue->indexRequest(entry);
            } else {
                discard.push(entry);
            }
        }
        guard.release();
    }
    FUN_1407adfc0(queue, &discard.head);
}

} // namespace BtoStreaming
}   // namespace f4m_1407ae940

// @f4 0x1407aed30
namespace f4m_1407aed30 {
struct PointerPoolBlock {
    void* items[128];
    PointerPoolBlock* next;
};

struct PointerBlockPool {
    void* heap[2];
    PointerPoolBlock** tailLink;
    PointerPoolBlock* currentBlock;
    PointerPoolBlock* freeBlocks;
    void** cursor;
    PointerPoolBlock* firstBlock;
    int count;
};

extern void* FUN_141b138a0(PointerBlockPool* pool, unsigned long long size);

// src: reasoned name (hands out the next pointer slot, chaining a new 0x400-byte block when full)
void** PointerBlockPool_AllocateSlot(PointerBlockPool* pool)
{
    if (!pool->currentBlock || pool->cursor == pool->currentBlock->items + 128) {
        PointerPoolBlock* block = pool->freeBlocks;
        if (block)
            pool->freeBlocks = block->next;
        else
            block = static_cast<PointerPoolBlock*>(FUN_141b138a0(pool, sizeof(PointerPoolBlock)));
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->currentBlock = block;
        pool->cursor = block->items;
        if (!pool->firstBlock)
            pool->firstBlock = block;
    }
    ++pool->count;
    return pool->cursor++;
}
}   // namespace f4m_1407aed30

// @f4 0x1407aedc0
namespace f4m_1407aedc0 {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

struct StreamRequest_1400f31f0
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
};

// request used as the key when a null request is compared
extern StreamRequest_1400f31f0 DAT_1436d4f40;

// key wrapper built from a request pointer
struct StreamRequestKey_1400f31f0
{
    StreamRequest_1400f31f0* pReq;

    StreamRequestKey_1400f31f0(StreamRequest_1400f31f0* apReq) : pReq(apReq) {}

    bool operator<(const StreamRequestKey_1400f31f0& arRHS) const
    {
        return ((pReq->uiKeyLow < arRHS.pReq->uiKeyLow) & (pReq->uiKeyHigh == arRHS.pReq->uiKeyHigh)) | (pReq->uiKeyHigh < arRHS.pReq->uiKeyHigh);
    }
};

// BSTIntrusiveRBTree::Insert
void FUN_1407acbc0(StreamRequest_1400f31f0*& aprRoot, StreamRequest_1400f31f0* apNode, StreamRequest_1400f31f0*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer_1400f31f0
{
    uint8_t pad00000[0x14488];
    StreamRequest_1400f31f0* pRoot;
    StreamRequest_1400f31f0* pFirst;

    static const StreamRequestKey_1400f31f0& GetKey(StreamRequest_1400f31f0* apReq)
    {
        const StreamRequestKey_1400f31f0& kKey = apReq ? StreamRequestKey_1400f31f0(apReq) : StreamRequestKey_1400f31f0(&DAT_1436d4f40);
        const StreamRequestKey_1400f31f0* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void FUN_1407aedc0(StreamRequest_1400f31f0* apReq);
};

void Streamer_1400f31f0::FUN_1407aedc0(StreamRequest_1400f31f0* apReq)
{
    StreamRequest_1400f31f0* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    FUN_1407acbc0(pRoot, apReq, pcurr);
}
}   // namespace f4m_1407aedc0

// @f4 0x1407aee50
namespace f4m_1407aee50 {
struct TreeNode_1407aee50 {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode_1407aee50* next;
};

struct NodePtr_1407aee50 {
    TreeNode_1407aee50* p;
    NodePtr_1407aee50(TreeNode_1407aee50* x) : p(x) {}
    NodePtr_1407aee50(const NodePtr_1407aee50& o) : p(o.p) {}
};

extern TreeNode_1407aee50 DAT_1436d4f40;
extern "C" void FUN_1407acbc0(void* tree, TreeNode_1407aee50* node, TreeNode_1407aee50** outInserted);

struct Owner_1407aee50 {
    uint8_t headerBlock[0x14488];
    void* treeRoot;
    TreeNode_1407aee50* minNode;
};

static inline bool KeyLess_1407aee50(const TreeNode_1407aee50* a, const TreeNode_1407aee50* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x14488)
void SpliceListToTree_1407aee50(Owner_1407aee50* owner, TreeNode_1407aee50** listHead) {
    TreeNode_1407aee50* node = *listHead;
    while (node != 0) {
        TreeNode_1407aee50* next = node->next;
        NodePtr_1407aee50 curMin = owner->minNode ? NodePtr_1407aee50(owner->minNode) : NodePtr_1407aee50(&DAT_1436d4f40);
        if (KeyLess_1407aee50(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode_1407aee50* inserted;
        FUN_1407acbc0(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace f4m_1407aee50

// @f4 0x1407aef10
namespace f4m_1407aef10 {
struct TreeKey {
    uint64_t high;
    uint64_t low;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowLess = x.low < y.low;
    bool highLess = x.high < y.high;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowMore = x.low > y.low;
    bool highMore = x.high > y.high;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* left;   // +0x10
    TreeNode* right;  // +0x18
};

extern TreeKey DAT_1436d4f40;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* FUN_1407aef10(TreeNode* node, const TreeKey* const& keyRef)
{
    TreeNode* result = 0;
    KeyRef best(&DAT_1436d4f40);
    while (node) {
        const TreeKey& key = *keyRef;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = node ? KeyRef(&node->key) : KeyRef(&DAT_1436d4f40);
        if (!(*ref.key < key) && *ref.key < *best.key) {
            result = node;
            best = ref;
        }
        if (key < *ref.key)
            node = node->left;
        else if (key > *ref.key)
            node = node->right;
    }
    return result;
}
}   // namespace f4m_1407aef10
