// src/f4staging/f4blk_142630000_2_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142632090
namespace f4m_142632090 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_142632090 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_142632090() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_142632090 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_142632090() : ptr(0), len(0) {}
    ~NetStringBase_142632090() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_142632090 : NetStringBase_142632090 {
    wchar_t buf[48];

    NetString48_142632090(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_142632090() {}
};

NetString2000_142632090 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_142632090& name, const NetString2000_142632090& val);

struct HttpRequest_142632090 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_142632090::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_142632090(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_142632090

// @f4 0x142632170
namespace f4m_142632170 {
// The SDK's allocation and free hooks (StdAllocator calls through them).
extern void* (*DAT_1465a34b8)(size_t);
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

    size_t size() const { return m_uiSize; }
    bool UsesFixed() const { return m_pFirst == m_pLast; }
    T* Fixed() { return reinterpret_cast<T*>(m_acFixed); }
    const T* Fixed() const { return reinterpret_cast<const T*>(m_acFixed); }
    T& operator[](size_t auiIndex) { return !UsesFixed() ? m_pFirst[auiIndex] : Fixed()[auiIndex]; }
    const T& operator[](size_t auiIndex) const { return !UsesFixed() ? m_pFirst[auiIndex] : Fixed()[auiIndex]; }

    // Resizes to the count.
    void FUN_142632fa0(size_t auiCount);

    T* m_pFirst;        // 00
    T* m_pLast;         // 08
    T* m_pEnd;          // 10
    size_t m_uiSize;    // 18
    char m_acFixed[N * sizeof(T)];  // 20
};

// A string with a fixed buffer.
template <size_t Capacity>
class TextBuffer {
public:
    uint64_t m_uiUnused;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

}  // namespace _impl

// A view of a string in the reply.
struct StringRef {
    const char* pText;
    size_t uiLength;
};

typedef _impl::FixedVector<StringRef, 16, 1, _impl::StdAllocator<StringRef> > StringRefArray;

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Reads the named array of strings.
    __declspec(noalias) ErrorCode FUN_1426310c0(const char* apName, StringRefArray& arStrings) const;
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
class UniquePtrTemp_FUN_142630fe0 : public UniquePtr<T> {
public:
    __declspec(noalias) explicit UniquePtrTemp_FUN_142630fe0(T* apObject);
};

// The SDK's error codes.
enum BNetError : unsigned __int64 {
    BNET_OK = 0
};

}  // namespace bnet

typedef bnet::_impl::FixedVector<bnet::_impl::TextBuffer<0x30>, 16, 1, bnet::_impl::StdAllocator<bnet::_impl::TextBuffer<0x30> > > Unknown142632170Dlcs;

// A value that may be unset.
template <class T>
struct Unknown142632170Optional {
    Unknown142632170Optional& operator=(T&& arValue)
    {
        bSet = true;
        tValue = static_cast<T&&>(arValue);
        return *this;
    }

    bool bSet;
    T tValue;
};

// Where a request's reply goes: the parsed data and the result.
struct Unknown142632170Callback {
    char acHeader[0x10];
    Unknown142632170Optional<bnet::UniquePtr<Unknown142632170Dlcs> > kData;     // 10
    uint64_t uiResult;                                                              // 28
};

// What a request handler returns.


// A request's HTTP response.  src: f4decomp_symbols.json (ReqHandler_142632780::OnHttpError)
struct HttpResp_142632780 {
    // The HTTP-level error code.
    int FUN_142682670();
    // Whether the request failed.
    bool FUN_142682e30();
    // The parsed reply.
    const bnet::ElementNode* FUN_142682760();

    int iUnk00;
    int iStatus;    // 04
};

// A position in the names (an unchecked iterator).
struct Unknown142632170NameIter {
    explicit Unknown142632170NameIter(const bnet::StringRef* apName) : pName(apName) {}

    const bnet::StringRef* pName;
};

