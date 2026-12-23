// src/f4staging/f4blk_1426c0000_2_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1426c20b0
namespace f4m_1426c20b0 {
struct BNetResponseData_1426c20b0;
struct BNetErrorBuf_1426c20b0;

namespace bnet {
class BaseCallback;
template <class T>
class UniquePtr {
public:
    T* ptr;
    void* pad;
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();
};
}

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_1426c20b0;

struct BNetScopedData_1426c20b0 {
    void* ptr;
    void (*deleter)(void*);

    ~BNetScopedData_1426c20b0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_1426c20b0 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData_1426c20b0 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_1426c20b0 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_1426c20b0 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_1426c20b0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual BNetResultPtr_1426c20b0 MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_1426c20b0* result;

    BNetResultPtr_1426c20b0 HandleResponse_1426c20b0(BNetHttpResponse_1426c20b0* resp);
};

extern "C" {
void FUN_1426c23b0(BNetHandler_1426c20b0* self, BNetHttpResponse_1426c20b0* resp);
uint32_t FUN_142682670(BNetHttpResponse_1426c20b0* resp);
uint64_t FUN_142679c70(uint32_t status, uint32_t sub);
bool FUN_142682e30(BNetHttpResponse_1426c20b0* resp);
void* FUN_142682760(BNetHttpResponse_1426c20b0* resp);
void FUN_1426c1a20(void* out, void** src) throw(...);
}

extern BNetScopedData_1426c20b0 FUN_1426c6340(void* json, uint32_t sub, uint64_t* errCode, BNetErrorBuf_1426c20b0* errBuf) throw(...);

template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    FUN_1426c1a20(this, (void**)&other);
}

// Parses a BNet JSON response payload, stores it in the result holder, and logs any parse error.
// src: reasoned name
BNetResultPtr_1426c20b0 BNetHandler_1426c20b0::HandleResponse_1426c20b0(BNetHttpResponse_1426c20b0* resp) {
    FUN_1426c23b0(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = FUN_142682670(resp);
    uint64_t errCode = FUN_142679c70(status, sub);
    if (FUN_142682e30(resp)) {
        return this->MakeError(errCode);
    }

    uint64_t parseErr = 0;
    BNetErrorBuf_1426c20b0 errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    uint32_t sub2 = FUN_142682670(resp);
    BNetScopedData_1426c20b0 holder = FUN_1426c6340(FUN_142682760(resp), sub2, &parseErr, &errBuf);

    this->result->statusCode = errCode;
    BNetResponseData_1426c20b0* res = this->result;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    void* tmpPtr = res->data.ptr;
    res->data.ptr = holder.ptr;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;

    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }
    return *reinterpret_cast<BNetResultPtr_1426c20b0*>(&this->result);
}
}   // namespace f4m_1426c20b0

// @f4 0x1426c23b0
namespace f4m_1426c23b0 {
struct FixedStr_1426c23b0;
extern "C" void FUN_1425fc510(FixedStr_1426c23b0* dst, const char* src, size_t len);

struct FixedStr_1426c23b0 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_1426c23b0& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_1426c23b0 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_1426c23b0 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_1426c23b0 msg;
    FixedStr_1426c23b0 detail;
};

struct ResultObj_1426c23b0 {
    uint8_t pad[0x30];
    ErrorBlock_1426c23b0 err;
};

struct HttpResp_1426c23b0 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_1426c23b0 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_1426c23b0* result;

    void OnHttpError(HttpResp_1426c23b0* resp);
};

