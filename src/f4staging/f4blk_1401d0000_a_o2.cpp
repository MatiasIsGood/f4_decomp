// src/f4staging/f4blk_1401d0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x1401da060
namespace f4m_1401da060 {
void FUN_1401d9f50(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64);

void FUN_1401da060(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned __int64 auiArg4)
{
	FUN_1401d9f50(auiArg0, 0, auiArg1, auiArg2, (unsigned char)auiArg3, auiArg4);
}
}   // namespace f4m_1401da060

// @f4 0x1401da090
namespace f4m_1401da090 {
namespace bs_de_1401da090 {

struct BSFixedString {
    const char* data;
    BSFixedString();
    ~BSFixedString();
    const char* c_str() const;
};

struct StreamVtbl {
    void (*dtor)(void* self, uint32_t flags);
    uint64_t f08[14];
    bool (*GetName)(void* self, BSFixedString* out);
};

struct Stream {
    StreamVtbl* vtbl;
    uint32_t f08;
    volatile long refCount;
};

struct Entry {
    uint64_t f00[4];
    uint64_t f20;
};

struct StreamReader {
    uint64_t f00[5];
    StreamReader(Stream** s, bool flag);
    ~StreamReader();
    uint64_t Read();
};

} // namespace bs_de_1401da090

extern "C" void FUN_141b41ca0(bs_de_1401da090::BSFixedString* s);
extern "C" void FUN_141b41e60(bs_de_1401da090::BSFixedString* s);
extern "C" const char* FUN_141b41fe0(const bs_de_1401da090::BSFixedString* s);
extern "C" uint32_t FUN_141b6da10(void* self, const char* name, bs_de_1401da090::Entry* entry, bs_de_1401da090::Stream** outStream, uint32_t* outState, bool flag);
extern "C" void FUN_1401d9120(void* outHandle, bs_de_1401da090::Entry* entry);
extern "C" void FUN_141cc5c70(bs_de_1401da090::StreamReader* r, bs_de_1401da090::Stream** s, bool flag);
extern "C" uint64_t FUN_1401d5600(bs_de_1401da090::StreamReader* r);
extern "C" void FUN_141cc5dc0(bs_de_1401da090::StreamReader* r);
extern "C" void FUN_141b6dca0(bs_de_1401da090::Entry* entry);

namespace bs_de_1401da090 {

inline BSFixedString::BSFixedString() { FUN_141b41ca0(this); }
inline BSFixedString::~BSFixedString() { FUN_141b41e60(this); }
inline const char* BSFixedString::c_str() const { return FUN_141b41fe0(this); }
inline StreamReader::StreamReader(Stream** s, bool flag) { FUN_141cc5c70(this, s, flag); }
inline StreamReader::~StreamReader() { FUN_141cc5dc0(this); }
inline uint64_t StreamReader::Read() { return FUN_1401d5600(this); }

inline void ReleaseStream(Stream* s) {
    if (s) {
        long cur = s->refCount;
        long prev;
        long next;
        do {
            prev = cur;
            next = cur - 0x1000;
            cur = _InterlockedCompareExchange(&s->refCount, next, cur);
        } while (cur != prev);
        if ((next & 0xFFFFF000u) == 0) {
            s->vtbl->dtor(s, 1);
        }
    }
}

} // namespace bs_de_1401da090

extern "C" uint32_t FUN_1401da090(void* self, const char* name, bs_de_1401da090::Entry* entry, void* outHandle, void*, bool flag) {
    using namespace bs_de_1401da090;
    Stream* stream = 0;
    uint32_t state = 0;
    uint32_t err = FUN_141b6da10(self, name, entry, &stream, &state, flag);
    FUN_1401d9120(outHandle, entry);
    if (state == 1) {
        BSFixedString tmp;
        if (!name || !name[0]) {
            if (stream->vtbl->GetName(stream, &tmp)) {
                name = tmp.c_str();
            }
        }
        {
            StreamReader rdr(&stream, true);
            entry->f20 = rdr.Read();
        }
        FUN_141b6dca0(entry);
    }
    ReleaseStream(stream);
    return err;
}
}   // namespace f4m_1401da090

