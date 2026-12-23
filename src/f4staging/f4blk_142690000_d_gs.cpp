// src/f4staging/f4blk_142690000_d_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14269d010
namespace f4m_14269d010 {
struct CbBase_14269cf00;
unsigned long long FUN_14259b740(const char* s);
struct Container_1426995c0;

struct RequestArg { char pad0[0x30]; char a[0x40]; char b[1]; };
extern void (*DAT_1465a34c0)(void*);

// Small-string holder: points at its own inline buffer when the end marker matches the data pointer.
struct StrNode {
    const char* data;
    const char* reserved08;
    const char* inlineMarker;
    const char* reserved18;
    char inlineBuf[0x100];
    StrNode() {}
    const char* c_str() const { return inlineMarker == data ? inlineBuf : data; }
    ~StrNode()
    {
        if (data) {
            DAT_1465a34c0((void*)data);
            data = 0;
            reserved08 = 0;
            inlineMarker = 0;
        }
    }
};

struct FixedWString_1426287e0 {
    wchar_t* begin;
    wchar_t* reserved;
    wchar_t* end;
    unsigned long long length;
    wchar_t inlineBuf[4048];
    FixedWString_1426287e0() { begin = 0; end = 0; length = 0; inlineBuf[0] = 0; reserved = 0; }
    ~FixedWString_1426287e0() { if (begin) DAT_1465a34c0(begin); }
    void AssignChar_1426287e0(const char* s, unsigned long long n);
    const wchar_t* chars() const { return (unsigned long long)(end - begin) > 0 ? begin : inlineBuf; }
};

struct WideTemp : FixedWString_1426287e0 {
    explicit WideTemp(const char* s) { AssignChar_1426287e0(s, FUN_14259b740(s) + 1); }
};

struct SessionInfo {
    char pad0[0xea8];
    const char* tokenData;
    const char* tokenReserved;
    const char* tokenMarker;
    const char* tokenReserved2;
    char tokenInline[16];
};

namespace bnet {
class CdpKeyResult;
class HttpResponseInfo;
template <class T, class U> class Callback;
template <class T> class UniquePtr;
template <class T>
class HttpRequest {
public:
    HttpRequest(unsigned int type, const void* a, const void* b, unsigned int c, const CbBase_14269cf00& cb, bool d);
    virtual ~HttpRequest();
};
struct CdpKeyRequest : HttpRequest<Callback<UniquePtr<CdpKeyResult>, HttpResponseInfo> > {
    CdpKeyRequest(const void* url, SessionInfo* session, const struct RequestArg* src, unsigned int flags, const CbBase_14269cf00& cb);
    virtual ~CdpKeyRequest();
};
}

StrNode FUN_14269dd20(const void* a, const void* b);
void FUN_1426d6060(void* self, const void* a, unsigned int b);
void FUN_14260d230(FixedWString_1426287e0* s, const wchar_t* p, unsigned long long n);
void AppendKV_1426995c0(Container_1426995c0* c, const void* k, const void* v);
extern char DAT_1430670d8[];

inline void AppendValue(FixedWString_1426287e0& dst, const FixedWString_1426287e0& v)
{
    FUN_14260d230(&dst, v.chars(), v.length);
}

// src: RTTI (bnet::CdpKeyRequest vtable); constructor at 0x14269d010
bnet::CdpKeyRequest::CdpKeyRequest(const void* url, SessionInfo* session, const RequestArg* src, unsigned int flags, const CbBase_14269cf00& cb)
    : HttpRequest<Callback<UniquePtr<CdpKeyResult>, HttpResponseInfo> >(5, url, FUN_14269dd20(src->a, src->b).c_str(), 0, cb, false)
{
    FUN_1426d6060(this, url, flags);
    WideTemp header("Token ");
    const char* token = session->tokenData;
    if (session->tokenMarker == token) token = session->tokenInline;
    AppendValue(header, WideTemp(token));
    AppendKV_1426995c0((Container_1426995c0*)this, DAT_1430670d8, &header);
}
}   // namespace f4m_14269d010

