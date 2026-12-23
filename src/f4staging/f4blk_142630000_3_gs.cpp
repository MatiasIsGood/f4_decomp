// src/f4staging/f4blk_142630000_3_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <new>

// @f4 0x142633270
namespace f4m_142633270 {
extern "C" void (*DAT_1465a34c0)(void*);

namespace bnet
{

struct HeapCharBuffer
{
    char* m_first;
    char* m_last;
    char* m_end;

    ~HeapCharBuffer()
    {
        if (m_first)
        {
            DAT_1465a34c0(m_first);
        }
    }

    size_t Capacity() const
    {
        return static_cast<size_t>(m_end - m_first);
    }
};

struct FixedString128
{
    HeapCharBuffer m_heap;
    size_t m_length;
    char m_inline[0x80];

    const char* CStr() const
    {
        return m_heap.Capacity() ? m_heap.m_first : m_inline;
    }
};

struct StringSlice
{
    const char* m_data;
    size_t m_length;

    FixedString128 FUN_142634be0() const;
};

}

uint32_t FUN_142634440(const char* apPlatformName);

uint32_t FUN_142633270(const bnet::StringSlice& arSlice)
{
    return FUN_142634440(bnet::StringSlice(arSlice).FUN_142634be0().CStr());
}
}   // namespace f4m_142633270

// @f4 0x142633720
namespace f4m_142633720 {
extern void (*DAT_1465a34c0)(void*);

namespace bnet { namespace _impl {
template <class T> class StdAllocator;

namespace _detail {
// Template name and arguments from Append. Field names are inferred.
template <class Char, size_t Capacity, int, int, class Allocator>
class FixedString
{
public:
    Char* pBegin;
    Char* pEnd;
    Char* pCapacityEnd;
    size_t length;
    Char inlineText[Capacity]; // Character storage used when there is no heap capacity.

    ~FixedString()
    {
        if (pBegin)
            DAT_1465a34c0(pBegin);
    }

    const Char* c_str() const
    {
        return pCapacityEnd == pBegin ? inlineText : pBegin;
    }
};
}
}}

typedef bnet::_impl::_detail::FixedString<char, 128, 1, 1, bnet::_impl::StdAllocator<char> > PlatformString;

// Inferred from the pointer and length forwarded to Append.
struct TextRange
{
    const char* data;
    size_t length;
    TextRange(const TextRange& other) : data(other.data), length(other.length) {}
    PlatformString FUN_142634be0() const;
};

int FUN_142634440(const char* name);

struct ParsePlatformName
{
    int operator()(TextRange name) const
    {
        return FUN_142634440(name.FUN_142634be0().c_str());
    }
};

// src: reasoned from the platform-name conversion loop
int* TransformPlatformNames(const TextRange* first, const TextRange* last,
                            int* output, ParsePlatformName parse)
{
    for (; first != last; ++first, ++output)
        *output = parse(*first);
    return output;
}
}   // namespace f4m_142633720

// @f4 0x142633d20
namespace f4m_142633d20 {
extern void (*DAT_1465a34c0)(void*);     // bnet free hook

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer allocate(size_type n);
    void deallocate(pointer p, size_type) { DAT_1465a34c0(p); }
    void construct(pointer p, const T& v) { ::new ((void*)p) T(v); }
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U> bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U> bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

namespace _detail {

template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    const C* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }

    std::vector<C, Alloc> m_data;   // 0x00
    size_t m_length;                // 0x18
    C m_buffer[N];                  // 0x20
};

}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
{
};

}
}

typedef bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> > FixedString128;

struct Source_142633d20
{
    FixedString128 FUN_142634be0() const;
};

int FUN_142634440(const char* apString);

struct Owner_142633d20
{
    int FUN_142633d20(const Source_142633d20& arSource);
};

int Owner_142633d20::FUN_142633d20(const Source_142633d20& arSource)
{
    return FUN_142634440(arSource.FUN_142634be0().c_str());
}
}   // namespace f4m_142633d20

// @f4 0x142633f00
namespace f4m_142633f00 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_142633f00 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_142633f00() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_142633f00 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_142633f00() : ptr(0), len(0) {}
    ~NetStringBase_142633f00() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_142633f00 : NetStringBase_142633f00 {
    wchar_t buf[48];

    NetString48_142633f00(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_142633f00() {}
};

NetString2000_142633f00 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_142633f00& name, const NetString2000_142633f00& val);

