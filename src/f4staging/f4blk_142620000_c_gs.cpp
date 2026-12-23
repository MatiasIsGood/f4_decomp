// src/f4staging/f4blk_142620000_c_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14262cc50
namespace f4m_14262cc50 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_14262cc50 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_14262cc50() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_14262cc50 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_14262cc50() : ptr(0), len(0) {}
    ~NetStringBase_14262cc50() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_14262cc50 : NetStringBase_14262cc50 {
    wchar_t buf[48];

    NetString48_14262cc50(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_14262cc50() {}
};

NetString2000_14262cc50 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_14262cc50& name, const NetString2000_14262cc50& val);

struct HttpRequest_14262cc50 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_14262cc50::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_14262cc50(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_14262cc50

// @f4 0x14262cd30
namespace f4m_14262cd30 {
// The SDK's allocation and free hooks (StdAllocator calls through them).
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);

namespace bnet {
namespace _impl {

template <class T> class StdAllocator;

namespace _detail {

// A string with inline room; longer text goes to the heap part.  src: bnet SDK (mangled names)
template <class T, int Capacity, int A, int B, class Allocator>
class FixedString {
public:
    FixedString() : m_pFirst(0), m_pEnd(0), m_uiSize(0)
    {
        m_acBuffer[0] = 0;
        m_pLast = 0;
    }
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

// A string with a fixed buffer.
template <size_t Capacity>
class TextBuffer {
public:
    TextBuffer() : m_uiSize(0) { m_acBuffer[0] = 0; }

    uint64_t m_uiUnused;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

}  // namespace _impl

typedef _impl::_detail::FixedString<char, 10, 1, 1, _impl::StdAllocator<char> > DocumentId;
// A profile string: a string with room for 0x40 characters, freed by the profile.
struct ProfileString {
    ProfileString() : m_pFirst(0), m_pEnd(0), m_uiSize(0)
    {
        m_acBuffer[0] = 0;
        m_pLast = 0;
    }

    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    char m_acBuffer[0x40];
};

// A view of a string in the reply.
struct StringRef {
    StringRef() : pText(0), uiLength(0) {}

    // Unescapes the text.
    DocumentId FUN_14262bbb0() const;

    const char* pText;
    size_t uiLength;
};

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Finds the named child element.
    ErrorCode FUN_14269fb10(const char* apName, const ElementNode** appChild) const;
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

// The SDK's error codes.
enum BNetError : unsigned __int64 {
    BNET_OK = 0
};

struct UserProfile;

}  // namespace bnet

// Frees the profile's strings (UserProfile's destructor).
void FUN_14262c960(bnet::UserProfile* apProfile);

namespace bnet {

// A user's profile.  src: layout from the code
struct UserProfile {
    ~UserProfile() throw() { FUN_14262c960(this); }

    ProfileString kFirstName;   // 000
    ProfileString kLastName;    // 060
    ProfileString kUsername;    // 0c0
    int iCountry;               // 120
};

}  // namespace bnet

// A copy of a profile (the SDK's out-of-line copy constructor).
struct Unknown14262cd30ProfileCopy_FUN_14262bdc0 : bnet::UserProfile {
    Unknown14262cd30ProfileCopy_FUN_14262bdc0(const bnet::UserProfile& arOther);
};

// A value that may be unset.
template <class T>
struct Unknown14262cd30Optional {
    explicit Unknown14262cd30Optional(const T& arValue) : bSet(true)
    {
        void* pStorage = auiStorage;
        new (pStorage) Unknown14262cd30ProfileCopy_FUN_14262bdc0(arValue);
    }

    uint64_t auiStorage[sizeof(T) / 8];     // 000
    bool bSet;                              // 128
};

typedef bnet::_impl::TextBuffer<0x200> Unknown14262cd30ErrorText;

// Reads a user profile: names, username and country.
void FUN_1426aebd0(const bnet::ElementNode* apRoot, bnet::UserProfile* apProfile, bnet::BNetError* apError,
    Unknown14262cd30ErrorText* apErrorText);

// The reply's data: the entitlement, the document and its author.
struct Unknown14262cd30Reply {
    Unknown14262cd30Reply(const int& aiEntitlement, bnet::DocumentId&& arDocument, const bnet::UserProfile& arAuthor)
        : iEntitlement(aiEntitlement), kDocument(static_cast<bnet::DocumentId&&>(arDocument)), kAuthor(arAuthor) {}

    int iEntitlement;                                       // 000
    bnet::DocumentId kDocument;                             // 008
    Unknown14262cd30Optional<bnet::UserProfile> kAuthor;    // 038
};

// Makes the reply's data on the SDK's heap.
__forceinline Unknown14262cd30Reply* NewReply(const int& aiEntitlement, bnet::DocumentId&& arDocument, const bnet::UserProfile& arAuthor)
{
    return new (DAT_1465a34b8(sizeof(Unknown14262cd30Reply)))
        Unknown14262cd30Reply(aiEntitlement, static_cast<bnet::DocumentId&&>(arDocument), arAuthor);
}

// Hands the reply's data to its owner with the SDK's deleter.
bnet::UniquePtr<Unknown14262cd30Reply> FUN_14262b680(Unknown14262cd30Reply* apReply);

// Where a request's reply goes.
struct Unknown14262cd30Callback {
    // Stores the reply's data.
    void FUN_14262b930(bnet::UniquePtr<Unknown14262cd30Reply>&& arReply);

    char acHeader[0x28];
    uint64_t uiResult;      // 28
};

// What a request handler returns.
struct Unknown14262cd30Result {
    ~Unknown14262cd30Result();

    void* pData;
};

// A request's HTTP response.  src: f4decomp_symbols.json (ReqHandler_14262d180::OnHttpError)
struct HttpResp_14262d180 {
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
Unknown14262cd30Result FUN_14262b9b0(Unknown14262cd30Callback** appCallback);

// The reply's element names and their "not found" messages.
extern const char DAT_143052be8[];
extern const char DAT_143052c00[];
extern const char DAT_143054468[];
extern const char DAT_143054478[];
extern const char DAT_1430544a0[];
extern const char DAT_1430544b0[];
extern const char DAT_142d1f764[];

// A request handler.  src: f4decomp_symbols.json (ReqHandler_14262d180::OnHttpError)
class ReqHandler_14262d180 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Unknown14262cd30Result MakeResult(uint64_t auiResult);
    virtual void Unk28();
    virtual void SetError(const char* apMessage);

    void OnHttpError(HttpResp_14262d180* apResp);

    // Handles the entitlement reply.
    Unknown14262cd30Result FUN_14262cd30(HttpResp_14262d180* apResp);

    char acData[0x22640];
    Unknown14262cd30Callback* m_pCallback;      // 22648
};

// Handles the entitlement reply: reports HTTP errors, reads the entitlement, the document and its optional author
// and hands them over.
// src: reasoned from the code (bnet SDK request handler)
Unknown14262cd30Result ReqHandler_14262d180::FUN_14262cd30(HttpResp_14262d180* apResp)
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
    int iEntitlement;
    if (pResponse->FUN_14269f8a0(DAT_143054468, &iEntitlement) != bnet::ElementNode::kOK) {
        SetError(DAT_143054478);
        return MakeResult(0x0002000000000005ull);
    }
    bnet::StringRef kDocument;
    if (pResponse->FUN_1426a0030(DAT_1430544a0, &kDocument) != bnet::ElementNode::kOK) {
        SetError(DAT_1430544b0);
        return MakeResult(0x0002000000000005ull);
    }
    bnet::UserProfile kAuthor;
    {
        const bnet::ElementNode* pAuthor;
        if (pResponse->FUN_14269fb10(DAT_142d1f764, &pAuthor) == bnet::ElementNode::kOK) {
            bnet::BNetError eError;
            Unknown14262cd30ErrorText kErrorText;
            FUN_1426aebd0(pAuthor, &kAuthor, &eError, &kErrorText);
            if (eError != bnet::BNET_OK) {
                SetError(kErrorText.m_acBuffer);
                return MakeResult(eError);
            }
        }
    }
    m_pCallback->uiResult = uiResult;
    m_pCallback->FUN_14262b930(FUN_14262b680(NewReply(iEntitlement, kDocument.FUN_14262bbb0(), kAuthor)));
    return FUN_14262b9b0(&m_pCallback);
}
}   // namespace f4m_14262cd30