// @f4 0x1401da1c0
namespace f4m_1401da1c0 {
struct Object
{
    uint8_t unknown000[0x100];
    uint8_t unknown100;
};

void FUN_1401dac50(uint8_t* object, void* context, bool flag);

void FUN_1401da1c0(Object* object, void* context)
{
    FUN_1401dac50(&object->unknown100, context, true);
}
}   // namespace f4m_1401da1c0

// @f4 0x1401da1d0
namespace f4m_1401da1d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void FUN_1401dbc70(void*);

void FUN_1401da1d0(Object* apArg1)
{
    FUN_1401dbc70(&apArg1->m200);
}
}   // namespace f4m_1401da1d0

// @f4 0x1401da2d0
namespace f4m_1401da2d0 {
void FUN_1401d7eb0(void* owner, void* value);

void FUN_1401da2d0(void* owner)
{
    void* saved = owner;
    FUN_1401d7eb0((char*)owner + 0x2600, &saved);
}
}   // namespace f4m_1401da2d0

// @f4 0x1401da2f0
namespace f4m_1401da2f0 {
extern "C" void FUN_1401d7eb0(void* target, void** pptr);

struct _1401da2f0_Inner {
    uint8_t arr[0x2600];
    uint64_t target;
};

struct _1401da2f0_Obj {
    uint8_t pad00[0x100];
    _1401da2f0_Inner inner;
};

// Flushes either all staged chunks or a single chunk from the inner buffer to the target sink.
// src: reasoned name
void FlushRange_1401da2f0(_1401da2f0_Obj* self, bool all) {
    if (all) {
        _1401da2f0_Inner* p = &self->inner;
        void* ptr = p->arr;
        for (int i = 0; i < 0x2; ++i) {
            FUN_1401d7eb0(&p->target, &ptr);
        }
    } else {
        _1401da2f0_Inner* p = &self->inner;
        void* ptr = p->arr;
        FUN_1401d7eb0(&p->target, &ptr);
    }
}
}   // namespace f4m_1401da2f0

// @f4 0x1401da370
namespace f4m_1401da370 {
void FUN_1401d7eb0(void* arg0, void* arg1);

void FUN_1401da370(void* base)
{
    char* p = (char*)base + 0x100;
    void* local = p;
    FUN_1401d7eb0((char*)p + 0x2600, &local);
}
}   // namespace f4m_1401da370

