// src/f4staging/f4blk_140360000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <type_traits>
#include <atomic>

// @f4 0x14036f1c0
namespace f4m_14036f1c0 {
class NiTexture_14036f1c0;

template <class T>
struct BSTAtomicValue_14036f1c0
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

struct EntryTexture_14036f1c0
{
    enum
    {
        STATE_MASK = 0x70000000
    };

    EntryTexture_14036f1c0* FUN_14036f1c0();

    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue_14036f1c0<volatile long> uiCtrl;
};

// src: PC_PDB_2019 0x14036f1c0
EntryTexture_14036f1c0* EntryTexture_14036f1c0::FUN_14036f1c0()
{
    EntryTexture_14036f1c0* pResult = 0;
    unsigned int uiOld = uiCtrl.value;
    unsigned int uiState = uiOld & STATE_MASK;
    while (!pResult && !((uiState + 0xD0000000u) & 0xEFFFFFFFu))
    {
        unsigned int uiPrev = uiCtrl.CompareExchange(uiOld, uiOld + 1);
        if (uiPrev == uiOld)
            pResult = this;
        uiOld = uiPrev;
        uiState = uiOld & STATE_MASK;
    }
    return pResult;
}
}   // namespace f4m_14036f1c0

// @f4 0x14036f210
namespace f4m_14036f210 {
namespace BGSCombinedCellGeometryDB {
    class Data;
    struct DBTraits;
}

namespace BSResource {

    inline unsigned int CompareExchange_14036f210(volatile long& arDest, volatile unsigned int auiNew, volatile unsigned int auiOld)
    {
        return _InterlockedCompareExchange(&arDest, auiNew, auiOld);
    }

    template <class T_DBTraits>
    class EntryDB;

    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits {
        struct CArgs;
    };

    template <class T, class T_CArgs>
    class Entry {
     public:
        enum {
            STATE_MASK = 0x70000000
        };

        Entry* ReplicateIfAvailableOrBusy();

        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
        volatile long uiCtrl;
    };

}  // namespace BSResource

// src: PC_PDB_2019 0x14036f210
template <>
BSResource::Entry<BGSCombinedCellGeometryDB::Data*,
                  BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,
                                            BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>*
BSResource::Entry<BGSCombinedCellGeometryDB::Data*,
                  BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,
                                            BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>::
    ReplicateIfAvailableOrBusy()
{
    Entry* pResult = 0;
    unsigned int uiCtrl = this->uiCtrl;
    unsigned int uiState = uiCtrl & STATE_MASK;
    while (uiState == 0x10000000 || uiState == 0x20000000 || uiState == 0x30000000 || uiState == 0x40000000) {
        unsigned int uiPrev = CompareExchange_14036f210(this->uiCtrl, uiCtrl + 1, uiCtrl);
        if (uiPrev == uiCtrl)
            pResult = this;
        uiCtrl = uiPrev;
        uiState = uiCtrl & STATE_MASK;
        if (pResult)
            break;
    }
    return pResult;
}
}   // namespace f4m_14036f210

// @f4 0x14036f260
namespace f4m_14036f260 {
struct Inner_14036f260 { char data[8]; };

int FUN_14036f2b0(Inner_14036f260* self, void* unused, void* a, void* b, bool flag, int count, void* extra);
extern void (*DAT_1436d8c38)();

struct Owner_14036f260
{
    char pad[0x100];
    Inner_14036f260 inner;

    int FUN_14036f260(void* a, void* b, bool flag, int count, void* extra);
};

int Owner_14036f260::FUN_14036f260(void* a, void* b, bool flag, int count, void* extra)
{
    int result = FUN_14036f2b0(&inner, 0, a, b, flag, count, extra);
    if (result == 6)
        DAT_1436d8c38();
    return result;
}
}   // namespace f4m_14036f260

