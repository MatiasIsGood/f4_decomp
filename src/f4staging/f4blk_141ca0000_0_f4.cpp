// src/f4staging/f4blk_141ca0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stddef.h>

// @f4 0x141ca0550
namespace f4m_141ca0550 {
namespace BSMaterialDB { struct DBTraits; }
class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};

namespace BSResource {
    struct EntryBase;
    template <class Traits> class EntryDB;
}
struct ReleaseQueue {
    unsigned __int64 lock;
    BSResource::EntryBase* head;
    BSResource::EntryBase** tail;
};
void FUN_1400541c0(ReleaseQueue* queue, BSResource::EntryBase* entry);
struct ReleaseState {
    unsigned char precedingState[0x100700];
    struct {
        ReleaseQueue Buckets[32];
        volatile unsigned int uiStep;
        void Push(BSResource::EntryBase* apEntry, unsigned int auiStepDelay) {
            auiStepDelay += uiStep;
            auiStepDelay &= 31;
            FUN_1400541c0(&Buckets[auiStepDelay], apEntry);
        }
    } ReleaseQueueData;
};
extern ReleaseState* DAT_1458cf070;
bool FUN_141b6e100(BSResource::EntryBase* entry);

template <class DB, unsigned int Count>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        struct HandleType {
            BSResource::EntryBase* entry;
            ~HandleType() {
                if (entry) {
                    BSResource::EntryBase* released = entry;
                    ReleaseState* state = DAT_1458cf070;
                    if (FUN_141b6e100(released))
                        state->ReleaseQueueData.Push(released, 31);
                }
            }
        } Handle;
        BSFixedString Name;
        unsigned int NextBusy;
    };
};

template <unsigned int Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacity;
    union {
        unsigned char local[Bytes];
        void* heap;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

typedef BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 2>::HandleEntry MaterialHandleEntry;

template <>
// src: PC_PDB_2019 0x141ca0550
void BSTArray<MaterialHandleEntry, BSTSmallArrayHeapAllocator<48> >::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    MaterialHandleEntry* items = static_cast<MaterialHandleEntry*>((capacity & 0x80000000u) ? static_cast<void*>(local) : heap);
    MaterialHandleEntry* item = items + aiStartIndex;
    if (aiCount) {
        size_t remaining = aiCount;
        do {
            item->~MaterialHandleEntry();
            ++item;
        } while (--remaining);
    }
}
}   // namespace f4m_141ca0550

// @f4 0x141ca0720
namespace f4m_141ca0720 {
// src: PDB 1.10.155

class BSFixedString {
public:
    const char* data;
    BSFixedString();
    ~BSFixedString();
};

class BSShaderData;
namespace BSMaterialDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase {};

template <class DBTraitsT>
class EntryDB {};

template <class DBTraitsT, class EntryDBT>
struct EntryDBTraits {
    struct CArgs {
        bool unk00;
        uint8_t unk01[7];
        BSFixedString name;
        __forceinline CArgs() : unk00(false) {}
    };
};

template <class DataT, class ArgsT>
class Entry : public EntryBase {};

template <class EntryT, class EntryDBT>
class RHandleType {};

template <class HandleT, unsigned int N>
class Streamer {
public:
    typedef Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits>>::CArgs> EntryT;
    typedef EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits>>::CArgs ArgsT;
    EntryT* PopBestRequest(ArgsT& args);
};

template <class EntryT>
class EntryQueue {
public:
    uint8_t unk00[0x18];
    void Push(EntryT* pEntry);
};

class EntryDBBaseUtil {
public:
    enum TryFailAction {
        kAction0 = 0,
        kAction1 = 1
    };
    static TryFailAction TryFailEntryAction(EntryBase* pEntry);
};

template <class EntryT, unsigned int N>
struct EntryBucketQueue {
    EntryQueue<EntryT> buckets[N];
    volatile uint32_t uiStep;
    __forceinline void Push(EntryT* pEntry) {
        uint32_t s = uiStep + (N - 1U);
        buckets[static_cast<size_t>(s) & (N - 1U)].Push(pEntry);
    }
};

template <class TraitsT>
class EntryDBBase {
public:
    typedef Entry<BSShaderData*, typename TraitsT::CArgs> EntryT;
    uint8_t unk00[0x100];
    Streamer<RHandleType<EntryT, EntryDB<BSMaterialDB::DBTraits>>, 8192> streamer;
    uint8_t unk101[1050112 - 0x101];
    EntryBucketQueue<EntryT, 32> loadQueue;

    void EmptyLoadQueue_141ca0720();
};
}

