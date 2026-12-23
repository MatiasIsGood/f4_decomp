// src/f4staging/f4blk_142660000_9_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142669760
namespace f4m_142669760 {
extern char DAT_14305e6d8[];

namespace bnet {

class GlobalInfo;
class User;

struct IHttpConnectionProvider {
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
    AuthenticationFlow_FUN_1426be9a0(GlobalInfo*, IHttpConnectionProvider*, unsigned, void*, void*, void*);
    ~AuthenticationFlow_FUN_1426be9a0();
    const void* observerMethods;
};

class SessionAuthResult {
public:
    void* handle;
    char storage[0xa28];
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

class GameAccountLinkConflictResolveFlow : public AuthenticationFlow_FUN_1426be9a0 {
public:
    typedef void (GameAccountLinkConflictResolveFlow::*Method)();
    GameAccountLinkConflictResolveFlow(GlobalInfo* globalInfo, IHttpConnectionProvider* provider,
                                                     User& user, User& otherUser, unsigned platform,
                                                     void* jobCollection, void* onOperationCompleted,
                                                     void* callback);
    virtual ~GameAccountLinkConflictResolveFlow();
    void FUN_1426c0e40();
};

struct AuthCallbackBind_FUN_142669310 : AuthCallback {
    AuthCallbackBind_FUN_142669310(GameAccountLinkConflictResolveFlow* flow,
                                   GameAccountLinkConflictResolveFlow::Method method);
    GameAccountLinkConflictResolveFlow* flow;
    GameAccountLinkConflictResolveFlow::Method method;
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

extern void* FUN_142669480(GlobalInfo*, User*, User*, const AuthCallback&);
extern OwnedRequest FUN_1425e0700(void* request);
extern OwnedJob FUN_142647d80(OwnedRequest&&, JobOptions);
extern void FUN_1425ecd40(IJobCollection*, const JobHandle_FUN_1425eede0&);

// src: PDB 1.10.155 bnet::GameAccountLinkConflictResolveFlow::GameAccountLinkConflictResolveFlow
GameAccountLinkConflictResolveFlow::GameAccountLinkConflictResolveFlow(
    GlobalInfo* globalInfo, IHttpConnectionProvider* provider, User& user, User& otherUser, unsigned platform,
    void* jobCollection, void* onOperationCompleted, void* callback)
    : AuthenticationFlow_FUN_1426be9a0(globalInfo, provider, platform, jobCollection, onOperationCompleted, callback) {
    observerMethods = DAT_14305e6d8;
    if (!provider->Supports(2)) {
        Fail(0x1000000000001ULL);
    } else {
        FUN_1425ecd40(this, JobHandle_FUN_1425eede0(FUN_142647d80(
                                FUN_1425e0700(FUN_142669480(
                                    globalInfo, &user, &otherUser,
                                    AuthCallbackBind_FUN_142669310(
                                        this, &GameAccountLinkConflictResolveFlow::FUN_1426c0e40))),
                                JobOptions())));
    }
}

}  // namespace bnet
}   // namespace f4m_142669760
