// src/f4staging/f4blk_142650000_3_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1426534f0
namespace f4m_1426534f0 {
extern void *(*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void *);
struct CbBase_1426bb620 {
  virtual ~CbBase_1426bb620() {}
};

namespace bnet {
struct JobHandle_FUN_1425eede0;
struct Job {
  virtual ~Job();
  char state[16];
};
struct IJobCollection {
  virtual void FUN_1425ecd40(JobHandle_FUN_1425eede0);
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
} // namespace bnet

extern void FUN_1425fc510(void *dst, const char *text, size_t length);

namespace bnet {
struct FixedString {
  size_t capacity;
  size_t length;
  char text[512];
  FixedString() : length(0) { text[0] = 0; }
  void CopyFrom(const FixedString &other) {
    length = 0;
    text[0] = 0;
    FUN_1425fc510(this, other.text, other.length);
  }
};
class HttpResponseInfo {
public:
  int status, code;
  FixedString headers;
  FixedString message;
  HttpResponseInfo() : status(-1), code(-1) {}
  void CopyFrom(const HttpResponseInfo &other) {
    status = other.status;
    code = other.code;
    headers.CopyFrom(other.headers);
    message.CopyFrom(other.message);
  }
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
  typedef void (Flow::*Method)(void *, void *, unsigned long long);
  Flow *flow;
  Method method;
  CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
  virtual ~CallbackBind() {}
};
struct OwnedJob {
  void *job;
  void (*destroy)(void *);
  ~OwnedJob() {
    if (destroy)
      destroy(job);
    job = 0;
  }
  void Swap(OwnedJob &other) {
    void (*d)(void *) = destroy;
    destroy = other.destroy;
    other.destroy = d;
    void *j = job;
    job = other.job;
    other.job = j;
  }
};

// The job that carries the state to the next step.
struct StateJob {
  void *job;
  void (*destroy)(void *);
  ~StateJob() {
    if (destroy)
      destroy(job);
    job = 0;
  }
  void Swap(StateJob &other) {
    void (*d)(void *) = destroy;
    destroy = other.destroy;
    other.destroy = d;
    void *j = job;
    job = other.job;
    other.job = j;
  }
};

// A job once the flow has taken it in.
struct FlowJob {
  void *job;
  void (*destroy)(void *);
  ~FlowJob() {
    if (destroy)
      destroy(job);
    job = 0;
  }
  void Swap(FlowJob &other) {
    void (*d)(void *) = destroy;
    destroy = other.destroy;
    other.destroy = d;
    void *j = job;
    job = other.job;
    other.job = j;
  }
};
struct JobOptions {
  void *context;
  JobOptions() : context(0) {}
};
struct JobHandle_FUN_1425eede0 {
  JobHandle_FUN_1425eede0(FlowJob &&);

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
class ListRequiredLegalDocumentsRequest {
public:
  ListRequiredLegalDocumentsRequest(const char *, const void *, unsigned, unsigned, unsigned,
                                    const CbBase_1426bb620 &);
  char requestStorage[0x22668];
  static void *operator new(size_t, void *storage) { return storage; }
};
extern OwnedJob FUN_1425e0700(ListRequiredLegalDocumentsRequest *);
extern FlowJob FUN_142647d80(OwnedJob &&, JobOptions);
extern unsigned FUN_1425de000();
} // namespace bnet

// A small vector whose data pointer is the heap block, or the inline room when none is held.
struct StringBuffer {
  char *first, *last, *end;
  size_t count;
  char inl[0x5c8];
  StringBuffer() : first(0), last(0), end(0), count(0) {}
  size_t Capacity() const { return end - first; }
  const char *Data() const { return Capacity() ? first : inl; }
  static void *operator new(size_t, void *storage) { return storage; }
};

struct Handle_1426526b0 {
  void *ptr;
  void (*destroy)(void *);
  Handle_1426526b0(void *object, void (*deleter)(void *)) : ptr(object), destroy(deleter) {}
  Handle_1426526b0(bnet::OwnedJob &other) : ptr(other.job), destroy(other.destroy) {
    other.job = 0;
    other.destroy = 0;
  }
  Handle_1426526b0(Handle_1426526b0 &other) : ptr(other.ptr), destroy(other.destroy) {
    other.ptr = 0;
    other.destroy = 0;
  }
  ~Handle_1426526b0() {
    if (destroy)
      destroy(ptr);
  }
};
class HandlePair_1426526b0 {
public:
  HandlePair_1426526b0(Handle_1426526b0, Handle_1426526b0);
  char pairStorage[0x20];
  static void *operator new(size_t, void *storage) { return storage; }
};
extern void FUN_142651670(void *);
// @f4-second-body 0x1426513c0
Handle_1426526b0 FUN_1426513c0(StringBuffer *buffer) {
  return Handle_1426526b0(buffer, FUN_142651670);
}

extern bnet::StateJob FUN_1426513f0(HandlePair_1426526b0 *);

class AuthFlowState : public bnet::Sequence<bnet::ta::NonThreadSafe, bnet::ta::ErrorPropagation>,
                      public bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> {
public:
  void StartAuthStep(void *, void *, unsigned long long);
  char authState[0x38];
  unsigned context;
  float progress;
  unsigned flags;
  unsigned options;
  bnet::OwnedJob stateBuffer;
  bnet::HttpResponseInfo info;
};
namespace bnet {
class AccountQuickCreateFlow : public AuthFlowState {};
typedef CallbackBind<Callback<UniquePtr<_impl::FixedVector<LegalDocument, 5, true, _impl::StdAllocator<LegalDocument> > >,
                              HttpResponseInfo>,
                     AccountQuickCreateFlow>
    LegalCallback;
extern void FUN_1426c04a0(AccountQuickCreateFlow *self, void *observer, StateJob &job, unsigned long long mode,
                          const HttpResponseInfo *info);

static inline ListRequiredLegalDocumentsRequest *
MakeRequest(const char *const &name, const unsigned &context, const unsigned &flags, const unsigned &options,
            const unsigned &language, const LegalCallback &callback) {
  return new (DAT_1465a34b8(sizeof(ListRequiredLegalDocumentsRequest)))
      ListRequiredLegalDocumentsRequest(name, &context, flags, options, language, callback);
}
} // namespace bnet

using namespace bnet;
// src: RTTI bnet::AccountQuickCreateFlow
void FUN_1426534f0(AccountQuickCreateFlow *self, void *, OwnedJob &stateIn, unsigned long long mode,
                   const HttpResponseInfo &response) {
  self->info.CopyFrom(response);
  if (mode == 0x4000000000001ULL) {
    self->progress = 0.33f;
    self->stateBuffer.Swap(stateIn);
    if (stateIn.destroy)
      stateIn.destroy(stateIn.job);
    stateIn.job = 0;
    self->FUN_1425ecd40(FUN_142647d80(
        FUN_1425e0700(MakeRequest(static_cast<const StringBuffer *>(self->stateBuffer.job)->Data(),
                                  self->context, self->flags, self->options, FUN_1425de000(),
                                  LegalCallback(self, &AccountQuickCreateFlow::StartAuthStep))),
        JobOptions()));
  } else {
    StringBuffer *buffer = new (DAT_1465a34b8(sizeof(StringBuffer))) StringBuffer;
    Handle_1426526b0 created = FUN_1426513c0(buffer);
    HandlePair_1426526b0 *pair = new (DAT_1465a34b8(sizeof(HandlePair_1426526b0)))
        HandlePair_1426526b0(stateIn, created);
    StateJob job = FUN_1426513f0(pair);
    if (mode) {
      self->progress = 1.0f;
      FUN_1426c04a0(self, self->GetObserver(), job, mode, &self->info);
    } else {
      self->progress = 0.5f;
      FUN_1426c04a0(self, self->GetObserver(), job, 0, &self->info);
    }
  }
}
}   // namespace f4m_1426534f0
