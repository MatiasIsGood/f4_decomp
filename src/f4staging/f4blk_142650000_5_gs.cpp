// src/f4staging/f4blk_142650000_5_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142655650
namespace f4m_142655650 {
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
class SessionQuickCreateFlow : public AuthenticationFlow_FUN_1426be9a0 {
  public:
    SessionQuickCreateFlow(Session *, Credentials *, void *, unsigned, void *, void *, void *);
    virtual ~SessionQuickCreateFlow();
    void FUN_1426c0e40();
};
class SessionAuthResult {
  public:
    void *handle;
    char storage[0xa20];
};
class HttpResponseInfo;
class SessionCompletionCallback {
  public:
    virtual ~SessionCompletionCallback() {}
};
template <class Result, class Info> class Callback : public SessionCompletionCallback {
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
typedef void (SessionQuickCreateFlow::*BoundMethod)();
template <class Base, class Flow> class CallbackBind : public Base {
  public:
    CallbackBind(Flow *owner, BoundMethod target) : flow(owner), method(target) {}
    virtual ~CallbackBind() {}
    Flow *flow;
    BoundMethod method;
};
typedef Callback<SessionAuthResult, HttpResponseInfo> AuthCallback;
class SessionQuickCreateRequest_FUN_1426c2910 {
  public:
    SessionQuickCreateRequest_FUN_1426c2910(const Session *, void *, unsigned, const SessionCompletionCallback &);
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
extern char DAT_14305ac18[];
extern void *(*DAT_1465a34b8)(size_t);
extern OwnedJob FUN_1425e0700(SessionQuickCreateRequest_FUN_1426c2910 *);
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
inline Request *New(Session *const &session, void *const &account, const unsigned &language, const CallbackType &callback) {
    return new (DAT_1465a34b8(sizeof(Request))) Request(session, account, language, callback);
}
} // namespace bnet

struct SessionState { char accountState[0x588]; bool authenticated; };
extern SessionState* FUN_14264bc40(Session*);

// src: RTTI bnet::SessionQuickCreateFlow
SessionQuickCreateFlow::SessionQuickCreateFlow(Session *session, Credentials *credentials,
                                                       void *account, unsigned platform, void *observer, void *context, void *completion)
    : AuthenticationFlow_FUN_1426be9a0(session, credentials, platform, observer, context, completion) {
    observableMethods = DAT_14305ac18;
    if (!credentials->Supports(2)) {
        Fail(0x1000000000001ULL);
    } else if (credentials->Supports(1) && FUN_14264bc40(session)->authenticated) {
        Fail(0x1000000000008ULL);
    } else {
        typedef CallbackBind<AuthCallback, SessionQuickCreateFlow> Bound;
        BoundMethod method = &SessionQuickCreateFlow::FUN_1426c0e40;
        unsigned language = FUN_1425de000();
        FUN_1425ecd40(this, JobHandle_FUN_1425eede0(FUN_142647d80(
                                FUN_1425e0700(bnet::New<SessionQuickCreateRequest_FUN_1426c2910>(
                                    session, account, language, Bound(this, method))),
                                JobOptions())));
    }
}
}   // namespace f4m_142655650

// @f4 0x142655b60
namespace f4m_142655b60 {
extern void* DAT_14305acf8[];
extern void (*DAT_1465a34c0)(void*);
extern const char* DAT_1438b9888;

namespace bnet {

struct PathBuffer {
    char* begin;
    char* end;
    char* capacity;
    char pad[8];
    char inlineData[0xfb0];
    const char* c_str() const { return capacity == begin ? inlineData : begin; }
    ~PathBuffer()
    {
        if (begin) {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            capacity = 0;
        }
    }
};

const void* FUN_1425df8e0(const void* account);
PathBuffer FUN_1426bc660(const char* format, const void* arg);

namespace FUN_14260aed0 {

struct Request {
    Request(int method, const void* host, const char* path, int flags, const void* extra, bool b);
    ~Request();
    void FUN_14267e850();
    void FUN_14267e8f0();
    void FUN_14267e8d0(const char* contentType);
    void FUN_14267ebd0(const void* account);
};

}

struct AccountDeletionRequest : FUN_14260aed0::Request {
    AccountDeletionRequest(const void* host, const void* account, const void* extra);
};

// src: RTTI
AccountDeletionRequest::AccountDeletionRequest(const void* host, const void* account, const void* extra)
    : Request(1, host, FUN_1426bc660(DAT_1438b9888, FUN_1425df8e0(account)).c_str(), 3, extra, false)
{
    *reinterpret_cast<void***>(this) = DAT_14305acf8;
    FUN_14267e850();
    FUN_14267e8f0();
    FUN_14267e8d0("application/json");
    FUN_14267ebd0(account);
}

}
}   // namespace f4m_142655b60

// @f4 0x142655e30
namespace f4m_142655e30 {
extern const char DAT_1430501f8[];                 // "application/json"
extern const unsigned char DAT_14305af28[];
extern unsigned __int64 DAT_1438b98c8;
extern void (__cdecl *DAT_1465a34c0)(void* pBuffer);

struct DynamicBuffer
{
    char* m_pData;
    char* m_pEnd;
    char* m_pCapacityEnd;
};

template <int N>
struct FixedString
{
    DynamicBuffer m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[N];
};

struct Url
{
    FixedString<4000> m_url;
    bool m_queryStarted;
    char m_querySeparator;
};

extern "C" unsigned __int64 FUN_1425df8e0(void* user);
void* FUN_1426bc5b0(Url* out, const char* path, unsigned __int64 id);
void FUN_14260aed0(void* self, int a2, void* a3, const char* url, int a5, void* a6, bool a7);
void FUN_14267e850(void* self);
void FUN_14267e8d0(void* self, const char* contentType);
void FUN_14267e8f0(void* self);

void BaseHttpRequestDestructor(void* self);

struct HttpRequestBase
{
    ~HttpRequestBase() { BaseHttpRequestDestructor(this); }
};

// bnet::AddFingerprintRequest  // src: PDB 1.10.155
struct AddFingerprintRequest : HttpRequestBase
{
    // bnet::AddFingerprintRequest::AddFingerprintRequest  // src: PDB 1.10.155
    AddFingerprintRequest(void* arg2, void* user, void* callback);
};

AddFingerprintRequest::AddFingerprintRequest(void* arg2, void* user, void* callback)
{
    unsigned __int64 id = FUN_1425df8e0(user);
    Url url;
    Url* result = (Url*)FUN_1426bc5b0(&url, (const char*)DAT_1438b98c8, id);
    __nop();
    const char* requestUrl = result->m_url.m_dynamicBuffer.m_pData;
    if (result->m_url.m_dynamicBuffer.m_pCapacityEnd == result->m_url.m_dynamicBuffer.m_pData)
        requestUrl = result->m_url.m_buffer;
    FUN_14260aed0(this, 1, arg2, requestUrl, 1, callback, false);
    __nop();

    if (url.m_url.m_dynamicBuffer.m_pData != nullptr)
    {
        DAT_1465a34c0(url.m_url.m_dynamicBuffer.m_pData);
        url.m_url.m_dynamicBuffer.m_pData = nullptr;
        url.m_url.m_dynamicBuffer.m_pEnd = nullptr;
        url.m_url.m_dynamicBuffer.m_pCapacityEnd = nullptr;
    }

    *(const unsigned char**)this = DAT_14305af28;
    FUN_14267e850(this);
    FUN_14267e8f0(this);
    FUN_14267e8d0(this, DAT_1430501f8);
}
}   // namespace f4m_142655e30
