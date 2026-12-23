// src/f4staging/f4blk_142660000_e_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14266e0a0
namespace f4m_14266e0a0 {
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);
extern char DAT_14305f428[];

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
    virtual void SetError(unsigned __int64 error);
    virtual size_t Count() const;
};

struct Job {
    virtual ~Job();
    virtual void Start();
    virtual void Stop();
    virtual void Reset();
    virtual void SetError(unsigned __int64 error);
    virtual void Cancel();
    virtual void Finish();
    virtual CollectionState* GetCollectionState();
    void Fail(unsigned __int64 error) { SetError(error); }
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

class ResultCallback {
public:
    virtual ~ResultCallback() {}
};

template<class Result, class Info> class Callback : public ResultCallback {
public:
    virtual ~Callback() { FUN_1425ff040(&result); }
    __int64 id;
    bool enabled;
    Result result;
    void* request;
    Info info;
};

typedef Callback<SessionAuthResult, HttpResponseInfo> AuthCallback;

class GameAccountGameCodeAuthenticationFlow : public AuthenticationFlow_FUN_1426be9a0 {
public:
    typedef void (GameAccountGameCodeAuthenticationFlow::*Method)();
    GameAccountGameCodeAuthenticationFlow(Session* session, Credentials* httpConnectionProvider, char* gameCode,
                                          unsigned platform, void* jobCollection, void* onOperationCompleted,
                                          void* callback);
    virtual ~GameAccountGameCodeAuthenticationFlow();
    void FUN_1426c0e40();
};

struct AuthCallbackBind_FUN_14266dc50 : AuthCallback {
    AuthCallbackBind_FUN_14266dc50(GameAccountGameCodeAuthenticationFlow* flow,
                                   GameAccountGameCodeAuthenticationFlow::Method method);
    GameAccountGameCodeAuthenticationFlow* flow;
    GameAccountGameCodeAuthenticationFlow::Method method;
};

class GameAccountGameCodeAuthRequest_FUN_1426c8420 {
public:
    GameAccountGameCodeAuthRequest_FUN_1426c8420(const Session*, char*, char*, const AuthCallback&);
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

struct JobOptions {
    void* context;
    JobOptions() : context(0) {}
};

struct JobHandle_FUN_1425eede0 {
    JobHandle_FUN_1425eede0(OwnedJob&&);
    void* job;
    void (*destroy)(void*);
};

extern OwnedRequest FUN_1425e0700(GameAccountGameCodeAuthRequest_FUN_1426c8420*);
extern OwnedJob FUN_142647d80(OwnedRequest&&, JobOptions);
extern void FUN_1425ecd40(IJobCollection*, const JobHandle_FUN_1425eede0&);

static inline GameAccountGameCodeAuthRequest_FUN_1426c8420* makeRequest(
    Session* const& session, char* const& gameCode, char* const& applicationId, const AuthCallback& callback) {
    return new (DAT_1465a34b8(sizeof(GameAccountGameCodeAuthRequest_FUN_1426c8420)))
        GameAccountGameCodeAuthRequest_FUN_1426c8420(session, gameCode, applicationId, callback);
}

// src: PDB 1.10.155 bnet::GameAccountGameCodeAuthenticationFlow::GameAccountGameCodeAuthenticationFlow
GameAccountGameCodeAuthenticationFlow::GameAccountGameCodeAuthenticationFlow(
    Session* session, Credentials* httpConnectionProvider, char* gameCode, unsigned platform,
    void* jobCollection, void* onOperationCompleted, void* callback)
    : AuthenticationFlow_FUN_1426be9a0(session, httpConnectionProvider, platform, jobCollection,
                                        onOperationCompleted, callback) {
    observerMethods = DAT_14305f428;
    if (!httpConnectionProvider->Supports(2)) {
        Fail(0x1000000000001ULL);
    } else {
        FUN_1425ecd40(this, JobHandle_FUN_1425eede0(FUN_142647d80(
                                FUN_1425e0700(makeRequest(
                                    session, gameCode, FUN_14264bc40(session)->applicationId,
                                    AuthCallbackBind_FUN_14266dc50(this,
                                                                   &GameAccountGameCodeAuthenticationFlow::FUN_1426c0e40))),
                                JobOptions())));
    }
}
}
}   // namespace f4m_14266e0a0

// @f4 0x14266eb20
#pragma push_macro("resumeFlowObserverTable")
namespace f4m_14266eb20 {
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);
namespace bnet {
class Session;
class ResumeData;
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
class SessionResumeFlow : public AuthenticationFlow_FUN_1426be9a0 {
public:
    SessionResumeFlow(Session*, Credentials*, const ResumeData*, unsigned, void*, void*, void*);
    virtual ~SessionResumeFlow();
    void FUN_1426c0e40();
};
#define resumeFlowObserverTable DAT_14305f648
extern char resumeFlowObserverTable[];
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
class SessionResumeCallback {
public:
    virtual ~SessionResumeCallback() {}
};
template<class Result, class Info> class Callback : public SessionResumeCallback {
public:
    virtual ~Callback() { FUN_1425ff040(&result); }
    int64_t id;
    bool enabled;
    Result result;
    void* request;
    Info info;
};
typedef Callback<SessionAuthResult, HttpResponseInfo> AuthCallback;
struct BoundCallback_FUN_14266e6e0 : AuthCallback {
    typedef void (SessionResumeFlow::*Method)();
    BoundCallback_FUN_14266e6e0(SessionResumeFlow*, Method);
    SessionResumeFlow* flow;
    Method method;
};
class SessionResumeRequest_FUN_1426b9ec0 {
public:
    SessionResumeRequest_FUN_1426b9ec0(const ResumeData*, const Session*, const SessionResumeCallback&);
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
extern OwnedRequest FUN_1425e0700(SessionResumeRequest_FUN_1426b9ec0*);
extern OwnedJob FUN_142647d80(OwnedRequest&&, JobOptions);
extern void FUN_1425ecd40(IJobCollection*, const JobHandle_FUN_1425eede0&);

typedef SessionResumeRequest_FUN_1426b9ec0 SessionResumeRequest;
typedef BoundCallback_FUN_14266e6e0 BoundCallback;
typedef JobHandle_FUN_1425eede0 JobHandle;

static inline SessionResumeRequest* makeRequest(
    const ResumeData* resumeData, Session* session, const BoundCallback& callback) {
    return new (DAT_1465a34b8(sizeof(SessionResumeRequest)))
        SessionResumeRequest(resumeData, session, callback);
}

// src: RTTI bnet::SessionResumeFlow
SessionResumeFlow::SessionResumeFlow(
    Session* session, Credentials* credentials, const ResumeData* resumeData, unsigned provider,
    void* observer, void* context, void* completion)
    : AuthenticationFlow_FUN_1426be9a0(session, credentials, provider, observer, context, completion) {
    observerMethods = resumeFlowObserverTable;
    if (credentials->Supports(2)) {
        FUN_1425ecd40(this, JobHandle(FUN_142647d80(
            FUN_1425e0700(makeRequest(resumeData, session, BoundCallback(this, &SessionResumeFlow::FUN_1426c0e40))),
            JobOptions())));
    }
    CollectionState* current = GetJobs();
    const size_t count = pending;
    if (current->Count() + count == 0)
        Fail(0x1000000000001ULL);
}
}
}   // namespace f4m_14266eb20
#pragma pop_macro("resumeFlowObserverTable")
