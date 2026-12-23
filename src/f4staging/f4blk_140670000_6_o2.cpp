// src/f4staging/f4blk_140670000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x140676040
namespace f4m_140676040 {
extern "C" void FUN_141b13830(void* q);
extern "C" void* FUN_141b138a0(void* q, size_t size);
extern "C" void FUN_140670120(void* q);
extern "C" uint8_t DAT_1436d434c;

struct _140676040_Entry {
    uint32_t hash;
};

struct BSTScatterTable_140676040 {
    uint64_t f00;
    _140676040_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _140676040_Page {
    _140676040_Entry* items[128];
    _140676040_Page* next;
};

struct _140676040_Iter {
    _140676040_Entry** cur;
    _140676040_Page* page;

    _140676040_Iter(_140676040_Entry** c, _140676040_Page* p) : cur(c), page(p) {}
    bool operator!=(const _140676040_Iter& o) const { return cur != o.cur; }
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

struct _140676040_Alloc {
    uint64_t unk00;
    _140676040_Alloc() { FUN_141b13830(this); }
};

struct _140676040_ChunkQueue {
    _140676040_Alloc alloc;
    _140676040_Page* head;
    _140676040_Page** tailNext;
    _140676040_Page* tail;
    _140676040_Page* freeList;
    _140676040_Entry** tailEnd;
    _140676040_Entry** headPtr;
    uint32_t count;

    _140676040_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_140676040_ChunkQueue() {
        FUN_140670120(this);
    }

