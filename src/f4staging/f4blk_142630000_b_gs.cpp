// src/f4staging/f4blk_142630000_b_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14263b140
namespace f4m_14263b140 {
extern void (*DAT_1465a34c0)(void*);

namespace bnet {
namespace _impl {
template <class T> class StdAllocator;
}
}

namespace std {
template <class T, class Allocator>
class vector
{
public:
    void InitializeStorage() { first = 0; capacityEnd = 0; }

    ~vector()
    {
        if (first)
            DAT_1465a34c0(first);
    }

    vector& operator=(vector&& other);

    bool HasStorage() const { return capacityEnd - first != 0; }
    void clear() { last = first; }

private:
    T* first;
    T* last;
    T* capacityEnd;
};
}

namespace bnet {
namespace _impl {
namespace _detail {
template <class T, unsigned int Capacity, bool Grow, bool Terminate, class Allocator>
class FixedString
{
public:
    FixedString()
    {
        storage.InitializeStorage();
        Clear();
    }

    __forceinline void Swap(FixedString& other)
    {
        FixedString temporary;
        unsigned __int64 savedLength;

        if (storage.HasStorage())
        {
            temporary.storage = static_cast<std::vector<T, Allocator>&&>(storage);
            savedLength = length;
            temporary.length = savedLength;
        }
        else
        {
            temporary.Append(local, length);
            savedLength = temporary.length;
        }

        Clear();
        Clear();
        MoveFrom(other);
        other.Clear();
        other.Clear();

        if (temporary.storage.HasStorage())
        {
            other.storage = static_cast<std::vector<T, Allocator>&&>(temporary.storage);
            other.length = temporary.length;
        }
        else
        {
            other.Append(temporary.local, savedLength);
        }
    }

private:
    void Append(const T* text, unsigned __int64 count);

    void Clear()
    {
        length = 0;
        local[0] = 0;
        storage.clear();
    }

    void MoveFrom(FixedString& other)
    {
        if (other.storage.HasStorage())
        {
            storage = static_cast<std::vector<T, Allocator>&&>(other.storage);
            length = other.length;
        }
        else
        {
            Append(other.local, other.length);
        }
    }

    std::vector<T, Allocator> storage;
    unsigned __int64 length;
    T local[Capacity];
};
}
}
}

typedef bnet::_impl::_detail::FixedString<char, 10, true, true,
    bnet::_impl::StdAllocator<char> > String;

void FUN_14263b140(String& first, String& second)
{
    first.Swap(second);
}
}   // namespace f4m_14263b140

// @f4 0x14263b390
namespace f4m_14263b390 {
// src: RTTI (??_7UgcListBlacklistedRequest@bnet@@6B@; bases HttpRequest<Callback<UniquePtr<const FixedVector<FixedString<10>,16>>,
// HttpResponseInfo>> and BaseHttpRequest). Builds the "list blacklisted" query URL for the current platform into a temporary,
// hands it to the HttpRequest base (request kind 6), then fills the request.

namespace bnet
{
    class Session;
    class BlacklistCallback;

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

    int FUN_1425de000();
    QueryString FUN_14263bc40(const Session* apSession, int aePlatform);

    class BaseHttpRequest;
    class HttpRequestBlacklist;
    void FUN_14263b280(HttpRequestBlacklist* apThis, int aeKind, const Session* apSession, const char* apUrl,
        int aiFlags, const BlacklistCallback& akCallback, bool abFlag);
    void FUN_14267e800(BaseHttpRequest* apThis);
    void FUN_14267e8f0(BaseHttpRequest* apThis);

    class __declspec(novtable) BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
    };

    // HttpRequest<Callback<UniquePtr<const FixedVector<FixedString<10>,16>>, HttpResponseInfo>>
    class __declspec(novtable) HttpRequestBlacklist : public BaseHttpRequest
    {
    public:
        HttpRequestBlacklist(int aeKind, const Session* apSession, const char* apUrl, int aiFlags,
            const BlacklistCallback& akCallback, bool abFlag)
        {
            FUN_14263b280(this, aeKind, apSession, apUrl, aiFlags, akCallback, abFlag);
        }
    };

    class UgcListBlacklistedRequest : public HttpRequestBlacklist
    {
    public:
        UgcListBlacklistedRequest(const Session* apSession, const BlacklistCallback& akCallback);
        virtual ~UgcListBlacklistedRequest();
    };

    UgcListBlacklistedRequest::UgcListBlacklistedRequest(const Session* apSession, const BlacklistCallback& akCallback) :
        HttpRequestBlacklist(6, apSession, FUN_14263bc40(apSession, FUN_1425de000()).c_str(), 0, akCallback, false)
    {
        FUN_14267e800(this);
        FUN_14267e8f0(this);
    }
}
}   // namespace f4m_14263b390

