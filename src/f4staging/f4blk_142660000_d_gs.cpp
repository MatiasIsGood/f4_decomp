// src/f4staging/f4blk_142660000_d_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14266d5e0
namespace f4m_14266d5e0 {
// Adapted from the verified sibling 0x14266c650 (GameAccountExternalAuthenticationFlow ctor).

extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);
namespace bnet {
class Session;
struct SessionInfo {
    char sessionState[0x1f8];
    char applicationId[1];
    const char *GetApplicationId() const { return applicationId; }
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
extern unsigned FUN_14264bbd0(Session *);
class GameAccountExternalLinkFlow : public AuthenticationFlow_FUN_1426be9a0 {
public:
    GameAccountExternalLinkFlow(Session*, Credentials*, const SteamExternalAuthInfo &, const char*, unsigned, void*, void*, void*);
    virtual ~GameAccountExternalLinkFlow();
    void FUN_1426c0e40();
};
extern char DAT_14305f208[];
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
class AuthCallbackBase {
public:
    virtual ~AuthCallbackBase() {}
};
template<class Result, class Info> class Callback : public AuthCallbackBase {
public:
    virtual ~Callback() { FUN_1425ff040(&result); }
    int64_t id;
    bool enabled;
    Result result;
    void* request;
    Info info;
};
typedef Callback<SessionAuthResult, HttpResponseInfo> AuthCallback;
struct BoundCallback_FUN_14266d160 : AuthCallback {
    typedef void (GameAccountExternalLinkFlow::*Method)();
    BoundCallback_FUN_14266d160(GameAccountExternalLinkFlow*, Method);
    GameAccountExternalLinkFlow* flow;
    Method method;
};
struct OptionalLanguage {
    unsigned language;
    bool present;
    OptionalLanguage(unsigned value) { present = true; language = value; }
    OptionalLanguage(const OptionalLanguage &rhs) : present(rhs.present) { if (present) language = rhs.language; }
    ~OptionalLanguage() { present = false; }
};
class GameAccountExternalLinkRequest_FUN_1426c8150 {
public:
    GameAccountExternalLinkRequest_FUN_1426c8150(const Session*, const SteamExternalAuthInfo&, const char*, unsigned, OptionalLanguage, const AuthCallbackBase&);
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
extern OwnedRequest FUN_1425e0700(GameAccountExternalLinkRequest_FUN_1426c8150*);
extern OwnedJob FUN_142647d80(OwnedRequest&&, JobOptions);
extern void FUN_1425ecd40(IJobCollection*, const JobHandle_FUN_1425eede0&);

typedef GameAccountExternalLinkRequest_FUN_1426c8150 SessionExternalAuthRequest;
typedef BoundCallback_FUN_14266d160 BoundCallback;
typedef JobHandle_FUN_1425eede0 JobHandle;

static inline SessionExternalAuthRequest* makeRequest(
    Session* const& session, const SteamExternalAuthInfo& info, const char* const& applicationId,
    const unsigned& provider, const unsigned& language, const BoundCallback& callback) {
    return new (DAT_1465a34b8(sizeof(SessionExternalAuthRequest)))
        SessionExternalAuthRequest(session, info, applicationId, provider, language, callback);
}

// src: RTTI bnet::GameAccountExternalLinkFlow
GameAccountExternalLinkFlow::GameAccountExternalLinkFlow(
    Session* session, Credentials* credentials, const SteamExternalAuthInfo &info, const char* applicationId, unsigned provider,
    void* observer, void* context, void* completion)
    : AuthenticationFlow_FUN_1426be9a0(session, credentials, provider, observer, context, completion) {
    observerMethods = DAT_14305f208;
    if (!credentials->Supports(2)) {
        Fail(0x1000000000001ULL);
    } else {
        FUN_1425ecd40(this, JobHandle(FUN_142647d80(
            FUN_1425e0700(makeRequest(
                session, info, applicationId, provider,
                FUN_14264bbd0(session), BoundCallback(this, &GameAccountExternalLinkFlow::FUN_1426c0e40))),
            JobOptions())));
    }
}
}
}   // namespace f4m_14266d5e0
