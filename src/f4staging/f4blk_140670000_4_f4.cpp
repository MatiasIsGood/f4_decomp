// src/f4staging/f4blk_140670000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140674240
namespace f4m_140674240 {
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

namespace BSFaceGenDB {
namespace FG {
class CoordData;
struct DBTraits {
    typedef BSTSmartPointer<CoordData> DataType;
    typedef bool ArgsType;
    static void Create(
        BSTSmartPointer<BSResource::Stream>& aspStream,
        const char* apName,
        bool abArg,
        DataType& arData);
};
}  // namespace FG
}  // namespace BSFaceGenDB

namespace BSResource {
template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil, public Traits::UDBTraits {
    typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;

    __declspec(align(128)) uint64_t ECache[16];
    uint64_t EStreamer[8352];
    EntryBucketQueue<EntryType, 32> LoadQueue;

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const typename Traits::CArgs& arArgs, bool abSkipIfBusy);
};
}  // namespace BSResource

// src: PC_PDB_2019 0x140674240
template <>
bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits, BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > >::LoadEntryFromQueue(
    EntryType* apEntry,
    const BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits, BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs& arArgs,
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
        BSFaceGenDB::FG::DBTraits::Create(pcurr, pName, arArgs.UserArgs, apEntry->Data);
        if (PostLoadEntryFromQueueAction(apEntry) == kRequeue) {
            LoadQueue.Push(apEntry);
        }
        bLoaded = true;
    }
    return bLoaded;
}
}   // namespace f4m_140674240

// @f4 0x140674750
namespace f4m_140674750 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_140674750 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_140674750 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_140674750* pLeft;
    StreamRequest_140674750* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_140674750** ppSlot;
    Entry_140674750* pEntry;
};

