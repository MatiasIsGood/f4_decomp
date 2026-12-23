// src/f4staging/f4blk_142650000_4_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142654240
#pragma push_macro("anonymousFlowObserverTable")
namespace f4m_142654240 {
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);
namespace bnet {
class Session;
struct SessionInfo {
    char sessionState[0x1f8];
    char applicationId[1];
};
extern SessionInfo* FUN_14264bc40(Session*);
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
    virtual CollectionState* GetCollectionState();
    void Fail(uint64_t error) { SetError(error); }
    CollectionState* GetJobs() { return GetCollectionState(); }
    char jobState[16];
};
struct IJobCollection {
    virtual ~IJobCollection();
    char collectionHeader[0x18];
    size_t pending;
    char collectionState[0xe0];
};
class AuthenticationFlow_FUN_1426be9a0 : public Job, public IJobCollection {
public:
    AuthenticationFlow_FUN_1426be9a0(Session*, Credentials*, unsigned, void*, void*, void*);
    ~AuthenticationFlow_FUN_1426be9a0();
    const void* observerMethods;
};
class AnonymousAuthenticationFlow : public AuthenticationFlow_FUN_1426be9a0 {
public:
    AnonymousAuthenticationFlow(Session*, Credentials*, const char*, unsigned, void*, void*, void*);
    virtual ~AnonymousAuthenticationFlow();
    void FUN_1426c0e40();
};
#define anonymousFlowObserverTable DAT_14305a7d8
extern char anonymousFlowObserverTable[];
class SessionAuthResult {
public:
    void* handle;
    char storage[0xa20];
};
extern void FUN_1425ff040(SessionAuthResult*);
class HttpResponseInfo {
public:
    int status, result;
    size_t headerCapacity, headerLength;
    char headers[512];
    size_t messageCapacity, messageLength;
    char message[512];
};
class AnonymousAuthCallback {
public:
    virtual ~AnonymousAuthCallback() {}
};
template<class Result, class Info> class Callback : public AnonymousAuthCallback {
public:
    virtual ~Callback() { FUN_1425ff040(&result); }
    int64_t id;
    bool enabled;
    Result result;
    void* request;
    Info info;
};
typedef Callback<SessionAuthResult, HttpResponseInfo> AuthCallback;
struct BoundCallback_FUN_142653de0 : AuthCallback {
    typedef void (AnonymousAuthenticationFlow::*Method)();
    BoundCallback_FUN_142653de0(AnonymousAuthenticationFlow*, Method);
    AnonymousAuthenticationFlow* flow;
    Method method;
};
class AnonymousAuthRequest_FUN_1426c2530 {
public:
    AnonymousAuthRequest_FUN_1426c2530(const Session*, const char*, const char*, unsigned, const AnonymousAuthCallback&);
    char requestStorage[0x22670];
    static void* operator new(size_t, void* storage) { return storage; }
};
struct OwnedRequest {
    void* job;
    void (*destroy)(void*);
    ~OwnedRequest() {
        if (destroy) destroy(job);
        job = 0;
    }
};

struct OwnedJob {
    void* job;
    void (*destroy)(void*);
    ~OwnedJob() {
        if (destroy) destroy(job);
        job = 0;
    }
};
struct JobOptions { void* context; JobOptions() : context(0) {} };
struct JobHandle_FUN_1425eede0 {
    JobHandle_FUN_1425eede0(OwnedJob&&);
    void* job;
    void (*destroy)(void*);
};
extern OwnedRequest FUN_1425e0700(AnonymousAuthRequest_FUN_1426c2530*);
extern OwnedJob FUN_142647d80(OwnedRequest&&, JobOptions);
extern void FUN_1425ecd40(IJobCollection*, const JobHandle_FUN_1425eede0&);

typedef AnonymousAuthRequest_FUN_1426c2530 AnonymousAuthRequest;
typedef BoundCallback_FUN_142653de0 BoundCallback;
typedef JobHandle_FUN_1425eede0 JobHandle;

static inline AnonymousAuthRequest* makeRequest(
    Session* const& session, const char* const& token, const char* const& applicationId,
    const unsigned& provider, const BoundCallback& callback) {
    return new (DAT_1465a34b8(sizeof(AnonymousAuthRequest)))
        AnonymousAuthRequest(session, token, applicationId, provider, callback);
}

// src: RTTI bnet::AnonymousAuthenticationFlow
AnonymousAuthenticationFlow::AnonymousAuthenticationFlow(
    Session* session, Credentials* credentials, const char* token, unsigned provider,
    void* observer, void* context, void* completion)
    : AuthenticationFlow_FUN_1426be9a0(session, credentials, provider, observer, context, completion) {
    observerMethods = anonymousFlowObserverTable;
    if (credentials->Supports(2)) {
        FUN_1425ecd40(this, JobHandle(FUN_142647d80(
            FUN_1425e0700(makeRequest(session, token, FUN_14264bc40(session)->applicationId,
                                      provider, BoundCallback(this, &AnonymousAuthenticationFlow::FUN_1426c0e40))),
            JobOptions())));
    }
    CollectionState* current = GetJobs();
    const size_t count = pending;
    if (current->Count() + count == 0)
        Fail(0x1000000000001ULL);
}
}
}   // namespace f4m_142654240
#pragma pop_macro("anonymousFlowObserverTable")

