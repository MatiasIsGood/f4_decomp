// src/f4staging/f4blk_141b40000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include "BSTArray.h"
#include <intrin.h>
#include <atomic>

// @f4 0x141b4d070
namespace f4m_141b4d070 {
// Real name: BSSystemFileStreamer::Streamer::Request  // src: PDB 1.10.155

struct BSSystemFile;
struct BSEventFlag;

// src: PDB 1.10.155 - request ID carried by callers.
struct StreamerID
{
    unsigned int uiID;
};

// src: PDB 1.10.155 - BSSystemFileStreamer::ControlRequest.
struct ControlRequest
{
    char pad00[0x40];
    BSEventFlag* pEventFlag;            // 0x40
    unsigned __int64 uiSize;            // 0x48
    unsigned __int64 uiOffset;          // 0x50
    ControlRequest* pLeft;              // 0x58
    ControlRequest* pRight;             // 0x60
    const BSSystemFile* pFile;          // 0x68
    volatile unsigned int* puiSignal;   // 0x70
    unsigned __int64* puiRead;          // 0x78
    void* pDest;                        // 0x80
    unsigned int uiID;                  // 0x88
    unsigned int uiPriority;            // 0x8c
    char pad90[4];
    bool bCache;                        // 0x94
};

// The two lock-free queues live inside one allocation, far apart.
struct ControlRequestQueue
{
    char reserved[0x130000];
    char queued[0x20200];   // 0x130000
    char freeArea[0x100];   // 0x150200
};

// src: PDB 1.10.155 - BSSystemFileStreamer::Streamer.
struct Streamer
{
    char pad00[0x118];
    void* hEvent;                       // 0x118 ControlHasWork.hEvent
    char pad01[0xb8];
    ControlRequestQueue* pControlRequestQueue;  // 0x1d8
};

extern "C" {
    __declspec(dllimport) int __stdcall SetEvent(void* hEvent);
    __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

    // src: PDB 1.10.155 - PtrMultiProdCons<ControlRequest,16384,0>::Next / Add.
    ControlRequest* __fastcall FUN_141b4bfd0(void* queue);
    void __fastcall FUN_141b4aab0(void* queue, ControlRequest* request);
}

extern "C" char __fastcall FUN_141b4d070(Streamer* pStreamer,
                                         const BSSystemFile* apFile,
                                         const StreamerID* arID,
                                         void* apBuffer,
                                         unsigned __int64 aSize,
                                         unsigned __int64 aOffset,
                                         unsigned int aPriority,
                                         volatile unsigned int* apSignal,
                                         unsigned __int64* apRead,
                                         bool abCache,
                                         BSEventFlag* apEventFlag)
{
    bool idValid = arID->uiID != 0xFFFFFFFF;
    if (!idValid && apBuffer == nullptr)
        return 0;

    unsigned int retries = 0;
    ControlRequest* request = FUN_141b4bfd0(&pStreamer->pControlRequestQueue->freeArea);
    if (request == nullptr)
    {
        SetEvent(pStreamer->hEvent);
        do
        {
            if (retries < 10000)
            {
                ++retries;
                Sleep(0);
            }
            else
                Sleep(1);
            request = FUN_141b4bfd0(&pStreamer->pControlRequestQueue->freeArea);
        } while (request == nullptr);
    }

    request->pFile = apFile;
    request->pEventFlag = apEventFlag;
    request->pDest = apBuffer;
    request->uiSize = aSize;
    request->uiOffset = aOffset;
    request->puiSignal = apSignal;
    request->puiRead = apRead;
    request->uiPriority = aPriority;
    unsigned int id = arID->uiID;
    request->pRight = nullptr;
    request->pLeft = nullptr;
    request->uiID = id;
    request->bCache = idValid && abCache;
    FUN_141b4aab0(&pStreamer->pControlRequestQueue->queued, request);
    return 1;
}
}   // namespace f4m_141b4d070

