// src/f4staging/f4blk_1407a0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1407ad000
namespace f4m_1407ad000 {
struct LockFreeQueue_1407ad000 {
    void* items[0x400];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeHead;

    void* FUN_1407ad000();
};

// Pops the next item from a lock-free ring buffer and advances the read tail.
// src: reasoned name
void* LockFreeQueue_1407ad000::FUN_1407ad000() {
    for (;;) {
        long head = readHead;
        if (head == writeHead) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&readHead, head + 1, head) == head) {
            void* item = items[head & 0x3ff];
            items[head & 0x3ff] = nullptr;
            long tail = readTail;
            if (!items[readTail & 0x3ff]) {
                do {
                    if (readTail == readHead) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&readTail, tail + 1, tail) != tail) {
                        break;
                    }
                    tail = readTail;
                } while (!items[readTail & 0x3ff]);
            }
            return item;
        }
    }
}
}   // namespace f4m_1407ad000

// @f4 0x1407ad0c0
namespace f4m_1407ad0c0 {
// Does nothing (an empty override or callback).
void FUN_1407ad0c0()
{
}
}   // namespace f4m_1407ad0c0

// @f4 0x1407ad0d0
namespace f4m_1407ad0d0 {
bool FUN_141b6e600(void* a1, bool a2, uint32_t a3, void* a4);
void FUN_1407ac940(void* a1, void* a2, void* a3);

void FUN_1407ad0d0(void* a1, void* a2, bool a3, uint32_t a4, void* a5) {
    if (!FUN_141b6e600(a2, a3, a4, a5))
        FUN_1407ac940(a1, a2, a5);
}
}   // namespace f4m_1407ad0d0

// @f4 0x1407ad140
namespace f4m_1407ad140 {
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
bool FUN_1407ad140(LockedQueue* queue, QueueNode** out)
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
}   // namespace f4m_1407ad140

// @f4 0x1407ad470
namespace f4m_1407ad470 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1407ad470 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1407ad470 {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest_1407ad470* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_1407ad470** ppSlot;
    Entry_1407ad470* pEntry;
};

