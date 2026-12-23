// src/f4staging/f4blk_142110000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142118580
namespace f4m_142118580 {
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

namespace ScaleformFile {
struct FileData;
struct DBTraits {
    typedef FileData* DataType;
    struct ArgsType {
        BSFixedString RealPath;
    };
    static void Create(
        BSTSmartPointer<BSResource::Stream>& aspStream,
        const char* apName,
        const ArgsType& arArgs,
        DataType& arData);
};
}  // namespace ScaleformFile

namespace BSResource {
template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil, public Traits::UDBTraits {
    typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;

    __declspec(align(128)) uint64_t ECache[16];
    uint64_t EStreamer[240];
    EntryBucketQueue<EntryType, 2> LoadQueue;

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const typename Traits::CArgs& arArgs, bool abSkipIfBusy);
};
}  // namespace BSResource

// src: PC_PDB_2019 0x142118580
template <>
bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> > >::LoadEntryFromQueue(
    EntryType* apEntry,
    const BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs& arArgs,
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
        ScaleformFile::DBTraits::Create(pcurr, pName, arArgs.UserArgs, apEntry->Data);
        if (PostLoadEntryFromQueueAction(apEntry) == kRequeue) {
            LoadQueue.Push(apEntry);
        }
        bLoaded = true;
    }
    return bLoaded;
}
}   // namespace f4m_142118580

// @f4 0x1421188a0
namespace f4m_1421188a0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1421188a0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1421188a0 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_1421188a0* pLeft;
    StreamRequest_1421188a0* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_1421188a0** ppSlot;
    Entry_1421188a0* pEntry;
};

