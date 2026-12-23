// src/f4staging/f4blk_1426c0000_4_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1426c4310
namespace f4m_1426c4310 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_1426c4310 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_1426c4310() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_1426c4310 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_1426c4310() : ptr(0), len(0) {}
    ~NetStringBase_1426c4310() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_1426c4310 : NetStringBase_1426c4310 {
    wchar_t buf[48];

    NetString48_1426c4310(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_1426c4310() {}
};

NetString2000_1426c4310 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_1426c4310& name, const NetString2000_1426c4310& val);

struct HttpRequest_1426c4310 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_1426c4310::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_1426c4310(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_1426c4310

// @f4 0x1426c43f0
namespace f4m_1426c43f0 {
// The SDK's allocation and free hooks (StdAllocator calls through them).
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);

// Decoded token bytes.  src: f4decomp_symbols.json (FixedString_1426501b0 move constructor)
struct FixedString_1426501b0 {
    FixedString_1426501b0(FixedString_1426501b0&& arOther);
    ~FixedString_1426501b0() throw()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
            m_pFirst = 0;
            m_pLast = 0;
            m_pEnd = 0;
        }
    }

    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    uint64_t m_auiBuffer[0x450 / 8];
};

namespace bnet {

// A view of a string in the reply.
struct StringRef {
    StringRef() : pText(0), uiLength(0) {}

    // Decodes the token bytes.
    FixedString_1426501b0 FUN_142650140() const;

    const char* pText;
    size_t uiLength;
};

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Reads the named string child.
    ErrorCode FUN_1426a0030(const char* apName, StringRef* apValue) const;
    // Reads the named bool child.
    ErrorCode FUN_14269f780(const char* apName, bool* apValue) const;
};

// Owns an object and the function that deletes it.  src: bnet SDK (mangled names: bnet::UniquePtr)
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    ~UniquePtr() throw()
    {
        if (m_pDeleter) {
            m_pDeleter(m_pObject);
        }
    }

    T* m_pObject;
    Deleter m_pDeleter;
};

}  // namespace bnet

// A token and its kind.
struct Unknown1426c43f0Token {
    Unknown1426c43f0Token(FixedString_1426501b0&& arBytes, int aiKind) : kBytes(static_cast<FixedString_1426501b0&&>(arBytes)), iKind(aiKind) {}
    Unknown1426c43f0Token(Unknown1426c43f0Token&& arOther) : kBytes(static_cast<FixedString_1426501b0&&>(arOther.kBytes)), iKind(arOther.iKind) {}

    FixedString_1426501b0 kBytes;   // 000
    int iKind;                      // 470
};

// A token whose kind comes from an HTTP error code (the SDK's out-of-line constructor).
struct Unknown1426c43f0TokenTemp_FUN_142650350 : Unknown1426c43f0Token {
    Unknown1426c43f0TokenTemp_FUN_142650350(FixedString_1426501b0&& arBytes, int aiError);
};

// The reply's data: the token, its kind and whether the account was upgraded.
struct Unknown1426c43f0Reply : Unknown1426c43f0Token {
    Unknown1426c43f0Reply(Unknown1426c43f0Token&& arToken, const bool& abUpgraded)
        : Unknown1426c43f0Token(static_cast<Unknown1426c43f0Token&&>(arToken)), bUpgraded(abUpgraded) {}

    bool bUpgraded;     // 478
};

// Makes the reply's data on the SDK's heap.
__forceinline Unknown1426c43f0Reply* NewReply(Unknown1426c43f0Token&& arToken, const bool& abUpgraded)
{
    return new (DAT_1465a34b8(sizeof(Unknown1426c43f0Reply)))
        Unknown1426c43f0Reply(static_cast<Unknown1426c43f0Token&&>(arToken), abUpgraded);
}

// Hands the reply's data to its owner with the SDK's deleter.
bnet::UniquePtr<Unknown1426c43f0Reply> FUN_1426c3bf0(Unknown1426c43f0Reply* apReply);

// Where a request's reply goes.
struct Unknown1426c43f0Callback {
    // Stores the reply's data.
    void FUN_1426c3d30(bnet::UniquePtr<Unknown1426c43f0Reply>&& arReply);

    char acHeader[0x28];
    uint64_t uiResult;      // 28
};

// What a request handler returns.
struct Unknown1426c43f0Result {
    ~Unknown1426c43f0Result();

