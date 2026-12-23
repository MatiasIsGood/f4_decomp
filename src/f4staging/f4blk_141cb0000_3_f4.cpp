// src/f4staging/f4blk_141cb0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <memory>
#include <intrin.h>

// @f4 0x141cb30c0
namespace f4m_141cb30c0 {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void*);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
extern void FUN_141b71570(void *);
extern void FUN_141b714e0(void *);
extern void FUN_141b7da50(void *);
extern void FUN_140d0e230(void *);
extern void FUN_141cb2d40(void *);
extern void FUN_141b16b20(unsigned *);
extern void FUN_141b41e60(BSFixedString *);
extern bool DAT_145fff110;
class BSThread {
    unsigned char threadData[72];
public:
    virtual ~BSThread();
};
namespace BSResource {
    struct NameFoundEvent;
    namespace Archive2 { class RegisteredEvent; struct ClearRegistryEvent; }
}
template<class T> class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual unsigned ProcessEvent(const T&, void*) = 0;
};
namespace BSTextureStreamer { class Manager; }
extern BSTextureStreamer::Manager* DAT_145fff158;
template<class T> class BSTSingletonSDM {
public:
    ~BSTSingletonSDM() { DAT_145fff158 = 0; }
};
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct TextureEntry {
  char resourceState[0x18];
  TextureEntry *nextRelease;
};
extern bool FUN_141b6e100(TextureEntry *);
struct SafeSleep {
  unsigned count;
  SafeSleep() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else
      Sleep(1);
  }
};
struct QueueLock {
  volatile long value;
  void acquire() {
    SafeSleep backoff;
    while (_InterlockedCompareExchange(&value, 1, 0)) {
      backoff.wait();
    }
    _mm_mfence();
  }
  void release() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};
template <class Mutex> struct LockPolicy {
  static void Lock(Mutex &m) { m.acquire(); }
  static void Unlock(Mutex &m) { m.release(); }
};
struct ReleaseQueue {
  QueueLock lock;
  TextureEntry *head;
  TextureEntry **tail;
  void append(TextureEntry *entry) {
    BSAutoLock<QueueLock, LockPolicy> guard(lock);
    *tail = entry;
    tail = &entry->nextRelease;
  }
};
struct TextureDatabase {
  char entryStorage[0x22700];
  ReleaseQueue queues[64];
  volatile unsigned current;
  void enqueue(TextureEntry *entry, unsigned index) {
    queues[index % 64].append(entry);
  }
  void release(TextureEntry *entry) { enqueue(entry, current + 63); }
};
extern TextureDatabase *DAT_1458d0800;
struct TextureHandle {
  TextureEntry *entry;
  __forceinline ~TextureHandle() {
    if (entry) {
      TextureEntry *old = entry;
      TextureDatabase *database = DAT_1458d0800;
      if (FUN_141b6e100(old)) database->release(old);
    }
  }
};
struct BSEventFlag { void *handle; ~BSEventFlag() { CloseHandle(handle); } };
class BSReadWriteLock { unsigned uiWriterThread; volatile unsigned uiLock; };
namespace BSBTreeFile { class MemoryPager { unsigned uiPageSize; protected: ~MemoryPager(); }; }
namespace BSResource {
class Stream {
public:
    virtual ~Stream() throw();
    virtual unsigned DoOpen();
    virtual void DoClose();
    unsigned uiTotalSize;
    long uiFlags;

