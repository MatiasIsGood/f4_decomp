// src/f4staging/f4blk_142660000_7_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>

// @f4 0x142667600
namespace f4m_142667600 {
extern "C" {
    extern void (*DAT_1465a34c0)(void*);
    void FUN_142675480(void* ctx);
}

struct FixedString1800 {
    char* data;
    char* end;
    char* alloc;
    size_t size;
    char buf[1800];

    ~FixedString1800() {
        if (data) {
            DAT_1465a34c0(data);
        }
    }
    const char* c_str() const {
        return (alloc == data) ? buf : data;
    }
};

FixedString1800 FUN_142674d40(uint32_t id);
void FUN_142607250(void* ctx, const char* path);

// src: reasoned name 0x142667600
void BnetFetchById(void* ctx, uint32_t id)
{
    FUN_142675480(ctx);
    FUN_142607250(ctx, FUN_142674d40(id).c_str());
}
}   // namespace f4m_142667600

// @f4 0x142667b20
namespace f4m_142667b20 {
// src: reasoned from the request descriptor and callback arguments.
extern const void* DAT_1438ba7a0;
struct CbBase_142667a20;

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
namespace _impl
{
template <class T> class StdAllocator;
template <size_t Capacity, int A, int B, class Allocator> class FixedString;
}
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
                unsigned int flags, const CbBase_142667a20& callback, bool deferred);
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
class InlineString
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
    void Append(const InlineString<1800>& value);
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

    InlineString<1800> text;
};
}

// src: AccountQuickCreationInfo symbols and serialized field names.
class AccountQuickCreationInfo
{
public:
    _impl::InlineString<96> email;
    int country;
    int language;
    bool newsOffersOptIn;
    bool coppaCompliant;
    _impl::InlineString<64> username;
    _impl::LegalDocumentIds legalDocuments;
    bool verifyEmailFirst;
};

typedef Callback<_impl::FixedString<2000, 1, 1, _impl::StdAllocator<char> >, HttpResponseInfo> UpgradeCallback;

// src: RTTI.
class AccountUpgradeAnonymousToQuickRequest : public HttpRequest<UpgradeCallback>
{
public:
    AccountUpgradeAnonymousToQuickRequest(GlobalInfo& context, const void* session,
                                          const AccountQuickCreationInfo& account,
                                          const CbBase_142667a20& callback);
    ~AccountUpgradeAnonymousToQuickRequest();

private:
    _impl::JsonBuilder json;
};
}

void FUN_14267e8f0(bnet::AccountUpgradeAnonymousToQuickRequest* request);
void FUN_14267e8d0(bnet::AccountUpgradeAnonymousToQuickRequest* request, const char* contentType);
void FUN_14267e9b0(bnet::AccountUpgradeAnonymousToQuickRequest* request);
const char* FUN_1425df9b0(const void* session);   // the session token text
void FUN_142606a30(bnet::_impl::JsonBuilder* writer, const char* key, const char* value);
void FUN_14262b530(bnet::_impl::JsonBuilder* writer, const char* key, bool value);
void FUN_142675770(bnet::_impl::JsonBuilder* writer, const char* key);
void FUN_142675a40(bnet::_impl::JsonBuilder* writer);
void FUN_142675300(bnet::_impl::JsonBuilder* writer, const char* key);
bnet::_impl::JsonValueText FUN_142675140(bool value);
void FUN_1426072c0(bnet::_impl::JsonBuilder* writer, const char* text, size_t length);
void FUN_142676060(bnet::_impl::JsonBuilder* writer);

// src: fixed string diagnostic and JSON text append.
inline void bnet::_impl::JsonBuilder::Append(const InlineString<1800>& value)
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
// src: RTTI vtable name; 0x142667b20, the anonymous-to-quick upgrade sibling of BeamQuickCreationRequest
AccountUpgradeAnonymousToQuickRequest::AccountUpgradeAnonymousToQuickRequest(GlobalInfo& context,
                                                 const void* session,
                                                 const AccountQuickCreationInfo& account,
                                                 const CbBase_142667a20& callback)
    : HttpRequest<UpgradeCallback>(2, &context, DAT_1438ba7a0, 1, callback, false)
{
    FUN_14267e8f0(this);
    FUN_14267e8d0(this, DAT_1430501f8);
    FUN_14267e9b0(this);

    _impl::JsonBuilder& writer = json;
    writer.BeginObject();
    FUN_142606a30(&writer, "session_token", FUN_1425df9b0(session));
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
}   // namespace f4m_142667b20
