// src/f4staging/f4blk_1426c0000_6_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <vector>
#include <stddef.h>

// @f4 0x1426c6340
namespace f4m_1426c6340 {
// The SDK's free hook (StdAllocator::deallocate calls through it).
extern void (*DAT_1465a34c0)(void*);

namespace bnet {
namespace _impl {

// A string with a fixed buffer.
template <size_t Capacity>
class TextBuffer {
public:
    // Appends text (FixedString::Append).
    void FUN_1425fc510(const char* apText, size_t auiLength);

    TextBuffer& operator=(const char* apText)
    {
        m_uiSize = 0;
        m_acBuffer[0] = 0;
        FUN_1425fc510(apText, FUN_14259b740(apText));
        return *this;
    }

    // char_traits length.
    static size_t FUN_14259b740(const char* apText);

    uint64_t m_uiUnused;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

}  // namespace _impl

// The SDK's error codes.
enum BNetError : unsigned __int64 {
    BNET_OK = 0
};

// Decoded token bytes: a heap vector with inline room.
struct Unknown1426c6340Bytes {
    ~Unknown1426c6340Bytes()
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

// The access token of an account.
class Unknown1426c6340Token {
public:
    ~Unknown1426c6340Token()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
        }
    }

    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    char m_acBuffer[0x460];
};

// The token, built by the SDK's out-of-line constructor.
class Unknown1426c6340TokenTemp_FUN_142650350 : public Unknown1426c6340Token {
public:
    Unknown1426c6340TokenTemp_FUN_142650350(const Unknown1426c6340Bytes& arBytes, int aiKind);
};

// A view of a string in the reply.
struct StringRef {
    StringRef() : pText(0), uiLength(0) {}

    // Decodes the text.
    Unknown1426c6340Bytes FUN_142650140() const;
    // Copies into the account id.
    void FUN_1426629d0(void* apId) const;
    // Copies into a short text.
    void FUN_142624c00(_impl::TextBuffer<0x50>* apText) const;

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
    // Finds the named object child.
    ErrorCode FUN_14269fb10(const char* apName, const ElementNode** appChild) const;
};

// A signed-in account.
class Unknown1426c6340Account {
public:
    // Takes the access token.
    void FUN_1426bf2a0(const Unknown1426c6340Token& arToken);

    char acHeader[0x478];
    char acId[0x48];                    // 478
    _impl::TextBuffer<0x50> kUsername;  // 4c0
};

// An owned object and its deleter, before a UniquePtr takes them.
template <class T> class UniquePtr;

// Owns an object and the function that deletes it.  src: bnet SDK (mangled names: bnet::UniquePtr)
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_pObject(0), m_pDeleter(0) {}
    UniquePtr(UniquePtr&& arOther) : m_pObject(arOther.m_pObject), m_pDeleter(arOther.m_pDeleter)
    {
        arOther.m_pObject = 0;
        arOther.m_pDeleter = 0;
    }
    ~UniquePtr()
    {
        if (m_pDeleter) {
            m_pDeleter(m_pObject);
        }
        m_pObject = 0;
    }

    T* m_pObject;
    Deleter m_pDeleter;
};

// A unique pointer built by the SDK's out-of-line constructor.
template <class T>
class UniquePtrTemp_FUN_1426c5ef0 : public UniquePtr<T> {
public:
    __declspec(noalias) explicit UniquePtrTemp_FUN_1426c5ef0(T* apObject);
};



}  // namespace bnet

typedef bnet::_impl::TextBuffer<0x200> Unknown1426c6340ErrorText;
typedef bnet::UniquePtr<bnet::Unknown1426c6340Account> Unknown1426c6340AccountPtr;

// The reply's field names and their "... not found in Json" messages.
extern const char DAT_143059e50[];
extern const char DAT_143059e60[];
extern const char DAT_14305d378[];
extern const char DAT_14305d380[];
extern const char DAT_142d124d8[];
extern const char DAT_143071778[];
extern const char DAT_14305cd08[];
extern const char DAT_143071790[];

// Makes a new account.
bnet::Unknown1426c6340Account* FUN_1426c5f90();



