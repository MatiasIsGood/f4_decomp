// src/f4staging/f4blk_1407c0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include <limits.h>

// @f4 0x1407c0140
namespace f4m_1407c0140 {
struct ResourceStream;
struct StreamBinding;
struct StreamRegistration;

enum StreamOpenStatus
{
    NoDeferredRegistration,
    OpenedSeparately
};

struct StreamRegistry
{
    int32_t FUN_1407c0140(const char* path, ResourceStream* stream,
        StreamBinding* binding, uint32_t priority, StreamRegistration& registration);
};

int32_t FUN_141b6d750(StreamRegistry* registry, ResourceStream* stream,
    StreamOpenStatus& openStatus, uint32_t priority);
StreamBinding* FUN_1407bcdb0(StreamBinding* binding, ResourceStream* stream);
int32_t FUN_1407bf530(StreamRegistry* registry, const char* path,
    ResourceStream* stream, uint32_t priority, StreamRegistration& registration);

int32_t StreamRegistry::FUN_1407c0140(const char* path, ResourceStream* stream,
    StreamBinding* binding, uint32_t priority, StreamRegistration& registration)
{
    StreamOpenStatus openStatus = NoDeferredRegistration;
    const int32_t result = FUN_141b6d750(this, stream, openStatus, priority);
    FUN_1407bcdb0(binding, stream);
    if (openStatus == OpenedSeparately)
        return FUN_1407bf530(this, path, stream, priority, registration);
    return result;
}
}   // namespace f4m_1407c0140

