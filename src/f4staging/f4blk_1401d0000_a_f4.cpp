// src/f4staging/f4blk_1401d0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1401da1e0
namespace f4m_1401da1e0 {
// src: PDB 1.10.155

class BSFixedString {
public:
    const char* data;
    BSFixedString();
    ~BSFixedString();
};

class LipSynchAnim;
struct LipSynchAnimDB {
    struct DBTraits {};
};

namespace BSResource {
struct EntryBase {};

template <class DBTraitsT>
class EntryDB {};

template <class DBTraitsT, class EntryDBT>
struct EntryDBTraits {
    struct CArgs {
        uint64_t unk00;
        BSFixedString name;
    };
};

template <class DataT, class ArgsT>
class Entry : public EntryBase {};

template <class EntryT, class EntryDBT>
class RHandleType {};

template <class HandleT, unsigned int N>
class Streamer {
public:
    typedef Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits>>::CArgs> EntryT;
    typedef EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits>>::CArgs ArgsT;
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

template <class TraitsT>
class EntryDBBase {
public:
    typedef Entry<LipSynchAnim*, typename TraitsT::CArgs> EntryT;
    uint8_t unk00[0x100];
    Streamer<RHandleType<EntryT, EntryDB<LipSynchAnimDB::DBTraits>>, 64> streamer;
    uint8_t unk101[0x2600 - 0x101];
    struct Queues {
        EntryQueue<EntryT> q[2];
        volatile uint32_t cur;
        __forceinline EntryQueue<EntryT>& Next() { uint32_t s = cur + 1U; return q[static_cast<size_t>(s) & 1U]; }
    } queues;

    void EmptyLoadQueue_1401da1e0();
};
}

template <>
void BSResource::EntryDBBase<BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits>>>::EmptyLoadQueue_1401da1e0() {
    typedef EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits>>::CArgs ArgsT;
    ArgsT args;
    while (EntryT* entry = streamer.PopBestRequest(args)) {
        if (EntryDBBaseUtil::TryFailEntryAction(entry) == EntryDBBaseUtil::kAction1) {
            queues.Next().Push(entry);
        }
    }
}
}   // namespace f4m_1401da1e0

// @f4 0x1401da780
namespace f4m_1401da780 {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* data;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apPtr) {
        if (apPtr->DecRef() == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : _p(0) {}
    ~BSTSmartPointer() {
        if (_p) {
            RefManager::Release(_p);
        }
    }
    T* operator->() const { return _p; }
    T* _p;
};

namespace BSResource {

class StreamBase {
public:
    virtual ~StreamBase();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual bool DoGetName(BSFixedString& arOut) const;

    uint32_t DecRef() {
        uint32_t cur = uiFlags;
        uint32_t prev;
        uint32_t next;
        do {
            prev = cur;
            next = cur - 0x1000;
            cur = static_cast<uint32_t>(_InterlockedCompareExchange(
                &uiFlags,
                static_cast<long>(next),
                static_cast<long>(prev)));
        } while (cur != prev);
        return next & 0xFFFFF000U;
    }

    uint32_t uiTotalSize;
    volatile long uiFlags;
};

class Stream : public StreamBase {};

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct EntryBase {
    ID NameID;
    volatile uint32_t Ctrl;
    BSTSmartPointer<Stream> pStream;
};

template <class DataT, class CArgsT>
class Entry : public EntryBase {
public:
    Entry* pNext;
    DataT Data;
    uint32_t UserFlags;
};

template <class EntryT>
struct EntryQueue {
    void Push(EntryT* apEntry);

    uint32_t Lock;
    EntryT* pHead;
    EntryT** ppTail;
};

template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};

struct EntryDBBaseUtil {
    enum LoadFromQueueAction : int32_t {
        kNone = 0,
        kRequeue = 1,
        kLoad = 2
    };

    LoadFromQueueAction LoadEntryFromQueueAction(
        const char* apName,
        EntryBase* apEntry,
        BSTSmartPointer<Stream>& aspStream,
        bool abAllowCancel);
    static LoadFromQueueAction PostLoadEntryFromQueueAction(EntryBase* apEntry);

