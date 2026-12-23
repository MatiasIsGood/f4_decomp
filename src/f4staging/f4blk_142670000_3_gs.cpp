// src/f4staging/f4blk_142670000_3_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142673b20
namespace f4m_142673b20 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_142673b20 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_142673b20() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_142673b20 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_142673b20() : ptr(0), len(0) {}
    ~NetStringBase_142673b20() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_142673b20 : NetStringBase_142673b20 {
    wchar_t buf[48];

    NetString48_142673b20(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_142673b20() {}
};

NetString2000_142673b20 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_142673b20& name, const NetString2000_142673b20& val);

struct HttpRequest_142673b20 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_142673b20::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_142673b20(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_142673b20

// @f4 0x142673d40
namespace f4m_142673d40 {
// The SDK's free hook (StdAllocator::deallocate calls through it).
extern void (*DAT_1465a34c0)(void*);

namespace bnet {

template <class T> class UniquePtr;

class BaseCallback;

template <>
class UniquePtr<BaseCallback> {
public:
    void* m_pObject;
    void* m_pDeleter;

    ~UniquePtr();
};

namespace _impl {

// A string with inline room; longer text goes to the heap part (layout only).  src: bnet SDK (mangled names)
template <size_t Capacity>
struct StringData {
    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

// A string with a fixed buffer (layout only).
template <size_t Capacity>
struct TextBuffer {
    TextBuffer() : m_uiSize(0) { m_acBuffer[0] = 0; }

    uint64_t m_uiUnused;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

// A fixed vector's header and its inline room (layout only).
template <size_t FixedBytes>
struct VectorData {
    void* m_pFirst;
    void* m_pLast;
    void* m_pEnd;
    size_t m_uiSize;
    uint64_t m_auiFixed[FixedBytes / 8];
};

}  // namespace _impl

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Finds the named child element.
    ErrorCode FUN_14269fb10(const char* apName, const ElementNode** appChild) const;
};

}  // namespace bnet

// The product details of a reply.  src: layout from its constructor (FUN_142672a60)
struct Unknown142673d40Details {
    uint64_t uiUnk000;                              // 000
    bnet::_impl::StringData<0x38> kUnk008;          // 008
    bnet::_impl::StringData<0xd0> kUnk060;          // 060
    bnet::_impl::StringData<0x40> kUnk150;          // 150
    bnet::_impl::StringData<0x40> kUnk1b0;          // 1b0
    bnet::_impl::StringData<0x40> kUnk210;          // 210
    bnet::_impl::StringData<0x38> kUnk270;          // 270
    bnet::_impl::StringData<0x50> kUnk2c8;          // 2c8
    bnet::_impl::TextBuffer<0x100> kUnk338;         // 338
    uint64_t uiUnk448;                              // 448
    bnet::_impl::VectorData<0x20> kUnk450;          // 450
    bnet::_impl::VectorData<0x20> kUnk490;          // 490
};

// A product of a reply.  src: f4decomp_symbols.json (Object_142672d70 destructor), layout from its constructor
struct Object_142672d70 {
    ~Object_142672d70();

    uint64_t auiUnk000[2];                          // 000
    bnet::_impl::StringData<0x38> kUnk010;          // 010
    Unknown142673d40Details kDetails;               // 068
    bnet::_impl::StringData<0x30> kUnk538;          // 538
    bnet::_impl::StringData<0x28> kUnk588;          // 588
    bnet::_impl::StringData<0x28> kUnk5d0;          // 5d0
    bnet::_impl::TextBuffer<0x100> kUnk618;         // 618
};

// The product, built by the SDK's out-of-line constructor.
struct Unknown142673d40Product_FUN_142672740 : Object_142672d70 {
    Unknown142673d40Product_FUN_142672740();
};

// Copies a product (its out-of-line assignment).
void FUN_1426733e0(Object_142672d70* apProduct, const Object_142672d70* apOther);

// A product name string.
struct Unknown142673d40Name {
    Unknown142673d40Name() : m_pFirst(0), m_pEnd(0), m_uiSize(0)
    {
        m_acBuffer[0] = 0;
        m_pLast = 0;
    }
    ~Unknown142673d40Name()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
            m_pFirst = 0;
            m_pLast = 0;
            m_pEnd = 0;
        }
    }

    Unknown142673d40Name& operator=(const Unknown142673d40Name& arOther)
    {
        m_uiSize = 0;
        m_acBuffer[0] = 0;
        m_pLast = m_pFirst;
        FUN_14263ebe0(arOther.c_str(), arOther.m_uiSize);
        return *this;
    }

    size_t capacity() const { return m_pEnd - m_pFirst; }
    const char* c_str() const { return capacity() != 0 ? m_pFirst : m_acBuffer; }

    // Appends text.
    void FUN_14263ebe0(const char* apText, size_t auiLength);

    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    char m_acBuffer[0x28];
};

// A product id string.
struct Unknown142673d40Id {
    Unknown142673d40Id() : m_pFirst(0), m_pEnd(0), m_uiSize(0)
    {
        m_acBuffer[0] = 0;
        m_pLast = 0;
    }
    ~Unknown142673d40Id()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
            m_pFirst = 0;
            m_pLast = 0;
            m_pEnd = 0;
        }
    }

    Unknown142673d40Id& operator=(const Unknown142673d40Id& arOther)
    {
        m_uiSize = 0;
        m_acBuffer[0] = 0;
        m_pLast = m_pFirst;
        FUN_1425ab850(arOther.c_str(), arOther.m_uiSize);
        return *this;
    }

    size_t capacity() const { return m_pEnd - m_pFirst; }
    const char* c_str() const { return capacity() != 0 ? m_pFirst : m_acBuffer; }

    // Appends text.
    void FUN_1425ab850(const char* apText, size_t auiLength);

    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    char m_acBuffer[0x28];
};

