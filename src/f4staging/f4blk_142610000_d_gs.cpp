// src/f4staging/f4blk_142610000_d_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <utility>

// @f4 0x14261dbc0
namespace f4m_14261dbc0 {
namespace bnet {
class CallbackBase { public: virtual ~CallbackBase() {} };
class CdpKeyResult;
template <class T> class UniquePtr {
public:
  T *ptr;
  void (*destroy)(T *);
  UniquePtr() : ptr(0), destroy(0) {}
  ~UniquePtr() {
    if (destroy)
      destroy(ptr);
  }
};
struct FixedText {
  size_t length;
  char text[512];
  FixedText() : length(0) { text[0] = 0; }
};
class HttpResponseInfo {
public:
  int status, code;
  size_t headerCapacity;
  FixedText headers;
  size_t messageCapacity;
  FixedText message;
  HttpResponseInfo() : status(-1), code(-1) {}
};

template <class Result, class Info> class Callback : public CallbackBase {
public:
  long long id;
  bool enabled;
  Result result;
  void *pending;
  Info info;
  Callback() : id(-1), enabled(false), pending(0) {}
  virtual ~Callback() {}
};
template <class Base, class Flow> class CallbackBind : public Base {
public:
  typedef void (Flow::*Method)();
  Flow *flow;
  Method method;
  CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
  virtual ~CallbackBind() {}
};
struct OwnedRequest {
  void *job;
  void (*destroy)(void *);
  ~OwnedRequest() {
    if (destroy)
      destroy(job);
    job = 0;
  }
};

struct OwnedJob {
  void *job;
  void (*destroy)(void *);
  ~OwnedJob() {
    if (destroy)
      destroy(job);
    job = 0;
  }
};
struct JobOptions {
  void *context;
  JobOptions() : context(0) {}
};
struct JobHandle_FUN_1425eede0 {
  JobHandle_FUN_1425eede0(OwnedJob &&);

private:
  JobHandle_FUN_1425eede0(const JobHandle_FUN_1425eede0 &);

public:
  ~JobHandle_FUN_1425eede0() {
    if (destroy)
      destroy(job);
    job = 0;
  }
  void *job;
  void (*destroy)(void *);
};

struct Job { virtual ~Job(); char jobState[16]; };
struct IJobCollection { virtual void Add(JobHandle_FUN_1425eede0); };
struct Counts {
    virtual void Destroy() = 0;
    virtual void Free() = 0;
    long strong, weak;
};
struct Session;
struct SessionRef {
    Session* session;
    Counts* counts;
    ~SessionRef() {
        Counts* c = counts;
        if (c && !_InterlockedDecrement(&c->strong)) {
            c->Destroy();
            if (!_InterlockedDecrement(&c->weak)) c->Free();
        }
    }
};
struct DownloadMetadata { char manifest[0x1a8]; size_t keyLength; };
struct OwnedMetadata { DownloadMetadata* metadata; void (*release)(void*); };
struct DownloadConnection { SessionRef FUN_14264c040(); char weakHandle[0x10]; };
struct DownloadContext { char settings[0xb0]; };
class DownloadFlow : public Job, public IJobCollection {
public:
    char state[0x1a8 - 0x20];
    char service[0x20];
    DownloadConnection connection;
    DownloadContext context;
    unsigned keyIndex;
    char keyState[0x34];
    unsigned phase;
    OwnedMetadata response;
    char transfer[0x101938 - 0x2d8];
    bool cancelled;
    void FUN_14261de20();
    void FUN_14261dbc0(void*, OwnedMetadata&, unsigned long long, const HttpResponseInfo&);
};
typedef CallbackBind<Callback<UniquePtr<CdpKeyResult>, HttpResponseInfo>, DownloadFlow> KeyCallback;
extern void FUN_14261c780(DownloadFlow*, unsigned long long, const HttpResponseInfo&);
extern OwnedMetadata* FUN_14261bcc0(OwnedMetadata*, OwnedMetadata*);
extern void FUN_14261e1c0(DownloadFlow*);
extern void FUN_14261dfa0(DownloadFlow*);
extern void* FUN_142619b10(void*, Session*, DownloadContext&, const unsigned*, const KeyCallback&);
extern OwnedRequest FUN_1425e0700(void*);
extern OwnedJob FUN_142647d80(OwnedRequest&&, JobOptions);

// src: RTTI bnet::DownloadFlow
void DownloadFlow::FUN_14261dbc0(void*, OwnedMetadata& metadata, unsigned long long error, const HttpResponseInfo& info)
{
    if (error) {
        FUN_14261c780(this, error, info);
        return;
    }
    if (cancelled) {
        FUN_14261c780(this, 0x3000000000008ULL, HttpResponseInfo());
        return;
    }
    FUN_14261bcc0(&response, &metadata);
    if (!response.metadata->keyLength) {
        phase = 3;
        FUN_14261e1c0(this);
        FUN_14261dfa0(this);
        return;
    }
    SessionRef session = connection.FUN_14264c040();
    if (session.session) {
        KeyCallback::Method method = &DownloadFlow::FUN_14261de20;
        Add(FUN_142647d80(FUN_1425e0700(
            FUN_142619b10(service, session.session, context, &keyIndex, KeyCallback(this, method))),
            JobOptions()));
    } else {
        FUN_14261c780(this, 0x2000000000003ULL, info);
    }
}
}
}   // namespace f4m_14261dbc0

