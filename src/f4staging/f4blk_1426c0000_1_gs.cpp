// src/f4staging/f4blk_1426c0000_1_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>

// @f4 0x1426c1b50
namespace f4m_1426c1b50 {
// src: reasoned from the request descriptor and callback arguments.
extern const void* DAT_1438bc478;
struct CbBase_1426c1a50;

extern const char DAT_1430383c0[];
extern const char DAT_1430501f8[]; // src: "application/json"
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern void* DAT_1465a22c8;
extern void (*DAT_1465a34c0)(void*);

// src: reasoned from the code remapping before language serialization.
int RemapCodes8And11(int language);
const char* FUN_1425abaa0(int country);
const char* FUN_1425acaf0(int language);
size_t FUN_14259b740(const char* text);

// src: reasoned from the call for each document ID.
void BnetFetchById(void* writer, unsigned int documentId);

// src: known JsonWriter symbol.
class JsonWriter
{
public:
    void BeginObject();
};

namespace bnet
{
class BeamUserData;
class HttpResponseInfo;
struct GlobalInfo;
enum Platform { kPlatformUnknown };
template <class T> class UniquePtr;
template <class Result, class Response> class Callback;

// src: RTTI.
template <class CallbackType>
class HttpRequest
{
public:
    HttpRequest(unsigned int method, const void* context, const void* route,
                unsigned int flags, const CbBase_1426c1a50& callback, bool deferred);
    virtual ~HttpRequest();

private:
    // src: request state owned by the base constructor and destructor.
    std::aligned_storage<0x215d0, 8>::type requestState;
};

// src: Logger::Log symbol and the fixed string diagnostic.
enum LoggerSeverity { kWarning = 4 };
class BdkMemoryLogT;
class Logger
{
public:
    template <class LogType>
    static void Log(LoggerSeverity severity, const char* format, ...);
};

namespace _impl
{
// src: inline storage fallback and the fixed string diagnostic.
template <size_t Capacity>
class FixedString
{
public:
    const char* c_str() const
    {
        const char* text = first;
        if (capacityEnd == text)
            text = buffer;
        return text;
    }

    char* first;
    char* last;
    char* capacityEnd;
    size_t length;
    char buffer[Capacity];
};

// src: inline document ID storage and vector iteration.
class LegalDocumentIds
{
public:
    const unsigned int* begin() const
    {
        return heapBegin != heapEnd ? heapBegin : buffer;
    }

    const unsigned int* end() const
    {
        if (heapBegin != heapEnd)
            return heapBegin + size;
        return buffer + size;
    }

    unsigned int* heapBegin;
    unsigned int* heapEnd;
    unsigned int* capacityEnd;
    size_t size;
    unsigned int buffer[16];
};

// src: JsonBuilder::AddSeparator symbol.
class JsonBuilder : public JsonWriter
{
public:
    void AddSeparator();
    void Append(const FixedString<1800>& value);
};

// src: boolean serialization and ownership of its temporary string buffer.
class JsonValueText
{
public:
    ~JsonValueText()
    {
        if (text.first)
            DAT_1465a34c0(text.first);
    }