// @f4 0x141b4d1c0
namespace f4m_141b4d1c0 {
class BSSystemFile {
public:
    unsigned int uiFlags;
    void* hFile;
};

class BSEventFlag {
public:
    void* hEvent;
};

class BSFixedString;
class BSTDefaultScatterTable;

// Only the size (48 bytes) is known here.
template<class Key, class Value, class Table>
class BSTHashMap {
public:
    unsigned __int64 uiUnknown00;
    unsigned __int64 uiUnknown08;
    unsigned __int64 uiUnknown10;
    unsigned __int64 uiUnknown18;
    unsigned __int64 uiUnknown20;
    unsigned __int64 uiUnknown28;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

// Only the size (8 bytes) is known here.
class BSReadWriteLock {
public:
    unsigned int uiUnknown00;
    unsigned int uiUnknown04;
};

class BSCriticalSection {
public:
    CRITICAL_SECTION Section;   // guess: wraps a Windows critical section (40 bytes)
};

template<class T>
class BSTSingletonImplicit {
};

namespace BSTLocklessQueue {
    // Ring of N item pointers; each index field sits on its own 128-byte line.
    template<class T, unsigned int N, unsigned int M> class PtrMultiProdCons {
    public:
        void Add(T* apItem);
        T* Next();

        T* aBuffer[N];
        __declspec(align(128)) volatile unsigned int uiUnknownIndex0;   // meaning unknown
        __declspec(align(128)) volatile unsigned int uiUnknownIndex1;   // meaning unknown
        __declspec(align(128)) volatile unsigned int uiUnknownIndex2;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknownLine3;             // meaning unknown
    };

    // N preallocated objects with a queue of used and a queue of free object pointers.
    template<class T, unsigned int N, unsigned int M> class ObjMultiProdCons {
    public:
        T aObjects[N];
        PtrMultiProdCons<T, 2 * N, M> used;   // guess: filled by Add, read by the control thread
        PtrMultiProdCons<T, 2 * N, M> free;   // guess: source of new requests
    };
}

namespace BSSystemFileStreamer {
    struct ID {
        unsigned int uiID;
    };

    struct Entry;
    struct ControlRequest;

    namespace ControlRequestTree {
        // Tree link of a request; not used here.
        struct Node {
            void* pUnknown00;          // meaning unknown
            void* pUnknown08;          // meaning unknown
            void* pUnknown10;          // meaning unknown
            unsigned __int64 uiUnknown18;   // meaning unknown
        };
    }

    struct ControlRequest {
        ControlRequestTree::Node TRPrio;
        ControlRequestTree::Node TRFile;
        BSEventFlag* pEventFlag;
        unsigned __int64 uiSize;
        unsigned __int64 uiOffset;
        ControlRequest* pLeft;
        ControlRequest* pRight;
        const BSSystemFile* pFile;
        volatile unsigned int* puiSignal;
        unsigned __int64* puiRead;
        void* pDest;
        unsigned int uiID;
        unsigned int uiPriority;
        unsigned int ArrivalID;
        bool bCache;
        bool bFileTreeNode;
    };

    class Streamer : public BSTSingletonImplicit<Streamer> {
    public:
        // Thread members: only their size (96 bytes) is known here.
        class ControlThread {
        public:
            void* pUnknown00;   // meaning unknown (likely a vtable)
            unsigned __int64 uiUnknown08;
            unsigned __int64 uiUnknown10;
            unsigned __int64 uiUnknown18;
            unsigned __int64 uiUnknown20;
            unsigned __int64 uiUnknown28;
            unsigned __int64 uiUnknown30;
            unsigned __int64 uiUnknown38;
            unsigned __int64 uiUnknown40;
            unsigned __int64 uiUnknown48;
            unsigned __int64 uiUnknown50;
            unsigned __int64 uiUnknown58;
        };

        class PhysicalReadThread {
        public:
            void* pUnknown00;   // meaning unknown (likely a vtable)
            unsigned __int64 uiUnknown08;
            unsigned __int64 uiUnknown10;
            unsigned __int64 uiUnknown18;
            unsigned __int64 uiUnknown20;
            unsigned __int64 uiUnknown28;
            unsigned __int64 uiUnknown30;
            unsigned __int64 uiUnknown38;
            unsigned __int64 uiUnknown40;
            unsigned __int64 uiUnknown48;
            unsigned __int64 uiUnknown50;
            unsigned __int64 uiUnknown58;
        };

        bool Request(const BSSystemFile* apFile, const ID& arID, void* apDest, unsigned __int64 aSize,
                     unsigned __int64 aOffset, unsigned int aPriority, volatile unsigned int* apuiSignal,
                     unsigned __int64* apuiRead, bool abCache, BSEventFlag* apEventFlag);
        bool RequestAt(const BSSystemFile* apFile, const ID& arID, unsigned __int64 aSize,
                       unsigned __int64 aOffset, unsigned int aPriority, BSEventFlag* apEventFlag);