// @f4 0x142654c40
namespace f4m_142654c40 {
namespace bnet {
class Session;
extern unsigned FUN_1425de000();
struct Credentials {
    virtual bool Supports(unsigned provider) = 0;
};
struct Job {
    virtual ~Job();
    virtual void Start();
    virtual void Stop();
    virtual void Reset();
    virtual void SetError(unsigned long long error);
    void Fail(unsigned long long error) { SetError(error); }
    char jobState[16];
};
struct IJobCollection {
    virtual ~IJobCollection();
    char collectionState[0x100];
};

struct AuthenticationFlow_FUN_1426be9a0 : Job, IJobCollection {
    AuthenticationFlow_FUN_1426be9a0(Session *, Credentials *, unsigned, void *, void *, void *);
    ~AuthenticationFlow_FUN_1426be9a0();
    const void *observableMethods;
};
class SessionAnonymousCreateFlow : public AuthenticationFlow_FUN_1426be9a0 {
  public:
    SessionAnonymousCreateFlow(Session *, Credentials *, void *, void *, void *);
    virtual ~SessionAnonymousCreateFlow();
    void FUN_1426c0e40();
};
class SessionAuthResult {
  public:
    void *handle;
    char storage[0xa20];
};
class HttpResponseInfo;
class AnonymousAccountCallback {
  public:
    virtual ~AnonymousAccountCallback() {}
};
template <class Result, class Info> class Callback : public AnonymousAccountCallback {
  public:
    Callback();
    virtual ~Callback();
    long long id;
    bool enabled;
    Result result;
    void *request;
    int httpStatus;
    int resultCode;
    void *context;
    size_t responseLength;
    char response[512];
    size_t infoCapacity;
    size_t infoLength;
    char info[512];
};
typedef void (SessionAnonymousCreateFlow::*BoundMethod)();
template <class Base, class Flow> class CallbackBind : public Base {
  public:
    CallbackBind(Flow *owner, BoundMethod target) : flow(owner), method(target) {}
    virtual ~CallbackBind() {}
    Flow *flow;
    BoundMethod method;
};
typedef Callback<SessionAuthResult, HttpResponseInfo> AuthCallback;
class SessionAnonymousAccountCreateRequest {
  public:
    SessionAnonymousAccountCreateRequest(const Session *, const AnonymousAccountCallback &);
    char content[0x22670];
    static void *operator new(size_t, void *storage) { return storage; }
    static void operator delete(void *, void *) {}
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
struct JobHandle_FUN_1425eede0 {
    JobHandle_FUN_1425eede0(OwnedJob &&);
    void *job;
    void (*destroy)(void *);
};
} // namespace bnet

using namespace bnet;
extern char DAT_14305a9f8[];
extern void *(*DAT_1465a34b8)(size_t);
extern OwnedJob FUN_1425e0700(SessionAnonymousAccountCreateRequest *);
struct JobOptions {
    void *context;
    JobOptions() : context(0) {}
};
extern OwnedJob FUN_142647d80(OwnedJob &&, JobOptions);
extern void FUN_1425ecd40(IJobCollection *, const JobHandle_FUN_1425eede0 &);
extern void FUN_1425ff040(void *);
extern void FUN_1425fea60(SessionAuthResult *);
template <class Result, class Info> Callback<Result, Info>::Callback() : id(-1), enabled(false) {
    FUN_1425fea60(&result);
    request = 0;
    httpStatus = -1;
    resultCode = -1;
    responseLength = 0;
    response[0] = 0;
    infoLength = 0;
    info[0] = 0;
}
template <class Result, class Info> Callback<Result, Info>::~Callback() { FUN_1425ff040(&result); }

namespace bnet {
template <class Request, class CallbackType>
inline Request *New(Session *session, const CallbackType &callback) {
    return new (DAT_1465a34b8(sizeof(Request))) Request(session, callback);
}
} // namespace bnet

// src: RTTI bnet::SessionAnonymousCreateFlow
SessionAnonymousCreateFlow::SessionAnonymousCreateFlow(Session *session, Credentials *credentials,
                                                       void *observer, void *context, void *completion)
    : AuthenticationFlow_FUN_1426be9a0(session, credentials, FUN_1425de000(), observer, context, completion) {
    observableMethods = DAT_14305a9f8;
    if (!credentials->Supports(2)) {
        Fail(0x1000000000001ULL);
    } else {
        typedef CallbackBind<AuthCallback, SessionAnonymousCreateFlow> Bound;
        FUN_1425ecd40(this, JobHandle_FUN_1425eede0(FUN_142647d80(
                                FUN_1425e0700(bnet::New<SessionAnonymousAccountCreateRequest>(
                                    session, Bound(this, &SessionAnonymousCreateFlow::FUN_1426c0e40))),
                                JobOptions())));
    }
}
}   // namespace f4m_142654c40