    void Close() {
        long flags;
        do {
            flags = uiFlags;
        } while (_InterlockedCompareExchange(&uiFlags, flags & ~14L, flags) != flags);
        DoClose();
    }
    void IncRef() throw() {
        long current = uiFlags;
        long expected;
        do {
            expected = current;
            current = _InterlockedCompareExchange(&uiFlags, expected + 0x1000, expected);
        } while (current != expected);
    }
    void DecRef() throw() {
        long current = uiFlags;
        long expected, updated;
        do {
            expected = current;
            updated = current - 0x1000;
            current = _InterlockedCompareExchange(&uiFlags, updated, expected);
        } while (current != expected);
        if ((updated & 0xfffff000) == 0)
            delete this;
    }
};
}
template <class T>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() throw() {
        if (ptr)
            ptr->DecRef();
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs) throw() {
        T* old = ptr;
        if (old != rhs.ptr) {
            ptr = rhs.ptr;
            if (ptr)
                ptr->IncRef();
            if (old)
                old->DecRef();
        }
        return *this;
    }
    T* operator->() const { return ptr; }
};

namespace BSTextureStreamer {
class StreamDetailI {
public:
  virtual ~StreamDetailI();
  virtual void SetAllocator();
  virtual void Initialize();
  virtual void Start();
  virtual void Stop();
  virtual void Reset();
  virtual void Finish();
  virtual bool IsReady();
  virtual void Shutdown();
};
class Pager : public BSBTreeFile::MemoryPager { unsigned pageState; };
struct TextureIndex {
  void *pager;
  struct IndexTable { unsigned *entries; ~IndexTable() { FUN_141b16b20(entries); } } table;
  char dataFiles[0x10];
  struct StreamArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~StreamArray() { FUN_141cb2d40(this); }
  } streams;
  char tree[3168-56];
  bool GetStream(unsigned i, BSTSmartPointer<BSResource::Stream> &stream) {
    bool found = i < streams.size;
    if (found) stream = static_cast<BSTSmartPointer<BSResource::Stream> *>(streams.data)[i];
    return found;
  }
};
struct LooseTextureSet { void *policy; char table[40]; ~LooseTextureSet() { FUN_140d0e230(table); } };
struct ChunkDesc {
  unsigned __int64 uiOffset;
  unsigned uiSize;
  char chunkState[12];
  ~ChunkDesc();
};
struct TextureName : BSFixedString { ~TextureName() { FUN_141b41e60(this); } };
struct NativeDesc { __forceinline ~NativeDesc() {} char entryHeader[24]; ChunkDesc chunks[4]; TextureName name; };
struct TexturePtr {
  NiRefObject *pObject;
  __forceinline ~TexturePtr() { if (pObject) pObject->DecRefCount(); }
};
struct TextureRequest {
  __forceinline ~TextureRequest() {}
  NativeDesc Desc;
  unsigned uiUncompressedSizesA[4];
  uintptr_t uiParentAndBlack;
  TextureRequest *pLeft, *pRight, **ppRoot, *pNext, *pAuxBatchLink;
  TextureHandle Handle;
  TexturePtr spTexture;
  TextureName Name;
  volatile unsigned *puiUserTag;
  void *pInputBuffer;
  unsigned uiMinLODOrSlice, uiPriority, uiReqID, uiTotalLoadSize;
  volatile unsigned uiIoTag;
  unsigned uiIoTagValue;
  unsigned short usFirstDesiredChunk, usLastDesiredChunk;
  int eType;
  bool bForceSRGB, bAllowDegrade, bEscalated, bQueueAllocated, bNeedTagSignal,
      bDegradeInProgress;
};
struct TextureEscalateRequest {
  TextureHandle Handle;
};