    void* pData;
};

// A request's HTTP response.  src: f4decomp_symbols.json (ReqHandler_1426c48e0::OnHttpError)
struct HttpResp_1426c48e0 {
    // The HTTP-level error code.
    int FUN_142682670();
    // Whether the request failed.
    bool FUN_142682e30();
    // The parsed reply.
    const bnet::ElementNode* FUN_142682760();

    int iUnk00;
    int iStatus;    // 04
};

// The bnet result of an HTTP status.
uint64_t FUN_142679c70(int aiStatus, int aiError);
// The result of a finished request.
Unknown1426c43f0Result FUN_1426c3db0(Unknown1426c43f0Callback** appCallback);

// "access_token", "upgraded" and their "not found" messages.
extern const char DAT_143059e50[];
extern const char DAT_143059e60[];
extern const char DAT_1430711a8[];
extern const char DAT_1430711b8[];

// A request handler.  src: f4decomp_symbols.json (ReqHandler_1426c48e0::OnHttpError)
class ReqHandler_1426c48e0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Unknown1426c43f0Result MakeResult(uint64_t auiResult);
    virtual void Unk28();
    virtual void SetError(const char* apMessage);

    void OnHttpError(HttpResp_1426c48e0* apResp);

    // Handles the upgrade reply.
    Unknown1426c43f0Result FUN_1426c43f0(HttpResp_1426c48e0* apResp);

    char acData[0x22640];
    Unknown1426c43f0Callback* m_pCallback;      // 22648
    char acData2[0x18];
    int m_iTokenKind;                           // 22668
};

// Handles the upgrade reply: reports HTTP errors, decodes the access token and hands it over with the upgraded flag.
// src: reasoned from the code (bnet SDK request handler)
Unknown1426c43f0Result ReqHandler_1426c48e0::FUN_1426c43f0(HttpResp_1426c48e0* apResp)
{
    OnHttpError(apResp);
    int iStatus = apResp->iStatus;
    uint64_t uiResult = FUN_142679c70(iStatus, apResp->FUN_142682670());
    if (apResp->FUN_142682e30()) {
        return MakeResult(uiResult);
    }
    bnet::StringRef kAccessToken;
    if (apResp->FUN_142682760()->FUN_1426a0030(DAT_143059e50, &kAccessToken) != bnet::ElementNode::kOK) {
        SetError(DAT_143059e60);
        return MakeResult(0x0002000000000005ull);
    }
    bool bUpgraded = false;
    if (apResp->FUN_142682760()->FUN_14269f780(DAT_1430711a8, &bUpgraded) != bnet::ElementNode::kOK) {
        SetError(DAT_1430711b8);
        return MakeResult(0x0002000000000005ull);
    }
    m_pCallback->uiResult = uiResult;
    if (bUpgraded) {
        Unknown1426c43f0Token kToken(kAccessToken.FUN_142650140(), m_iTokenKind);
        m_pCallback->FUN_1426c3d30(FUN_1426c3bf0(NewReply(static_cast<Unknown1426c43f0Token&&>(kToken), bUpgraded)));
    } else {
        Unknown1426c43f0TokenTemp_FUN_142650350 kToken(kAccessToken.FUN_142650140(), apResp->FUN_142682670());
        m_pCallback->FUN_1426c3d30(FUN_1426c3bf0(NewReply(static_cast<Unknown1426c43f0Token&&>(kToken), bUpgraded)));
    }
    return FUN_1426c3db0(&m_pCallback);
}
}   // namespace f4m_1426c43f0

// @f4 0x1426c48e0
namespace f4m_1426c48e0 {
struct FixedStr_1426c48e0;
extern "C" void FUN_1425fc510(FixedStr_1426c48e0* dst, const char* src, size_t len);

struct FixedStr_1426c48e0 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_1426c48e0& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_1426c48e0 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_1426c48e0 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_1426c48e0 msg;
    FixedStr_1426c48e0 detail;
};

struct ResultObj_1426c48e0 {
    uint8_t pad[0x30];
    ErrorBlock_1426c48e0 err;
};

struct HttpResp_1426c48e0 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_1426c48e0 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_1426c48e0* result;

    void OnHttpError(HttpResp_1426c48e0* resp);
};

