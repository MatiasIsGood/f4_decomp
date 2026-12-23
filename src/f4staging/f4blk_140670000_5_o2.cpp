// src/f4staging/f4blk_140670000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>

// @f4 0x140675180
namespace f4m_140675180 {
struct TrackedTreeObj_140675180 {
    uint32_t fields0[3];
    uint32_t flags;
};

struct TaggedRBNode_140675180 {
    uint64_t fields0[2];
    TaggedRBNode_140675180* left;
    TaggedRBNode_140675180* right;
    uint64_t keyValue;
    uintptr_t parentAndColor;
    void** backPtr;
    TrackedTreeObj_140675180* obj;

    TaggedRBNode_140675180* GetParent() const {
        return reinterpret_cast<TaggedRBNode_140675180*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
};

struct RBTreeOwner_140675180 {
    uint8_t headerData[0x10490];
    TaggedRBNode_140675180* minNode;
    void* sentinel;
    uint32_t count;
};

extern void FUN_140675b30(TaggedRBNode_140675180* node);

// src: reasoned name (prune expired RB-tree front entries onto free list)
TaggedRBNode_140675180* PruneExpiredTreeNodes_140675180(RBTreeOwner_140675180* owner, TaggedRBNode_140675180** freeList) {
    TaggedRBNode_140675180* cur = owner->minNode;
    while (cur != 0) {
        TrackedTreeObj_140675180* obj = cur->obj;
        if (obj != 0) {
            uint32_t st = obj->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        TaggedRBNode_140675180* child = cur;
        TaggedRBNode_140675180* next = 0;
        if (cur->right != 0) {
            next = cur->right;
            while (next->left != 0) {
                next = next->left;
            }
        } else {
            TaggedRBNode_140675180* parent = cur->GetParent();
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
        FUN_140675b30(cur);
        *cur->backPtr = owner->sentinel;
        cur->backPtr = 0;
        --owner->count;
        cur->right = *freeList;
        *freeList = cur;
        cur = next;
    }
    return cur;
}
}   // namespace f4m_140675180

// @f4 0x1406752b0
namespace f4m_1406752b0 {
struct TrackedTreeObj_1406752b0 {
    uint32_t fields0[3];
    uint32_t flags;
};

struct TaggedRBNode_1406752b0 {
    uint64_t fields0[2];
    TaggedRBNode_1406752b0* left;
    TaggedRBNode_1406752b0* right;
    uint64_t keyValue;
    uintptr_t parentAndColor;
    void** backPtr;
    TrackedTreeObj_1406752b0* obj;

    TaggedRBNode_1406752b0* GetParent() const {
        return reinterpret_cast<TaggedRBNode_1406752b0*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
};

struct RBTreeOwner_1406752b0 {
    uint8_t headerData[0x11490];
    TaggedRBNode_1406752b0* minNode;
    void* sentinel;
    uint32_t count;
};

extern void FUN_1400f24a0(TaggedRBNode_1406752b0* node);

// src: reasoned name (prune expired RB-tree front entries onto free list)
TaggedRBNode_1406752b0* PruneExpiredTreeNodes_1406752b0(RBTreeOwner_1406752b0* owner, TaggedRBNode_1406752b0** freeList) {
    TaggedRBNode_1406752b0* cur = owner->minNode;
    while (cur != 0) {
        TrackedTreeObj_1406752b0* obj = cur->obj;
        if (obj != 0) {
            uint32_t st = obj->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        TaggedRBNode_1406752b0* child = cur;
        TaggedRBNode_1406752b0* next = 0;
        if (cur->right != 0) {
            next = cur->right;
            while (next->left != 0) {
                next = next->left;
            }
        } else {
            TaggedRBNode_1406752b0* parent = cur->GetParent();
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
        FUN_1400f24a0(cur);
        *cur->backPtr = owner->sentinel;
        cur->backPtr = 0;
        --owner->count;
        cur->right = *freeList;
        *freeList = cur;
        cur = next;
    }
    return cur;
}
}   // namespace f4m_1406752b0

// @f4 0x140675660
namespace f4m_140675660 {
// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    BSFixedString(const BSFixedString& arString) throw();
    ~BSFixedString() throw();

    const char* pData;   // 00
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>, only named here)
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};

namespace BSFaceGenDB {
namespace FG {
class CoordData;
}
}

namespace BSResource {

// src: PC_PDB_2019 (BSResource::ErrorCode)
enum ErrorCode
{
    RC_OK = 0,
    RC_FAILED = 1,
    RC_QUEUED = 6
};

template <class Traits>
class EntryDB;

// src: PC_PDB_2019 (BSResource::Entry<T, CArgs>, reduced to the state flags)
template <class T, class CArgsT>
class Entry
{
public:
    typedef CArgsT CArgs;

    enum
    {
        STATE_MASK = 0x70000000,
        STATE_LOADED = 0x30000000
    };

    bool IsLoaded() const { return (uiFlags & STATE_MASK) == STATE_LOADED; }

    void* pUnk00;            // 00
    unsigned int uiUnk08;    // 08
    unsigned int uiFlags;    // 0c
};

// src: PC_PDB_2019 (BSResource::EntryDBTraits<Traits, DB>)
template <class Traits, class DB>
struct EntryDBTraits
{
    // src: PC_PDB_2019 (CArgs: the user arguments and the entry name)
    struct CArgs
    {
        CArgs(const BSFixedString& arName, const typename Traits::ArgsType& arUserArgs) :
            UserArgs(arUserArgs),
            Name(arName)
        {
        }

        typename Traits::ArgsType UserArgs;   // 00
        BSFixedString Name;                   // 08
    };

    typedef Entry<typename Traits::T, CArgs> EntryType;
    typedef DB DBType;
    typedef typename Traits::ArgsType UserArgsType;
};

// src: PC_PDB_2019 (BSResource::RHandleType<Entry, DB>)
template <class E, class DB>
class RHandleType
{
public:
    typedef E EntryType;
};

// src: PC_PDB_2019 (BSResource::Streamer<Handle, N>, reduced to Request)
template <class Handle, int N>
class Streamer
{
public:
    typedef typename Handle::EntryType EntryType;

    bool Request(EntryType* apEntry, unsigned int aPriority, const typename EntryType::CArgs& arArgs) throw();
};

// src: PC_PDB_2019 (BSResource::EntryDBBaseUtil)
class EntryDBBaseUtil
{
public:
    void* pUnk00;   // 00
    void* pUnk08;   // 08
};

// src: PC_PDB_2019 (BSResource::EntryDBBase<Traits>, reduced)
template <class DBTraitsT>
struct EntryDBBase : public EntryDBBaseUtil
{
public:
    typedef typename DBTraitsT::EntryType EntryType;
    typedef typename DBTraitsT::CArgs CArgs;

    ErrorCode QueueToStreamer(const char* apNameText, EntryType* apEntry, unsigned int aPriority,
                              const typename DBTraitsT::UserArgsType& arUserArgs);

protected:
    bool PopIfSameOrBetter(unsigned int aPriority, bool abForce) throw();

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const CArgs& arArgs, bool abBlocking) throw();

public:
    void* ECacheData[30];   // 10 (DBTraits base and entry cache, not used here)
    Streamer<RHandleType<EntryType, typename DBTraitsT::DBType>, 512> EStreamer;   // 100
};

}   // namespace BSResource

// src: PC_PDB_2019 (BSFaceGenDB::FG::DBTraits)
namespace BSFaceGenDB {
namespace FG {

struct DBTraits
{
    typedef BSTSmartPointer<CoordData, BSTSmartPointerIntrusiveRefCount> T;
    typedef bool ArgsType;
};

}   // namespace FG
}   // namespace BSFaceGenDB

namespace BSResource {

template <class Traits>
class EntryDB
{
};

}   // namespace BSResource

typedef BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,
                                  BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > FaceGenEntryDBTraits;

// src: PC_PDB_2019 0x140675660
// Hands an entry to the streamer; when the streamer is full, drops queued requests of the same or lower priority
// and, if none can be dropped, loads the entry right away.
template <>
BSResource::ErrorCode BSResource::EntryDBBase<FaceGenEntryDBTraits>::QueueToStreamer(
    const char* apNameText, EntryType* apEntry, unsigned int aPriority,
    const bool& arUserArgs)
{
    CArgs cargs(BSFixedString(apNameText), arUserArgs);
    unsigned int popPriority = aPriority ? aPriority - 1 : 0;
    ErrorCode result = RC_QUEUED;
    while (!EStreamer.Request(apEntry, aPriority, cargs)) {
        if (!PopIfSameOrBetter(popPriority, true)) {
            LoadEntryFromQueue(apEntry, cargs, false);
            result = apEntry->IsLoaded() ? RC_OK : RC_FAILED;
            break;
        }
    }
    return result;
}
}   // namespace f4m_140675660

// @f4 0x140675760
namespace f4m_140675760 {
namespace BSResource {

struct Entry_140675760 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct BSFixedString_140675760 {
    const char* pData;
};

struct CArgs_140675760 {
    BSFixedString_140675760 str0;
    uint32_t f8;
    uint8_t bC;
    uint8_t bD;
    uint8_t bE;
    uint8_t padF;
    BSFixedString_140675760 str;
};

} // namespace BSResource

extern "C" {
BSResource::BSFixedString_140675760* FUN_141b41d40(BSResource::BSFixedString_140675760* dst, const char* src);
BSResource::BSFixedString_140675760* FUN_141b41d70(BSResource::BSFixedString_140675760* dst, const BSResource::BSFixedString_140675760* src);
void FUN_141b41e60(BSResource::BSFixedString_140675760* str);
bool FUN_1406768c0(void* streamer, BSResource::Entry_140675760* entry, uint32_t prio, const BSResource::CArgs_140675760* args);
bool FUN_140674b70(void* db, uint32_t prio, bool flag);
void FUN_1400efb10(void* db, BSResource::Entry_140675760* entry, const BSResource::CArgs_140675760* args, uint32_t flag);
}

namespace BSResource {

struct EntryDBBase_140675760 {
    uint8_t pad0[0x100];
    uint8_t kStreamer[8];

    uint32_t QueueToStreamer(const char* apPath, Entry_140675760* apEntry, uint32_t auiPriority, const CArgs_140675760& arArgs);
};

// Queues a resource entry to the streamer or loads it synchronously if the streamer queue is full.
// src: PC_PDB_2019 0x140675760
uint32_t EntryDBBase_140675760::QueueToStreamer(const char* apPath, Entry_140675760* apEntry, uint32_t auiPriority, const CArgs_140675760& arArgs) {
    BSFixedString_140675760 tmp;
    BSFixedString_140675760* pTmp = FUN_141b41d40(&tmp, apPath);

    CArgs_140675760 local;
    FUN_141b41d70(&local.str0, &arArgs.str0);
    local.f8 = arArgs.f8;
    local.bC = arArgs.bC;
    local.bD = arArgs.bD;
    local.bE = arArgs.bE;
    FUN_141b41d70(&local.str, pTmp);
    FUN_141b41e60(&tmp);

    uint32_t minPrio = auiPriority ? (auiPriority - 1) : 0;
    uint32_t res = 6;
    while (!FUN_1406768c0(kStreamer, apEntry, auiPriority, &local)) {
        if (!FUN_140674b70(this, minPrio, true)) {
            FUN_1400efb10(this, apEntry, &local, 0);
            res = ((apEntry->uiState & 0x70000000u) != 0x30000000u) ? 1u : 0u;
            break;
        }
    }

    FUN_141b41e60(&local.str);
    FUN_141b41e60(&local.str0);
    return res;
}

} // namespace BSResource
}   // namespace f4m_140675760

// @f4 0x1406758a0
namespace f4m_1406758a0 {
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits, ...> >::FUN_1406758a0
// src: PC_PDB_2019
//
// Pushes an entry onto the release queue: the bucket is chosen from the current queue
// count, so the queue fills as a ring. Buckets are 24 bytes and the live count follows
// the array.

struct Entry;

extern "C" bool FUN_141b6e100(Entry *apEntry);
extern "C" void FUN_1400f0580(void *apBucket, Entry *apEntry);

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[32];         // +0x0000
    unsigned int m_uiCount;             // +0x0300
};

struct EntryDBBase
{
    char             m_pad00[0x10600];
    EntryBucketQueue ReleaseQueue;      // +0x10600

    void FUN_1406758a0(Entry *apEntry);
};

void EntryDBBase::FUN_1406758a0(Entry *apEntry)
{
    if (!FUN_141b6e100(apEntry))
        return;

    EntryBucketQueue &queue = ReleaseQueue;

    unsigned int a[1];
    a[0] = queue.m_uiCount + 31;

    Bucket *bucket = &queue.m_Buckets[a[0] & 31];
    FUN_1400f0580(bucket, apEntry);
}
}   // namespace f4m_1406758a0

// @f4 0x140675910
namespace f4m_140675910 {
struct EntryNode_140675910 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_140675910* apEntry);
extern "C" void FUN_1400f0580(void* apQueue, EntryNode_140675910* apEntry);

struct QueueSlot_140675910 {
    EntryNode_140675910* pHead;
    EntryNode_140675910** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_140675910* apEntry) {
        FUN_1400f0580(this, apEntry);
    }
};

struct BucketQueue_140675910 {
    QueueSlot_140675910 Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_140675910* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_140675910 {
    uint64_t aHeader[8416];
    BucketQueue_140675910 ReleaseQueue;
};

extern "C" EntryDBMgr_140675910* DAT_1459de828;

// src: PC_PDB_2019 0x140675910
void ReleaseHandle_140675910(EntryNode_140675910* apEntry) {
    if (apEntry) {
        EntryDBMgr_140675910* db = DAT_1459de828;
        if (FUN_141b6e100(apEntry)) {
            db->ReleaseQueue.Push(apEntry);
        }
    }
}
}   // namespace f4m_140675910

// @f4 0x140675b30
namespace f4m_140675b30 {
struct TaggedRBNode_140675b30 {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode_140675b30* left;
    TaggedRBNode_140675b30* right;
    TaggedRBNode_140675b30** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode_140675b30* GetParent() const {
        return reinterpret_cast<TaggedRBNode_140675b30*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_140675b30* p) {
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

extern bool FUN_14066e3b0(TaggedRBNode_140675b30** rootPtr, TaggedRBNode_140675b30*& x, TaggedRBNode_140675b30*& xParent);
extern bool FUN_14066e4f0(TaggedRBNode_140675b30** rootPtr, TaggedRBNode_140675b30*& x, TaggedRBNode_140675b30*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_140675b30(TaggedRBNode_140675b30* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_140675b30** rootPtr = node->rootPtr;
    TaggedRBNode_140675b30* x;
    TaggedRBNode_140675b30* xParent;
    TaggedRBNode_140675b30* y = node;
    TaggedRBNode_140675b30* cx;
    TaggedRBNode_140675b30* cp;

    TaggedRBNode_140675b30* left = node->left;
    TaggedRBNode_140675b30* right = 0;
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
        TaggedRBNode_140675b30* nodeParent = node->GetParent();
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
                done = FUN_14066e3b0(rootPtr, x, xParent);
            } else {
                done = FUN_14066e4f0(rootPtr, x, xParent);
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
}   // namespace f4m_140675b30

// @f4 0x140675cd0
namespace f4m_140675cd0 {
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

void FUN_140675cd0(List* list, bool removeNow)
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
}   // namespace f4m_140675cd0

// @f4 0x140675d50
namespace f4m_140675d50 {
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

void FUN_140675d50(List* list, bool removeNow)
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
}   // namespace f4m_140675d50

// @f4 0x140675dd0
namespace f4m_140675dd0 {
extern "C" void FUN_141b13830(void* q);
extern "C" void* FUN_141b138a0(void* q, size_t size);
extern "C" void FUN_140670000(void* q);
extern "C" uint8_t DAT_1436d4350;

struct _140675dd0_Entry {
    uint32_t hash;
};

struct BSTScatterTable_140675dd0 {
    uint64_t f00;
    _140675dd0_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _140675dd0_Page {
    _140675dd0_Entry* items[128];
    _140675dd0_Page* next;
};

struct _140675dd0_Iter {
    _140675dd0_Entry** cur;
    _140675dd0_Page* page;

    _140675dd0_Iter(_140675dd0_Entry** c, _140675dd0_Page* p) : cur(c), page(p) {}
    bool operator!=(const _140675dd0_Iter& o) const { return cur != o.cur; }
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

struct _140675dd0_Alloc {
    uint64_t unk00;
    _140675dd0_Alloc() { FUN_141b13830(this); }
};

struct _140675dd0_ChunkQueue {
    _140675dd0_Alloc alloc;
    _140675dd0_Page* head;
    _140675dd0_Page** tailNext;
    _140675dd0_Page* tail;
    _140675dd0_Page* freeList;
    _140675dd0_Entry** tailEnd;
    _140675dd0_Entry** headPtr;
    uint32_t count;

    _140675dd0_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_140675dd0_ChunkQueue() {
        FUN_140670000(this);
    }

    _140675dd0_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _140675dd0_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_140675dd0_Page*)FUN_141b138a0(this, sizeof(_140675dd0_Page));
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
                headPtr = (_140675dd0_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _140675dd0_Entry** EndPtr() const {
        _140675dd0_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _140675dd0_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _140675dd0_Iter(EndPtr(), NULL)
            : _140675dd0_Iter(head ? headPtr : NULL, head);
    }

    _140675dd0_Iter End() const {
        return _140675dd0_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable_140675dd0::RehashClearTombstones() {
    if (count != 0) {
        _140675dd0_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _140675dd0_Entry* const* slot = &buckets[i];
            _140675dd0_Entry* e = *slot;
            if (e && e != (_140675dd0_Entry*)&DAT_1436d4350) {
                _140675dd0_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _140675dd0_Iter it = queue.Begin();
        _140675dd0_Iter end = queue.End();
        while (it != end) {
            _140675dd0_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _140675dd0_Entry** b = buckets;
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
}   // namespace f4m_140675dd0