struct HttpRequest_142633f00 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_142633f00::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_142633f00(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_142633f00

// @f4 0x142633fe0
namespace f4m_142633fe0 {
// The SDK's allocation and free hooks (StdAllocator calls through them).
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);

// A view of a string in a reply.  src: f4decomp_symbols.json (TransformPlatformNames)
struct TextRange {
    const char* pText;
    size_t uiLength;
};

// Turns a platform name into its code.  src: f4decomp_symbols.json (TransformPlatformNames)
struct ParsePlatformName {
};

// A position in the names (an unchecked iterator).
struct Unknown142633fe0NameIter {
    const TextRange* pName;
};

// Parses every platform name into the output (std::_Transform1).
__declspec(noalias) int* FUN_142633720(Unknown142633fe0NameIter aFirst, Unknown142633fe0NameIter aLast, int* apOut, ParsePlatformName aParse);

// std::transform: parses the names in the range, when there are any.
inline int* Transform(const TextRange* apFirst, const TextRange* apLast, int* apOut, ParsePlatformName aParse)
{
    if (apFirst != apLast) {
        Unknown142633fe0NameIter kFirst = {apFirst};
        Unknown142633fe0NameIter kLast = {apLast};
        return FUN_142633720(kFirst, kLast, apOut, aParse);
    }
    return apOut;
}

// A vector of ints with room for ten inline.  src: f4decomp_symbols.json (SmallUIntArray::Resize)
class SmallUIntArray {
public:
    SmallUIntArray() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_uiSize(0) {}

    bool UsesFixed() const { return m_pFirst == m_pLast; }
    int* data() { return !UsesFixed() ? m_pFirst : m_aiFixed; }

    __declspec(noalias) void Resize(size_t auiCount);

    int* m_pFirst;      // 00
    int* m_pLast;       // 08
    int* m_pEnd;        // 10
    size_t m_uiSize;    // 18
    int m_aiFixed[10];  // 20
};

namespace bnet {

// A vector of text ranges with room for eight inline.
struct Unknown142633fe0Names {
    Unknown142633fe0Names() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_uiSize(0) {}
    ~Unknown142633fe0Names()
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
    __declspec(noalias) ErrorCode FUN_1426333f0(const char* apName, Unknown142633fe0Names& arNames) const;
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
class UniquePtrTemp_FUN_142633310 : public UniquePtr<T> {
public:
    __declspec(noalias) explicit UniquePtrTemp_FUN_142633310(T* apObject);
};

}  // namespace bnet

// A value that may be unset.
template <class T>
struct Unknown142633fe0Optional {
    Unknown142633fe0Optional& operator=(T&& arValue)
    {
        bSet = true;
        tValue = static_cast<T&&>(arValue);
        return *this;
    }

    bool bSet;
    T tValue;
};

// Where a request's reply goes: the parsed data and the result.
struct Unknown142633fe0Callback {
    char acHeader[0x10];
    Unknown142633fe0Optional<bnet::UniquePtr<SmallUIntArray> > kData;     // 10
    uint64_t uiResult;                                                  // 28
};

// What a request handler returns.


// A request's HTTP response.  src: f4decomp_symbols.json (ReqHandler_142634650::OnHttpError)
struct HttpResp_142634650 {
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
bnet::UniquePtr<bnet::BaseCallback> FUN_1426336e0(Unknown142633fe0Callback** appCallback);

// "platform.response", "platforms" and their "not found" messages.
extern const char DAT_143052be8[];
extern const char DAT_143052c00[];
extern const char DAT_1430543c0[];
extern const char DAT_143055748[];

// A request handler.  src: f4decomp_symbols.json (ReqHandler_142634650::OnHttpError)
class ReqHandler_142634650 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeResult(uint64_t auiResult);
    virtual void Unk28();
    virtual void SetError(const char* apMessage);

    void OnHttpError(HttpResp_142634650* apResp);

    // Handles the platforms reply.
    bnet::UniquePtr<bnet::BaseCallback> FUN_142633fe0(HttpResp_142634650* apResp);

    char acData[0x22640];
    Unknown142633fe0Callback* m_pCallback;      // 22648
};

// Handles the platforms reply: reports HTTP errors, parses the platform names into a new list and hands it over.
// src: reasoned from the code (bnet SDK request handler)
bnet::UniquePtr<bnet::BaseCallback> ReqHandler_142634650::FUN_142633fe0(HttpResp_142634650* apResp)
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
    bnet::Unknown142633fe0Names kNames;
    if (pResponse->FUN_1426333f0(DAT_1430543c0, kNames) != bnet::ElementNode::kOK) {
        SetError(DAT_143055748);
        return MakeResult(0x0002000000000005ull);
    }
    bnet::UniquePtrTemp_FUN_142633310<SmallUIntArray> spPlatforms(
        new (DAT_1465a34b8(sizeof(SmallUIntArray))) SmallUIntArray);
    SmallUIntArray* pPlatforms = spPlatforms.m_pObject;
    pPlatforms->Resize(kNames.m_uiSize);
    Transform(kNames.begin(), kNames.end(), pPlatforms->data(), ParsePlatformName());
    m_pCallback->uiResult = uiResult;
    m_pCallback->kData = static_cast<bnet::UniquePtr<SmallUIntArray>&&>(spPlatforms);
    return FUN_1426336e0(&m_pCallback);
}
}   // namespace f4m_142633fe0
