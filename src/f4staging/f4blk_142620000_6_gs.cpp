// src/f4staging/f4blk_142620000_6_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1426260d0
namespace f4m_1426260d0 {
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
    const T* begin() const { return !UsesFixed() ? m_pFirst : Fixed(); }
    const T* end() const { return !UsesFixed() ? m_pFirst + m_uiSize : Fixed() + m_uiSize; }
    __forceinline T& back() { return !UsesFixed() ? m_pFirst[m_uiSize - 1] : Fixed()[m_uiSize - 1]; }

    // Appends a copy.
    void FUN_142627400(const T& arValue);

    T* m_pFirst;        // 00
    T* m_pLast;         // 08
    T* m_pEnd;          // 10
    size_t m_uiSize;    // 18
    char m_acFixed[N * sizeof(T)];  // 20
};

// A string with inline room; longer text goes to the heap part.  src: bnet SDK (mangled names)
template <size_t Capacity>
class HeapString {
public:
    HeapString() : m_pFirst(0), m_pEnd(0), m_uiSize(0)
    {
        m_acBuffer[0] = 0;
        m_pLast = 0;
    }
    ~HeapString() throw()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
        }
    }

    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

}  // namespace _impl

// A view of a string in the reply.
struct StringRef {
    StringRef() : pText(0), uiLength(0) {}

    // Copies into a short string.
    void FUN_142624c00(_impl::HeapString<0x40>* apText) const;

    const char* pText;
    size_t uiLength;
};


// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    template <class Vector>
    __declspec(noalias) ErrorCode GetElementNodeArray(const char* apName, Vector& arNodes) const;

    // Reads the named int child.
    ErrorCode FUN_14269f8a0(const char* apName, int* apValue) const;
    // Reads the named string child.
    ErrorCode FUN_1426a0030(const char* apName, StringRef* apValue) const;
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
class UniquePtrTemp_FUN_142624cb0 : public UniquePtr<T> {
public:
    __declspec(noalias) explicit UniquePtrTemp_FUN_142624cb0(T* apObject);
};

// The SDK's error codes.
enum BNetError : unsigned __int64 {
    BNET_OK = 0
};

}  // namespace bnet

// A category: its name and how many items it holds.
struct Unknown1426260d0Category {
    Unknown1426260d0Category() : iCount(-1) {}

    bnet::_impl::HeapString<0x40> kName;    // 00
    int iCount;                             // 60
};

typedef bnet::_impl::FixedVector<Unknown1426260d0Category, 40, 1, bnet::_impl::StdAllocator<Unknown1426260d0Category> > Unknown1426260d0Categories;
typedef bnet::_impl::FixedVector<const bnet::ElementNode*, 64, 1, bnet::_impl::StdAllocator<const bnet::ElementNode*> > Unknown1426260d0Nodes;

// A value that may be unset.
template <class T>
struct Unknown1426260d0Optional {
    Unknown1426260d0Optional& operator=(T&& arValue)
    {
        bSet = true;
        tValue = static_cast<T&&>(arValue);
        return *this;
    }

    bool bSet;
    T tValue;
};

// Where a request's reply goes: the parsed data and the result.
struct Unknown1426260d0Callback {
    char acHeader[0x10];
    Unknown1426260d0Optional<bnet::UniquePtr<Unknown1426260d0Categories> > kData;     // 10
    uint64_t uiResult;                                                              // 28
};

// What a request handler returns.


// A request's HTTP response.  src: f4decomp_symbols.json (ReqHandler_142626830::OnHttpError)
struct HttpResp_142626830 {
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
bnet::UniquePtr<bnet::BaseCallback> FUN_1426250d0(Unknown1426260d0Callback** appCallback);

// "platform.response.categories", "count", "name" and their "not found" messages.
extern const char DAT_1430532b8[];
extern const char DAT_1430532d8[];
extern const char DAT_142d1a3a4[];
extern const char DAT_143053310[];
extern const char DAT_142d1edac[];
extern const char DAT_143053330[];

// A request handler.  src: f4decomp_symbols.json (ReqHandler_142626830::OnHttpError)
class ReqHandler_142626830 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeResult(uint64_t auiResult);
    virtual void Unk28();
    virtual void SetError(const char* apMessage);

