// src/f4staging/f4blk_1414a0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1414ac3b0
namespace f4m_1414ac3b0 {
class BSFixedString
{
public:
  BSFixedString();
  BSFixedString(const BSFixedString& arRHS);
  ~BSFixedString();
  void* data;
};

class BSAnimationDBData;

namespace BShkbHkxDB {
  struct DBTraits {};
}

extern "C" BSFixedString DAT_145adfad8;

namespace BSResource {
  struct EntryBase;

  template <class D> class EntryDB;

  template <class D, class DB> struct EntryDBTraits;

  template <class T, class A> class Entry {
  public:
    typedef A ArgsType;
  };

  class EntryDBBaseUtil {
  public:
    enum TryFailAction { TFA_NONE, TFA_REQUEUE };
    static TryFailAction TryFailEntryAction(EntryBase* apEntry);
  };

  template <class T> class EntryQueue {
  public:
    void* pHead;
    void* pTail;
    uint32_t uiCount;
    void Push(T* apEntry);
  };

  template <class T, uint32_t N> class EntryBucketQueue {
  public:
    EntryQueue<T> Buckets[N];
    uint32_t uiStep;

    // Puts the entry in the bucket before the current step.
    void Push(T* apEntry) {
      const uint32_t& ruiPrev = uiStep + (N - 1);
      Buckets[ruiPrev & (N - 1)].Push(apEntry);
    }
  };

  template <class T, class DB> class RHandleType {
  public:
    typedef T EntryType;
    T* pEntry;
  };

  template <class H, int N> class Streamer {
  public:
    uint8_t unk000[0x22500];
    typename H::EntryType* PopBestRequest(typename H::EntryType::ArgsType& arArgs);
  };

  template <class Traits> class EntryDBBase;

  template <> struct EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> > {
    struct CArgs {
      CArgs() : pUnk00(0), strUnk08(DAT_145adfad8), strUnk10() {}
      void* pUnk00;
      BSFixedString strUnk08;
      BSFixedString strUnk10;
    };
  };
}

typedef BSResource::EntryDB<BShkbHkxDB::DBTraits> ThisDB;
typedef BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, ThisDB> ThisTraits;
typedef BSResource::Entry<BSAnimationDBData*, ThisTraits::CArgs> ThisEntry;

namespace BSResource {
  template <> class EntryDBBase<ThisTraits> : public EntryDBBaseUtil, public BShkbHkxDB::DBTraits {
  public:
    uint8_t unk1;
    uint8_t unk2;
    uint8_t unk3;
    uint32_t unk4;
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
    Streamer<RHandleType<ThisEntry, ThisDB>, 1024> EStreamer;
    EntryBucketQueue<ThisEntry, 32> ReleaseQueue;

  protected:
    void EmptyLoadQueue();
  };
}

// src: PC_PDB_2019 0x1414ac3b0
void BSResource::EntryDBBase<ThisTraits>::EmptyLoadQueue() {
  ThisTraits::CArgs cargs;
  ThisEntry* pEntry;
  while ((pEntry = EStreamer.PopBestRequest(cargs)) != 0) {
    if (TryFailEntryAction((EntryBase*)pEntry) == TFA_REQUEUE)
      ReleaseQueue.Push(pEntry);
  }
}
}   // namespace f4m_1414ac3b0

// @f4 0x1414ac9b0
namespace f4m_1414ac9b0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1414ac9b0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1414ac9b0 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_1414ac9b0* pLeft;
    StreamRequest_1414ac9b0* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_1414ac9b0** ppSlot;
    Entry_1414ac9b0* pEntry;
};