extern "C" RawBody_1426c23b0* FUN_142682790(HttpResp_1426c23b0* resp, RawBody_1426c23b0* out);
extern "C" void FUN_142608120(RawBody_1426c23b0* body, FixedStr_1426c23b0* out);
extern "C" uint32_t FUN_142682670(HttpResp_1426c23b0* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_1426c23b0::OnHttpError(HttpResp_1426c23b0* resp) {
    RawBody_1426c23b0 rawBody;
    RawBody_1426c23b0* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_1426c23b0 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_1426c23b0 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_1426c23b0* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_1426c23b0* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_1426c23b0* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_1426c23b0*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_1426c23b0*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_1426c23b0

// @f4 0x1426c2910
namespace f4m_1426c2910 {
struct CbBase_1426d9e70 {
    uint64_t unk00;
};

class JsonWriter {
public:
    void BeginObject();
    void EndObject();
};

int RemapCodes8And11(int code);
void BnetFetchById(void* writer, unsigned int id);

extern void (*DAT_1465a34c0)(const char*);
extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern char DAT_1430383c0[];

struct BnetString_1426c2910 {
    const char* data;
    uint64_t unk08;
    const char* marker;
    uint64_t length;
    char inlineData[0x10];

    const char* c_str() const {
        const char* v = data;
        if (marker == v) {
            return inlineData;
        }
        return v;
    }
};

struct BnetFixedString_1426c2910 {
    const char* data;
    uint64_t unk08;
    const char* marker;
    uint64_t length;
    char inlineData[0x710];

    ~BnetFixedString_1426c2910() {
        const char* p = data;
        if (p != 0) {
            DAT_1465a34c0(p);
        }
    }

    const char* c_str() const {
        const char* v = data;
        if (marker == v) {
            return inlineData;
        }
        return v;
    }
};

struct BnetIdVector_1426c2910 {
    const uint32_t* data;
    const uint32_t* marker;
    uint64_t unk10;
    uint64_t count;
    uint32_t inlineData[0x10];

    const uint32_t* begin() const {
        if (data != marker) {
            return data;
        }
        return inlineData;
    }

    const uint32_t* end() const {
        if (data != marker) {
            return data + count;
        }
        return inlineData + count;
    }
};

struct BnetQuickCreateData {
    BnetString_1426c2910 emailAddress;
    uint8_t unk30[0x50];
    uint32_t country;
    uint32_t language;
    bool newsOffersOptIn;
    bool coppaCompliant;
    uint8_t unk8a[6];
    BnetString_1426c2910 username;
    uint8_t unkc0[0x30];
    BnetIdVector_1426c2910 legalDocumentIds;
    bool verifyEmailFirst;
};

struct BnetClient_1426c2910 {
    uint8_t unk00[0x1f8];
    char clientId[0x40];
};

void FUN_142606a30(void* writer, const char* key, const char* value);
const char* FUN_1425abaa0(uint32_t code);
const char* FUN_1425acaf0(int code);
void FUN_14262b530(void* writer, const char* key, bool value);
BnetClient_1426c2910* FUN_14264bc40(const void* client);
void FUN_142675770(void* writer, const char* key);
void FUN_142675a40(void* writer);
void FUN_142675300(void* writer, const char* key);
BnetFixedString_1426c2910 FUN_142675140(bool value);
size_t FUN_14259b740(const char* str);
void FUN_1426072c0(void* writer, const char* value, size_t length);
void FUN_142676060(void* writer);
void FUN_14267e760(void* self);
void FUN_14267e7b0(void* self);

namespace bnet {

enum LoggerSeverity {
    LS_Error = 4
};

class BdkMemoryLogT {};

class Logger {
public:
    template <class Tag>
    static void Log(LoggerSeverity sev, const char* fmt, ...);
};

} // namespace bnet

__forceinline void WriteFixedStr(JsonWriter* w, const BnetFixedString_1426c2910& s) {
    const char* text = s.c_str();
    if (text == 0) {
        if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::LS_Error, DAT_1430383c0, "Appending FixedString with nullptr");
        }
    } else {
        FUN_1426072c0(w, text, FUN_14259b740(text));
    }
}

namespace bnet {

namespace _impl {
class JsonBuilder {
public:
    void AddSeparator();
};
}

class SessionTokenRequest {
public:
    SessionTokenRequest(const void* client, const void* url, const CbBase_1426d9e70& cb);
    virtual ~SessionTokenRequest();
};

class SessionQuickCreateRequest : public SessionTokenRequest {
public:
    SessionQuickCreateRequest(
        const void* client,
        const BnetQuickCreateData* data,
        const void* unused,
        const CbBase_1426d9e70& cb);

    uint8_t unk08[0x215d0];
    JsonWriter writer;
};

} // namespace bnet

bnet::SessionQuickCreateRequest::SessionQuickCreateRequest(
    const void* client,
    const BnetQuickCreateData* data,
    const void* unused,
    const CbBase_1426d9e70& cb)
    : SessionTokenRequest(client, "/create-quick-account", cb)
{
    (void)unused;
    FUN_14267e760(this);
    FUN_14267e7b0(this);

    JsonWriter* w = &writer;
    w->BeginObject();

    FUN_142606a30(w, "email_address", data->emailAddress.c_str());
    FUN_142606a30(w, "country", FUN_1425abaa0(data->country));
    FUN_142606a30(w, "language", FUN_1425acaf0(RemapCodes8And11(static_cast<int>(data->language))));
    FUN_14262b530(w, "coppa_compliant", data->coppaCompliant);
    FUN_14262b530(w, "news_offers_opt_in", data->newsOffersOptIn);

    if (FUN_14264bc40(client)->clientId[0] != 0) {
        FUN_142606a30(w, "client_id", FUN_14264bc40(client)->clientId);
    }

    if (data->username.length > 0) {
        FUN_142606a30(w, "username", data->username.c_str());
    }

    if (data->legalDocumentIds.count != 0) {
        FUN_142675770(w, "legal_document_ids");
        const uint32_t* it = data->legalDocumentIds.begin();
        const uint32_t* end = data->legalDocumentIds.end();
        while (it != end) {
            BnetFetchById(w, *it);
            ++it;
        }
        FUN_142675a40(w);
    }

    bool verifyFirst = data->verifyEmailFirst;
    reinterpret_cast<bnet::_impl::JsonBuilder*>(w)->AddSeparator();
    FUN_142675300(w, "verify_email_first");
    WriteFixedStr(w, FUN_142675140(verifyFirst));
    FUN_142676060(w);
}
}   // namespace f4m_1426c2910

