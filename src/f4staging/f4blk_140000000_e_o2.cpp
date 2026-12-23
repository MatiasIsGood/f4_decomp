// src/f4staging/f4blk_140000000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>

// @f4 0x14000e120
namespace f4m_14000e120 {
class NiNode;
template <class T> class NiPointer {};
namespace BSModelDB { struct DBTraits {}; }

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
            NiPointer<NiNode>,
            BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSModelDB::DBTraits> >,
    4096> Traits_14000e120;

extern "C" const Traits_14000e120::StreamRequest DAT_1436cb580;

template <>
inline Traits_14000e120::StreamRequestKey Traits_14000e120::RBTNodeAccess::GetKey(const Traits_14000e120::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&DAT_1436cb580);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x14000e120
template <>
void BSTIntrusiveRBTree<
    Traits_14000e120::StreamRequest,
    Traits_14000e120::StreamRequestKey,
    Traits_14000e120::RBTNodeAccess>::Insert(
    Traits_14000e120::StreamRequest*& arpTreeRoot,
    Traits_14000e120::StreamRequest* apInsertNode,
    Traits_14000e120::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits_14000e120::StreamRequest* pparent;
    Traits_14000e120::StreamRequest* pcurrent = arpTreeRoot;
    const Traits_14000e120::StreamRequestKey& insertKey = Traits_14000e120::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits_14000e120::StreamRequestKey& curKey = Traits_14000e120::RBTNodeAccess::GetKey(pcurrent);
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
        Traits_14000e120::StreamRequest* cur = apInsertNode;
        Traits_14000e120::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits_14000e120::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits_14000e120::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits_14000e120::StreamRequest* grandParent = Traits_14000e120::RBTNodeAccess::GetParent(par);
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
}   // namespace f4m_14000e120

// @f4 0x14000e4d0
namespace f4m_14000e4d0 {
struct QueueE4 {
    void* slots[0x2000];
    volatile long head;
    uint8_t pad0[0x7c];
    volatile long c;
    uint8_t pad1[0x7c];
    volatile long tail;
};

void* FUN_14000e4d0(QueueE4* self)
{
    long pos = self->head;
    while (pos != self->tail) {
        if (_InterlockedCompareExchange(&self->head, pos + 1, pos) == pos)
            goto got;
        pos = self->head;
    }
    return nullptr;

got:
    void* result = self->slots[(uint32_t)pos & 0x1fff];
    self->slots[(uint32_t)pos & 0x1fff] = nullptr;

    long cc = self->c;
    if (self->slots[(uint32_t)self->c & 0x1fff] == nullptr) {
        for (;;) {
            if (self->c == self->head)
                break;
            if (_InterlockedCompareExchange(&self->c, cc + 1, cc) != cc)
                break;
            cc = self->c;
            if (self->slots[(uint32_t)self->c & 0x1fff] == nullptr)
                continue;
            break;
        }
    }
    return result;
}
}   // namespace f4m_14000e4d0

// @f4 0x14000e590
namespace f4m_14000e590 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_14000e590 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_14000e590 {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest_14000e590* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_14000e590** ppSlot;
    Entry_14000e590* pEntry;
};

struct LightLock_14000e590 {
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

struct AutoLightLock_14000e590 {
    LightLock_14000e590* pLock;
    explicit AutoLightLock_14000e590(LightLock_14000e590& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_14000e590() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct CArgs_14000e590 {
    uint64_t data[3];
};

} // namespace BSResource

extern "C" {
void __fastcall FUN_14000dd90(void* streamer, BSResource::StreamRequest_14000e590** appDeadHead);
BSResource::StreamRequest_14000e590* __fastcall FUN_14000f250(void* streamer, const BSResource::Entry_14000e590* entry);
void __fastcall FUN_14000d8c0(BSResource::CArgs_14000e590* dst, const BSResource::CArgs_14000e590* src);
BSResource::StreamRequest_14000e590* __fastcall FUN_14000cc80(BSResource::StreamRequest_14000e590* node);
void __fastcall FUN_14000ecd0(BSResource::StreamRequest_14000e590* node);
void __fastcall FUN_14000ebd0(void* streamer, BSResource::StreamRequest_14000e590*& arpDeadHead);
}



namespace BSResource {

struct Streamer_14000e590 {
    uint8_t pad00[0x10000];
    StreamRequest_14000e590 aRequests[1];
    uint8_t padMid[0x603c0];
    CArgs_14000e590 aArgs[4096];
    LightLock_14000e590 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_14000e590* pBestNode;
    StreamRequest_14000e590* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_14000e590* PopMatchingEntry(const Entry_14000e590* apEntry, CArgs_14000e590& arArgs);
};

// Pops a matching stream request for the given entry from the streamer queue.
// src: PC_PDB_2019 0x14000e590
Entry_14000e590* Streamer_14000e590::PopMatchingEntry(const Entry_14000e590* apEntry, CArgs_14000e590& arArgs) {
    Entry_14000e590* pResult = 0;
    StreamRequest_14000e590* pDeadHead = 0;
    FUN_14000dd90(this, &pDeadHead);
    {
        AutoLightLock_14000e590 guard(kLock);
        StreamRequest_14000e590* pReq = FUN_14000f250(this, apEntry);
        if (pReq) {
            pResult = pReq->pEntry;
            FUN_14000d8c0(&arArgs, &aArgs[static_cast<uint32_t>(pReq - aRequests)]);
            pReq->pEntry = 0;
            if (pReq == pBestNode) {
                pBestNode = FUN_14000cc80(pReq);
            }
            FUN_14000ecd0(pReq);
            StreamRequest_14000e590** ppSlot = pReq->ppSlot;
            *ppSlot = pSentinel;
            StreamRequest_14000e590* pOld = pDeadHead;
            pReq->ppSlot = 0;
            --uiActiveCount;
            pDeadHead = pReq;
            pReq->pNextDead = pOld;
        }
    }
    FUN_14000ebd0(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_14000e590

// @f4 0x14000e6f0
namespace f4m_14000e6f0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode_14000e6f0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode_14000e6f0* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue_14000e6f0 {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode_14000e6f0* head;         // +0x08
    LinkNode_14000e6f0** tail;        // +0x10 slot the next node is linked into
};

void FUN_14000e6f0(LinkQueue_14000e6f0* queue, LinkNode_14000e6f0* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace f4m_14000e6f0

// @f4 0x14000e820
namespace f4m_14000e820 {
extern uint32_t DAT_1458cd0c8;
extern char DAT_1458cd0a8;
extern char DAT_142b51850;
void FUN_1424a4830(void*);
void FUN_142936bcc(void*);
char* FUN_14000e820()
{
    char* p = &DAT_1458cd0a8;
    uint32_t v = DAT_1458cd0c8;
    if (!(v & 1)) {
        DAT_1458cd0c8 = v | 1;
        FUN_1424a4830(p);
        FUN_142936bcc(&DAT_142b51850);
    }
    return p;
}
}   // namespace f4m_14000e820

// @f4 0x14000ea20
namespace f4m_14000ea20 {
extern int DAT_1438cce00;
extern void* DAT_1438cc980;
void FUN_14249c4f0(void*);
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_14000ea20(long* rc)
{
    if (!rc) return;
    if (_InterlockedDecrement(rc) == 0) {
        FUN_14249c4f0(rc);
        if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, rc, 0);
    }
}
}   // namespace f4m_14000ea20

// @f4 0x14000ea70
namespace f4m_14000ea70 {
// BSResource::EntryDBBase<...>::FUN_14000ea70
// src: PC_PDB_2019
//
// Pushes an entry onto the release queue: the bucket is chosen from the current queue
// count, so the queue fills as a ring. Buckets are 24 bytes and the live count follows
// the array.

struct Entry;

extern "C" bool FUN_141b6e100(Entry *apEntry);
extern "C" void FUN_14000e6f0(void *apBucket, Entry *apEntry);

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[512];         // +0x0000
    unsigned int m_uiCount;             // +0x3000
};

struct EntryDBBase
{
    char             m_pad00[0x88600];
    EntryBucketQueue ReleaseQueue;      // +0x88600

    void FUN_14000ea70(Entry *apEntry);
};

void EntryDBBase::FUN_14000ea70(Entry *apEntry)
{
    if (!FUN_141b6e100(apEntry))
        return;

    EntryBucketQueue &queue = ReleaseQueue;

    unsigned int a[1];
    a[0] = queue.m_uiCount + 511;

    Bucket *bucket = &queue.m_Buckets[a[0] & 511];
    FUN_14000e6f0(bucket, apEntry);
}
}   // namespace f4m_14000ea70

// @f4 0x14000eac0
namespace f4m_14000eac0 {
class NiNode;
template <class T> class NiPointer {
public:
    T* m_pObject;
};

namespace BSModelDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase {
        uint64_t unk0;
        uint64_t unk8;
        uint64_t unk10;
    };

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    template <class T, class A> class Entry : public EntryBase {
    public:
        Entry* pNext;
        T Data;
        uint32_t UserFlags;
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType {
    public:
        static void Release(T* apEntry);
    };
}

typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs> ModelEntry;

namespace BSResource {
    template <> class EntryDB<BSModelDB::DBTraits> {
    public:
        uint8_t unk000[0x88700];
        EntryQueue<ModelEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BSModelDB::DBTraits>* DAT_1458cd0a0;

// src: PC_PDB_2019 0x14000eac0
template <>
void BSResource::RHandleType<ModelEntry, BSResource::EntryDB<BSModelDB::DBTraits> >::Release(ModelEntry* apEntry) {
    if (apEntry) {
        BSResource::EntryDB<BSModelDB::DBTraits>* pDB = DAT_1458cd0a0;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(apEntry)) {
            // The ring slot before the current one; kept as add/and like the shipped code.
            const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
            pDB->aQueues[ruiPrev & 511].Push(apEntry);
        }
    }
}
}   // namespace f4m_14000eac0

// @f4 0x14000eb20
namespace f4m_14000eb20 {
// addr: 0x14000eb20
// src: PC_PDB_2019 0x14000eb20
// src: public symbol name, PC_PDB_2019 0x14000eb20

// BSFixedString
struct BSFixedString_14000eb20
{
    const char* pData;

    ~BSFixedString_14000eb20() { FUN_141b41e60(); }

    // release
    void FUN_141b41e60() throw();
};

// BSResource::EntryBase
struct EntryBase_14000eb20;

// BSResource::EntryDBBaseUtil::ReleaseEntryAction
bool FUN_141b6e100(EntryBase_14000eb20* apEntry) throw();

// BSResource::EntryQueue
struct EntryQueue_14000eb20
{
    EntryBase_14000eb20* pHead;
    EntryBase_14000eb20* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    // Push
    void FUN_14000e6f0(EntryBase_14000eb20* apEntry) throw();
};

// BSResource::EntryDB for model entries
struct EntryDB_14000eb20
{
    uint8_t pad00000[0x88700];
    EntryQueue_14000eb20 queues[512];
    uint32_t uiQueueIndex;
};

extern EntryDB_14000eb20* DAT_1458cd0a0;

// BSResource::RHandleType
struct RHandle_14000eb20
{
    EntryBase_14000eb20* pEntry;

    RHandle_14000eb20(EntryBase_14000eb20* apEntry) : pEntry(apEntry) {}

    ~RHandle_14000eb20()
    {
        EntryBase_14000eb20* pOld = pEntry;
        if (pOld)
        {
            EntryDB_14000eb20* pDB = DAT_1458cd0a0;
            if (FUN_141b6e100(pOld))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 511;
                uint64_t uiSlot = uiPrev ^ (uiPrev & ~511u);
                ((EntryQueue_14000eb20*)&((void**)pDB->queues)[uiSlot + uiSlot * 2])->FUN_14000e6f0(pOld);
            }
        }
    }
};

// BSResource::EntryDBTraits::CArgs
struct CArgs_14000eb20
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
    BSFixedString_14000eb20 name;
};

// BSResource::StreamerTraits::StreamRequest
struct StreamRequest_14000eb20
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
    uint8_t pad10[0x28];
    EntryBase_14000eb20* pEntry;
};

// BSTLocklessQueue::PtrMultiProdCons
struct PtrMultiProdCons_14000eb20
{
    StreamRequest_14000eb20* cells[0x2000];
    uint8_t areas[0x200];