// @f4 0x1407c01d0
namespace f4m_1407c01d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace BtrStreaming {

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
extern StreamRequest DAT_1436d4f00;
extern StreamRequest* FUN_1407c07a0(StreamRequest*, const StreamRequestKey&);
extern void FUN_1407bf920(StreamRequest*);
extern void FUN_1407be650(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* FUN_1407bea60(IncomingQueue*);
extern void FUN_1407bf810(Streamer*, StreamRequest**);

struct Streamer {
    StreamRequest* slots[TableCapacity];
    StreamRequest requestPool[RequestCapacity];
    IncomingQueue incoming, freeRequests;
    unsigned char arguments[RequestCapacity][40];
    BSNonReentrantSpinLock lock;
    __declspec(align(64)) StreamRequest searchRequest;
    unsigned idGen;
    StreamRequest *root, *first, *removed;
    unsigned count;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&DAT_1436d4f00);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        FUN_1407be650(&root, item, &result);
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

// src: RTTI and modding community. The BGSBtrDB entry database forwards its load-priority merge to
// this streamer.
void FUN_1407c01d0(Streamer* queue, unsigned fromPriority, unsigned toPriority) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(toPriority + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = FUN_1407c07a0(queue->root, &queue->searchRequest);
        while (item && item->priority() <= fromPriority) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            FUN_1407bf920(item);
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
        while (StreamRequest* entry = FUN_1407bea60(&queue->incoming)) {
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
    FUN_1407bf810(queue, &discard.head);
}

} // namespace BtrStreaming
}   // namespace f4m_1407c01d0

// @f4 0x1407c05c0
namespace f4m_1407c05c0 {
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

void** FUN_1407c05c0(SlotQueue* queue)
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
}   // namespace f4m_1407c05c0

// @f4 0x1407c0650
namespace f4m_1407c0650 {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

struct StreamRequest_1400f31f0
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
};

// request used as the key when a null request is compared
extern StreamRequest_1400f31f0 DAT_1436d4f00;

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
void FUN_1407be650(StreamRequest_1400f31f0*& aprRoot, StreamRequest_1400f31f0* apNode, StreamRequest_1400f31f0*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer_1400f31f0
{
    uint8_t pad00000[0x13488];
    StreamRequest_1400f31f0* pRoot;
    StreamRequest_1400f31f0* pFirst;

    static const StreamRequestKey_1400f31f0& GetKey(StreamRequest_1400f31f0* apReq)
    {
        const StreamRequestKey_1400f31f0& kKey = apReq ? StreamRequestKey_1400f31f0(apReq) : StreamRequestKey_1400f31f0(&DAT_1436d4f00);
        const StreamRequestKey_1400f31f0* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void FUN_1407c0650(StreamRequest_1400f31f0* apReq);
};

void Streamer_1400f31f0::FUN_1407c0650(StreamRequest_1400f31f0* apReq)
{
    StreamRequest_1400f31f0* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    FUN_1407be650(pRoot, apReq, pcurr);
}
}   // namespace f4m_1407c0650

// @f4 0x1407c06e0
namespace f4m_1407c06e0 {
// addr: 0x1407c06e0
// src: PC_PDB_2019 0x1407c06e0
// src: public symbol name, PC_PDB_2019 0x1407c06e0

struct StreamRequest_1407c06e0
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
    StreamRequest_1407c06e0* pPad;
    StreamRequest_1407c06e0* pNext;
};

extern StreamRequest_1407c06e0 DAT_1436d4f00;

struct StreamRequestKey_1407c06e0
{
    StreamRequest_1407c06e0* pReq;

    StreamRequestKey_1407c06e0(StreamRequest_1407c06e0* apReq) : pReq(apReq) {}

    bool operator<(const StreamRequestKey_1407c06e0& arRHS) const
    {
        return ((pReq->uiKeyLow < arRHS.pReq->uiKeyLow) & (pReq->uiKeyHigh == arRHS.pReq->uiKeyHigh)) | (pReq->uiKeyHigh < arRHS.pReq->uiKeyHigh);
    }
};

void FUN_1407be650(StreamRequest_1407c06e0*& aprRoot, StreamRequest_1407c06e0* apNode, StreamRequest_1407c06e0*& aprCurr);

struct Streamer_1407c06e0
{
    uint8_t pad00000[0x13488];
    StreamRequest_1407c06e0* pRoot;
    StreamRequest_1407c06e0* pFirst;

    static const StreamRequestKey_1407c06e0& GetKey(StreamRequest_1407c06e0* apReq)
    {
        const StreamRequestKey_1407c06e0& kKey = apReq ? StreamRequestKey_1407c06e0(apReq) : StreamRequestKey_1407c06e0(&DAT_1436d4f00);
        const StreamRequestKey_1407c06e0* pKey = &kKey;
        return *pKey;
    }

    void FUN_1407c06e0(StreamRequest_1407c06e0*& apHead);
};

void Streamer_1407c06e0::FUN_1407c06e0(StreamRequest_1407c06e0*& apHead)
{
    StreamRequest_1407c06e0* pReq = apHead;
    while (pReq)
    {
        StreamRequest_1407c06e0* pNext = pReq->pNext;
        StreamRequest_1407c06e0* pcurr;
        if (GetKey(pReq) < GetKey(pFirst))
            pFirst = pReq;
        FUN_1407be650(pRoot, pReq, pcurr);
        pReq = pNext;
    }
    apHead = 0;
}
}   // namespace f4m_1407c06e0

// @f4 0x1407c07a0
namespace f4m_1407c07a0 {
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

extern TreeKey DAT_1436d4f00;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* FUN_1407c07a0(TreeNode* node, const TreeKey* const& keyRef)
{
    TreeNode* result = 0;
    KeyRef best(&DAT_1436d4f00);
    while (node) {
        const TreeKey& key = *keyRef;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = node ? KeyRef(&node->key) : KeyRef(&DAT_1436d4f00);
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
}   // namespace f4m_1407c07a0

// @f4 0x1407c08d0
namespace f4m_1407c08d0 {
struct HashKey_1407c08d0
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey_1407c08d0** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey_1407c08d0* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey_1407c08d0** FUN_1407c08d0(HashTable* table, const HashKey_1407c08d0* key, HashKey_1407c08d0* removed)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey_1407c08d0** result = 0;
    unsigned int index = key->low & mask;
    do {
        HashKey_1407c08d0** slot = &table->entries[index];
        HashKey_1407c08d0* entry = *slot;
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
}   // namespace f4m_1407c08d0

// @f4 0x1407c0ae0
namespace f4m_1407c0ae0 {
struct Entry_1407c0ae0 { char pad[0x38]; uint64_t key; };

struct Table_1407c0ae0 {
    Entry_1407c0ae0* buckets[0x400];
    char pad[0x13498 - 0x2000];
    Entry_1407c0ae0* sentinel;
    uint32_t count;
};

Entry_1407c0ae0* FUN_1407c0ae0(Table_1407c0ae0* self, uint64_t key)
{
    Entry_1407c0ae0* result = 0;
    uint32_t remaining = self->count;
    uint32_t idx = (key >> 4) & 0x3ff;
    uint32_t tries = 0x400;
    while (remaining != 0 && tries != 0) {
        Entry_1407c0ae0* e = self->buckets[idx];
        if (!e) {
            remaining = 0;
        } else if (e == self->sentinel) {
        } else if (e->key == key) {
            result = e;
            remaining = 0;
        } else {
            --remaining;
        }
        idx = (idx * 5 + 1) & 0x3ff;
        --tries;
    }
    return result;
}
}   // namespace f4m_1407c0ae0

// @f4 0x1407c0bf0
namespace f4m_1407c0bf0 {
// addr: 0x1414ae500
// src: reasoned

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct BSSafeSleep_1414ae500
{
    uint32_t retryCount;
};

struct CtrlValue_1414ae500
{
    volatile long raw;
};

struct REntryCache_1414ae500
{
    CtrlValue_1414ae500 ctrl;
};

bool FUN_1407c0bf0(REntryCache_1414ae500* cache, BSSafeSleep_1414ae500& sleep)
{
    CtrlValue_1414ae500 writeCtrl = { LONG_MIN };
    CtrlValue_1414ae500 soleReaderCtrl = { 1 };
    const bool acquired =
        _InterlockedCompareExchange(&cache->ctrl.raw, writeCtrl.raw, soleReaderCtrl.raw) == 1;
    if (!acquired)
    {
        _InterlockedDecrement(&cache->ctrl.raw);
        if (sleep.retryCount < 10000)
        {
            ++sleep.retryCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    else
    {
        _mm_mfence();
    }
    return acquired;
}
}   // namespace f4m_1407c0bf0

// @f4 0x1407c0cb0
namespace f4m_1407c0cb0 {
struct Object;

struct Object
{
	char pad00[0x13490];
	unsigned __int64 u13490;
};

unsigned __int64 FUN_1407bb960(unsigned __int64);
void FUN_1407bf920(unsigned __int64);

void FUN_1407c0cb0(Object* apThis, unsigned __int64 auiArg1)
{
	if (auiArg1 == apThis->u13490)
	{
	unsigned __int64 r0 = FUN_1407bb960(auiArg1);
	apThis->u13490 = r0;
	}
	FUN_1407bf920(auiArg1);
}
}   // namespace f4m_1407c0cb0

// @f4 0x1407c0d20
namespace f4m_1407c0d20 {
// Virtual slot 5 of BSResource::EntryDB<BGSBtrDB::DBTraits>: a stub that returns zero.
int FUN_1407c0d20()
{
	return 0;
}
}   // namespace f4m_1407c0d20

// @f4 0x1407c0d30
namespace f4m_1407c0d30 {
struct RefOwner;

bool FUN_141b6e600(void* ref, bool flag, uint32_t type, void* owner);
void FUN_1407be420(void* list, void* ref, void* owner);

struct RefHolder
{
    void* ref;
};

struct Owner
{
    char pad[0x100];
    void* list;
};

int FUN_1407c0d30(Owner* owner, RefHolder* holder, bool flag, uint32_t type)
{
    int result = 1;
    void* ref = holder->ref;
    if (ref)
    {
        if (!FUN_141b6e600(ref, flag, type, owner))
        {
            FUN_1407be420(&owner->list, ref, owner);
        }
        uint32_t v = *(uint32_t*)((uint8_t*)ref + 0xc) & 0x70000000;
        if (v == 0x30000000 || v == 0x40000000)
            result = 0;
    }
    return result;
}
}   // namespace f4m_1407c0d30

// @f4 0x1407c0e20
namespace f4m_1407c0e20 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407c0e20(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407c0e20

// @f4 0x1407c0e70
namespace f4m_1407c0e70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407c0e70(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1407c0e70