    void* pRootLocation;
    uint32_t ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

template <class Traits>
class EntryDB;

template <class UTraits, class DB>
struct EntryDBTraits {
    typedef UTraits UDBTraits;
    typedef typename UTraits::DataType DataType;

    struct CArgs {
        typename UTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
};

}  // namespace BSResource

class BSIStream {
public:
    BSIStream(const BSTSmartPointer<BSResource::Stream>& aspStream, bool abFlag);
    virtual ~BSIStream();
    uint64_t streamData[3];
};

class LipSynchAnim {
public:
    static LipSynchAnim* LoadFromStream(BSIStream& arStream);
};

namespace LipSynchAnimDB {
struct DBTraits {
    typedef LipSynchAnim* DataType;
    struct ArgsType {
    };
    static void Create(
        BSTSmartPointer<BSResource::Stream>& aspStream,
        const char*,
        const ArgsType&,
        DataType& arData) {
        BSIStream kStream(aspStream, true);
        arData = LipSynchAnim::LoadFromStream(kStream);
    }
};
}  // namespace LipSynchAnimDB

namespace BSResource {
template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil, public Traits::UDBTraits {
    typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;

    __declspec(align(128)) uint64_t ECache[16];
    uint64_t EStreamer[1184];
    EntryBucketQueue<EntryType, 2> LoadQueue;

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const typename Traits::CArgs& arArgs, bool abSkipIfBusy);
};
}  // namespace BSResource

// src: PC_PDB_2019 0x1401da780
template <>
bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> > >::LoadEntryFromQueue(
    EntryType* apEntry,
    const BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs& arArgs,
    bool abSkipIfBusy) {
    BSTSmartPointer<Stream> pcurr;
    const char* pName = arArgs.NameText.QString();
    bool bLoaded = false;
    LoadFromQueueAction eAction = LoadEntryFromQueueAction(pName, apEntry, pcurr, abSkipIfBusy);
    if (eAction == kRequeue) {
        LoadQueue.Push(apEntry);
    } else if (eAction == kLoad) {
        BSFixedString streamName;
        if (!pName && pcurr->DoGetName(streamName)) {
            pName = streamName.QString();
        }
        LipSynchAnimDB::DBTraits::Create(pcurr, pName, arArgs.UserArgs, apEntry->Data);
        if (PostLoadEntryFromQueueAction(apEntry) == kRequeue) {
            LoadQueue.Push(apEntry);
        }
        bLoaded = true;
    }
    return bLoaded;
}
}   // namespace f4m_1401da780

// @f4 0x1401daaa0
namespace f4m_1401daaa0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1401daaa0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1401daaa0 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_1401daaa0* pLeft;
    StreamRequest_1401daaa0* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_1401daaa0** ppSlot;
    Entry_1401daaa0* pEntry;
};

