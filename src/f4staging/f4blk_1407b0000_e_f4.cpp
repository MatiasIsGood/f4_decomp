// src/f4staging/f4blk_1407b0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1407be240
namespace f4m_1407be240 {
// src: PDB 1.10.155

class BSFixedString {
public:
    const char* data;
    BSFixedString();
    ~BSFixedString();
};

class BGSTerrainChunk;
namespace BGSBtrDB {
struct DBTraits {
    struct ArgsType {
        uint64_t a[4];
        __forceinline ArgsType() { a[0]=0; a[1]=0; a[2]=0; a[3]=0; }
        ~ArgsType();
    };
};
}

namespace BSResource {
struct EntryBase {};

template <class DBTraitsT>
class EntryDB {};

template <class DBTraitsT, class EntryDBT>
struct EntryDBTraits {
    struct CArgs {
        BGSBtrDB::DBTraits::ArgsType userArgs;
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
    typedef Entry<BGSTerrainChunk*, EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits>>::CArgs> EntryT;
    typedef EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits>>::CArgs ArgsT;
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
    typedef Entry<BGSTerrainChunk*, typename TraitsT::CArgs> EntryT;
    uint8_t unk00[0x100];
    Streamer<RHandleType<EntryT, EntryDB<BGSBtrDB::DBTraits>>, 512> streamer;
    uint8_t unk101[79360 - 0x101];
    EntryBucketQueue<EntryT, 128> loadQueue;

    void EmptyLoadQueue_1407be240();
};
}

template <>
void BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits>>>::EmptyLoadQueue_1407be240() {
    typedef EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits>>::CArgs ArgsT;
    ArgsT args;
    while (EntryT* entry = streamer.PopBestRequest(args)) {
        if (EntryDBBaseUtil::TryFailEntryAction(entry) == EntryDBBaseUtil::kAction1) {
            loadQueue.Push(entry);
        }
    }
}
}   // namespace f4m_1407be240

// @f4 0x1407be420
namespace f4m_1407be420 {
class BSFixedString {
public:
    void* pData;
    BSFixedString();
    ~BSFixedString();
};

class BGSTerrainChunk;
class BGSTerrainNode;
namespace BGSBtrDB {
    struct DBTraits {
        class ArgsType {
        public:
            BGSTerrainNode* pNode;
            void* pUnk08;
            void* pUnk10;
            void* pUnk18;
            ArgsType() : pNode(0), pUnk08(0), pUnk10(0), pUnk18(0) {}
            ~ArgsType();
        };
    };
}

namespace BSResource {
    struct EntryBase {};
    class IEntryDB;

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {
            typename D::ArgsType kArgs;
            BSFixedString strName;
        };
    };

    template <class T, class A> class Entry : public EntryBase {};

    struct EntryDBBaseUtil {
        enum TryFailAction { TFA_FAIL = 0, TFA_REQUEUE = 1 };
        static TryFailAction ForceWaitAction(EntryBase* apEntry, IEntryDB& arIEntryDB);
    };

    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> aQueues[N];
        uint32_t uiQueueIndex;
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
    };

    template <class H, uint32_t N> class Streamer;

    template <class Traits> class EntryDBBase;
}

typedef BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits> > BtrTraits;
typedef BSResource::Entry<BGSTerrainChunk*, BtrTraits::CArgs> BtrEntry;

namespace BSResource {
    template <> class Streamer<RHandleType<BtrEntry, EntryDB<BGSBtrDB::DBTraits> >, 512> {
    public:
        uint8_t unk000[0x13500];
        BtrEntry* PopMatchingEntry(const BtrEntry* apEntry, BtrTraits::CArgs& arArgs);
    };

    template <> class EntryDBBase<BtrTraits> : public EntryDBBaseUtil {
    public:
        uint64_t unk0;
        uint64_t unk8;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
        uint64_t unk70;
        uint64_t unk78;
        uint8_t ECache[0x80];
        Streamer<RHandleType<BtrEntry, EntryDB<BGSBtrDB::DBTraits> >, 512> EStreamer;
        EntryBucketQueue<BtrEntry, 128> ReleaseQueue;
    protected:
        void ForceLoadEntry(BtrEntry* apEntry, IEntryDB& arIEntryDB);
    private:
        bool LoadEntryFromQueue(BtrEntry* apEntry, const BtrTraits::CArgs& arArgs, bool abFlag);
    };
}

