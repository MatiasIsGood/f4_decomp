// src/f4staging/f4blk_142630000_5_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142635280
namespace f4m_142635280 {
struct FixedString;
struct Context;

struct JsonSubString
{
    const char* begin;
    const char* end;
    JsonSubString(const JsonSubString& rhs_) { begin = rhs_.begin; end = rhs_.end; }
    JsonSubString() {}
};

extern "C" void (*DAT_1465a34c0)(void*) throw();
extern "C" void FUN_142594e60(FixedString*, const char*, uint64_t);
extern "C" FixedString* FUN_142635c60(Context*, FixedString*, JsonSubString*) throw();

static auto convert = [](Context* context, FixedString* temporary, JsonSubString* __restrict substring) -> FixedString*
{
    return FUN_142635c60(context, temporary, substring);
};

typedef decltype(convert) Lambda;

struct Context
{
    Lambda callable;
    JsonSubString substring;

    explicit Context(const Lambda& functor) : callable(functor) {}
};

struct FixedString
{
    char* data;
    char* end;
    union
    {
        char* storage;
        char* volatile storageForCompare;
    };
    uint64_t length;
    char buffer[128];

    void MoveFrom(FixedString& other)
    {
        length = 0;
        buffer[0] = '\0';
        char* oldData = data;
        end = oldData;

        char* otherStorage = other.storageForCompare;
        if (otherStorage != other.data)
        {
            if (this != &other)
            {
                if (oldData)
                {
                    DAT_1465a34c0(oldData);
                    data = nullptr;
                    end = nullptr;
                    storage = nullptr;
                }

                data = other.data;
                end = other.end;
                storage = other.storage;
                other.data = nullptr;
                other.end = nullptr;
                other.storage = nullptr;
            }

            length = other.length;
        }
        else
        {
            auto t1 = other.buffer;
            FUN_142594e60(this, t1, (other.length));
        }

        other.length = 0;
        other.buffer[0] = '\0';
        other.end = other.data;
    }

    ~FixedString() throw()
    {
        char* allocated = data;
        if (allocated != nullptr)
            DAT_1465a34c0(allocated);
    }
};

FixedString* FUN_142635280(JsonSubString* first, JsonSubString* last, FixedString* result, Lambda functor)
{
    Context context(functor);

    for (; first != last; ++first, result += 1)
    {
        (&context.substring)[0] = *first;
        FixedString temporary;
        FixedString* value = functor(&context, &temporary, &context.substring);
        result->MoveFrom(*value);
    }

    return result;
}
}   // namespace f4m_142635280

// @f4 0x142635e10
namespace f4m_142635e10 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_142635e10 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_142635e10() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_142635e10 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_142635e10() : ptr(0), len(0) {}
    ~NetStringBase_142635e10() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_142635e10 : NetStringBase_142635e10 {
    wchar_t buf[48];

    NetString48_142635e10(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_142635e10() {}
};

NetString2000_142635e10 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_142635e10& name, const NetString2000_142635e10& val);