        virtual ~Streamer();   // guess: the only virtual is not used here

        BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable> RegisteredPaths;
        BSTArray<unsigned __int64, BSTArrayHeapAllocator> FileVersionA;
        BSReadWriteLock FileVersionProtect;
        ControlThread Control;
        PhysicalReadThread PhysicalRead;
        BSEventFlag ControlHasWork;
        BSEventFlag PhysicalHasWork;
        BSEventFlag ControlEndPhase;
        BSCriticalSection RegisterProtect;
        BSCriticalSection EnableProtect;
        BSCriticalSection SignalWaitLock;
        unsigned __int64 ServicedFromCache;
        unsigned __int64 Misses;
        unsigned __int64 PinHits;            // BSTAtomicValue<unsigned __int64>
        unsigned __int64 PinMisses;          // BSTAtomicValue<unsigned __int64>
        volatile unsigned __int64 uiUncacheRequestID;
        volatile unsigned __int64 uiUncachedHandledID;
        BSTLocklessQueue::ObjMultiProdCons<ControlRequest, 8192, 0>* pControlRequestQueue;
        void* pPhysicalRequestQueue;         // lockless queue, not used here
        void* pCompletedPhysicalQueue;       // lockless queue, not used here
        Entry* Entries;
        Entry** CacheTable;
        Entry* pAlloc;
        Entry* pAllocEnd;
        Entry* pTombstone;
        Entry** ppTombstoneSlot;
        Entry* pOldestEntry;
        Entry* pOldestHot;
        void* pPageMemAddr;
        char* pPageMemAlloc;
        char* pPageMemEnd;
        ControlRequest* pActiveControl;
        ControlRequest* pPrioTree;
        ControlRequest* pLowestPrio;
        ControlRequest* pFileTree;
        unsigned int uiCurrentID;
        unsigned int ThreadEventTls;
        unsigned int HotEntryCount;
        volatile bool bRun;
        volatile bool bEnabled;
        volatile bool bSignaledForWait;
    };
}

// Defined earlier in the same source file, so the compiler inlines it into RequestAt.
// src: PC_PDB_2019 0x141b4d070
inline bool BSSystemFileStreamer::Streamer::Request(const BSSystemFile* apFile, const ID& arID, void* apDest,
                                                    unsigned __int64 aSize, unsigned __int64 aOffset,
                                                    unsigned int aPriority, volatile unsigned int* apuiSignal,
                                                    unsigned __int64* apuiRead, bool abCache, BSEventFlag* apEventFlag)
{
    bool bValidID = arID.uiID != (unsigned int)-1;
    if (!bValidID && !apDest)
        return false;

    unsigned int uiSpins = 0;
    ControlRequest* pRequest = pControlRequestQueue->free.Next();
    if (!pRequest) {
        // Wake the control thread, then back off until a request frees up.
        SetEvent(ControlHasWork.hEvent);
        do {
            if (uiSpins < 10000) {
                ++uiSpins;
                Sleep(0);
            } else {
                Sleep(1);
            }
            pRequest = pControlRequestQueue->free.Next();
        } while (!pRequest);
    }
    pRequest->pFile = apFile;
    pRequest->pEventFlag = apEventFlag;
    pRequest->uiSize = aSize;
    pRequest->uiOffset = aOffset;
    pRequest->puiSignal = apuiSignal;
    pRequest->puiRead = apuiRead;
    pRequest->pDest = apDest;
    pRequest->uiPriority = aPriority;
    pRequest->uiID = arID.uiID;
    pRequest->pRight = 0;
    pRequest->pLeft = 0;
    pRequest->bCache = bValidID && abCache;
    pControlRequestQueue->used.Add(pRequest);
    return true;
}

// src: PC_PDB_2019 0x141b4d1c0
bool BSSystemFileStreamer::Streamer::RequestAt(const BSSystemFile* apFile, const ID& arID, unsigned __int64 aSize,
                                               unsigned __int64 aOffset, unsigned int aPriority, BSEventFlag* apEventFlag)
{
    // Split the range into 64 KB aligned blocks and queue one cached request per block.
    unsigned __int64 uiStart = aOffset & ~0xFFFFull;
    unsigned __int64 uiTotal = ((aOffset + aSize + 0xFFFF) & ~0xFFFFull) - uiStart;
    unsigned __int64 uiLeft = uiTotal;
    while (uiLeft) {
        Request(apFile, arID, 0, 0x10000, uiStart, aPriority, 0, 0, true, apEventFlag);
        uiStart += 0x10000;
        uiLeft -= 0x10000;
    }
    return uiLeft < uiTotal;
}
}   // namespace f4m_141b4d1c0

// @f4 0x141b4d330
namespace f4m_141b4d330 {
// src: PC_PDB_2019 0x141b4d330

// Private stand-in until include/ has the system file streamer's types (Q5).
class BSEventFlag
{
public:
    HANDLE m_Handle;    // 0x00
};

class BSSystemFileStreamer
{
public:
    class Streamer
    {
    public:
        void RequestUncache(bool abBlock);