template <>
void BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>>::EmptyLoadQueue_141ca0720() {
    typedef EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits>>::CArgs ArgsT;
    ArgsT args;
    while (EntryT* entry = streamer.PopBestRequest(args)) {
        if (EntryDBBaseUtil::TryFailEntryAction(entry) == EntryDBBaseUtil::kAction1) {
            loadQueue.Push(entry);
        }
    }
}
}   // namespace f4m_141ca0720

// @f4 0x141ca0ab0
namespace f4m_141ca0ab0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_141ca0ab0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_141ca0ab0 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_141ca0ab0* pLeft;
    StreamRequest_141ca0ab0* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_141ca0ab0** ppSlot;
    Entry_141ca0ab0* pEntry;
};

struct LightLock_141ca0ab0 {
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

struct AutoLightLock_141ca0ab0 {
    LightLock_141ca0ab0* pLock;
    explicit AutoLightLock_141ca0ab0(LightLock_141ca0ab0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_141ca0ab0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_141ca0ab0 {
    const char* pData;
    BSFixedString_141ca0ab0& operator=(const BSFixedString_141ca0ab0& rhs);
};

struct CArgs_141ca0ab0 {
    uint8_t bFlag;
    BSFixedString_141ca0ab0 str;
};

} // namespace BSResource

extern bool FUN_140109740(void* streamer, BSResource::StreamRequest_141ca0ab0** appDeadHead);
extern BSResource::StreamRequest_141ca0ab0* FUN_141ca0f30(void* streamer, BSResource::StreamRequest_141ca0ab0** appDeadHead);
extern void* FUN_141b41ed0(void* dst, const void* src);
extern void FUN_14010c950(BSResource::StreamRequest_141ca0ab0* pReq);
extern void FUN_14010c740(void* streamer, BSResource::StreamRequest_141ca0ab0*& arpDeadHead);

inline BSResource::BSFixedString_141ca0ab0& BSResource::BSFixedString_141ca0ab0::operator=(const BSResource::BSFixedString_141ca0ab0& rhs) {
    FUN_141b41ed0(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_141ca0ab0 {
    uint8_t pad00[0x20000];
    StreamRequest_141ca0ab0 aRequests[1];
    uint8_t padMid[0xc03c0];
    CArgs_141ca0ab0 aArgs[8192];
    LightLock_141ca0ab0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_141ca0ab0* pBestNode;
    StreamRequest_141ca0ab0* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_141ca0ab0* PopBestRequest(CArgs_141ca0ab0* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x141ca0ab0
Entry_141ca0ab0* Streamer_141ca0ab0::PopBestRequest(CArgs_141ca0ab0* apArgs) {
    Entry_141ca0ab0* pResult = 0;
    StreamRequest_141ca0ab0* pDeadHead = 0;

    FUN_140109740(this, &pDeadHead);
    do {
        {
            AutoLightLock_141ca0ab0 guard(kLock);
            StreamRequest_141ca0ab0* pReq = FUN_141ca0f30(this, &pDeadHead);
            if (pReq) {
                pResult = pReq->pEntry;
                *apArgs = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_141ca0ab0* right = pReq->pRight;
                    StreamRequest_141ca0ab0* cur = pReq;
                    StreamRequest_141ca0ab0* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_141ca0ab0* parent = (StreamRequest_141ca0ab0*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_141ca0ab0*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                FUN_14010c950(pReq);
                StreamRequest_141ca0ab0** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_141ca0ab0* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && FUN_140109740(this, &pDeadHead));

    FUN_14010c740(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_141ca0ab0

// @f4 0x141ca0c60
namespace f4m_141ca0c60 {
class BSShaderData;
namespace BSMaterialDB { struct DBTraits; }
namespace BSStringPool { struct Entry; }

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    BSStringPool::Entry* pData;
};

namespace BSResource {
template <class Storage, class Args> class Entry;
template <class Traits> class EntryDB;

template <class Traits, class Database> struct EntryDBTraits {
    struct CArgs {
        CArgs() : args() {}

        bool args;
        BSFixedString name;
    };
};

template <class E, class Database> class RHandleType {
public:
    typedef E EntryType;
    typedef Database DBType;
};

template <class Handle, unsigned Capacity> class Streamer {
public:
    typedef typename Handle::EntryType EntryType;
    typedef typename Handle::DBType Database;
    EntryType* PopRequestIfSameOrBetter(unsigned int priority, typename Database::CArgs& args);

private:
    EntryType* requestTable[2 * Capacity];
};

template <class Traits> class EntryDBBase;

template <> class EntryDB<BSMaterialDB::DBTraits> {
public:
    typedef EntryDBTraits<BSMaterialDB::DBTraits, EntryDB>::CArgs CArgs;
};

typedef EntryDB<BSMaterialDB::DBTraits> MaterialDB;
typedef EntryDBTraits<BSMaterialDB::DBTraits, MaterialDB> MaterialTraits;
typedef Entry<BSShaderData*, MaterialTraits::CArgs> MaterialEntry;
typedef RHandleType<MaterialEntry, MaterialDB> MaterialHandle;

template <> class EntryDBBase<MaterialTraits> {
protected:
    bool PopIfSameOrBetter(unsigned int priority, bool keepResource);

private:
    bool LoadEntryFromQueue(MaterialEntry* entry, const MaterialTraits::CArgs& args, bool keepResource);

    unsigned char entryIndex[0x100];
    Streamer<MaterialHandle, 8192> streamer;
};

// src: PC_PDB_2019 0x141ca0c60
bool EntryDBBase<MaterialTraits>::PopIfSameOrBetter(unsigned int priority, bool keepResource)
{
    MaterialTraits::CArgs args;
    MaterialEntry* entry = streamer.PopRequestIfSameOrBetter(priority, args);
    bool popped = entry != nullptr;
    if (popped && !LoadEntryFromQueue(entry, args, keepResource)) {
        entry = streamer.PopRequestIfSameOrBetter(priority, args);
        while (entry) {
            if (LoadEntryFromQueue(entry, args, keepResource))
                break;
            entry = streamer.PopRequestIfSameOrBetter(priority, args);
        }
    }
    return popped;
}
}
}   // namespace f4m_141ca0c60

// @f4 0x141ca0d40
namespace f4m_141ca0d40 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_141ca0d40 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_141ca0d40 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_141ca0d40* pLeft;
    StreamRequest_141ca0d40* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_141ca0d40** ppSlot;
    Entry_141ca0d40* pEntry;
};

struct LightLock_141ca0d40 {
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

struct AutoLightLock_141ca0d40 {
    LightLock_141ca0d40* pLock;
    explicit AutoLightLock_141ca0d40(LightLock_141ca0d40& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_141ca0d40() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_141ca0d40 {
    const char* pData;
    BSFixedString_141ca0d40& operator=(const BSFixedString_141ca0d40& rhs);
};

struct CArgs_141ca0d40 {
    uint8_t bFlag;
    BSFixedString_141ca0d40 str;
};

} // namespace BSResource

extern bool FUN_140109740(void* streamer, BSResource::StreamRequest_141ca0d40** appDeadHead);
extern BSResource::StreamRequest_141ca0d40* FUN_141ca0f30(void* streamer, BSResource::StreamRequest_141ca0d40** appDeadHead);
extern void* FUN_141b41ed0(void* dst, const void* src);
extern void FUN_14010c950(BSResource::StreamRequest_141ca0d40* pReq);
extern void FUN_14010c740(void* streamer, BSResource::StreamRequest_141ca0d40*& arpDeadHead);

inline BSResource::BSFixedString_141ca0d40& BSResource::BSFixedString_141ca0d40::operator=(const BSResource::BSFixedString_141ca0d40& rhs) {
    FUN_141b41ed0(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_141ca0d40 {
    uint8_t pad00[0x20000];
    StreamRequest_141ca0d40 aRequests[1];
    uint8_t padMid[0xc03c0];
    CArgs_141ca0d40 aArgs[8192];
    LightLock_141ca0d40 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_141ca0d40* pBestNode;
    StreamRequest_141ca0d40* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_141ca0d40* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_141ca0d40* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x141ca0d40
Entry_141ca0d40* Streamer_141ca0d40::PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_141ca0d40* apArgs) {
    Entry_141ca0d40* pResult = 0;
    StreamRequest_141ca0d40* pDeadHead = 0;

    FUN_140109740(this, &pDeadHead);
    do {
        {
            AutoLightLock_141ca0d40 guard(kLock);
            StreamRequest_141ca0d40* pReq = FUN_141ca0f30(this, &pDeadHead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= auiPriority) {
                pResult = pReq->pEntry;
                *apArgs = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_141ca0d40* right = pReq->pRight;
                    StreamRequest_141ca0d40* cur = pReq;
                    StreamRequest_141ca0d40* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_141ca0d40* parent = (StreamRequest_141ca0d40*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_141ca0d40*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                FUN_14010c950(pReq);
                StreamRequest_141ca0d40** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_141ca0d40* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && FUN_140109740(this, &pDeadHead));

    FUN_14010c740(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_141ca0d40