struct RequestQueues {
  __forceinline ~RequestQueues() {}
  TextureRequest requests[2048];
  char pending[0x8200], free[0x8200];
};
struct EscalationQueues {
  TextureEscalateRequest requests[32];
  char pending[0x400], free[0x400];
};
typedef BSTEventSink<BSResource::NameFoundEvent> NameSink;
typedef BSTEventSink<BSResource::Archive2::RegisteredEvent> RegisteredSink;
typedef BSTEventSink<BSResource::Archive2::ClearRegistryEvent> ClearSink;
class Manager : public BSThread, public NameSink, public RegisteredSink, public ClearSink, public BSTSingletonSDM<Manager> {
    __declspec(align(128)) RequestQueues RequestQueue;
    EscalationQueues EscalateQueue;
    std::unique_ptr<StreamDetailI> pThreadZStream;
    void* pThreadShadowBuffer;
    void* pRootRequest;
    void* pLowestRequest;
    BSEventFlag HasWork, AnyTextureComplete;
    BSReadWriteLock StreamArrayLock;
    Pager Pg;
    TextureIndex Tr;
    LooseTextureSet LooseTexturesToRemove;
    bool bRun;
    volatile bool bThreadActive;
public:
    virtual ~Manager();
    virtual unsigned ProcessEvent(const BSResource::NameFoundEvent&, void*);
    virtual unsigned ProcessEvent(const BSResource::Archive2::RegisteredEvent&, void*);
    virtual unsigned ProcessEvent(const BSResource::Archive2::ClearRegistryEvent&, void*);
};

// src: PC_PDB_2019 0x141cb30c0
Manager::~Manager() {
  if (bRun) {
    bRun = false;
    SetEvent(HasWork.handle);
    while (bThreadActive == true) Sleep(16);
  }
  for (unsigned i = 0; i < Tr.streams.size; ++i) {
    BSTSmartPointer<BSResource::Stream> stream;
    if (Tr.GetStream(i, stream)) stream->Close();
  }
  pThreadZStream->Shutdown();
  void *buffer = pThreadShadowBuffer;
  MemoryManager::Instance().Deallocate(buffer, false);
  FUN_141b71570(static_cast<ClearSink *>(this));
  FUN_141b714e0(static_cast<RegisteredSink *>(this));
  FUN_141b7da50(static_cast<NameSink *>(this));
  DAT_145fff110 = false;
}
}
}   // namespace f4m_141cb30c0

// @f4 0x141cb3630
namespace f4m_141cb3630 {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    uint32_t uiRefCount;
};

class NiTexture : public NiRefObject {
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        T* pObject = m_pObject;
        if (pObject) {
            uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&pObject->uiRefCount));
            if (newRefCount == 0) {
                pObject->DeleteThis();
            }
        }
    }
    T* m_pObject;
};

namespace BSGraphics { struct TextureHeader {}; }
namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
    struct EntryBase;

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    template <class T, class A> class Entry {};

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

}

typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> TextureEntry;

namespace BSResource {
    template <> class EntryDB<BSTextureDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryQueue<TextureEntry> aQueues[64];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* DAT_1458d0800;

namespace BSResource {
    template <class T, class DB> class RHandleType {
    public:
        ~RHandleType() {
            T* pEntry = this->pEntry;
            if (pEntry) {
                DB* pDB = DAT_1458d0800;
                if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)pEntry)) {
                    const uint64_t& ruiPrev = pDB->uiQueueIndex + 63;
                    pDB->aQueues[ruiPrev & 63].Push(pEntry);
                }
            }
        }
        T* pEntry;
    };
}

namespace BSTextureStreamer {
    struct NativeDescHeader {
    uint64_t unk00;
    uint64_t unk08;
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
        BSFixedString Name;
    };

    class TextureRequest {
    public:
        // src: PC_PDB_2019 0x141cb3630
        ~TextureRequest();

        NativeDescHeader Desc;
        uint32_t uiUncompressedSizesA[4];
        uint64_t uiParentAndBlack;
        TextureRequest* pLeft;
        TextureRequest* pRight;
        TextureRequest** ppRoot;
        TextureRequest* pNext;
        TextureRequest* pAuxBatchLink;
        BSResource::RHandleType<TextureEntry, BSResource::EntryDB<BSTextureDB::DBTraits> > Handle;
        NiPointer<NiTexture> spTexture;
        BSFixedString Name;
    };

    TextureRequest::~TextureRequest() {
    }
}
}   // namespace f4m_141cb3630