        uint8_t m_Prefix[0x118];                    // 0x000: vtable, registered paths, file versions, threads
        BSEventFlag ControlHasWork;                 // 0x118
        uint8_t m_StreamState[0x1c8 - 0x120];       // 0x120: the remaining thread state up to the request ids
        volatile __int64 uiUncacheRequestID;        // 0x1c8
        volatile uint64_t uiUncachedHandledID;      // 0x1d0
        uint8_t m_CacheState[0x274 - 0x1d8];        // 0x1d8: queue pointers and cache bookkeeping
        volatile bool bRun;                         // 0x274
        volatile bool bEnabled;                     // 0x275
        volatile bool bSignaledForWait;             // 0x276
    };
};

void BSSystemFileStreamer::Streamer::RequestUncache(bool abBlock)
{
    if (!bEnabled)
        return;

    uint32_t uiSpin = 0;
    uint64_t uiRequestID = (uint64_t)_InterlockedIncrement64(&uiUncacheRequestID);

    SetEvent(ControlHasWork.m_Handle);

    if (abBlock)
    {
        while (uiRequestID > uiUncachedHandledID)
        {
            if (uiSpin < 10000)
            {
                ++uiSpin;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
    }
}
}   // namespace f4m_141b4d330

// @f4 0x141b4d3c0
namespace f4m_141b4d3c0 {
extern "C" {
__declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void *, unsigned long, int);
__declspec(dllimport) int __stdcall ResetEvent(void *);
__declspec(dllimport) int __stdcall SetEvent(void *);
__declspec(dllimport) void __stdcall Sleep(unsigned long);
__declspec(dllimport) int __stdcall VirtualFree(void *, size_t, unsigned long);
}
struct BSEventFlag {
  void *handle;
};
struct BSSystemFile;
namespace BSSystemFileStreamer {
struct ControlRequest {
  char TRPrio[32], TRFile[32];
  BSEventFlag *pEventFlag;
  uint64_t uiSize, uiOffset;
  ControlRequest *pLeft, *pRight;
  const BSSystemFile *pFile;
  volatile unsigned *puiSignal;
  uint64_t *puiRead;
  void *pDest;
  unsigned uiID, uiPriority, ArrivalID;
  bool bCache, bFileTreeNode;
  bool isPreload() const {
    return !puiSignal && !puiRead && !pDest;
  }
};
struct Entry {
  Entry *pLeft, *pRight;
  uint64_t uiPageNo, uiTotalBytes;
  Entry **ppTableSlot;
  void *pBuffer;
  ControlRequest *pWaiting;
  uint64_t uiFileVersion;
  Entry *pReloadRight;
  unsigned uiID;
  volatile unsigned uiBusy;
  volatile long PinCtrl, Referenced;
  unsigned IsHot;
};
struct PhysicalRequest {
  uint64_t uiOffset;
  const BSSystemFile *pFile;
  Entry *pEntry;
  ControlRequest *pReq;
  unsigned uiID;
};
} // namespace BSSystemFileStreamer
namespace BSTLocklessQueue {
template <class T, unsigned Capacity> struct PtrSingleProdCons {
  T *QueueA[Capacity];
  char slotsIsolation[128 - sizeof(T *) * Capacity];
  volatile unsigned uiQueueStart;
  char startIsolation[124];
  volatile unsigned uiQueueEnd;
  char endIsolation[124];
  __forceinline T *Next() {
    if (uiQueueStart == uiQueueEnd)
      return 0;
    T *element = QueueA[uiQueueStart];
    uiQueueStart = (uiQueueStart + 1) & (Capacity - 1);
    _mm_mfence();
    return element;
  }
  __forceinline bool full() const {
    return ((uiQueueEnd + 1) & (Capacity - 1)) == (uiQueueStart & (Capacity - 1));
  }
  struct Backoff {
    unsigned spin;
    Backoff() : spin(0) {}
    __forceinline void pause() {
      if (spin < 10000) {
        ++spin;
        Sleep(0);
      } else
        Sleep(1);
    }
  };
  __forceinline void Add(T *item) {
    Backoff backoff;
    while (full()) {
      backoff.pause();
    }
    QueueA[uiQueueEnd] = item;
    _mm_mfence();
    uiQueueEnd = (uiQueueEnd + 1) & (Capacity - 1);
  }
};

template <class T, unsigned N, unsigned Flags> struct PtrMultiProdCons {
  T *QueueA[N];
  char positions[0x200];
  T *Next();
  void Add(T *);
};
} // namespace BSTLocklessQueue
namespace BSSystemFileStreamer {
typedef BSTLocklessQueue::PtrMultiProdCons<ControlRequest, 16384, 0> ControlRing;
struct ControlQueue {
  ControlRequest ObjectA[8192];
  ControlRing Queued, Free;
};
struct PhysicalQueue {
  PhysicalRequest ObjectA[4];
  char isolation[0x100 - sizeof(PhysicalRequest) * 4];
  BSTLocklessQueue::PtrSingleProdCons<PhysicalRequest, 8> Queued, Free;
};

class Streamer;

struct ReadPoll {
  Streamer *owner;
  unsigned &busy;
  Entry *&head;
  Entry **&tail;
};
// The polling call takes the address of the captured queue state.
extern void FUN_141b48900(ReadPoll *);
class Streamer {
public:
  char registrationAndThreads[0x118];
  BSEventFlag ControlHasWork, PhysicalHasWork, ControlEndPhase;
  char sections[0x78];
  uint64_t ServicedFromCache, Misses, PinHits, PinMisses;
  volatile uint64_t uiUncacheRequestID, uiUncachedHandledID;
  ControlQueue *pControlRequestQueue;
  PhysicalQueue *pPhysicalRequestQueue;
  void *pCompletedPhysicalQueue;
  Entry *Entries;
  Entry **CacheTable;
  Entry *pAlloc, *pAllocEnd, *pTombstone;
  Entry **ppTombstoneSlot;
  Entry *pOldestEntry, *pOldestHot;
  void *pPageMemAddr;
  char *pPageMemAlloc, *pPageMemEnd;
  ControlRequest *pActiveControl, *pPrioTree, *pLowestPrio, *pFileTree;
  unsigned uiCurrentID, ThreadEventTls, HotEntryCount;
  volatile bool bRun, bEnabled, bSignaledForWait;

private:
  void Schedule(ControlRequest *);
  ControlRequest *FindBestRequest(unsigned, uint64_t);
  Entry **FindSlot(unsigned, uint64_t);
  ControlRequest *Unschedule(ControlRequest *);
  bool UpdateEntryFileVersion(Entry *);
  unsigned ServiceRequestsFromCache(Entry *);
  Entry *GetEntry(unsigned, uint64_t, Entry **);

public:
  void RunControl();

private:
  __forceinline void issue(PhysicalRequest *&p) {
    pPhysicalRequestQueue->Queued.Add(p);
    p = 0;
    SetEvent(PhysicalHasWork.handle);
  }
  __forceinline void release(ControlRequest *r) {
    pControlRequestQueue->Free.Add(r);
  }
  __forceinline void insert(Entry *&oldest, Entry *e) {
    if (oldest) {
      e->pRight = oldest;
      e->pLeft = oldest->pLeft;
      oldest->pLeft->pRight = e;
      oldest->pLeft = e;
    } else {
      e->pRight = e;
      e->pLeft = e;
      oldest = e;
    }
  }
  __forceinline void discard(Entry *e) {
    *e->ppTableSlot = pTombstone;
    _InterlockedExchange(&e->Referenced, 0);
    e->IsHot = 0;
    if (!e->uiTotalBytes) {
      ++HotEntryCount;
      if (pOldestHot) {
        e->pRight = pOldestHot;
        e->pLeft = pOldestHot->pLeft;
        pOldestHot->pLeft->pRight = e;
        pOldestHot->pLeft = e;
        if (!e->uiTotalBytes)
          pOldestHot = e;
      } else {
        e->pRight = e;
        e->pLeft = e;
        pOldestHot = e;
      }
      e->IsHot = 1;
    } else
      insert(pOldestEntry, e);
    e->Referenced = 0;
    e->uiBusy = 0;
  }
};
// src: PC_PDB_2019 0x141b4d3c0
void Streamer::RunControl() {
  Entry *preloadQueueHead = 0;
  Entry **ppreloadQueueTail = &preloadQueueHead;
  unsigned cachedBusyCount = 0;
  unsigned arrival = 0;
  ReadPoll pollReads = {this, cachedBusyCount, preloadQueueHead, ppreloadQueueTail};
  PhysicalRequest *physical = 0;
  uint64_t lastOffset = ~uint64_t(0);
  unsigned lastID = ~0u, wait = ~0u;
  while (bRun || cachedBusyCount) {
    WaitForSingleObjectEx(ControlHasWork.handle, wait, 0);
    ResetEvent(ControlEndPhase.handle);
    do {
      FUN_141b48900(&pollReads);
      while (ControlRequest *req = pControlRequestQueue->Queued.Next()) {
        req->ArrivalID = arrival++;
        Schedule(req);
      }
      ControlRequest *req = FindBestRequest(lastID, lastOffset);
      if (req) {
        if (req->bCache) {
          bool preload = req->isPreload();
          uint64_t page = req->uiOffset >> 16;
          Entry **slot = FindSlot(req->uiID, page);
          Entry *entry = *slot;
          if (entry && entry != pTombstone) {
            Unschedule(req);
            if (!preload) {
              req->pRight = entry->pWaiting;
              entry->pWaiting = req;
            }
            if (!entry->uiBusy) {
              if (UpdateEntryFileVersion(entry)) {
                *ppreloadQueueTail = entry;
                ppreloadQueueTail = &entry->pReloadRight;
                *ppreloadQueueTail = 0;
                entry->uiBusy = 1;
              } else {
                ServiceRequestsFromCache(entry);
                if (entry->uiTotalBytes)
                  _InterlockedIncrement(&entry->Referenced);
                else
                  _InterlockedExchange(&entry->Referenced, 0);
              }
            } else if (!preload)
              _InterlockedIncrement(&entry->Referenced);
            if (preload)
              release(req);
          } else {
            if (!physical)
              physical = pPhysicalRequestQueue->Free.Next();
            if (physical && (entry = GetEntry(req->uiID, page, slot)) != 0) {
              Unschedule(req);
              req->pRight = 0;
              entry->pWaiting = preload ? 0 : req;
              ++cachedBusyCount;
              ++Misses;
              physical->pFile = req->pFile;
              physical->uiOffset = page << 16;
              lastOffset = physical->uiOffset;
              physical->pEntry = entry;
              physical->pReq = 0;
              physical->uiID = req->uiID;
              lastID = physical->uiID;
              if (preload)
                release(req);
              issue(physical);
            }
          }
        } else {
          if (!physical)
            physical = pPhysicalRequestQueue->Free.Next();
          if (physical) {
            Unschedule(req);
            if (req->pDest) {
              physical->pFile = req->pFile;
              physical->uiOffset = lastOffset = req->uiOffset;
              physical->pEntry = 0;
              physical->pReq = req;
              physical->uiID = req->uiID;
              lastID = physical->uiID;
              issue(physical);
            } else {
              auto signal = req->puiSignal;
              BSEventFlag *event = req->pEventFlag;
              release(req);
              if (signal) {
                unsigned completed = *signal;
                *signal = completed + 1;
              }
              if (event)
                SetEvent(event->handle);
            }
          }
        }
      }
      if (preloadQueueHead) {
        if (!physical)
          physical = pPhysicalRequestQueue->Free.Next();
        if (physical) {
          Entry *entry = preloadQueueHead;
          ControlRequest *first = entry->pWaiting;
          if (first) {
            physical->pFile = first->pFile;
            physical->uiOffset = entry->uiPageNo << 16;
            physical->pReq = 0;
            physical->pEntry = entry;
            physical->uiID = first->uiID;
            ++cachedBusyCount;
            pPhysicalRequestQueue->Queued.Add(physical);
            SetEvent(PhysicalHasWork.handle);
            physical = 0;
          } else
            discard(entry);
          preloadQueueHead = entry->pReloadRight;
          entry->pReloadRight = 0;
          if (!preloadQueueHead)
            ppreloadQueueTail = &preloadQueueHead;
        }
      }
    } while (bRun && (pLowestPrio || preloadQueueHead) && !pActiveControl);
    if (cachedBusyCount)
      FUN_141b48900(&pollReads);
    bSignaledForWait = false;
    if (!pLowestPrio && !cachedBusyCount) {
      SetEvent(ControlEndPhase.handle);
      arrival = 0;
      wait = ~0u;
      uint64_t handled = uiUncachedHandledID;
      if (handled < uiUncacheRequestID) {
        memset(CacheTable, 0, 0x4000 * sizeof(Entry *));
        pAlloc = Entries;
        pAllocEnd = Entries + 8192;
        pTombstone = pAllocEnd;
        pOldestEntry = 0;
        pOldestHot = 0;
        HotEntryCount = 0;
        VirtualFree(pPageMemAddr, 0x20000000, 0x4000);
        pPageMemAlloc = (char *)pPageMemAddr;
        for (uint64_t id = uiUncachedHandledID + 1; id <= uiUncacheRequestID; ++id)
          uiUncachedHandledID = id;
      }
    } else
      wait = 2;
  }
}
} // namespace BSSystemFileStreamer
}   // namespace f4m_141b4d3c0

// @f4 0x141b4dc30
namespace f4m_141b4dc30 {
extern "C" __declspec(dllimport) unsigned long __stdcall
WaitForSingleObjectEx(void *, unsigned long, int);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);

struct ChunkRequest {
  char header[0x18];
  unsigned __int64 transferred;
  void *context;
  void *buffer;
  char rangeState[0x1c];
  unsigned state;
};
typedef volatile unsigned CompletionTag;
struct ReadRequest {
  char header[0x40];
  void **event;
  unsigned __int64 size;
  char readState[0x20];
  CompletionTag *completionCount;
  volatile __int64 *totalBytes;
  void *buffer;
};
struct ReadResult {
  unsigned status;
};
struct QueueEntry {
  void *stream;
  ReadResult *result;
  ChunkRequest *chunk;
  ReadRequest *read;
};
struct EntryRing {
  QueueEntry *slots[8];
  char producerSpace[0x40];
  volatile unsigned readIndex;
  char readerSpace[0x7c];
  volatile unsigned writeIndex;
  char writerSpace[0x7c];
  QueueEntry *pop() {
    QueueEntry *item;
    if (readIndex == writeIndex)
      item = 0;
    else {
      item = slots[readIndex];
      readIndex = (readIndex + 1) & 7;
      _mm_mfence();
    }
    return item;
  }
  void push(QueueEntry *item) {
    unsigned spins = 0;
    while (((writeIndex + 1) & 7) == (readIndex & 7)) {
      if (spins < 10000) {
        ++spins;
        Sleep(0);
      } else
        Sleep(1);
    }
    slots[writeIndex] = item;
    // Publish the slot before advancing the producer index.
    _mm_mfence();
    writeIndex = (writeIndex + 1) & 7;
  }
};
struct ReadQueues {
  char header[0x100];
  EntryRing pending, recycled;
};
struct ReadStorage {
  char poolState[0x150200];
  char completed;
};
struct ReadThread {
  char threadState[0x118];
  void *progressEvent;
  void *wakeEvent;
  char cacheState[0xb0];
  ReadStorage *storage;
  ReadQueues *queues;
  void *chunks;
  char workerState[0x84];
  volatile bool running;
};
extern unsigned FUN_141b47850(ReadResult *, void *, unsigned __int64, void *,
                              unsigned __int64 *);
extern void FUN_141b4ab80(void *, ChunkRequest *);
extern void FUN_141b4aab0(void *, ReadRequest *);
void FUN_141b4dc30(ReadThread *worker) {
  while (worker->running) {
    WaitForSingleObjectEx(worker->wakeEvent, ~0UL, 1);
    unsigned completed = 0;
    for (QueueEntry *entry = worker->queues->pending.pop(); entry;
         entry = worker->queues->pending.pop()) {
      ChunkRequest *chunk = entry->chunk;
      void *stream = entry->stream;
      ReadRequest *read = entry->read;
      ReadResult *result = entry->result;
      entry->chunk = 0;
      worker->queues->recycled.push(entry);
      if (chunk) {
        unsigned status = FUN_141b47850(result, chunk->buffer, 0x10000, stream,
                                        &chunk->transferred);
        result->status &= 0x80000000;
        result->status |= status;
        chunk->state = 0;
        FUN_141b4ab80(worker->chunks, chunk);
      } else {
        unsigned __int64 transferred = 0;
        unsigned status = FUN_141b47850(result, read->buffer, read->size,
                                        stream, &transferred);
        result->status &= 0x80000000;
        result->status |= status;
        if (read->totalBytes)
          _InterlockedExchangeAdd64(read->totalBytes, transferred);
        CompletionTag *count = read->completionCount;
        void **event = read->event;
        FUN_141b4aab0(&worker->storage->completed, read);
        if (count) {
          const unsigned nextTag = *count + 1;
          *count = nextTag;
        }
        if (event)
          SetEvent(*event);
      }
      if (++completed >= 16) {
        SetEvent(worker->progressEvent);
        completed = 0;
      }
    }
    if (completed)
      SetEvent(worker->progressEvent);
  }
}
}   // namespace f4m_141b4dc30

// @f4 0x141b4def0
namespace f4m_141b4def0 {
namespace BSSystemFileStreamer {

struct ControlRequest // src: PDB 1.10.155
{
    char pad00[0x58];
    ControlRequest* pLeft;   // 0x58
    ControlRequest* pRight;  // 0x60
    char pad68[0x24];
    unsigned int uiPriority; // 0x8c
    unsigned int ArrivalID;  // 0x90
    char pad94[1];
    bool bFileTreeNode;      // 0x95
    char pad96[2];
};

struct Streamer // src: PDB 1.10.155
{
    char pad00[0x250];
    ControlRequest* pPrioTree;   // 0x250
    ControlRequest* pLowestPrio; // 0x258
    ControlRequest* pFileTree;   // 0x260
    char pad268[0x10];