// @f4 0x14269d520
namespace f4m_14269d520 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_14269d520 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_14269d520() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_14269d520 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_14269d520() : ptr(0), len(0) {}
    ~NetStringBase_14269d520() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_14269d520 : NetStringBase_14269d520 {
    wchar_t buf[48];

    NetString48_14269d520(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_14269d520() {}
};

NetString2000_14269d520 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_14269d520& name, const NetString2000_14269d520& val);

struct HttpRequest_14269d520 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_14269d520::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_14269d520(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_14269d520

// @f4 0x14269d600
namespace f4m_14269d600 {
// The SDK's free hook (StdAllocator::deallocate calls through it).
extern void (*DAT_1465a34c0)(void*);

namespace bnet {
namespace _impl {

template <class T> class StdAllocator;

// A vector with room for N elements inline; past that it moves into its heap vector.  src: bnet SDK (mangled names)
template <class T, int N, int A, class Allocator>
class FixedVector {
public:
    FixedVector() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_uiSize(0) {}
    ~FixedVector()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
        }
    }

    __forceinline bool UsesFixed() const { return m_pFirst == m_pLast; }
    __forceinline const T* Fixed() const { return reinterpret_cast<const T*>(m_acFixed); }
    __forceinline const T* begin() const { return UsesFixed() ? Fixed() : m_pFirst; }
    __forceinline const T* end() const { return !UsesFixed() ? m_pFirst + m_uiSize : Fixed() + m_uiSize; }

    T* m_pFirst;        // 00
    T* m_pLast;         // 08
    T* m_pEnd;          // 10
    size_t m_uiSize;    // 18
    char m_acFixed[N * sizeof(T)];  // 20
};

}  // namespace _impl

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    typedef _impl::FixedVector<unsigned int, 32, 1, _impl::StdAllocator<unsigned int> > UIntArray;

    // Reads the named array of numbers.
    __declspec(noalias) ErrorCode FUN_14269cb60(const char* apName, UIntArray& arValues) const;

    char acHeader[0x30];
    size_t m_uiChildCount;          // 30
    const ElementNode* m_pChildren; // 38
};

// Owns an object and the function that deletes it.  src: bnet SDK (mangled names: bnet::UniquePtr)
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    ~UniquePtr()
    {
        if (m_pDeleter) {
            m_pDeleter(m_pObject);
        }
    }

    UniquePtr& operator=(UniquePtr&& arOther)
    {
        Swap(arOther);
        arOther.reset();
        return *this;
    }

    void Swap(UniquePtr& arOther)
    {
        Deleter pDeleter = m_pDeleter;
        m_pDeleter = arOther.m_pDeleter;
        arOther.m_pDeleter = pDeleter;
        T* pObject = m_pObject;
        m_pObject = arOther.m_pObject;
        arOther.m_pObject = pObject;
    }

    void reset()
    {
        if (m_pDeleter) {
            m_pDeleter(m_pObject);
        }
        m_pObject = 0;
    }

    T* m_pObject;
    Deleter m_pDeleter;
};
class BaseCallback;

template <>
class UniquePtr<BaseCallback> {
public:
    void* m_pObject;
    void* m_pDeleter;

    ~UniquePtr();
};


// A unique pointer built by the SDK's out-of-line constructor.
template <class T>
class UniquePtrTemp_FUN_14269cac0 : public UniquePtr<T> {
public:
    __declspec(noalias) explicit UniquePtrTemp_FUN_14269cac0(T* apObject);
};

}  // namespace bnet

// A vector of bytes.  src: f4decomp_symbols.json (its _Reserve), std::vector<unsigned char, bnet::_impl::StdAllocator<unsigned char> >
class uchar_bnet_impl_StdAllocator_uchar_Vector {
public:
    bool _Inside(const unsigned char* apValue) const { return apValue < _Mylast && _Myfirst <= apValue; }

    void push_back(const unsigned char& arValue)
    {
        if (_Inside(&arValue)) {
            size_t uiIndex = &arValue - _Myfirst;
            if (_Mylast == _Myend) {
                _Reserve(1);
            }
            Construct(_Mylast, _Myfirst[uiIndex]);
            ++_Mylast;
        } else {
            if (_Mylast == _Myend) {
                _Reserve(1);
            }
            Construct(_Mylast, arValue);
            ++_Mylast;
        }
    }

    void _Reserve(size_t auiCount);

