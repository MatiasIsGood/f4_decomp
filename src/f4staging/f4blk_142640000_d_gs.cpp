// src/f4staging/f4blk_142640000_d_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x14264df10
namespace f4m_14264df10 {
extern void *(*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void *);
struct CbBase_1426bb620 {
  virtual ~CbBase_1426bb620() {}
};
namespace bnet {
struct Job {
  virtual ~Job();
  char state[16];
};
struct IJobCollection {
  virtual ~IJobCollection();
  char collectionState[0x100];
};
namespace ta {
struct NonThreadSafe;
struct ErrorPropagation;
} // namespace ta
struct Composite_FUN_1425fbc10 : Job, IJobCollection {
  Composite_FUN_1425fbc10();
  virtual ~Composite_FUN_1425fbc10();
};
template <class Threading, class Errors>
class Sequence : public Composite_FUN_1425fbc10 {
public:
  virtual ~Sequence() {}
};
enum BNetError { success };
namespace _impl {
class AsyncOperation;
template <class Operation, class Error> class Observable {
public:
  Observable();
  virtual ~Observable();
  void *observer;
  void *GetObserver() const { return observer; }
  char state[0x18];
};
template <class T> class StdAllocator;
template <class T, int N, bool Fixed, class Alloc> class FixedVector;
} // namespace _impl
class LegalDocument;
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

template <class Result, class Info> class Callback : public CbBase_1426bb620 {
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
  void *job;
  void (*destroy)(void *);
};
class LegalDocumentsRequest_FUN_1426bb720 {
public:
  LegalDocumentsRequest_FUN_1426bb720(void *, int, unsigned,
                                      const CbBase_1426bb620 &);
  char requestStorage[0x22668];
  static void *operator new(size_t, void *storage) { return storage; }
};
extern OwnedRequest FUN_1425e0700(LegalDocumentsRequest_FUN_1426bb720 *);
extern OwnedJob FUN_142647d80(OwnedRequest &&, JobOptions);
extern void FUN_1425ecd40(IJobCollection *, const JobHandle_FUN_1425eede0 &);
extern unsigned FUN_1425de000();
struct Result {
  void *methods;
  void *observer;
};
struct ResultHolder;
struct Completion {
  virtual ~Completion();
  virtual void Start();
  virtual void Finish();
  virtual void Cancel();
  virtual void CloneInto(ResultHolder &) const;
};
struct ResultHolder {
  Result *result;
  void (*destroy)(void *);
  ResultHolder(const Completion &c) { c.CloneInto(*this); }
  ~ResultHolder() {
    if (destroy)
      destroy(result);
  }
  Result *operator->() const { return result; }
};
class ListLegalDocumentsFlow
    : public Sequence<ta::NonThreadSafe, ta::ErrorPropagation>,
      public _impl::Observable<_impl::AsyncOperation, BNetError> {
public:
  ListLegalDocumentsFlow(void *, int, bool, const void *const &,
                         const Completion &);
  virtual ~ListLegalDocumentsFlow();
  void FUN_14264f560();
  const void *context;
  ResultHolder output;
  bool active, cancelled;
  int status;
  bool required;
  void *handle;
};
typedef _impl::FixedVector<LegalDocument, 5, true,
                           _impl::StdAllocator<LegalDocument>>
    Documents;
typedef CallbackBind<Callback<UniquePtr<Documents>, HttpResponseInfo>,
                     ListLegalDocumentsFlow>
    CompletionCallback;

static inline LegalDocumentsRequest_FUN_1426bb720 *
MakeRequest(void *session, int application, unsigned language,
            CompletionCallback const &callback) {
  return new (DAT_1465a34b8(sizeof(LegalDocumentsRequest_FUN_1426bb720)))
      LegalDocumentsRequest_FUN_1426bb720(session, application, language,
                                          callback);
}

// src: RTTI bnet::ListLegalDocumentsFlow
ListLegalDocumentsFlow::ListLegalDocumentsFlow(void *session, int application,
                                               bool requiredOnly,
                                               const void *const &owner,
                                               const Completion &completion)
    : context(owner), output(completion), cancelled(false), status(0),
      required(requiredOnly) {
  _InterlockedExchangePointer(&handle, 0);
  output->observer = GetObserver();
  CompletionCallback::Method method = &ListLegalDocumentsFlow::FUN_14264f560;
  unsigned language = FUN_1425de000();
  FUN_1425ecd40(
      this, JobHandle_FUN_1425eede0(FUN_142647d80(
                FUN_1425e0700(MakeRequest(session, application, language,
                                          CompletionCallback(this, method))),
                JobOptions())));
}
} // namespace bnet
}   // namespace f4m_14264df10
