// src/f4staging/f4blk_1407b0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x1407bf1b0
namespace f4m_1407bf1b0 {
// The data a node refers to; the class is not identified yet.
struct Unknown1407bf1b0Data {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t flags;
};

// A node of a tree whose parent link keeps a flag in its low bit; the class is not identified yet.
struct Unknown1407bf1b0Node {
    uint64_t unk00;
    uint64_t unk08;
    Unknown1407bf1b0Node* left;
    Unknown1407bf1b0Node* right;
    uint64_t unk20;
    uintptr_t parentAndFlag;
    void** slot;
    Unknown1407bf1b0Data* data;

    Unknown1407bf1b0Node* GetParent() const { return reinterpret_cast<Unknown1407bf1b0Node*>(parentAndFlag & ~static_cast<uintptr_t>(1)); }

    bool InUse() const
    {
        if (data) {
            switch (data->flags & 0x70000000) {
            case 0x30000000:
            case 0x40000000:
            case 0x50000000:
                break;
            default:
                return true;
            }
        }
        return false;
    }

    Unknown1407bf1b0Node* GetNext() const
    {
        const Unknown1407bf1b0Node* child = this;
        Unknown1407bf1b0Node* next = nullptr;
        if (right) {
            next = right;
            while (next->left) {
                next = next->left;
            }
        } else {
            Unknown1407bf1b0Node* parent = GetParent();
            while (parent) {
                if (next) {
                    break;
                }
                if (parent->left == child) {
                    next = parent;
                } else {
                    child = parent;
                    parent = parent->GetParent();
                }
            }
        }
        return next;
    }
};

void FUN_1407bf920(Unknown1407bf1b0Node* node);

// 0x100 bytes of fields not identified yet.
struct Unknown1407bf1b0Block100 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
};

// 0x1000 bytes of fields not identified yet.
struct Unknown1407bf1b0Block1000 {
    Unknown1407bf1b0Block100 unk000;
    Unknown1407bf1b0Block100 unk100;
    Unknown1407bf1b0Block100 unk200;
    Unknown1407bf1b0Block100 unk300;
    Unknown1407bf1b0Block100 unk400;
    Unknown1407bf1b0Block100 unk500;
    Unknown1407bf1b0Block100 unk600;
    Unknown1407bf1b0Block100 unk700;
    Unknown1407bf1b0Block100 unk800;
    Unknown1407bf1b0Block100 unk900;
    Unknown1407bf1b0Block100 unka00;
    Unknown1407bf1b0Block100 unkb00;
    Unknown1407bf1b0Block100 unkc00;
    Unknown1407bf1b0Block100 unkd00;
    Unknown1407bf1b0Block100 unke00;
    Unknown1407bf1b0Block100 unkf00;
};

// The owner of the tree; the class is not identified yet.
class Unknown1407bf1b0 {
public:
    Unknown1407bf1b0Node* FUN_1407bf1b0(Unknown1407bf1b0Node** freeList);

