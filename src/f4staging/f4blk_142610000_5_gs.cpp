// src/f4staging/f4blk_142610000_5_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x142615090
namespace f4m_142615090 {
extern void *(*DAT_1465a34b8)(size_t);
namespace bnet {
struct FixedString512 {
    size_t capacity, length;
    char text[512];
    FixedString512() : length(0) { text[0] = 0; }
    void clear() {
        length = 0;
        text[0] = 0;
    }
    void appendAndClear(FixedString512 &, size_t);
};
struct HttpResponseInfo {
    __int64 status;
    FixedString512 headers, message;
    HttpResponseInfo() : status(-1) {}
    void moveFrom(HttpResponseInfo &other) {
        size_t headerLength = other.headers.length;
        status = other.status;
        headers.clear();
        headers.appendAndClear(other.headers, headerLength);
        message.clear();
        message.appendAndClear(other.message, other.message.length);
    }
};
class LogoutCallback {
  public:
    virtual ~LogoutCallback() {}
    char callbackState[0x10];
    unsigned __int64 error;
    HttpResponseInfo info;
};
class LogoutFlow;
struct Completion {
    LogoutFlow *flow;
};
struct WrappedCallback : LogoutCallback {
    Completion completion;
};
struct Account {
    char sessionState[0x590];
    size_t tokenLength;
};
class Session {
  public:
    Account *account;
};
class RequestContext;
class SessionLogoutRequest_FUN_1426972a0 {
  public:
    char requestState[0x22668];
    SessionLogoutRequest_FUN_1426972a0(const Session &, const RequestContext *, unsigned, const char *,
                                       const LogoutCallback &);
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
struct JobHandle {
    void *job;
    void (*destroy)(void *);
    JobHandle(OwnedJob &&rhs) : job(rhs.job), destroy(rhs.destroy) {
        rhs.job = 0;
        rhs.destroy = 0;
    }
};
struct JobCollection {
    virtual void Add(JobHandle &&) = 0;
};
struct Platform {
    virtual bool supports(unsigned capability) const = 0;
};
struct ServiceInfo {
    char info[0x1f8];
    char applicationId[1];
    const char *GetApplicationId() const { return applicationId; }
};
class LogoutFlow {
  public:
    char jobState[0x18];
    struct Queue : JobCollection {
        virtual void Add(JobHandle &&);
    } jobs;
    char flowState[0x148 - 0x20];
    LogoutCallback *callback;
    char progressState[0x10];
    int completed;
    float progressPerJob;
    long pending;
    void FUN_142615090(const Session &, const RequestContext *, const Platform &);
};
} // namespace bnet
using namespace bnet;
extern void FUN_1425fc510(FixedString512 *, const char *, size_t);
inline void FixedString512::appendAndClear(FixedString512 &source, size_t count) {
    FUN_1425fc510(this, source.text, count);
    source.clear();
}
extern const float DAT_142c48d60;
extern ServiceInfo *FUN_14264bc40(const RequestContext *);
extern unsigned FUN_1425de000();
extern WrappedCallback FUN_142614620(const Completion &);
extern OwnedRequest FUN_1425e0700(SessionLogoutRequest_FUN_1426972a0 *);
struct JobOptions {
    void *context;
    JobOptions() : context(0) {}
};
extern OwnedJob FUN_142647d80(OwnedRequest &&, JobOptions);
extern const char *FUN_1425df8e0(const Session &);
extern void *DAT_1466a3978;
extern void FUN_1425faa90(void *, const char *);

static inline SessionLogoutRequest_FUN_1426972a0 *
MakeLogoutRequest(const Session &session, const RequestContext *const &context,
                  const unsigned &environment, const char *const &applicationId,
                  const LogoutCallback &onLogout) {
    return new (DAT_1465a34b8(sizeof(SessionLogoutRequest_FUN_1426972a0)))
        SessionLogoutRequest_FUN_1426972a0(session, context, environment, applicationId, onLogout);
}
// src: RTTI bnet::LogoutFlow
void LogoutFlow::FUN_142615090(const Session &session, const RequestContext *context,
                               const Platform &platform) {
    completed = 0;
    unsigned jobCount = 0;
    Account *account = session.account;
    if (platform.supports(2) && account->tokenLength > 0) {
        Completion completion = {this};
        const char *applicationId = FUN_14264bc40(context)->GetApplicationId();
        unsigned environment = FUN_1425de000();
        jobs.Add(JobHandle(
            FUN_142647d80(FUN_1425e0700(MakeLogoutRequest(session, context, environment, applicationId,
                                                          FUN_142614620(completion))),
                          JobOptions())));
        ++jobCount;
    }
    FUN_1425faa90(DAT_1466a3978, FUN_1425df8e0(session));
    if (jobCount == 0) {
        callback->error = 0;
        HttpResponseInfo info;
        callback->info.moveFrom(info);
    } else {
        progressPerJob = DAT_142c48d60 / static_cast<int>(jobCount);
    }
    _InterlockedExchange(&pending, jobCount);
}
}   // namespace f4m_142615090