// src: PC_PDB_2019 0x1407be420
void BSResource::EntryDBBase<BtrTraits>::ForceLoadEntry(BtrEntry* apEntry, IEntryDB& arIEntryDB) {
    BtrTraits::CArgs cargs;
    if (EStreamer.PopMatchingEntry(apEntry, cargs)) {
        LoadEntryFromQueue(apEntry, cargs, false);
    } else if (ForceWaitAction(apEntry, arIEntryDB) == TFA_REQUEUE) {
        // The ring slot before the current one; kept as add/and like the shipped code.
        const uint64_t& ruiPrev = ReleaseQueue.uiQueueIndex + 127;
        ReleaseQueue.aQueues[ruiPrev & 127].Push(apEntry);
    }
}
}   // namespace f4m_1407be420

// @f4 0x1407be8c0
namespace f4m_1407be8c0 {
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

class BGSTerrainNode;
class BGSTerrainChunk;

namespace BGSBtrDB {
struct DBTraits {
    typedef BGSTerrainChunk* DataType;
    class ArgsType {
    public:
        BGSTerrainNode* pNode;
        int32_t iCellX;
        int32_t iCellY;
        void* hDiffuse;
        void* hNormal;
    };
    static void Create(
        BSTSmartPointer<BSResource::Stream>& aspStream,
        const char* apName,
        const ArgsType& arArgs,
        DataType& arData);
};
}  // namespace BGSBtrDB

namespace BSResource {
template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil, public Traits::UDBTraits {
    typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;

    __declspec(align(128)) uint64_t ECache[16];
    uint64_t EStreamer[9888];
    EntryBucketQueue<EntryType, 128> LoadQueue;

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const typename Traits::CArgs& arArgs, bool abSkipIfBusy);
};
}  // namespace BSResource

// src: PC_PDB_2019 0x1407be8c0
template <>
bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits> > >::LoadEntryFromQueue(
    EntryType* apEntry,
    const BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs& arArgs,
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
        BGSBtrDB::DBTraits::Create(pcurr, pName, arArgs.UserArgs, apEntry->Data);
        if (PostLoadEntryFromQueueAction(apEntry) == kRequeue) {
            LoadQueue.Push(apEntry);
        }
        bLoaded = true;
    }
    return bLoaded;
}
}   // namespace f4m_1407be8c0

// @f4 0x1407bec40
namespace f4m_1407bec40 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1407bec40 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1407bec40 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_1407bec40* pLeft;
    StreamRequest_1407bec40* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_1407bec40** ppSlot;
    Entry_1407bec40* pEntry;

    inline StreamRequest_1407bec40* GetRight() { return pRight; }
    inline StreamRequest_1407bec40* GetParent() { return (StreamRequest_1407bec40*)(uParent & ~uintptr_t(1)); }
    inline bool HasLeft() { return pLeft != 0; }
    inline StreamRequest_1407bec40* GetLeft() { return pLeft; }
};

