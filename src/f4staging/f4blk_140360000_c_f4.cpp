// src/f4staging/f4blk_140360000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14036c280
namespace f4m_14036c280 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_14036c280 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_14036c280 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_14036c280* pLeft;
    StreamRequest_14036c280* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_14036c280** ppSlot;
    Entry_14036c280* pEntry;
};

struct LightLock_14036c280 {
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

struct AutoLightLock_14036c280 {
    LightLock_14036c280* pLock;
    explicit AutoLightLock_14036c280(LightLock_14036c280& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_14036c280() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_14036c280 {
    const char* pData;
    BSFixedString_14036c280& operator=(const BSFixedString_14036c280& rhs);
};

struct CArgs_14036c280 {
    uint64_t pad0;
    BSFixedString_14036c280 str;
};

} // namespace BSResource

extern bool FUN_140368eb0(void* streamer, BSResource::StreamRequest_14036c280** appDeadHead);
extern BSResource::StreamRequest_14036c280* FUN_14036cfb0(void* streamer, BSResource::StreamRequest_14036c280** appDeadHead);
extern void* FUN_141b41ed0(void* dst, const void* src);
extern void FUN_14036e8d0(BSResource::StreamRequest_14036c280* pReq);
extern void FUN_14036e750(void* streamer, BSResource::StreamRequest_14036c280*& arpDeadHead);

inline BSResource::BSFixedString_14036c280& BSResource::BSFixedString_14036c280::operator=(const BSResource::BSFixedString_14036c280& rhs) {
    FUN_141b41ed0(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_14036c280 {
    uint8_t pad00[0x80];
    StreamRequest_14036c280 aRequests[1];
    uint8_t padMid[0x540];
    CArgs_14036c280 aArgs[8];
    LightLock_14036c280 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_14036c280* pBestNode;
    StreamRequest_14036c280* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_14036c280* PopBestRequest(CArgs_14036c280* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x14036c280
Entry_14036c280* Streamer_14036c280::PopBestRequest(CArgs_14036c280* apArgs) {
    Entry_14036c280* pResult = 0;
    StreamRequest_14036c280* pDeadHead = 0;

    FUN_140368eb0(this, &pDeadHead);
    do {
        {
            AutoLightLock_14036c280 guard(kLock);
            StreamRequest_14036c280* pReq = FUN_14036cfb0(this, &pDeadHead);
            if (pReq) {
                pResult = pReq->pEntry;
                apArgs->str = aArgs[(uint32_t)(pReq - aRequests)].str;
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_14036c280* right = pReq->pRight;
                    StreamRequest_14036c280* cur = pReq;
                    StreamRequest_14036c280* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_14036c280* parent = (StreamRequest_14036c280*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_14036c280*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                FUN_14036e8d0(pReq);
                StreamRequest_14036c280** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_14036c280* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && FUN_140368eb0(this, &pDeadHead));

    FUN_14036e750(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_14036c280

// @f4 0x14036c420
namespace f4m_14036c420 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_14036c420 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_14036c420 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_14036c420* pLeft;
    StreamRequest_14036c420* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_14036c420** ppSlot;
    Entry_14036c420* pEntry;
};

struct LightLock_14036c420 {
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

struct AutoLightLock_14036c420 {
    LightLock_14036c420* pLock;
    explicit AutoLightLock_14036c420(LightLock_14036c420& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_14036c420() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_14036c420 {
    const char* pData;
    BSFixedString_14036c420& operator=(const BSFixedString_14036c420& rhs);
};

struct Sub24_14036c420 {
    uint64_t raw[3];
    Sub24_14036c420& operator=(const Sub24_14036c420& rhs);
};

struct CArgs_14036c420 {
    Sub24_14036c420 sub;
    BSFixedString_14036c420 str;
};

} // namespace BSResource

extern bool FUN_1400edd10(void* streamer, BSResource::StreamRequest_14036c420** appDeadHead);
extern BSResource::StreamRequest_14036c420* FUN_14036d0e0(void* streamer, BSResource::StreamRequest_14036c420** appDeadHead);
extern void* FUN_141b41ed0(void* dst, const void* src);
extern void* FUN_14035c130(void* dst, const void* src);
extern void FUN_1400f2300(BSResource::StreamRequest_14036c420* pReq);
extern void FUN_1400f1f00(void* streamer, BSResource::StreamRequest_14036c420*& arpDeadHead);

inline BSResource::BSFixedString_14036c420& BSResource::BSFixedString_14036c420::operator=(const BSResource::BSFixedString_14036c420& rhs) {
    FUN_141b41ed0(this, &rhs);
    return *this;
}
inline BSResource::Sub24_14036c420& BSResource::Sub24_14036c420::operator=(const BSResource::Sub24_14036c420& rhs) {
    FUN_14035c130(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_14036c420 {
    uint8_t pad00[0x10000];
    StreamRequest_14036c420 aRequests[1];
    uint8_t padMid[0x603c0];
    CArgs_14036c420 aArgs[4096];
    LightLock_14036c420 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_14036c420* pBestNode;
    StreamRequest_14036c420* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_14036c420* PopBestRequest(CArgs_14036c420* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x14036c420
Entry_14036c420* Streamer_14036c420::PopBestRequest(CArgs_14036c420* apArgs) {
    Entry_14036c420* pResult = 0;
    StreamRequest_14036c420* pDeadHead = 0;

    FUN_1400edd10(this, &pDeadHead);
    do {
        {
            AutoLightLock_14036c420 guard(kLock);
            StreamRequest_14036c420* pReq = FUN_14036d0e0(this, &pDeadHead);
            if (pReq) {
                pResult = pReq->pEntry;
                *apArgs = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_14036c420* right = pReq->pRight;
                    StreamRequest_14036c420* cur = pReq;
                    StreamRequest_14036c420* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_14036c420* parent = (StreamRequest_14036c420*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_14036c420*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                FUN_1400f2300(pReq);
                StreamRequest_14036c420** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_14036c420* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && FUN_1400edd10(this, &pDeadHead));

    FUN_1400f1f00(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_14036c420

// @f4 0x14036c5e0
namespace f4m_14036c5e0 {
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

namespace BGSCombinedCellGeometryDB
{
    class Data;

    struct DBTraits
    {
        typedef Data* Value_t;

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
        Streamer<typename Traits::Handle_t, 2> EStreamer;  // 0x100
    };
}

// src: PC_PDB_2019 0x14036c5e0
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
    BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits, BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits > > >::
    PopIfSameOrBetter(uint32_t aPriority, bool abSkipIfBusy);
}   // namespace f4m_14036c5e0

// @f4 0x14036c6d0
namespace f4m_14036c6d0 {
// Layouts from PC_PDB_2019 (credit mathisto). Only what this function touches is modelled.

// BSFixedString.h is layout only (members not declared yet, Q5 flag-only): private copy with ctor/dtor.
namespace BSStringPool { class Entry; }
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

// bsmain/iomanager.h
class IOTask {
public:
    virtual ~IOTask();
    void DecRefCount() {
        int iNewCount = _InterlockedDecrement((long*)&iRefCount);
        if (iNewCount == 0)
            delete this;
    }
    uint64_t iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    int iRefCount;
    int eState;
    bool bPausable;
};

// bsmain/queuedfiles.h
class QueuedChildren;
template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { T* pObject = m_pObject; if (pObject) pObject->DecRefCount(); }
    T* m_pObject;
};

class QueuedFile : public IOTask {
public:
    int eContext;
    NiPointer<QueuedFile> spParent;
    QueuedChildren* pChildren;
    unsigned int uiState;
};

enum ENUM_LOD_MULT {};   // enumerators not in the PDB facts; only the zero default is used

namespace BSModelDB {
struct DBTraits {
    struct ArgsType {
        ArgsType()
            : eLODFadeMult(static_cast<ENUM_LOD_MULT>(0)), uiLoadLevel(0), bPrepareAfterLoad(true), bFaceGenModel(false),
              bUseErrorMarker(true), bPerformProcess(true), bCreateFadeNode(false), bLoadTextures(true) {}
        ENUM_LOD_MULT eLODFadeMult;
        unsigned int uiLoadLevel;
        bool bPrepareAfterLoad : 1;
        bool bFaceGenModel : 1;
        bool bUseErrorMarker : 1;
        bool bPerformProcess : 1;
        bool bCreateFadeNode : 1;
        bool bLoadTextures : 1;
    };
};
}

class BGSCombinedCellGeometryDB {
public:
    // LoadTask's own bases (QueuedHandles .. BSQueuedResourceCollectionBase) add nothing this function reads.
    class LoadTask : public QueuedFile {};
    struct ModelDB {
        struct DBTraits {
            struct StorageType;
            struct ArgsType : BSModelDB::DBTraits::ArgsType {
                NiPointer<LoadTask> spOwner;
            };
        };
    };
};

namespace BSResource {
class Location;

struct EntryDBBaseUtil {
    Location* pRootLocation;
    unsigned int ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

template <class Traits> class EntryDB;
template <class Storage, class Args> class Entry;
template <class EntryT, class DB> class RHandleType;
template <class Handle, unsigned int N> class Streamer;
template <class Traits, class DB> struct EntryDBTraits;
template <class Traits> struct EntryDBBase;

typedef BGSCombinedCellGeometryDB::ModelDB::DBTraits CCGModelTraits;
typedef EntryDB<CCGModelTraits> CCGModelDB;

template <> struct EntryDBTraits<CCGModelTraits, CCGModelDB> {
    struct CArgs {
        CCGModelTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
};

typedef EntryDBTraits<CCGModelTraits, CCGModelDB> CCGEntryTraits;
typedef Entry<CCGModelTraits::StorageType, CCGEntryTraits::CArgs> CCGEntry;

template <> class Streamer<RHandleType<CCGEntry, CCGModelDB>, 4096> {
public:
    CCGEntry* PopRequestIfSameOrBetter(unsigned int aPriority, CCGEntryTraits::CArgs& arArgs);
};

class DAP;
template <class Storage, class Args, class Policy, unsigned int N> struct EntryCacheTraits;
template <class CacheTraits> class REntryCache;

// bsresource/bsresourceentrycache.h: 128 bytes, placed at +128 in EntryDBBase (so 128-byte aligned).
template <> class __declspec(align(128)) REntryCache<EntryCacheTraits<CCGModelTraits::StorageType, CCGEntryTraits::CArgs, DAP, 64> > {
public:
    unsigned int Ctrl;   // BSTAtomicValue<unsigned int volatile> (no header)
    CCGEntry** ppTable;
    unsigned int TableSize;
    unsigned int TombstoneCount;
    unsigned int Active;
    unsigned int MaxActive;
    unsigned int Misses;
};

template <> struct EntryDBBase<CCGEntryTraits> : EntryDBBaseUtil, CCGModelTraits {
    REntryCache<EntryCacheTraits<CCGModelTraits::StorageType, CCGEntryTraits::CArgs, DAP, 64> > ECache;
    Streamer<RHandleType<CCGEntry, CCGModelDB>, 4096> EStreamer;

protected:
    bool PopIfSameOrBetter(unsigned int aPriority, bool abSkipIfBusy);

private:
    bool LoadEntryFromQueue(CCGEntry* apEntry, const CCGEntryTraits::CArgs& arArgs, bool abSkipIfBusy);
};

// src: PC_PDB_2019 0x14036c6d0
bool EntryDBBase<CCGEntryTraits>::PopIfSameOrBetter(unsigned int aPriority, bool abSkipIfBusy) {
    CCGEntryTraits::CArgs cargs;
    CCGEntry* pEntry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs);
    bool bResult = pEntry != 0;
    if (bResult && !LoadEntryFromQueue(pEntry, cargs, abSkipIfBusy)) {
        while ((pEntry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs)) != 0) {
            if (LoadEntryFromQueue(pEntry, cargs, abSkipIfBusy))
                break;
        }
    }
    return bResult;
}
}
}   // namespace f4m_14036c6d0

// @f4 0x14036c7e0
namespace f4m_14036c7e0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_14036c7e0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_14036c7e0 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_14036c7e0* pLeft;
    StreamRequest_14036c7e0* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_14036c7e0** ppSlot;
    Entry_14036c7e0* pEntry;
};

struct LightLock_14036c7e0 {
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

struct AutoLightLock_14036c7e0 {
    LightLock_14036c7e0* pLock;
    explicit AutoLightLock_14036c7e0(LightLock_14036c7e0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_14036c7e0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_14036c7e0 {
    const char* pData;
    BSFixedString_14036c7e0& operator=(const BSFixedString_14036c7e0& rhs);
};

struct CArgs_14036c7e0 {
    uint64_t pad0;
    BSFixedString_14036c7e0 str;
};

} // namespace BSResource

extern bool FUN_140368eb0(void* streamer, BSResource::StreamRequest_14036c7e0** appDeadHead);
extern BSResource::StreamRequest_14036c7e0* FUN_14036cfb0(void* streamer, BSResource::StreamRequest_14036c7e0** appDeadHead);
extern void* FUN_141b41ed0(void* dst, const void* src);
extern void FUN_14036e8d0(BSResource::StreamRequest_14036c7e0* pReq);
extern void FUN_14036e750(void* streamer, BSResource::StreamRequest_14036c7e0*& arpDeadHead);

inline BSResource::BSFixedString_14036c7e0& BSResource::BSFixedString_14036c7e0::operator=(const BSResource::BSFixedString_14036c7e0& rhs) {
    FUN_141b41ed0(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_14036c7e0 {
    uint8_t pad00[0x80];
    StreamRequest_14036c7e0 aRequests[1];
    uint8_t padMid[0x540];
    CArgs_14036c7e0 aArgs[8];
    LightLock_14036c7e0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_14036c7e0* pBestNode;
    StreamRequest_14036c7e0* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_14036c7e0* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_14036c7e0* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x14036c7e0
Entry_14036c7e0* Streamer_14036c7e0::PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_14036c7e0* apArgs) {
    Entry_14036c7e0* pResult = 0;
    StreamRequest_14036c7e0* pDeadHead = 0;

    FUN_140368eb0(this, &pDeadHead);
    do {
        {
            AutoLightLock_14036c7e0 guard(kLock);
            StreamRequest_14036c7e0* pReq = FUN_14036cfb0(this, &pDeadHead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= auiPriority) {
                pResult = pReq->pEntry;
                apArgs->str = aArgs[(uint32_t)(pReq - aRequests)].str;
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_14036c7e0* right = pReq->pRight;
                    StreamRequest_14036c7e0* cur = pReq;
                    StreamRequest_14036c7e0* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_14036c7e0* parent = (StreamRequest_14036c7e0*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_14036c7e0*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                FUN_14036e8d0(pReq);
                StreamRequest_14036c7e0** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_14036c7e0* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && FUN_140368eb0(this, &pDeadHead));

    FUN_14036e750(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_14036c7e0

// @f4 0x14036c9b0
namespace f4m_14036c9b0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_14036c9b0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_14036c9b0 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_14036c9b0* pLeft;
    StreamRequest_14036c9b0* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_14036c9b0** ppSlot;
    Entry_14036c9b0* pEntry;
};

struct LightLock_14036c9b0 {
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

struct AutoLightLock_14036c9b0 {
    LightLock_14036c9b0* pLock;
    explicit AutoLightLock_14036c9b0(LightLock_14036c9b0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_14036c9b0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_14036c9b0 {
    const char* pData;
    BSFixedString_14036c9b0& operator=(const BSFixedString_14036c9b0& rhs);
};

struct Sub24_14036c9b0 {
    uint64_t raw[3];
    Sub24_14036c9b0& operator=(const Sub24_14036c9b0& rhs);
};

struct CArgs_14036c9b0 {
    Sub24_14036c9b0 sub;
    BSFixedString_14036c9b0 str;
};

} // namespace BSResource

extern bool FUN_1400edd10(void* streamer, BSResource::StreamRequest_14036c9b0** appDeadHead);
extern BSResource::StreamRequest_14036c9b0* FUN_14036d0e0(void* streamer, BSResource::StreamRequest_14036c9b0** appDeadHead);
extern void* FUN_141b41ed0(void* dst, const void* src);
extern void* FUN_14035c130(void* dst, const void* src);
extern void FUN_1400f2300(BSResource::StreamRequest_14036c9b0* pReq);
extern void FUN_1400f1f00(void* streamer, BSResource::StreamRequest_14036c9b0*& arpDeadHead);

inline BSResource::BSFixedString_14036c9b0& BSResource::BSFixedString_14036c9b0::operator=(const BSResource::BSFixedString_14036c9b0& rhs) {
    FUN_141b41ed0(this, &rhs);
    return *this;
}
inline BSResource::Sub24_14036c9b0& BSResource::Sub24_14036c9b0::operator=(const BSResource::Sub24_14036c9b0& rhs) {
    FUN_14035c130(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_14036c9b0 {
    uint8_t pad00[0x10000];
    StreamRequest_14036c9b0 aRequests[1];
    uint8_t padMid[0x603c0];
    CArgs_14036c9b0 aArgs[4096];
    LightLock_14036c9b0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_14036c9b0* pBestNode;
    StreamRequest_14036c9b0* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_14036c9b0* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_14036c9b0* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x14036c9b0
Entry_14036c9b0* Streamer_14036c9b0::PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_14036c9b0* apArgs) {
    Entry_14036c9b0* pResult = 0;
    StreamRequest_14036c9b0* pDeadHead = 0;

    FUN_1400edd10(this, &pDeadHead);
    do {
        {
            AutoLightLock_14036c9b0 guard(kLock);
            StreamRequest_14036c9b0* pReq = FUN_14036d0e0(this, &pDeadHead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= auiPriority) {
                pResult = pReq->pEntry;
                *apArgs = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_14036c9b0* right = pReq->pRight;
                    StreamRequest_14036c9b0* cur = pReq;
                    StreamRequest_14036c9b0* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_14036c9b0* parent = (StreamRequest_14036c9b0*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_14036c9b0*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                FUN_1400f2300(pReq);
                StreamRequest_14036c9b0** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_14036c9b0* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && FUN_1400edd10(this, &pDeadHead));

    FUN_1400f1f00(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_14036c9b0