// @f4 0x1426c2f50
namespace f4m_1426c2f50 {
extern void (*DAT_1465a34c0)(void* apMemory);   // memory free hook

int RemapCodes8And11(int aiCode);
const char* FUN_1425acaf0(int aiLanguage);      // language code to text
int FUN_14264bbd0(void* apSession);             // session language code
bool FUN_14264bd20(void* apSession);            // session has a format
const char* FUN_14264bb50(void* apSession);     // session format text

// bnet fixed string with 4000 inline characters (layout like std::vector<char> + size + storage).
struct DynFixedString_142684670
{
    char* pFirst;
    char* pLast;
    char* pEnd;
    uint64_t uiSize;
    char aStorage[4000];   // inline text, used while no heap block is held

    ~DynFixedString_142684670()
    {
        if (pFirst)
        {
            DAT_1465a34c0(pFirst);
            pFirst = 0;
            pLast = 0;
            pEnd = 0;
        }
    }

    const char* c_str() const { return pEnd != pFirst ? pFirst : aStorage; }
};

namespace bnet
{
    // Request description returned by MakeRequestWithPathSegment: the url text first
    // (Append caps the inline text at 3999 characters), then values the constructor sets.
    class Request
    {
    public:
        DynFixedString_142684670 kUrl;
        bool bUnknownFC0;        // meaning unknown (the constructor clears it)
        char cUnknownFC1;        // meaning unknown (the constructor sets ';')
        uint64_t uiUnknownFC8;   // meaning unknown

        const char* c_str() const { return kUrl.c_str(); }
    };

    Request MakeRequestWithPathSegment(const char* apPath, const char* apSegment);

