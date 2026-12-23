// src/f4staging/f4blk_141cb0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>

// @f4 0x141cb2740
namespace f4m_141cb2740 {
typedef void* HANDLE;
extern "C" __declspec(dllimport) HANDLE __stdcall CreateEventA(void*, int, int, const char*);

class BSThread {
    unsigned char threadData[72];
public:
    BSThread();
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
    BSTSingletonSDM() { DAT_145fff158 = static_cast<T*>(this); }
};
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char*, unsigned*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);
inline void* Allocate(size_t size) {
    if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), size, 0, false);
}
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
struct BSEventFlag {
    HANDLE handle;
    BSEventFlag(bool manual = false) : handle(CreateEventA(0, manual, false, 0)) {}
};
class BSReadWriteLock {
    unsigned uiWriterThread;
    volatile unsigned uiLock;
public:
    BSReadWriteLock();
};
namespace BSBTreeFile { class MemoryPager { public: unsigned uiPageSize; protected: MemoryPager(unsigned, unsigned); }; }
extern char DAT_14378a314;
extern bool DAT_145fff110;
extern void FUN_141cb22e0(void*);
extern void FUN_141cb20d0(void*);
extern void FUN_141cb1ed0(void*, void*);
extern void FUN_141b7da30(void*);
extern void FUN_141b714c0(void*);
extern void FUN_141b71550(void*);
extern bool FUN_141b15a30(BSThread*, int, const char*);
extern void FUN_141b15ba0(BSThread*, int);
extern void* simpleMalloc(void*, unsigned, unsigned);
extern void simpleFree(void*, void*);
namespace BSTextureStreamer {
class StreamDetailI {
    bool active;
public:
    StreamDetailI() : active(true) {}
    virtual ~StreamDetailI();
    virtual void SetAllocator(void* (*)(void*,unsigned,unsigned),void (*)(void*,void*)) = 0;
    virtual void Initialize(void*) = 0;
    virtual void Start() = 0;
    virtual void Stop() = 0;
    virtual void Reset() = 0;
    virtual void Finish() = 0;
    virtual bool IsReady() = 0;
};
class zlibStreamDetail : public StreamDetailI {
    unsigned char stream[88];
public:
    zlibStreamDetail() {}
    virtual ~zlibStreamDetail();
    virtual void SetAllocator(void* (*)(void*,unsigned,unsigned),void (*)(void*,void*));
    virtual void Initialize(void*);
    virtual void Start();
    virtual void Stop();
    virtual void Reset();
    virtual void Finish();
    virtual bool IsReady();
    static void* operator new(size_t size) { return Allocate(size); }
};
struct RequestQueueType {
    unsigned char requests[623616];
    RequestQueueType() { FUN_141cb22e0(this); }
};
struct EscalateQueueType {
    unsigned char requests[2304];
    EscalateQueueType() { FUN_141cb20d0(this); }
};
class Pager : public BSBTreeFile::MemoryPager {
    unsigned pageState;
public:
    Pager() : MemoryPager(0, 4096) {}
};
struct TextureIndex {
    unsigned char index[3168];
    TextureIndex(Pager* pager) { FUN_141cb1ed0(this,pager); }
};
struct LooseTextureSet {
    void* policy;
    unsigned flags, capacity, freeCount, lastFree;
    void* sentinel;
    void* allocator;
    void* entries;
    LooseTextureSet() : capacity(0), freeCount(0), lastFree(0), sentinel(&DAT_14378a314), entries(0) {}
};
typedef BSTEventSink<BSResource::NameFoundEvent> NameSink;
typedef BSTEventSink<BSResource::Archive2::RegisteredEvent> RegisteredSink;
typedef BSTEventSink<BSResource::Archive2::ClearRegistryEvent> ClearSink;
class Manager : public BSThread, public NameSink, public RegisteredSink, public ClearSink, public BSTSingletonSDM<Manager> {
    __declspec(align(128)) RequestQueueType RequestQueue;
    EscalateQueueType EscalateQueue;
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
    Manager();
};

// src: PC_PDB_2019 0x141cb2740
Manager::Manager() : pThreadShadowBuffer(0), HasWork(false), AnyTextureComplete(true),
    StreamArrayLock(BSReadWriteLock()), Tr(&Pg), bRun(true), bThreadActive(false) {
    DAT_145fff110 = true;
    MemoryContext context(42);
    pThreadZStream.reset(new zlibStreamDetail);
    pThreadZStream->SetAllocator(simpleMalloc, simpleFree);
    pThreadZStream->Initialize(0);
    pThreadShadowBuffer = Allocate(0x80000);
    if (pThreadZStream->IsReady()) {
        FUN_141b7da30(static_cast<NameSink*>(this));
        FUN_141b714c0(static_cast<RegisteredSink*>(this));
        FUN_141b71550(static_cast<ClearSink*>(this));
        FUN_141b15a30(this, 0x10000, "BSTextureStreamer");
        FUN_141b15ba0(this, 0);
    }
}
}
}   // namespace f4m_141cb2740