// Reads a sign-in reply: the access token and the account's id and username.
// src: reasoned from the code (bnet SDK sign-in reply parser)
Unknown1426c6340AccountPtr FUN_1426c6340(const bnet::ElementNode* apRoot, int aiKind, bnet::BNetError* apError,
    Unknown1426c6340ErrorText* apErrorText)
{
    *apError = bnet::BNET_OK;
    bnet::StringRef kToken;
    if (apRoot->FUN_1426a0030(DAT_143059e50, &kToken) != bnet::ElementNode::kOK) {
        *apError = static_cast<bnet::BNetError>(0x0002000000000005ull);
        *apErrorText = DAT_143059e60;
        return Unknown1426c6340AccountPtr();
    }
    const bnet::ElementNode* pAccount;
    if (apRoot->FUN_14269fb10(DAT_14305d378, &pAccount) != bnet::ElementNode::kOK) {
        *apError = static_cast<bnet::BNetError>(0x0002000000000005ull);
        *apErrorText = DAT_14305d380;
        return Unknown1426c6340AccountPtr();
    }
    bnet::StringRef kId;
    if (pAccount->FUN_1426a0030(DAT_142d124d8, &kId) != bnet::ElementNode::kOK) {
        *apError = static_cast<bnet::BNetError>(0x0002000000000005ull);
        *apErrorText = DAT_143071778;
        return Unknown1426c6340AccountPtr();
    }
    bnet::StringRef kUsername;
    if (pAccount->FUN_1426a0030(DAT_14305cd08, &kUsername) != bnet::ElementNode::kOK) {
        *apError = static_cast<bnet::BNetError>(0x0002000000000005ull);
        *apErrorText = DAT_143071790;
        return Unknown1426c6340AccountPtr();
    }
    bnet::Unknown1426c6340TokenTemp_FUN_142650350 kAccessToken(kToken.FUN_142650140(), aiKind);
    bnet::UniquePtrTemp_FUN_1426c5ef0<bnet::Unknown1426c6340Account> spAccount(FUN_1426c5f90());
    bnet::Unknown1426c6340Account* pAccountInfo = spAccount.m_pObject;
    kId.FUN_1426629d0(pAccountInfo->acId);
    kUsername.FUN_142624c00(&pAccountInfo->kUsername);
    pAccountInfo->FUN_1426bf2a0(kAccessToken);
    return static_cast<Unknown1426c6340AccountPtr&&>(spAccount);
}
}   // namespace f4m_1426c6340

