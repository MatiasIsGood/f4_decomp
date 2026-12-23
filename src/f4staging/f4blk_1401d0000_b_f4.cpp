// src/f4staging/f4blk_1401d0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1401db230
namespace f4m_1401db230 {
// A string whose storage is shared and lifetime-managed by the BSFixedString routines.
class BSFixedString
{
public:
    BSFixedString(const char* text);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// The lip-synch database passes no per-request user arguments: this tag type is empty.
struct LipSynchAnimArgs
{
};

// What a streamer request carries for an entry: the user arguments and the name to look it up by.
struct StreamerArgs
{
    LipSynchAnimArgs UserArgs;
    BSFixedString NameText;

    StreamerArgs(const LipSynchAnimArgs& userArgs, const BSFixedString& nameText)
        : UserArgs(userArgs), NameText(nameText)
    {
    }
};

// A resource name: file, extension and directory hashes.
struct BSResourceID
{
    uint32_t uiFile;  // src: PDB 1.10.155 (BSResource::FileID)
    uint32_t uiExt;   // src: PDB 1.10.155 (BSResource::FileID)
    uint32_t uiDir;   // src: PDB 1.10.155 (BSResource::ID)
};

// The control word states of an entry live in bits 28 to 30 of Ctrl.
const uint32_t kEntryCtrlStateMask = 0x70000000;
const uint32_t kEntryCtrlStreaming = 0x30000000;

// A lip-synch animation database entry.
struct AnimEntry
{
    BSResourceID NameID;  // src: PDB 1.10.155 (BSResource::EntryBase)
    uint32_t Ctrl;        // src: PDB 1.10.155 (BSTAtomicValue<unsigned int>::Value)
    void* pStream;        // src: PDB 1.10.155 (BSResource::EntryBase)
    AnimEntry* pNext;
    void* Data;
    uint32_t UserFlags;
};

// The streamer that owns the queued entries, at 0x100 in the database base.
struct AnimStreamer
{
    void* state[7];
};

// The lip-synch animation database base.
struct AnimDBBase
{
    char cache[0x100];          // REntryCache plus the shared base state
    AnimStreamer EStreamer;     // src: PDB 1.10.155
};

bool FUN_1401dbaf0(AnimStreamer* streamer, AnimEntry* entry, unsigned int priority, const StreamerArgs& args);
bool FUN_1401dac50(AnimDBBase* self, unsigned int priority, bool sameOrBetter);
void FUN_1401da780(AnimDBBase* self, AnimEntry* entry, const StreamerArgs& args, bool fromQueue);

int FUN_1401db230(AnimDBBase* self, const char* apNameText, AnimEntry* apEntry, unsigned int aPriority,
                  const LipSynchAnimArgs& arUserArgs)
{
    StreamerArgs cargs(arUserArgs, BSFixedString(apNameText));

    unsigned int lowerPriority = aPriority ? aPriority - 1 : 0;
    int result = 6;
    if (!FUN_1401dbaf0(&self->EStreamer, apEntry, aPriority, cargs))
    {
        do
        {
            if (!FUN_1401dac50(self, lowerPriority, true))
            {
                FUN_1401da780(self, apEntry, cargs, false);
                result = (apEntry->Ctrl & kEntryCtrlStateMask) != kEntryCtrlStreaming;
                break;
            }
        } while (!FUN_1401dbaf0(&self->EStreamer, apEntry, aPriority, cargs));
    }
    return result;
}
}   // namespace f4m_1401db230

// @f4 0x1401db330
namespace f4m_1401db330 {
class LipSynchAnim;
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace LipSynchAnimDB { struct DBTraits {}; }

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
typedef Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<LipSynchAnimDB::DBTraits> > TargetHandle;
template <>
class EntryDB<LipSynchAnimDB::DBTraits> {
public:
    uint8_t unk00[0x2700];
    EntryBucketQueue<TargetEntry, 2> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x600];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<LipSynchAnimDB::DBTraits>* DAT_1458d0790;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_1458d0790;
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
        uint64_t UserArgs;
        BSFixedString NameText;
    };
    uint8_t unk00[0x400];
    ReqT aRequests[M];
    uint8_t unkGap1[0x600];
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

// src: PC_PDB_2019 0x1401db330
template <>
void BSResource::Streamer<BSResource::TargetHandle, 64>::ReleaseRequest(
    BSResource::StreamerTraits<BSResource::TargetHandle, 64>::StreamRequest* apReq)
{
    ReleaseRequestImpl(apReq);
}
}   // namespace f4m_1401db330

// @f4 0x1401db3e0
namespace f4m_1401db3e0 {
class LipSynchAnim;
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace LipSynchAnimDB { struct DBTraits {}; }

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
typedef Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<LipSynchAnimDB::DBTraits> > TargetHandle;
template <>
class EntryDB<LipSynchAnimDB::DBTraits> {
public:
    uint8_t unk00[0x2700];
    EntryBucketQueue<TargetEntry, 2> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x600];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<LipSynchAnimDB::DBTraits>* DAT_1458d0790;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_1458d0790;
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
        uint64_t UserArgs;
        BSFixedString NameText;
    };
    uint8_t unk00[0x400];
    ReqT aRequests[M];
    uint8_t unkGap1[0x600];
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

    void ReleaseRequestList(ReqT*& apHead);
};
}

// src: PC_PDB_2019 0x1401db3e0
template <>
void BSResource::Streamer<BSResource::TargetHandle, 64>::ReleaseRequestList(
    BSResource::StreamerTraits<BSResource::TargetHandle, 64>::StreamRequest*& apHead)
{
    typedef BSResource::StreamerTraits<BSResource::TargetHandle, 64>::StreamRequest ReqT;
    ReqT* pCur = apHead;
    while (pCur) {
        ReqT* pNext = pCur->pNext;
        ReleaseRequestImpl(pCur);
        pCur = pNext;
    }
    apHead = 0;
}
}   // namespace f4m_1401db3e0