    void OnHttpError(HttpResp_142626830* apResp);

    // Handles the categories reply.
    bnet::UniquePtr<bnet::BaseCallback> FUN_1426260d0(HttpResp_142626830* apResp);

    char acData[0x22640];
    Unknown1426260d0Callback* m_pCallback;      // 22648
};

// Handles the categories reply: reports HTTP errors, reads each category's count and name into a new list and hands it over.
// src: reasoned from the code (bnet SDK request handler)
bnet::UniquePtr<bnet::BaseCallback> ReqHandler_142626830::FUN_1426260d0(HttpResp_142626830* apResp)
{
    OnHttpError(apResp);
    int iStatus = apResp->iStatus;
    uint64_t uiResult = FUN_142679c70(iStatus, apResp->FUN_142682670());
    if (apResp->FUN_142682e30()) {
        return MakeResult(uiResult);
    }
    Unknown1426260d0Nodes kNodes;
    if (apResp->FUN_142682760()->GetElementNodeArray(DAT_1430532b8, kNodes) != bnet::ElementNode::kOK) {
        SetError(DAT_1430532d8);
        return MakeResult(0x0002000000000005ull);
    }
    bnet::UniquePtrTemp_FUN_142624cb0<Unknown1426260d0Categories> spCategories(
        new (DAT_1465a34b8(sizeof(Unknown1426260d0Categories))) Unknown1426260d0Categories);
    Unknown1426260d0Categories* pCategories = spCategories.m_pObject;
    for (const bnet::ElementNode* const* pNode = kNodes.begin(), * const* pEnd = kNodes.end(); pNode != pEnd; ++pNode) {
        pCategories->FUN_142627400(Unknown1426260d0Category());
        int iCount = 0;
        if ((*pNode)->FUN_14269f8a0(DAT_142d1a3a4, &iCount) != bnet::ElementNode::kOK) {
            SetError(DAT_143053310);
            return MakeResult(0x0002000000000005ull);
        }
        pCategories->back().iCount = iCount;
        bnet::StringRef kName;
        if ((*pNode)->FUN_1426a0030(DAT_142d1edac, &kName) != bnet::ElementNode::kOK) {
            SetError(DAT_143053330);
            return MakeResult(0x0002000000000005ull);
        }
        kName.FUN_142624c00(&pCategories->back().kName);
    }
    m_pCallback->uiResult = uiResult;
    m_pCallback->kData = static_cast<bnet::UniquePtr<Unknown1426260d0Categories>&&>(spCategories);
    return FUN_1426250d0(&m_pCallback);
}
}   // namespace f4m_1426260d0

// @f4 0x142626830
namespace f4m_142626830 {
struct FixedStr_142626830;
extern "C" void FUN_1425fc510(FixedStr_142626830* dst, const char* src, size_t len);

struct FixedStr_142626830 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_142626830& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_142626830 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_142626830 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_142626830 msg;
    FixedStr_142626830 detail;
};

struct ResultObj_142626830 {
    uint8_t pad[0x30];
    ErrorBlock_142626830 err;
};

struct HttpResp_142626830 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_142626830 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_142626830* result;

    void OnHttpError(HttpResp_142626830* resp);
};

extern "C" RawBody_142626830* FUN_142682790(HttpResp_142626830* resp, RawBody_142626830* out);
extern "C" void FUN_142608120(RawBody_142626830* body, FixedStr_142626830* out);
extern "C" uint32_t FUN_142682670(HttpResp_142626830* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_142626830::OnHttpError(HttpResp_142626830* resp) {
    RawBody_142626830 rawBody;
    RawBody_142626830* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_142626830 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_142626830 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_142626830* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_142626830* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_142626830* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_142626830*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_142626830*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_142626830
