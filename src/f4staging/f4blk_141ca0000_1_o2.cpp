// src/f4staging/f4blk_141ca0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include <stddef.h>
#include <new>

// @f4 0x141ca10d0
namespace f4m_141ca10d0 {
namespace BSResource {

struct Entry_141ca10d0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct BSFixedString_141ca10d0 {
    const char* pData;
};

struct CArgs_141ca10d0 {
    uint8_t b0;
    BSFixedString_141ca10d0 str;
};

} // namespace BSResource

extern "C" {
BSResource::BSFixedString_141ca10d0* FUN_141b41d40(BSResource::BSFixedString_141ca10d0* dst, const char* src);
BSResource::BSFixedString_141ca10d0* FUN_141b41d70(BSResource::BSFixedString_141ca10d0* dst, const BSResource::BSFixedString_141ca10d0* src);
void FUN_141b41e60(BSResource::BSFixedString_141ca10d0* str);
bool FUN_141ca17d0(void* streamer, BSResource::Entry_141ca10d0* entry, uint32_t prio, const BSResource::CArgs_141ca10d0* args);
bool FUN_141ca0c60(void* db, uint32_t prio, bool flag);
void FUN_14010a8d0(void* db, BSResource::Entry_141ca10d0* entry, const BSResource::CArgs_141ca10d0* args, uint32_t flag);
}

namespace BSResource {

struct EntryDBBase_141ca10d0 {
    uint8_t pad0[0x100];
    uint8_t kStreamer[8];

    uint32_t QueueToStreamer(const char* apPath, Entry_141ca10d0* apEntry, uint32_t auiPriority, const CArgs_141ca10d0& arArgs);
};

// Queues a resource entry to the streamer or loads it synchronously if the streamer queue is full.
// src: PC_PDB_2019 0x141ca10d0
uint32_t EntryDBBase_141ca10d0::QueueToStreamer(const char* apPath, Entry_141ca10d0* apEntry, uint32_t auiPriority, const CArgs_141ca10d0& arArgs) {
    BSFixedString_141ca10d0 tmp;
    BSFixedString_141ca10d0* pTmp = FUN_141b41d40(&tmp, apPath);

    CArgs_141ca10d0 local;
    local.b0 = arArgs.b0;
    FUN_141b41d70(&local.str, pTmp);
    FUN_141b41e60(&tmp);

    uint32_t minPrio = auiPriority ? (auiPriority - 1) : 0;
    uint32_t res = 6;
    while (!FUN_141ca17d0(kStreamer, apEntry, auiPriority, &local)) {
        if (!FUN_141ca0c60(this, minPrio, true)) {
            FUN_14010a8d0(this, apEntry, &local, 0);
            res = ((apEntry->uiState & 0x70000000u) != 0x30000000u) ? 1u : 0u;
            break;
        }
    }

    FUN_141b41e60(&local.str);
    return res;
}

} // namespace BSResource
}   // namespace f4m_141ca10d0

// @f4 0x141ca11e0
namespace f4m_141ca11e0 {
// addr: 0x14036ea70
// src: PC_PDB_2019 0x14036ea70
// src: public symbol name, PC_PDB_2019 0x14036ea70

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct ID_14036ea70;
struct Entry_14036ea70;

extern Entry_14036ea70 DAT_1437892a8;

// BSSafeSleep
struct SafeSleep_14036ea70
{
    SafeSleep_14036ea70() : uiCount(0) {}

    void Wait()
    {
        if (uiCount < 10000)
        {
            ++uiCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }

    uint32_t uiCount;
};

// BSTAtomicValue
template <class T>
struct AtomicValue_14036ea70
{
    T CompareExchange(T aOld, T aNew) { return _InterlockedCompareExchange((long*)&value, (long)aNew, (long)aOld); }
    T Exchange(T aNew) { return _InterlockedExchange((long*)&value, (long)aNew); }

    T value;
};

// BSResource::REntryCache
class REntryCache_14036ea70
{
public:
    void FUN_141ca11e0(Entry_14036ea70* apEntry);

private:
    void FUN_141ca1330();
    Entry_14036ea70** FUN_141ca1fd0(const ID_14036ea70& aId, const Entry_14036ea70* const apTombstone) const;

