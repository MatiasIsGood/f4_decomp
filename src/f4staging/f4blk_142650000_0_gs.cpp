// src/f4staging/f4blk_142650000_0_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142650410
namespace f4m_142650410 {
struct CbBase_142650240;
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
struct LinkDetails {
    unsigned char prefix[8];
    unsigned platform;
    unsigned char alignment[4];
    const char* first;
    const char* last;
    const char* limit;
    size_t length;
    char inlineToken[1];
    const char* Token() const { return limit == first ? inlineToken : first; }
};
RequestString FUN_1426bc6b0(const char* route, const LinkDetails* details);
extern const char* DAT_1438b92f8;
struct RequestBodyWriter {
    void FUN_142675f20();
    void FUN_142606a30(const char* name, const char* value);
    void FUN_142675d90(const char* name);
    void FUN_142676060();
};

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class AccountLinkingResult;
typedef UniquePtr<AccountLinkingResult> AccountLinkingCallbackValue;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<AccountLinkingCallbackValue,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_142650240&, bool);
    virtual ~HttpRequest();
    void FUN_14267e850();
    void FUN_14267e8f0();
    void FUN_14267e8d0(const char*);
    void FUN_14267ebd0(const void*);
    void FUN_14267e7b0();
};
typedef HttpRequest<Callback<AccountLinkingCallbackValue,HttpResponseInfo> > AccountLinkingBase;
class AccountLinkingRequest : public AccountLinkingBase {
public:
    AccountLinkingRequest(const void* service, const void* session, const LinkDetails* details, int, const CbBase_142650240& callback);
private:
    unsigned char storage[0x215d8 - sizeof(AccountLinkingBase)];
    RequestBodyWriter writer;
};
// src: bnet::AccountLinkingRequest RTTI, bound HTTP base and nested JSON token field.
AccountLinkingRequest::AccountLinkingRequest(const void* service, const void* session, const LinkDetails* details, int, const CbBase_142650240& callback)
    : AccountLinkingBase(1, service, FUN_1426bc6b0(DAT_1438b92f8, details).Data(), 2, callback, false)
{
    FUN_14267e850();
    FUN_14267e8f0();
    FUN_14267e8d0("application/json");
    FUN_14267ebd0(session);
    FUN_14267e7b0();
    const char* token = details->Token();
    writer.FUN_142675f20();
    writer.FUN_142675d90("payload");
    writer.FUN_142606a30("token", token);
    writer.FUN_142676060();
    writer.FUN_142676060();
}
}
}   // namespace f4m_142650410

// @f4 0x1426508a0
namespace f4m_1426508a0 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_1426508a0 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_1426508a0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_1426508a0 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_1426508a0() : ptr(0), len(0) {}
    ~NetStringBase_1426508a0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_1426508a0 : NetStringBase_1426508a0 {
    wchar_t buf[48];

    NetString48_1426508a0(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_1426508a0() {}
};

NetString2000_1426508a0 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_1426508a0& name, const NetString2000_1426508a0& val);

struct HttpRequest_1426508a0 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_1426508a0::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_1426508a0(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_1426508a0

// @f4 0x142650b70
namespace f4m_142650b70 {
// The SDK's allocation and free hooks (StdAllocator calls through them).
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);

// Decoded token bytes.  src: f4decomp_symbols.json (FixedString_1426501b0 move constructor)
struct FixedString_1426501b0 {
    FixedString_1426501b0(FixedString_1426501b0&& arOther);
    ~FixedString_1426501b0() throw()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
            m_pFirst = 0;
            m_pLast = 0;
            m_pEnd = 0;
        }
    }

    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    uint64_t m_auiBuffer[0x450 / 8];
};

namespace bnet {
namespace _impl {

template <class T> class StdAllocator;

namespace _detail {

// A string with inline room; longer text goes to the heap part.  src: bnet SDK (mangled names)
template <class T, int Capacity, int A, int B, class Allocator>
class FixedString {
public:
    FixedString(FixedString&& arOther);
    ~FixedString() throw()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
        }
    }

    T* m_pFirst;
    T* m_pLast;
    T* m_pEnd;
    size_t m_uiSize;
    T m_acBuffer[Capacity];
};

}  // namespace _detail
}  // namespace _impl

typedef _impl::_detail::FixedString<char, 0x400, 1, 1, _impl::StdAllocator<char> > MessageString;

// A view of a string in the reply.
struct StringRef {
    StringRef() : pText(0), uiLength(0) {}

    // Decodes the token bytes.
    FixedString_1426501b0 FUN_142650140() const;
    // Unescapes the text.
    MessageString FUN_1426500f0() const;

    const char* pText;
    size_t uiLength;
};

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Reads the named string child.
    ErrorCode FUN_1426a0030(const char* apName, StringRef* apValue) const;
};

// Owns an object and the function that deletes it.  src: bnet SDK (mangled names: bnet::UniquePtr)
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    ~UniquePtr() throw()
    {
        if (m_pDeleter) {
            m_pDeleter(m_pObject);
        }
        m_pObject = 0;
    }

    T* m_pObject;
    Deleter m_pDeleter;
};

}  // namespace bnet