    static void Construct(unsigned char* apSlot, const unsigned char& arValue)
    {
        if (apSlot) {
            *apSlot = arValue;
        }
    }
    // Appends a byte (push_back, the out-of-line instance).
    __declspec(noalias) void FUN_14261eb30(const unsigned char& arValue);

    unsigned char* _Myfirst;
    unsigned char* _Mylast;
    unsigned char* _Myend;
};

// Bytes with room for 32 inline; past that they move into the heap vector.
struct Unknown14269d600Bytes {
    bool UsesFixed() const { return m_kVector._Myfirst == m_kVector._Mylast; }

    void push_back(const unsigned char& arValue)
    {
        if (!UsesFixed()) {
            m_kVector.push_back(arValue);
            m_uiSize = m_kVector._Mylast - m_kVector._Myfirst;
        } else {
            size_t uiCount = m_uiSize + 1;
            if (uiCount > 32) {
                FUN_14269db00(uiCount);
                m_kVector.push_back(arValue);
                m_uiSize = m_kVector._Mylast - m_kVector._Myfirst;
            } else {
                unsigned char* pSlot = m_acFixed + uiCount - 1;
                if (pSlot) {
                    *pSlot = arValue;
                }
                ++m_uiSize;
            }
        }
    }

    // push_back, where the heap move calls the vector's out-of-line push_back (as the game was compiled).
    void push_back_FUN_14261eb30(const unsigned char& arValue)
    {
        if (!UsesFixed()) {
            m_kVector.push_back(arValue);
            m_uiSize = m_kVector._Mylast - m_kVector._Myfirst;
        } else {
            size_t uiCount = m_uiSize + 1;
            if (uiCount > 32) {
                FUN_14269db00(uiCount);
                m_kVector.FUN_14261eb30(arValue);
                m_uiSize = m_kVector._Mylast - m_kVector._Myfirst;
            } else {
                unsigned char* pSlot = m_acFixed + uiCount - 1;
                if (pSlot) {
                    *pSlot = arValue;
                }
                ++m_uiSize;
            }
        }
    }

    // Moves the inline bytes into the heap vector, with room for the count.
    void FUN_14269db00(size_t auiCount);

    uchar_bnet_impl_StdAllocator_uchar_Vector m_kVector;    // 00
    size_t m_uiSize;                                        // 18
    unsigned char m_acFixed[0x20];                          // 20
};

// The extra info of a reply: two byte strings.
struct Unknown14269d600ExInfo {
    Unknown14269d600Bytes kInfoA;   // 00
    Unknown14269d600Bytes kInfoB;   // 40
};

// A new extra info (allocated and built out of line).
Unknown14269d600ExInfo* FUN_14269cdb0();

// A value that may be unset.
template <class T>
struct Unknown14269d600Optional {
    Unknown14269d600Optional& operator=(T&& arValue)
    {
        bSet = true;
        tValue = static_cast<T&&>(arValue);
        return *this;
    }

    bool bSet;
    T tValue;
};

// Where a request's reply goes: the parsed data and the result.
struct Unknown14269d600Callback {
    char acHeader[0x10];
    Unknown14269d600Optional<bnet::UniquePtr<Unknown14269d600ExInfo> > kData;   // 10
    uint64_t uiResult;                                                          // 28
};

// What a request handler returns.


// A request's HTTP response.  src: f4decomp_symbols.json (ReqHandler_14269df20::OnHttpError)
struct HttpResp_14269df20 {
    // The HTTP-level error code.
    int FUN_142682670();
    // Whether the request failed.
    bool FUN_142682e30();
    // The parsed reply.
    const bnet::ElementNode* FUN_142682760();

    int iUnk00;
    int iStatus;    // 04
};

// The bnet result of an HTTP status.  src: f4decomp_symbols.json
uint64_t HttpStatusToResult(int aiStatus, int aiError, int aiKind);
// The result of a finished request.
bnet::UniquePtr<bnet::BaseCallback> FUN_14269ce80(Unknown14269d600Callback** appCallback);

// The "not one element" message, "ex_info_A" and "ex_info_B" with their "not found" messages.
extern const char DAT_14306bba8[];
extern const char DAT_14306bbe8[];
extern const char DAT_14306bbf8[];
extern const char DAT_14306bc18[];
extern const char DAT_14306bc28[];