// @f4 0x14261de20
namespace f4m_14261de20 {
// src: reasoned from PC PDB neighbourhood f4blk_142610000 (bnet DownloadFlow callback plumbing).

struct CallbackOwnedPointer14261bd30 {
    void* pointer;
    void* release;
};

CallbackOwnedPointer14261bd30* __cdecl MoveCallbackOwnedPointer_14261bd30(
    CallbackOwnedPointer14261bd30* dst, CallbackOwnedPointer14261bd30* src);

extern "C" void FUN_14261c780(void* flow, void* constVal, void* descriptor);

// The default descriptor local.  Fields written at offsets 0x00, 0x10, 0x18,
// 0x220, 0x228.  The struct's real extent is 0x430 bytes.
struct DefaultDescriptor {
    unsigned __int64 first;       // +0x00 = 0xffffffffffffffff
    unsigned char   pad[0x8];     // +0x08..+0x0f
    unsigned __int64 zero1;       // +0x10 = 0
    unsigned char   zeroByte;     // +0x18 = 0
    unsigned char   pad2[0x207];  // +0x19..+0x21f
    unsigned __int64 zero2;       // +0x220 = 0
    unsigned char   zeroByte2;    // +0x228 = 0
    unsigned char   rest[0x207];  // +0x229..+0x42f
};

// bnet DownloadFlow-like object.  Fields touched by this function, at real offsets.
struct Flow {
    unsigned char pad[0x1a0];
    void* vtable;                 // +0x1a0, virtual call slot 0
    unsigned char pad2[0xe8];     // -> +0x290
    void* arg2;                   // +0x290
    void* arg3;                   // +0x298
    unsigned char pad3[0x101938 - 0x2a0];
    unsigned char flag;           // +0x101938
};

void FUN_14261de20(Flow* flow, void* arg2, CallbackOwnedPointer14261bd30* arg3,
                   CallbackOwnedPointer14261bd30* owned, void* param5)
{
    Flow* rbx = flow;
    if (owned)
    {
        FUN_14261c780(flow, owned, param5);
        return;
    }
    if (flow->flag)
    {
        DefaultDescriptor d;
        d.first = 0xffffffffffffffffULL;
        d.zero1 = 0;
        d.zeroByte = 0;
        d.zero2 = 0;
        d.zeroByte2 = 0;
        FUN_14261c780(flow, (void*)0x3000000000008ULL, &d);
        return;
    }
    MoveCallbackOwnedPointer_14261bd30(
        (CallbackOwnedPointer14261bd30*)((char*)flow + 0x2e0), arg3);
    void* vtable = *(void**)flow->vtable;
    ((void (__cdecl*)(Flow*, void*, void*))vtable)(
        (Flow*)((char*)flow + 0x1a0), flow->arg2, flow->arg3);
}
}   // namespace f4m_14261de20

// @f4 0x14261dfa0
namespace f4m_14261dfa0 {
extern void* (__cdecl *DAT_1465a34b8)(unsigned __int64);


namespace bnet
{
enum class BNetError : unsigned __int64 {};

struct HttpResponseText
{
    HttpResponseText() : uiLength(0) { text[0] = '\0'; }
    unsigned __int64 uiLength;
    char text[0x208];
};

struct HttpResponseInfo
{
    HttpResponseInfo() : iStatus(-1), unknown004(-1) {}
    int iStatus;
    int unknown004;
    uint8_t unknown008[0x10 - 0x8];
    HttpResponseText message;
    HttpResponseText context;
};

struct IDownloader { uint8_t unknown000[0xf0]; };

namespace _impl
{
struct Mutex { uint8_t m_criticalSection[0x28]; };
struct SharedMutex { uint8_t unknown000[0x10]; Mutex mutex; };
}
}

// src: reasoned from the placement allocation and constructor failure cleanup
namespace FUN_14148a9c0
{
struct PlacementAllocator
{
    static void* operator new(size_t, void* apMem) { return apMem; }
    static void operator delete(void* apPtr, void* apMem);
};
}

namespace FUN_1425de040
{
struct FileChunk : FUN_14148a9c0::PlacementAllocator
{
    FileChunk(bnet::IDownloader* apDownloader, unsigned char* apBuffer, unsigned __int64 auiChunkSize, unsigned __int64 auiRemaining, bnet::_impl::SharedMutex* apSharedMutex);

    bnet::IDownloader* m_fileDownloader;
    bnet::_impl::SharedMutex* m_fileDownloaderMutex;
    unsigned char* m_buffer;
    unsigned __int64 m_bytesRead;
    unsigned __int64 m_bytesToRead;
    bool m_chunkRequested;
};
}

namespace bnet
{
using FUN_1425de040::FileChunk;

class BaseCallback;

template <class ObjectType>
class UniquePtr
{
public:
    UniquePtr() : m_ptr(0), m_deleter(0) {}
    UniquePtr(ObjectType* apPtr, void (*apDeleter)(ObjectType*)) : m_ptr(apPtr), m_deleter(apDeleter) {}
    ~UniquePtr() { if (m_deleter) m_deleter(m_ptr); }