    Unknown1407bf1b0Block1000 unk00000;
    Unknown1407bf1b0Block1000 unk01000;
    Unknown1407bf1b0Block1000 unk02000;
    Unknown1407bf1b0Block1000 unk03000;
    Unknown1407bf1b0Block1000 unk04000;
    Unknown1407bf1b0Block1000 unk05000;
    Unknown1407bf1b0Block1000 unk06000;
    Unknown1407bf1b0Block1000 unk07000;
    Unknown1407bf1b0Block1000 unk08000;
    Unknown1407bf1b0Block1000 unk09000;
    Unknown1407bf1b0Block1000 unk0a000;
    Unknown1407bf1b0Block1000 unk0b000;
    Unknown1407bf1b0Block1000 unk0c000;
    Unknown1407bf1b0Block1000 unk0d000;
    Unknown1407bf1b0Block1000 unk0e000;
    Unknown1407bf1b0Block1000 unk0f000;
    Unknown1407bf1b0Block1000 unk10000;
    Unknown1407bf1b0Block1000 unk11000;
    Unknown1407bf1b0Block1000 unk12000;
    Unknown1407bf1b0Block100 unk13000;
    Unknown1407bf1b0Block100 unk13100;
    Unknown1407bf1b0Block100 unk13200;
    Unknown1407bf1b0Block100 unk13300;
    uint64_t unk13400;
    uint64_t unk13408;
    uint64_t unk13410;
    uint64_t unk13418;
    uint64_t unk13420;
    uint64_t unk13428;
    uint64_t unk13430;
    uint64_t unk13438;
    uint64_t unk13440;
    uint64_t unk13448;
    uint64_t unk13450;
    uint64_t unk13458;
    uint64_t unk13460;
    uint64_t unk13468;
    uint64_t unk13470;
    uint64_t unk13478;
    uint64_t unk13480;
    uint64_t unk13488;
    Unknown1407bf1b0Node* first;
    void* freeSlot;
    uint32_t count;
};

// Releases nodes from the front of the tree until one whose data is still in use; returns that node.
Unknown1407bf1b0Node* Unknown1407bf1b0::FUN_1407bf1b0(Unknown1407bf1b0Node** freeList)
{
    Unknown1407bf1b0Node* node = first;
    if (node) {
        do {
            if (node->InUse()) {
                break;
            }
            Unknown1407bf1b0Node* next = node->GetNext();
            if (node == first) {
                first = next;
            }
            FUN_1407bf920(node);
            *node->slot = freeSlot;
            node->slot = nullptr;
            --count;
            node->right = *freeList;
            *freeList = node;
            node = next;
        } while (node);
    }
    return node;
}
}   // namespace f4m_1407bf1b0

// @f4 0x1407bf530
namespace f4m_1407bf530 {
namespace BSResource {

struct Entry_1407bf530 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct BSFixedString_1407bf530 {
    const char* pData;
};

struct MovePtr_1407bf530 {
    void* p;
    MovePtr_1407bf530() {}
    MovePtr_1407bf530(MovePtr_1407bf530& o) : p(o.p) { o.p = 0; }
};

struct CArgs_1407bf530 {
    uint64_t f0;
    uint32_t f8;
    uint32_t fC;
    MovePtr_1407bf530 p10;
    MovePtr_1407bf530 p18;
    BSFixedString_1407bf530 str;
    CArgs_1407bf530(CArgs_1407bf530& o)
        : f0(o.f0), f8(o.f8), fC(o.fC), p10(o.p10), p18(o.p18)
    {
    }
};

} // namespace BSResource

extern "C" {
BSResource::BSFixedString_1407bf530* FUN_141b41d40(BSResource::BSFixedString_1407bf530* dst, const char* src);
BSResource::BSFixedString_1407bf530* FUN_141b41d70(BSResource::BSFixedString_1407bf530* dst, const BSResource::BSFixedString_1407bf530* src);
void FUN_141b41e60(BSResource::BSFixedString_1407bf530* str);
bool FUN_1407c0010(void* streamer, BSResource::Entry_1407bf530* entry, uint32_t prio, const BSResource::CArgs_1407bf530* args);
bool FUN_1407bedd0(void* db, uint32_t prio, bool flag);
void FUN_1407be8c0(void* db, BSResource::Entry_1407bf530* entry, const BSResource::CArgs_1407bf530* args, uint32_t flag);
void FUN_1407bcc70(BSResource::CArgs_1407bf530* args);
}

namespace BSResource {

struct EntryDBBase_1407bf530 {
    uint8_t pad0[0x100];
    uint8_t kStreamer[8];

