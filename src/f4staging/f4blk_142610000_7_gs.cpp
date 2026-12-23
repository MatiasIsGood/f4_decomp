// src/f4staging/f4blk_142610000_7_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <intrin.h>
#include <vector>
#include <new>
#include <string.h>

// @f4 0x142617180
namespace f4m_142617180 {
struct CbBase_142625850
{
    virtual ~CbBase_142625850() {}
};

namespace bnet_std
{
struct void_t {};
}

namespace bnet
{
typedef void (*Deleter)(void*);

struct ConvertTag
{
    void* m_unused;
    ConvertTag() : m_unused(0) {}
};

class UploadChunkRequest;
}

namespace bnet
{
namespace FUN_1425e0700
{
class RequestOwner
{
public:
    void* m_ptr;
    Deleter m_deleter;
    explicit RequestOwner(UploadChunkRequest* ptr);
    ~RequestOwner()
    {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
};
}
using FUN_1425e0700::RequestOwner;

namespace FUN_142647d80
{
class HttpOwner
{
public:
    void* m_ptr;
    Deleter m_deleter;
    HttpOwner(RequestOwner&& other, ConvertTag tag = ConvertTag());
    ~HttpOwner()
    {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
};
}
using FUN_142647d80::HttpOwner;

namespace FUN_1425eede0
{
class RequestPtr
{
public:
    void* m_ptr;
    Deleter m_deleter;
    RequestPtr(HttpOwner&& other);
    RequestPtr(const RequestPtr& other);
    ~RequestPtr();
};
}
using FUN_1425eede0::RequestPtr;

struct Range
{
    Range() : m_first(-1), m_last(-1) {}
    int m_first;
    int m_last;
};

struct ShortText
{
    ShortText() : m_length(0) { m_text[0] = 0; }
    __int64 m_length;
    char m_text[0x208];
};

struct LongText
{
    LongText() : m_length(0) { m_text[0] = 0; }
    __int64 m_length;
    char m_text[0x200];
};

class HttpResponseInfo
{
public:
    __int64 m_code;
};

template <class R, class I>
class Callback : public CbBase_142625850
{
public:
    typedef R Result;
    Callback() : m_unk08(-1), m_unk10(false), m_unk18(0) {}
    virtual ~Callback() {}
    virtual void Invoke(R& result, I info) = 0;

    __int64 m_unk08;
    bool m_unk10;
    R m_result;
    __int64 m_unk18;
    Range m_unk20;
    __int64 m_unk28;
    ShortText m_text30;
    LongText m_text240;
};

template <class C, class O>
class CallbackBind : public C
{
public:
    typedef typename C::Result R;
    typedef void (O::*Method)(R& result, HttpResponseInfo info);

    CallbackBind(O* obj, Method method) : m_obj(obj), m_method(method) {}
    virtual void Invoke(R& result, HttpResponseInfo info) {}

