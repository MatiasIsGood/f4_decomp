// src/f4staging/f4blk_1407b0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x1407b70f0
namespace f4m_1407b70f0 {
// A 0x400-byte block of pooled items followed by the link to the next block.
struct PoolBlock
{
    uint8_t items[0x400];
    PoolBlock* next;  // 0x400
};

// Pool of chained blocks with a list of free blocks for reuse.
struct BlockPool
{
    void* owner;              // 0x00
    PoolBlock* head;          // 0x08
    PoolBlock** tailLink;     // 0x10
    PoolBlock* currentBlock;  // 0x18
    PoolBlock* freeBlocks;    // 0x20
    void* cursor;             // 0x28
    PoolBlock* readBlock;     // 0x30

    void FUN_1407b70f0(bool release);
};

void FUN_141b138c0(BlockPool* pool, PoolBlock* block);

// Removes the first block from the chain, releasing it or keeping it on the free list.
void BlockPool::FUN_1407b70f0(bool release)
{
    PoolBlock* block = head;
    PoolBlock* next = block->next;
    if (block == currentBlock)
    {
        tailLink = &head;
        cursor = 0;
        readBlock = 0;
        currentBlock = 0;
    }
    else
    {
        readBlock = next;
    }
    if (release)
    {
        FUN_141b138c0(this, block);
        head = next;
    }
    else
    {
        block->next = freeBlocks;
        PoolBlock* removed = head;
        head = next;
        freeBlocks = removed;
    }
}
}   // namespace f4m_1407b70f0

// @f4 0x1407b7170
namespace f4m_1407b7170 {
extern "C" void FUN_141b13830(void* q);
extern "C" void* FUN_141b138a0(void* q, size_t size);
extern "C" void FUN_1407b39b0(void* q);
extern "C" uint8_t DAT_1436d4fcc;

struct _1407b7170_Entry {
    uint32_t hash;
};

struct BSTScatterTable_1407b7170 {
    uint64_t f00;
    _1407b7170_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _1407b7170_Page {
    _1407b7170_Entry* items[128];
    _1407b7170_Page* next;
};

struct _1407b7170_Iter {
    _1407b7170_Entry** cur;
    _1407b7170_Page* page;

    _1407b7170_Iter(_1407b7170_Entry** c, _1407b7170_Page* p) : cur(c), page(p) {}
    bool operator!=(const _1407b7170_Iter& o) const { return cur != o.cur; }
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

struct _1407b7170_Alloc {
    uint64_t unk00;
    _1407b7170_Alloc() { FUN_141b13830(this); }
};

struct _1407b7170_ChunkQueue {
    _1407b7170_Alloc alloc;
    _1407b7170_Page* head;
    _1407b7170_Page** tailNext;
    _1407b7170_Page* tail;
    _1407b7170_Page* freeList;
    _1407b7170_Entry** tailEnd;
    _1407b7170_Entry** headPtr;
    uint32_t count;

    _1407b7170_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_1407b7170_ChunkQueue() {
        FUN_1407b39b0(this);
    }