    uint32_t QueueToStreamer(const char* apPath, Entry_1407bf530* apEntry, uint32_t auiPriority, CArgs_1407bf530& arArgs);
};

// Queues a resource entry to the streamer or loads it synchronously if the streamer queue is full.
// src: PC_PDB_2019 0x1407bf530
uint32_t EntryDBBase_1407bf530::QueueToStreamer(const char* apPath, Entry_1407bf530* apEntry, uint32_t auiPriority, CArgs_1407bf530& arArgs) {
    BSFixedString_1407bf530 tmp;
    BSFixedString_1407bf530* pTmp = FUN_141b41d40(&tmp, apPath);

    CArgs_1407bf530 local(arArgs);
    FUN_141b41d70(&local.str, pTmp);
    FUN_141b41e60(&tmp);

    uint32_t minPrio = auiPriority ? (auiPriority - 1) : 0;
    uint32_t res = 6;
    while (!FUN_1407c0010(kStreamer, apEntry, auiPriority, &local)) {
        if (!FUN_1407bedd0(this, minPrio, true)) {
            FUN_1407be8c0(this, apEntry, &local, 0);
            res = ((apEntry->uiState & 0x70000000u) != 0x30000000u) ? 1u : 0u;
            break;
        }
    }

    FUN_141b41e60(&local.str);
    FUN_1407bcc70(&local);
    return res;
}

} // namespace BSResource
}   // namespace f4m_1407bf530

// @f4 0x1407bf670
namespace f4m_1407bf670 {
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits, ...> >::FUN_1407bf670
// src: PC_PDB_2019
//
// Pushes an entry onto the release queue: the bucket is chosen from the current queue
// count, so the queue fills as a ring. Buckets are 24 bytes and the live count follows
// the array.

struct Entry;

extern "C" bool FUN_141b6e100(Entry *apEntry);
extern "C" void FUN_14010b510(void *apBucket, Entry *apEntry);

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
    char             m_pad00[0x13600];
    EntryBucketQueue ReleaseQueue;      // +0x13600

    void FUN_1407bf670(Entry *apEntry);
};

void EntryDBBase::FUN_1407bf670(Entry *apEntry)
{
    if (!FUN_141b6e100(apEntry))
        return;

    EntryBucketQueue &queue = ReleaseQueue;

    unsigned int a[1];
    a[0] = queue.m_uiCount + 127;

    Bucket *bucket = &queue.m_Buckets[a[0] & 127];
    FUN_14010b510(bucket, apEntry);
}
}   // namespace f4m_1407bf670

// @f4 0x1407bf6e0
namespace f4m_1407bf6e0 {
struct Entry; // src: PDB 1.10.155

struct EntryQueue { // src: PDB 1.10.155
    BSSpinLock Lock;
    unsigned int uiPad08;
    unsigned int uiPad0C;
    Entry* pWrite;
};

struct ReleaseQueue { // src: PDB 1.10.155
    EntryQueue Buckets[128];
    volatile unsigned int uiStep;
};

struct EntryDB { // src: PDB 1.10.155
    char pad[0x13700];
    ReleaseQueue ReleaseQueue;
};

extern EntryDB* DAT_145a40070;

extern "C" char FUN_141b6e100(Entry* apEntry); // src: PDB 1.10.155 (ReleaseEntryAction)
extern "C" void FUN_14010b510(EntryQueue* apBucket, Entry* apEntry); // src: PDB 1.10.155 (Push)

void FUN_1407bf6e0(Entry* apEntry) // src: PDB 1.10.155 (RHandleType::Release)
{
    if (apEntry != nullptr)
    {
        EntryDB* pEntryDB = DAT_145a40070;
        if (FUN_141b6e100(apEntry))
        {
            unsigned int uiIndex = pEntryDB->ReleaseQueue.uiStep + 127;
            uiIndex &= 0x7F;
            FUN_14010b510(&pEntryDB->ReleaseQueue.Buckets[uiIndex], apEntry);
        }
    }
}
}   // namespace f4m_1407bf6e0

// @f4 0x1407bf750
namespace f4m_1407bf750 {
class BGSTerrainChunk;

class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

namespace BGSBtrDB {
    struct DBTraits {
        struct ArgsType {
            ~ArgsType();
            uint64_t unk00, unk08, unk10, unk18;
        };
    };
}

namespace BSResource {
    struct EntryBase {};