struct LightLock_1414ac9b0 {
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

struct AutoLightLock_1414ac9b0 {
    LightLock_1414ac9b0* pLock;
    explicit AutoLightLock_1414ac9b0(LightLock_1414ac9b0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1414ac9b0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_1414ac9b0 {
    const char* pData;
    BSFixedString_1414ac9b0& operator=(const BSFixedString_1414ac9b0& rhs);
};

struct CArgs_1414ac9b0 {
    uint64_t f0;
    BSFixedString_1414ac9b0 str1;
    BSFixedString_1414ac9b0 str2;
};

} // namespace BSResource

extern bool FUN_140003d00(void* streamer, BSResource::StreamRequest_1414ac9b0** appDeadHead);
extern BSResource::StreamRequest_1414ac9b0* FUN_1414acea0(void* streamer, BSResource::StreamRequest_1414ac9b0** appDeadHead);
extern void* FUN_141b41ed0(void* dst, const void* src);
extern void FUN_140006640(BSResource::StreamRequest_1414ac9b0* pReq);
extern void FUN_140006310(void* streamer, BSResource::StreamRequest_1414ac9b0*& arpDeadHead);

inline BSResource::BSFixedString_1414ac9b0& BSResource::BSFixedString_1414ac9b0::operator=(const BSResource::BSFixedString_1414ac9b0& rhs) {
    FUN_141b41ed0(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_1414ac9b0 {
    uint8_t pad00[0x4000];
    StreamRequest_1414ac9b0 aRequests[1];
    uint8_t padMid[0x183c0];
    CArgs_1414ac9b0 aArgs[1024];
    LightLock_1414ac9b0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1414ac9b0* pBestNode;
    StreamRequest_1414ac9b0* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_1414ac9b0* PopBestRequest(CArgs_1414ac9b0* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x1414ac9b0
Entry_1414ac9b0* Streamer_1414ac9b0::PopBestRequest(CArgs_1414ac9b0* apArgs) {
    Entry_1414ac9b0* pResult = 0;
    StreamRequest_1414ac9b0* pDeadHead = 0;

    FUN_140003d00(this, &pDeadHead);
    do {
        {
            AutoLightLock_1414ac9b0 guard(kLock);
            StreamRequest_1414ac9b0* pReq = FUN_1414acea0(this, &pDeadHead);
            if (pReq) {
                pResult = pReq->pEntry;
                *apArgs = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_1414ac9b0* right = pReq->pRight;
                    StreamRequest_1414ac9b0* cur = pReq;
                    StreamRequest_1414ac9b0* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_1414ac9b0* parent = (StreamRequest_1414ac9b0*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_1414ac9b0*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                FUN_140006640(pReq);
                StreamRequest_1414ac9b0** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_1414ac9b0* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && FUN_140003d00(this, &pDeadHead));

    FUN_140006310(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_1414ac9b0

// @f4 0x1414acb90
namespace f4m_1414acb90 {
class BSFixedString
{
public:
    BSFixedString() { FUN_141b41ca0(); }
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void FUN_141b41ca0();

    void* data;
};

extern BSFixedString DAT_145adfad8;

struct QueryCursor
{
    void* position;        // 00
    BSFixedString filter;  // 08
    BSFixedString name;    // 10

    QueryCursor() : position(0), filter(DAT_145adfad8) {}
};

struct QueryEntry;

struct QueryTable
{
    QueryEntry* FUN_1414acca0(uint32_t id, QueryCursor* cursor);
};

struct QueryOwner
{
    uint8_t unk000[0x100];
    QueryTable table;  // 100

    bool FUN_140004ab0(QueryEntry* entry, QueryCursor* cursor, bool flag);
    bool FUN_1414acb90(uint32_t id, bool flag);
};

bool QueryOwner::FUN_1414acb90(uint32_t id, bool flag)
{
    QueryCursor cursor;
    QueryEntry* entry = table.FUN_1414acca0(id, &cursor);
    bool found = entry != 0;
    if (found && !FUN_140004ab0(entry, &cursor, flag)) {
        entry = table.FUN_1414acca0(id, &cursor);
        while (entry) {
            if (FUN_140004ab0(entry, &cursor, flag))
                break;
            entry = table.FUN_1414acca0(id, &cursor);
        }
    }
    return found;
}
}   // namespace f4m_1414acb90

// @f4 0x1414acca0
namespace f4m_1414acca0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1414acca0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1414acca0 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_1414acca0* pLeft;
    StreamRequest_1414acca0* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_1414acca0** ppSlot;
    Entry_1414acca0* pEntry;
};

struct LightLock_1414acca0 {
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

struct AutoLightLock_1414acca0 {
    LightLock_1414acca0* pLock;
    explicit AutoLightLock_1414acca0(LightLock_1414acca0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1414acca0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_1414acca0 {
    const char* pData;
    BSFixedString_1414acca0& operator=(const BSFixedString_1414acca0& rhs);
};

struct CArgs_1414acca0 {
    uint64_t f0;
    BSFixedString_1414acca0 str1;
    BSFixedString_1414acca0 str2;
};

} // namespace BSResource

extern bool FUN_140003d00(void* streamer, BSResource::StreamRequest_1414acca0** appDeadHead);
extern BSResource::StreamRequest_1414acca0* FUN_1414acea0(void* streamer, BSResource::StreamRequest_1414acca0** appDeadHead);
extern void* FUN_141b41ed0(void* dst, const void* src);
extern void FUN_140006640(BSResource::StreamRequest_1414acca0* pReq);
extern void FUN_140006310(void* streamer, BSResource::StreamRequest_1414acca0*& arpDeadHead);

inline BSResource::BSFixedString_1414acca0& BSResource::BSFixedString_1414acca0::operator=(const BSResource::BSFixedString_1414acca0& rhs) {
    FUN_141b41ed0(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_1414acca0 {
    uint8_t pad00[0x4000];
    StreamRequest_1414acca0 aRequests[1];
    uint8_t padMid[0x183c0];
    CArgs_1414acca0 aArgs[1024];
    LightLock_1414acca0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1414acca0* pBestNode;
    StreamRequest_1414acca0* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_1414acca0* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_1414acca0* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x1414acca0
Entry_1414acca0* Streamer_1414acca0::PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_1414acca0* apArgs) {
    Entry_1414acca0* pResult = 0;
    StreamRequest_1414acca0* pDeadHead = 0;

    FUN_140003d00(this, &pDeadHead);
    do {
        {
            AutoLightLock_1414acca0 guard(kLock);
            StreamRequest_1414acca0* pReq = FUN_1414acea0(this, &pDeadHead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= auiPriority) {
                pResult = pReq->pEntry;
                *apArgs = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_1414acca0* right = pReq->pRight;
                    StreamRequest_1414acca0* cur = pReq;
                    StreamRequest_1414acca0* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_1414acca0* parent = (StreamRequest_1414acca0*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_1414acca0*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                FUN_140006640(pReq);
                StreamRequest_1414acca0** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_1414acca0* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && FUN_140003d00(this, &pDeadHead));

    FUN_140006310(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_1414acca0