    AtomicValue_14036ea70<volatile uint32_t> Lock;     // 0x00
    Entry_14036ea70** pTable;       // 0x08
    uint32_t TableSize;             // 0x10
    uint32_t TombstoneCount;        // 0x14
    uint32_t Active;                // 0x18
    uint32_t MaxActive;             // 0x1c
    uint32_t Misses;                // 0x20
};

void REntryCache_14036ea70::FUN_141ca11e0(Entry_14036ea70* apEntryArg)
{
    Entry_14036ea70* apEntry = apEntryArg;
    SafeSleep_14036ea70 sleeper;
    while (Lock.CompareExchange(0, 0x80000000) != 0)
        sleeper.Wait();
    _mm_mfence();

    Entry_14036ea70** ppSlot = FUN_141ca1fd0(*(const ID_14036ea70*)apEntry, &DAT_1437892a8);
    if (ppSlot && apEntry == *ppSlot)
    {
        *ppSlot = &DAT_1437892a8;
        ++TombstoneCount;
        --Active;
        if (TableSize > 32 && TombstoneCount > TableSize / 2)
            FUN_141ca1330();
    }

    _mm_mfence();
    Lock.Exchange(0);
}
}   // namespace f4m_141ca11e0

// @f4 0x141ca12b0
namespace f4m_141ca12b0 {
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

void FUN_141ca12b0(List* list, bool removeNow)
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
}   // namespace f4m_141ca12b0

// @f4 0x141ca1330
namespace f4m_141ca1330 {
extern "C" void FUN_141b13830(void* q);
extern "C" void* FUN_141b138a0(void* q, size_t size);
extern "C" void FUN_141c9edb0(void* q);
extern "C" uint8_t DAT_1437892a8;

struct _141ca1330_Entry {
    uint32_t hash;
};

struct BSTScatterTable_141ca1330 {
    uint64_t f00;
    _141ca1330_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _141ca1330_Page {
    _141ca1330_Entry* items[128];
    _141ca1330_Page* next;
};

struct _141ca1330_Iter {
    _141ca1330_Entry** cur;
    _141ca1330_Page* page;

    _141ca1330_Iter(_141ca1330_Entry** c, _141ca1330_Page* p) : cur(c), page(p) {}
    bool operator!=(const _141ca1330_Iter& o) const { return cur != o.cur; }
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

struct _141ca1330_Alloc {
    uint64_t unk00;
    _141ca1330_Alloc() { FUN_141b13830(this); }
};

struct _141ca1330_ChunkQueue {
    _141ca1330_Alloc alloc;
    _141ca1330_Page* head;
    _141ca1330_Page** tailNext;
    _141ca1330_Page* tail;
    _141ca1330_Page* freeList;
    _141ca1330_Entry** tailEnd;
    _141ca1330_Entry** headPtr;
    uint32_t count;

    _141ca1330_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_141ca1330_ChunkQueue() {
        FUN_141c9edb0(this);
    }

