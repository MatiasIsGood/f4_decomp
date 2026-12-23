// src/f4staging/f4blk_142600000_0_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <intrin.h>

// @f4 0x142600110
namespace f4m_142600110 {
namespace bnet {
    enum BNetError : int;
    namespace _impl {
        class AsyncOperation;
        template<class Operation, class Error> class Observable;
        template<class T> class Observer {
        public:
            ~Observer() { Release(); }
            void Release();
        private:
            void* fields[4];
        };
    }
    class BaseCallback {
    public:
        virtual ~BaseCallback() {}
    };
}
typedef bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> > OperationObserver;

struct RequestContext;
struct RequestCapture {
    RequestContext* context;
    explicit RequestCapture(RequestContext* ctx) : context(ctx) {}
};

struct ResponseCallback : bnet::BaseCallback {
    unsigned char fields[0x440];
    RequestContext* context;
};

struct PlainResponseCallback : bnet::BaseCallback {
    unsigned char fields[0x440];
    RequestContext* context;
};

struct ServiceState {
    unsigned char beforeHandle[0x5a0];
    void* handle;
    unsigned char beforeFlag[0x634 - 0x5a8];
    bool flag;
};

struct ServiceHandle {
    void* value;
};
struct Services {
    const ServiceState& FUN_14264bc40();
    ServiceHandle FUN_14264bc60();
};
ResponseCallback FUN_1425fd8f0(const RequestCapture&);
PlainResponseCallback FUN_1425fd940(const RequestCapture&);
OperationObserver FUN_142607b40(unsigned int, void*, const bnet::BaseCallback&);
OperationObserver FUN_142607c60(unsigned int, const bnet::BaseCallback&);

int FUN_142600110(RequestContext* context, Services* services)
{
    if (!services->FUN_14264bc40().flag && services->FUN_14264bc40().handle)
        return 0;
    FUN_142607b40(2, services->FUN_14264bc60().value, FUN_1425fd8f0(RequestCapture(context)));
    FUN_142607c60(2, FUN_1425fd940(RequestCapture(context)));
    return 2;
}
}   // namespace f4m_142600110

// @f4 0x142600390
namespace f4m_142600390 {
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
class HttpResponseInfo {
public:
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
class SessionAuthResult {
public:
    void* handle;
    char storage[0xa20];
};
extern void FUN_1425ff040(SessionAuthResult*);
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

struct Flow;
struct Session;
struct Account {
    std::shared_ptr<Session> FUN_1425fcae0();
};
struct AuthCapture {
    Flow* flow;
    Account* account;
    Session* session;
};
struct BoundCallback : AuthCallback {
    AuthCapture capture;
};
extern BoundCallback FUN_1425fd990(const AuthCapture&);
struct OperationObserver {
    char state[32];
    ~OperationObserver();
};
extern void FUN_142597100(OperationObserver*);
inline OperationObserver::~OperationObserver() { FUN_142597100(this); }
extern OperationObserver FUN_14264c520(Session*, const AuthCallback&);
typedef std::shared_ptr<Account> AccountPtr;
struct AccountList {
    AccountPtr* first;
    AccountPtr* limit;
    size_t capacity, count;
    AccountPtr local[1];
    AccountPtr* begin() { return first != limit ? first : local; }
    AccountPtr* end() { return first != limit ? first + count : local + count; }
};
struct AccountCollection {
    char header[32];
    AccountList accounts;
};
struct RequestContext;
extern AccountCollection* FUN_14264bc90(RequestContext*);
struct Service {
    char serviceState[0x1a5cc];
    volatile long authState;
    char authData[0x1c7c0 - 0x1a5d0];
    volatile long progress;
};
extern Service* DAT_1466a3978;
extern const float DAT_142c48d60;
struct ResultCallback {
    char state[0x18];
    unsigned __int64 error;
    HttpResponseInfo info;
};
struct Flow {
    char flowData[0x148];
    ResultCallback* callback;
    char progressData[0x10];
    int completed;
    float progressPerJob;
    long pending;
    int FUN_142600110();
    void FUN_142600390(RequestContext*);
};
extern void FUN_1425fc510(FixedString512*, const char*, size_t);
inline void FixedString512::appendAndClear(FixedString512& source, size_t count) {
    FUN_1425fc510(this, source.text, count);
    source.clear();
}
// src: authentication session callbacks and per-job progress
void Flow::FUN_142600390(RequestContext* context) {
    completed = 0;
    int jobCount = FUN_142600110();
    _InterlockedExchange(&DAT_1466a3978->progress, 0);
    AccountList& accounts = FUN_14264bc90(context)->accounts;
    for (AccountPtr* current = accounts.begin(), *end = accounts.end(); current != end; ++current) {
        Account* account = current->get();
        std::shared_ptr<Session> session = account->FUN_1425fcae0();
        if (session && !_InterlockedOr(&DAT_1466a3978->authState, 0)) {
            Session* activeSession = session.get();
            AuthCapture capture = {this, account, activeSession};
            FUN_14264c520(activeSession, FUN_1425fd990(capture));
        }
        ++jobCount;
    }
    if (jobCount == 0) {
        callback->error = 0;
        HttpResponseInfo info;
        callback->info.moveFrom(info);
    } else {
        progressPerJob = DAT_142c48d60 / jobCount;
    }
    _InterlockedExchange(&pending, jobCount);
}
}
}   // namespace f4m_142600390
