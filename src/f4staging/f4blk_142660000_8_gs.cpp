// src/f4staging/f4blk_142660000_8_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1426680d0
namespace f4m_1426680d0 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_1426680d0 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_1426680d0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_1426680d0 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_1426680d0() : ptr(0), len(0) {}
    ~NetStringBase_1426680d0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_1426680d0 : NetStringBase_1426680d0 {
    wchar_t buf[48];

    NetString48_1426680d0(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_1426680d0() {}
};

NetString2000_1426680d0 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_1426680d0& name, const NetString2000_1426680d0& val);

struct HttpRequest_1426680d0 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_1426680d0::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_1426680d0(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_1426680d0

// @f4 0x1426681b0
namespace f4m_1426681b0 {
struct BNetResponseData_1426681b0;

struct BNetResultPtr_1426681b0 {
    void* ptr;
    void* pad;
    BNetResultPtr_1426681b0(const BNetResultPtr_1426681b0& other);
    ~BNetResultPtr_1426681b0();
};

extern "C" {
extern void (*DAT_1465a34c0)(void* ptr);
}

struct BNetParsed_1426681b0 {
    void* ptr;
    uint8_t pad08[2024];
    ~BNetParsed_1426681b0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct BNetJsonVal_1426681b0 {
    uint64_t f0;
    uint64_t f8;
    BNetJsonVal_1426681b0() : f0(0), f8(0) {}
    BNetParsed_1426681b0 FUN_142667920() throw(...);
};

struct BNetResponseData_1426681b0 {
    uint8_t pad0[2056];
    uint64_t statusCode;
};

struct BNetHttpResponse_1426681b0 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_1426681b0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual BNetResultPtr_1426681b0 MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_1426681b0* result;

    BNetResultPtr_1426681b0 HandleResponse_1426681b0(BNetHttpResponse_1426681b0* resp);
};

extern "C" {
void FUN_142668440(BNetHandler_1426681b0* self, BNetHttpResponse_1426681b0* resp);
uint32_t FUN_142682670(BNetHttpResponse_1426681b0* resp);
uint64_t FUN_142679c70(uint32_t status, uint32_t sub);
bool FUN_142682e30(BNetHttpResponse_1426681b0* resp);
void* FUN_142682760(BNetHttpResponse_1426681b0* resp);
int FUN_1426a0030(void* json, const char* key, BNetJsonVal_1426681b0* outVal);
void FUN_142667690(BNetResponseData_1426681b0* dst, const BNetParsed_1426681b0& src) throw(...);
void FUN_142667730(BNetResultPtr_1426681b0* out, BNetResponseData_1426681b0** src) throw(...);
}

inline BNetResultPtr_1426681b0::BNetResultPtr_1426681b0(const BNetResultPtr_1426681b0& other) {
    FUN_142667730(this, (BNetResponseData_1426681b0**)&other);
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
BNetResultPtr_1426681b0 BNetHandler_1426681b0::HandleResponse_1426681b0(BNetHttpResponse_1426681b0* resp) {
    FUN_142668440(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = FUN_142682670(resp);
    uint64_t errCode = FUN_142679c70(status, sub);
    if (FUN_142682e30(resp)) {
        return this->MakeError(errCode);
    }

    BNetJsonVal_1426681b0 val;
    if (FUN_1426a0030(FUN_142682760(resp), "platform.response", &val) != 0) {
        this->LogError("\"platform.response\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }

    this->result->statusCode = errCode;
    FUN_142667690(this->result, val.FUN_142667920());
    return *reinterpret_cast<BNetResultPtr_1426681b0*>(&this->result);
}
}   // namespace f4m_1426681b0

// @f4 0x142668440
namespace f4m_142668440 {
struct FixedStr_142668440;
extern "C" void FUN_1425fc510(FixedStr_142668440* dst, const char* src, size_t len);

struct FixedStr_142668440 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_142668440& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_142668440 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_142668440 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_142668440 msg;
    FixedStr_142668440 detail;
};

struct ResultObj_142668440 {
    uint8_t pad[0x810];
    ErrorBlock_142668440 err;
};

struct HttpResp_142668440 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_142668440 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_142668440* result;

    void OnHttpError(HttpResp_142668440* resp);
};

extern "C" RawBody_142668440* FUN_142682790(HttpResp_142668440* resp, RawBody_142668440* out);
extern "C" void FUN_142608120(RawBody_142668440* body, FixedStr_142668440* out);
extern "C" uint32_t FUN_142682670(HttpResp_142668440* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_142668440::OnHttpError(HttpResp_142668440* resp) {
    RawBody_142668440 rawBody;
    RawBody_142668440* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_142668440 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_142668440 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_142668440* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_142668440* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_142668440* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_142668440*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_142668440*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_142668440

// @f4 0x142668cb0
namespace f4m_142668cb0 {
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);
extern char DAT_14305e4b8[];

namespace bnet {

class GlobalInfo;
class User;
enum AuthScheme : int;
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
    AuthenticationFlow_FUN_1426be9a0(GlobalInfo*, Credentials*, unsigned, void*, void*, void*);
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

class GameAccountLinkFlow : public AuthenticationFlow_FUN_1426be9a0 {
public:
    typedef void (GameAccountLinkFlow::*Method)();
    GameAccountLinkFlow(GlobalInfo* session, Credentials* httpConnectionProvider, const User& user, const AuthScheme& scheme, const char* token,
                                          unsigned platform, void* jobCollection, void* onOperationCompleted,
                                          void* callback);
    virtual ~GameAccountLinkFlow();
    void FUN_1426c0e40();
};

struct AuthCallbackBind_FUN_142668850 : AuthCallback {
    AuthCallbackBind_FUN_142668850(GameAccountLinkFlow* flow,
                                   GameAccountLinkFlow::Method method);
    GameAccountLinkFlow* flow;
    GameAccountLinkFlow::Method method;
};

class GameAccountLinkRequest {
public:
    GameAccountLinkRequest(const GlobalInfo&, const User&, const AuthScheme&, const char*, const AuthCallback&);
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

extern OwnedRequest FUN_1425e0700(GameAccountLinkRequest*);
extern OwnedJob FUN_142647d80(OwnedRequest&&, JobOptions);
extern void FUN_1425ecd40(IJobCollection*, const JobHandle_FUN_1425eede0&);

static inline GameAccountLinkRequest* makeRequest(
    GlobalInfo* const& session, const User& user, const AuthScheme& scheme, const char* token, const AuthCallback& callback) {
    return new (DAT_1465a34b8(sizeof(GameAccountLinkRequest)))
        GameAccountLinkRequest(*session, user, scheme, token, callback);
}

// src: PDB 1.10.155 bnet::GameAccountLinkFlow::GameAccountLinkFlow
GameAccountLinkFlow::GameAccountLinkFlow(
    GlobalInfo* session, Credentials* httpConnectionProvider, const User& user, const AuthScheme& scheme, const char* token, unsigned platform,
    void* jobCollection, void* onOperationCompleted, void* callback)
    : AuthenticationFlow_FUN_1426be9a0(session, httpConnectionProvider, platform, jobCollection,
                                        onOperationCompleted, callback) {
    observerMethods = DAT_14305e4b8;
    if (!httpConnectionProvider->Supports(2)) {
        Fail(0x1000000000001ULL);
    } else {
        FUN_1425ecd40(this, JobHandle_FUN_1425eede0(FUN_142647d80(
                                FUN_1425e0700(makeRequest(
                                    session, user, scheme, token,
                                    AuthCallbackBind_FUN_142668850(this,
                                                                   &GameAccountLinkFlow::FUN_1426c0e40))),
                                JobOptions())));
    }
}
}
}   // namespace f4m_142668cb0
