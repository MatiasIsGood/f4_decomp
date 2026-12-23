// src/f4staging/f4blk_142620000_a_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14262a160
namespace f4m_14262a160 {
struct FixedStr_14262a160;
extern "C" void FUN_1425fc510(FixedStr_14262a160* dst, const char* src, size_t len);

struct FixedStr_14262a160 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_14262a160& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_14262a160 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_14262a160 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_14262a160 msg;
    FixedStr_14262a160 detail;
};

struct ResultObj_14262a160 {
    uint8_t pad[0x30];
    ErrorBlock_14262a160 err;
};

struct HttpResp_14262a160 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_14262a160 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_14262a160* result;

    void OnHttpError(HttpResp_14262a160* resp);
};

extern "C" RawBody_14262a160* FUN_142682790(HttpResp_14262a160* resp, RawBody_14262a160* out);
extern "C" void FUN_142608120(RawBody_14262a160* body, FixedStr_14262a160* out);
extern "C" uint32_t FUN_142682670(HttpResp_14262a160* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_14262a160::OnHttpError(HttpResp_14262a160* resp) {
    RawBody_14262a160 rawBody;
    RawBody_14262a160* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_14262a160 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_14262a160 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_14262a160* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_14262a160* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_14262a160* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_14262a160*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_14262a160*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_14262a160

// @f4 0x14262a5c0
namespace f4m_14262a5c0 {
struct CbBase_14262a4b0;
extern void (*DAT_1465a34c0)(void*);
namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class C, unsigned N, bool Expand, bool Terminate, class Allocator>
class FixedString {
public:
    char* first;
    char* last;
    char* end;
    size_t length;
    C local[N];
    const char* Data() const { return end == first ? local : first; }
    ~FixedString() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }
};
}
typedef _detail::FixedString<char, 1024, true, true, StdAllocator<char> > UgcPath;
} }
namespace bnet { _impl::UgcPath FUN_14262ae50(unsigned long long); }

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class UgcUploadDetails;
typedef UniquePtr<UgcUploadDetails> UgcUploadDetailsCallbackValue;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<UgcUploadDetailsCallbackValue,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_14262a4b0&, bool);
    virtual ~HttpRequest();
    void FUN_14267e800();
    void FUN_14267e8f0();
    void FUN_14267eca0(const void* options, bool enabled);
};
typedef HttpRequest<Callback<UgcUploadDetailsCallbackValue,HttpResponseInfo> > UgcUploadDetailsRequestBase;
class UgcContentUploadDetailsRequest : public UgcUploadDetailsRequestBase {
public:
    UgcContentUploadDetailsRequest(const void* options, const void* service, unsigned long long uploadId, const CbBase_14262a4b0& callback);
};

// src: bnet::UgcContentUploadDetailsRequest RTTI and the bound HTTP base constructor.
UgcContentUploadDetailsRequest::UgcContentUploadDetailsRequest(const void* options, const void* service, unsigned long long uploadId, const CbBase_14262a4b0& callback)
    : UgcUploadDetailsRequestBase(6, service, FUN_14262ae50(uploadId).Data(), 0, callback, false)
{
    FUN_14267e800();
    FUN_14267e8f0();
    FUN_14267eca0(options, true);
}
}
}   // namespace f4m_14262a5c0

// @f4 0x14262ab10
namespace f4m_14262ab10 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_14262ab10 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_14262ab10() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_14262ab10 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_14262ab10() : ptr(0), len(0) {}
    ~NetStringBase_14262ab10() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_14262ab10 : NetStringBase_14262ab10 {
    wchar_t buf[48];

    NetString48_14262ab10(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_14262ab10() {}
};

NetString2000_14262ab10 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_14262ab10& name, const NetString2000_14262ab10& val);

