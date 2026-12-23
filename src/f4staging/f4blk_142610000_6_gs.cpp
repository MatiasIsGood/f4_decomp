// src/f4staging/f4blk_142610000_6_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <new>
#include <cstring>
#include <algorithm>
#include <vector>
#include <type_traits>

// @f4 0x142616660
namespace f4m_142616660 {
extern void *(*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void *);
extern void FUN_14264c010(void *, const void *);



struct CbBase_142697a10 { virtual ~CbBase_142697a10() {} };
namespace bnet {
namespace ta {
struct ThreadSafe {};
struct ErrorPropagation {};
}
class CallbackBase : public CbBase_142697a10 {
public:
  virtual ~CallbackBase() {}
};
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
  typedef void (Flow::*Method)(void *);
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
class Job {
public:
  virtual ~Job() {}
  char jobState[16];
};
class IJobCollection {
public:
  virtual ~IJobCollection() {}
  void FUN_1425ecd40(JobHandle_FUN_1425eede0);
};
template <class Thread> class Composite : public Job, public IJobCollection {
public:
  Composite();
  char compositeState[0x178 - 0x20];
};
template <class Thread, class Error> class Sequence : public Composite<Thread> {
public:
  virtual ~Sequence() {}
};
enum BNetError { success };
namespace _impl {
class AsyncOperation {
public:
  virtual ~AsyncOperation() {}
  long long operationId;
  char operationState[0x18];
};
template <class T, class E> class Observable : public T {
public:
  Observable();
  virtual ~Observable() {}
};
class RefCount {
public:
    explicit RefCount(long initial) : refs(0) { refs = initial; }
    virtual ~RefCount() {}
private:
    std::atomic<long> refs;
};
class CriticalSection_FUN_1425ddfa0 {
public:
  CriticalSection_FUN_1425ddfa0();
  ~CriticalSection_FUN_1425ddfa0();
private:
  char nativeSection[0x28];
};
class SharedMutex : public RefCount {
public:
  SharedMutex() : RefCount(1) {}
  virtual ~SharedMutex() {}
  CriticalSection_FUN_1425ddfa0 lock;
  static void *operator new(size_t, void* p) { return p; }
};
}
class IUgcUploader {
public:
    virtual ~IUgcUploader() {}
};
struct Session;
struct SessionRef { Session* session; void* control; };
struct WeakSession {
    void* session;
    void* control;
    WeakSession(const SessionRef& connection) { FUN_14264c010(this, &connection); }
    ~WeakSession();
};
extern void FUN_1425942c0(void*, const char*);
extern void FUN_1425bfc00(void*, const char*);
template<class T> struct UploadAllocator : std::allocator<T> {
    template<class U> struct rebind { typedef UploadAllocator<U> other; };
    UploadAllocator() {}
    template<class U> UploadAllocator(const UploadAllocator<U>&) {}
    T* allocate(size_t n) { return static_cast<T*>(DAT_1465a34b8(n * sizeof(T))); }
    void deallocate(T* memory, size_t) { DAT_1465a34c0(memory); }
};
template<unsigned N> struct UploadString {
    std::vector<char, UploadAllocator<char> > heap;
    size_t length;
    char text[N];
    UploadString(const char* source) : length(0) {
        text[0] = 0;
        heap.clear();
        if (N == 10) FUN_1425942c0(this, source);
        else FUN_1425bfc00(this, source);
    }
    const char* data() const { return heap.capacity() ? heap.data() : text; }
};
struct OptionalPlatform {
    int platform;
    bool present;
    OptionalPlatform(const OptionalPlatform& other) : present(other.present) {
        if (other.present) platform = other.platform;
    }
    ~OptionalPlatform() { if (present) present = false; }
};
struct UploadHandle {
    void* state[4];
    UploadHandle();
    ~UploadHandle();
};
extern void FUN_1425adae0(UploadHandle*);
inline UploadHandle::UploadHandle() { FUN_1425adae0(this); }
struct DigestState {
    unsigned digest[8];
    size_t bytes;
    unsigned char block[64];
    DigestState() { memset(this, 0, sizeof(*this)); }
};
extern void FUN_142698d90(DigestState*);
class UgcChunkedUploadInitiationRequest {
public:
    UgcChunkedUploadInitiationRequest(const void*, const void*, const char*, OptionalPlatform,
                                     const char*, size_t, const CbBase_142697a10&);
    static void* operator new(size_t, void* p) { return p; }
private:
    char requestState[0x22668];
};
extern OwnedRequest FUN_1425e0700(UgcChunkedUploadInitiationRequest*);
extern OwnedJob FUN_142647d80(OwnedRequest&&, JobOptions);
struct UploadCallback {
    void* vtable;
    long long operationId;
};
struct CallbackFactory {
    virtual ~CallbackFactory();
    virtual void release();
    virtual void cancel();
    virtual void notify();
    virtual UniquePtr<UploadCallback> create();
};
class ChunkedUploadFlow : public Sequence<ta::ThreadSafe,ta::ErrorPropagation>,
                          public _impl::Observable<_impl::AsyncOperation,BNetError>, public IUgcUploader {
public:
    const void* destination;
    WeakSession session;
    UploadString<10> name;
    OptionalPlatform platform;
    UploadString<96> contentType;
    size_t chunkLimit, chunkIndex, chunkSize;
    const unsigned char* chunkData;
    size_t chunkBytes;
    UploadHandle handle;
    size_t totalBytes, sentBytes;
    void* dispatcher;
    std::aligned_storage<sizeof(DigestState), std::alignment_of<DigestState>::value>::type hashStorage;
    UniquePtr<UploadCallback> callback;
    void* token;
    _impl::SharedMutex* owner;
    bool finished, cancelled;
    void* activeRequest;
    void FUN_142618750(void*);
    void FUN_142617400(unsigned long long, const HttpResponseInfo&);
    ChunkedUploadFlow(const void*, const SessionRef&, const char*, OptionalPlatform, const char*,
                      size_t, const unsigned char*, size_t, size_t, void* const&, CallbackFactory&);
};
typedef CallbackBind<Callback<unsigned long long,HttpResponseInfo>,ChunkedUploadFlow> InitiationCallback;

// The constructor leaves the second argument unused and reads the session from the third.
// src: RTTI bnet::ChunkedUploadFlow
ChunkedUploadFlow::ChunkedUploadFlow(const void*, const SessionRef& connection,
    const char* uploadName, OptionalPlatform targetPlatform, const char* uploadType,
    size_t limit, const unsigned char* data, size_t maxChunk, size_t size, void* const& executor, CallbackFactory& factory)
    : session(connection), name(uploadName), platform(targetPlatform), contentType(uploadType),
      chunkLimit(limit), chunkIndex(0), chunkSize(0), chunkData(data), chunkBytes(0),
      totalBytes(size), sentBytes(0), dispatcher(executor), callback(factory.create()),
      token(0), owner(new (DAT_1465a34b8(sizeof(_impl::SharedMutex))) _impl::SharedMutex), finished(false), cancelled(false), activeRequest(0) {
    new (&hashStorage) DigestState();
    const size_t requestedBytes = maxChunk;
    chunkBytes = (std::min)(requestedBytes, totalBytes - sentBytes);
    FUN_142698d90(reinterpret_cast<DigestState*>(&hashStorage));
    const long long id = operationId;
    callback.ptr->operationId = id;
    if (chunkBytes > 0) {
        InitiationCallback::Method method = &ChunkedUploadFlow::FUN_142618750;
        const char* type = contentType.data();
        const char* filename = name.data();
        InitiationCallback bound(this, method);
        Session* activeSession = connection.session;
        UgcChunkedUploadInitiationRequest* request = new (DAT_1465a34b8(sizeof(UgcChunkedUploadInitiationRequest))) UgcChunkedUploadInitiationRequest(
            activeSession, &destination, filename, platform, type, chunkLimit, bound);
        FUN_1425ecd40(FUN_142647d80(FUN_1425e0700(request), JobOptions()));
    } else {
        FUN_142617400(0x17000000000007ULL, HttpResponseInfo());
    }
}
}
}   // namespace f4m_142616660