// @f4 0x1426c65f0
namespace f4m_1426c65f0 {
struct EscapedStringView
{
    const char* data;
    size_t length;
    EscapedStringView() : data(nullptr), length(0)
    {
    }
};
void UnescapeString(const EscapedStringView* view, void* output);
extern const char DAT_143071828[];
extern void (*DAT_1465a34c0)(void*);
namespace bnet
{
class ElementNode
{
public:
    int FUN_1426a0030(const char* key, EscapedStringView& view) const;
};
enum BNetError : uint64_t
{
    Success = 0,
    MissingAccountId = 0x2000000000005,
    InvalidCountry = 0x2000000000006
};
enum Country
{
    UnknownCountry = 237
};
template <class T, int Tag>
class Optional
{
public:
    void Set(T value)
    {
        if (m_hasData)
        {
            m_data = value;
        }
        else
        {
            ::new (static_cast<void*>(&m_data)) T(value);
            m_hasData = true;
        }
    }
private:
    union
    {
        T m_data;
    };
    bool m_hasData;
};
namespace _impl
{
template <class T>
class StdAllocator : public std::allocator<T>
{
public:
    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };
    T* allocate(size_t count);
    void deallocate(T* block, size_t)
    {
        DAT_1465a34c0(block);
    }
};
namespace _detail
{
template <class Char, unsigned Capacity, unsigned Alignment, unsigned Flags, class Allocator>
class FixedString
{
public:
    FixedString() : m_length(0)
    {
        m_inline[0] = '\0';
        m_dynamicBuffer.clear();
    }
    void PushBack(Char value)
    {
        Append(&value, 1);
    }
    const Char* c_str() const
    {
        return m_dynamicBuffer.capacity() != 0 ? &m_dynamicBuffer[0] : m_inline;
    }
private:
    void Append(const Char* text, size_t count);
    std::vector<Char, Allocator> m_dynamicBuffer;
    size_t m_length;
    Char m_inline[Capacity];
};
}
template <unsigned Capacity, unsigned Alignment, unsigned Flags, class Allocator>
class FixedString : public _detail::FixedString<char, Capacity, Alignment, Flags, Allocator>
{
};
typedef FixedString<32, 1, 1, StdAllocator<char> > AccountField;
typedef FixedString<64, 1, 1, StdAllocator<char> > CountryField;
typedef FixedString<512, 0, 0, StdAllocator<char> > ErrorMessage;
}
class ExternalAccountInfo
{
public:
    _impl::AccountField m_username;
    _impl::AccountField m_externalId;
    _impl::AccountField m_secondaryId;
    _impl::AccountField m_email;
    Optional<Country, 1> m_country;
};
class UserConverter
{
public:
    static void CreateExternalAccountInfo(const ElementNode& node, ExternalAccountInfo& info,
                                          BNetError& error, _impl::ErrorMessage& message);
};
}
ptrdiff_t FUN_142625100(const char* escape, int length, bnet::_impl::CountryField* output);
char FUN_14260e980(unsigned char code);
bnet::Country FUN_1425ac5f0(const char* country);
void FUN_142694bc0(bnet::_impl::ErrorMessage* message, const char* format, ...);
inline void UnescapeString(const EscapedStringView& view, bnet::_impl::CountryField& country)
{
    const char* end = view.data + view.length;
    bool escaped = false;
    if (view.data != end)
    {
        for (const char* current = view.data; current != end; ++current)
        {
            char value;
            if (escaped)
            {
                const unsigned char code = *current;
                if (code == 'u')
                {
                    const ptrdiff_t consumed = FUN_142625100(current - 1, 6, &country);
                    current += consumed - 2;
                    escaped = false;
                    continue;
                }
                escaped = false;
                value = FUN_14260e980(code);
            }
            else
            {
                value = *current;
                if (value == '\\')
                {
                    escaped = true;
                    continue;
                }
            }
            country.PushBack(value);
        }
        __nop();
    }
}
// src: STRING "CreateExternalAccountInfo"
struct NodeReader
{
    const bnet::ElementNode* pNode;
    NodeReader(const bnet::ElementNode& aNode) : pNode(&aNode) {}
    int Find(const char* key, EscapedStringView& view) const { return pNode->FUN_1426a0030(key, view); }
};
void bnet::UserConverter::CreateExternalAccountInfo(const ElementNode& node, ExternalAccountInfo& info,
                                                  BNetError& error, _impl::ErrorMessage& message)
{
    // Q14: Both paths set the result after the country buffer has been released.
    NodeReader reader(node);
    BNetError result;
    EscapedStringView view;
    if (reader.Find("external_account_id", view) == 0)
    {
        UnescapeString(&view, &info.m_externalId);
        view.data = nullptr;
        view.length = 0;
        if (reader.Find("external_username", view) == 0)
            UnescapeString(&view, &info.m_username);
        view.data = nullptr;
        view.length = 0;
        if (reader.Find("external_email", view) == 0)
            UnescapeString(&view, &info.m_email);
        _impl::AccountField& secondaryField = info.m_secondaryId;
        view.data = nullptr;
        view.length = 0;
        if (reader.Find("external_secondary_id", view) == 0)
            UnescapeString(&view, &secondaryField);
        {
            _impl::CountryField country;
            view.data = nullptr;
        view.length = 0;
            if (reader.Find("external_country", view) == 0)
            {
                UnescapeString(view, country);
                const Country countryCode = FUN_1425ac5f0(country.c_str());
                if (countryCode == UnknownCountry)
                {
                    error = InvalidCountry;
                    FUN_142694bc0(&message, DAT_143071828, country.c_str());
                }
                else
                {
                    info.m_country.Set(countryCode);
                }
            }
        }
        result = Success;
    }
    else
    {
        FUN_142694bc0(&message, "%s: \"%s\" not found in JSON",
                     "CreateExternalAccountInfo", "external_account_id");
        result = MissingAccountId;
    }
    error = result;
}
static_assert(sizeof(EscapedStringView) == 16, "escaped text");
static_assert(sizeof(bnet::_impl::CountryField) == 96, "country buffer");
static_assert(sizeof(bnet::_impl::AccountField) == 64, "account field");
static_assert(offsetof(bnet::ExternalAccountInfo, m_username) == 0, "user");
static_assert(offsetof(bnet::ExternalAccountInfo, m_externalId) == 0x40, "identifier");
static_assert(offsetof(bnet::ExternalAccountInfo, m_secondaryId) == 0x80, "secondary");
static_assert(offsetof(bnet::ExternalAccountInfo, m_email) == 0xc0, "email");
static_assert(offsetof(bnet::ExternalAccountInfo, m_country) == 0x100, "country");
static_assert(sizeof(bnet::Optional<bnet::Country, 1>) == 8, "optional country");
}   // namespace f4m_1426c65f0

