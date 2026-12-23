// src/f4staging/f4blk_1407a0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1407ac220
namespace f4m_1407ac220 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1407ac220 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1407ac220 {
    uint8_t pad00[0x18];
    StreamRequest_1407ac220* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_1407ac220** ppSlot;
    Entry_1407ac220* pEntry;
};

struct LightLock_1407ac220 {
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

struct AutoLightLock_1407ac220 {
    LightLock_1407ac220* pLock;
    explicit AutoLightLock_1407ac220(LightLock_1407ac220& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1407ac220() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern BSResource::StreamRequest_1407ac220* FUN_1407ad000(void* queue);
extern void FUN_1407aedc0(void* streamer, BSResource::StreamRequest_1407ac220* req);

namespace BSResource {

struct Streamer_1407ac220 {
    StreamRequest_1407ac220* aTable[0x400];
    uint8_t padTable[0x8000];
    uint8_t kQueue[0xa400];
    LightLock_1407ac220 kLock;
    uint8_t padLock[0x94];
    StreamRequest_1407ac220* pSentinel;
    uint32_t uiActiveCount;

    bool ConsumeToSchedule(StreamRequest_1407ac220** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x1407ac220
bool Streamer_1407ac220::ConsumeToSchedule(StreamRequest_1407ac220** appDeadHead) {
    AutoLightLock_1407ac220 guard(kLock);
    bool bScheduled = false;

    for (StreamRequest_1407ac220* pReq = FUN_1407ad000(kQueue); pReq != 0; pReq = FUN_1407ad000(kQueue)) {
        _mm_mfence();
        Entry_1407ac220* pEntry = pReq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiState & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                FUN_1407aedc0(this, pReq);
                uint32_t idx = (uint32_t)(((uintptr_t)pReq->pEntry >> 4) & 0x3ff);
                uint32_t slot = 0x400;
                uint32_t probes = 0x400;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest_1407ac220* cur = aTable[idx];
                    if (!cur || cur == pSentinel) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x3ff;
                    --probes;
                } while (slot == 0x400);
                bScheduled = true;
                StreamRequest_1407ac220** ppSlot = &aTable[slot];
                pReq->ppSlot = ppSlot;
                *ppSlot = pReq;
                ++uiActiveCount;
                continue;
            }
        }
        pReq->pNextDead = *appDeadHead;
        *appDeadHead = pReq;
    }

    return bScheduled;
}

} // namespace BSResource
}   // namespace f4m_1407ac220

// @f4 0x1407ac750
namespace f4m_1407ac750 {
// src: PDB 1.10.155

class BSFixedString {
public:
    const char* data;
    BSFixedString();
    ~BSFixedString();
};

class BGSDistantObjectBlock;
namespace BGSBtoDB {
struct DBTraits {
    struct ArgsType {
        uint64_t a[5];
        __forceinline ArgsType() { a[0]=0; a[1]=0; a[2]=0; a[3]=0; a[4]=0; }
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
        BGSBtoDB::DBTraits::ArgsType userArgs;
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
    typedef Entry<BGSDistantObjectBlock*, EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits>>::CArgs> EntryT;
    typedef EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits>>::CArgs ArgsT;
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
    typedef Entry<BGSDistantObjectBlock*, typename TraitsT::CArgs> EntryT;
    uint8_t unk00[0x100];
    Streamer<RHandleType<EntryT, EntryDB<BGSBtoDB::DBTraits>>, 512> streamer;
    uint8_t unk101[83456 - 0x101];
    EntryBucketQueue<EntryT, 128> loadQueue;

