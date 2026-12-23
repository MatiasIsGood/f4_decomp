// src/f4staging/f4blk_142650000_2_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1426523d0
namespace f4m_1426523d0 {
extern void *(*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void *);
struct CbBase_1426c1a50 {
    virtual ~CbBase_1426c1a50() {}
};
extern size_t FUN_14259b740(const char *);
extern void FUN_1425fc510(void *dst, const char *text, size_t length);

namespace bnet {
struct JobHandle_FUN_1425eede0;
// Slot 4 of the primary vtable is called through "this" at the failure path: its first argument is the error
// code.
struct Job {
    virtual ~Job();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Fail(unsigned long long error);
    // A base-class member keeps the call virtual when it is expanded inside a derived constructor.
    void Abort(unsigned long long error) { Fail(error); }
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
template <class Threading, class Errors> class Sequence : public Composite_FUN_1425fbc10 {
  public:
    virtual ~Sequence() {}
};
enum BNetError { success };
enum Platform { PlatformNone };
namespace _impl {
class AsyncOperation;
template <class Operation, class Error> class Observable {
  public:
    Observable();
    virtual ~Observable();
    void *observer;
    char state[0x18];
};
} // namespace _impl
class BeamUserData;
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
struct FixedString {
    size_t capacity;
    size_t length;
    char text[512];
    FixedString() : length(0) { text[0] = 0; }
    FixedString(const char *s) : length(0) {
        text[0] = 0;
        FUN_1425fc510(this, s, FUN_14259b740(s));
    }
};
class HttpResponseInfo {
  public:
    int status, code;
    FixedString headers;
    FixedString message;
    HttpResponseInfo() : status(-1), code(-1) {}
    HttpResponseInfo(const char *h, const char *m) : status(0), code(0), headers(h), message(m) {}
};

template <class Result, class Info> class Callback : public CbBase_1426c1a50 {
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
    OwnedJob() : job(0), destroy(0) {}
    ~OwnedJob() {
        if (destroy)
            destroy(job);
        job = 0;
    }
};

// What the steps of the flow share.
struct StateBuffer {
    void *job;
    void (*destroy)(void *);
    StateBuffer() : job(0), destroy(0) {}
    ~StateBuffer() {
        if (destroy)
            destroy(job);
        job = 0;
    }
};

// A job once the flow has taken it in.
struct FlowJob {
    void *job;
    void (*destroy)(void *);
    FlowJob() : job(0), destroy(0) {}
    ~FlowJob() {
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
struct GlobalInfo;
class AccountQuickCreationInfo {
  public:
    char pad[0x80];
    unsigned optionsLo; // +0x80
    unsigned optionsHi; // +0x84
};
class BeamQuickCreationRequest {
  public:
    BeamQuickCreationRequest(GlobalInfo &, const AccountQuickCreationInfo &, Platform,
                             const CbBase_1426c1a50 &);
    char requestStorage[0x22668];
    static void *operator new(size_t, void *storage) { return storage; }
};
extern OwnedJob FUN_1425e0700(BeamQuickCreationRequest *);
extern FlowJob FUN_142647d80(OwnedJob &&, JobOptions);
extern Platform FUN_1425de000();

struct BeamHost {
    virtual bool Has(unsigned what);
};
struct Connection {
    char pad[0x30];
    char notifier[8];
};
extern void FUN_1426bf970(char *notifier, unsigned long long error, const HttpResponseInfo &info);

// The base constructor installs the AuthenticationFlow virtual tables.
class AuthenticationFlow_FUN_1426be9a0 : public Sequence<ta::NonThreadSafe, ta::ErrorPropagation>,
                                         public _impl::Observable<_impl::AsyncOperation, BNetError> {
  public:
    AuthenticationFlow_FUN_1426be9a0(GlobalInfo &, BeamHost *, unsigned, void *, void *, void *);
    Connection *connection;
    char baseState[0x30];
};
class AccountQuickCreateFlow : public AuthenticationFlow_FUN_1426be9a0 {
  public:
    AccountQuickCreateFlow(GlobalInfo &global, BeamHost *host, const AccountQuickCreationInfo &info,
                           unsigned provider, void *observer, void *context, void *completion);
    virtual ~AccountQuickCreateFlow();
    void FUN_1426534f0(void *, void *, unsigned long long);
    unsigned state;
    float progress;
    unsigned flags;
    unsigned options;
    StateBuffer stateBuffer;
    HttpResponseInfo response;
};
typedef CallbackBind<Callback<UniquePtr<BeamUserData>, HttpResponseInfo>, AccountQuickCreateFlow>
    QuickCreateCallback;

static inline BeamQuickCreationRequest *MakeRequest(GlobalInfo &global, const AccountQuickCreationInfo &info,
                                                    const Platform &platform,
                                                    const QuickCreateCallback &callback) {
    return new (DAT_1465a34b8(sizeof(BeamQuickCreationRequest)))
        BeamQuickCreationRequest(global, info, platform, callback);
}

// src: RTTI bnet::AccountQuickCreateFlow
AccountQuickCreateFlow::AccountQuickCreateFlow(GlobalInfo &global, BeamHost *host,
                                               const AccountQuickCreationInfo &info, unsigned provider,
                                               void *observer, void *context, void *completion)
    : AuthenticationFlow_FUN_1426be9a0(global, host, provider, observer, context, completion), progress(0),
      flags(info.optionsHi), options(info.optionsLo) {
    if (host->Has(1)) {
        QuickCreateCallback::Method method = &AccountQuickCreateFlow::FUN_1426534f0;
        FUN_1425ecd40(FUN_142647d80(
            FUN_1425e0700(MakeRequest(global, info, FUN_1425de000(), QuickCreateCallback(this, method))),
            JobOptions()));
    } else {
        const unsigned long long beamRequired = 0x1000000000001ULL;
        Abort(beamRequired);
        HttpResponseInfo failure("", "Beam required");
        FUN_1426bf970(connection->notifier, beamRequired, failure);
    }
}
} // namespace bnet
}   // namespace f4m_1426523d0