// @f4 0x1426c6ee0
namespace f4m_1426c6ee0 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_1426c6ee0 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_1426c6ee0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_1426c6ee0 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_1426c6ee0() : ptr(0), len(0) {}
    ~NetStringBase_1426c6ee0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_1426c6ee0 : NetStringBase_1426c6ee0 {
    wchar_t buf[48];

    NetString48_1426c6ee0(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_1426c6ee0() {}
};

NetString2000_1426c6ee0 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_1426c6ee0& name, const NetString2000_1426c6ee0& val);

struct HttpRequest_1426c6ee0 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_1426c6ee0::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_1426c6ee0(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_1426c6ee0

// @f4 0x1426c6fc0
namespace f4m_1426c6fc0 {
struct BNetResponseData_1426c6fc0;


namespace bnet {
class BaseCallback;
template <class T>
class UniquePtr {
public:
    BNetResponseData_1426c6fc0* ptr;
    void* pad;
    UniquePtr(UniquePtr&& other) : ptr(other.ptr), pad(other.pad) { other.ptr = 0; other.pad = 0; }
    ~UniquePtr();
};
}

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_1426c6fc0;


struct BNetPayload_1426c6fc0 {
    uint8_t data[0x108];
};

struct BNetScopedData_1426c6fc0 {
    BNetPayload_1426c6fc0* ptr;
    void (*deleter)(void*);

    BNetScopedData_1426c6fc0(BNetPayload_1426c6fc0* p);
    ~BNetScopedData_1426c6fc0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_1426c6fc0 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData_1426c6fc0 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_1426c6fc0 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_1426c6fc0 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_1426c6fc0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    bnet::UniquePtr<bnet::BaseCallback> result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse_1426c6fc0(BNetHttpResponse_1426c6fc0* resp);
};

extern "C" {
extern void* (*DAT_1465a34b8)(size_t size);
void FUN_1426c7380(BNetHandler_1426c6fc0* self, BNetHttpResponse_1426c6fc0* resp);
uint32_t FUN_142682670(BNetHttpResponse_1426c6fc0* resp);
uint64_t FUN_142679c70(uint32_t status, uint32_t sub);
bool FUN_142682e30(BNetHttpResponse_1426c6fc0* resp);
void* FUN_142682760(BNetHttpResponse_1426c6fc0* resp);
int FUN_14269fb10(void* json, const char* key, void** outNode);
BNetPayload_1426c6fc0* FUN_1426c6b00(BNetPayload_1426c6fc0* self);
__declspec(noalias) void FUN_1426c6890(BNetScopedData_1426c6fc0* self, void* ptr) throw(...);
void FUN_1426c65f0(void* node, void* dst, uint64_t* errCode, BNetErrorBuf_1426c6fc0* errBuf);

}

inline BNetScopedData_1426c6fc0::BNetScopedData_1426c6fc0(BNetPayload_1426c6fc0* p) {
    FUN_1426c6890(this, p);
}



static inline BNetPayload_1426c6fc0* AllocPayload_1426c6fc0() {
    void* mem = DAT_1465a34b8(sizeof(BNetPayload_1426c6fc0));
    if (mem) {
        return FUN_1426c6b00(static_cast<BNetPayload_1426c6fc0*>(mem));
    }
    return 0;
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
bnet::UniquePtr<bnet::BaseCallback> BNetHandler_1426c6fc0::HandleResponse_1426c6fc0(BNetHttpResponse_1426c6fc0* resp) {
    FUN_1426c7380(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = FUN_142682670(resp);
    uint64_t errCode = FUN_142679c70(status, sub);
    if (FUN_142682e30(resp)) {
        return this->MakeError(errCode);
    }

    void* node;
    if (FUN_14269fb10(FUN_142682760(resp), "account", &node) != 0) {
        this->LogError("\"account\" not found in JSON");
        return this->MakeError(0x2000000000005ULL);
    }

    BNetScopedData_1426c6fc0 holder(AllocPayload_1426c6fc0());
    uint64_t parseErr;
    BNetErrorBuf_1426c6fc0 errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    BNetPayload_1426c6fc0* payload = holder.ptr;
    FUN_1426c65f0(node, payload, &parseErr, &errBuf);
    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }

    BNetResponseData_1426c6fc0* res = this->result.ptr;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    BNetPayload_1426c6fc0* tmpPtr = res->data.ptr;
    res->data.ptr = payload;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    this->result.ptr->statusCode = errCode;
    return static_cast<bnet::UniquePtr<bnet::BaseCallback>&&>(this->result);
}
}   // namespace f4m_1426c6fc0