struct LightLock_1407bec40 {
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

struct AutoLightLock_1407bec40 {
    LightLock_1407bec40* pLock;
    explicit AutoLightLock_1407bec40(LightLock_1407bec40& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1407bec40() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};



struct CArgs_1407bec40 {
    uint64_t raw[2];
};

} // namespace BSResource

extern bool FUN_1407bdd20(void* streamer, BSResource::StreamRequest_1407bec40** appDeadHead) throw();
extern BSResource::StreamRequest_1407bec40* FUN_1407bf1b0(void* streamer, BSResource::StreamRequest_1407bec40** appDeadHead) throw();
extern BSResource::Entry_1407bec40* FUN_1407bd4c0(void* streamer, BSResource::StreamRequest_1407bec40* pReq, BSResource::CArgs_1407bec40* apArgs);
extern void FUN_1407bf920(BSResource::StreamRequest_1407bec40* pReq);
extern void FUN_1407bf810(void* streamer, BSResource::StreamRequest_1407bec40*& arpDeadHead) throw();



namespace BSResource {

struct Streamer_1407bec40 {
    uint8_t pad00[0x13400];
    LightLock_1407bec40 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1407bec40* pBestNode;
    StreamRequest_1407bec40* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_1407bec40* PopBestRequest(CArgs_1407bec40* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x1407bec40
Entry_1407bec40* Streamer_1407bec40::PopBestRequest(CArgs_1407bec40* apArgs) {
    Entry_1407bec40* pResult = 0;
    StreamRequest_1407bec40* pDeadHead = 0;

    FUN_1407bdd20(this, &pDeadHead);
    do {
        {
            AutoLightLock_1407bec40 guard(kLock);
            StreamRequest_1407bec40* pReq = FUN_1407bf1b0(this, &pDeadHead);
            if (pReq) {
                pResult = FUN_1407bd4c0(this, pReq, apArgs);
                if (pReq == pBestNode) {
                    StreamRequest_1407bec40* cur = pReq;
                    StreamRequest_1407bec40* next = 0;
                    if (pReq->GetRight()) {
                        next = pReq->pRight;
                        while (next->HasLeft()) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_1407bec40* parent = pReq->GetParent();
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
                FUN_1407bf920(pReq);
                StreamRequest_1407bec40** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_1407bec40* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && FUN_1407bdd20(this, &pDeadHead));

    FUN_1407bf810(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_1407bec40

// @f4 0x1407beff0
namespace f4m_1407beff0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1407beff0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1407beff0 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_1407beff0* pLeft;
    StreamRequest_1407beff0* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_1407beff0** ppSlot;
    Entry_1407beff0* pEntry;

    inline StreamRequest_1407beff0* GetRight() { return pRight; }
    inline StreamRequest_1407beff0* GetParent() { return (StreamRequest_1407beff0*)(uParent & ~uintptr_t(1)); }
    inline bool HasLeft() { return pLeft != 0; }
    inline StreamRequest_1407beff0* GetLeft() { return pLeft; }
};

struct LightLock_1407beff0 {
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

struct AutoLightLock_1407beff0 {
    LightLock_1407beff0* pLock;
    explicit AutoLightLock_1407beff0(LightLock_1407beff0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1407beff0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};



struct CArgs_1407beff0 {
    uint64_t raw[2];
};

} // namespace BSResource

extern bool FUN_1407bdd20(void* streamer, BSResource::StreamRequest_1407beff0** appDeadHead) throw();
extern BSResource::StreamRequest_1407beff0* FUN_1407bf1b0(void* streamer, BSResource::StreamRequest_1407beff0** appDeadHead) throw();
extern BSResource::Entry_1407beff0* FUN_1407bd4c0(void* streamer, BSResource::StreamRequest_1407beff0* pReq, BSResource::CArgs_1407beff0* apArgs);
extern void FUN_1407bf920(BSResource::StreamRequest_1407beff0* pReq);
extern void FUN_1407bf810(void* streamer, BSResource::StreamRequest_1407beff0*& arpDeadHead) throw();



namespace BSResource {

struct Streamer_1407beff0 {
    uint8_t pad00[0x13400];
    LightLock_1407beff0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1407beff0* pBestNode;
    StreamRequest_1407beff0* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_1407beff0* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_1407beff0* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x1407beff0
Entry_1407beff0* Streamer_1407beff0::PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_1407beff0* apArgs) {
    Entry_1407beff0* pResult = 0;
    StreamRequest_1407beff0* pDeadHead = 0;

    FUN_1407bdd20(this, &pDeadHead);
    do {
        {
            AutoLightLock_1407beff0 guard(kLock);
            StreamRequest_1407beff0* pReq = FUN_1407bf1b0(this, &pDeadHead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= auiPriority) {
                pResult = FUN_1407bd4c0(this, pReq, apArgs);
                if (pReq == pBestNode) {
                    StreamRequest_1407beff0* cur = pReq;
                    StreamRequest_1407beff0* next = 0;
                    if (pReq->GetRight()) {
                        next = pReq->pRight;
                        while (next->HasLeft()) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_1407beff0* parent = pReq->GetParent();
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
                FUN_1407bf920(pReq);
                StreamRequest_1407beff0** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_1407beff0* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && FUN_1407bdd20(this, &pDeadHead));

    FUN_1407bf810(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_1407beff0