    O* m_obj;
    Method m_method;
};

class Job
{
public:
    virtual void V0();
    __int64 m_unk08;
    __int64 m_unk10;
};

class IJobCollection
{
public:
    virtual void Add(RequestPtr request);
};

struct UploadInfo;
struct ChunkInfo;

struct Uploader
{
    UploadChunkRequest* FUN_142615a80(UploadInfo* upload, ChunkInfo* chunk, const CbBase_142625850& callback);
};

struct UploaderRef
{
    std::shared_ptr<Uploader> FUN_14264c040();
};

class ChunkedUploadBase : public Job, public IJobCollection
{
public:
    char m_unk20[0x158];
};

class IChunkSink
{
public:
    virtual void FUN_142617180();
    char m_unk08[0x28];
    char m_upload[8];          // 30
    UploaderRef m_uploader;    // 38
    char m_unk39[0xd7];
    char m_chunk[0xd8];        // 110
    bool m_sending;            // 1e8
};

class ChunkedUploadFlow : public ChunkedUploadBase, public IChunkSink
{
public:
    virtual void FUN_142617180();
    void FUN_142618040(bnet_std::void_t& result, HttpResponseInfo info);
};

typedef CallbackBind<Callback<bnet_std::void_t, HttpResponseInfo>, ChunkedUploadFlow> ChunkCallback;
}

// src: RTTI (class name from the CallbackBind vtable this method installs)
void bnet::ChunkedUploadFlow::FUN_142617180()
{
    m_sending = true;
    std::shared_ptr<Uploader> uploader = m_uploader.FUN_14264c040();
    if (uploader)
    {
        Add(HttpOwner(RequestOwner(uploader->FUN_142615a80(
            reinterpret_cast<UploadInfo*>(m_upload), reinterpret_cast<ChunkInfo*>(m_chunk),
            ChunkCallback(this, &ChunkedUploadFlow::FUN_142618040)))));
    }
}
}   // namespace f4m_142617180

// @f4 0x1426177a0
namespace f4m_1426177a0 {
struct CbBase_142697a10 {
    virtual ~CbBase_142697a10() {}
};
struct Sha256Context;
void Sha256Update(Sha256Context *, const unsigned char *, unsigned __int64);

namespace bnet {
enum BNetError { BNetErrorNone };
namespace _impl {
class AsyncOperation;
template <class Result, class Error> class Observable;
template <class Subject> class Observer {
public:
    void Release();
};
} // namespace _impl
} // namespace bnet

struct Source {
    char sourceState[0x18];
};
struct JobBase {
    virtual ~JobBase();
    char jobBaseState[0x10];
};
// The job object the request makes: its job base first, the observable source after it (+0x18).
struct UploadJob : JobBase, Source {};
class Handle : public bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> > {
public:
    Handle(Source *);
    ~Handle() { Release(); }
    char handleState[0x20];
    void FUN_1425adbc0(const Handle &);
};

namespace bnet {
struct FixedBuffer {
    size_t length;
    char text[512];
    FixedBuffer() : length(0) { text[0] = 0; }
};
class HttpResponseInfo {
public:
    int status;
    int serverCode;
    size_t headerCapacity;
    FixedBuffer headers;
    size_t messageCapacity;
    FixedBuffer message;
    HttpResponseInfo() : status(-1), serverCode(-1) {}
};

struct CountedResource {
    virtual void Dispose() = 0;
    virtual void Release() = 0;
    long owners;
    long weakOwners;
};
struct UploadSession;
struct SessionRef {
    UploadSession *session;
    CountedResource *control;
    ~SessionRef() {
        CountedResource *owner = control;
        if (owner && _InterlockedDecrement(&owner->owners) == 0) {
            owner->Dispose();
            if (_InterlockedDecrement(&owner->weakOwners) == 0)
                owner->Release();
        }
    }
};
struct WeakSession {
    char weakState[0x10];
    SessionRef FUN_14264c040();
};
class ChunkedUploadFlow;

template <class Result, class Info> class Callback : public CbBase_142697a10 {
public:
    virtual ~Callback() {}
    long long id;
    bool enabled;
    Result value;
    void *pending;
    Info info;
    Callback() : id(-1), enabled(false), pending(0) {}
};
template <class Base, class Flow> class CallbackBind : public Base {
public:
    Flow *flow;
    typedef void (Flow::*Method)(size_t, const size_t &, size_t, const HttpResponseInfo &);
    Method method;
    CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
};
typedef CallbackBind<Callback<unsigned long long, HttpResponseInfo>, ChunkedUploadFlow> Completion;

struct OwnedRequest {
    UploadJob *job;
    void (*destroy)(void *);
    UploadJob *Release() {
        UploadJob *p = job;
        job = 0;
        return p;
    }
    OwnedRequest() : job(0), destroy(0) {}
    void Reset() {
        if (destroy)
            destroy(job);
        job = 0;
        destroy = 0;
    }
    // Release the previous request before taking ownership of the new one.
    OwnedRequest &operator=(OwnedRequest &&other) {
        Reset();
        destroy = other.destroy;
        other.destroy = 0;
        job = other.job;
        other.job = 0;
        return *this;
    }
    ~OwnedRequest() {
        if (destroy)
            destroy(job);
        job = 0;
    }
};

struct OwnedJob {
    UploadJob *job;
    void (*destroy)(void *);
    UploadJob *Release() {
        UploadJob *p = job;
        job = 0;
        return p;
    }
    OwnedJob() : job(0), destroy(0) {}
    void Reset() {
        if (destroy)
            destroy(job);
        job = 0;
        destroy = 0;
    }
    // Release the previous request before taking ownership of the new one.
    OwnedJob &operator=(OwnedJob &&other) {
        Reset();
        destroy = other.destroy;
        other.destroy = 0;
        job = other.job;
        other.job = 0;
        return *this;
    }
    ~OwnedJob() {
        if (destroy)
            destroy(job);
        job = 0;
    }
};

typedef void (*JobDeleter)(void *);
extern void FUN_1425aeeb0(void *);

struct JobOwner {
    UploadJob *job;
    explicit JobOwner(UploadJob *p) : job(p) {}
    UploadJob *Release() {
        UploadJob *p = job;
        job = 0;
        return p;
    }
    ~JobOwner() {
        if (job)
            delete job;
    }

private:
    JobOwner(const JobOwner &);
    JobOwner &operator=(const JobOwner &);
};

struct JobHandle {
    UploadJob *job;
    JobDeleter destroy;
    JobHandle(JobOwner &&source, JobDeleter deleter) : job(source.Release()), destroy(deleter) {}
    ~JobHandle() {
        if (destroy)
            destroy(job);
        job = 0;
    }
    JobHandle(const JobHandle &);
};

// The returned handle takes the job pointer and the supplied cleanup callback.
// @f4-second-body 0x1425eedb0
JobHandle FUN_1425eedb0(OwnedJob &&source, JobDeleter deleter) {
    JobOwner owner(source.Release());
    return JobHandle(static_cast<JobOwner &&>(owner), deleter);
}

// The factory passes its return buffer directly to the handle builder.
// @f4-second-body 0x1425eede0
JobHandle FUN_1425eede0(OwnedJob &&source) {
    return FUN_1425eedb0(static_cast<OwnedJob &&>(source), FUN_1425aeeb0);
}

struct JobCollection {
    virtual void Add(JobHandle);
};
struct JobOptions {
    void *context;
    JobOptions() : context(0) {}
};
struct UploadDestination {
    char destinationState[8];
};
template <size_t N> struct UploadString {
    std::vector<char> heap;
    size_t size;
    char local[N];
    const char *data() const {
        return heap.capacity() ? heap.data() : local;
    }
};
struct UploadRequest;
struct Lock {
    char lockState[0x10];
};
struct LockedOwner {
    char ownerState[0x10];
    Lock lock;
};
struct Link {
    void *back;
};

extern void FUN_1425ddfd0(Lock *);
extern void FUN_1425ddfe0(Lock *);
extern OwnedRequest FUN_1425e0700(UploadRequest *);
extern OwnedJob FUN_142647d80(OwnedRequest &&, JobOptions);
extern UploadRequest *FUN_142615b00(UploadSession *, const UploadDestination &, const char *const &, const unsigned long long &,
                                    const unsigned long long &, const unsigned char *const &, const unsigned long long &,
                                    const CbBase_142697a10 &);

struct Guard {
    LockedOwner *held;
    Guard(LockedOwner *o) : held(o) {
        if (held)
            FUN_1425ddfd0(&held->lock);
    }
    ~Guard() {
        if (held)
            FUN_1425ddfe0(&held->lock);
    }
};
struct FlowJob { virtual ~FlowJob(); char data[16]; };
class ChunkedUploadFlow : public FlowJob, public JobCollection {
public:
    void FUN_142617be0(size_t, const size_t &, size_t, const HttpResponseInfo &);