    void Schedule(ControlRequest* apReq); // src: PC_PDB_2019 0x141b4def0
};

} // namespace BSSystemFileStreamer

extern "C" {
void FUN_141b4bbe0(BSSystemFileStreamer::ControlRequest*& root,
                   BSSystemFileStreamer::ControlRequest* node,
                   BSSystemFileStreamer::ControlRequest*& out);
void FUN_141b4bd50(BSSystemFileStreamer::ControlRequest*& root,
                   BSSystemFileStreamer::ControlRequest* node,
                   BSSystemFileStreamer::ControlRequest*& out);
void FUN_141b4ccb0(BSSystemFileStreamer::ControlRequest*& root,
                   BSSystemFileStreamer::ControlRequest* oldNode,
                   BSSystemFileStreamer::ControlRequest* newNode);
}

void BSSystemFileStreamer::Streamer::Schedule(ControlRequest* apReq)
{
    ControlRequest* pcurr = apReq;
    FUN_141b4bbe0(pFileTree, apReq, pcurr);

    ControlRequest* pNeighbor = pcurr;
    if (pcurr == apReq)
    {
        apReq->pRight = apReq;
        apReq->pLeft = apReq;
        apReq->bFileTreeNode = true;
    }
    else
    {
        apReq->pRight = pNeighbor;
        apReq->pLeft = pNeighbor->pLeft;
        pNeighbor->pLeft->pRight = apReq;
        pNeighbor->pLeft = apReq;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        if (apReq->uiPriority < pNeighbor->uiPriority)
        {
            FUN_141b4ccb0(pFileTree, pNeighbor, apReq);
            pNeighbor->bFileTreeNode = false;
            apReq->bFileTreeNode = true;
        }
        else
        {
            apReq->bFileTreeNode = false;
            apReq->uiPriority = pNeighbor->uiPriority;
        }
    }

    FUN_141b4bd50(pPrioTree, apReq, pcurr);

    ControlRequest* pLowestPrio = this->pLowestPrio;
    if (pLowestPrio == nullptr ||
        (((unsigned __int64)apReq->uiPriority << 32) | apReq->ArrivalID) <
            (((unsigned __int64)pLowestPrio->uiPriority << 32) | pLowestPrio->ArrivalID))
    {
        this->pLowestPrio = apReq;
    }
}
}   // namespace f4m_141b4def0