    _1407b7170_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _1407b7170_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_1407b7170_Page*)FUN_141b138a0(this, sizeof(_1407b7170_Page));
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
                headPtr = (_1407b7170_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _1407b7170_Entry** EndPtr() const {
        _1407b7170_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _1407b7170_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _1407b7170_Iter(EndPtr(), NULL)
            : _1407b7170_Iter(head ? headPtr : NULL, head);
    }

    _1407b7170_Iter End() const {
        return _1407b7170_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable_1407b7170::RehashClearTombstones() {
    if (count != 0) {
        _1407b7170_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _1407b7170_Entry* const* slot = &buckets[i];
            _1407b7170_Entry* e = *slot;
            if (e && e != (_1407b7170_Entry*)&DAT_1436d4fcc) {
                _1407b7170_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _1407b7170_Iter it = queue.Begin();
        _1407b7170_Iter end = queue.End();
        while (it != end) {
            _1407b7170_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _1407b7170_Entry** b = buckets;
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
}   // namespace f4m_1407b7170

// @f4 0x1407b73f0
namespace f4m_1407b73f0 {
struct Token_1407b73f0 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Owner_1407b73f0 {
    uint8_t unk00[0x100];
    uint8_t inner[8];
};

extern void (*DAT_1436d8c38)();

Token_1407b73f0* FUN_141b6f0e0(Token_1407b73f0* output);
int FUN_1407b7480(void* inner, void* first, Token_1407b73f0* token, void* second, uint8_t flag, uint32_t count, uint64_t value);

int FUN_1407b73f0(Owner_1407b73f0* owner, void* first, void* second, uint8_t flag, uint32_t count, uint64_t value)
{
    Token_1407b73f0 token;
    int result = FUN_1407b7480(owner->inner, first, FUN_141b6f0e0(&token), second, flag, count, value);
    if (result == 6)
        DAT_1436d8c38();
    return result;
}
}   // namespace f4m_1407b73f0

// @f4 0x1407b7480
namespace f4m_1407b7480 {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* FUN_1407b17c0(void* table, void* key, void* callback);
void* FUN_1407b1b50(void* table, void* key, void*** ref);
void FUN_1407b4020(void* slot, int value);
void* FUN_1407b4640(void* table, void* key);
int FUN_1407b76f0(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void FUN_141b71700(void** handle);
void FUN_141b715e0(void* handle);
bool FUN_141b72000(void* handle, void* key);
void FUN_1407b6010();

// Finds or creates an entry for a key, then hands it on.
int FUN_1407b7480(Container* container, void* arg, void* key, void** slot, bool flag, int number, void* extra)
{
    void* item;
    if (flag) {
        item = FUN_1407b17c0(container->sub_80, key, &FUN_1407b6010);
    } else {
        item = FUN_1407b4640(container->sub_80, key);
        if (!item) {
            void* handle;
            FUN_141b71700(&handle);
            if (FUN_141b72000(handle, key)) {
                void** handleRef = &handle;
                item = FUN_1407b1b50(container->sub_80, key, &handleRef);
            }
            FUN_141b715e0(handle);
        }
    }
    if (!item)
        return 1;
    if (*slot == item)
        FUN_1407b4020(slot, 0);
    return FUN_1407b76f0(container, arg, item, slot, number, extra);
}
}   // namespace f4m_1407b7480

// @f4 0x1407b7580
namespace f4m_1407b7580 {
struct Tmp_1407b7580
{
    char data[0x10];
};

void* FUN_141b6f0e0(Tmp_1407b7580* tmp);

struct Owner_1407b7580
{
    void FUN_1407b7480(void* a, void* tmp, void* b, bool flag, uint32_t n, void* p);
    void FUN_1407b7580(void* a, void* b, bool flag, uint32_t n, void* p);
};

void Owner_1407b7580::FUN_1407b7580(void* a, void* b, bool flag, uint32_t n, void* p)
{
    Tmp_1407b7580 tmp;
    FUN_1407b7480(a, FUN_141b6f0e0(&tmp), b, flag, n, p);
}
}   // namespace f4m_1407b7580

// @f4 0x1407b76f0
namespace f4m_1407b76f0 {
// FUN_1407b76f0: looks up an entry and, when a new slot was claimed, fills it in.
// src: reasoned name (callees 0x141b6d750/0x1407b4020/0x1407b69a0).

int32_t FUN_141b6d750(void* a1, void* a2, int32_t* claimed, uint32_t a4);
void FUN_1407b4020(void* a1, void* a2);
int32_t FUN_1407b69a0(void* a1, void* a2, void* a3, uint32_t a4, void* a5);

int32_t FUN_1407b76f0(void* a1, void* a2, void* a3, void* a4, uint32_t a5, void* a6)
{
    int32_t claimed = 0;
    int32_t result = FUN_141b6d750(a1, a3, &claimed, a5);
    FUN_1407b4020(a4, a3);
    if (claimed == 1)
        return FUN_1407b69a0(a1, a2, a3, a5, a6);
    return result;
}
}   // namespace f4m_1407b76f0

// @f4 0x1407b7780
namespace f4m_1407b7780 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace BttStreaming {

enum { RequestCapacity = 1024, TableCapacity = 2 * RequestCapacity };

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
extern StreamRequest DAT_1436d4f80;
extern StreamRequest* FUN_1407b7d50(StreamRequest*, const StreamRequestKey&);
extern void FUN_1407b6f50(StreamRequest*);
extern void FUN_1407b5b20(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* FUN_1407b5f30(IncomingQueue*);
extern void FUN_1407b6e60(Streamer*, StreamRequest**);

struct Streamer {
    StreamRequest* slots[TableCapacity];
    StreamRequest requestPool[RequestCapacity];
    IncomingQueue incoming, freeRequests;
    unsigned char arguments[RequestCapacity][24];
    BSNonReentrantSpinLock lock;
    __declspec(align(64)) StreamRequest searchRequest;
    unsigned idGen;
    StreamRequest *root, *first, *removed;
    unsigned count;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&DAT_1436d4f80);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        FUN_1407b5b20(&root, item, &result);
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

// src: RTTI and modding community. The BGSBttDB entry database forwards its load-priority merge to
// this streamer.
void FUN_1407b7780(Streamer* queue, unsigned fromPriority, unsigned toPriority) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(toPriority + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = FUN_1407b7d50(queue->root, &queue->searchRequest);
        while (item && item->priority() <= fromPriority) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            FUN_1407b6f50(item);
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
        while (StreamRequest* entry = FUN_1407b5f30(&queue->incoming)) {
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
    FUN_1407b6e60(queue, &discard.head);
}

} // namespace BttStreaming
}   // namespace f4m_1407b7780

// @f4 0x1407b7b70
namespace f4m_1407b7b70 {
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

void** FUN_1407b7b70(SlotQueue* queue)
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
}   // namespace f4m_1407b7b70

// @f4 0x1407b7c00
namespace f4m_1407b7c00 {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

struct StreamRequest_1400f31f0
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
};

// request used as the key when a null request is compared
extern StreamRequest_1400f31f0 DAT_1436d4f80;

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
void FUN_1407b5b20(StreamRequest_1400f31f0*& aprRoot, StreamRequest_1400f31f0* apNode, StreamRequest_1400f31f0*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer_1400f31f0
{
    uint8_t pad00000[0x22488];
    StreamRequest_1400f31f0* pRoot;
    StreamRequest_1400f31f0* pFirst;

    static const StreamRequestKey_1400f31f0& GetKey(StreamRequest_1400f31f0* apReq)
    {
        const StreamRequestKey_1400f31f0& kKey = apReq ? StreamRequestKey_1400f31f0(apReq) : StreamRequestKey_1400f31f0(&DAT_1436d4f80);
        const StreamRequestKey_1400f31f0* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void FUN_1407b7c00(StreamRequest_1400f31f0* apReq);
};

void Streamer_1400f31f0::FUN_1407b7c00(StreamRequest_1400f31f0* apReq)
{
    StreamRequest_1400f31f0* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    FUN_1407b5b20(pRoot, apReq, pcurr);
}
}   // namespace f4m_1407b7c00

// @f4 0x1407b7c90
namespace f4m_1407b7c90 {
struct TreeNode_1407b7c90 {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode_1407b7c90* next;
};

struct NodePtr_1407b7c90 {
    TreeNode_1407b7c90* p;
    NodePtr_1407b7c90(TreeNode_1407b7c90* x) : p(x) {}
    NodePtr_1407b7c90(const NodePtr_1407b7c90& o) : p(o.p) {}
};

extern TreeNode_1407b7c90 DAT_1436d4f80;
extern "C" void FUN_1407b5b20(void* tree, TreeNode_1407b7c90* node, TreeNode_1407b7c90** outInserted);

struct Owner_1407b7c90 {
    uint8_t headerBlock[0x22488];
    void* treeRoot;
    TreeNode_1407b7c90* minNode;
};

static inline bool KeyLess_1407b7c90(const TreeNode_1407b7c90* a, const TreeNode_1407b7c90* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x22488)
void SpliceListToTree_1407b7c90(Owner_1407b7c90* owner, TreeNode_1407b7c90** listHead) {
    TreeNode_1407b7c90* node = *listHead;
    while (node != 0) {
        TreeNode_1407b7c90* next = node->next;
        NodePtr_1407b7c90 curMin = owner->minNode ? NodePtr_1407b7c90(owner->minNode) : NodePtr_1407b7c90(&DAT_1436d4f80);
        if (KeyLess_1407b7c90(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode_1407b7c90* inserted;
        FUN_1407b5b20(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace f4m_1407b7c90

// @f4 0x1407b7d50
namespace f4m_1407b7d50 {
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

extern TreeKey DAT_1436d4f80;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* FUN_1407b7d50(TreeNode* node, const TreeKey* const& keyRef)
{
    TreeNode* result = 0;
    KeyRef best(&DAT_1436d4f80);
    while (node) {
        const TreeKey& key = *keyRef;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = node ? KeyRef(&node->key) : KeyRef(&DAT_1436d4f80);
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
}   // namespace f4m_1407b7d50

// @f4 0x1407b7e80
namespace f4m_1407b7e80 {
struct HashKey_1407b7e80
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey_1407b7e80** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey_1407b7e80* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey_1407b7e80** FUN_1407b7e80(HashTable* table, const HashKey_1407b7e80* key, HashKey_1407b7e80* removed)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey_1407b7e80** result = 0;
    unsigned int index = key->low & mask;
    do {
        HashKey_1407b7e80** slot = &table->entries[index];
        HashKey_1407b7e80* entry = *slot;
        if (entry == 0) {
            if (result == 0) {
                result = slot;
            }
            probes = 1;
        } else if (entry == removed) {
            if (result == 0) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else {
            bool sameId = CombineKey(entry) == CombineKey(key);
            bool sameExtra = entry->extra == key->extra;
            if (sameId & sameExtra) {
                result = slot;
                probes = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        }
    } while (--probes != 0);
    return result;
}
}   // namespace f4m_1407b7e80

// @f4 0x1407b7f40
namespace f4m_1407b7f40 {
struct BGSDistantTreeBlock_InstanceData;  // BGSDistantTreeBlock::InstanceData
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BGSDistantTreeBlock::InstanceData, BSTArrayHeapAllocator>
struct BGSDistantTreeBlock_InstanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BGSDistantTreeBlock_InstanceDataArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 16  /* sizeof(BGSDistantTreeBlock::InstanceData) */);
}
}   // namespace f4m_1407b7f40

// @f4 0x1407b7fa0
namespace f4m_1407b7fa0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_1407b5910(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1407b7fa0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_1407b5910(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1407b7fa0
