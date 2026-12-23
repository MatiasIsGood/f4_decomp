// src/f4staging/f4blk_141c90000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141c9c020
namespace f4m_141c9c020 {
void FUN_141c9bf20(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned int, unsigned __int64);

void FUN_141c9c020(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	FUN_141c9bf20(auiArg0, 0, auiArg1, auiArg2, (unsigned char)auiArg3, (unsigned int)auiArg4, auiArg5);
}
}   // namespace f4m_141c9c020

// @f4 0x141c9c050
namespace f4m_141c9c050 {
struct Object;

struct Local
{
    uint8_t unknown000[0x10];
};

Local* FUN_141b6f0e0(Local* local);

void FUN_141c9bf20(Object* object, void* source, Local* local, void* context, bool flag, uint32_t value, uint64_t extra);

void FUN_141c9c050(Object* object, void* source, void* context, bool flag, uint32_t value, uint64_t extra)
{
    Local local;
    FUN_141c9bf20(object, source, FUN_141b6f0e0(&local), context, flag, value, extra);
}
}   // namespace f4m_141c9c050

// @f4 0x141c9c1e0
namespace f4m_141c9c1e0 {
int FUN_141b6d750(void* object, uint64_t key, int* status, int value);
void FUN_140125320(void* other, uint64_t key);
int FUN_141c9bc00(void* object, void* first, uint64_t key, int value, void* extra);

// Generic: forwards to a helper, then takes the second helper's result when the status is 1.
int FUN_141c9c1e0(void* object, void* first, uint64_t key, void* other, int value, void* extra) {
    int status = 0;
    int result = FUN_141b6d750(object, key, &status, value);
    FUN_140125320(other, key);
    if (status == 1) {
        return FUN_141c9bc00(object, first, key, value, extra);
    }
    return result;
}
}   // namespace f4m_141c9c1e0

