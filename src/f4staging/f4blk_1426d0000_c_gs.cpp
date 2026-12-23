// src/f4staging/f4blk_1426d0000_c_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>
#include <new>
#include <type_traits>
#include <emmintrin.h>

// @f4 0x1426dc6f0
namespace f4m_1426dc6f0 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_1426dc6f0 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_1426dc6f0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_1426dc6f0 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_1426dc6f0() : ptr(0), len(0) {}
    ~NetStringBase_1426dc6f0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_1426dc6f0 : NetStringBase_1426dc6f0 {
    wchar_t buf[48];

    NetString48_1426dc6f0(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_1426dc6f0() {}
};

NetString2000_1426dc6f0 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_1426dc6f0& name, const NetString2000_1426dc6f0& val);

struct HttpRequest_1426dc6f0 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_1426dc6f0::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_1426dc6f0(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_1426dc6f0

// @f4 0x1426dc7d0
namespace f4m_1426dc7d0 {
// src: reasoned names from the HTTP response and token lookup.
struct HttpResp_1426dcad0
{
    int transportStatus;
    int statusCode;
};

struct JsonObject;

extern void* (*DAT_1465a34b8)(size_t);
extern const char DAT_143059e48[];
extern const char DAT_143078d88[];
extern void (*DAT_1465a34c0)(void*);

// src: reasoned name for the string constructed from the authentication token.
struct FixedString_1426dc1d0
{
    struct Storage
    {
        char* heapBuffer;
        size_t length;
        size_t capacity;
    };

    Storage storage;
    char inlineBuffer[1808];

    FixedString_1426dc1d0(FixedString_1426dc1d0&& other);
    FixedString_1426dc1d0(struct TokenText&& other);

    ~FixedString_1426dc1d0() throw()
    {
        if (storage.heapBuffer)
        {
            DAT_1465a34c0(storage.heapBuffer);
            *reinterpret_cast<__m128i*>(&storage) = _mm_setzero_si128();
            storage.capacity = 0;
        }
    }

};

// The token as it is read, before it is kept.
struct TokenText
{
    struct Storage
    {
        char* heapBuffer;
        size_t length;
        size_t capacity;
    };

    Storage storage;
    char inlineBuffer[1808];


    ~TokenText() throw()
    {
        if (storage.heapBuffer)
        {
            DAT_1465a34c0(storage.heapBuffer);
            *reinterpret_cast<__m128i*>(&storage) = _mm_setzero_si128();
            storage.capacity = 0;
        }
    }

};

// src: reasoned name for the heap-owned copy of the parsed token.
struct HeapToken : FixedString_1426dc1d0
{
    explicit HeapToken(FixedString_1426dc1d0&& text) :
        FixedString_1426dc1d0(std::move(text))
    {}

};

struct JsonToken
{
    const char* value;
    size_t length;

    TokenText FUN_1426dc160();
};

uint64_t HttpStatusToResult(int statusCode, int serviceError, int responseKind); // src: reasoned name in the symbol map
int FUN_142682670(HttpResp_1426dcad0* response);
JsonObject* FUN_142682760(HttpResp_1426dcad0* response);
bool FUN_142682e30(HttpResp_1426dcad0* response);
int FUN_1426a0030(JsonObject* json, const char* key, JsonToken* token);

// src: reasoned names from the transfer of the token and its deleter.
struct OwnedToken
{
    FixedString_1426dc1d0* token;
    void (*deleter)(FixedString_1426dc1d0*);

    ~OwnedToken()
    {
        if (deleter)
            deleter(token);
    }

    __forceinline void Replace(OwnedToken&& other)
    {
        auto oldDeleter = deleter;
        deleter = other.deleter;
        other.deleter = oldDeleter;

        auto oldToken = token;
        token = other.token;
        other.token = oldToken;
        if (other.deleter)
            other.deleter(other.token);
        other.token = nullptr;
    }
};

OwnedToken FUN_1426dbdf0(FixedString_1426dc1d0* token);

namespace bnet
{
    struct CdpAuthenticationResult
    {
        void* resultVtable;
        void* context;
        bool hasToken;
        OwnedToken token;
        uint64_t status;
    };

    struct CdpAuthenticationOutput_FUN_1426dbf90
    {
        CdpAuthenticationResult* result;
        void (*deleter)(CdpAuthenticationResult*);
        explicit CdpAuthenticationOutput_FUN_1426dbf90(CdpAuthenticationResult*& result);
        ~CdpAuthenticationOutput_FUN_1426dbf90();
    };

    // src: RTTI
    class CdpAuthenticationRequest
    {
    public:
        virtual ~CdpAuthenticationRequest();
        virtual void Begin();
        virtual void Cancel();
        virtual CdpAuthenticationOutput_FUN_1426dbf90 FUN_1426dc7d0(HttpResp_1426dcad0* response);
        virtual CdpAuthenticationOutput_FUN_1426dbf90 CompleteWithError(uint64_t status);
        virtual void Complete();
        virtual void LogError(const char* message);

        void FUN_1426dcad0(HttpResp_1426dcad0* response);
        __forceinline void SetToken(OwnedToken&& replacement)
        {
            CdpAuthenticationResult* completed = result;
            completed->hasToken = true;
            completed->token.Replace(std::move(replacement));
        }

        // src: RTTI for the HTTP request base and the offset of the result.
        std::aligned_storage<0x22640, __alignof(void*)>::type httpRequestState;
        CdpAuthenticationResult* result;
    };
}

// src: reasoned response handler for the authentication token.
bnet::CdpAuthenticationOutput_FUN_1426dbf90 bnet::CdpAuthenticationRequest::FUN_1426dc7d0(HttpResp_1426dcad0* response)
{
    FUN_1426dcad0(response);

    const int statusCode = response->statusCode;
    const uint64_t status = HttpStatusToResult(statusCode, FUN_142682670(response), 1);

    if (FUN_142682e30(response))
    {
        return CompleteWithError(status);
    }

    JsonToken token;
    token.value = nullptr;
    token.length = 0;
    if (FUN_1426a0030(FUN_142682760(response), DAT_143059e48, &token) != 0)
    {
        LogError(DAT_143078d88);
        return CompleteWithError(0x2000000000005ULL);
    }

    FixedString_1426dc1d0 tokenText(std::move(token.FUN_1426dc160()));
    result->status = status;
    void* allocation = DAT_1465a34b8(sizeof(HeapToken));
    SetToken(FUN_1426dbdf0(new (allocation) HeapToken(std::move(tokenText))));
    return CdpAuthenticationOutput_FUN_1426dbf90(result);
}
}   // namespace f4m_1426dc7d0

// @f4 0x1426dcad0
namespace f4m_1426dcad0 {
struct FixedStr_1426dcad0;
extern "C" void FUN_1425fc510(FixedStr_1426dcad0* dst, const char* src, size_t len);

struct FixedStr_1426dcad0 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_1426dcad0& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_1426dcad0 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_1426dcad0 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_1426dcad0 msg;
    FixedStr_1426dcad0 detail;
};

struct ResultObj_1426dcad0 {
    uint8_t pad[0x30];
    ErrorBlock_1426dcad0 err;
};

struct HttpResp_1426dcad0 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_1426dcad0 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_1426dcad0* result;

    void OnHttpError(HttpResp_1426dcad0* resp);
};

extern "C" RawBody_1426dcad0* FUN_142682790(HttpResp_1426dcad0* resp, RawBody_1426dcad0* out);
extern "C" void FUN_142608120(RawBody_1426dcad0* body, FixedStr_1426dcad0* out);
extern "C" uint32_t FUN_142682670(HttpResp_1426dcad0* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_1426dcad0::OnHttpError(HttpResp_1426dcad0* resp) {
    RawBody_1426dcad0 rawBody;
    RawBody_1426dcad0* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_1426dcad0 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_1426dcad0 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_1426dcad0* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_1426dcad0* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_1426dcad0* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_1426dcad0*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_1426dcad0*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_1426dcad0