    template <class T>
    class EntryDB;

    template <class Traits, class DB>
    struct EntryDBTraits {
        struct CArgs {};
    };

    template <class Data, class Args>
    class Entry : public EntryBase {};

    template <class EntryT>
    class EntryQueue {
    public:
        uint64_t unk00, unk08, unk10;
        void Push(EntryT* apEntry);
    };

    class EntryDBBaseUtil {
    public:
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    typedef Entry<BGSTerrainChunk*, EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> >::CArgs> MyEntry;

    template <>
    class EntryDB<BGSBtrDB::DBTraits> {
    public:
        uint64_t pad00[0x13700 / 8];
        EntryQueue<MyEntry> buckets[128];
        uint32_t uiWriteBucket;
    };

    template <class EntryT, class DB>
    class RHandleType;
}

extern BSResource::EntryDB<BGSBtrDB::DBTraits>* DAT_145a40070;

namespace BSResource {
    template <class EntryT, class DB>
    class RHandleType {
    public:
        EntryT* pEntry;
        void Release() {
            if (pEntry) {
                DB* db = DAT_145a40070;
                if (EntryDBBaseUtil::ReleaseEntryAction(pEntry)) {
                    uint32_t idx = db->uiWriteBucket + 0x7fu;
                    const uint32_t* pIdx = &idx;
                    db->buckets[*pIdx & 0x7fu].Push(pEntry);
                }
            }
        }
    };

    template <class HandleT, unsigned int COUNT>
    struct StreamerTraits {
        struct StreamRequest {
            uint64_t pad00[0x38 / 8];
            HandleT kHandle;
        };
    };
}

namespace BSTLocklessQueue {
    template <class T, unsigned int SIZE, unsigned int ALIGN>
    class PtrMultiProdCons {
    public:
        void Add(T* apItem);
    };
}

namespace BSResource {
    struct SlotInfo {
        BGSBtrDB::DBTraits::ArgsType kArgs;
        BSFixedString kName;
    };

    template <class HandleT, unsigned int COUNT>
    class Streamer {
    public:
        uint64_t pad00[0x2000 / 8];
        typename StreamerTraits<HandleT, COUNT>::StreamRequest kRequests[648];
        BSTLocklessQueue::PtrMultiProdCons<typename StreamerTraits<HandleT, COUNT>::StreamRequest, 1024, 0> kFreeRequests;
        uint8_t padC208[0x21F8];
        SlotInfo kInfos[648];

