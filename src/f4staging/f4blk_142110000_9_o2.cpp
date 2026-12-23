// src/f4staging/f4blk_142110000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>

// @f4 0x1421191c0
namespace f4m_1421191c0 {
struct Object_1421191c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    char* data;        
    uint32_t capacity; 
    uint32_t position; 
};

int FUN_1421191c0(Object_1421191c0* self, void* src, int count)
{
    int position = self->position;
    int capacity = self->capacity;
    int available = capacity - position;

    if (position + count > capacity)
        count = available;

    if (count > 0) {
        memcpy(src, self->data + position, count);
        self->position += count;
    }

    return count;
}
}   // namespace f4m_1421191c0

// @f4 0x142119210
namespace f4m_142119210 {
struct EntryNode_142119210 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_142119210* apEntry);
extern "C" void FUN_142118e80(void* apQueue, EntryNode_142119210* apEntry);

struct QueueSlot_142119210 {
    EntryNode_142119210* pHead;
    EntryNode_142119210** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_142119210* apEntry) {
        FUN_142118e80(this, apEntry);
    }
};

struct BucketQueue_142119210 {
    QueueSlot_142119210 Buckets[2];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_142119210* apEntry) {
        uint32_t s = uiStep + 1U;
        Buckets[s & 1U].Push(apEntry);
    }
};

struct EntryDBBase_142119210 {
    uint64_t aHeader[272];
    BucketQueue_142119210 Queue;

    void Release(EntryNode_142119210* apEntry);
};

// src: PC_PDB_2019 0x142119210
void EntryDBBase_142119210::Release(EntryNode_142119210* apEntry) {
    if (FUN_141b6e100(apEntry)) {
        Queue.Push(apEntry);
    }
}
}   // namespace f4m_142119210

// @f4 0x142119260
namespace f4m_142119260 {
struct EntryNode_142119260 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_142119260* apEntry);
extern "C" void FUN_142118e80(void* apQueue, EntryNode_142119260* apEntry);

struct QueueSlot_142119260 {
    EntryNode_142119260* pHead;
    EntryNode_142119260** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_142119260* apEntry) {
        FUN_142118e80(this, apEntry);
    }
};

struct BucketQueue_142119260 {
    QueueSlot_142119260 Buckets[2];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_142119260* apEntry) {
        uint32_t s = uiStep + (2U - 1U);
        Buckets[s & (2U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_142119260 {
    uint64_t aHeader[304];
    BucketQueue_142119260 ReleaseQueue;
};

extern "C" EntryDBMgr_142119260* DAT_146577f78;

// src: PC_PDB_2019 0x142119260
void ReleaseHandle_142119260(EntryNode_142119260* apEntry) {
    if (apEntry) {
        EntryDBMgr_142119260* db = DAT_146577f78;
        if (FUN_141b6e100(apEntry)) {
            db->ReleaseQueue.Push(apEntry);
        }
    }
}
}   // namespace f4m_142119260

// @f4 0x1421192b0
namespace f4m_1421192b0 {
extern "C" {
extern char FUN_1438676c0;
extern uint8_t FUN_1438cc980[];
extern uint32_t FUN_1438cce00;
bool __fastcall FUN_142118510(void* entry, void* data);
void* __fastcall FUN_142118f70();
void __fastcall FUN_141b41e60(void* str);
void __fastcall FUN_141b6d030(void* entry);
void __fastcall FUN_141b0f450(void* mgr, uint32_t* state);
void __fastcall FUN_141b0f2e0(void* mgr, void* ptr, bool aligned);
void __fastcall FUN_142118e80(void* queue, void* entry);
}

namespace BSResource {

struct VolInt_1421192b0 {
    volatile long v;
    explicit VolInt_1421192b0(long x) : v(x) {}
};

struct Entry_1421192b0 {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt_1421192b0 uiState;
    uint8_t pad10[0x10];
    void* pData;
};

struct Queue_1421192b0 {
    uint8_t pad00[0x18];
};

struct EntryDBBase_1421192b0 {
    uint8_t pad00[0x80];
    VolInt_1421192b0 kLock;
    uint32_t pad84;
    Entry_1421192b0** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x7e4];
    Queue_1421192b0 aQueues[0x2];

    void ReleaseEntry(Entry_1421192b0* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x1421192b0
void EntryDBBase_1421192b0::ReleaseEntry(Entry_1421192b0* apEntry, uint32_t auiSlot) {
    VolInt_1421192b0 desired((long)0x80000000);
    VolInt_1421192b0 expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (FUN_142118510(apEntry, &apEntry->pData)) {
            VolInt_1421192b0 des2((long)0x70000000);
            VolInt_1421192b0 exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry_1421192b0** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry_1421192b0* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry_1421192b0*>(&FUN_1438676c0);
                        ++uiTombstones;
                        --uiCount;
                        res = 0;
                        break;
                    }
                    if (cur == 0) {
                        rem = 1;
                    } else {
                        idx = (idx * 5 + 1) & mask;
                    }
                } while (--rem != 0);
            }
        }
        _mm_mfence();
        VolInt_1421192b0 zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        void* pData = apEntry->pData;
        apEntry->pData = 0;
        if (pData != FUN_142118f70()) {
            if (pData) {
                FUN_141b41e60(static_cast<uint8_t*>(pData) + 8);
            }
            if (FUN_1438cce00 != 2) {
                FUN_141b0f450(FUN_1438cc980, &FUN_1438cce00);
            }
            FUN_141b0f2e0(FUN_1438cc980, pData, false);
        }
        FUN_141b6d030(apEntry);
        if (FUN_1438cce00 != 2) {
            FUN_141b0f450(FUN_1438cc980, &FUN_1438cce00);
        }
        FUN_141b0f2e0(FUN_1438cc980, apEntry, false);
    } else {
        FUN_142118e80(&aQueues[(auiSlot - 1) & 0x1], apEntry);
    }
}

} // namespace BSResource
}   // namespace f4m_1421192b0