    char collectionState[0x1a8 - 0x18 - sizeof(JobCollection)];
    UploadDestination destination;      // +0x1a8
    WeakSession session;                // +0x1b0
    UploadString<10> name;              // +0x1c0
    int platform;
    bool hasPlatform;
    UploadString<96> contentType;
    unsigned long long chunkLimit;      // +0x278
    unsigned long long chunkIndex;      // +0x280
    unsigned long long chunkSize;       // +0x288
    const unsigned char *chunkData;     // +0x290
    unsigned long long chunkBytes;      // +0x298
    Handle uploadHandle;                // +0x2a0
    size_t totalBytes, sentBytes;
    void *dispatcher;
    char hash[0x350 - 0x2d8];           // +0x2d8
    Link *link;                         // +0x350
    LockedOwner *owner;                 // +0x358
    bool finished;                     // +0x360
    unsigned long long FUN_1426177a0();
    void FUN_142617400(unsigned long long, const HttpResponseInfo &);
};

// src: RTTI bnet::ChunkedUploadFlow
unsigned long long ChunkedUploadFlow::FUN_1426177a0() {
    {
        Guard guard(owner);
        if (link) {
            link->back = 0;
            link = 0;
        }
    }
    Sha256Update(reinterpret_cast<Sha256Context *>(hash), chunkData, chunkBytes);
    if (finished)
        return 0x3000000000008ULL;
    if (chunkIndex < chunkLimit) {
        ++chunkIndex;
        OwnedJob job;
        {
            SessionRef active = session.FUN_14264c040();
            UploadSession *current = active.session;
            if (current) {
                Completion::Method target = &ChunkedUploadFlow::FUN_142617be0;
                const char *filename = name.data();
                Completion completion(this, target);
                job = FUN_142647d80(
                    FUN_1425e0700(FUN_142615b00(current, destination, filename, chunkSize, chunkIndex, chunkData, chunkBytes, completion)),
                    JobOptions());
            } else {
                FUN_142617400(0x2000000000003ULL, HttpResponseInfo());
                return 0x2000000000003ULL;
            }
        }
        uploadHandle.FUN_1425adbc0(Handle(static_cast<Source *>(job.job)));
        Add(FUN_1425eede0(static_cast<OwnedJob &&>(job)));
        return 0;
    }
    return 0x17000000000002ULL;
}
}
}   // namespace f4m_1426177a0

// @f4 0x142617be0
namespace f4m_142617be0 {
extern const char DAT_143051780[];
extern void *(*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void *);
namespace bnet_std {
struct void_t {};
} // namespace bnet_std
namespace bnet {
template <class T> struct HeapAllocator : std::allocator<T> {
  template <class U> struct rebind {
    typedef HeapAllocator<U> other;
  };
  HeapAllocator() {}
  template <class U> HeapAllocator(const HeapAllocator<U> &) {}
  T *allocate(size_t);
  void deallocate(T *memory, size_t) { DAT_1465a34c0(memory); }
};
struct DigestText {
  std::vector<char, HeapAllocator<char>> heap;
  size_t length;
  char local[65];
  DigestText() : length(0) {
    local[0] = 0;
    heap.clear();
  }
  char *data() { return heap.capacity() ? heap.data() : local; }
};
struct DigestState {
  unsigned digest[8];
  unsigned __int64 bytes;
  unsigned char block[64];
};
extern void FUN_142698b70(DigestState *, unsigned *);
extern void FUN_142618a90(DigestText *, const char *, ...);
struct FixedText {
  size_t length;
  char text[512];
  FixedText() : length(0) { text[0] = 0; }
};
class HttpResponseInfo {
public:
  int status, serverCode;
  size_t headerCapacity;
  FixedText headers;
  size_t messageCapacity;
  FixedText message;
  HttpResponseInfo() : status(-1), serverCode(-1) {}
};
class CallbackBase {
public:
  virtual ~CallbackBase() {}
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
template <class T> struct Owned {
  T *p;
  void (*destroy)(void *);
  void Reset() {
    if (destroy)
      destroy(p);
    p = 0;
  }
  Owned &operator=(Owned &&other) {
    void (*d)(void *) = destroy;
    destroy = other.destroy;
    other.destroy = d;
    T *old = p;
    p = other.p;
    other.p = old;
    other.Reset();
    return *this;
  }
  ~Owned() { Reset(); }
};
struct Job;
struct NewJob;
struct FlowJob;
struct UploadCallback {
  virtual ~UploadCallback();
  long long id;
  bool started;
  Owned<Job> job;
  void Start(Owned<Job> &&pending) {
    started = true;
    job = static_cast<Owned<Job> &&>(pending);
  }
};
struct CallbackFactory {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual Owned<UploadCallback> Create();
};
struct Runnable {
  virtual ~Runnable();
  virtual void Run();
};
struct Dispatcher {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void Post(const Owned<Runnable> &);
};
struct JobHandle_FUN_1425eede0 {
  JobHandle_FUN_1425eede0(Owned<FlowJob> &&);
  void *ptr;
  void (*release)(void *);
};
typedef JobHandle_FUN_1425eede0 JobHandle;
struct JobCollection {
  virtual void Add(const JobHandle &);
  void Append(const JobHandle &job) { Add(job); }
};
struct JobBase {
  virtual ~JobBase();
  char jobState[16];
};
struct OwnerLock {
  void *vtable;
  long refs, weak;
  char mutex[8];
};
extern void FUN_1425ddfd0(void *);
extern void FUN_1425ddfe0(void *);
struct Guard {
  OwnerLock *owner;
  explicit Guard(OwnerLock *o) : owner(o) {
    if (owner)
      FUN_1425ddfd0(owner->mutex);
  }
  ~Guard() {
    if (owner)
      FUN_1425ddfe0(owner->mutex);
  }
};
struct Session;
struct RefControl {
  virtual void Dispose() = 0;
  virtual void Release() = 0;
  long owners, weakOwners;
};
struct SessionRef {
  Session *session;
  RefControl *control;
  ~SessionRef() {
    RefControl *owner = control;
    if (owner && !_InterlockedDecrement(&owner->owners)) {
      owner->Dispose();
      if (!_InterlockedDecrement(&owner->weakOwners))
        owner->Release();
    }
  }
};
struct WeakSession {
  Session *session;
  RefControl *control;
  SessionRef FUN_14264c040();
};
class IUgcUploader;
struct ChunkToken {
  IUgcUploader *uploader;
  int kind;
  size_t index, chunkSize;
  OwnerLock *owner;
  ChunkToken(IUgcUploader *flow, size_t chunk, size_t size, OwnerLock *link)
      : uploader(flow), kind(1), index(chunk), chunkSize(size), owner(link) {
    _InterlockedExchangeAdd(&link->refs, 1);
  }
};
struct Destination {
  size_t id;
};
class UgcChunkedUploadCompletionRequest_FUN_142697730 {
public:
  char state[0x22668];
  // The constructor consumes a session, a destination, a chunk value, digest
  // text and a bound callback.
  UgcChunkedUploadCompletionRequest_FUN_142697730(Session *,
                                                  const Destination &, size_t,
                                                  const char *,
                                                  const CallbackBase &);
  static void *operator new(size_t, void *storage) { return storage; }
};
typedef UgcChunkedUploadCompletionRequest_FUN_142697730
    UgcChunkedUploadCompletionRequest;
extern void FUN_142618980(UploadCallback *, const HttpResponseInfo &);
extern Owned<Job> FUN_1426155d0(ChunkToken *);
extern Owned<Runnable> FUN_142616070(const Owned<UploadCallback> &);
extern Owned<NewJob> FUN_1425e0700(UgcChunkedUploadCompletionRequest *);
struct JobOptions {
  void *context;
  JobOptions() : context(0) {}
};
extern Owned<FlowJob> FUN_142647d80(Owned<NewJob> &&, JobOptions);

class QueuedComposite : public JobBase, public JobCollection {
  char compositeState[0x180];
};
class IUgcUploader {
public:
  virtual ~IUgcUploader();
};
class ChunkedUploadFlow : public QueuedComposite, public IUgcUploader {
public:
  Destination destination;
  WeakSession session;
  char configuration[0xb8];
  size_t chunkLimit, chunkIndex, chunkSize;
  const unsigned char *chunkData;
  size_t chunkBytes;
  char uploadHandle[0x28];
  size_t sentBytes;
  Dispatcher *dispatcher;
  DigestState hash;
  CallbackFactory *factory;
  void (*factoryDeleter)(void *);
  ChunkToken *token;
  OwnerLock *owner;
  void FUN_142617400(unsigned __int64, const HttpResponseInfo &);
  void FUN_142617520();
  void FUN_142618280();
  void FUN_142617be0(unsigned __int64, const unsigned __int64 &,
                     unsigned __int64, const HttpResponseInfo &);
  void Dispatch(const Owned<Runnable> &task) {
    if (dispatcher)
      dispatcher->Post(task);
    else
      task.p->Run();
  }
};
typedef CallbackBind<Callback<bnet_std::void_t, HttpResponseInfo>,
                     ChunkedUploadFlow>
    Completion;
static __forceinline void QueueCompletion(ChunkedUploadFlow *flow,
                                          Session *session, char *digest,
                                          Completion &callback) {
  flow->Append(JobHandle(FUN_142647d80(
      FUN_1425e0700(
          new (DAT_1465a34b8(sizeof(UgcChunkedUploadCompletionRequest)))
              UgcChunkedUploadCompletionRequest(session, flow->destination,
                                                flow->chunkSize, digest,
                                                callback)),
      JobOptions())));
}
// src: RTTI bnet::ChunkedUploadFlow
void ChunkedUploadFlow::FUN_142617be0(unsigned __int64,
                                      const unsigned __int64 &,
                                      unsigned __int64 error,
                                      const HttpResponseInfo &info) {
  {
    Guard guard(owner);
    if (token) {
      token->uploader = 0;
      token = 0;
    }
  }
  if (error) {
    FUN_142617400(error, info);
    return;
  }
  sentBytes += chunkBytes;
  if (chunkIndex < chunkLimit) {
    Owned<UploadCallback> callback = factory->Create();
    FUN_142618980(callback.p, info);
    FUN_142617520();
    token = new (DAT_1465a34b8(sizeof(ChunkToken)))
        ChunkToken(this, chunkIndex, chunkSize, owner);
    callback.p->Start(FUN_1426155d0(token));
    Dispatch(FUN_142616070(callback));
    return;
  }
  unsigned words[8];
  FUN_142698b70(&hash, words);
  DigestText digest;
  FUN_142618a90(&digest, DAT_143051780, words[7], words[6], words[5], words[4],
                words[3], words[2], words[1], words[0]);
  char *hex = digest.data();
  size_t count = digest.length / 2;
  for (size_t i = 0; i < count / 2; ++i) {
    unsigned short low;
    memcpy(&low, hex + 2 * i, 2);
    size_t back = count - i - 1;
    memcpy(hex + 2 * i, hex + 2 * back, 2);
    memcpy(hex + 2 * back, &low, 2);
  }
  SessionRef active = session.FUN_14264c040();
  if (active.session) {
    Completion::Method method = &ChunkedUploadFlow::FUN_142618280;
    char *text = digest.data();
    Completion completion(this, method);
    QueueCompletion(this, active.session, text, completion);
  } else
    FUN_142617400(0x2000000000003ULL, info);
}
} // namespace bnet
}   // namespace f4m_142617be0
