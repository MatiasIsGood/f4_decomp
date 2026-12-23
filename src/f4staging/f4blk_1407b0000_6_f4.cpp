// src/f4staging/f4blk_1407b0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1407b60e0
namespace f4m_1407b60e0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1407b60e0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1407b60e0 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_1407b60e0* pLeft;
    StreamRequest_1407b60e0* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_1407b60e0** ppSlot;
    Entry_1407b60e0* pEntry;
};

struct LightLock_1407b60e0 {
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

struct AutoLightLock_1407b60e0 {
    LightLock_1407b60e0* pLock;
    explicit AutoLightLock_1407b60e0(LightLock_1407b60e0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1407b60e0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_1407b60e0 {
    const char* pData;
    BSFixedString_1407b60e0& operator=(const BSFixedString_1407b60e0& rhs);
};

struct CArgs_1407b60e0 {
    uint64_t f0;
    uint32_t f8;
    BSFixedString_1407b60e0 str;
};

} // namespace BSResource

extern bool FUN_1407b5210(void* streamer, BSResource::StreamRequest_1407b60e0** appDeadHead);
extern BSResource::StreamRequest_1407b60e0* FUN_1407b6580(void* streamer, BSResource::StreamRequest_1407b60e0** appDeadHead);
extern void* FUN_141b41ed0(void* dst, const void* src);
extern void FUN_1407b6f50(BSResource::StreamRequest_1407b60e0* pReq);
extern void FUN_1407b6e60(void* streamer, BSResource::StreamRequest_1407b60e0*& arpDeadHead);

inline BSResource::BSFixedString_1407b60e0& BSResource::BSFixedString_1407b60e0::operator=(const BSResource::BSFixedString_1407b60e0& rhs) {
    FUN_141b41ed0(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_1407b60e0 {
    uint8_t pad00[0x4000];
    StreamRequest_1407b60e0 aRequests[1];
    uint8_t padMid[0x183c0];
    CArgs_1407b60e0 aArgs[1024];
    LightLock_1407b60e0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1407b60e0* pBestNode;
    StreamRequest_1407b60e0* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_1407b60e0* PopBestRequest(CArgs_1407b60e0* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x1407b60e0
Entry_1407b60e0* Streamer_1407b60e0::PopBestRequest(CArgs_1407b60e0* apArgs) {
    Entry_1407b60e0* pResult = 0;
    StreamRequest_1407b60e0* pDeadHead = 0;

    FUN_1407b5210(this, &pDeadHead);
    do {
        {
            AutoLightLock_1407b60e0 guard(kLock);
            StreamRequest_1407b60e0* pReq = FUN_1407b6580(this, &pDeadHead);
            if (pReq) {
                pResult = pReq->pEntry;
                *apArgs = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_1407b60e0* right = pReq->pRight;
                    StreamRequest_1407b60e0* cur = pReq;
                    StreamRequest_1407b60e0* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_1407b60e0* parent = (StreamRequest_1407b60e0*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_1407b60e0*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                FUN_1407b6f50(pReq);
                StreamRequest_1407b60e0** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_1407b60e0* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && FUN_1407b5210(this, &pDeadHead));

    FUN_1407b6e60(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_1407b60e0

// @f4 0x1407b6390
namespace f4m_1407b6390 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1407b6390 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1407b6390 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_1407b6390* pLeft;
    StreamRequest_1407b6390* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_1407b6390** ppSlot;
    Entry_1407b6390* pEntry;
};

struct LightLock_1407b6390 {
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

struct AutoLightLock_1407b6390 {
    LightLock_1407b6390* pLock;
    explicit AutoLightLock_1407b6390(LightLock_1407b6390& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1407b6390() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_1407b6390 {
    const char* pData;
    BSFixedString_1407b6390& operator=(const BSFixedString_1407b6390& rhs);
};

struct CArgs_1407b6390 {
    uint64_t f0;
    uint32_t f8;
    BSFixedString_1407b6390 str;
};

} // namespace BSResource

extern bool FUN_1407b5210(void* streamer, BSResource::StreamRequest_1407b6390** appDeadHead);
extern BSResource::StreamRequest_1407b6390* FUN_1407b6580(void* streamer, BSResource::StreamRequest_1407b6390** appDeadHead);
extern void* FUN_141b41ed0(void* dst, const void* src);
extern void FUN_1407b6f50(BSResource::StreamRequest_1407b6390* pReq);
extern void FUN_1407b6e60(void* streamer, BSResource::StreamRequest_1407b6390*& arpDeadHead);

inline BSResource::BSFixedString_1407b6390& BSResource::BSFixedString_1407b6390::operator=(const BSResource::BSFixedString_1407b6390& rhs) {
    FUN_141b41ed0(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_1407b6390 {
    uint8_t pad00[0x4000];
    StreamRequest_1407b6390 aRequests[1];
    uint8_t padMid[0x183c0];
    CArgs_1407b6390 aArgs[1024];
    LightLock_1407b6390 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1407b6390* pBestNode;
    StreamRequest_1407b6390* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_1407b6390* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_1407b6390* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x1407b6390
Entry_1407b6390* Streamer_1407b6390::PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_1407b6390* apArgs) {
    Entry_1407b6390* pResult = 0;
    StreamRequest_1407b6390* pDeadHead = 0;

    FUN_1407b5210(this, &pDeadHead);
    do {
        {
            AutoLightLock_1407b6390 guard(kLock);
            StreamRequest_1407b6390* pReq = FUN_1407b6580(this, &pDeadHead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= auiPriority) {
                pResult = pReq->pEntry;
                *apArgs = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_1407b6390* right = pReq->pRight;
                    StreamRequest_1407b6390* cur = pReq;
                    StreamRequest_1407b6390* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_1407b6390* parent = (StreamRequest_1407b6390*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_1407b6390*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                FUN_1407b6f50(pReq);
                StreamRequest_1407b6390** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_1407b6390* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && FUN_1407b5210(this, &pDeadHead));

    FUN_1407b6e60(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_1407b6390

// @f4 0x1407b6e60
namespace f4m_1407b6e60 {
class BGSDistantTreeBlock;
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BGSBttDB { struct DBTraits {}; }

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
typedef Entry<BGSDistantTreeBlock*, EntryDBTraits<BGSBttDB::DBTraits, EntryDB<BGSBttDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BGSBttDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BGSBttDB::DBTraits> {
public:
    uint8_t unk00[0x22700];
    EntryBucketQueue<TargetEntry, 128> ReleaseQueue;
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

extern "C" BSResource::EntryDB<BGSBttDB::DBTraits>* DAT_145a1cc18;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_145a1cc18;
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

    void ReleaseRequestList(ReqT*& apHead);
};
}

// src: PC_PDB_2019 0x1407b6e60
template <>
void BSResource::Streamer<BSResource::TargetHandle, 1024>::ReleaseRequestList(
    BSResource::StreamerTraits<BSResource::TargetHandle, 1024>::StreamRequest*& apHead)
{
    typedef BSResource::StreamerTraits<BSResource::TargetHandle, 1024>::StreamRequest ReqT;
    ReqT* pCur = apHead;
    while (pCur) {
        ReqT* pNext = pCur->pNext;
        ReleaseRequestImpl(pCur);
        pCur = pNext;
    }
    apHead = 0;
}
}   // namespace f4m_1407b6e60
