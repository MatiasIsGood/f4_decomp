// src/f4staging/f4blk_142620000_f_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14262f850
namespace f4m_14262f850 {
struct CbBase_14262f680;
extern void (*DAT_1465a34c0)(void*);
struct RequestString {
    char* first;
    char* last;
    char* end;
    size_t length;
    char local[4000];
    char delimiters[2];
    const char* Data() const { return end == first ? local : first; }
    ~RequestString() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }
};
RequestString FUN_142630230(const void*, bool);

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class UgcListCategoriesResult;
typedef UniquePtr<UgcListCategoriesResult> UgcListCategoriesResultCallbackValue;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<UgcListCategoriesResultCallbackValue,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_14262f680&, bool);
    virtual ~HttpRequest();
    void FUN_14267e800();
};
typedef HttpRequest<Callback<UgcListCategoriesResultCallbackValue,HttpResponseInfo> > UgcListCategoriesResultRequestBase;
class UgcListCategoriesRequest : public UgcListCategoriesResultRequestBase {
public:
    UgcListCategoriesRequest(const void* service, bool ccMod, const CbBase_14262f680& callback);
};

// src: bnet::UgcListCategoriesRequest RTTI and the bound HTTP base constructor.
UgcListCategoriesRequest::UgcListCategoriesRequest(const void* service, bool ccMod, const CbBase_14262f680& callback)
    : UgcListCategoriesResultRequestBase(6, service, FUN_142630230(service, ccMod).Data(), 0, callback, false)
{
    FUN_14267e800();
}
}
}   // namespace f4m_14262f850

// @f4 0x14262fde0
namespace f4m_14262fde0 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_14262fde0 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_14262fde0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_14262fde0 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_14262fde0() : ptr(0), len(0) {}
    ~NetStringBase_14262fde0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_14262fde0 : NetStringBase_14262fde0 {
    wchar_t buf[48];

    NetString48_14262fde0(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_14262fde0() {}
};

NetString2000_14262fde0 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_14262fde0& name, const NetString2000_14262fde0& val);

struct HttpRequest_14262fde0 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_14262fde0::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_14262fde0(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_14262fde0

// @f4 0x14262fec0
namespace f4m_14262fec0 {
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
    void FUN_142630c60(size_t auiCount);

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
    // Copies into a short text.
    __declspec(noalias) void FUN_142624c00(_impl::TextBuffer<0x50>* apText) const;

    const char* pText;
    size_t uiLength;
};

typedef _impl::FixedVector<StringRef, 40, 1, _impl::StdAllocator<StringRef> > StringRefArray;

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Reads the named array of strings.
    __declspec(noalias) ErrorCode FUN_14262ee50(const char* apName, StringRefArray& arStrings) const;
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
class UniquePtrTemp_FUN_14262ed70 : public UniquePtr<T> {
public:
    __declspec(noalias) explicit UniquePtrTemp_FUN_14262ed70(T* apObject);
};

// The SDK's error codes.
enum BNetError : unsigned __int64 {
    BNET_OK = 0
};

}  // namespace bnet

typedef bnet::_impl::FixedVector<bnet::_impl::TextBuffer<0x50>, 40, 1, bnet::_impl::StdAllocator<bnet::_impl::TextBuffer<0x50> > > Unknown14262fec0Categories;

// A value that may be unset.
template <class T>
struct Unknown14262fec0Optional {
    Unknown14262fec0Optional& operator=(T&& arValue)
    {
        bSet = true;
        tValue = static_cast<T&&>(arValue);
        return *this;
    }

    bool bSet;
    T tValue;
};

// Where a request's reply goes: the parsed data and the result.
struct Unknown14262fec0Callback {
    char acHeader[0x10];
    Unknown14262fec0Optional<bnet::UniquePtr<Unknown14262fec0Categories> > kData;     // 10
    uint64_t uiResult;                                                              // 28
};

// What a request handler returns.

// A request's HTTP response.  src: f4decomp_symbols.json (ReqHandler_142630440::OnHttpError)
struct HttpResp_142630440 {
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
struct Unknown14262fec0NameIter {
    explicit Unknown14262fec0NameIter(const bnet::StringRef* apName) : pName(apName) {}

    const bnet::StringRef* pName;
};

// Copies a reply string into a short text.
__declspec(noalias) void FUN_142624c00(Unknown14262fec0NameIter aName, bnet::_impl::TextBuffer<0x50>* apText);

// The bnet result of an HTTP status.
uint64_t FUN_142679c70(int aiStatus, int aiError);
// The result of a finished request.
bnet::UniquePtr<bnet::BaseCallback> FUN_14262f1a0(Unknown14262fec0Callback** appCallback);

// DAT_1430532b8 and its "not found" message.
extern const char DAT_1430532b8[];
extern const char DAT_1430532d8[];

// A request handler.  src: f4decomp_symbols.json (ReqHandler_142630440::OnHttpError)
class ReqHandler_142630440 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeResult(uint64_t auiResult);
    virtual void Unk28();
    virtual void SetError(const char* apMessage);

    void OnHttpError(HttpResp_142630440* apResp);

    // Handles the categories reply.
    bnet::UniquePtr<bnet::BaseCallback> FUN_14262fec0(HttpResp_142630440* apResp);

    char acData[0x22640];
    Unknown14262fec0Callback* m_pCallback;      // 22648
};

// Handles the categories reply: reports HTTP errors, reads the category names into a new list and hands it over.
// src: reasoned from the code (bnet SDK request handler)
bnet::UniquePtr<bnet::BaseCallback> ReqHandler_142630440::FUN_14262fec0(HttpResp_142630440* apResp)
{
    OnHttpError(apResp);
    int iStatus = apResp->iStatus;
    uint64_t uiResult = FUN_142679c70(iStatus, apResp->FUN_142682670());
    if (apResp->FUN_142682e30()) {
        return MakeResult(uiResult);
    }
    bnet::StringRefArray kNames;
    if (apResp->FUN_142682760()->FUN_14262ee50(DAT_1430532b8, kNames) != bnet::ElementNode::kOK) {
        SetError(DAT_1430532d8);
        return MakeResult(0x0002000000000005ull);
    }
    bnet::UniquePtrTemp_FUN_14262ed70<Unknown14262fec0Categories> spCategories(
        new (DAT_1465a34b8(sizeof(Unknown14262fec0Categories))) Unknown14262fec0Categories);
    size_t uiCount = kNames.size();
    Unknown14262fec0Categories* pCategories = spCategories.m_pObject;
    pCategories->FUN_142630c60(uiCount);
    for (size_t i = 0; i < uiCount; ++i) {
        FUN_142624c00(Unknown14262fec0NameIter(&kNames[i]), &(*pCategories)[i]);
    }
    m_pCallback->uiResult = uiResult;
    m_pCallback->kData = static_cast<bnet::UniquePtr<Unknown14262fec0Categories>&&>(spCategories);
    return FUN_14262f1a0(&m_pCallback);
}
}   // namespace f4m_14262fec0
