// src/f4staging/f4blk_142650000_e_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14265e020
namespace f4m_14265e020 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_14265e020 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_14265e020() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_14265e020 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_14265e020() : ptr(0), len(0) {}
    ~NetStringBase_14265e020() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_14265e020 : NetStringBase_14265e020 {
    wchar_t buf[48];

    NetString48_14265e020(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_14265e020() {}
};

NetString2000_14265e020 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_14265e020& name, const NetString2000_14265e020& val);

struct HttpRequest_14265e020 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_14265e020::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_14265e020(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_14265e020

// @f4 0x14265e100
namespace f4m_14265e100 {
namespace bnet {
template<class T> class UniquePtr {
public:
    T* ptr;
    void (*deleter)(T*);
    UniquePtr() : ptr(0), deleter(0) {}
    UniquePtr(UniquePtr& other) : ptr(other.ptr), deleter(other.deleter) {
        other.ptr = 0;
        other.deleter = 0;
    }
    ~UniquePtr() { if (deleter) deleter(ptr); }
    void take(UniquePtr&& other) {
        exchange(other);
        if (other.deleter) other.deleter(other.ptr);
        other.ptr = 0;
    }
    void exchange(UniquePtr& other) {
        void (*oldDeleter)(T*) = deleter;
        deleter = other.deleter;
        other.deleter = oldDeleter;
        T* old = ptr;
        ptr = other.ptr;
        other.ptr = old;
    }
};
class TwitchAccountInfoResult;
class BaseCallback {
public:
    char header[16];
    bool hasAccount;
    UniquePtr<TwitchAccountInfoResult> account;
    unsigned __int64 status;
    void SetAccount(UniquePtr<TwitchAccountInfoResult>&& owned) {
        hasAccount = true;
        account.exchange(owned);
        if (owned.deleter) owned.deleter(owned.ptr);
        owned.ptr = 0;
    }
};
}
extern void* (*DAT_1465a34b8)(size_t);
namespace bnet {
class TwitchAccountInfoResult {
    char accountInfo[0x130];
public:
    
    TwitchAccountInfoResult(UniquePtr<TwitchAccountInfoResult>);
};
}
using bnet::TwitchAccountInfoResult;
using bnet::UniquePtr;
typedef UniquePtr<TwitchAccountInfoResult> AccountPtr;
typedef unsigned __int64 ServiceStatus;
struct ErrorMessage {
    size_t capacity, length;
    char text[512];
    ErrorMessage() : length(0) { text[0] = 0; }
};
struct HttpResponse {
    unsigned state, code;
};
typedef bnet::BaseCallback ServiceReply;
class HttpRequest {
public:
    virtual void Release();
    virtual void Begin();
    virtual void Send();
    virtual void Complete();
    virtual UniquePtr<ServiceReply> Error(ServiceStatus);
    virtual void Cancel();
    virtual void SetErrorText(const char*);
    char requestStorage[0x22640];
    UniquePtr<ServiceReply> response;
    UniquePtr<ServiceReply> FUN_14265e100(HttpResponse*);
};
extern void FUN_14265e4e0(HttpRequest*, HttpResponse*);
extern unsigned FUN_142682670(HttpResponse*);
extern ServiceStatus FUN_142679c70(unsigned, unsigned);
extern bool FUN_142682e30(HttpResponse*);
extern void* FUN_142682760(HttpResponse*);
extern AccountPtr FUN_1426c4e50(void*, ServiceStatus&, ErrorMessage&);
extern AccountPtr FUN_14265d7b0(TwitchAccountInfoResult*);

UniquePtr<ServiceReply> HttpRequest::FUN_14265e100(HttpResponse* http) {
    FUN_14265e4e0(this, http);
    const unsigned code = http->code;
    ServiceStatus status = FUN_142679c70(code, FUN_142682670(http));
    if (FUN_142682e30(http))
        return Error(status);
    AccountPtr parsed;
    ErrorMessage message;
    ServiceStatus parseError;
    parsed.take(FUN_1426c4e50(FUN_142682760(http), parseError, message));
    if (parseError) {
        SetErrorText(message.text);
        return Error(parseError);
    }
    response.ptr->SetAccount(FUN_14265d7b0(
        ::new (DAT_1465a34b8(sizeof(TwitchAccountInfoResult))) TwitchAccountInfoResult(parsed)));
    response.ptr->status = status;
    return response;
}
}   // namespace f4m_14265e100

// @f4 0x14265e4e0
namespace f4m_14265e4e0 {
struct FixedStr_14265e4e0;
extern "C" void FUN_1425fc510(FixedStr_14265e4e0* dst, const char* src, size_t len);

struct FixedStr_14265e4e0 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_14265e4e0& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_14265e4e0 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_14265e4e0 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_14265e4e0 msg;
    FixedStr_14265e4e0 detail;
};

struct ResultObj_14265e4e0 {
    uint8_t pad[0x30];
    ErrorBlock_14265e4e0 err;
};

struct HttpResp_14265e4e0 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_14265e4e0 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_14265e4e0* result;

    void OnHttpError(HttpResp_14265e4e0* resp);
};