// @f4 0x141c9c270
namespace f4m_141c9c270 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace TextureStreaming {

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
extern StreamRequest DAT_1436d40c0;
extern StreamRequest* FUN_141c9c720(StreamRequest*, const StreamRequestKey&);
extern void FUN_1400f2640(StreamRequest*);
extern void FUN_1400ef550(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* FUN_1400efe40(IncomingQueue*);
extern void FUN_1400f2120(Streamer*, StreamRequest**);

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
        return node ? StreamRequestKey(node) : StreamRequestKey(&DAT_1436d40c0);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        FUN_1400ef550(&root, item, &result);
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

// src: RTTI and modding community. The BSTextureDB entry database forwards its load-priority merge
// to this streamer.
void FUN_141c9c270(Streamer* queue, unsigned fromPriority, unsigned toPriority) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(toPriority + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = FUN_141c9c720(queue->root, &queue->searchRequest);
        while (item && item->priority() <= fromPriority) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            FUN_1400f2640(item);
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
        while (StreamRequest* entry = FUN_1400efe40(&queue->incoming)) {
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
    FUN_1400f2120(queue, &discard.head);
}

} // namespace TextureStreaming
}   // namespace f4m_141c9c270

// @f4 0x141c9c660
namespace f4m_141c9c660 {
struct TreeNode_141c9c660 {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode_141c9c660* next;
};

struct NodePtr_141c9c660 {
    TreeNode_141c9c660* p;
    NodePtr_141c9c660(TreeNode_141c9c660* x) : p(x) {}
    NodePtr_141c9c660(const NodePtr_141c9c660& o) : p(o.p) {}
};

extern TreeNode_141c9c660 DAT_1436d40c0;
extern "C" void FUN_1400ef550(void* tree, TreeNode_141c9c660* node, TreeNode_141c9c660** outInserted);

struct Owner_141c9c660 {
    uint8_t headerBlock[0x22488];
    void* treeRoot;
    TreeNode_141c9c660* minNode;
};

static inline bool KeyLess_141c9c660(const TreeNode_141c9c660* a, const TreeNode_141c9c660* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x22488)
void SpliceListToTree_141c9c660(Owner_141c9c660* owner, TreeNode_141c9c660** listHead) {
    TreeNode_141c9c660* node = *listHead;
    while (node != 0) {
        TreeNode_141c9c660* next = node->next;
        NodePtr_141c9c660 curMin = owner->minNode ? NodePtr_141c9c660(owner->minNode) : NodePtr_141c9c660(&DAT_1436d40c0);
        if (KeyLess_141c9c660(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode_141c9c660* inserted;
        FUN_1400ef550(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace f4m_141c9c660

// @f4 0x141c9c720
namespace f4m_141c9c720 {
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

extern TreeKey DAT_1436d40c0;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* FUN_141c9c720(TreeNode* node, const TreeKey* const& keyRef)
{
    TreeNode* result = 0;
    KeyRef best(&DAT_1436d40c0);
    while (node) {
        const TreeKey& key = *keyRef;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = node ? KeyRef(&node->key) : KeyRef(&DAT_1436d40c0);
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
}   // namespace f4m_141c9c720

// @f4 0x141c9c890
namespace f4m_141c9c890 {
extern void FUN_141c97510(void* value);

void FUN_141c9c890(void*, void* value)
{
    FUN_141c97510(value);
}
}   // namespace f4m_141c9c890

// @f4 0x141c9c8a0
namespace f4m_141c9c8a0 {
struct Object;

struct Object
{
	char pad00[0x18];
	unsigned int u18;
};



void FUN_141c9c8a0(Object* apThis, unsigned int auiArg1)
{
	apThis->u18 = apThis->u18 & 0xfffffff8;
	apThis->u18 = apThis->u18 | ((unsigned int)auiArg1 & 7);
}
}   // namespace f4m_141c9c8a0

// @f4 0x141c9c8b0
namespace f4m_141c9c8b0 {
extern void* DAT_145c0a220;

void FUN_141c9c8b0()
{
    DAT_145c0a220 = 0;
}
}   // namespace f4m_141c9c8b0

// @f4 0x141c9c8c0
namespace f4m_141c9c8c0 {
void FUN_1400f2640(void* object);

struct Owner_141c9c8c0 {
    char unk00000[0x22490];
    void* current;  // 22490
};

// src: reasoned; replaces the current object when it is the old one, then FUN_1400f2640 on the old one. Name unknown.
void FUN_141c9c8c0(Owner_141c9c8c0* owner, void* old, void* replacement)
{
    if (old == owner->current) {
        owner->current = replacement;
    }
    FUN_1400f2640(old);
}
}   // namespace f4m_141c9c8c0

// @f4 0x141c9c8e0
namespace f4m_141c9c8e0 {
// Returns a null pointer.
void *FUN_141c9c8e0()
{
    return 0;
}
}   // namespace f4m_141c9c8e0

// @f4 0x141c9c8f0
namespace f4m_141c9c8f0 {
extern void FUN_141c9b2f0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint32_t FUN_141c9c8f0(int64_t argument1, int64_t *argument2, uint64_t argument3, uint64_t argument4)
{
  int64_t value1;
  uint32_t value2;

  value1 = *argument2;
  value2 = 1;
  if (value1 != 0) {
    FUN_141c9b2f0((uint64_t)(argument1 + 0x100), (uint64_t)value1, (uint64_t)argument3, (uint64_t)argument4, (uint64_t)argument1);
    uint32_t kind = *(uint32_t *)(value1 + 0xc) & 0x70000000;
    if (kind == 0x30000000 || kind == 0x40000000) {
      value2 = 0;
    }
  }
  return value2;
}
}   // namespace f4m_141c9c8f0

// @f4 0x141c9cb60
namespace f4m_141c9cb60 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_1403901f0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_141c9cb60(void** self) {
    uint8_t* ptr = static_cast<uint8_t*>(self[0]);
    if (ptr != nullptr) {
        FUN_1403901f0(ptr);
        HeapFree(ptr);
        self[0] = nullptr;
        return;
    }
    self[0] = nullptr;
}
}   // namespace f4m_141c9cb60

// @f4 0x141c9cbe0
namespace f4m_141c9cbe0 {
// Always true (a trivial override).
bool FUN_141c9cbe0()
{
    return true;
}
}   // namespace f4m_141c9cbe0

// @f4 0x141c9cca0
namespace f4m_141c9cca0 {
// FUN_141c9cca0: shuts the job manager down. Stops it, posts 32 stop requests to its queue so
// every worker wakes up and exits, releases its two thread-local slots, then destroys the manager
// in place and clears the global pointer.

class JobManager;

extern JobManager* DAT_1458cf070;
extern unsigned int DAT_145efe564;
extern unsigned int DAT_145efe574;

struct JobQueue
{
    void FUN_141c9e190(void** a_job);
};

void FUN_141b7d3d0(unsigned int a_slot, void** a_value);

class JobManager
{
public:
    virtual ~JobManager();
    virtual void Stop();

    struct WorkerPool
    {
        unsigned char pad000000[0x100600];
        JobQueue queue;
    };

    unsigned char pad008[0xf8];
    WorkerPool pool;
};

void FUN_141c9cca0()
{
    DAT_1458cf070->Stop();
    JobManager::WorkerPool* pool = &DAT_1458cf070->pool;
    void* stopJob = pool;
    JobQueue* queue = &pool->queue;
    for (unsigned __int64 i = 32; i != 0; --i) {
        queue->FUN_141c9e190(&stopJob);
    }
    void* value;
    FUN_141b7d3d0(DAT_145efe564, &value);
    FUN_141b7d3d0(DAT_145efe574, &value);
    if (DAT_1458cf070) {
        DAT_1458cf070->~JobManager();
        DAT_1458cf070 = 0;
    }
}
}   // namespace f4m_141c9cca0

// @f4 0x141c9cd40
namespace f4m_141c9cd40 {
extern "C" void* DAT_1458cf070;
extern "C" void FUN_141ca00c0(void* self);
extern "C" void FUN_141c9e190(void* self, void* arg);

extern "C" void FUN_141c9cd40()
{
    uint8_t* base = static_cast<uint8_t*>(DAT_1458cf070);
    FUN_141ca00c0(base + 0x180);
    uint8_t* p = static_cast<uint8_t*>(DAT_1458cf070) + 0x100;
    uint64_t count = 0x20;
    uint8_t* it = p + 0x100600;
    do {
        FUN_141c9e190(it, &p);
        --count;
    } while (count != 0);
}
}   // namespace f4m_141c9cd40

// @f4 0x141c9cdb0
namespace f4m_141c9cdb0 {
namespace BSResource {
enum ErrorCode { RC_OK = 0, RC_NOT_FOUND = 6 };
struct ID
{
    uint32_t uiFile;
    uint32_t uiDir;
    uint32_t uiExt;
};
}

namespace BSMaterialDB {
struct DBTraits
{
    struct ArgsType
    {
        bool bIsInDataDir;
    };
};
struct RHandle;

BSResource::ErrorCode Request(const BSResource::ID& arNameID, RHandle& arResult, bool aAllowSearch, uint32_t aPriority);
}

struct MaterialEntryDB;
BSResource::ErrorCode FUN_141ca16a0(MaterialEntryDB* apDB, const char* apName, const BSResource::ID& arID, BSMaterialDB::RHandle& arResult, bool abAllowSearch, uint32_t auiPriority, const BSMaterialDB::DBTraits::ArgsType& arArgs);

extern char* DAT_1458cf070;
extern uint32_t DAT_145efe574;
extern void (*DAT_1436d8c38)();

// src: PC_PDB_2019 0x141c9cdb0
BSResource::ErrorCode BSMaterialDB::Request(const BSResource::ID& arNameID, RHandle& arResult, bool aAllowSearch, uint32_t aPriority)
{
    DBTraits::ArgsType kArgs;
    kArgs.bIsInDataDir = arNameID.uiDir == DAT_145efe574;
    BSResource::ErrorCode eResult = FUN_141ca16a0((MaterialEntryDB*)(DAT_1458cf070 + 0x100), 0, arNameID, arResult, aAllowSearch, aPriority, kArgs);
    if (eResult == BSResource::RC_NOT_FOUND)
        DAT_1436d8c38();
    return eResult;
}
}   // namespace f4m_141c9cdb0

// @f4 0x141c9cfd0
namespace f4m_141c9cfd0 {
class BSShaderData;

namespace BSResource {
enum ErrorCode { RC_OK = 0, RC_NOT_FOUND = 1, RC_INVALID_NAME = 7 };
struct ID {
  unsigned int uiFile;
  unsigned int uiExt;
  unsigned int uiDir;
  ID(const char *apName);
};
struct EntryBase;
const char *PrepareName(char *apBuffer, unsigned int auiBufferSize,
                        const char *apName, const char *apPrefix) throw();
} // namespace BSResource
using namespace BSResource;

struct MaterialEntry;
struct ArgsType {
  bool bDefault;
};
struct RHandle {
  MaterialEntry *pEntry;
};

extern bool FUN_141b6e100(EntryBase *apEntry) throw();
extern MaterialEntry *FUN_141c9f6f0(void *self, const ID &arID) throw();
extern void FUN_141ca11e0(void *self, const MaterialEntry *apEntry) throw();
extern void FUN_1400541c0(void *self, MaterialEntry *apEntry) throw();
extern MaterialEntry *FUN_141c9da50(void *self, const ID &arID,
                                    void (&arFunctor)(const MaterialEntry &)) throw();
extern RHandle &FUN_141c9f140(RHandle *self, MaterialEntry *apRhs) throw();
extern ErrorCode FUN_141ca0430(void *self, const char *apNameText,
                               MaterialEntry *apEntry, RHandle &arResult,
                               const ArgsType &arUserArgs,
                               bool abSearchIfNoStream) throw();
extern void FUN_141ca0a70(const MaterialEntry &);

struct EntryQueue {
  char pad[0x18];
};
struct ReleaseQueueSet {
  EntryQueue Buckets[32];
  volatile unsigned int uiStep;
  void Push(MaterialEntry *apEntry, unsigned int auiStepDelay) throw() {
    auiStepDelay += uiStep;
    auiStepDelay &= 31;
    FUN_1400541c0(&Buckets[auiStepDelay], apEntry);
  }
};
struct MaterialEntryDB {
  char pad0[0x100];
  char kBase[0x80];  // +0x100
  char kCache[1];    // +0x180
  char pad181[0x100700 - 0x181];
  ReleaseQueueSet ReleaseQueueData;  // +0x100700
};
extern MaterialEntryDB *DAT_1458cf070;
extern unsigned int DAT_145efe574;

struct HandleType {
  MaterialEntry *pEntry;
  HandleType(MaterialEntry *apEntry) throw() : pEntry(apEntry) {}
  ~HandleType() throw() {
    if (pEntry) {
      MaterialEntry *released = pEntry;
      MaterialEntryDB *db = DAT_1458cf070;
      if (FUN_141b6e100((EntryBase *)released))
        db->ReleaseQueueData.Push(released, 31);
    }
  }
};

static __forceinline bool AcquireIfAvailOrBusy(const ID &arID, HandleType &arHandle) throw() {
  MaterialEntry *p = FUN_141c9f6f0(DAT_1458cf070->kCache, arID);
  bool b = p != 0;
  arHandle.pEntry = p ? p : arHandle.pEntry;
  return b;
}
namespace BSMaterialDB {
// src: PC_PDB_2019 0x141c9cfd0
ErrorCode Demand(const char *apNameText, RHandle &arResult, bool abForceReload) {
  if (!apNameText || !*apNameText)
    return RC_INVALID_NAME;
  struct {
    char buffer[260];
    const char *pName;
  } name;
  name.pName = PrepareName(name.buffer, 260, apNameText, "materials\\");
  ID srcID(name.pName);
  if (abForceReload) {
    HandleType ctx(0);
    if (AcquireIfAvailOrBusy(srcID, ctx))
      FUN_141ca11e0(DAT_1458cf070->kCache, ctx.pEntry);
  }
  ArgsType args;
  args.bDefault = srcID.uiExt == DAT_145efe574;
  MaterialEntryDB *db = DAT_1458cf070;
  ErrorCode eResult = RC_NOT_FOUND;
  MaterialEntry *pEntry = FUN_141c9da50(db->kCache, srcID, FUN_141ca0a70);
  if (pEntry) {
    if (arResult.pEntry == pEntry)
      FUN_141c9f140(&arResult, 0);
    eResult = FUN_141ca0430(db->kBase, 0, pEntry, arResult, args, true);
  }
  return eResult;
}
} // namespace BSMaterialDB
}   // namespace f4m_141c9cfd0