struct LightLock_1421188a0 {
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

struct AutoLightLock_1421188a0 {
    LightLock_1421188a0* pLock;
    explicit AutoLightLock_1421188a0(LightLock_1421188a0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1421188a0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_1421188a0 {
    const char* pData;
    BSFixedString_1421188a0& operator=(const BSFixedString_1421188a0& rhs);
};

struct CArgs_1421188a0 {
    BSFixedString_1421188a0 str0;
    BSFixedString_1421188a0 str1;
};

} // namespace BSResource

extern bool FUN_142117910(void* streamer, BSResource::StreamRequest_1421188a0** appDeadHead);
extern BSResource::StreamRequest_1421188a0* FUN_142118d30(void* streamer, BSResource::StreamRequest_1421188a0** appDeadHead);
extern void* FUN_141b41ed0(void* dst, const void* src);
extern void FUN_142119650(BSResource::StreamRequest_1421188a0* pReq);
extern void FUN_142119530(void* streamer, BSResource::StreamRequest_1421188a0*& arpDeadHead);

inline BSResource::BSFixedString_1421188a0& BSResource::BSFixedString_1421188a0::operator=(const BSResource::BSFixedString_1421188a0& rhs) {
    FUN_141b41ed0(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_1421188a0 {
    uint8_t pad00[0x80];
    StreamRequest_1421188a0 aRequests[1];
    uint8_t padMid[0x540];
    CArgs_1421188a0 aArgs[8];
    LightLock_1421188a0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1421188a0* pBestNode;
    StreamRequest_1421188a0* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_1421188a0* PopBestRequest(CArgs_1421188a0* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x1421188a0
Entry_1421188a0* Streamer_1421188a0::PopBestRequest(CArgs_1421188a0* apArgs) {
    Entry_1421188a0* pResult = 0;
    StreamRequest_1421188a0* pDeadHead = 0;

    FUN_142117910(this, &pDeadHead);
    do {
        {
            AutoLightLock_1421188a0 guard(kLock);
            StreamRequest_1421188a0* pReq = FUN_142118d30(this, &pDeadHead);
            if (pReq) {
                pResult = pReq->pEntry;
                *apArgs = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_1421188a0* right = pReq->pRight;
                    StreamRequest_1421188a0* cur = pReq;
                    StreamRequest_1421188a0* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_1421188a0* parent = (StreamRequest_1421188a0*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_1421188a0*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                FUN_142119650(pReq);
                StreamRequest_1421188a0** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_1421188a0* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && FUN_142117910(this, &pDeadHead));

    FUN_142119530(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_1421188a0

// @f4 0x142118a60
namespace f4m_142118a60 {
// src: PC_PDB_2019 0x142118a60
// Pops queued Scaleform file requests at or above the given priority and loads them, stopping at the first one
// that is not loaded yet (or when the queue runs dry); returns whether anything was popped.

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

namespace ScaleformFile
{
struct FileData;

struct DBTraits
{
};
}

namespace BSResource
{
template <class Traits>
class EntryDB;

template <class Traits, class DB>
struct EntryDBTraits
{
    struct CArgs
    {
        BSFixedString Name;
        BSFixedString Path;
    };
};

template <class T, class Args>
class Entry
{
public:
    typedef Args ArgsType;
};

template <class E, class DB>
class RHandleType
{
public:
    typedef E EntryType;
};

template <class H, int N>
class Streamer
{
public:
    typename H::EntryType* PopRequestIfSameOrBetter(unsigned int aPriority,
                                                    typename H::EntryType::ArgsType& arArgs);
};

typedef EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> > ScaleformDBTraits;
typedef Entry<ScaleformFile::FileData*, ScaleformDBTraits::CArgs> ScaleformEntry;
typedef Streamer<RHandleType<ScaleformEntry, EntryDB<ScaleformFile::DBTraits> >, 2> ScaleformStreamer;

template <class Traits>
struct EntryDBBase
{
protected:
    bool PopIfSameOrBetter(unsigned int aPriority, bool abSkipIfBusy);

private:
    bool LoadEntryFromQueue(ScaleformEntry* apEntry, const ScaleformDBTraits::CArgs& arArgs, bool abSkipIfBusy);

    uint8_t unk000[0x100];
    ScaleformStreamer EStreamer;
};

template <>
bool EntryDBBase<ScaleformDBTraits>::PopIfSameOrBetter(unsigned int aPriority, bool abSkipIfBusy)
{
    ScaleformDBTraits::CArgs cargs;
    ScaleformEntry* pEntry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs);
    bool bResult = pEntry != 0;
    if (bResult && !LoadEntryFromQueue(pEntry, cargs, abSkipIfBusy))
    {
        for (pEntry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs); pEntry;
             pEntry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs))
        {
            if (LoadEntryFromQueue(pEntry, cargs, abSkipIfBusy))
                break;
        }
    }
    return bResult;
}
}
}   // namespace f4m_142118a60

// @f4 0x142118b60
namespace f4m_142118b60 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_142118b60 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_142118b60 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_142118b60* pLeft;
    StreamRequest_142118b60* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_142118b60** ppSlot;
    Entry_142118b60* pEntry;
};

struct LightLock_142118b60 {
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

struct AutoLightLock_142118b60 {
    LightLock_142118b60* pLock;
    explicit AutoLightLock_142118b60(LightLock_142118b60& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_142118b60() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_142118b60 {
    const char* pData;
    BSFixedString_142118b60& operator=(const BSFixedString_142118b60& rhs);
};

struct CArgs_142118b60 {
    BSFixedString_142118b60 str0;
    BSFixedString_142118b60 str1;
};

} // namespace BSResource

extern bool FUN_142117910(void* streamer, BSResource::StreamRequest_142118b60** appDeadHead);
extern BSResource::StreamRequest_142118b60* FUN_142118d30(void* streamer, BSResource::StreamRequest_142118b60** appDeadHead);
extern void* FUN_141b41ed0(void* dst, const void* src);
extern void FUN_142119650(BSResource::StreamRequest_142118b60* pReq);
extern void FUN_142119530(void* streamer, BSResource::StreamRequest_142118b60*& arpDeadHead);

inline BSResource::BSFixedString_142118b60& BSResource::BSFixedString_142118b60::operator=(const BSResource::BSFixedString_142118b60& rhs) {
    FUN_141b41ed0(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_142118b60 {
    uint8_t pad00[0x80];
    StreamRequest_142118b60 aRequests[1];
    uint8_t padMid[0x540];
    CArgs_142118b60 aArgs[8];
    LightLock_142118b60 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_142118b60* pBestNode;
    StreamRequest_142118b60* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_142118b60* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_142118b60* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x142118b60
Entry_142118b60* Streamer_142118b60::PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_142118b60* apArgs) {
    Entry_142118b60* pResult = 0;
    StreamRequest_142118b60* pDeadHead = 0;

    FUN_142117910(this, &pDeadHead);
    do {
        {
            AutoLightLock_142118b60 guard(kLock);
            StreamRequest_142118b60* pReq = FUN_142118d30(this, &pDeadHead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= auiPriority) {
                pResult = pReq->pEntry;
                *apArgs = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_142118b60* right = pReq->pRight;
                    StreamRequest_142118b60* cur = pReq;
                    StreamRequest_142118b60* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_142118b60* parent = (StreamRequest_142118b60*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_142118b60*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                FUN_142119650(pReq);
                StreamRequest_142118b60** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_142118b60* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && FUN_142117910(this, &pDeadHead));

    FUN_142119530(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_142118b60