    UniquePtr& operator=(UniquePtr&& arOther)
    {
        void (*pOldDeleter)(ObjectType*) = m_deleter;
        m_deleter = arOther.m_deleter;
        arOther.m_deleter = pOldDeleter;
        ObjectType* pOldObject = m_ptr;
        m_ptr = arOther.m_ptr;
        arOther.m_ptr = pOldObject;
        if (pOldDeleter)
            pOldDeleter(pOldObject);
        arOther.m_ptr = 0;
        return *this;
    }

    ObjectType* operator->() const { return m_ptr; }
    ObjectType* m_ptr;
    void (*m_deleter)(ObjectType*);
};

class BaseCallback
{
public:
    virtual ~BaseCallback();
    virtual void Call();
    virtual UniquePtr<BaseCallback> BaseClone() const;
    virtual BNetError GetError() const;
};

template <class Stored, class Argument>
class Callback : public BaseCallback
{
public:
    void SetResult(Stored&& arVal)
    {
        bHasStored = true;
        stored = std::move(arVal);
    }
    uint8_t unknown008[0x10 - 0x8];
    bool bHasStored;
    uint8_t unknown011[0x18 - 0x11];
    Stored stored;
};

class CallbackProvider
{
public:
    virtual ~CallbackProvider();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual UniquePtr<Callback<UniquePtr<FileChunk>, HttpResponseInfo>> unknownVirtual020();
};

class ChunkSender
{
public:
    virtual ~ChunkSender();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018(UniquePtr<BaseCallback>&&);
};

class DownloadFlow
{
    void SendChunk();

    uint8_t unknown000[0x1a0];
    IDownloader downloader;
    unsigned char* pBuffer;
    uint8_t unknown298[0x2a0 - 0x298];
    unsigned __int64 uiChunkSize;
    ChunkSender* pSender;
    CallbackProvider* pCallbackProvider;
    uint8_t unknown2b8[0x2d8 - 0x2b8];
    unsigned __int64 uiRemaining;
    uint8_t unknown2e0[0x1500 - 0x2e0];
    FileChunk* pCurrentChunk;
    uint8_t unknown1508[0x101930 - 0x1508];
    _impl::SharedMutex* pSharedMutex;
};
}

using namespace bnet;

void FUN_14261c780(DownloadFlow* apFlow, BNetError aError, const HttpResponseInfo& arInfo);
void FUN_1425ddfd0(_impl::Mutex* apMutex);
void FUN_1425ddfe0(_impl::Mutex* apMutex);
UniquePtr<BaseCallback> FUN_142619fe0(UniquePtr<Callback<UniquePtr<FileChunk>, HttpResponseInfo>>&& arCallback);
void DefaultDeleteFileChunk(FileChunk* apChunk);

struct ScopedLock
{
    _impl::SharedMutex* m_mutex;
    explicit ScopedLock(_impl::SharedMutex* apMutex) : m_mutex(apMutex) { if (m_mutex) FUN_1425ddfd0(&m_mutex->mutex); }
    ~ScopedLock() { if (m_mutex) FUN_1425ddfe0(&m_mutex->mutex); }
};

static inline void DispatchCallback(ChunkSender* apSender, UniquePtr<BaseCallback>&& arCallback)
{
    if (apSender)
        apSender->unknownVirtual018(std::move(arCallback));
    else
        arCallback->Call();
}

UniquePtr<FileChunk> FUN_1426190c0(FileChunk* apPtr)
{
    try
    {
        return UniquePtr<FileChunk>(apPtr, apPtr ? &DefaultDeleteFileChunk : 0);
    }
    catch (...)
    {
        if (apPtr)
            DefaultDeleteFileChunk(apPtr);
        throw;
    }
}

// src: PDB 1.10.155
void DownloadFlow::SendChunk()
{
    UniquePtr<Callback<UniquePtr<FileChunk>, HttpResponseInfo>> spCallback = pCallbackProvider->unknownVirtual020();
    if (uiRemaining < uiChunkSize)
    {
        HttpResponseInfo info;
        FUN_14261c780(this, static_cast<BNetError>(0x17000000000005ULL), info);
        return;
    }

    uiRemaining -= uiChunkSize;
    {
        ScopedLock guard(pSharedMutex);
        if (pCurrentChunk)
            pCurrentChunk->m_fileDownloader = 0;
    }

    UniquePtr<FileChunk> spChunk = FUN_1426190c0(new (DAT_1465a34b8(sizeof(FileChunk))) FileChunk(&downloader, pBuffer, uiChunkSize, uiRemaining, pSharedMutex));

    pCurrentChunk = spChunk.m_ptr;
    spCallback->SetResult(std::move(spChunk));
    DispatchCallback(pSender, FUN_142619fe0(std::move(spCallback)));
}
}   // namespace f4m_14261dfa0
