// src/f4staging/f4blk_1400f0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1400f1cd0
namespace f4m_1400f1cd0 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BGSCombinedCellGeometryDB { namespace ModelDB { struct DBTraits { struct StorageType { uint64_t unk00; }; struct ArgsType { uint8_t unk00[0x18]; ~ArgsType(); }; }; } }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pNext;
        uint8_t unk20[0x18];
        HandleT hEntry;
    };
};
typedef Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> {
public:
    uint8_t unk00[0x90700];
    EntryBucketQueue<TargetEntry, 4> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x10200];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>* DAT_1458d08a8;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_1458d08a8;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        BGSCombinedCellGeometryDB::ModelDB::DBTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
    uint8_t unk00[0x10000];
    ReqT aRequests[M];
    uint8_t unkGap1[0x10200];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->hEntry.pEntry;
        apReq->hEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequest(ReqT* apReq);
};
}

// src: PC_PDB_2019 0x1400f1cd0
template <>
void BSResource::Streamer<BSResource::TargetHandle, 4096>::ReleaseRequest(
    BSResource::StreamerTraits<BSResource::TargetHandle, 4096>::StreamRequest* apReq)
{
    ReleaseRequestImpl(apReq);
}
}   // namespace f4m_1400f1cd0

// @f4 0x1400f1d90
namespace f4m_1400f1d90 {
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

class TaskObject;

struct ObjectHolder
{
    TaskObject* object;
};

struct PoolSlot
{
    uint8_t unk00[0x38];
    TaskObject* object;  // 38
};

struct SlotName
{
    BSFixedString name;  // 00
    uint64_t unk08;      // 08
    BSFixedString path;  // 10
};

struct SlotFreeList
{
    uint8_t unk0000[0x2200];

    void FUN_1400ed160(PoolSlot* slot);
};

struct PendingQueue
{
    uint8_t unk00[0x18];

    void FUN_1400f0620(TaskObject* object);
};

struct PendingQueueRing
{
    PendingQueue queues[32];  // 00
    uint32_t frame;           // 300
};

struct QueueManager
{
    uint8_t unk00000[0x11700];
    PendingQueueRing pendingQueues;  // 11700
};

extern QueueManager* DAT_1458d08a0;
bool FUN_141b6e100(TaskObject* object);

struct SlotPool
{
    uint8_t unk0000[0x2000];
    PoolSlot slots[0x288];   // 2000
    SlotFreeList freeList;   // c200
    SlotName names[0x288];   // e400

    void FUN_1400f1d90(PoolSlot* slot);
};

// Releases a slot: clears its object, destroys its names, returns it to the free list and
// queues the object on the previous frame's queue.
void SlotPool::FUN_1400f1d90(PoolSlot* slot)
{
    ObjectHolder held = { slot->object };
    slot->object = 0;
    uint32_t index = static_cast<uint32_t>(slot - slots);
    names[index].~SlotName();
    freeList.FUN_1400ed160(slot);
    if (held.object)
    {
        QueueManager* manager = DAT_1458d08a0;
        if (FUN_141b6e100(held.object))
        {
            PendingQueueRing& ring = manager->pendingQueues;
            uint32_t previous = ring.frame + 31;
            const uint32_t* frame = &previous;
            ring.queues[*frame & 31].FUN_1400f0620(held.object);
        }
    }
}
}   // namespace f4m_1400f1d90

// @f4 0x1400f1e50
namespace f4m_1400f1e50 {
class NiTexture;
template <class T> class NiPointer { public: T* m_pObject; };
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pNext;
        uint8_t unk20[0x18];
        HandleT hEntry;
    };
};
typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSTextureDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BSTextureDB::DBTraits> {
public:
    uint8_t unk00[0x22700];
    EntryBucketQueue<TargetEntry, 64> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x4200];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* DAT_1458d0800;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_1458d0800;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        uint64_t UserArgs[2];
        BSFixedString NameText;
    };
    uint8_t unk00[0x4000];
    ReqT aRequests[M];
    uint8_t unkGap1[0x4200];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->hEntry.pEntry;
        apReq->hEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequest(ReqT* apReq);
};
}

// src: PC_PDB_2019 0x1400f1e50
template <>
void BSResource::Streamer<BSResource::TargetHandle, 1024>::ReleaseRequest(
    BSResource::StreamerTraits<BSResource::TargetHandle, 1024>::StreamRequest* apReq)
{
    ReleaseRequestImpl(apReq);
}
}   // namespace f4m_1400f1e50