    _140676040_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _140676040_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_140676040_Page*)FUN_141b138a0(this, sizeof(_140676040_Page));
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
                headPtr = (_140676040_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _140676040_Entry** EndPtr() const {
        _140676040_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _140676040_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _140676040_Iter(EndPtr(), NULL)
            : _140676040_Iter(head ? headPtr : NULL, head);
    }

    _140676040_Iter End() const {
        return _140676040_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable_140676040::RehashClearTombstones() {
    if (count != 0) {
        _140676040_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _140676040_Entry* const* slot = &buckets[i];
            _140676040_Entry* e = *slot;
            if (e && e != (_140676040_Entry*)&DAT_1436d434c) {
                _140676040_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _140676040_Iter it = queue.Begin();
        _140676040_Iter end = queue.End();
        while (it != end) {
            _140676040_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _140676040_Entry** b = buckets;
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
}   // namespace f4m_140676040

// @f4 0x1406762d0
namespace f4m_1406762d0 {
class NiTexture_1406762d0;

template <class T>
struct BSTAtomicValue_1406762d0
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

struct EntryTexture_1406762d0
{
    enum
    {
        STATE_MASK = 0x70000000
    };

    EntryTexture_1406762d0* FUN_1406762d0();

    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue_1406762d0<volatile long> uiCtrl;
};

// src: PC_PDB_2019 0x1406762d0
EntryTexture_1406762d0* EntryTexture_1406762d0::FUN_1406762d0()
{
    EntryTexture_1406762d0* pResult = 0;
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
}   // namespace f4m_1406762d0

// @f4 0x140676320
namespace f4m_140676320 {
class NiTexture_140676320;

template <class T>
struct BSTAtomicValue_140676320
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

struct EntryTexture_140676320
{
    enum
    {
        STATE_MASK = 0x70000000
    };

    EntryTexture_140676320* FUN_140676320();

    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue_140676320<volatile long> uiCtrl;
};

// src: PC_PDB_2019 0x140676320
EntryTexture_140676320* EntryTexture_140676320::FUN_140676320()
{
    EntryTexture_140676320* pResult = 0;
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
}   // namespace f4m_140676320

// @f4 0x140676370
namespace f4m_140676370 {
namespace BSFaceGenDB { namespace FG { class CoordData; struct DBTraits; } }
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Policy> class BSTSmartPointer;

namespace BSResource {

    inline unsigned int CompareExchange(volatile long& arDest, volatile unsigned int auiNew, volatile unsigned int auiOld)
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

// src: PC_PDB_2019 0x140676370
template <>
BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,
                  BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,
                                            BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs>*
BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,
                  BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,
                                            BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs>::
    ReplicateIfAvailableOrBusy()
{
    Entry* pResult = 0;
    unsigned int uiCtrl = this->uiCtrl;
    unsigned int uiState = uiCtrl & STATE_MASK;
    while (uiState == 0x10000000 || uiState == 0x20000000 || uiState == 0x30000000 || uiState == 0x40000000) {
        unsigned int uiPrev = CompareExchange(this->uiCtrl, uiCtrl + 1, uiCtrl);
        if (uiPrev == uiCtrl)
            pResult = this;
        uiCtrl = uiPrev;
        uiState = uiCtrl & STATE_MASK;
        if (pResult)
            break;
    }
    return pResult;
}
}   // namespace f4m_140676370

// @f4 0x1406763c0
namespace f4m_1406763c0 {
struct Token_1406763c0 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Owner_1406763c0 {
    uint8_t unk00[0x100];
    uint8_t inner[8];
};

extern void (*DAT_1436d8c38)();

Token_1406763c0* FUN_141b6f0e0(Token_1406763c0* output);
int FUN_1406764e0(void* inner, void* first, Token_1406763c0* token, void* second, uint8_t flag, uint32_t count, uint64_t value);

int FUN_1406763c0(Owner_1406763c0* owner, void* first, void* second, uint8_t flag, uint32_t count, uint64_t value)
{
    Token_1406763c0 token;
    int result = FUN_1406764e0(owner->inner, first, FUN_141b6f0e0(&token), second, flag, count, value);
    if (result == 6)
        DAT_1436d8c38();
    return result;
}
}   // namespace f4m_1406763c0

// @f4 0x140676450
namespace f4m_140676450 {
// FUN_140676450: forwards a request to FUN_140676650 on the owner's member, adding a value that FUN_141b6f0e0 builds in
// a local buffer; when the answer is 6, also calls the function the global DAT_1436d8c38 points to. Returns the answer.
// The owner, its member and the buffer are private stand-ins in own words.

struct Buffer
{
    uint8_t unknown000[0x10];
};

class Value;

struct Member
{
    uint8_t unknown000[0x8];
};

struct Owner
{
    uint8_t unknown000[0x100];
    Member member;
};

Value* FUN_141b6f0e0(Buffer* buffer);
uint32_t FUN_140676650(Member* member, void* first, Value* value, void* second, bool flag, uint32_t number, void* third);
extern void (*DAT_1436d8c38)();

uint32_t FUN_140676450(Owner* owner, void* first, void* second, bool flag, uint32_t number, void* third)
{
    Buffer buffer;
    uint32_t result = FUN_140676650(&owner->member, first, FUN_141b6f0e0(&buffer), second, flag, number, third);
    if (result == 6)
        DAT_1436d8c38();
    return result;
}
}   // namespace f4m_140676450

// @f4 0x1406764e0
namespace f4m_1406764e0 {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* FUN_14066ccf0(void* table, void* key, void* callback);
void* FUN_14066d7c0(void* table, void* key, void*** ref);
void FUN_140670e40(void* slot, int value);
void* FUN_1406719d0(void* table, void* key);
int FUN_1406769e0(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void FUN_141b71700(void** handle);
void FUN_141b715e0(void* handle);
bool FUN_141b72000(void* handle, void* key);
void FUN_1406744b0();

// Finds or creates an entry for a key, then hands it on.
int FUN_1406764e0(Container* container, void* arg, void* key, void** slot, bool flag, int number, void* extra)
{
    void* item;
    if (flag) {
        item = FUN_14066ccf0(container->sub_80, key, &FUN_1406744b0);
    } else {
        item = FUN_1406719d0(container->sub_80, key);
        if (!item) {
            void* handle;
            FUN_141b71700(&handle);
            if (FUN_141b72000(handle, key)) {
                void** handleRef = &handle;
                item = FUN_14066d7c0(container->sub_80, key, &handleRef);
            }
            FUN_141b715e0(handle);
        }
    }
    if (!item)
        return 1;
    if (*slot == item)
        FUN_140670e40(slot, 0);
    return FUN_1406769e0(container, arg, item, slot, number, extra);
}
}   // namespace f4m_1406764e0

// @f4 0x1406765e0
namespace f4m_1406765e0 {
struct Object;

struct Local
{
    uint8_t unknown000[0x10];
};

Local* FUN_141b6f0e0(Local* local);

void FUN_1406764e0(Object* object, void* source, Local* local, void* context, bool flag, uint32_t value, uint64_t extra);

void FUN_1406765e0(Object* object, void* source, void* context, bool flag, uint32_t value, uint64_t extra)
{
    Local local;
    FUN_1406764e0(object, source, FUN_141b6f0e0(&local), context, flag, value, extra);
}
}   // namespace f4m_1406765e0

// @f4 0x140676650
namespace f4m_140676650 {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* FUN_14066d080(void* table, void* key, void* callback);
void* FUN_14066d410(void* table, void* key, void*** ref);
void FUN_140670ec0(void* slot, int value);
void* FUN_140671a80(void* table, void* key);
int FUN_140676a70(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void FUN_141b71700(void** handle);
void FUN_141b715e0(void* handle);
bool FUN_141b72000(void* handle, void* key);
void FUN_1406744c0();

// Finds or creates an entry for a key, then hands it on.
int FUN_140676650(Container* container, void* arg, void* key, void** slot, bool flag, int number, void* extra)
{
    void* item;
    if (flag) {
        item = FUN_14066d080(container->sub_80, key, &FUN_1406744c0);
    } else {
        item = FUN_140671a80(container->sub_80, key);
        if (!item) {
            void* handle;
            FUN_141b71700(&handle);
            if (FUN_141b72000(handle, key)) {
                void** handleRef = &handle;
                item = FUN_14066d410(container->sub_80, key, &handleRef);
            }
            FUN_141b715e0(handle);
        }
    }
    if (!item)
        return 1;
    if (*slot == item)
        FUN_140670ec0(slot, 0);
    return FUN_140676a70(container, arg, item, slot, number, extra);
}
}   // namespace f4m_140676650

// @f4 0x140676750
namespace f4m_140676750 {
struct ResourceManager;
struct ResourceHandle;
struct LoadContext;

struct ResourceId
{
    uint32_t file;
    uint32_t extension;
    uint32_t directory;
};

ResourceId* FUN_141b6f0e0(ResourceId* id, const char* path);
uint32_t FUN_140676650(ResourceManager* manager, const char* path, const ResourceId* id,
                       ResourceHandle* result, bool loadIfMissing, uint32_t flags, LoadContext* context);

uint32_t FUN_140676750(ResourceManager* manager, const char* path, ResourceHandle* result,
                       bool loadIfMissing, uint32_t flags, LoadContext* context)
{
    ResourceId id;
    return FUN_140676650(manager, path, FUN_141b6f0e0(&id, path), result,
                         loadIfMissing, flags, context);
}
}   // namespace f4m_140676750

// @f4 0x1406767c0
namespace f4m_1406767c0 {
extern "C" void FUN_141b41d70(void* dst, const void* src);

namespace sr_1406767c0 {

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
    Slot(const NameArg& n) : f00(n.f00) { FUN_141b41d70(&f08, &n.f08); }
};

} // namespace sr_1406767c0

extern "C" sr_1406767c0::Req* FUN_1406743f0(void* pool);
extern "C" void FUN_140672060(void* q, sr_1406767c0::Req* req);

namespace sr_1406767c0 {

struct Streamer {
    uint64_t fHead[1024];
    Req reqs[512];
    uint64_t fSched[1088];
    uint64_t fAlloc[1088];
    Slot slots[512];
    uint64_t fSeqGap[16];
    volatile long seqCounter;

    Req* AllocReq() { return FUN_1406743f0(fAlloc); }
    void Schedule(Req* r) { FUN_140672060(fSched, r); }
};

} // namespace sr_1406767c0

extern "C" bool FUN_1406767c0(sr_1406767c0::Streamer* self, sr_1406767c0::Entry* entry, uint32_t priority, const sr_1406767c0::NameArg* name) {
    using namespace sr_1406767c0;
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
}   // namespace f4m_1406767c0

// @f4 0x1406769e0
namespace f4m_1406769e0 {
int FUN_141b6d750(void* object, uint64_t key, int* status, int value);
void FUN_140670e40(void* other, uint64_t key);
int FUN_140675660(void* object, void* first, uint64_t key, int value, void* extra);

// Generic: forwards to a helper, then takes the second helper's result when the status is 1.
int FUN_1406769e0(void* object, void* first, uint64_t key, void* other, int value, void* extra) {
    int status = 0;
    int result = FUN_141b6d750(object, key, &status, value);
    FUN_140670e40(other, key);
    if (status == 1) {
        return FUN_140675660(object, first, key, value, extra);
    }
    return result;
}
}   // namespace f4m_1406769e0

// @f4 0x140676a70
namespace f4m_140676a70 {
int FUN_141b6d750(void* object, uint64_t key, int* status, int value);
void FUN_140670ec0(void* other, uint64_t key);
int FUN_140675760(void* object, void* first, uint64_t key, int value, void* extra);

// Generic: forwards to a helper, then takes the second helper's result when the status is 1.
int FUN_140676a70(void* object, void* first, uint64_t key, void* other, int value, void* extra) {
    int status = 0;
    int result = FUN_141b6d750(object, key, &status, value);
    FUN_140670ec0(other, key);
    if (status == 1) {
        return FUN_140675760(object, first, key, value, extra);
    }
    return result;
}
}   // namespace f4m_140676a70

// @f4 0x140676b00
namespace f4m_140676b00 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace FaceGenGeometryStreaming {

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
extern StreamRequest DAT_1436d4240;
extern StreamRequest* FUN_140677610(StreamRequest*, const StreamRequestKey&);
extern void FUN_140675b30(StreamRequest*);
extern void FUN_140673f70(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* FUN_1406743f0(IncomingQueue*);
extern void FUN_140675a40(Streamer*, StreamRequest**);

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
        return node ? StreamRequestKey(node) : StreamRequestKey(&DAT_1436d4240);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        FUN_140673f70(&root, item, &result);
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

// src: RTTI and modding community. The BSFaceGenDB::FG entry database forwards its load-priority
// merge to this streamer.
void FUN_140676b00(Streamer* queue, unsigned fromPriority, unsigned toPriority) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(toPriority + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = FUN_140677610(queue->root, &queue->searchRequest);
        while (item && item->priority() <= fromPriority) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            FUN_140675b30(item);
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
        while (StreamRequest* entry = FUN_1406743f0(&queue->incoming)) {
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
    FUN_140675a40(queue, &discard.head);
}

} // namespace FaceGenGeometryStreaming
}   // namespace f4m_140676b00

// @f4 0x140676ef0
namespace f4m_140676ef0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace FaceGenTriStreaming {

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
extern StreamRequest DAT_1436d4200;
extern StreamRequest* FUN_140677740(StreamRequest*, const StreamRequestKey&);
extern void FUN_1400f24a0(StreamRequest*);
extern void FUN_1400ef360(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* FUN_1400efd80(IncomingQueue*);
extern void FUN_1400f2010(Streamer*, StreamRequest**);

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
        return node ? StreamRequestKey(node) : StreamRequestKey(&DAT_1436d4200);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        FUN_1400ef360(&root, item, &result);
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

// src: RTTI and modding community. The BSFaceGenDB::TRI entry database forwards its load-priority
// merge to this streamer.
void FUN_140676ef0(Streamer* queue, unsigned fromPriority, unsigned toPriority) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(toPriority + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = FUN_140677740(queue->root, &queue->searchRequest);
        while (item && item->priority() <= fromPriority) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            FUN_1400f24a0(item);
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
        while (StreamRequest* entry = FUN_1400efd80(&queue->incoming)) {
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
    FUN_1400f2010(queue, &discard.head);
}

} // namespace FaceGenTriStreaming
}   // namespace f4m_140676ef0