    private:
        void ReleaseRequest(typename StreamerTraits<HandleT, COUNT>::StreamRequest* apReq);
    };
}

typedef BSResource::RHandleType<BSResource::MyEntry, BSResource::EntryDB<BGSBtrDB::DBTraits> > MyHandle;

// src: PC_PDB_2019 0x1407bf750
template <>
void BSResource::Streamer<MyHandle, 512>::ReleaseRequest(BSResource::StreamerTraits<MyHandle, 512>::StreamRequest* apReq) {
    MyHandle kHandle = apReq->kHandle;
    apReq->kHandle.pEntry = 0;
    uint32_t uiIndex = static_cast<uint32_t>(apReq - kRequests);
    SlotInfo& rInfo = kInfos[uiIndex];
    rInfo.kName.~BSFixedString();
    rInfo.kArgs.~ArgsType();
    kFreeRequests.Add(apReq);
    kHandle.Release();
}
}   // namespace f4m_1407bf750

// @f4 0x1407bf920
namespace f4m_1407bf920 {
struct TaggedRBNode_1407bf920 {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode_1407bf920* left;
    TaggedRBNode_1407bf920* right;
    TaggedRBNode_1407bf920** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode_1407bf920* GetParent() const {
        return reinterpret_cast<TaggedRBNode_1407bf920*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_1407bf920* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool FUN_1407bbac0(TaggedRBNode_1407bf920** rootPtr, TaggedRBNode_1407bf920*& x, TaggedRBNode_1407bf920*& xParent);
extern bool FUN_1407bbc00(TaggedRBNode_1407bf920** rootPtr, TaggedRBNode_1407bf920*& x, TaggedRBNode_1407bf920*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_1407bf920(TaggedRBNode_1407bf920* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_1407bf920** rootPtr = node->rootPtr;
    TaggedRBNode_1407bf920* x;
    TaggedRBNode_1407bf920* xParent;
    TaggedRBNode_1407bf920* y = node;
    TaggedRBNode_1407bf920* cx;
    TaggedRBNode_1407bf920* cp;

    TaggedRBNode_1407bf920* left = node->left;
    TaggedRBNode_1407bf920* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode_1407bf920* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = FUN_1407bbac0(rootPtr, x, xParent);
            } else {
                done = FUN_1407bbc00(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace f4m_1407bf920

// @f4 0x1407bfac0
namespace f4m_1407bfac0 {
// One 1 KB block of the list; the link follows the payload.
struct ListBlock
{
    uint8_t payload[0x400];
    ListBlock* next;  // 0x400
};

// Singly linked list of blocks with a free list for reuse.
struct BlockList
{
    void* vtable;
    ListBlock* head;        // 0x08
    ListBlock** tailLink;   // 0x10
    ListBlock* tail;        // 0x18
    ListBlock* freeBlocks;  // 0x20
    ListBlock* readBlock;   // 0x28
    ListBlock* writeBlock;  // 0x30
};

void FUN_141b138c0(BlockList* list, ListBlock* block);

// Removes the first block; it is either released or kept on the free list.
void FUN_1407bfac0(BlockList* list, bool release)
{
    ListBlock* block = list->head;
    ListBlock* next = block->next;
    if (block == list->tail)
    {
        list->tailLink = &list->head;
        list->readBlock = 0;
        list->writeBlock = 0;
        list->tail = 0;
    }
    else
    {
        list->writeBlock = next;
    }

    if (release)
    {
        FUN_141b138c0(list, block);
    }
    else
    {
        block->next = list->freeBlocks;
        list->freeBlocks = list->head;
    }
    list->head = next;
}
}   // namespace f4m_1407bfac0

// @f4 0x1407bfb40
namespace f4m_1407bfb40 {
extern "C" void FUN_141b13830(void* q);
extern "C" void* FUN_141b138a0(void* q, size_t size);
extern "C" void FUN_1407bc8d0(void* q);
extern "C" uint8_t DAT_1436d4fc4;

struct _1407bfb40_Entry {
    uint32_t hash;
};

struct BSTScatterTable_1407bfb40 {
    uint64_t f00;
    _1407bfb40_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _1407bfb40_Page {
    _1407bfb40_Entry* items[128];
    _1407bfb40_Page* next;
};

struct _1407bfb40_Iter {
    _1407bfb40_Entry** cur;
    _1407bfb40_Page* page;

    _1407bfb40_Iter(_1407bfb40_Entry** c, _1407bfb40_Page* p) : cur(c), page(p) {}
    bool operator!=(const _1407bfb40_Iter& o) const { return cur != o.cur; }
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

struct _1407bfb40_Alloc {
    uint64_t unk00;
    _1407bfb40_Alloc() { FUN_141b13830(this); }
};

struct _1407bfb40_ChunkQueue {
    _1407bfb40_Alloc alloc;
    _1407bfb40_Page* head;
    _1407bfb40_Page** tailNext;
    _1407bfb40_Page* tail;
    _1407bfb40_Page* freeList;
    _1407bfb40_Entry** tailEnd;
    _1407bfb40_Entry** headPtr;
    uint32_t count;

    _1407bfb40_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_1407bfb40_ChunkQueue() {
        FUN_1407bc8d0(this);
    }

    _1407bfb40_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _1407bfb40_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_1407bfb40_Page*)FUN_141b138a0(this, sizeof(_1407bfb40_Page));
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
                headPtr = (_1407bfb40_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _1407bfb40_Entry** EndPtr() const {
        _1407bfb40_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _1407bfb40_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _1407bfb40_Iter(EndPtr(), NULL)
            : _1407bfb40_Iter(head ? headPtr : NULL, head);
    }

    _1407bfb40_Iter End() const {
        return _1407bfb40_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable_1407bfb40::RehashClearTombstones() {
    if (count != 0) {
        _1407bfb40_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _1407bfb40_Entry* const* slot = &buckets[i];
            _1407bfb40_Entry* e = *slot;
            if (e && e != (_1407bfb40_Entry*)&DAT_1436d4fc4) {
                _1407bfb40_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _1407bfb40_Iter it = queue.Begin();
        _1407bfb40_Iter end = queue.End();
        while (it != end) {
            _1407bfb40_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _1407bfb40_Entry** b = buckets;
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
}   // namespace f4m_1407bfb40

// @f4 0x1407bfe10
namespace f4m_1407bfe10 {
// FUN_1407bfe10: forwards a request to FUN_1407bfea0 on the owner's member, adding a value that FUN_141b6f0e0 builds in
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
uint32_t FUN_1407bfea0(Member* member, void* first, Value* value, void* second, bool flag, uint32_t number, void* third);
extern void (*DAT_1436d8c38)();

uint32_t FUN_1407bfe10(Owner* owner, void* first, void* second, bool flag, uint32_t number, void* third)
{
    Buffer buffer;
    uint32_t result = FUN_1407bfea0(&owner->member, first, FUN_141b6f0e0(&buffer), second, flag, number, third);
    if (result == 6)
        DAT_1436d8c38();
    return result;
}
}   // namespace f4m_1407bfe10

// @f4 0x1407bfea0
namespace f4m_1407bfea0 {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* FUN_1407ba780(void* table, void* key, void* callback);
void* FUN_1407bab10(void* table, void* key, void*** ref);
void FUN_1407bcdb0(void* slot, int value);
void* FUN_1407bd560(void* table, void* key);
int FUN_1407c0140(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void FUN_141b71700(void** handle);
void FUN_141b715e0(void* handle);
bool FUN_141b72000(void* handle, void* key);
void FUN_1407beb20();

// Finds or creates an entry for a key, then hands it on.
int FUN_1407bfea0(Container* container, void* arg, void* key, void** slot, bool flag, int number, void* extra)
{
    void* item;
    if (flag) {
        item = FUN_1407ba780(container->sub_80, key, &FUN_1407beb20);
    } else {
        item = FUN_1407bd560(container->sub_80, key);
        if (!item) {
            void* handle;
            FUN_141b71700(&handle);
            if (FUN_141b72000(handle, key)) {
                void** handleRef = &handle;
                item = FUN_1407bab10(container->sub_80, key, &handleRef);
            }
            FUN_141b715e0(handle);
        }
    }
    if (!item)
        return 1;
    if (*slot == item)
        FUN_1407bcdb0(slot, 0);
    return FUN_1407c0140(container, arg, item, slot, number, extra);
}
}   // namespace f4m_1407bfea0

// @f4 0x1407bffa0
namespace f4m_1407bffa0 {
struct Object;

struct Local
{
    uint8_t unknown000[0x10];
};

Local* FUN_141b6f0e0(Local* local);

void FUN_1407bfea0(Object* object, void* source, Local* local, void* context, bool flag, uint32_t value, uint64_t extra);

void FUN_1407bffa0(Object* object, void* source, void* context, bool flag, uint32_t value, uint64_t extra)
{
    Local local;
    FUN_1407bfea0(object, source, FUN_141b6f0e0(&local), context, flag, value, extra);
}
}   // namespace f4m_1407bffa0