extern "C" RawBody_1426c48e0* FUN_142682790(HttpResp_1426c48e0* resp, RawBody_1426c48e0* out);
extern "C" void FUN_142608120(RawBody_1426c48e0* body, FixedStr_1426c48e0* out);
extern "C" uint32_t FUN_142682670(HttpResp_1426c48e0* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_1426c48e0::OnHttpError(HttpResp_1426c48e0* resp) {
    RawBody_1426c48e0 rawBody;
    RawBody_1426c48e0* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_1426c48e0 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_1426c48e0 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_1426c48e0* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_1426c48e0* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_1426c48e0* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_1426c48e0*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_1426c48e0*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_1426c48e0

// @f4 0x1426c4a60
namespace f4m_1426c4a60 {
// Base service URL the unlink-account path is built on.
extern const char* DAT_1438bc890;
// vftable of bnet::AccountUnlinkingRequest.
extern const unsigned char DAT_1430713c8[];
// Releases a string's heap buffer.
extern void (*DAT_1465a34c0)(void*);
extern const char DAT_1430501f8[];  // "application/json"

struct GlobalInfo;

enum AuthScheme
{
};

enum Platform
{
};

// Dynamic buffer of a bnet fixed string: three pointers, released through the allocator hook.
struct CharBuffer
{
    char* m_begin;
    char* m_end;
    char* m_capacityEnd;

    __int64 capacity() const { return m_capacityEnd - m_begin; }

    ~CharBuffer()
    {
        if (m_begin)
        {
            DAT_1465a34c0(m_begin);
            m_begin = 0;
            m_end = 0;
            m_capacityEnd = 0;
        }
    }
};

// bnet fixed string with 4000 characters of inline storage.
struct FixedString4000
{
    CharBuffer m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[4000];

    char* c_str() { return m_dynamicBuffer.capacity() == 0 ? m_buffer : m_dynamicBuffer.m_begin; }
};

struct Url
{
    FixedString4000 m_url;
    bool m_queryStarted;
    char m_querySeparator;

    char* c_str() { return m_url.c_str(); }
};

// bnet::AccountUtil::GenerateUnlinkAccountUrl  // src: PDB 1.10.155
Url FUN_1426bc770(const char* baseUrl, AuthScheme& scheme);

// The callback base the request keeps (its real name is not in the published symbols).
struct CbBase_142625850
{
    void* m_vptr;
};

namespace bnet_std
{
struct void_t;
}

namespace bnet
{
class HttpResponseInfo;

template <class TResult, class TInfo>
class Callback;

// bnet::HttpRequest<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>>  // src: PDB 1.10.155
template <class TCallback>
class HttpRequest
{
public:
    HttpRequest(unsigned int auiServer, const void* apInfo, const void* apUrl, unsigned int auiMethod, const CbBase_142625850& arCallback,
                bool abFlag);
    ~HttpRequest();

    const unsigned char* m_vptr;
};
}  // namespace bnet
// bnet::BaseHttpRequest members.  // src: PDB 1.10.155
void FUN_14267e850(void* self);
void FUN_14267e8d0(void* self, const char* contentType);
void FUN_14267e8f0(void* self);
void FUN_14267e9b0(void* self);
void FUN_14267eda0(void* self, const char* token, bool flag);

namespace bnet
{
class AccountUnlinkingRequest : public HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >
{
public:
    AccountUnlinkingRequest(GlobalInfo& info, char* token, AuthScheme scheme, Platform platform, const CbBase_142625850& callback);
};
}  // namespace bnet

// src: PDB 1.10.155 (bnet::AccountUnlinkingRequest::AccountUnlinkingRequest; vftable and RTTI in the symbol map)
// Builds the unlink-account request: the URL from the base service URL, then a JSON body, the token and the headers.
bnet::AccountUnlinkingRequest::AccountUnlinkingRequest(GlobalInfo& info, char* token, AuthScheme scheme, Platform platform,
                                                       const CbBase_142625850& callback)
    : HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >(1, &info, FUN_1426bc770(DAT_1438bc890, scheme).c_str(), 3, callback, false)
{
    m_vptr = DAT_1430713c8;
    FUN_14267e850(this);
    FUN_14267e8f0(this);
    FUN_14267e8d0(this, DAT_1430501f8);
    FUN_14267eda0(this, token, true);
    FUN_14267e9b0(this);
}
}   // namespace f4m_1426c4a60