struct HttpRequest_14262ab10 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_14262ab10::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_14262ab10(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_14262ab10

// @f4 0x14262abf0
namespace f4m_14262abf0 {
struct BNetResponseData_14262abf0;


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

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_14262abf0;


struct BNetPayload_14262abf0 {
    uint8_t data[0x230];
};

struct BNetScopedData_14262abf0 {
    BNetPayload_14262abf0* ptr;
    void (*deleter)(void*);

    BNetScopedData_14262abf0(BNetPayload_14262abf0* p);
    ~BNetScopedData_14262abf0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_14262abf0 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData_14262abf0 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_14262abf0 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_14262abf0 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_14262abf0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_14262abf0* result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse_14262abf0(BNetHttpResponse_14262abf0* resp);
};

extern "C" {
extern void* (*DAT_1465a34b8)(size_t size);
void FUN_14262b030(BNetHandler_14262abf0* self, BNetHttpResponse_14262abf0* resp);
uint32_t FUN_142682670(BNetHttpResponse_14262abf0* resp);
uint64_t FUN_142679c70(uint32_t status, uint32_t sub);
bool FUN_142682e30(BNetHttpResponse_14262abf0* resp);
void* FUN_142682760(BNetHttpResponse_14262abf0* resp);
int FUN_14269fb10(void* json, const char* key, void** outNode);
BNetPayload_14262abf0* FUN_14262a6a0(BNetPayload_14262abf0* self);
__declspec(noalias) void FUN_14262a2f0(BNetScopedData_14262abf0* self, void* ptr) throw(...);
void FUN_1426af8c0(void* node, void* dst, uint64_t* errCode, BNetErrorBuf_14262abf0* errBuf);
void FUN_14262a450(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData_14262abf0** src) throw(...);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    FUN_14262a450(this, (BNetResponseData_14262abf0**)&other);
}


inline BNetScopedData_14262abf0::BNetScopedData_14262abf0(BNetPayload_14262abf0* p) {
    FUN_14262a2f0(this, p);
}



static inline BNetPayload_14262abf0* AllocPayload_14262abf0() {
    void* mem = DAT_1465a34b8(sizeof(BNetPayload_14262abf0));
    if (mem) {
        return FUN_14262a6a0(static_cast<BNetPayload_14262abf0*>(mem));
    }
    return 0;
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
bnet::UniquePtr<bnet::BaseCallback> BNetHandler_14262abf0::HandleResponse_14262abf0(BNetHttpResponse_14262abf0* resp) {
    FUN_14262b030(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = FUN_142682670(resp);
    uint64_t errCode = FUN_142679c70(status, sub);
    if (FUN_142682e30(resp)) {
        return this->MakeError(errCode);
    }

    void* node;
    if (FUN_14269fb10(FUN_142682760(resp), "platform.response", &node) != 0) {
        this->LogError("\"platform.response\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }

    uint64_t parseErr = 0;
    BNetErrorBuf_14262abf0 errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    BNetScopedData_14262abf0 holder(AllocPayload_14262abf0());
    BNetPayload_14262abf0* payload = holder.ptr;
    FUN_1426af8c0(node, payload, &parseErr, &errBuf);
    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }

    this->result->statusCode = errCode;
    BNetResponseData_14262abf0* res = this->result;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    BNetPayload_14262abf0* tmpPtr = res->data.ptr;
    res->data.ptr = payload;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    return *reinterpret_cast<bnet::UniquePtr<bnet::BaseCallback>*>(&this->result);
}
}   // namespace f4m_14262abf0

// @f4 0x14262ae50
namespace f4m_14262ae50 {
namespace bnet
{
    // bnet's free hook (set at startup).
    extern void (*DAT_1465a34c0)(void* apMemory);
}

// The pointers of a string's storage (a vector in the original).
struct TextStorage
{
    TextStorage() : first(0), last(0), limit(0) {}
    ~TextStorage()
    {
        if (first)
        {
            bnet::DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }
    void clear() { last = first; }

    char* first;
    char* last;
    char* limit;
};

// The length of a text.
size_t FUN_14259b740(const char* text);

// A number formatted as text: bnet::_impl::FixedString<128, 1, 1, StdAllocator<char>>.
class NumberText
{
public:
    NumberText() : m_length(0)
    {
        m_buffer[0] = 0;
        m_dynamicBuffer.clear();
    }
    // Formats into the string (printf style).
    NumberText& FUN_14262b1f0(const char* format, ...);

    const char* c_str() const
    {
        return m_dynamicBuffer.limit - m_dynamicBuffer.first != 0 ? m_dynamicBuffer.first : m_buffer;
    }
    uint64_t length() const { return m_length; }

private:
    TextStorage m_dynamicBuffer;
    uint64_t m_length;
    char m_buffer[128];
};

// bnet::_impl::FixedString<1024, 1, 1, StdAllocator<char>>, named after its destructor.
class FUN_1425bdb50
{
public:
    explicit FUN_1425bdb50(const char* text) : m_length(0)
    {
        m_buffer[0] = 0;
        m_dynamicBuffer.clear();
        FUN_1425bf9a0(text);
    }
    ~FUN_1425bdb50();

    void append(const char* prefix, const char* value, size_t count)
    {
        FUN_1425bfa10(prefix, FUN_14259b740(prefix));
        FUN_1425bfa10(value, count);
    }

private:
    // Append text, and append a number of characters.
    void FUN_1425bf9a0(const char* text);
    void FUN_1425bfa10(const char* text, uint64_t count);

    TextStorage m_dynamicBuffer;
    uint64_t m_length;
    char m_buffer[1024];
};
typedef FUN_1425bdb50 FixedString1024;

extern const char* DAT_1438b8158;

namespace bnet
{
class UgcContentUploadDetailsRequest
{
private:
    static FixedString1024 GetQuery(uint64_t uploadId);
};
}

// src: PDB 1.10.155 0x14262ae50
FixedString1024 bnet::UgcContentUploadDetailsRequest::GetQuery(uint64_t uploadId)
{
    FixedString1024 query(DAT_1438b8158);
    NumberText id;
    id.FUN_14262b1f0("%llu", uploadId);
    query.append("?upload_id=", id.c_str(), id.length());
    return query;
}
}   // namespace f4m_14262ae50