// @f4 0x1401da3b0
namespace f4m_1401da3b0 {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* FUN_1401d76f0(char* table, void* key, void (*callback)());
extern void FUN_1401da9d0();
extern void* FUN_1401d9580(char* table, void* key);
extern void FUN_141b71700(Handle* handle);
extern bool FUN_141b72000(void* value, void* key);
extern void* FUN_1401d7a80(char* table, void* key, Handle** handle);
extern void FUN_141b715e0(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool FUN_1401da3b0(Owner* owner, void* key, void** output, bool create)
{
    void* entry;
    if (create) {
        entry = FUN_1401d76f0(&owner->table, key, FUN_1401da9d0);
    } else {
        entry = FUN_1401d9580(&owner->table, key);
        if (!entry) {
            Handle handle;
            FUN_141b71700(&handle);
            if (FUN_141b72000(handle.value, key)) {
                Handle* pointer = &handle;
                entry = FUN_1401d7a80(&owner->table, key, &pointer);
            }
            FUN_141b715e0(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace f4m_1401da3b0

// @f4 0x1401da4b0
namespace f4m_1401da4b0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0790;
extern SingletonSource DAT_1458dbbb0;
Singleton* FUN_1401d8720(SingletonSource* source);

// Creates the global object on first use.
void FUN_1401da4b0()
{
    if (!DAT_1458d0790)
        DAT_1458d0790 = FUN_1401d8720(&DAT_1458dbbb0);
}
}   // namespace f4m_1401da4b0

// @f4 0x1401da4e0
namespace f4m_1401da4e0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0790;
extern SingletonSource DAT_1458dbbb0;
Singleton* FUN_1401d8720(SingletonSource* source);

// Creates the global object on first use.
void FUN_1401da4e0()
{
    if (!DAT_1458d0790)
        DAT_1458d0790 = FUN_1401d8720(&DAT_1458dbbb0);
}
}   // namespace f4m_1401da4e0

// @f4 0x1401da510
namespace f4m_1401da510 {
class LipSynchAnim;
namespace LipSynchAnimDB { struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};
}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            LipSynchAnim*,
            BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<LipSynchAnimDB::DBTraits> >,
    64> TraitsTarget;

extern "C" const TraitsTarget::StreamRequest DAT_1436cb6c0;

template <>
inline TraitsTarget::StreamRequestKey TraitsTarget::RBTNodeAccess::GetKey(const TraitsTarget::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&DAT_1436cb6c0);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree : public Access {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};


// src: PC_PDB_2019 0x1401da510
template <>
void BSTIntrusiveRBTree<
    TraitsTarget::StreamRequest,
    TraitsTarget::StreamRequestKey,
    TraitsTarget::RBTNodeAccess>::Insert(
    TraitsTarget::StreamRequest*& arpTreeRoot,
    TraitsTarget::StreamRequest* apInsertNode,
    TraitsTarget::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    TraitsTarget::StreamRequest* pparent;
    TraitsTarget::StreamRequest* pcurrent = arpTreeRoot;
    const TraitsTarget::StreamRequestKey& insertKey = TraitsTarget::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const TraitsTarget::StreamRequestKey& curKey = TraitsTarget::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        TraitsTarget::StreamRequest* cur = apInsertNode;
        TraitsTarget::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < TraitsTarget::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (TraitsTarget::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                TraitsTarget::StreamRequest* grandParent = TraitsTarget::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_1401da510

// @f4 0x1401da720
namespace f4m_1401da720 {
// BSResource::EntryDB<LipSynchAnimDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBLipSynchAnimDB_DBTraits {
public:
    virtual ~BSResource_EntryDBLipSynchAnimDB_DBTraits();
};

extern BSResource_EntryDBLipSynchAnimDB_DBTraits* g_1458d0790;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<LipSynchAnimDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBLipSynchAnimDB_DBTraitsSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBLipSynchAnimDB_DBTraitsSDM::KillSDM()
{
    if (g_1458d0790) {
        g_1458d0790->~BSResource_EntryDBLipSynchAnimDB_DBTraits();
        g_1458d0790 = nullptr;
    }
}
}   // namespace f4m_1401da720

// @f4 0x1401da750
namespace f4m_1401da750 {
// BSResource::EntryDB<LipSynchAnimDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBLipSynchAnimDB_DBTraits {
public:
    virtual ~BSResource_EntryDBLipSynchAnimDB_DBTraits();
};

extern BSResource_EntryDBLipSynchAnimDB_DBTraits* g_1458d0790;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<LipSynchAnimDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<LipSynchAnimDB::DBTraits>>>>
struct BSResource_EntryDBLipSynchAnimDB_DBTraitsSingleton {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBLipSynchAnimDB_DBTraitsSingleton::KillSDM()
{
    if (g_1458d0790) {
        g_1458d0790->~BSResource_EntryDBLipSynchAnimDB_DBTraits();
        g_1458d0790 = nullptr;
    }
}
}   // namespace f4m_1401da750

// @f4 0x1401da920
namespace f4m_1401da920 {
// Lock-free ring of 128 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing1401da920 {
    void* slots[128];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer_1401da920(LockFreePointerRing1401da920* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0x7f];
    ring->slots[reserved & 0x7f] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0x7f]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace f4m_1401da920

// @f4 0x1401da9d0
namespace f4m_1401da9d0 {
// Does nothing (an empty override or callback).
void FUN_1401da9d0()
{
}
}   // namespace f4m_1401da9d0

// @f4 0x1401da9e0
namespace f4m_1401da9e0 {
void* FUN_1401da9e0(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_1401da9e0

// @f4 0x1401da9f0
namespace f4m_1401da9f0 {
// Object with an embedded member at 0x400.
struct LargeObject
{
    uint8_t headerData[0x400];
    uint8_t member[0x10];  // 0x400
};

// Address of the member at 0x400.
void* FUN_1401da9f0(LargeObject* object)
{
    return object->member;
}
}   // namespace f4m_1401da9f0

// @f4 0x1401daa00
namespace f4m_1401daa00 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t pad[0x18];
    QueueNode* next;
};

struct LockedQueue {
    long lock;
    uint32_t pad_04;
    QueueNode* head;
    QueueNode** tail;
};

// Pops the head of a lock-protected queue into *out; returns whether one was taken.
bool FUN_1401daa00(LockedQueue* queue, QueueNode** out)
{
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&queue->lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool popped;
    QueueNode* node = queue->head;
    if (node) {
        *out = node;
        queue->head = node->next;
        node->next = 0;
        popped = true;
        if (queue->head == 0)
            queue->tail = &queue->head;
    } else {
        popped = false;
    }
    _mm_mfence();
    _InterlockedExchange(&queue->lock, 0);
    return popped;
}
}   // namespace f4m_1401daa00

// @f4 0x1401dac50
namespace f4m_1401dac50 {
struct FixedString
{
    const char* text;
};

struct Job;
struct JobQueue;
struct JobRunner
{
    JobQueue& Queue()
    {
        return *reinterpret_cast<JobQueue*>(reinterpret_cast<uint8_t*>(this) + 0x100);
    }
};

struct JobInfo
{
    uintptr_t token;
    FixedString name;
};

void FUN_141b41ca0(FixedString* name);
void FUN_141b41e60(FixedString* name);
Job* FUN_1401dad30(JobQueue* queue, uint32_t priorityLimit, JobInfo* info);
bool FUN_1401da780(JobRunner* runner, Job* job, JobInfo* info, bool waitForCompletion);

bool FUN_1401dac50(JobRunner* runner, uint32_t priorityLimit, bool waitForCompletion)
{
    JobInfo info;
    FUN_141b41ca0(&info.name);
    Job* job = FUN_1401dad30(&runner->Queue(), priorityLimit, &info);
    const bool found = job != 0;
    if (found && !FUN_1401da780(runner, job, &info, waitForCompletion))
    {
        job = FUN_1401dad30(&runner->Queue(), priorityLimit, &info);
        if (job)
        {
            do
            {
                if (FUN_1401da780(runner, job, &info, waitForCompletion))
                    break;
                job = FUN_1401dad30(&runner->Queue(), priorityLimit, &info);
            } while (job);
        }
    }
    FUN_141b41e60(&info.name);
    return found;
}
}   // namespace f4m_1401dac50

// @f4 0x1401daf10
namespace f4m_1401daf10 {
// src: PC_PDB_2019 0x1401daf10

struct LipSynchEntry {
    uint8_t unk00[0x0c];
    uint32_t flags; // +0x0c
};

struct StreamRequest {
    uint8_t unk00[0x10];
    StreamRequest* left;   // +0x10
    StreamRequest* right;  // +0x18
    uint8_t unk20[0x08];
    uintptr_t parent;      // +0x28
    void** unk30;          // +0x30
    LipSynchEntry* pEntry; // +0x38
};

extern "C" void FUN_1401db4d0(StreamRequest* pReq);

struct LipSynchStreamer {
    uint8_t unk00[0x2490];
    StreamRequest* root;  // +0x2490
    void* unk2498;        // +0x2498
    uint32_t count;       // +0x24a0

    StreamRequest* PruneHeadProcessed(StreamRequest** ppOut);
};

StreamRequest* LipSynchStreamer::PruneHeadProcessed(StreamRequest** ppOut) {
    StreamRequest* cur = root;
    while (cur != nullptr) {
        if (cur->pEntry != nullptr) {
            uint32_t st = cur->pEntry->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u)
                break;
        }
        StreamRequest* c = cur;
        StreamRequest* next = nullptr;
        if (cur->right != nullptr) {
            next = cur->right;
            while (next->left != nullptr) {
                next = next->left;
            }
        } else {
            uintptr_t p = cur->parent & ~uintptr_t(1);
            while (p != 0 && next == nullptr) {
                StreamRequest* pNode = reinterpret_cast<StreamRequest*>(p);
                if (pNode->left == c) {
                    next = pNode;
                } else {
                    c = pNode;
                    p = pNode->parent & ~uintptr_t(1);
                }
            }
        }
        if (cur == root) {
            root = next;
        }
        FUN_1401db4d0(cur);
        *cur->unk30 = unk2498;
        cur->unk30 = nullptr;
        --count;
        cur->right = *ppOut;
        *ppOut = cur;
        cur = next;
    }
    return cur;
}
}   // namespace f4m_1401daf10