    void EmptyLoadQueue_1407ac750();
};
}

template <>
void BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits>>>::EmptyLoadQueue_1407ac750() {
    typedef EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits>>::CArgs ArgsT;
    ArgsT args;
    while (EntryT* entry = streamer.PopBestRequest(args)) {
        if (EntryDBBaseUtil::TryFailEntryAction(entry) == EntryDBBaseUtil::kAction1) {
            loadQueue.Push(entry);
        }
    }
}
}   // namespace f4m_1407ac750

// @f4 0x1407ac940
namespace f4m_1407ac940 {
class BSFixedString {
public:
    void* pData;
    BSFixedString();
    ~BSFixedString();
};

class BGSDistantObjectBlock;
class BGSTerrainNode;
namespace BGSBtoDB {
    struct DBTraits {
        class ArgsType {
        public:
            BGSTerrainNode* pNode;
            void* pUnk08;
            void* pUnk10;
            void* pUnk18;
            void* pUnk20;
            ArgsType() : pNode(0), pUnk08(0), pUnk10(0), pUnk18(0), pUnk20(0) {}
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

typedef BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> > BtoTraits;
typedef BSResource::Entry<BGSDistantObjectBlock*, BtoTraits::CArgs> BtoEntry;

namespace BSResource {
    template <> class Streamer<RHandleType<BtoEntry, EntryDB<BGSBtoDB::DBTraits> >, 512> {
    public:
        uint8_t unk000[0x14500];
        BtoEntry* PopMatchingEntry(const BtoEntry* apEntry, BtoTraits::CArgs& arArgs);
    };

    template <> class EntryDBBase<BtoTraits> : public EntryDBBaseUtil {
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
        Streamer<RHandleType<BtoEntry, EntryDB<BGSBtoDB::DBTraits> >, 512> EStreamer;
        EntryBucketQueue<BtoEntry, 128> ReleaseQueue;
    protected:
        void ForceLoadEntry(BtoEntry* apEntry, IEntryDB& arIEntryDB);
    private:
        bool LoadEntryFromQueue(BtoEntry* apEntry, const BtoTraits::CArgs& arArgs, bool abFlag);
    };
}

// src: PC_PDB_2019 0x1407ac940
void BSResource::EntryDBBase<BtoTraits>::ForceLoadEntry(BtoEntry* apEntry, IEntryDB& arIEntryDB) {
    BtoTraits::CArgs cargs;
    if (EStreamer.PopMatchingEntry(apEntry, cargs)) {
        LoadEntryFromQueue(apEntry, cargs, false);
    } else if (ForceWaitAction(apEntry, arIEntryDB) == TFA_REQUEUE) {
        // The ring slot before the current one; kept as add/and like the shipped code.
        const uint64_t& ruiPrev = ReleaseQueue.uiQueueIndex + 127;
        ReleaseQueue.aQueues[ruiPrev & 127].Push(apEntry);
    }
}
}   // namespace f4m_1407ac940

// @f4 0x1407ace30
namespace f4m_1407ace30 {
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
class BGSDistantObjectBlock;

namespace BGSBtoDB {
struct DBTraits {
    typedef BGSDistantObjectBlock* DataType;
    class ArgsType {
    public:
        BGSTerrainNode* pNode;
        int32_t iCellX;
        int32_t iCellY;
        void* hDiffuse;
        void* hNormal;
        void* hSpecular;
    };
    static void Create(
        BSTSmartPointer<BSResource::Stream>& aspStream,
        const char* apName,
        const ArgsType& arArgs,
        DataType& arData);
};
}  // namespace BGSBtoDB

namespace BSResource {
template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil, public Traits::UDBTraits {
    typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;

    __declspec(align(128)) uint64_t ECache[16];
    uint64_t EStreamer[10400];
    EntryBucketQueue<EntryType, 128> LoadQueue;

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const typename Traits::CArgs& arArgs, bool abSkipIfBusy);
};
}  // namespace BSResource

// src: PC_PDB_2019 0x1407ace30
template <>
bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> > >::LoadEntryFromQueue(
    EntryType* apEntry,
    const BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs& arArgs,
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
        BGSBtoDB::DBTraits::Create(pcurr, pName, arArgs.UserArgs, apEntry->Data);
        if (PostLoadEntryFromQueueAction(apEntry) == kRequeue) {
            LoadQueue.Push(apEntry);
        }
        bLoaded = true;
    }
    return bLoaded;
}
}   // namespace f4m_1407ace30