    _141ca1330_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _141ca1330_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_141ca1330_Page*)FUN_141b138a0(this, sizeof(_141ca1330_Page));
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
                headPtr = (_141ca1330_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _141ca1330_Entry** EndPtr() const {
        _141ca1330_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _141ca1330_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _141ca1330_Iter(EndPtr(), NULL)
            : _141ca1330_Iter(head ? headPtr : NULL, head);
    }

    _141ca1330_Iter End() const {
        return _141ca1330_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable_141ca1330::RehashClearTombstones() {
    if (count != 0) {
        _141ca1330_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _141ca1330_Entry* const* slot = &buckets[i];
            _141ca1330_Entry* e = *slot;
            if (e && e != (_141ca1330_Entry*)&DAT_1437892a8) {
                _141ca1330_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _141ca1330_Iter it = queue.Begin();
        _141ca1330_Iter end = queue.End();
        while (it != end) {
            _141ca1330_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _141ca1330_Entry** b = buckets;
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
}   // namespace f4m_141ca1330

// @f4 0x141ca15b0
namespace f4m_141ca15b0 {
class NiTexture_141ca15b0;

template <class T>
struct BSTAtomicValue_141ca15b0
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

struct EntryTexture_141ca15b0
{
    enum
    {
        STATE_MASK = 0x70000000
    };

    EntryTexture_141ca15b0* FUN_141ca15b0();

    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue_141ca15b0<volatile long> uiCtrl;
};

// src: PC_PDB_2019 0x141ca15b0
EntryTexture_141ca15b0* EntryTexture_141ca15b0::FUN_141ca15b0()
{
    EntryTexture_141ca15b0* pResult = 0;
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
}   // namespace f4m_141ca15b0

// @f4 0x141ca1600
namespace f4m_141ca1600 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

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

        Entry* ReplicateIfAvailableOrBusy_141ca1600();

        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
        volatile long uiCtrl;
    };

}  // namespace BSResource

// src: PC_PDB_2019 0x141ca1600
template <>
BSResource::Entry<BGSCombinedCellGeometryDB::Data*,
                  BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,
                                            BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>*
BSResource::Entry<BGSCombinedCellGeometryDB::Data*,
                  BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,
                                            BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>::
    ReplicateIfAvailableOrBusy_141ca1600()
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
}   // namespace f4m_141ca1600

// @f4 0x141ca1650
namespace f4m_141ca1650 {
struct Object
{
    uint8_t unknown000[0x100];
    uint8_t unknown100;
};

extern void (*DAT_1436d8c38)();

uint32_t FUN_141ca16a0(uint8_t* object, int mode, uint64_t source, uint64_t context, uint8_t flags, uint32_t count, uint64_t value);

uint32_t FUN_141ca1650(Object* object, uint64_t source, uint64_t context, uint8_t flags, uint32_t count, uint64_t value)
{
    uint32_t result = FUN_141ca16a0(&object->unknown100, 0, source, context, flags, count, value);
    if (result == 6)
    {
        DAT_1436d8c38();
    }
    return result;
}
}   // namespace f4m_141ca1650

// @f4 0x141ca16a0
namespace f4m_141ca16a0 {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* FUN_141c9da50(void* table, void* key, void* callback);
void* FUN_141c9dde0(void* table, void* key, void*** ref);
void FUN_141c9f140(void* slot, int value);
void* FUN_141c9f820(void* table, void* key);
int FUN_141ca18d0(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void FUN_141b71700(void** handle);
void FUN_141b715e0(void* handle);
bool FUN_141b72000(void* handle, void* key);
void DAT_141ca0a70();

// Finds or creates an entry for a key, then hands it on.
int FUN_141ca16a0(Container* container, void* arg, void* key, void** slot, bool flag, int number, void* extra)
{
    void* item;
    if (flag) {
        item = FUN_141c9da50(container->sub_80, key, &DAT_141ca0a70);
    } else {
        item = FUN_141c9f820(container->sub_80, key);
        if (!item) {
            void* handle;
            FUN_141b71700(&handle);
            if (FUN_141b72000(handle, key)) {
                void** handleRef = &handle;
                item = FUN_141c9dde0(container->sub_80, key, &handleRef);
            }
            FUN_141b715e0(handle);
        }
    }
    if (!item)
        return 1;
    if (*slot == item)
        FUN_141c9f140(slot, 0);
    return FUN_141ca18d0(container, arg, item, slot, number, extra);
}
}   // namespace f4m_141ca16a0

// @f4 0x141ca17a0
namespace f4m_141ca17a0 {
struct ResourceManager;
struct ResourceRequest;
struct ResourceHandle;
struct ResourceContext;

uint32_t FUN_141ca16a0(ResourceManager* manager, ResourceContext* context,
                      const ResourceRequest* request, ResourceHandle* handle,
                      bool createIfMissing, uint32_t flags, void* callbackContext);

uint32_t FUN_141ca17a0(ResourceManager* manager, const ResourceRequest* request,
                      ResourceHandle* handle, bool createIfMissing,
                      uint32_t flags, void* callbackContext)
{
    return FUN_141ca16a0(manager, 0, request, handle, createIfMissing, flags, callbackContext);
}
}   // namespace f4m_141ca17a0

// @f4 0x141ca17d0
namespace f4m_141ca17d0 {
extern "C" void FUN_141b41d70(void* dst, const void* src);

namespace sr_141ca17d0 {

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
struct NameArg { uint8_t f00; uint64_t f08; };
struct Slot {
    uint8_t f00;
    uint64_t f08;
    __forceinline Slot(const NameArg& n) : f00(n.f00) { FUN_141b41d70(&f08, &n.f08); }
};

} // namespace sr_141ca17d0

extern "C" sr_141ca17d0::Req* FUN_14010ab80(void* pool);
extern "C" void FUN_140109260(void* q, sr_141ca17d0::Req* req);

namespace sr_141ca17d0 {

struct Streamer {
    uint64_t fHead[16384];
    Req reqs[8192];
    uint64_t fSched[16448];
    uint64_t fAlloc[16448];
    Slot slots[8192];
    uint64_t fSeqGap[16];
    volatile long seqCounter;

    Req* AllocReq() { return FUN_14010ab80(fAlloc); }
    void Schedule(Req* r) { FUN_140109260(fSched, r); }
};

} // namespace sr_141ca17d0

extern "C" bool FUN_141ca17d0(sr_141ca17d0::Streamer* self, sr_141ca17d0::Entry* entry, uint32_t priority, const sr_141ca17d0::NameArg* name) {
    using namespace sr_141ca17d0;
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
}   // namespace f4m_141ca17d0

// @f4 0x141ca18d0
namespace f4m_141ca18d0 {
int FUN_141b6d750(void* object, uint64_t key, int* status, int value);
void FUN_141c9f140(void* other, uint64_t key);
int FUN_141ca10d0(void* object, void* first, uint64_t key, int value, void* extra);

// Generic: forwards to a helper, then takes the second helper's result when the status is 1.
int FUN_141ca18d0(void* object, void* first, uint64_t key, void* other, int value, void* extra) {
    int status = 0;
    int result = FUN_141b6d750(object, key, &status, value);
    FUN_141c9f140(other, key);
    if (status == 1) {
        return FUN_141ca10d0(object, first, key, value, extra);
    }
    return result;
}
}   // namespace f4m_141ca18d0

// @f4 0x141ca1960
namespace f4m_141ca1960 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace BttStreaming {

enum { RequestCapacity = 8192, TableCapacity = 2 * RequestCapacity };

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
extern StreamRequest DAT_1436d4e40;
extern StreamRequest* FUN_141ca1ea0(StreamRequest*, const StreamRequestKey&);
extern void FUN_14010c950(StreamRequest*);
extern void FUN_14010a400(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* FUN_14010ab80(IncomingQueue*);
extern void FUN_14010c740(Streamer*, StreamRequest**);

struct Streamer {
    StreamRequest* slots[TableCapacity];
    StreamRequest requestPool[RequestCapacity];
    IncomingQueue incoming, freeRequests;
    unsigned char arguments[RequestCapacity][16];
    BSNonReentrantSpinLock lock;
    __declspec(align(64)) StreamRequest searchRequest;
    unsigned idGen;
    StreamRequest *root, *first, *removed;
    unsigned count;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&DAT_1436d4e40);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        FUN_14010a400(&root, item, &result);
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

void FUN_141ca1960(Streamer* queue, unsigned fromPriority, unsigned toPriority) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(toPriority + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = FUN_141ca1ea0(queue->root, &queue->searchRequest);
        while (item && item->priority() <= fromPriority) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            FUN_14010c950(item);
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
        while (StreamRequest* entry = FUN_14010ab80(&queue->incoming)) {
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
    FUN_14010c740(queue, &discard.head);
}

}
}   // namespace f4m_141ca1960

// @f4 0x141ca1d50
namespace f4m_141ca1d50 {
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

void** FUN_141ca1d50(SlotQueue* queue)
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
}   // namespace f4m_141ca1d50

// @f4 0x141ca1de0
namespace f4m_141ca1de0 {
struct TreeNode_141ca1de0 {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode_141ca1de0* next;
};

struct NodePtr_141ca1de0 {
    TreeNode_141ca1de0* p;
    NodePtr_141ca1de0(TreeNode_141ca1de0* x) : p(x) {}
    NodePtr_141ca1de0(const NodePtr_141ca1de0& o) : p(o.p) {}
};

extern TreeNode_141ca1de0 DAT_1436d4e40;
extern "C" void FUN_14010a400(void* tree, TreeNode_141ca1de0* node, TreeNode_141ca1de0** outInserted);

struct Owner_141ca1de0 {
    uint8_t headerBlock[0x100488];
    void* treeRoot;
    TreeNode_141ca1de0* minNode;
};

static inline bool KeyLess_141ca1de0(const TreeNode_141ca1de0* a, const TreeNode_141ca1de0* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x100488)
void SpliceListToTree_141ca1de0(Owner_141ca1de0* owner, TreeNode_141ca1de0** listHead) {
    TreeNode_141ca1de0* node = *listHead;
    while (node != 0) {
        TreeNode_141ca1de0* next = node->next;
        NodePtr_141ca1de0 curMin = owner->minNode ? NodePtr_141ca1de0(owner->minNode) : NodePtr_141ca1de0(&DAT_1436d4e40);
        if (KeyLess_141ca1de0(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode_141ca1de0* inserted;
        FUN_14010a400(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace f4m_141ca1de0

// @f4 0x141ca1ea0
namespace f4m_141ca1ea0 {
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

extern TreeKey DAT_1436d4e40;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* FUN_141ca1ea0(TreeNode* node, const TreeKey* const& keyRef)
{
    TreeNode* result = 0;
    KeyRef best(&DAT_1436d4e40);
    while (node) {
        const TreeKey& key = *keyRef;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = node ? KeyRef(&node->key) : KeyRef(&DAT_1436d4e40);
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
}   // namespace f4m_141ca1ea0

// @f4 0x141ca1fd0
namespace f4m_141ca1fd0 {
struct HashKey_141ca1fd0
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey_141ca1fd0** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey_141ca1fd0* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey_141ca1fd0** FUN_141ca1fd0(HashTable* table, const HashKey_141ca1fd0* key, HashKey_141ca1fd0* removed)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey_141ca1fd0** result = 0;
    unsigned int index = key->low & mask;
    do {
        HashKey_141ca1fd0** slot = &table->entries[index];
        HashKey_141ca1fd0* entry = *slot;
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
}   // namespace f4m_141ca1fd0