// @f4 0x14036f2b0
namespace f4m_14036f2b0 {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* FUN_14035f7c0(void* table, void* key, void* callback);
void* FUN_14035fb50(void* table, void* key, void*** ref);
void FUN_140365c90(void* slot, int value);
void* FUN_140367190(void* table, void* key);
int FUN_14036f4e0(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void FUN_141b71700(void** handle);
void FUN_141b715e0(void* handle);
bool FUN_141b72000(void* handle, void* key);
void FUN_14036c070();

// Finds or creates an entry for a key, then hands it on.
int FUN_14036f2b0(Container* container, void* arg, void* key, void** slot, bool flag, int number, void* extra)
{
    void* item;
    if (flag) {
        item = FUN_14035f7c0(container->sub_80, key, &FUN_14036c070);
    } else {
        item = FUN_140367190(container->sub_80, key);
        if (!item) {
            void* handle;
            FUN_141b71700(&handle);
            if (FUN_141b72000(handle, key)) {
                void** handleRef = &handle;
                item = FUN_14035fb50(container->sub_80, key, &handleRef);
            }
            FUN_141b715e0(handle);
        }
    }
    if (!item)
        return 1;
    if (*slot == item)
        FUN_140365c90(slot, 0);
    return FUN_14036f4e0(container, arg, item, slot, number, extra);
}
}   // namespace f4m_14036f2b0

// @f4 0x14036f3b0
namespace f4m_14036f3b0 {
void FUN_14036f2b0(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned int, unsigned __int64);

void FUN_14036f3b0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	FUN_14036f2b0(auiArg0, 0, auiArg1, auiArg2, (unsigned char)auiArg3, (unsigned int)auiArg4, auiArg5);
}
}   // namespace f4m_14036f3b0

// @f4 0x14036f3e0
namespace f4m_14036f3e0 {
extern "C" void FUN_14035c070(void* dst, const void* src);
extern "C" void FUN_141b41d70(void* dst, const void* src);

namespace sr_14036f3e0 {

struct StreamVtbl {
    uint64_t f00[3];
    uint64_t (*GetHash)(void* self);
};
struct Stream {
    StreamVtbl* vtbl;
};
struct Entry {
    uint64_t f00[2];
    Stream* f10;
};
struct Req {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint64_t f30;
    Entry* f38;
};
struct NameArg { uint64_t f00[3]; uint64_t f18; };
struct Slot {
    uint64_t f00[3];
    uint64_t f18;
    Slot(const NameArg& n) { FUN_14035c070(this, &n); FUN_141b41d70(&f18, &n.f18); }
};

} // namespace sr_14036f3e0

extern "C" sr_14036f3e0::Req* FUN_1400efcc0(void* pool);
extern "C" void FUN_1400ed090(void* q, sr_14036f3e0::Req* req);

namespace sr_14036f3e0 {

struct Streamer {
    uint64_t fHead[8192];
    Req reqs[4096];
    uint64_t fSched[8256];
    uint64_t fAlloc[8256];
    Slot slots[4096];
    uint64_t fSeqGap[16];
    volatile long seqCounter;

    Req* AllocReq() { return FUN_1400efcc0(fAlloc); }
    void Schedule(Req* r) { FUN_1400ed090(fSched, r); }
};

} // namespace sr_14036f3e0

extern "C" bool FUN_14036f3e0(sr_14036f3e0::Streamer* self, sr_14036f3e0::Entry* entry, uint32_t priority, const sr_14036f3e0::NameArg* name) {
    using namespace sr_14036f3e0;
    Req* req = self->AllocReq();
    if (!req) {
        return false;
    }
    uint32_t idx = static_cast<uint32_t>(req - self->reqs);
    Slot* slot = &self->slots[idx];
    if (slot) {
        ::new (slot) Slot(*name);
    }
    uint32_t seq = static_cast<uint32_t>(_InterlockedIncrement(&self->seqCounter));
    uint64_t hash = entry->f10 ? entry->f10->vtbl->GetHash(entry->f10) : 0;
    req->f38 = entry;
    req->f30 = 0;
    req->f00 = (static_cast<uint64_t>(priority) << 32) | (hash >> 32);
    req->f08 = (hash << 32) | seq;
    self->Schedule(req);
    return true;
}
}   // namespace f4m_14036f3e0