struct HttpRequest_142635e10 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_142635e10::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_142635e10(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_142635e10

// @f4 0x142635ef0
namespace f4m_142635ef0 {
// The SDK's allocation and free hooks (StdAllocator calls through them).
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);

// A view of a string in a reply.  src: f4decomp_symbols.json (TransformPlatformNames)
struct TextRange {
    const char* pText;
    size_t uiLength;
};

// A product id: a string with room for 0x80 characters.
struct Unknown142635ef0Product {
    uint64_t auiData[0xa0 / 8];
};

// Unescapes a product name into a product id.
struct Unknown142635ef0ParseProduct {
};

// A position in the names (an unchecked iterator).
struct Unknown142635ef0NameIter {
    const TextRange* pName;
};

// Unescapes every product name into the output (std::_Transform1).
__declspec(noalias) Unknown142635ef0Product* FUN_142635280(Unknown142635ef0NameIter aFirst, Unknown142635ef0NameIter aLast, Unknown142635ef0Product* apOut, Unknown142635ef0ParseProduct aParse);

// std::transform: unescapes the names in the range, when there are any.
inline Unknown142635ef0Product* Transform(const TextRange* apFirst, const TextRange* apLast, Unknown142635ef0Product* apOut, Unknown142635ef0ParseProduct aParse)
{
    if (apFirst != apLast) {
        Unknown142635ef0NameIter kFirst = {apFirst};
        Unknown142635ef0NameIter kLast = {apLast};
        return FUN_142635280(kFirst, kLast, apOut, aParse);
    }
    return apOut;
}

// A vector of product ids with room for eight inline.
class Unknown142635ef0Products {
public:
    Unknown142635ef0Products() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_uiSize(0) {}

    bool UsesFixed() const { return m_pFirst == m_pLast; }
    Unknown142635ef0Product* data() { return !UsesFixed() ? m_pFirst : m_akFixed; }

    // Resizes to the count.
    __declspec(noalias) void FUN_142636c60(size_t auiCount);

    Unknown142635ef0Product* m_pFirst;      // 00
    Unknown142635ef0Product* m_pLast;       // 08
    Unknown142635ef0Product* m_pEnd;        // 10
    size_t m_uiSize;                        // 18
    Unknown142635ef0Product m_akFixed[8];   // 20
};

namespace bnet {

// A vector of text ranges with room for eight inline.
struct Unknown142635ef0Names {
    Unknown142635ef0Names() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_uiSize(0) {}
    ~Unknown142635ef0Names()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
        }
    }

    bool UsesFixed() const { return m_pFirst == m_pLast; }
    const TextRange* Fixed() const { return reinterpret_cast<const TextRange*>(m_acFixed); }
    const TextRange* begin() const { return !UsesFixed() ? m_pFirst : Fixed(); }
    const TextRange* end() const { return !UsesFixed() ? m_pFirst + m_uiSize : Fixed() + m_uiSize; }

    TextRange* m_pFirst;        // 00
    TextRange* m_pLast;         // 08
    TextRange* m_pEnd;          // 10
    size_t m_uiSize;            // 18
    char m_acFixed[8 * sizeof(TextRange)];   // 20
};

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Finds the named child element.
    ErrorCode FUN_14269fb10(const char* apName, const ElementNode** appChild) const;
    // Reads the named array of strings.
    __declspec(noalias) ErrorCode FUN_1426333f0(const char* apName, Unknown142635ef0Names& arNames) const;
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
class UniquePtrTemp_FUN_142634d50 : public UniquePtr<T> {
public:
    __declspec(noalias) explicit UniquePtrTemp_FUN_142634d50(T* apObject);
};

}  // namespace bnet

// A value that may be unset.
template <class T>
struct Unknown142635ef0Optional {
    Unknown142635ef0Optional& operator=(T&& arValue)
    {
        bSet = true;
        tValue = static_cast<T&&>(arValue);
        return *this;
    }

    bool bSet;
    T tValue;
};

// Where a request's reply goes: the parsed data and the result.
struct Unknown142635ef0Callback {
    char acHeader[0x10];
    Unknown142635ef0Optional<bnet::UniquePtr<Unknown142635ef0Products> > kData;     // 10
    uint64_t uiResult;                                                  // 28
};

// What a request handler returns.


// A request's HTTP response.  src: f4decomp_symbols.json (ReqHandler_142636420::OnHttpError)
struct HttpResp_142636420 {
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
bnet::UniquePtr<bnet::BaseCallback> FUN_142634f60(Unknown142635ef0Callback** appCallback);

// "platform.response", "products" and the "not found" messages.
extern const char DAT_143052be8[];
extern const char DAT_143052c00[];
extern const char DAT_143055ca8[];
extern const char DAT_143055748[];

// A request handler.  src: f4decomp_symbols.json (ReqHandler_142636420::OnHttpError)
class ReqHandler_142636420 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeResult(uint64_t auiResult);
    virtual void Unk28();
    virtual void SetError(const char* apMessage);

    void OnHttpError(HttpResp_142636420* apResp);

    // Handles the products reply.
    bnet::UniquePtr<bnet::BaseCallback> FUN_142635ef0(HttpResp_142636420* apResp);

    char acData[0x22640];
    Unknown142635ef0Callback* m_pCallback;      // 22648
};

// Handles the products reply: reports HTTP errors, parses the product names into a new list and hands it over.
// src: reasoned from the code (bnet SDK request handler)
bnet::UniquePtr<bnet::BaseCallback> ReqHandler_142636420::FUN_142635ef0(HttpResp_142636420* apResp)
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
    bnet::Unknown142635ef0Names kNames;
    if (pResponse->FUN_1426333f0(DAT_143055ca8, kNames) != bnet::ElementNode::kOK) {
        SetError(DAT_143055748);
        return MakeResult(0x0002000000000005ull);
    }
    bnet::UniquePtrTemp_FUN_142634d50<Unknown142635ef0Products> spPlatforms(
        new (DAT_1465a34b8(sizeof(Unknown142635ef0Products))) Unknown142635ef0Products);
    Unknown142635ef0Products* pPlatforms = spPlatforms.m_pObject;
    pPlatforms->FUN_142636c60(kNames.m_uiSize);
    Transform(kNames.begin(), kNames.end(), pPlatforms->data(), Unknown142635ef0ParseProduct());
    m_pCallback->uiResult = uiResult;
    m_pCallback->kData = static_cast<bnet::UniquePtr<Unknown142635ef0Products>&&>(spPlatforms);
    return FUN_142634f60(&m_pCallback);
}
}   // namespace f4m_142635ef0