    // Add
    void FUN_14000dc20(StreamRequest_14000eb20* apObject) throw();
};

// resource streamer with 4096 request slots
struct Streamer_14000eb20
{
    StreamRequest_14000eb20* pTable[0x2000];
    StreamRequest_14000eb20 objects[0x1000];
    PtrMultiProdCons_14000eb20 freeList;
    PtrMultiProdCons_14000eb20 queue;
    CArgs_14000eb20 cargs[0x1000];

    // ReleaseRequest
    void FUN_14000eb20(StreamRequest_14000eb20* apReq);
};

void Streamer_14000eb20::FUN_14000eb20(StreamRequest_14000eb20* apReq)
{
    RHandle_14000eb20 kHandle(apReq->pEntry);
    apReq->pEntry = 0;

    cargs[static_cast<uint32_t>(apReq - objects)].~CArgs_14000eb20();

    queue.FUN_14000dc20(apReq);
}
}   // namespace f4m_14000eb20

// @f4 0x14000ecd0
namespace f4m_14000ecd0 {
struct _14000ecd0_Node;
extern "C" bool FUN_14000ccf0(_14000ecd0_Node** root, _14000ecd0_Node** fixNode, _14000ecd0_Node** fixParent);
extern "C" bool FUN_14000ce30(_14000ecd0_Node** root, _14000ecd0_Node** fixNode, _14000ecd0_Node** fixParent);

struct _14000ecd0_Node {
    uint8_t pad_0[0x10];
    _14000ecd0_Node* left;
    _14000ecd0_Node* right;
    _14000ecd0_Node** root;
    uintptr_t parentColor;
};

// Unlinks and rebalances a red-black tree node.
// src: reasoned name
void UnlinkRBNode_14000ecd0(_14000ecd0_Node* z) {
    bool isBlack = (z->parentColor & 1) != 0;
    _14000ecd0_Node** rootPtr = z->root;
    _14000ecd0_Node* leftNode = z->left;
    _14000ecd0_Node* y = z;
    _14000ecd0_Node* fixNode;
    _14000ecd0_Node* fixParent;
    _14000ecd0_Node* fn;
    _14000ecd0_Node* fp;
    _14000ecd0_Node* nRight;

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
        fp = (_14000ecd0_Node*)(z->parentColor & ~(uintptr_t)1);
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
            fp = (_14000ecd0_Node*)(y->parentColor & ~(uintptr_t)1);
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
        _14000ecd0_Node* zParent = (_14000ecd0_Node*)(z->parentColor & ~(uintptr_t)1);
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
                ? FUN_14000ccf0(rootPtr, &fixNode, &fixParent)
                : FUN_14000ce30(rootPtr, &fixNode, &fixParent)) {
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
}   // namespace f4m_14000ecd0

// @f4 0x14000eea0
namespace f4m_14000eea0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_14000eea0 {
    uint32_t pad00[3];
    volatile uint32_t uiState;
};

inline bool IsPending_14000eea0(const Entry_14000eea0* e) {
    if (!e) {
        return false;
    }
    uint32_t s = e->uiState & 0x70000000;
    return s != 0x30000000 && s != 0x40000000 && s != 0x50000000;
}

struct StreamRequest_14000eea0 {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest_14000eea0* pNextDead;
    uint8_t pad20[0x18];
    Entry_14000eea0* pEntry;
};

struct LightLock_14000eea0 {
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

struct AutoLightLock_14000eea0 {
    LightLock_14000eea0* pLock;
    explicit AutoLightLock_14000eea0(LightLock_14000eea0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_14000eea0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern "C" {
BSResource::StreamRequest_14000eea0* __fastcall FUN_14000f250(void* streamer, const BSResource::Entry_14000eea0* entry);
BSResource::StreamRequest_14000eea0* __fastcall FUN_14000cc80(BSResource::StreamRequest_14000eea0* node);
void __fastcall FUN_14000ecd0(BSResource::StreamRequest_14000eea0* node);
void __fastcall FUN_14000f080(void* streamer, BSResource::StreamRequest_14000eea0* req);
BSResource::StreamRequest_14000eea0* __fastcall FUN_14000e4d0(void* queue);
void __fastcall FUN_14000f2d0(void* streamer, BSResource::StreamRequest_14000eea0* req);
void __fastcall FUN_14000ebd0(void* streamer, BSResource::StreamRequest_14000eea0*& deadHead);
}

namespace BSResource {

struct Streamer_14000eea0 {
    uint8_t pad0[0x50000];
    uint8_t kQueue[0x38400];
    LightLock_14000eea0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_14000eea0* pCurrent;

    void RescheduleEntry(Entry_14000eea0* apEntry, uint32_t auiPriority);
};

// Reschedules a queued or active stream request to a higher priority.
// src: PC_PDB_2019 0x14000eea0
void Streamer_14000eea0::RescheduleEntry(Entry_14000eea0* apEntry, uint32_t auiPriority) {
    if (!apEntry) {
        return;
    }
    uint32_t state = apEntry->uiState & 0x70000000;
    if (state == 0x30000000 || state == 0x40000000 || state == 0x50000000) {
        return;
    }

    StreamRequest_14000eea0* pDeadHead = 0;
    {
        AutoLightLock_14000eea0 guard(kLock);
        StreamRequest_14000eea0* pReq = FUN_14000f250(this, apEntry);
        if (pReq) {
            if (static_cast<uint32_t>(pReq->uiKey >> 32) > auiPriority) {
                if (pReq == pCurrent) {
                    pCurrent = FUN_14000cc80(pReq);
                }
                FUN_14000ecd0(pReq);
                pReq->uiKey = (static_cast<uint64_t>(auiPriority) << 32) | static_cast<uint32_t>(pReq->uiKey);
                FUN_14000f080(this, pReq);
            }
        } else {
            for (StreamRequest_14000eea0* pQReq = FUN_14000e4d0(kQueue); pQReq != 0; pQReq = FUN_14000e4d0(kQueue)) {
                _mm_mfence();
                if (IsPending_14000eea0(pQReq->pEntry)) {
                    if (pQReq->pEntry == apEntry) {
                        pQReq->uiKey = (pQReq->uiKey & 0xFFFFFFFFULL) | (static_cast<uint64_t>(auiPriority) << 32);
                    }
                    FUN_14000f080(this, pQReq);
                    FUN_14000f2d0(this, pQReq);
                    continue;
                }
                StreamRequest_14000eea0* pOld = pDeadHead;
                pDeadHead = pQReq;
                pQReq->pNextDead = pOld;
            }
        }
    }
    FUN_14000ebd0(this, pDeadHead);
}

} // namespace BSResource
}   // namespace f4m_14000eea0