struct LightLock_1401daaa0 {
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

struct AutoLightLock_1401daaa0 {
    LightLock_1401daaa0* pLock;
    explicit AutoLightLock_1401daaa0(LightLock_1401daaa0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1401daaa0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_1401daaa0 {
    const char* pData;
    BSFixedString_1401daaa0& operator=(const BSFixedString_1401daaa0& rhs);
};

struct CArgs_1401daaa0 {
    uint64_t pad0;
    BSFixedString_1401daaa0 str;
};

} // namespace BSResource

extern bool FUN_1401d9d10(void* streamer, BSResource::StreamRequest_1401daaa0** appDeadHead);
extern BSResource::StreamRequest_1401daaa0* FUN_1401daf10(void* streamer, BSResource::StreamRequest_1401daaa0** appDeadHead);
extern void* FUN_141b41ed0(void* dst, const void* src);
extern void FUN_1401db4d0(BSResource::StreamRequest_1401daaa0* pReq);
extern void FUN_1401db3e0(void* streamer, BSResource::StreamRequest_1401daaa0*& arpDeadHead);

inline BSResource::BSFixedString_1401daaa0& BSResource::BSFixedString_1401daaa0::operator=(const BSResource::BSFixedString_1401daaa0& rhs) {
    FUN_141b41ed0(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_1401daaa0 {
    uint8_t pad00[0x400];
    StreamRequest_1401daaa0 aRequests[1];
    uint8_t padMid[0x1bc0];
    CArgs_1401daaa0 aArgs[64];
    LightLock_1401daaa0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1401daaa0* pBestNode;
    StreamRequest_1401daaa0* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_1401daaa0* PopBestRequest(CArgs_1401daaa0* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x1401daaa0
Entry_1401daaa0* Streamer_1401daaa0::PopBestRequest(CArgs_1401daaa0* apArgs) {
    Entry_1401daaa0* pResult = 0;
    StreamRequest_1401daaa0* pDeadHead = 0;

    FUN_1401d9d10(this, &pDeadHead);
    do {
        {
            AutoLightLock_1401daaa0 guard(kLock);
            StreamRequest_1401daaa0* pReq = FUN_1401daf10(this, &pDeadHead);
            if (pReq) {
                pResult = pReq->pEntry;
                apArgs->str = aArgs[(uint32_t)(pReq - aRequests)].str;
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_1401daaa0* right = pReq->pRight;
                    StreamRequest_1401daaa0* cur = pReq;
                    StreamRequest_1401daaa0* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_1401daaa0* parent = (StreamRequest_1401daaa0*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_1401daaa0*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                FUN_1401db4d0(pReq);
                StreamRequest_1401daaa0** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_1401daaa0* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && FUN_1401d9d10(this, &pDeadHead));

    FUN_1401db3e0(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_1401daaa0

// @f4 0x1401dad30
namespace f4m_1401dad30 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1401dad30 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1401dad30 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_1401dad30* pLeft;
    StreamRequest_1401dad30* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_1401dad30** ppSlot;
    Entry_1401dad30* pEntry;
};

struct LightLock_1401dad30 {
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

struct AutoLightLock_1401dad30 {
    LightLock_1401dad30* pLock;
    explicit AutoLightLock_1401dad30(LightLock_1401dad30& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1401dad30() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_1401dad30 {
    const char* pData;
    BSFixedString_1401dad30& operator=(const BSFixedString_1401dad30& rhs);
};

struct CArgs_1401dad30 {
    uint64_t pad0;
    BSFixedString_1401dad30 str;
};

} // namespace BSResource

extern bool FUN_1401d9d10(void* streamer, BSResource::StreamRequest_1401dad30** appDeadHead);
extern BSResource::StreamRequest_1401dad30* FUN_1401daf10(void* streamer, BSResource::StreamRequest_1401dad30** appDeadHead);
extern void* FUN_141b41ed0(void* dst, const void* src);
extern void FUN_1401db4d0(BSResource::StreamRequest_1401dad30* pReq);
extern void FUN_1401db3e0(void* streamer, BSResource::StreamRequest_1401dad30*& arpDeadHead);

inline BSResource::BSFixedString_1401dad30& BSResource::BSFixedString_1401dad30::operator=(const BSResource::BSFixedString_1401dad30& rhs) {
    FUN_141b41ed0(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_1401dad30 {
    uint8_t pad00[0x400];
    StreamRequest_1401dad30 aRequests[1];
    uint8_t padMid[0x1bc0];
    CArgs_1401dad30 aArgs[64];
    LightLock_1401dad30 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1401dad30* pBestNode;
    StreamRequest_1401dad30* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_1401dad30* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_1401dad30* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x1401dad30
Entry_1401dad30* Streamer_1401dad30::PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_1401dad30* apArgs) {
    Entry_1401dad30* pResult = 0;
    StreamRequest_1401dad30* pDeadHead = 0;

    FUN_1401d9d10(this, &pDeadHead);
    do {
        {
            AutoLightLock_1401dad30 guard(kLock);
            StreamRequest_1401dad30* pReq = FUN_1401daf10(this, &pDeadHead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= auiPriority) {
                pResult = pReq->pEntry;
                apArgs->str = aArgs[(uint32_t)(pReq - aRequests)].str;
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_1401dad30* right = pReq->pRight;
                    StreamRequest_1401dad30* cur = pReq;
                    StreamRequest_1401dad30* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_1401dad30* parent = (StreamRequest_1401dad30*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_1401dad30*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                FUN_1401db4d0(pReq);
                StreamRequest_1401dad30** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_1401dad30* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && FUN_1401d9d10(this, &pDeadHead));

    FUN_1401db3e0(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_1401dad30
