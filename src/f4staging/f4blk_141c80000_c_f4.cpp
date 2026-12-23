// src/f4staging/f4blk_141c80000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x141c8c400
namespace f4m_141c8c400 {
class BSFixedString {
public:
    const char* data;
    BSFixedString(const BSFixedString& arOther);
};

struct RingQueue_140004d30;
void* RingQueuePop_140004d30(RingQueue_140004d30* apQueue);

namespace BSStaticTriShapeDB {
struct CpuBuffer;
struct DBTraits {
    struct ArgsType {
        uint64_t unk00;
        uint32_t unk08;
        uint32_t unk0c;
        uint32_t unk10;
        uint8_t unk14;
        __forceinline ArgsType(const ArgsType& a)
            : unk00(a.unk00), unk08(a.unk08), unk0c(a.unk0c), unk10(a.unk10), unk14(a.unk14) {}
    };
};
}

namespace BSResource {
struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};
struct EntryBase {
    ID NameID;
    uint32_t Ctrl;
    void* pStream;
};
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB {};
template <class TraitsT, class DBT>
struct EntryDBTraits {
    struct CArgs {
        typename TraitsT::ArgsType UserArgs;
        BSFixedString NameText;
    };
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequestKey {
        uint64_t uiHigh;
        uint64_t uiLow;
    };
    struct StreamRequest {
        StreamRequestKey kKey;
        uint8_t unk10[0x20];
        uint64_t uiFlags;
        HandleT hEntry;
    };
};
typedef Entry<BSStaticTriShapeDB::CpuBuffer*, EntryDBTraits<BSStaticTriShapeDB::DBTraits, EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSStaticTriShapeDB::DBTraits> > TargetHandle;
typedef EntryDBTraits<BSStaticTriShapeDB::DBTraits, EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs TargetArgs;
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x40200];
    void Add(T* apItem);
};
}

namespace BSResource {
template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    uint8_t unk00[0x40000];
    ReqT aRequests[M];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kPendingQueue;
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    TargetArgs aArgs[M];
    uint8_t unk240400[0x80];
    volatile long uiSeq;

    bool Request(TargetEntry* apEntry, uint32_t auiPriority, const TargetArgs& arArgs);
};
}

// src: PC_PDB_2019 0x141c8c400
template <>
bool BSResource::Streamer<BSResource::TargetHandle, 16384>::Request(
    BSResource::TargetEntry* apEntry, uint32_t auiPriority, const BSResource::TargetArgs& arArgs)
{
    typedef BSResource::StreamerTraits<BSResource::TargetHandle, 16384>::StreamRequest ReqT;
    ReqT* pReq = static_cast<ReqT*>(RingQueuePop_140004d30(reinterpret_cast<RingQueue_140004d30*>(&kFreeQueue)));
    if (!pReq) {
        return false;
    }
    uint32_t uiIdx = static_cast<uint32_t>(pReq - aRequests);
    new (&aArgs[uiIdx]) BSResource::TargetArgs(arArgs);
    uint32_t uiOrder = static_cast<uint32_t>(_InterlockedIncrement(&uiSeq));
    uint64_t uiId = (static_cast<uint64_t>(apEntry->NameID.uiDir) << 32) | apEntry->NameID.uiFile;
    pReq->hEntry.pEntry = apEntry;
    pReq->uiFlags = 0;
    pReq->kKey.uiHigh = (static_cast<uint64_t>(auiPriority) << 32) | (uiId >> 32);
    pReq->kKey.uiLow = (uiId << 32) | uiOrder;
    kPendingQueue.Add(pReq);
    return true;
}
}   // namespace f4m_141c8c400