struct LightLock_140674750 {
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

struct AutoLightLock_140674750 {
    LightLock_140674750* pLock;
    explicit AutoLightLock_140674750(LightLock_140674750& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_140674750() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_140674750 {
    const char* pData;
    BSFixedString_140674750& operator=(const BSFixedString_140674750& rhs);
};

struct CArgs_140674750 {
    uint8_t bFlag;
    BSFixedString_140674750 str;
};

} // namespace BSResource

extern bool FUN_140672c80(void* streamer, BSResource::StreamRequest_140674750** appDeadHead);
extern BSResource::StreamRequest_140674750* FUN_140675180(void* streamer, BSResource::StreamRequest_140674750** appDeadHead);
extern void* FUN_141b41ed0(void* dst, const void* src);
extern void FUN_140675b30(BSResource::StreamRequest_140674750* pReq);
extern void FUN_140675a40(void* streamer, BSResource::StreamRequest_140674750*& arpDeadHead);

inline BSResource::BSFixedString_140674750& BSResource::BSFixedString_140674750::operator=(const BSResource::BSFixedString_140674750& rhs) {
    FUN_141b41ed0(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_140674750 {
    uint8_t pad00[0x2000];
    StreamRequest_140674750 aRequests[1];
    uint8_t padMid[0xc3c0];
    CArgs_140674750 aArgs[512];
    LightLock_140674750 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_140674750* pBestNode;
    StreamRequest_140674750* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_140674750* PopBestRequest(CArgs_140674750* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x140674750
Entry_140674750* Streamer_140674750::PopBestRequest(CArgs_140674750* apArgs) {
    Entry_140674750* pResult = 0;
    StreamRequest_140674750* pDeadHead = 0;

    FUN_140672c80(this, &pDeadHead);
    do {
        {
            AutoLightLock_140674750 guard(kLock);
            StreamRequest_140674750* pReq = FUN_140675180(this, &pDeadHead);
            if (pReq) {
                pResult = pReq->pEntry;
                *apArgs = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_140674750* right = pReq->pRight;
                    StreamRequest_140674750* cur = pReq;
                    StreamRequest_140674750* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_140674750* parent = (StreamRequest_140674750*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_140674750*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                FUN_140675b30(pReq);
                StreamRequest_140674750** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_140674750* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && FUN_140672c80(this, &pDeadHead));

    FUN_140675a40(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_140674750

// @f4 0x140674900
namespace f4m_140674900 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_140674900 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_140674900 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_140674900* pLeft;
    StreamRequest_140674900* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_140674900** ppSlot;
    Entry_140674900* pEntry;

    inline StreamRequest_140674900* GetRight() { return pRight; }
    inline StreamRequest_140674900* GetParent() { return (StreamRequest_140674900*)(uParent & ~uintptr_t(1)); }
    inline bool HasLeft() { return pLeft != 0; }
    inline StreamRequest_140674900* GetLeft() { return pLeft; }
};

struct LightLock_140674900 {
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

struct AutoLightLock_140674900 {
    LightLock_140674900* pLock;
    explicit AutoLightLock_140674900(LightLock_140674900& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_140674900() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};



struct CArgs_140674900 {
    uint64_t raw[2];
};

} // namespace BSResource

extern bool FUN_1400ede80(void* streamer, BSResource::StreamRequest_140674900** appDeadHead) throw();
extern BSResource::StreamRequest_140674900* FUN_1406752b0(void* streamer, BSResource::StreamRequest_140674900** appDeadHead) throw();
extern BSResource::Entry_140674900* FUN_1400ecef0(void* streamer, BSResource::StreamRequest_140674900* pReq, BSResource::CArgs_140674900* apArgs);
extern void FUN_1400f24a0(BSResource::StreamRequest_140674900* pReq);
extern void FUN_1400f2010(void* streamer, BSResource::StreamRequest_140674900*& arpDeadHead) throw();



namespace BSResource {

struct Streamer_140674900 {
    uint8_t pad00[0x11400];
    LightLock_140674900 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_140674900* pBestNode;
    StreamRequest_140674900* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_140674900* PopBestRequest(CArgs_140674900* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x140674900
Entry_140674900* Streamer_140674900::PopBestRequest(CArgs_140674900* apArgs) {
    Entry_140674900* pResult = 0;
    StreamRequest_140674900* pDeadHead = 0;

    FUN_1400ede80(this, &pDeadHead);
    do {
        {
            AutoLightLock_140674900 guard(kLock);
            StreamRequest_140674900* pReq = FUN_1406752b0(this, &pDeadHead);
            if (pReq) {
                pResult = FUN_1400ecef0(this, pReq, apArgs);
                if (pReq == pBestNode) {
                    StreamRequest_140674900* cur = pReq;
                    StreamRequest_140674900* next = 0;
                    if (pReq->GetRight()) {
                        next = pReq->pRight;
                        while (next->HasLeft()) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_140674900* parent = pReq->GetParent();
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = cur->GetParent();
                            }
                        }
                    }
                    pBestNode = next;
                }
                FUN_1400f24a0(pReq);
                StreamRequest_140674900** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_140674900* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && FUN_1400ede80(this, &pDeadHead));

    FUN_1400f2010(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_140674900

// @f4 0x140674a90
namespace f4m_140674a90 {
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

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer;

namespace BSFaceGenDB
{
    namespace FG
    {
        class CoordData;

        struct DBTraits
        {
            typedef BSTSmartPointer<CoordData, BSTSmartPointerIntrusiveRefCount> Value_t;
            typedef bool ArgsType;
        };
    }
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
        Streamer<typename Traits::Handle_t, 512> EStreamer;  // 0x100
    };
}

// src: PC_PDB_2019 0x140674a90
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
    BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits, BSResource::EntryDB<BSFaceGenDB::FG::DBTraits > > >::
    PopIfSameOrBetter(uint32_t aPriority, bool abSkipIfBusy);
}   // namespace f4m_140674a90

// @f4 0x140674b70
namespace f4m_140674b70 {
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

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer;

namespace BSFaceGenDB
{
    namespace TRI
    {
        class TriData;

        struct DBTraits
        {
            typedef BSTSmartPointer<TriData, BSTSmartPointerIntrusiveRefCount> Value_t;

            struct ArgsType
            {
                // src: PC_PDB_2019 0x1400e9a50
                ArgsType() : uiBaseVertexCount(0), bHair(false), bOverrideBaseVertexCount(false), bHasWrinkleData(false) {}

                BSFixedString WrinkleMapPath;
                uint32_t uiBaseVertexCount;
                bool bHair;
                bool bOverrideBaseVertexCount;
                bool bHasWrinkleData;
            };
        };
    }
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
        Streamer<typename Traits::Handle_t, 512> EStreamer;  // 0x100
    };
}

// src: PC_PDB_2019 0x140674b70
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
    BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits > > >::
    PopIfSameOrBetter(uint32_t aPriority, bool abSkipIfBusy);
}   // namespace f4m_140674b70

// @f4 0x140674dd0
namespace f4m_140674dd0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_140674dd0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_140674dd0 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_140674dd0* pLeft;
    StreamRequest_140674dd0* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_140674dd0** ppSlot;
    Entry_140674dd0* pEntry;
};

struct LightLock_140674dd0 {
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

struct AutoLightLock_140674dd0 {
    LightLock_140674dd0* pLock;
    explicit AutoLightLock_140674dd0(LightLock_140674dd0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_140674dd0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_140674dd0 {
    const char* pData;
    BSFixedString_140674dd0& operator=(const BSFixedString_140674dd0& rhs);
};

struct CArgs_140674dd0 {
    uint8_t bFlag;
    BSFixedString_140674dd0 str;
};

} // namespace BSResource

extern bool FUN_140672c80(void* streamer, BSResource::StreamRequest_140674dd0** appDeadHead);
extern BSResource::StreamRequest_140674dd0* FUN_140675180(void* streamer, BSResource::StreamRequest_140674dd0** appDeadHead);
extern void* FUN_141b41ed0(void* dst, const void* src);
extern void FUN_140675b30(BSResource::StreamRequest_140674dd0* pReq);
extern void FUN_140675a40(void* streamer, BSResource::StreamRequest_140674dd0*& arpDeadHead);

inline BSResource::BSFixedString_140674dd0& BSResource::BSFixedString_140674dd0::operator=(const BSResource::BSFixedString_140674dd0& rhs) {
    FUN_141b41ed0(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_140674dd0 {
    uint8_t pad00[0x2000];
    StreamRequest_140674dd0 aRequests[1];
    uint8_t padMid[0xc3c0];
    CArgs_140674dd0 aArgs[512];
    LightLock_140674dd0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_140674dd0* pBestNode;
    StreamRequest_140674dd0* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_140674dd0* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_140674dd0* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x140674dd0
Entry_140674dd0* Streamer_140674dd0::PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_140674dd0* apArgs) {
    Entry_140674dd0* pResult = 0;
    StreamRequest_140674dd0* pDeadHead = 0;

    FUN_140672c80(this, &pDeadHead);
    do {
        {
            AutoLightLock_140674dd0 guard(kLock);
            StreamRequest_140674dd0* pReq = FUN_140675180(this, &pDeadHead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= auiPriority) {
                pResult = pReq->pEntry;
                *apArgs = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_140674dd0* right = pReq->pRight;
                    StreamRequest_140674dd0* cur = pReq;
                    StreamRequest_140674dd0* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_140674dd0* parent = (StreamRequest_140674dd0*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_140674dd0*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                FUN_140675b30(pReq);
                StreamRequest_140674dd0** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_140674dd0* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && FUN_140672c80(this, &pDeadHead));

    FUN_140675a40(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_140674dd0

// @f4 0x140674fb0
namespace f4m_140674fb0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_140674fb0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_140674fb0 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_140674fb0* pLeft;
    StreamRequest_140674fb0* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_140674fb0** ppSlot;
    Entry_140674fb0* pEntry;

    inline StreamRequest_140674fb0* GetRight() { return pRight; }
    inline StreamRequest_140674fb0* GetParent() { return (StreamRequest_140674fb0*)(uParent & ~uintptr_t(1)); }
    inline bool HasLeft() { return pLeft != 0; }
    inline StreamRequest_140674fb0* GetLeft() { return pLeft; }
};

struct LightLock_140674fb0 {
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

struct AutoLightLock_140674fb0 {
    LightLock_140674fb0* pLock;
    explicit AutoLightLock_140674fb0(LightLock_140674fb0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_140674fb0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};



struct CArgs_140674fb0 {
    uint64_t raw[2];
};

} // namespace BSResource

extern bool FUN_1400ede80(void* streamer, BSResource::StreamRequest_140674fb0** appDeadHead) throw();
extern BSResource::StreamRequest_140674fb0* FUN_1406752b0(void* streamer, BSResource::StreamRequest_140674fb0** appDeadHead) throw();
extern BSResource::Entry_140674fb0* FUN_1400ecef0(void* streamer, BSResource::StreamRequest_140674fb0* pReq, BSResource::CArgs_140674fb0* apArgs);
extern void FUN_1400f24a0(BSResource::StreamRequest_140674fb0* pReq);
extern void FUN_1400f2010(void* streamer, BSResource::StreamRequest_140674fb0*& arpDeadHead) throw();



namespace BSResource {

struct Streamer_140674fb0 {
    uint8_t pad00[0x11400];
    LightLock_140674fb0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_140674fb0* pBestNode;
    StreamRequest_140674fb0* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_140674fb0* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_140674fb0* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x140674fb0
Entry_140674fb0* Streamer_140674fb0::PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_140674fb0* apArgs) {
    Entry_140674fb0* pResult = 0;
    StreamRequest_140674fb0* pDeadHead = 0;

    FUN_1400ede80(this, &pDeadHead);
    do {
        {
            AutoLightLock_140674fb0 guard(kLock);
            StreamRequest_140674fb0* pReq = FUN_1406752b0(this, &pDeadHead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= auiPriority) {
                pResult = FUN_1400ecef0(this, pReq, apArgs);
                if (pReq == pBestNode) {
                    StreamRequest_140674fb0* cur = pReq;
                    StreamRequest_140674fb0* next = 0;
                    if (pReq->GetRight()) {
                        next = pReq->pRight;
                        while (next->HasLeft()) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_140674fb0* parent = pReq->GetParent();
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = cur->GetParent();
                            }
                        }
                    }
                    pBestNode = next;
                }
                FUN_1400f24a0(pReq);
                StreamRequest_140674fb0** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_140674fb0* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && FUN_1400ede80(this, &pDeadHead));

    FUN_1400f2010(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_140674fb0