struct LightLock_1407ad470 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_1407ad470 {
    LightLock_1407ad470* pLock;
    explicit AutoLightLock_1407ad470(LightLock_1407ad470& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1407ad470() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct CArgs_1407ad470 {
    uint64_t data[2];
};

} // namespace BSResource

extern "C" {
void __fastcall FUN_1407ac220(void* streamer, BSResource::StreamRequest_1407ad470** appDeadHead);
BSResource::StreamRequest_1407ad470* __fastcall FUN_1407af220(void* streamer, const BSResource::Entry_1407ad470* entry);
BSResource::Entry_1407ad470* __fastcall FUN_1407ab9b0(void* streamer, BSResource::StreamRequest_1407ad470* req, BSResource::CArgs_1407ad470* dst);
BSResource::StreamRequest_1407ad470* __fastcall FUN_1407a9d20(BSResource::StreamRequest_1407ad470* node);
void __fastcall FUN_1407ae0d0(BSResource::StreamRequest_1407ad470* node);
void __fastcall FUN_1407adfc0(void* streamer, BSResource::StreamRequest_1407ad470*& arpDeadHead);
}



namespace BSResource {

struct Streamer_1407ad470 {
    uint8_t pad00[0x14400];
    LightLock_1407ad470 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1407ad470* pBestNode;
    StreamRequest_1407ad470* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_1407ad470* PopMatchingEntry(const Entry_1407ad470* apEntry, CArgs_1407ad470& arArgs);
};

// Pops a matching stream request for the given entry from the streamer queue.
// src: PC_PDB_2019 0x1407ad470
Entry_1407ad470* Streamer_1407ad470::PopMatchingEntry(const Entry_1407ad470* apEntry, CArgs_1407ad470& arArgs) {
    Entry_1407ad470* pResult = 0;
    StreamRequest_1407ad470* pDeadHead = 0;
    FUN_1407ac220(this, &pDeadHead);
    {
        AutoLightLock_1407ad470 guard(kLock);
        StreamRequest_1407ad470* pReq = FUN_1407af220(this, apEntry);
        if (pReq) {
            pResult = FUN_1407ab9b0(this, pReq, &arArgs);
            if (pReq == pBestNode) {
                pBestNode = FUN_1407a9d20(pReq);
            }
            FUN_1407ae0d0(pReq);
            StreamRequest_1407ad470** ppSlot = pReq->ppSlot;
            *ppSlot = pSentinel;
            StreamRequest_1407ad470* pOld = pDeadHead;
            pReq->ppSlot = 0;
            --uiActiveCount;
            pDeadHead = pReq;
            pReq->pNextDead = pOld;
        }
    }
    FUN_1407adfc0(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_1407ad470

// @f4 0x1407ad750
namespace f4m_1407ad750 {
struct TrackedTreeObj_1407ad750 {
    uint32_t fields0[3];
    uint32_t flags;
};

struct TaggedRBNode_1407ad750 {
    uint64_t fields0[2];
    TaggedRBNode_1407ad750* left;
    TaggedRBNode_1407ad750* right;
    uint64_t keyValue;
    uintptr_t parentAndColor;
    void** backPtr;
    TrackedTreeObj_1407ad750* obj;

    TaggedRBNode_1407ad750* GetParent() const {
        return reinterpret_cast<TaggedRBNode_1407ad750*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
};

struct RBTreeOwner_1407ad750 {
    uint8_t headerData[0x14490];
    TaggedRBNode_1407ad750* minNode;
    void* sentinel;
    uint32_t count;
};

extern void FUN_1407ae0d0(TaggedRBNode_1407ad750* node);

// src: reasoned name (prune expired RB-tree front entries onto free list)
TaggedRBNode_1407ad750* PruneExpiredTreeNodes_1407ad750(RBTreeOwner_1407ad750* owner, TaggedRBNode_1407ad750** freeList) {
    TaggedRBNode_1407ad750* cur = owner->minNode;
    while (cur != 0) {
        TrackedTreeObj_1407ad750* obj = cur->obj;
        if (obj != 0) {
            uint32_t st = obj->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        TaggedRBNode_1407ad750* child = cur;
        TaggedRBNode_1407ad750* next = 0;
        if (cur->right != 0) {
            next = cur->right;
            while (next->left != 0) {
                next = next->left;
            }
        } else {
            TaggedRBNode_1407ad750* parent = cur->GetParent();
            while (parent != 0 && next == 0) {
                if (parent->left == child) {
                    next = parent;
                } else {
                    child = parent;
                    parent = parent->GetParent();
                }
            }
        }
        if (cur == owner->minNode) {
            owner->minNode = next;
        }
        FUN_1407ae0d0(cur);
        *cur->backPtr = owner->sentinel;
        cur->backPtr = 0;
        --owner->count;
        cur->right = *freeList;
        *freeList = cur;
        cur = next;
    }
    return cur;
}
}   // namespace f4m_1407ad750

// @f4 0x1407adcc0
namespace f4m_1407adcc0 {
namespace BSResource {

struct Entry_1407adcc0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct BSFixedString_1407adcc0 {
    const char* pData;
};

struct MovePtr_1407adcc0 {
    void* p;
    MovePtr_1407adcc0() {}
    MovePtr_1407adcc0(MovePtr_1407adcc0& o) { void* t = o.p; o.p = 0; p = t; }
};

struct CArgs_1407adcc0 {
    uint64_t f0;
    uint32_t f8;
    uint32_t fC;
    MovePtr_1407adcc0 p10;
    MovePtr_1407adcc0 p18;
    MovePtr_1407adcc0 p20;
    BSFixedString_1407adcc0 str;
    CArgs_1407adcc0(CArgs_1407adcc0& o)
        : f0(o.f0), f8(o.f8), fC(o.fC), p10(o.p10), p18(o.p18), p20(o.p20)
    {
    }
};

} // namespace BSResource

extern "C" {
BSResource::BSFixedString_1407adcc0* FUN_141b41d40(BSResource::BSFixedString_1407adcc0* dst, const char* src);
BSResource::BSFixedString_1407adcc0* FUN_141b41d70(BSResource::BSFixedString_1407adcc0* dst, const BSResource::BSFixedString_1407adcc0* src);
void FUN_141b41e60(BSResource::BSFixedString_1407adcc0* str);
bool FUN_1407ae7c0(void* streamer, BSResource::Entry_1407adcc0* entry, uint32_t prio, const BSResource::CArgs_1407adcc0* args);
bool FUN_1407ad370(void* db, uint32_t prio, bool flag);
void FUN_1407ace30(void* db, BSResource::Entry_1407adcc0* entry, const BSResource::CArgs_1407adcc0* args, uint32_t flag);
void FUN_1407ab0e0(BSResource::CArgs_1407adcc0* args);
}

namespace BSResource {

struct EntryDBBase_1407adcc0 {
    uint8_t pad0[0x100];
    uint8_t kStreamer[8];

    uint32_t QueueToStreamer(const char* apPath, Entry_1407adcc0* apEntry, uint32_t auiPriority, CArgs_1407adcc0& arArgs);
};

// Queues a resource entry to the streamer or loads it synchronously if the streamer queue is full.
// src: PC_PDB_2019 0x1407adcc0
uint32_t EntryDBBase_1407adcc0::QueueToStreamer(const char* apPath, Entry_1407adcc0* apEntry, uint32_t auiPriority, CArgs_1407adcc0& arArgs) {
    BSFixedString_1407adcc0 tmp;
    BSFixedString_1407adcc0* pTmp = FUN_141b41d40(&tmp, apPath);

    CArgs_1407adcc0 local(arArgs);
    FUN_141b41d70(&local.str, pTmp);
    FUN_141b41e60(&tmp);

    uint32_t minPrio = auiPriority ? (auiPriority - 1) : 0;
    uint32_t res = 6;
    while (!FUN_1407ae7c0(kStreamer, apEntry, auiPriority, &local)) {
        if (!FUN_1407ad370(this, minPrio, true)) {
            FUN_1407ace30(this, apEntry, &local, 0);
            res = ((apEntry->uiState & 0x70000000u) != 0x30000000u) ? 1u : 0u;
            break;
        }
    }

    FUN_141b41e60(&local.str);
    FUN_1407ab0e0(&local);
    return res;
}

} // namespace BSResource
}   // namespace f4m_1407adcc0

// @f4 0x1407ade20
namespace f4m_1407ade20 {
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits, ...> >::FUN_1407ade20
// src: PC_PDB_2019
//
// Pushes an entry onto the release queue: the bucket is chosen from the current queue
// count, so the queue fills as a ring. Buckets are 24 bytes and the live count follows
// the array.

struct Entry;

extern "C" bool FUN_141b6e100(Entry *apEntry);
extern "C" void FUN_14010b3d0(void *apBucket, Entry *apEntry);

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[128];         // +0x0000
    unsigned int m_uiCount;             // +0x0c00
};

struct EntryDBBase
{
    char             m_pad00[0x14600];
    EntryBucketQueue ReleaseQueue;      // +0x14600

    void FUN_1407ade20(Entry *apEntry);
};

void EntryDBBase::FUN_1407ade20(Entry *apEntry)
{
    if (!FUN_141b6e100(apEntry))
        return;

    EntryBucketQueue &queue = ReleaseQueue;

    unsigned int a[1];
    a[0] = queue.m_uiCount + 127;

    Bucket *bucket = &queue.m_Buckets[a[0] & 127];
    FUN_14010b3d0(bucket, apEntry);
}
}   // namespace f4m_1407ade20

// @f4 0x1407ade90
namespace f4m_1407ade90 {
struct EntryNode_1407ade90 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_1407ade90* apEntry);
extern "C" void FUN_14010b3d0(void* apQueue, EntryNode_1407ade90* apEntry);

struct QueueSlot_1407ade90 {
    EntryNode_1407ade90* pHead;
    EntryNode_1407ade90** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1407ade90* apEntry) {
        FUN_14010b3d0(this, apEntry);
    }
};

struct BucketQueue_1407ade90 {
    QueueSlot_1407ade90 Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1407ade90* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_1407ade90 {
    uint64_t aHeader[10464];
    BucketQueue_1407ade90 ReleaseQueue;
};

extern "C" EntryDBMgr_1407ade90* DAT_145a077c8;

// src: PC_PDB_2019 0x1407ade90
void ReleaseHandle_1407ade90(EntryNode_1407ade90* apEntry) {
    if (apEntry) {
        EntryDBMgr_1407ade90* db = DAT_145a077c8;
        if (FUN_141b6e100(apEntry)) {
            db->ReleaseQueue.Push(apEntry);
        }
    }
}
}   // namespace f4m_1407ade90