// @f4 0x14036f4e0
namespace f4m_14036f4e0 {
int FUN_141b6d750(void* object, uint64_t key, int* status, int value);
void FUN_140365c90(void* other, uint64_t key);
int FUN_14036de30(void* object, void* first, uint64_t key, int value, void* extra);

// Generic: forwards to a helper, then takes the second helper's result when the status is 1.
int FUN_14036f4e0(void* object, void* first, uint64_t key, void* other, int value, void* extra) {
    int status = 0;
    int result = FUN_141b6d750(object, key, &status, value);
    FUN_140365c90(other, key);
    if (status == 1) {
        return FUN_14036de30(object, first, key, value, extra);
    }
    return result;
}
}   // namespace f4m_14036f4e0

// @f4 0x14036f570
namespace f4m_14036f570 {
// FUN_14036f570: finds the object for a key in the owner's table (FUN_14035f430 with the matcher FUN_14036c060) and
// hands it to the given holder (FUN_140365c10); when the holder already holds that object it is cleared first. Returns
// FUN_141b6e170's answer for the object, or 8 when there is none. The owner, its table, the holder and the object are
// private stand-ins in own words.

struct FoundObject;
struct ObjectTable;

typedef void (*Matcher)(void* item);

void FUN_14036c060(void* item);   // the matcher
FoundObject* FUN_14035f430(ObjectTable* table, void* key, Matcher matcher);
uint32_t FUN_141b6e170(FoundObject* object);

struct ObjectHolder
{
    void FUN_140365c10(FoundObject* object);   // holds the object

    FoundObject* object;
};

struct ObjectTable
{
    uint8_t unknown000[0x8];
};

struct TableOwner
{
    uint32_t FUN_14036f570(void* key, ObjectHolder& holder);

    uint8_t unknown000[0x180];
    ObjectTable table;
};

uint32_t TableOwner::FUN_14036f570(void* key, ObjectHolder& holder)
{
    uint32_t result = 8;
    FoundObject* found = FUN_14035f430(&table, key, FUN_14036c060);
    if (found)
    {
        if (holder.object == found)
            holder.FUN_140365c10(0);
        result = FUN_141b6e170(found);
    }
    holder.FUN_140365c10(found);
    return result;
}
}   // namespace f4m_14036f570