// @f4 0x142119650
namespace f4m_142119650 {
struct _142119650_Node;
extern "C" bool FUN_142115570(_142119650_Node** root, _142119650_Node** fixNode, _142119650_Node** fixParent);
extern "C" bool FUN_1421156b0(_142119650_Node** root, _142119650_Node** fixNode, _142119650_Node** fixParent);

struct _142119650_Node {
    uint8_t pad_0[0x10];
    _142119650_Node* left;
    _142119650_Node* right;
    _142119650_Node** root;
    uintptr_t parentColor;
};

// Unlinks and rebalances a red-black tree node.
// src: PC_PDB_2019 0x142119650
void UnlinkRBNode_142119650(_142119650_Node* z) {
    bool isBlack = (z->parentColor & 1) != 0;
    _142119650_Node** rootPtr = z->root;
    _142119650_Node* leftNode = z->left;
    _142119650_Node* y = z;
    _142119650_Node* fixNode;
    _142119650_Node* fixParent;
    _142119650_Node* fn;
    _142119650_Node* fp;
    _142119650_Node* nRight;

    if (!leftNode) {
        fn = z->right;
        fixNode = fn;
    } else {
        nRight = z->right;
        if (!nRight) {
            fn = leftNode;
            fixNode = fn;
        } else {
            y = nRight;
            while (y->left) {
                y = y->left;
            }
            fn = y->right;
            fixNode = fn;
        }
    }

    if (y == z) {
        fp = (_142119650_Node*)(z->parentColor & ~(uintptr_t)1);
        fixParent = fp;
        if (fn) {
            fn->parentColor &= 1;
            fn->parentColor |= (uintptr_t)fp;
        }
        if (fp) {
            if (z == fp->left) {
                fp->left = fn;
            } else {
                fp->right = fn;
            }
        } else {
            *rootPtr = fn;
        }
    } else {
        leftNode->parentColor &= 1;
        leftNode->parentColor |= (uintptr_t)y;
        y->left = leftNode;
        if (nRight == y) {
            fp = y;
            fixParent = fp;
        } else {
            fp = (_142119650_Node*)(y->parentColor & ~(uintptr_t)1);
            fixParent = fp;
            if (fn) {
                fn->parentColor &= 1;
                fn->parentColor |= (uintptr_t)fp;
            }
            fp->left = fn;
            y->right = nRight;
            nRight->parentColor &= 1;
            nRight->parentColor |= (uintptr_t)y;
        }
        _142119650_Node* zParent = (_142119650_Node*)(z->parentColor & ~(uintptr_t)1);
        if (zParent) {
            if (z == zParent->left) {
                zParent->left = y;
            } else {
                zParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->parentColor &= 1;
        y->parentColor |= (uintptr_t)zParent;
        bool yBlack = (y->parentColor & 1) != 0;
        if (isBlack) y->parentColor |= 1;
        else y->parentColor &= ~(uintptr_t)1;
        isBlack = yBlack;
    }

    if (isBlack) {
        bool stop = false;
        while (!stop) {
            if (fn == *rootPtr) break;
            if (fn && (fn->parentColor & 1) == 0) break;
            if ((fn == fp->left)
                ? FUN_142115570(rootPtr, &fixNode, &fixParent)
                : FUN_1421156b0(rootPtr, &fixNode, &fixParent)) {
                fn = fixNode;
                break;
            }
            fn = fixNode;
            fp = fixParent;
        }
        if (fn) {
            fn->parentColor |= 1;
        }
    }
}
}   // namespace f4m_142119650

// @f4 0x1421197f0
namespace f4m_1421197f0 {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void FUN_141b138c0(List* list, Entry* entry);

void FUN_1421197f0(List* list, bool removeNow)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (removeNow)
    {
        FUN_141b138c0(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace f4m_1421197f0

// @f4 0x142119870
namespace f4m_142119870 {
extern "C" void FUN_141b13830(void* q);
extern "C" void* FUN_141b138a0(void* q, size_t size);
extern "C" void FUN_1421165d0(void* q);
extern "C" uint8_t DAT_1438676c0;

struct _142119870_Entry {
    uint32_t hash;
};

struct BSTScatterTable_142119870 {
    uint64_t f00;
    _142119870_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _142119870_Page {
    _142119870_Entry* items[128];
    _142119870_Page* next;
};

struct _142119870_Iter {
    _142119870_Entry** cur;
    _142119870_Page* page;

    _142119870_Iter(_142119870_Entry** c, _142119870_Page* p) : cur(c), page(p) {}
    bool operator!=(const _142119870_Iter& o) const { return cur != o.cur; }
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

struct _142119870_Alloc {
    uint64_t unk00;
    _142119870_Alloc() { FUN_141b13830(this); }
};

struct _142119870_ChunkQueue {
    _142119870_Alloc alloc;
    _142119870_Page* head;
    _142119870_Page** tailNext;
    _142119870_Page* tail;
    _142119870_Page* freeList;
    _142119870_Entry** tailEnd;
    _142119870_Entry** headPtr;
    uint32_t count;

    _142119870_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_142119870_ChunkQueue() {
        FUN_1421165d0(this);
    }

    _142119870_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _142119870_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_142119870_Page*)FUN_141b138a0(this, sizeof(_142119870_Page));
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
                headPtr = (_142119870_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _142119870_Entry** EndPtr() const {
        _142119870_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _142119870_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _142119870_Iter(EndPtr(), NULL)
            : _142119870_Iter(head ? headPtr : NULL, head);
    }

    _142119870_Iter End() const {
        return _142119870_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: PC_PDB_2019 0x142119870
void BSTScatterTable_142119870::RehashClearTombstones() {
    if (count != 0) {
        _142119870_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _142119870_Entry* const* slot = &buckets[i];
            _142119870_Entry* e = *slot;
            if (e && e != (_142119870_Entry*)&DAT_1438676c0) {
                _142119870_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _142119870_Iter it = queue.Begin();
        _142119870_Iter end = queue.End();
        while (it != end) {
            _142119870_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _142119870_Entry** b = buckets;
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
}   // namespace f4m_142119870

// @f4 0x142119af0
namespace f4m_142119af0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace CombinedCellGeometryStreaming {

enum { RequestCapacity = 2, TableCapacity = 2 * RequestCapacity };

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
extern StreamRequest DAT_143867680;
extern StreamRequest* FUN_14211a0b0(StreamRequest*, const StreamRequestKey&);
extern void FUN_142119650(StreamRequest*);
extern void FUN_142118300(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* FUN_142118720(IncomingQueue*);
extern void FUN_142119530(Streamer*, StreamRequest**);

struct Streamer {
    StreamRequest* slots[TableCapacity];
    __declspec(align(128)) StreamRequest requestPool[RequestCapacity];
    IncomingQueue incoming, freeRequests;
    unsigned char arguments[RequestCapacity][16];
    __declspec(align(128)) BSNonReentrantSpinLock lock;
    __declspec(align(64)) StreamRequest searchRequest;
    unsigned idGen;
    StreamRequest *root, *first, *removed;
    unsigned count;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&DAT_143867680);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        FUN_142118300(&root, item, &result);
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

// src: RTTI and modding community. The BGSCombinedCellGeometryDB entry database forwards its load-priority
// merge to this streamer.
void FUN_142119af0(Streamer* queue, unsigned fromPriority, unsigned toPriority) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(toPriority + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = FUN_14211a0b0(queue->root, &queue->searchRequest);
        while (item && item->priority() <= fromPriority) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            FUN_142119650(item);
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
        while (StreamRequest* entry = FUN_142118720(&queue->incoming)) {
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
    FUN_142119530(queue, &discard.head);
}

} // namespace CombinedCellGeometryStreaming
}   // namespace f4m_142119af0

// @f4 0x142119ed0
namespace f4m_142119ed0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x10];
    Object6* m10; // +0x10
    Object2* m18; // +0x18
    Object3* m20; // +0x20
    Object7* m28; // +0x28
    void* m30; // +0x30
    int m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x400];
    unsigned char m400; // +0x400
};

struct Object3
{
    uint8_t pad0[0x400];
    void* m400; // +0x400
};

struct Object4
{
    uint8_t pad0[0x400];
    unsigned char m400; // +0x400
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    void* m0; // +0x0
};

struct Object7
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void* FUN_141b138a0(Object*, int, void*);

void* FUN_142119ed0(Object* apArg1)
{
    void* value;
    void* result;
    Object5* sub;
    void* value6;
    Object7* value8;
    if (apArg1->m18 != 0)
    {
        if ((void*)apArg1->m28 != (void*)&apArg1->m18->m400)
        {
            goto L_72;
        }
    }
    Object4* value3;
    void* value4;
    if (apArg1->m20 != 0)
    {
        value = apArg1->m20;
        apArg1->m20 = (Object3*)apArg1->m20->m400;
        value3 = (Object4*)value;
        value4 = apArg1->m20->m400;
    }
    else
    {
        result = FUN_141b138a0(apArg1, 0x408, apArg1->m20);
        value3 = (Object4*)result;
        value4 = result;
    }
    if (value3 != 0)
    {
        sub = (Object5*)&value3->m400;
        sub->m0 = 0;
        value6 = apArg1->m10;
        apArg1->m10->m0 = value3;
        apArg1->m10 = (Object6*)sub;
    }
    apArg1->m18 = (Object2*)value3;
    apArg1->m28 = (Object7*)value3;
    if (apArg1->m30 == 0)
    {
        apArg1->m30 = value3;
    }
    L_72: ;
    value8 = apArg1->m28;
    ++apArg1->m38;
    apArg1->m28 = (Object7*)&value8->m8;
    return value8;
}
}   // namespace f4m_142119ed0

// @f4 0x142119f60
namespace f4m_142119f60 {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

struct StreamRequest_1400f31f0
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
};

// request used as the key when a null request is compared
extern StreamRequest_1400f31f0 DAT_143867680;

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
void FUN_142118300(StreamRequest_1400f31f0*& aprRoot, StreamRequest_1400f31f0* apNode, StreamRequest_1400f31f0*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer_1400f31f0
{
    uint8_t pad00000[0x708];
    StreamRequest_1400f31f0* pRoot;
    StreamRequest_1400f31f0* pFirst;

    static const StreamRequestKey_1400f31f0& GetKey(StreamRequest_1400f31f0* apReq)
    {
        const StreamRequestKey_1400f31f0& kKey = apReq ? StreamRequestKey_1400f31f0(apReq) : StreamRequestKey_1400f31f0(&DAT_143867680);
        const StreamRequestKey_1400f31f0* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void FUN_142119f60(StreamRequest_1400f31f0* apReq);
};

void Streamer_1400f31f0::FUN_142119f60(StreamRequest_1400f31f0* apReq)
{
    StreamRequest_1400f31f0* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    FUN_142118300(pRoot, apReq, pcurr);
}
}   // namespace f4m_142119f60

// @f4 0x142119ff0
namespace f4m_142119ff0 {
struct TreeNode_142119ff0 {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode_142119ff0* next;
};

struct NodePtr_142119ff0 {
    TreeNode_142119ff0* p;
    NodePtr_142119ff0(TreeNode_142119ff0* x) : p(x) {}
    NodePtr_142119ff0(const NodePtr_142119ff0& o) : p(o.p) {}
};

extern TreeNode_142119ff0 DAT_143867680;
extern "C" void FUN_142118300(void* tree, TreeNode_142119ff0* node, TreeNode_142119ff0** outInserted);

struct Owner_142119ff0 {
    uint8_t headerBlock[0x708];
    void* treeRoot;
    TreeNode_142119ff0* minNode;
};

static inline bool KeyLess_142119ff0(const TreeNode_142119ff0* a, const TreeNode_142119ff0* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x708)
void SpliceListToTree_142119ff0(Owner_142119ff0* owner, TreeNode_142119ff0** listHead) {
    TreeNode_142119ff0* node = *listHead;
    while (node != 0) {
        TreeNode_142119ff0* next = node->next;
        NodePtr_142119ff0 curMin = owner->minNode ? NodePtr_142119ff0(owner->minNode) : NodePtr_142119ff0(&DAT_143867680);
        if (KeyLess_142119ff0(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode_142119ff0* inserted;
        FUN_142118300(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace f4m_142119ff0
