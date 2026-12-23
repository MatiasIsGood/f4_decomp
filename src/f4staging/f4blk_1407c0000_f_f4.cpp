// src/f4staging/f4blk_1407c0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1407cf270
namespace f4m_1407cf270 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1407cf270 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1407cf270 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_1407cf270* pLeft;
    StreamRequest_1407cf270* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_1407cf270** ppSlot;
    Entry_1407cf270* pEntry;
};

struct LightLock_1407cf270 {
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

struct AutoLightLock_1407cf270 {
    LightLock_1407cf270* pLock;
    explicit AutoLightLock_1407cf270(LightLock_1407cf270& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1407cf270() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_1407cf270 {
    const char* pData;
    BSFixedString_1407cf270& operator=(const BSFixedString_1407cf270& rhs);
};

struct CArgs_1407cf270 {
    uint64_t pad0;
    BSFixedString_1407cf270 str;
};

} // namespace BSResource

extern bool FUN_1407ce4c0(void* streamer, BSResource::StreamRequest_1407cf270** appDeadHead);
extern BSResource::StreamRequest_1407cf270* FUN_1407cf6f0(void* streamer, BSResource::StreamRequest_1407cf270** appDeadHead);
extern void* FUN_141b41ed0(void* dst, const void* src);
extern void FUN_1407cfd60(BSResource::StreamRequest_1407cf270* pReq);
extern void FUN_1407cfc70(void* streamer, BSResource::StreamRequest_1407cf270*& arpDeadHead);

inline BSResource::BSFixedString_1407cf270& BSResource::BSFixedString_1407cf270::operator=(const BSResource::BSFixedString_1407cf270& rhs) {
    FUN_141b41ed0(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_1407cf270 {
    uint8_t pad00[0x400];
    StreamRequest_1407cf270 aRequests[1];
    uint8_t padMid[0x1bc0];
    CArgs_1407cf270 aArgs[64];
    LightLock_1407cf270 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1407cf270* pBestNode;
    StreamRequest_1407cf270* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_1407cf270* PopBestRequest(CArgs_1407cf270* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x1407cf270
Entry_1407cf270* Streamer_1407cf270::PopBestRequest(CArgs_1407cf270* apArgs) {
    Entry_1407cf270* pResult = 0;
    StreamRequest_1407cf270* pDeadHead = 0;

    FUN_1407ce4c0(this, &pDeadHead);
    do {
        {
            AutoLightLock_1407cf270 guard(kLock);
            StreamRequest_1407cf270* pReq = FUN_1407cf6f0(this, &pDeadHead);
            if (pReq) {
                pResult = pReq->pEntry;
                apArgs->str = aArgs[(uint32_t)(pReq - aRequests)].str;
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_1407cf270* right = pReq->pRight;
                    StreamRequest_1407cf270* cur = pReq;
                    StreamRequest_1407cf270* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_1407cf270* parent = (StreamRequest_1407cf270*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_1407cf270*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                FUN_1407cfd60(pReq);
                StreamRequest_1407cf270** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_1407cf270* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && FUN_1407ce4c0(this, &pDeadHead));

    FUN_1407cfc70(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_1407cf270

// @f4 0x1407cf420
namespace f4m_1407cf420 {
// Pops streamer requests of at least the given priority and loads them until one load fails to complete
// or the streamer has nothing left; returns whether any request was popped.

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    // src: PC_PDB_2019 0x141b41ca0
    BSFixedString();
    // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();

    const char* data;
};

class BGSTerrainVisibilityData;

namespace BGSTerrainVisibilityDataDB
{
    struct DBTraits
    {
        typedef BGSTerrainVisibilityData* Value_t;

        struct ArgsType
        {
        };
    };
}

namespace BSResource
{
    template <class T, class Args>
    class Entry
    {
    public:
        typedef Args Args_t;

        uint64_t unk00;
    };

    template <class EntryType, class DB>
    class RHandleType
    {
    public:
        typedef EntryType Entry_t;

        RHandleType() : pEntry(0) {}
        ~RHandleType();

        EntryType* pEntry;
    };

    template <class HandleType, int SIZE>
    class Streamer
    {
    public:
        typedef typename HandleType::Entry_t Entry_t;
        typedef typename Entry_t::Args_t Args_t;

        Entry_t* PopRequestIfSameOrBetter(uint32_t aPriority, Args_t& args);

        uint64_t unk00;
    };

    template <class DBTraitsType>
    class EntryDB;

    template <class DBTraitsType, class DB>
    struct EntryDBTraits
    {
        typedef DBTraitsType DBTraits;
        typedef typename DBTraitsType::Value_t Value_t;

        struct CArgs
        {
            CArgs() : UserArgs() {}

            typename DBTraitsType::ArgsType UserArgs;
            BSFixedString NameText;
        };

        typedef Entry<Value_t, CArgs> Entry_t;
        typedef RHandleType<Entry_t, DB> Handle_t;
    };

    struct EntryDBBaseUtil
    {
        uint64_t unk00;
        uint64_t unk08;
    };

    template <class Traits>
    struct EntryDBBase : public EntryDBBaseUtil, public Traits::DBTraits
    {
        typedef typename Traits::Entry_t Entry_t;
        typedef typename Traits::CArgs CArgs;

    protected:
        bool PopIfSameOrBetter(uint32_t aPriority, bool abSkipIfBusy);

    private:
        bool LoadEntryFromQueue(Entry_t* entry, const CArgs& args, bool abSkipIfBusy);

    public:
        uint64_t unk010;
        uint64_t unk018;
        uint64_t unk020;
        uint64_t unk028;
        uint64_t unk030;
        uint64_t unk038;
        uint64_t unk040;
        uint64_t unk048;
        uint64_t unk050;
        uint64_t unk058;
        uint64_t unk060;
        uint64_t unk068;
        uint64_t unk070;
        uint64_t unk078;
        uint64_t unk080;
        uint64_t unk088;
        uint64_t unk090;
        uint64_t unk098;
        uint64_t unk0A0;
        uint64_t unk0A8;
        uint64_t unk0B0;
        uint64_t unk0B8;
        uint64_t unk0C0;
        uint64_t unk0C8;
        uint64_t unk0D0;
        uint64_t unk0D8;
        uint64_t unk0E0;
        uint64_t unk0E8;
        uint64_t unk0F0;
        uint64_t unk0F8;
        Streamer<typename Traits::Handle_t, 64> EStreamer;  // 0x100
    };
}

// src: PC_PDB_2019 0x1407cf420
template <class Traits>
bool BSResource::EntryDBBase<Traits>::PopIfSameOrBetter(uint32_t aPriority, bool abSkipIfBusy)
{
    CArgs cargs;
    Entry_t* entry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs);
    bool popped = entry != 0;
    if (popped && !LoadEntryFromQueue(entry, cargs, abSkipIfBusy)) {
        while ((entry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs)) != 0) {
            if (LoadEntryFromQueue(entry, cargs, abSkipIfBusy)) {
                break;
            }
        }
    }
    return popped;
}

template bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits > > >::
    PopIfSameOrBetter(uint32_t aPriority, bool abSkipIfBusy);
}   // namespace f4m_1407cf420

// @f4 0x1407cf510
namespace f4m_1407cf510 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1407cf510 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1407cf510 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_1407cf510* pLeft;
    StreamRequest_1407cf510* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_1407cf510** ppSlot;
    Entry_1407cf510* pEntry;
};

struct LightLock_1407cf510 {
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

struct AutoLightLock_1407cf510 {
    LightLock_1407cf510* pLock;
    explicit AutoLightLock_1407cf510(LightLock_1407cf510& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1407cf510() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_1407cf510 {
    const char* pData;
    BSFixedString_1407cf510& operator=(const BSFixedString_1407cf510& rhs);
};

struct CArgs_1407cf510 {
    uint64_t pad0;
    BSFixedString_1407cf510 str;
};

} // namespace BSResource

extern bool FUN_1407ce4c0(void* streamer, BSResource::StreamRequest_1407cf510** appDeadHead);
extern BSResource::StreamRequest_1407cf510* FUN_1407cf6f0(void* streamer, BSResource::StreamRequest_1407cf510** appDeadHead);
extern void* FUN_141b41ed0(void* dst, const void* src);
extern void FUN_1407cfd60(BSResource::StreamRequest_1407cf510* pReq);
extern void FUN_1407cfc70(void* streamer, BSResource::StreamRequest_1407cf510*& arpDeadHead);

inline BSResource::BSFixedString_1407cf510& BSResource::BSFixedString_1407cf510::operator=(const BSResource::BSFixedString_1407cf510& rhs) {
    FUN_141b41ed0(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_1407cf510 {
    uint8_t pad00[0x400];
    StreamRequest_1407cf510 aRequests[1];
    uint8_t padMid[0x1bc0];
    CArgs_1407cf510 aArgs[64];
    LightLock_1407cf510 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1407cf510* pBestNode;
    StreamRequest_1407cf510* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_1407cf510* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_1407cf510* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x1407cf510
Entry_1407cf510* Streamer_1407cf510::PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_1407cf510* apArgs) {
    Entry_1407cf510* pResult = 0;
    StreamRequest_1407cf510* pDeadHead = 0;

    FUN_1407ce4c0(this, &pDeadHead);
    do {
        {
            AutoLightLock_1407cf510 guard(kLock);
            StreamRequest_1407cf510* pReq = FUN_1407cf6f0(this, &pDeadHead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= auiPriority) {
                pResult = pReq->pEntry;
                apArgs->str = aArgs[(uint32_t)(pReq - aRequests)].str;
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_1407cf510* right = pReq->pRight;
                    StreamRequest_1407cf510* cur = pReq;
                    StreamRequest_1407cf510* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_1407cf510* parent = (StreamRequest_1407cf510*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_1407cf510*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                FUN_1407cfd60(pReq);
                StreamRequest_1407cf510** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_1407cf510* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && FUN_1407ce4c0(this, &pDeadHead));

    FUN_1407cfc70(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_1407cf510

// @f4 0x1407cfbc0
namespace f4m_1407cfbc0 {
class BGSTerrainVisibilityData;
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BGSTerrainVisibilityDataDB { struct DBTraits {}; }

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
typedef Entry<BGSTerrainVisibilityData*, EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BGSTerrainVisibilityDataDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BGSTerrainVisibilityDataDB::DBTraits> {
public:
    uint8_t unk00[0x2700];
    EntryBucketQueue<TargetEntry, 128> ReleaseQueue;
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

extern "C" BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>* DAT_145a545b8;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_145a545b8;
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

// src: PC_PDB_2019 0x1407cfbc0
template <>
void BSResource::Streamer<BSResource::TargetHandle, 64>::ReleaseRequest(
    BSResource::StreamerTraits<BSResource::TargetHandle, 64>::StreamRequest* apReq)
{
    ReleaseRequestImpl(apReq);
}
}   // namespace f4m_1407cfbc0

// @f4 0x1407cfc70
namespace f4m_1407cfc70 {
class BGSTerrainVisibilityData;
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BGSTerrainVisibilityDataDB { struct DBTraits {}; }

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
typedef Entry<BGSTerrainVisibilityData*, EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BGSTerrainVisibilityDataDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BGSTerrainVisibilityDataDB::DBTraits> {
public:
    uint8_t unk00[0x2700];
    EntryBucketQueue<TargetEntry, 128> ReleaseQueue;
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

extern "C" BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>* DAT_145a545b8;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_145a545b8;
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

// src: PC_PDB_2019 0x1407cfc70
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
}   // namespace f4m_1407cfc70