// @f4 0x14263b850
namespace f4m_14263b850 {
// FUN_14263b850: HttpRequest::AddUserAgentHeader(GlobalInfo const&).
// Adds the "User-Agent" header, built from the client global info, to the request.

struct GlobalInfo;

extern char DAT_143050698[];              // header name text
extern void (*DAT_1465a34c0)(void*);      // operator delete

extern unsigned long long FUN_14259b760(const wchar_t* text);
extern void FUN_14260cfb0(void* string, const wchar_t* text, unsigned long long length);

// Fixed-capacity wide string with inline storage, as used by the HTTP layer.
struct HttpHeaderValue
{
    void* mData;                 // +0x00
    wchar_t mBuffer[4058];       // +0x08

    ~HttpHeaderValue()
    {
        if (mData)
            DAT_1465a34c0(mData);
    }
};

extern HttpHeaderValue FUN_1426088d0(const GlobalInfo& info);

struct HttpHeaderName
{
    void* mData;                     // +0x00
    unsigned long long mLength;      // +0x08
    wchar_t* mStorage;               // +0x10
    unsigned long long mCapacity;    // +0x18
    wchar_t mBuffer[48];             // +0x20

    explicit HttpHeaderName(const wchar_t* text)
        : mData(0), mStorage(0), mCapacity(0)
    {
        mBuffer[0] = 0;
        mLength = 0;
        FUN_14260cfb0(this, text, FUN_14259b760(text));
    }

    ~HttpHeaderName()
    {
        if (mData)
            DAT_1465a34c0(mData);
    }
};

extern void FUN_142607f90(void* request, HttpHeaderName&& key, HttpHeaderValue&& value);

void FUN_14263b850(void* self, const GlobalInfo& info)
{
    FUN_142607f90(self, HttpHeaderName((const wchar_t*)DAT_143050698), FUN_1426088d0(info));
}
}   // namespace f4m_14263b850

// @f4 0x14263b930
namespace f4m_14263b930 {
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

    T* m_pFirst;        // 00
    T* m_pLast;         // 08
    T* m_pEnd;          // 10
    size_t m_uiSize;    // 18
    char m_acFixed[N * sizeof(T)];  // 20
};

// A string with inline room; longer text goes to the heap part.  src: bnet SDK (mangled names)
template <int Capacity, int A, int B, class Allocator>
class FixedString {
public:
    ~FixedString() throw()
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
    // Unescapes the text.
    __declspec(noalias) _impl::FixedString<10, 1, 1, _impl::StdAllocator<char> > FUN_14262bbb0() const;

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

    // Finds the named child element.
    ErrorCode FUN_14269fb10(const char* apName, const ElementNode** appChild) const;
    // Reads the named array of strings.
    __declspec(noalias) ErrorCode FUN_1426310c0(const char* apName, StringRefArray& arStrings) const;
};

// Owns an object and the function that deletes it.  src: bnet SDK (mangled names: bnet::UniquePtr)
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr(UniquePtr&& arOther) : m_pObject(arOther.m_pObject), m_pDeleter(arOther.m_pDeleter)
    {
        arOther.m_pObject = 0;
        arOther.m_pDeleter = 0;
    }
    ~UniquePtr() throw()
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
class UniquePtrTemp_FUN_1426397a0 : public UniquePtr<T> {
public:
    __declspec(noalias) explicit UniquePtrTemp_FUN_1426397a0(T* apObject);
};

// The SDK's error codes.
enum BNetError : unsigned __int64 {
    BNET_OK = 0
};

}  // namespace bnet

typedef bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > ContentId;

// A list of content ids with room for sixteen inline.  src: f4decomp_symbols.json (DynArray_14263bd30::push_back)
class DynArray_14263bd30 {
public:
    DynArray_14263bd30() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_uiSize(0) {}

    bool UsesFixed() const { return m_pFirst == m_pLast; }
    ContentId* Fixed() { return reinterpret_cast<ContentId*>(m_auiFixed); }
    ContentId* begin() { return !UsesFixed() ? m_pFirst : Fixed(); }
    ContentId* end() { return !UsesFixed() ? m_pFirst + m_uiSize : Fixed() + m_uiSize; }

    void push_back(ContentId&& arId);

    ContentId* m_pFirst;        // 00
    ContentId* m_pLast;         // 08
    ContentId* m_pEnd;          // 10
    size_t m_uiSize;            // 18
    uint64_t m_auiFixed[16 * sizeof(ContentId) / 8];    // 20
};

// Sorts the ids (std::_Sort).
void FUN_14263a870(ContentId* apFirst, ContentId* apLast, ptrdiff_t aiCount);

// std::sort.
inline void Sort(ContentId* apFirst, ContentId* apLast)
{
    FUN_14263a870(apFirst, apLast, apLast - apFirst);
}