// @f4 0x14036f5e0
namespace f4m_14036f5e0 {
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
extern StreamRequest DAT_1436d42c0;
extern StreamRequest* FUN_140370240(StreamRequest*, const StreamRequestKey&);
extern void FUN_14036e8d0(StreamRequest*);
extern void FUN_14036b170(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* FUN_14036bef0(IncomingQueue*);
extern void FUN_14036e750(Streamer*, StreamRequest**);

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
        return node ? StreamRequestKey(node) : StreamRequestKey(&DAT_1436d42c0);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        FUN_14036b170(&root, item, &result);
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
void FUN_14036f5e0(Streamer* queue, unsigned fromPriority, unsigned toPriority) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(toPriority + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = FUN_140370240(queue->root, &queue->searchRequest);
        while (item && item->priority() <= fromPriority) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            FUN_14036e8d0(item);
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
        while (StreamRequest* entry = FUN_14036bef0(&queue->incoming)) {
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
    FUN_14036e750(queue, &discard.head);
}

} // namespace CombinedCellGeometryStreaming
}   // namespace f4m_14036f5e0

// @f4 0x14036f9c0
namespace f4m_14036f9c0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace BGSCombinedCellGeometryDB { namespace ModelDB { struct DBTraits { struct StorageType; }; } }
namespace BSResource {
template<class Traits> class EntryDB;
template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };
template<class Payload, class Args> class Entry;
template<class T, class DB> class RHandleType;
template<class Handle, unsigned Capacity> class Streamer;
typedef EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> ModelDBType;
typedef EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, ModelDBType>::CArgs ModelArgs;
typedef RHandleType<Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, ModelArgs>, ModelDBType> ModelHandle;
typedef Streamer<ModelHandle, 4096> ModelStreamer;


enum { RequestCapacity = 4096, TableCapacity = 2 * RequestCapacity };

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

extern StreamRequest DAT_1436d4280;
extern StreamRequest* FUN_140370370(StreamRequest*, const StreamRequestKey&);
extern void FUN_1400f2300(StreamRequest*);
extern void FUN_1400ef170(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* FUN_1400efcc0(IncomingQueue*);
extern void FUN_1400f1f00(ModelStreamer*, StreamRequest**);

template<> class Streamer<ModelHandle, 4096> {
public:
    void Reschedule(unsigned aOld, unsigned aNew);
    StreamRequest* pTableA[TableCapacity];
    struct {
        StreamRequest requestPool[RequestCapacity];
        IncomingQueue incoming, freeRequests;
    } Queue;
    unsigned char CArgsA[RequestCapacity][32];
    BSNonReentrantSpinLock SchedProtect;
    __declspec(align(64)) StreamRequest RescheduleSearchRequest;
    unsigned IDGen;
    StreamRequest *pRoot, *pLowest, *pTombstone;
    unsigned TableActive;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&DAT_1436d4280);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(pLowest)) {
            pLowest = item;
        }
        StreamRequest* result;
        FUN_1400ef170(&pRoot, item, &result);
    }
    void retire(StreamRequest* item, RequestList& pdead) {
        StreamRequest* const& tombstone = pTombstone;
        StreamRequest** slot = item->slot;
        *slot = tombstone;
        StreamRequest* previous = pdead.head;
        item->slot = 0;
        --TableActive;
        pdead.head = item;
        item->right = previous;
    }
    unsigned findFreeSlot(unsigned probe) const {
        unsigned slot = TableCapacity;
        unsigned remaining = TableCapacity;
        while (slot == TableCapacity) {
            if (!remaining) {
                break;
            }
            if (!pTableA[probe] || pTableA[probe] == pTombstone) {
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
        item->slot = &pTableA[slot];
        *item->slot = item;
        ++TableActive;
    }
};

// src: PC_PDB_2019 0x14036f9c0
void ModelStreamer::Reschedule(unsigned aOld, unsigned aNew) {
    RequestList pdead;
    {
        QueueGuard guard(SchedProtect);
        RescheduleSearchRequest.setPriority(aNew + 1);
        StreamRequest* pending = 0;
        StreamRequestKey keyAtNewPriority(&RescheduleSearchRequest);
        StreamRequest* item = FUN_140370370(pRoot, keyAtNewPriority);
        while (item && item->priority() <= aOld) {
            StreamRequest* next = item->successor();
            if (item == pLowest) {
                pLowest = next;
            }
            FUN_1400f2300(item);
            if (item->active()) {
                item->setPriority(aNew);
                item->right = pending;
                pending = item;
            } else {
                retire(item, pdead);
            }
            item = next;
        }
        StreamRequest* node = pending;
        while (node) {
            StreamRequest* next = node->right;
            insert(node);
            node = next;
        }
        while (StreamRequest* entry = FUN_1400efcc0(&Queue.incoming)) {
            _mm_mfence();
            if (entry->active()) {
                unsigned priority = entry->priority();
                if (priority > aNew && priority <= aOld) {
                    entry->setPriority(aNew);
                }
                insert(entry);
                indexRequest(entry);
            } else {
                pdead.push(entry);
            }
        }
        guard.release();
    }
    FUN_1400f1f00(this, &pdead.head);
}

} // namespace BSResource
}   // namespace f4m_14036f9c0