    FixedString<1800> text;
};
}

// src: AccountQuickCreationInfo symbols and serialized field names.
class AccountQuickCreationInfo
{
public:
    _impl::FixedString<96> email;
    int country;
    int language;
    bool newsOffersOptIn;
    bool coppaCompliant;
    _impl::FixedString<64> username;
    _impl::LegalDocumentIds legalDocuments;
    bool verifyEmailFirst;
};

typedef Callback<UniquePtr<BeamUserData>, HttpResponseInfo> BeamUserCallback;

// src: RTTI.
class BeamQuickCreationRequest : public HttpRequest<BeamUserCallback>
{
public:
    BeamQuickCreationRequest(GlobalInfo& context, const AccountQuickCreationInfo& account,
                             Platform platform, const CbBase_1426c1a50& callback);
    ~BeamQuickCreationRequest();

private:
    _impl::JsonBuilder json;
};
}

void FUN_14267e850(bnet::BeamQuickCreationRequest* request);
void FUN_14267e8f0(bnet::BeamQuickCreationRequest* request);
void FUN_14267e8d0(bnet::BeamQuickCreationRequest* request, const char* contentType);
void FUN_14267e7b0(bnet::BeamQuickCreationRequest* request);
void FUN_142606a30(bnet::_impl::JsonBuilder* writer, const char* key, const char* value);
void FUN_14262b530(bnet::_impl::JsonBuilder* writer, const char* key, bool value);
void FUN_142675770(bnet::_impl::JsonBuilder* writer, const char* key);
void FUN_142675a40(bnet::_impl::JsonBuilder* writer);
void FUN_142675300(bnet::_impl::JsonBuilder* writer, const char* key);
bnet::_impl::JsonValueText FUN_142675140(bool value);
void FUN_1426072c0(bnet::_impl::JsonBuilder* writer, const char* text, size_t length);
void FUN_142676060(bnet::_impl::JsonBuilder* writer);

// src: fixed string diagnostic and JSON text append.
inline void bnet::_impl::JsonBuilder::Append(const FixedString<1800>& value)
{
    const char* text = value.c_str();
    if (!text)
    {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= kWarning && DAT_1438b09d8 >= 0)
            Logger::Log<BdkMemoryLogT>(kWarning, DAT_1430383c0, "Appending FixedString with nullptr");
    }
    else
    {
        FUN_1426072c0(this, text, FUN_14259b740(text));
    }
}

namespace bnet
{
BeamQuickCreationRequest::BeamQuickCreationRequest(GlobalInfo& context,
                                                 const AccountQuickCreationInfo& account,
                                                 Platform, const CbBase_1426c1a50& callback)
    : HttpRequest<BeamUserCallback>(1, &context, DAT_1438bc478, 1, callback, false)
{
    FUN_14267e850(this);
    FUN_14267e8f0(this);
    FUN_14267e8d0(this, DAT_1430501f8);
    FUN_14267e7b0(this);

    _impl::JsonBuilder& writer = json;
    writer.BeginObject();
    FUN_142606a30(&writer, "email_address", account.email.c_str());
    FUN_142606a30(&writer, "country", FUN_1425abaa0(account.country));
    FUN_142606a30(&writer, "language", FUN_1425acaf0(RemapCodes8And11(account.language)));
    FUN_14262b530(&writer, "coppa_compliant", account.coppaCompliant);
    FUN_14262b530(&writer, "news_offers_opt_in", account.newsOffersOptIn);

    if (account.username.length > 0)
        FUN_142606a30(&writer, "username", account.username.c_str());

    if (account.legalDocuments.size != 0)
    {
        FUN_142675770(&writer, "legal_document_ids");
        const unsigned int* document = account.legalDocuments.begin();
        const unsigned int* end = account.legalDocuments.end();
        for (; document != end; ++document)
            BnetFetchById(&writer, *document);
        FUN_142675a40(&writer);
    }

    const bool verifyEmailFirst = account.verifyEmailFirst;
    writer.AddSeparator();
    FUN_142675300(&writer, "verify_email_first");
    writer.Append(FUN_142675140(verifyEmailFirst).text);
    FUN_142676060(&writer);
}
}
}   // namespace f4m_1426c1b50

// @f4 0x1426c1fd0
namespace f4m_1426c1fd0 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_1426c1fd0 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_1426c1fd0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_1426c1fd0 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_1426c1fd0() : ptr(0), len(0) {}
    ~NetStringBase_1426c1fd0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_1426c1fd0 : NetStringBase_1426c1fd0 {
    wchar_t buf[48];

    NetString48_1426c1fd0(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_1426c1fd0() {}
};

NetString2000_1426c1fd0 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_1426c1fd0& name, const NetString2000_1426c1fd0& val);

struct HttpRequest_1426c1fd0 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_1426c1fd0::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_1426c1fd0(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_1426c1fd0