// A value that may be unset.
template <class T>
struct Unknown14263b930Optional {
    Unknown14263b930Optional& operator=(T&& arValue)
    {
        bSet = true;
        T kValue(static_cast<T&&>(arValue));
        tValue = static_cast<T&&>(kValue);
        return *this;
    }

    bool bSet;
    T tValue;
};

// Where a request's reply goes: the parsed data and the result.
struct Unknown14263b930Callback {
    char acHeader[0x10];
    Unknown14263b930Optional<bnet::UniquePtr<DynArray_14263bd30> > kData;     // 10
    uint64_t uiResult;                                                              // 28
};

// What a request handler returns.


// A request's HTTP response.  src: f4decomp_symbols.json (ReqHandler_14263bf30::OnHttpError)
struct HttpResp_14263bf30 {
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
bnet::UniquePtr<bnet::BaseCallback> FUN_142639a00(Unknown14263b930Callback** appCallback);

// "platform.response", "content" and their "not found" messages.
extern const char DAT_143052be8[];
extern const char DAT_143052c00[];
extern const char DAT_142eda128[];
extern const char DAT_1430567f8[];

// A request handler.  src: f4decomp_symbols.json (ReqHandler_14263bf30::OnHttpError)
class ReqHandler_14263bf30 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeResult(uint64_t auiResult);
    virtual void Unk28();
    virtual void SetError(const char* apMessage);

    void OnHttpError(HttpResp_14263bf30* apResp);

    // Handles the content reply.
    bnet::UniquePtr<bnet::BaseCallback> FUN_14263b930(HttpResp_14263bf30* apResp);

    char acData[0x22640];
    Unknown14263b930Callback* m_pCallback;      // 22648
};

// Handles the content reply: reports HTTP errors, unescapes the content ids into a new sorted list and hands it over.
// src: reasoned from the code (bnet SDK request handler)
bnet::UniquePtr<bnet::BaseCallback> ReqHandler_14263bf30::FUN_14263b930(HttpResp_14263bf30* apResp)
{
    OnHttpError(apResp);
    int iStatus = apResp->iStatus;
    uint64_t uiResult = FUN_142679c70(iStatus, apResp->FUN_142682670());
    if (apResp->FUN_142682e30()) {
        return MakeResult(uiResult);
    }
    const bnet::ElementNode* pResponse;
    if (apResp->FUN_142682760()->FUN_14269fb10(DAT_143052be8, &pResponse) != bnet::ElementNode::kOK) {
        SetError(DAT_143052c00);
        return MakeResult(0x0002000000000005ull);
    }
    bnet::UniquePtrTemp_FUN_1426397a0<DynArray_14263bd30> spContent(
        new (DAT_1465a34b8(sizeof(DynArray_14263bd30))) DynArray_14263bd30);
    bnet::StringRefArray kNames;
    if (pResponse->FUN_1426310c0(DAT_142eda128, kNames) != bnet::ElementNode::kOK) {
        SetError(DAT_1430567f8);
        return MakeResult(0x0002000000000005ull);
    }
    DynArray_14263bd30* pContent = spContent.m_pObject;
    for (const bnet::StringRef* __restrict pName = kNames.begin(), * pEnd = kNames.end(); pName != pEnd; ++pName) {
        pContent->push_back(pName->FUN_14262bbb0());
    }
    Sort(pContent->begin(), pContent->end());
    m_pCallback->uiResult = uiResult;
    m_pCallback->kData = static_cast<bnet::UniquePtr<DynArray_14263bd30>&&>(spContent);
    return FUN_142639a00(&m_pCallback);
}
}   // namespace f4m_14263b930

// @f4 0x14263bf30
namespace f4m_14263bf30 {
struct FixedStr_14263bf30;
extern "C" void FUN_1425fc510(FixedStr_14263bf30* dst, const char* src, size_t len);

struct FixedStr_14263bf30 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_14263bf30& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_14263bf30 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_14263bf30 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_14263bf30 msg;
    FixedStr_14263bf30 detail;
};

struct ResultObj_14263bf30 {
    uint8_t pad[0x30];
    ErrorBlock_14263bf30 err;
};

struct HttpResp_14263bf30 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_14263bf30 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_14263bf30* result;

    void OnHttpError(HttpResp_14263bf30* resp);
};

extern "C" RawBody_14263bf30* FUN_142682790(HttpResp_14263bf30* resp, RawBody_14263bf30* out);
extern "C" void FUN_142608120(RawBody_14263bf30* body, FixedStr_14263bf30* out);
extern "C" uint32_t FUN_142682670(HttpResp_14263bf30* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_14263bf30::OnHttpError(HttpResp_14263bf30* resp) {
    RawBody_14263bf30 rawBody;
    RawBody_14263bf30* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_14263bf30 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_14263bf30 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_14263bf30* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_14263bf30* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_14263bf30* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_14263bf30*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_14263bf30*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_14263bf30
