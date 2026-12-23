// src/f4staging/f4blk_142660000_f_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <chrono>

// @f4 0x14266f5f0
namespace f4m_14266f5f0 {
extern void *(*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void *);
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
} // namespace _impl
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
// Opaque completion callback built by FUN_14266f140 (0x460 bytes in the frame).
struct CompletionCallback {
  virtual ~CompletionCallback() {}
  char storage[0x458];
};
struct RequestContext;
struct ServiceInfo {
  char serviceState[0x590];
  const void *token;
  char dataHeader[0x10];
  char data[1];
};
struct Globals {
  char serviceState[0x1a6f0];
  char target[0x998];
  void *session;
  char sessionState[0x8c];
  bool online;
};
// Each of the two request flags occupies a full 64-bit argument slot.
class NewGameSessionRequest_FUN_142676b30 {
public:
  NewGameSessionRequest_FUN_142676b30(const RequestContext *, const void *,
                                      const void *, __int64, __int64, __int64,
                                      void *, void *,
                                      const CompletionCallback &);
  char requestStorage[0x23628];
  static void *operator new(size_t, void *storage) { return storage; }
};
extern OwnedRequest FUN_1425e0700(NewGameSessionRequest_FUN_142676b30 *);
extern OwnedJob FUN_142647d80(OwnedRequest &&, JobOptions);
extern ServiceInfo *FUN_14264bc40(const RequestContext *);
extern Globals *DAT_1466a3978;
extern void FUN_1425fb360(Globals *, const void *);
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
class NewGameSessionFlow
    : public Sequence<ta::NonThreadSafe, ta::ErrorPropagation>,
      public _impl::Observable<_impl::AsyncOperation, BNetError> {
public:
  NewGameSessionFlow(const RequestContext *, const void *, const void *const &,
                     const Completion &);
  virtual ~NewGameSessionFlow();
  void FUN_14266fd70();
  ResultHolder output;
  const void *context;
  int status;
  long pending;
};
extern CompletionCallback FUN_14266f140(NewGameSessionFlow *,
                                        void (NewGameSessionFlow::*)());

typedef std::chrono::system_clock::time_point RequestTime;

static inline NewGameSessionRequest_FUN_142676b30 *
MakeRequest(const RequestContext *const &ctx, const void *const &token,
            const void *const &data, __int64 first, __int64 second,
            RequestTime time, void *target,
            const CompletionCallback &callback) {
  return new (DAT_1465a34b8(sizeof(NewGameSessionRequest_FUN_142676b30)))
      NewGameSessionRequest_FUN_142676b30(ctx, token, data, first, second,
                                          time.time_since_epoch().count(),
                                          target, 0, callback);
}

// src: RTTI bnet::NewGameSessionFlow
NewGameSessionFlow::NewGameSessionFlow(const RequestContext *ctx,
                                       const void *label,
                                       const void *const &owner,
                                       const Completion &completion)
    : output(completion), context(owner), status(0) {
  _InterlockedExchange(&pending, 0);
  output->observer = GetObserver();
  ServiceInfo *info = FUN_14264bc40(ctx);
  const void *token = info->token;
  const void *data = info->data;
  Globals *globals = DAT_1466a3978;
  if (globals->online && globals->session) {
    auto method = &NewGameSessionFlow::FUN_14266fd70;
    void *target = globals->target;
    FUN_1425ecd40(FUN_142647d80(
        FUN_1425e0700(MakeRequest(
            ctx, token, data, 1, 1, std::chrono::system_clock::now(), target,
            FUN_14266f140(this, method))),
        JobOptions()));
    _InterlockedExchangeAdd(&pending, 1);
  }
  FUN_1425fb360(DAT_1466a3978, label);
  globals = DAT_1466a3978;
  if (globals->online && globals->session) {
    auto method = &NewGameSessionFlow::FUN_14266fd70;
    void *target = globals->target;
    FUN_1425ecd40(FUN_142647d80(
        FUN_1425e0700(MakeRequest(
            ctx, token, data, 0, 1, std::chrono::system_clock::now(), target,
            FUN_14266f140(this, method))),
        JobOptions()));
    _InterlockedExchangeAdd(&pending, 1);
  }
}
} // namespace bnet
}   // namespace f4m_14266f5f0
