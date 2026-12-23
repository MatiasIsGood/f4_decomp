// src/f4staging/f4blk_142650000_b_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14265b980
namespace f4m_14265b980 {
extern const char DAT_142c4bb83[];
extern void *(*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void *);
struct CbBase_1426c3df0 {
  virtual ~CbBase_1426c3df0() {}
};
namespace bnet {
extern const char* FUN_1425dfa30(const void*);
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
class UpgradeTokenResult;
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

template <class Result, class Info> class Callback : public CbBase_1426c3df0 {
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
class TokenUpgradeRequest;
struct OwnedRequest_FUN_1425e0700 {
  explicit OwnedRequest_FUN_1425e0700(TokenUpgradeRequest*);
  void *job;
  void (*destroy)(void *);
  ~OwnedRequest_FUN_1425e0700() {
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
struct UpgradeDetails {
    UpgradeDetails(unsigned kind, const char* user, const char* credential, unsigned challenge, const char* response)
        : desiredTokenType(kind), username(user), password(credential), question(challenge), answer(response) {}
    unsigned desiredTokenType;
    const char* username;
    const char* password;
    unsigned question;
    const char* answer;
};
class TokenUpgradeRequest {
public:
  TokenUpgradeRequest(const void *, const void *, const UpgradeDetails &, int, const CbBase_1426c3df0 &);
  char requestStorage[0x22670];
  static void *operator new(size_t, void *storage) { return storage; }
};

extern OwnedJob FUN_142647d80(OwnedRequest_FUN_1425e0700 &&, JobOptions);

extern unsigned FUN_1425de000();
struct Result {
  void *methods;
  void *observer;
};
struct ResultHolder;
struct Completion {
  virtual ~Completion();
  virtual void UnresolvedSlot1();
  virtual void UnresolvedSlot2();
  virtual void UnresolvedSlot3();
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
struct SessionContext { SessionContext(const SessionContext&) {} };
class UnlinkAccountFlow
    : public Sequence<ta::NonThreadSafe, ta::ErrorPropagation>,
      public _impl::Observable<_impl::AsyncOperation, BNetError> {
public:
  UnlinkAccountFlow(const SessionContext& session, const void*, const unsigned&, const char*, const void* const&, const Completion&);
  virtual ~UnlinkAccountFlow();
  void FUN_14265c830();
  const void *context;
  ResultHolder output;
  bool active, cancelled;
  int status;
  unsigned provider;
};
typedef CallbackBind<Callback<UniquePtr<UpgradeTokenResult>, HttpResponseInfo>, UnlinkAccountFlow> CompletionCallback;

inline TokenUpgradeRequest* MakeRequest(SessionContext session, const void* const& token, const UpgradeDetails& details,
                                        const int& language, const CompletionCallback& callback) {
    return new (DAT_1465a34b8(sizeof(TokenUpgradeRequest))) TokenUpgradeRequest(&session, token, details, language, callback);
}

// src: RTTI bnet::UnlinkAccountFlow
UnlinkAccountFlow::UnlinkAccountFlow(const SessionContext& session, const void* token, const unsigned& platform,
                                     const char* password, const void* const& owner,
                                     const Completion& completion)
    : context(owner), output(completion), cancelled(false), status(0), provider(platform) {
    output->observer = GetObserver();
    const char* username = FUN_1425dfa30(token);
    UpgradeDetails details(1, username, password, 0, DAT_142c4bb83);


    FUN_1425ecd40(FUN_142647d80(
        OwnedRequest_FUN_1425e0700(MakeRequest(session, token, details, FUN_1425de000(),
            CompletionCallback(this, &UnlinkAccountFlow::FUN_14265c830))),
        JobOptions()));
}
}
}   // namespace f4m_14265b980

// @f4 0x14265bbf0
namespace f4m_14265bbf0 {
extern const char DAT_142c4bb83[];
extern void *(*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void *);
struct CbBase_1426c3df0 {
  virtual ~CbBase_1426c3df0() {}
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
} // namespace _impl
class UpgradeTokenResult;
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

template <class Result, class Info> class Callback : public CbBase_1426c3df0 {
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
class TokenUpgradeRequest;
struct OwnedRequest_FUN_1425e0700 {
  explicit OwnedRequest_FUN_1425e0700(TokenUpgradeRequest*);
  void *job;
  void (*destroy)(void *);
  ~OwnedRequest_FUN_1425e0700() {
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
struct UpgradeDetails {
    UpgradeDetails(unsigned kind, const char* user, const char* credential, unsigned challenge, const char* response)
        : desiredTokenType(kind), username(user), password(credential), question(challenge), answer(response) {}
    unsigned desiredTokenType;
    const char* username;
    const char* password;
    unsigned question;
    const char* answer;
};
class TokenUpgradeRequest {
public:
  TokenUpgradeRequest(const void *, const void *, const UpgradeDetails &, int, const CbBase_1426c3df0 &);
  char requestStorage[0x22670];
  static void *operator new(size_t, void *storage) { return storage; }
};

extern OwnedJob FUN_142647d80(OwnedRequest_FUN_1425e0700 &&, JobOptions);

extern unsigned FUN_1425de000();
struct Result {
  void *methods;
  void *observer;
};
struct ResultHolder;
struct Completion {
  virtual ~Completion();
  virtual void UnresolvedSlot1();
  virtual void UnresolvedSlot2();
  virtual void UnresolvedSlot3();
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
struct SessionContext { SessionContext(const SessionContext&) {} };
class UnlinkAccountFlow
    : public Sequence<ta::NonThreadSafe, ta::ErrorPropagation>,
      public _impl::Observable<_impl::AsyncOperation, BNetError> {
public:
  UnlinkAccountFlow(const SessionContext& session, const void*, const unsigned&, unsigned, const char*, const void* const&, const Completion&);
  virtual ~UnlinkAccountFlow();
  void FUN_14265c830();
  const void *context;
  ResultHolder output;
  bool active, cancelled;
  int status;
  unsigned provider;
};
typedef CallbackBind<Callback<UniquePtr<UpgradeTokenResult>, HttpResponseInfo>, UnlinkAccountFlow> CompletionCallback;

inline TokenUpgradeRequest* MakeRequest(SessionContext session, const void* const& token, const UpgradeDetails& details,
                                        const int& language, const CompletionCallback& callback) {
    return new (DAT_1465a34b8(sizeof(TokenUpgradeRequest))) TokenUpgradeRequest(&session, token, details, language, callback);
}

// src: RTTI bnet::UnlinkAccountFlow
UnlinkAccountFlow::UnlinkAccountFlow(const SessionContext& session, const void* token, const unsigned& platform,
                                     unsigned question, const char* answer, const void* const& owner,
                                     const Completion& completion)
    : context(owner), output(completion), cancelled(false), status(0), provider(platform) {
    output->observer = GetObserver();
    UpgradeDetails details(2, DAT_142c4bb83, DAT_142c4bb83, question, answer);


    FUN_1425ecd40(FUN_142647d80(
        OwnedRequest_FUN_1425e0700(MakeRequest(session, token, details, FUN_1425de000(),
            CompletionCallback(this, &UnlinkAccountFlow::FUN_14265c830))),
        JobOptions()));
}
}
}   // namespace f4m_14265bbf0