// A request handler.  src: f4decomp_symbols.json (ReqHandler_14269df20::OnHttpError)
class ReqHandler_14269df20 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeResult(uint64_t auiResult);
    virtual void Unk28();
    virtual void SetError(const char* apMessage);

    void OnHttpError(HttpResp_14269df20* apResp);

    // Handles the extra info reply.
    bnet::UniquePtr<bnet::BaseCallback> FUN_14269d600(HttpResp_14269df20* apResp);

    char acData[0x22640];
    Unknown14269d600Callback* m_pCallback;      // 22648
};

// Handles the extra info reply: reports HTTP errors, reads the two number arrays as bytes into a new extra info
// and hands it over.  src: reasoned from the code (bnet SDK request handler)
bnet::UniquePtr<bnet::BaseCallback> ReqHandler_14269df20::FUN_14269d600(HttpResp_14269df20* apResp)
{
    OnHttpError(apResp);
    int iStatus = apResp->iStatus;
    uint64_t uiResult = HttpStatusToResult(iStatus, apResp->FUN_142682670(), 2);
    if (apResp->FUN_142682e30()) {
        return MakeResult(uiResult);
    }
    if (apResp->FUN_142682760()->m_uiChildCount != 1) {
        SetError(DAT_14306bba8);
        return MakeResult(0x0017000000000004ull);
    }
    bnet::ElementNode::UIntArray kInfoA;
    if (apResp->FUN_142682760()->m_pChildren->FUN_14269cb60(DAT_14306bbe8, kInfoA) != bnet::ElementNode::kOK) {
        SetError(DAT_14306bbf8);
        return MakeResult(0x0002000000000005ull);
    }
    bnet::UniquePtrTemp_FUN_14269cac0<Unknown14269d600ExInfo> spInfo(FUN_14269cdb0());
    for (const unsigned int* pValue = kInfoA.begin(), * pEnd = kInfoA.end(); pValue != pEnd; ++pValue) {
        unsigned char cValue = static_cast<unsigned char>(*pValue);
        spInfo.m_pObject->kInfoA.push_back_FUN_14261eb30(cValue);
    }
    bnet::ElementNode::UIntArray kInfoB;
    if (apResp->FUN_142682760()->m_pChildren->FUN_14269cb60(DAT_14306bc18, kInfoB) != bnet::ElementNode::kOK) {
        SetError(DAT_14306bc28);
        return MakeResult(0x0002000000000005ull);
    }
    for (const unsigned int* pValue = kInfoB.begin(), * pEnd = kInfoB.end(); pValue != pEnd; ++pValue) {
        unsigned char cValue = static_cast<unsigned char>(*pValue);
        spInfo.m_pObject->kInfoB.push_back(cValue);
    }
    m_pCallback->uiResult = uiResult;
    m_pCallback->kData = static_cast<bnet::UniquePtr<Unknown14269d600ExInfo>&&>(spInfo);
    return FUN_14269ce80(&m_pCallback);
}
}   // namespace f4m_14269d600

// @f4 0x14269df20
namespace f4m_14269df20 {
struct FixedStr_14269df20;
extern "C" void FUN_1425fc510(FixedStr_14269df20* dst, const char* src, size_t len);

struct FixedStr_14269df20 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_14269df20& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_14269df20 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_14269df20 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_14269df20 msg;
    FixedStr_14269df20 detail;
};

struct ResultObj_14269df20 {
    uint8_t pad[0x30];
    ErrorBlock_14269df20 err;
};

struct HttpResp_14269df20 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_14269df20 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_14269df20* result;

    void OnHttpError(HttpResp_14269df20* resp);
};

extern "C" RawBody_14269df20* FUN_142682790(HttpResp_14269df20* resp, RawBody_14269df20* out);
extern "C" void FUN_142608120(RawBody_14269df20* body, FixedStr_14269df20* out);
extern "C" uint32_t FUN_142682670(HttpResp_14269df20* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_14269df20::OnHttpError(HttpResp_14269df20* resp) {
    RawBody_14269df20 rawBody;
    RawBody_14269df20* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_14269df20 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_14269df20 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_14269df20* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_14269df20* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_14269df20* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_14269df20*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_14269df20*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_14269df20