extern "C" RawBody_14265e4e0* FUN_142682790(HttpResp_14265e4e0* resp, RawBody_14265e4e0* out);
extern "C" void FUN_142608120(RawBody_14265e4e0* body, FixedStr_14265e4e0* out);
extern "C" uint32_t FUN_142682670(HttpResp_14265e4e0* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_14265e4e0::OnHttpError(HttpResp_14265e4e0* resp) {
    RawBody_14265e4e0 rawBody;
    RawBody_14265e4e0* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_14265e4e0 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_14265e4e0 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_14265e4e0* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_14265e4e0* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_14265e4e0* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_14265e4e0*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_14265e4e0*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_14265e4e0

// @f4 0x14265e700
namespace f4m_14265e700 {
// src: RTTI (??_7CheckEmailRequest@bnet@@6B@; an HttpRequest<...> over BaseHttpRequest). Builds the request URL
// into a temporary, hands it to the HttpRequest base (request kind 1), then fills the request.

namespace bnet
{
    class Session;
    class ResendVerificationCallback;

    // bnet's free hook (set at startup).
    extern void (*DAT_1465a34c0)(void* apMemory);

    // Fixed-capacity string with heap overflow, as built by the query builders.
    class QueryString
    {
    public:
        ~QueryString()
        {
            if (m_pHeapBegin)
            {
                DAT_1465a34c0(m_pHeapBegin);
                m_pHeapBegin = 0;
                m_pHeapEnd = 0;
                m_pHeapCapacity = 0;
            }
        }

        const char* c_str() const { return m_pHeapCapacity == m_pHeapBegin ? m_acBuffer : m_pHeapBegin; }

        char*    m_pHeapBegin;     // 00
        char*    m_pHeapEnd;       // 08
        char*    m_pHeapCapacity;  // 10
        uint64_t m_uiLength;       // 18
        char     m_acBuffer[0xFB0];// 20
    };

    QueryString FUN_14265e9f0(const char* apAccount);

    class BaseHttpRequest;
    class HttpRequestResendVerification;
    void FUN_14264c750(HttpRequestResendVerification* apThis, int aeKind, const Session* apSession, const char* apUrl,
        int aiFlags, const ResendVerificationCallback& akCallback, bool abFlag);
    void FUN_14267e850(BaseHttpRequest* apThis);

    class __declspec(novtable) BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
    };

    // HttpRequest<Callback<...>> (its own name is not in the symbol map)
    class __declspec(novtable) HttpRequestResendVerification : public BaseHttpRequest
    {
    public:
        HttpRequestResendVerification(int aeKind, const Session* apSession, const char* apUrl, int aiFlags,
            const ResendVerificationCallback& akCallback, bool abFlag)
        {
            FUN_14264c750(this, aeKind, apSession, apUrl, aiFlags, akCallback, abFlag);
        }
    };

    class CheckEmailRequest : public HttpRequestResendVerification
    {
    public:
        CheckEmailRequest(const Session* apSession, const char* apAccount,
            const ResendVerificationCallback& akCallback);
        virtual ~CheckEmailRequest();
    };

    CheckEmailRequest::CheckEmailRequest(const Session* apSession, const char* apAccount,
        const ResendVerificationCallback& akCallback) :
        HttpRequestResendVerification(1, apSession, FUN_14265e9f0(apAccount).c_str(), 0, akCallback, false)
    {
        FUN_14267e850(this);
    }
}
}   // namespace f4m_14265e700

// @f4 0x14265eef0
namespace f4m_14265eef0 {
// src: RTTI (??_7ResendVerificationRequest@bnet@@6B@; an HttpRequest<...> over BaseHttpRequest). Builds the request URL
// into a temporary, hands it to the HttpRequest base (request kind 1), then fills the request.

namespace bnet
{
    class Session;
    class ResendVerificationCallback;

    // bnet's free hook (set at startup).
    extern void (*DAT_1465a34c0)(void* apMemory);

    // Fixed-capacity string with heap overflow, as built by the query builders.
    class QueryString
    {
    public:
        ~QueryString()
        {
            if (m_pHeapBegin)
            {
                DAT_1465a34c0(m_pHeapBegin);
                m_pHeapBegin = 0;
                m_pHeapEnd = 0;
                m_pHeapCapacity = 0;
            }
        }

        const char* c_str() const { return m_pHeapCapacity == m_pHeapBegin ? m_acBuffer : m_pHeapBegin; }

        char*    m_pHeapBegin;     // 00
        char*    m_pHeapEnd;       // 08
        char*    m_pHeapCapacity;  // 10
        uint64_t m_uiLength;       // 18
        char     m_acBuffer[0xFB0];// 20
    };

    QueryString FUN_14265f1c0(const char* apAccount);

    class BaseHttpRequest;
    class HttpRequestResendVerification;
    void FUN_14260aed0(HttpRequestResendVerification* apThis, int aeKind, const Session* apSession, const char* apUrl,
        int aiFlags, const ResendVerificationCallback& akCallback, bool abFlag);
    void FUN_14267e850(BaseHttpRequest* apThis);

    class __declspec(novtable) BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
    };

    // HttpRequest<Callback<...>> (its own name is not in the symbol map)
    class __declspec(novtable) HttpRequestResendVerification : public BaseHttpRequest
    {
    public:
        HttpRequestResendVerification(int aeKind, const Session* apSession, const char* apUrl, int aiFlags,
            const ResendVerificationCallback& akCallback, bool abFlag)
        {
            FUN_14260aed0(this, aeKind, apSession, apUrl, aiFlags, akCallback, abFlag);
        }
    };

    class ResendVerificationRequest : public HttpRequestResendVerification
    {
    public:
        ResendVerificationRequest(const Session* apSession, const char* apAccount,
            const ResendVerificationCallback& akCallback);
        virtual ~ResendVerificationRequest();
    };

    ResendVerificationRequest::ResendVerificationRequest(const Session* apSession, const char* apAccount,
        const ResendVerificationCallback& akCallback) :
        HttpRequestResendVerification(1, apSession, FUN_14265f1c0(apAccount).c_str(), 0, akCallback, false)
    {
        FUN_14267e850(this);
    }
}
}   // namespace f4m_14265eef0