// The reply's data: the product, a flag and two strings.
struct Unknown142673d40Info {
    __forceinline ~Unknown142673d40Info() {}

    Unknown142673d40Info& operator=(const Unknown142673d40Info& arOther)
    {
        FUN_1426733e0(&kProduct, &arOther.kProduct);
        bUnk728 = arOther.bUnk728;
        kName = arOther.kName;
        kId = arOther.kId;
        return *this;
    }

    Unknown142673d40Product_FUN_142672740 kProduct;     // 000
    bool bUnk728;                                       // 728
    Unknown142673d40Name kName;                         // 730
    Unknown142673d40Id kId;                             // 778
};

// A value that may be unset.
template <class T>
struct Unknown142673d40Optional {
    Unknown142673d40Optional& operator=(const T& arValue)
    {
        bSet = true;
        tValue = arValue;
        return *this;
    }

    bool bSet;
    T tValue;
};

// Where a request's reply goes: the parsed data and the result.
struct Unknown142673d40Callback {
    char acHeader[0x10];
    Unknown142673d40Optional<Unknown142673d40Info> kData;   // 010
    uint64_t uiResult;                                      // 7d8
};

typedef bnet::_impl::TextBuffer<0x200> Unknown142673d40ErrorText;

// Parses a product element.
void FUN_1426cb300(const bnet::ElementNode* apNode, Unknown142673d40Info* apInfo, uint64_t* apError,
    Unknown142673d40ErrorText* apErrorText, bool abUnk);

// What a request handler returns.


// A request's HTTP response.  src: f4decomp_symbols.json (ReqHandler_142674300::OnHttpError)
struct HttpResp_142674300 {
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
bnet::UniquePtr<bnet::BaseCallback> FUN_1426725a0(Unknown142673d40Callback** appCallback);

// "platform.response" and its "not found" message.
extern const char DAT_143052be8[];
extern const char DAT_143052c00[];

// A request handler.  src: f4decomp_symbols.json (ReqHandler_142674300::OnHttpError)
class ReqHandler_142674300 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeResult(uint64_t auiResult);
    virtual void Unk28();
    virtual void SetError(const char* apMessage);

    void OnHttpError(HttpResp_142674300* apResp);

    // Handles the product reply.
    bnet::UniquePtr<bnet::BaseCallback> FUN_142673d40(HttpResp_142674300* apResp);

    char acData[0x22640];
    Unknown142673d40Callback* m_pCallback;      // 22648
};

// Handles the product reply: reports HTTP errors, parses the product and hands it over.
// src: reasoned from the code (bnet SDK request handler)
bnet::UniquePtr<bnet::BaseCallback> ReqHandler_142674300::FUN_142673d40(HttpResp_142674300* apResp)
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
    Unknown142673d40Info kInfo;
    uint64_t uiError = 0;
    Unknown142673d40ErrorText kErrorText;
    FUN_1426cb300(pResponse, &kInfo, &uiError, &kErrorText, false);
    if (uiError != 0) {
        SetError(kErrorText.m_acBuffer);
        return MakeResult(uiError);
    }
    m_pCallback->uiResult = uiResult;
    m_pCallback->kData = kInfo;
    return FUN_1426725a0(&m_pCallback);
}
}   // namespace f4m_142673d40
