// src/f4staging/f4blk_142650000_8_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142658ff0
#pragma push_macro("externalFlowObserverTable")
namespace f4m_142658ff0 {
extern void *(*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void *);
// The flow's third vtable, stored at +0x120 by the constructor (bound to the game's data by its address).
#define externalFlowObserverTable DAT_14305baf8
extern char externalFlowObserverTable[];

// No PDB for this function: every type below is a private stand-in whose layout is read off the listing (offsets, sizes
// and vtable slots it touches); names follow the symbol map. Class names ending in _FUN_<address> bind that
// constructor to the game's address.
namespace bnet {
class Session;
struct SessionInfo {
    char sessionState[0x1f8];
    char applicationId[0x390];
    bool hasBeamAuth;  // +0x588, tested before the Beam request
    const char *GetApplicationId() const { return applicationId; }
};
extern SessionInfo *FUN_14264bc40(Session *);
extern unsigned FUN_14264bbd0(Session *);
struct Credentials {
    virtual bool Supports(unsigned method) const = 0;
};
struct CollectionState {
    virtual ~CollectionState();
    virtual void Start();
    virtual void Stop();
    virtual void Reset();
    virtual void SetError(uint64_t);
    virtual size_t Count() const;
};
struct Job {
    virtual ~Job();
    virtual void Start();
    virtual void Stop();
    virtual void Reset();
    virtual void SetError(uint64_t);
    virtual void Cancel();
    virtual void Finish();
    virtual CollectionState *GetCollectionState();
    void Fail(uint64_t error) { SetError(error); }
    CollectionState *GetJobs() { return GetCollectionState(); }
    char jobState[16];
};
struct IJobCollection {
    virtual ~IJobCollection();
    char collectionHeader[0x18];
    size_t pending;
    char collectionState[0xe0];
};
// The shared base constructor of every authentication flow; the class name carries the constructor's address.
class AuthenticationFlow_FUN_1426be9a0 : public Job, public IJobCollection {
public:
    AuthenticationFlow_FUN_1426be9a0(Session *, Credentials *, unsigned, void *, void *, void *);
    ~AuthenticationFlow_FUN_1426be9a0();
    const void *observerMethods;
    char observerState[0x58];
};
struct ExternalAuthInfo {
    virtual ~ExternalAuthInfo();
    unsigned provider;
    char *begin, *end, *capacityEnd;
    size_t length;
    char inlineText[1024];
};
struct SteamExternalAuthInfo : ExternalAuthInfo {
    SteamExternalAuthInfo(const SteamExternalAuthInfo &);
};

// Defined before the callbacks that name its member functions so their pointers use the class's own layout size.
class ExternalAuthenticationFlow : public AuthenticationFlow_FUN_1426be9a0 {
public:
    SteamExternalAuthInfo externalAuthInfo;
    ExternalAuthenticationFlow(Session *, Credentials *, const SteamExternalAuthInfo &, const ExternalAuthInfo &, unsigned, void *,
                               void *, void *);
    virtual ~ExternalAuthenticationFlow();
    void FUN_1426c04a0();
    void FUN_142659e90();
};

class SessionAuthResult {
public:
    void *handle;
    char storage[0xa20];
};
extern void FUN_1425ff040(SessionAuthResult *);
class BeamAuthResult;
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
class AuthCallbackBase {
public:
    virtual ~AuthCallbackBase() {}
};
template <class Result, class Info> class Callback : public AuthCallbackBase {
public:
    virtual ~Callback() {}
    int64_t id;
    bool enabled;
    Result result;
    void *pending;
    Info info;
    Callback() : id(-1), enabled(false), pending(0) {}
};
template <> class Callback<SessionAuthResult, HttpResponseInfo> : public AuthCallbackBase {
public:
    virtual ~Callback() { FUN_1425ff040(&result); }
    int64_t id;
    bool enabled;
    SessionAuthResult result;
    void *pending;
    HttpResponseInfo info;
};
template <class Base, class Flow> class CallbackBind : public Base {
public:
    typedef void (Flow::*Method)();
    Flow *flow;
    Method method;
    CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
    virtual ~CallbackBind() {}
};

typedef Callback<SessionAuthResult, HttpResponseInfo> SessionCallback;
// The session callback's bound form is built out of line; the class name carries the constructor's address.
struct BoundSessionCallback_FUN_142658320 : SessionCallback {
    typedef void (ExternalAuthenticationFlow::*Method)();
    BoundSessionCallback_FUN_142658320(ExternalAuthenticationFlow *, Method);
    ExternalAuthenticationFlow *flow;
    Method method;
};
typedef CallbackBind<Callback<UniquePtr<BeamAuthResult>, HttpResponseInfo>, ExternalAuthenticationFlow> BeamCallback;

struct OptionalLanguage {
    unsigned language;
    bool present;
    OptionalLanguage(unsigned value) {
        present = true;
        language = value;
    }
    OptionalLanguage(const OptionalLanguage &rhs) : present(rhs.present) {
        if (present)
            language = rhs.language;
    }
    ~OptionalLanguage() { present = false; }
};
// The request constructors are bound by the address in the class name.
class BeamExternalAuthenticationRequest_FUN_1426c3410 {
public:
    BeamExternalAuthenticationRequest_FUN_1426c3410(const Session *, const ExternalAuthInfo &, unsigned, const AuthCallbackBase &);
    char requestStorage[0x22668];
    static void *operator new(size_t, void *storage) { return storage; }
};
class SessionExternalAuthRequest_FUN_1426c3650 {
public:
    SessionExternalAuthRequest_FUN_1426c3650(const Session *, const ExternalAuthInfo &, const char *, unsigned, OptionalLanguage,
                                             const AuthCallbackBase &);
    char requestStorage[0x22670];
    static void *operator new(size_t, void *storage) { return storage; }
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
extern OwnedRequest FUN_1425e0700(BeamExternalAuthenticationRequest_FUN_1426c3410 *);
extern OwnedRequest FUN_1425e0700(SessionExternalAuthRequest_FUN_1426c3650 *);
extern OwnedJob FUN_142647d80(OwnedRequest &&, JobOptions);
extern void FUN_1425ecd40(IJobCollection *, const JobHandle_FUN_1425eede0 &);

typedef BeamExternalAuthenticationRequest_FUN_1426c3410 BeamRequest;
typedef SessionExternalAuthRequest_FUN_1426c3650 SessionRequest;
typedef BoundSessionCallback_FUN_142658320 BoundSessionCallback;
typedef JobHandle_FUN_1425eede0 JobHandle;

// Q14: request factories (inline, nothing is emitted for them, no game function sits behind them). The listing builds the
// callback temporary and evaluates every argument before the request storage is allocated; a plain placement new in the
// constructor allocates first, so the factory shape is what reproduces that order.
static inline SessionRequest *makeSessionRequest(Session *const &session, const ExternalAuthInfo &info,
                                                 const char *const &applicationId, const unsigned &provider,
                                                 const unsigned &language, const BoundSessionCallback &callback) {
    return new (DAT_1465a34b8(sizeof(SessionRequest))) SessionRequest(session, info, applicationId, provider, language, callback);
}

static inline BeamRequest *makeBeamRequest(Session *const &session, const ExternalAuthInfo &info, const unsigned &provider,
                                           const BeamCallback &callback) {
    return new (DAT_1465a34b8(sizeof(BeamRequest))) BeamRequest(session, info, provider, callback);
}

// src: RTTI bnet::ExternalAuthenticationFlow
ExternalAuthenticationFlow::ExternalAuthenticationFlow(Session *session, Credentials *credentials, const SteamExternalAuthInfo &info,
                                                       const ExternalAuthInfo &sessionInfo, unsigned provider, void *observer,
                                                       void *context, void *completion)
    : AuthenticationFlow_FUN_1426be9a0(session, credentials, provider, observer, context, completion),
      // Q14: the table is stored before the info copy, as in the listing.
      externalAuthInfo((observerMethods = externalFlowObserverTable, info)) {
    if (credentials->Supports(1) && FUN_14264bc40(session)->hasBeamAuth) {
        FUN_1425ecd40(this, JobHandle(FUN_142647d80(
            FUN_1425e0700(makeBeamRequest(session, info, provider, BeamCallback(this, &ExternalAuthenticationFlow::FUN_1426c04a0))),
            JobOptions())));
    }
    if (credentials->Supports(2)) {
        FUN_1425ecd40(this, JobHandle(FUN_142647d80(
            FUN_1425e0700(makeSessionRequest(session, sessionInfo, FUN_14264bc40(session)->GetApplicationId(), provider,
                                             FUN_14264bbd0(session),
                                             BoundSessionCallback(this, &ExternalAuthenticationFlow::FUN_142659e90))),
            JobOptions())));
    }
    CollectionState *current = GetJobs();
    const size_t count = pending;
    if (current->Count() + count == 0)
        Fail(0x1000000000001ULL);
}
}
}   // namespace f4m_142658ff0
#pragma pop_macro("externalFlowObserverTable")