    class BeamAuthResult;
    class HttpResponseInfo;
    template<class T> class UniquePtr;
    template<class Status, class Info> class Callback;

    // Field names are inferred from construction, append and destruction.
    template<class T, size_t N> struct FixedStorage
    {
        T* first;
        T* last;
        T* limit;
        size_t length;
        T local[N];   // inline elements used until the container grows
    };

    template<class T> struct OptionalValue
    {
        T value;
        bool present;
    };

    struct HttpHeader
    {
        FixedStorage<wchar_t, 48> name;
        FixedStorage<wchar_t, 4048> value;
    };

    // Layout as in the other bnet request functions.
    class BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();

        OptionalValue<unsigned> service;
        OptionalValue<FixedStorage<char, 128> > host;
        uint16_t port;
        OptionalValue<FixedStorage<char, 128> > uiUnknownC0;   // meaning unknown
        void* connectionProvider;
        uint64_t uiUnknown170;   // meaning unknown
        void* session;
        void* connection;
        bool secure;
        uint64_t connectionResult;
        unsigned uiUnknown198;   // meaning unknown
        FixedStorage<wchar_t, 2000> url;
        FixedStorage<const wchar_t*, 3> acceptedTypes;
        FixedStorage<HttpHeader, 16> headers;
        bool uiUnknown215B8;   // meaning unknown
        const void* context;
        bool uiUnknown215C8;   // meaning unknown
        bool uiUnknown215C9;   // meaning unknown
        int64_t deadline;
    };

    typedef FixedStorage<char, 4096> JsonText;

    template<class C> class HttpRequest : public BaseHttpRequest
    {
    public:
        JsonText json;   // request body, written by the JSON helpers
    };

    // Base named by RTTI: HttpRequest<Callback<UniquePtr<BeamAuthResult>, HttpResponseInfo> >.
    class BeamAuthenticationRequest : public HttpRequest<Callback<UniquePtr<BeamAuthResult>, HttpResponseInfo> >
    {
    public:
        BeamAuthenticationRequest(void* apSession, void* apUrl, void* apCallback);
        virtual ~BeamAuthenticationRequest();
    };
}

void FUN_142675f20(bnet::JsonText* apJson);                                          // open object
void FUN_142606a30(bnet::JsonText* apJson, const char* apKey, const char* apValue);  // write string member
void FUN_142676060(bnet::JsonText* apJson);                                          // close object

extern const char* DAT_1438bc618;   // url path of the user credentials login
void FUN_14267e9b0(bnet::BeamAuthenticationRequest* apRequest);   // add the platform header

namespace bnet
{
    class BeamUserCredentialsAuthenticationRequest : public BeamAuthenticationRequest
    {
    public:
        BeamUserCredentialsAuthenticationRequest(void* apSession, const char* apUserName, const char* apPassword,
                                                 int aiUnknown, void* apCallback);
        virtual ~BeamUserCredentialsAuthenticationRequest();
    };

    // src: RTTI BeamUserCredentialsAuthenticationRequest@bnet (vtable set in this constructor).
    // aiUnknown: the callers pass a 32-bit value; this constructor does not use it.
    BeamUserCredentialsAuthenticationRequest::BeamUserCredentialsAuthenticationRequest(
        void* apSession, const char* apUserName, const char* apPassword, int aiUnknown, void* apCallback)
        : BeamAuthenticationRequest(apSession, (void*)MakeRequestWithPathSegment(DAT_1438bc618, apUserName).c_str(),
                                    apCallback)
    {
        FUN_14267e9b0(this);
        FUN_142675f20(&json);
        FUN_142606a30(&json, "password", apPassword);
        FUN_142606a30(&json, "language", FUN_1425acaf0(RemapCodes8And11(FUN_14264bbd0(apSession))));
        if (FUN_14264bd20(apSession))
            FUN_142606a30(&json, "format", FUN_14264bb50(apSession));
        FUN_142676060(&json);
    }
}
}   // namespace f4m_1426c2f50