// @f4 0x14036fdb0
namespace f4m_14036fdb0 {
// One 0x408-byte pool block: 0x400 bytes of payload followed by the next link.  src: reasoned name
struct Chunk {
    char payload[0x400];
    Chunk* next;  // 0x400
};

// A bump allocator over a chain of pool blocks.  src: reasoned name
struct ChunkPool {
    void* allocator;    // 0x00
    char pad08[8];
    Chunk** tail;       // 0x10
    Chunk* block;       // 0x18
    Chunk* freeBlocks;  // 0x20
    char* bump;         // 0x28
    Chunk* first;       // 0x30
    uint32_t count;     // 0x38
};

extern "C" void* FUN_141b138a0(void* owner, uint32_t size);

// Returns the next 8-byte slot, adding a pool block when the current one is exhausted.  src: reasoned name
void* ChunkPool_Allocate(ChunkPool* self)
{
    if (self->block == NULL || self->bump == (char*)self->block + 0x400) {
        Chunk* chunk = self->freeBlocks;
        if (chunk != NULL)
            self->freeBlocks = chunk->next;
        else
            chunk = (Chunk*)FUN_141b138a0(self, 0x408);

        if (chunk != NULL) {
            chunk->next = NULL;
            *self->tail = chunk;
            self->tail = &chunk->next;
        }
        self->block = chunk;
        self->bump = (char*)chunk;
        if (self->first == NULL)
            self->first = chunk;
    }

    void** slot = (void**)self->bump;
    ++self->count;
    self->bump = (char*)(slot + 1);
    return slot;
}
}   // namespace f4m_14036fdb0

// @f4 0x14036fe40
namespace f4m_14036fe40 {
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

void** FUN_14036fe40(SlotQueue* queue)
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
}   // namespace f4m_14036fe40

// @f4 0x14036fed0
namespace f4m_14036fed0 {
struct BlockAllocator;
typedef std::aligned_storage<24, 8>::type PoolSlot;

struct PoolBlock
{
    static const size_t slotCapacity = 32;
    PoolSlot slots[slotCapacity];
    PoolBlock* next;
};

struct SlotPool
{
    BlockAllocator* allocator;
    PoolBlock* firstBlock;
    PoolBlock** appendLink;
    PoolBlock* currentBlock;
    PoolBlock* freeBlocks;
    PoolSlot* nextSlot;
    PoolSlot* firstSlot;
    uint32_t slotCount;
};

PoolBlock* FUN_141b138a0(SlotPool* pool, uint32_t size);

PoolSlot* FUN_14036fed0(SlotPool* pool)
{
    if (!pool->currentBlock || pool->nextSlot == pool->currentBlock->slots + PoolBlock::slotCapacity)
    {
        PoolBlock* block = pool->freeBlocks;
        if (block)
        {
            pool->freeBlocks = block->next;
        }
        else
        {
            block = FUN_141b138a0(pool, sizeof(PoolBlock));
        }

        if (block)
        {
            block->next = 0;
            *pool->appendLink = block;
            pool->appendLink = &block->next;
        }

        pool->currentBlock = block;
        pool->nextSlot = block ? block->slots : 0;
        if (!pool->firstSlot)
            pool->firstSlot = pool->nextSlot;
    }

    PoolSlot* slot = pool->nextSlot;
    ++pool->slotCount;
    pool->nextSlot = reinterpret_cast<PoolSlot*>(reinterpret_cast<uintptr_t>(slot) + sizeof(PoolSlot));
    return slot;
}
}   // namespace f4m_14036fed0

// @f4 0x14036ffa0
namespace f4m_14036ffa0 {
// src: PC_PDB_2019 0x14036ffa0

extern "C" void FUN_14035e120(void* cdx, const void* key, uint32_t priority, void* task);
extern "C" void FUN_141ca7d50(void* file);
extern "C" void* DAT_1458e3f88;

struct CDXInfoKey {
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

struct QueuedFile {
    void** vtable;
    char pad[0x28];
    std::atomic<long> refCount;
};

bool FUN_14036ffa0(char* self)
{
    CDXInfoKey key = {};
    char* q = self + 0x80;

    while (true)
    {
        void** vt = *(void***)q;
        bool more = ((bool(*)(void*, CDXInfoKey*))vt[4])(q, &key);
        if (!more) break;

        FUN_14035e120(DAT_1458e3f88, &key, *(uint8_t*)((char*)key.c + 0xf), (void*)key.c);
        FUN_141ca7d50((void*)key.c);
    }

    QueuedFile* file = (QueuedFile*)key.c;
    if (file == nullptr) return false;

    long prev = file->refCount.fetch_sub(1) - 1;
    if (prev == 0)
    {
        void** vt = file->vtable;
        ((void(*)(QueuedFile*, int))vt[0])(file, 1);
    }
    return false;
}
}   // namespace f4m_14036ffa0