// The token kind of an HTTP error code.
inline int TokenKind(int aiError)
{
    switch (aiError) {
    case 0x4f4c:
        return 5;
    case 0x4f4d:
        return 4;
    case 0x4f4e:
        return 3;
    default:
        return 0;
    }
}

// A token and its kind.
struct Unknown142650b70Token {
    Unknown142650b70Token(FixedString_1426501b0&& arBytes, int aiError) : kBytes(static_cast<FixedString_1426501b0&&>(arBytes)), iKind(TokenKind(aiError)) {}
    Unknown142650b70Token(Unknown142650b70Token&& arOther) : kBytes(static_cast<FixedString_1426501b0&&>(arOther.kBytes)), iKind(arOther.iKind) {}

    FixedString_1426501b0 kBytes;   // 000
    int iKind;                      // 470
};

// The reply's data: the token, its kind and the message.
struct Unknown142650b70Reply : Unknown142650b70Token {
    Unknown142650b70Reply(Unknown142650b70Token&& arToken, bnet::MessageString&& arMessage)
        : Unknown142650b70Token(static_cast<Unknown142650b70Token&&>(arToken)), kMessage(static_cast<bnet::MessageString&&>(arMessage)) {}

    bnet::MessageString kMessage;   // 478
};

// Makes the reply's data on the SDK's heap.
inline Unknown142650b70Reply* NewReply(Unknown142650b70Token&& arToken, bnet::MessageString&& arMessage)
{
    return new (DAT_1465a34b8(sizeof(Unknown142650b70Reply)))
        Unknown142650b70Reply(static_cast<Unknown142650b70Token&&>(arToken), static_cast<bnet::MessageString&&>(arMessage));
}

// Hands the reply's data to its owner with the SDK's deleter.
bnet::UniquePtr<Unknown142650b70Reply> FUN_14264fbb0(Unknown142650b70Reply* apReply);

// Where a request's reply goes.
struct Unknown142650b70Callback {
    // Stores the reply's data.
    void FUN_14264fcf0(bnet::UniquePtr<Unknown142650b70Reply>&& arReply);

    char acHeader[0x28];
    uint64_t uiResult;      // 28
};

// What a request handler returns.
struct Unknown142650b70Result {
    ~Unknown142650b70Result();

    void* pData;
};

// A request's HTTP response.  src: f4decomp_symbols.json (ReqHandler_142651050::OnHttpError)
struct HttpResp_142651050 {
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
Unknown142650b70Result FUN_14264fd70(Unknown142650b70Callback** appCallback);

// "access_token", "message" and their "not found" messages.
extern const char DAT_143059e50[];
extern const char DAT_143059e60[];
extern const char DAT_142d12238[];
extern const char DAT_143059e88[];

// A request handler.  src: f4decomp_symbols.json (ReqHandler_142651050::OnHttpError)
class ReqHandler_142651050 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Unknown142650b70Result MakeResult(uint64_t auiResult);
    virtual void Unk28();
    virtual void SetError(const char* apMessage);

    void OnHttpError(HttpResp_142651050* apResp);

    // Handles the token reply.
    Unknown142650b70Result FUN_142650b70(HttpResp_142651050* apResp);

    char acData[0x22640];
    Unknown142650b70Callback* m_pCallback;      // 22648
};

// Handles the token reply: reports HTTP errors, decodes the access token and hands it over with the message.
// src: reasoned from the code (bnet SDK request handler)
Unknown142650b70Result ReqHandler_142651050::FUN_142650b70(HttpResp_142651050* apResp)
{
    OnHttpError(apResp);
    int iStatus = apResp->iStatus;
    uint64_t uiResult = FUN_142679c70(iStatus, apResp->FUN_142682670());
    if (apResp->FUN_142682e30()) {
        return MakeResult(uiResult);
    }
    bnet::StringRef kAccessToken;
    if (apResp->FUN_142682760()->FUN_1426a0030(DAT_143059e50, &kAccessToken) != bnet::ElementNode::kOK) {
        SetError(DAT_143059e60);
        return MakeResult(0x0002000000000005ull);
    }
    bnet::StringRef kMessage;
    if (apResp->FUN_142682760()->FUN_1426a0030(DAT_142d12238, &kMessage) != bnet::ElementNode::kOK) {
        SetError(DAT_143059e88);
        return MakeResult(0x0002000000000005ull);
    }
    Unknown142650b70Token kToken(kAccessToken.FUN_142650140(), apResp->FUN_142682670());
    m_pCallback->uiResult = uiResult;
    m_pCallback->FUN_14264fcf0(FUN_14264fbb0(NewReply(static_cast<Unknown142650b70Token&&>(kToken), kMessage.FUN_1426500f0())));
    return FUN_14264fd70(&m_pCallback);
}
}   // namespace f4m_142650b70