// Unescapes a reply string into a short text (UnescapeString, here given the name through its iterator).
__declspec(noalias) void FUN_142630f30(Unknown142632170NameIter aName, void* apText);

// The bnet result of an HTTP status.
uint64_t FUN_142679c70(int aiStatus, int aiError);
// The result of a finished request.
bnet::UniquePtr<bnet::BaseCallback> FUN_142631400(Unknown142632170Callback** appCallback);

// DAT_1430552e8 and its "not found" message.
extern const char DAT_1430552e8[];
extern const char DAT_143055300[];

// A request handler.  src: f4decomp_symbols.json (ReqHandler_142632780::OnHttpError)
class ReqHandler_142632780 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeResult(uint64_t auiResult);
    virtual void Unk28();
    virtual void SetError(const char* apMessage);

    void OnHttpError(HttpResp_142632780* apResp);

    // Handles the DLC reply.
    bnet::UniquePtr<bnet::BaseCallback> FUN_142632170(HttpResp_142632780* apResp);

    char acData[0x22640];
    Unknown142632170Callback* m_pCallback;      // 22648
};

// Handles the DLC reply: reports HTTP errors, unescapes the DLC names into a new list and hands it over.
// src: reasoned from the code (bnet SDK request handler)
bnet::UniquePtr<bnet::BaseCallback> ReqHandler_142632780::FUN_142632170(HttpResp_142632780* apResp)
{
    OnHttpError(apResp);
    int iStatus = apResp->iStatus;
    uint64_t uiResult = FUN_142679c70(iStatus, apResp->FUN_142682670());
    if (apResp->FUN_142682e30()) {
        return MakeResult(uiResult);
    }
    bnet::StringRefArray kNames;
    if (apResp->FUN_142682760()->FUN_1426310c0(DAT_1430552e8, kNames) != bnet::ElementNode::kOK) {
        SetError(DAT_143055300);
        return MakeResult(0x0002000000000005ull);
    }
    bnet::UniquePtrTemp_FUN_142630fe0<Unknown142632170Dlcs> spDlcs(
        new (DAT_1465a34b8(sizeof(Unknown142632170Dlcs))) Unknown142632170Dlcs);
    size_t uiCount = kNames.size();
    Unknown142632170Dlcs* pDlcs = spDlcs.m_pObject;
    pDlcs->FUN_142632fa0(uiCount);
    for (size_t i = 0; i < uiCount; ++i) {
        FUN_142630f30(Unknown142632170NameIter(&kNames[i]), &(*pDlcs)[i]);
    }
    m_pCallback->uiResult = uiResult;
    m_pCallback->kData = static_cast<bnet::UniquePtr<Unknown142632170Dlcs>&&>(spDlcs);
    return FUN_142631400(&m_pCallback);
}
}   // namespace f4m_142632170

// @f4 0x142632780
namespace f4m_142632780 {
struct FixedStr_142632780;
extern "C" void FUN_1425fc510(FixedStr_142632780* dst, const char* src, size_t len);

struct FixedStr_142632780 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_142632780& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_142632780 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_142632780 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_142632780 msg;
    FixedStr_142632780 detail;
};

struct ResultObj_142632780 {
    uint8_t pad[0x30];
    ErrorBlock_142632780 err;
};

struct HttpResp_142632780 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_142632780 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_142632780* result;

    void OnHttpError(HttpResp_142632780* resp);
};

extern "C" RawBody_142632780* FUN_142682790(HttpResp_142632780* resp, RawBody_142632780* out);
extern "C" void FUN_142608120(RawBody_142632780* body, FixedStr_142632780* out);
extern "C" uint32_t FUN_142682670(HttpResp_142632780* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_142632780::OnHttpError(HttpResp_142632780* resp) {
    RawBody_142632780 rawBody;
    RawBody_142632780* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_142632780 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_142632780 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_142632780* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_142632780* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_142632780* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_142632780*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_142632780*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_142632780
