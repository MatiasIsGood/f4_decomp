// src/f4staging/f4blk_1426c0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>

// @f4 0x1426c71d0
namespace f4m_1426c71d0 {
extern const char DAT_142c4bb83[];
extern const char DAT_14305c60c[];
extern const char DAT_14305c608[];

void FUN_142675f20(void* writer);
void FUN_142606a30(void* writer, const char* key, const char* value);
void FUN_142675d90(void* writer, const char* key);
void FUN_142676060(void* writer);

struct Payload_1426c71d0
{
    uint8_t unk00[0x8];
    int scheme;          
    uint8_t unk0c[0x4];
    const char* tokenPtr;   
    uint8_t unk18[0x8];
    const char* tokenEnd;   
    uint8_t unk28[0x8];
    char tokenInline[0x10]; 
};

void FUN_1426c71d0(uint8_t* base, Payload_1426c71d0* payload)
{
    uint8_t* writer = base + 0x215d8;
    FUN_142675f20(writer);

    const char* schemeName;
    switch (payload->scheme)
    {
    case 0: schemeName = DAT_14305c608; break;
    case 1: schemeName = DAT_14305c60c; break;
    case 2: schemeName = "steam"; break;
    case 3: schemeName = "google"; break;
    default: schemeName = DAT_142c4bb83; break;
    }
    FUN_142606a30(writer, "scheme", schemeName);

    FUN_142675d90(writer, "payload");

    const char* token = payload->tokenPtr;
    if (payload->tokenEnd == token)
        token = payload->tokenInline;
    FUN_142606a30(writer, "token", token);

    FUN_142676060(writer);
    FUN_142676060(writer);
}
}   // namespace f4m_1426c71d0

// @f4 0x1426c7280
namespace f4m_1426c7280 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_1426c7280();
};

void* DataContainer::FUN_1426c7280()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_1426c7280

// @f4 0x1426c72a0
namespace f4m_1426c72a0 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_1426c72a0(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_1426c72a0

// @f4 0x1426c72c0
namespace f4m_1426c72c0 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_1426c72c0(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_1426c72c0

// @f4 0x1426c72d0
namespace f4m_1426c72d0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_1426c72d0(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_1426c72d0

// @f4 0x1426c72e0
namespace f4m_1426c72e0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_1426c72e0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1426c72e0

// @f4 0x1426c72f0
namespace f4m_1426c72f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_1426c72f0(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_1426c72f0

// @f4 0x1426c7300
namespace f4m_1426c7300 {
// Does nothing (an empty override or callback).
void FUN_1426c7300()
{
}
}   // namespace f4m_1426c7300

// @f4 0x1426c7310
namespace f4m_1426c7310 {
void FUN_14260caf0(void* apArg1);

void FUN_1426c7310(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_1426c7310

// @f4 0x1426c7340
namespace f4m_1426c7340 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_1426c69a0(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_1426c7340(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_1426c69a0(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_1426c7340

// @f4 0x1426c7370
namespace f4m_1426c7370 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_1426c7370(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_1426c7370

// @f4 0x1426c74d0
namespace f4m_1426c74d0 {
struct Obj {
    char m_pad_0x0[0x22660];
    void* m_value;
};

void FUN_1426c74d0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1426c74d0

// @f4 0x1426c74e0
namespace f4m_1426c74e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_1426c74e0(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_1426c74e0

// @f4 0x1426c74f0
namespace f4m_1426c74f0 {
struct CbBase_1426d9e70 { virtual ~CbBase_1426d9e70(); };
struct JsonWriter { void BeginObject(); };

namespace bnet {
class GlobalInfo; class User;
enum AuthScheme { AUTH_UNKNOWN = 0, AUTH_1, AUTH_2, AUTH_3 };
class SessionAuthResult; class HttpResponseInfo;
template<class T, class U> class Callback : public CbBase_1426d9e70 {};
struct SessionTokenRequest {
    SessionTokenRequest(void const*, void const*, CbBase_1426d9e70 const&);
    virtual ~SessionTokenRequest();
};
struct ErrorDetail { char pad0[8]; unsigned __int64 errorCode; unsigned char flag; };
struct ErrBox { ErrorDetail* p; };
struct ErrorState { char pad0[0xc60]; ErrorDetail detail; };
struct Account { char pad0[0x1f0]; unsigned __int64 clientIdLen; char clientId[8]; };

extern "C" char const DAT_142c4bb83[];
extern "C" char const DAT_14305c608[];
extern "C" char const DAT_14305c60c[];
extern "C" bool FUN_14267f810(void*);
extern "C" Account* FUN_14264bc40(void const*);
extern "C" char const* FUN_14259b740(char const*);
extern "C" void FUN_1425fc510(ErrorDetail*, char const*, char const*);
extern "C" void FUN_14267e760(void*);
extern "C" void FUN_14267e9b0(void*);
extern "C" void FUN_14267eda0(void*, void const*, int);
extern "C" void FUN_142606a30(JsonWriter*, char const*, void const*);
extern "C" char const* FUN_1425df9b0(void const*);
extern "C" void FUN_142676060(JsonWriter*);

class GameAccountLinkRequest : public SessionTokenRequest {
public:
    GameAccountLinkRequest(GlobalInfo const&, User const&, AuthScheme const&, char const*, Callback<SessionAuthResult, HttpResponseInfo> const&);
    virtual ~GameAccountLinkRequest();
private:
    char pad0[0x215d0];
    JsonWriter writer;
    char pad1[0x1068];
    ErrorState* errorState;
    char pad2[0x10];
    unsigned __int64 status;
    unsigned char flag;
};

// src: PDB 1.10.155
GameAccountLinkRequest::GameAccountLinkRequest(GlobalInfo const& info, User const& user, AuthScheme const& scheme, char const* token, Callback<SessionAuthResult, HttpResponseInfo> const& cb)
    : SessionTokenRequest(&info, "/game-account/link", cb)
{
    if (!FUN_14267f810(this) && FUN_14264bc40(&info)->clientIdLen == 0)
    {
        status = 0x1000000000002ull;
        ErrBox eb = { &errorState->detail };
        if (eb.p->errorCode == 0)
        {
            eb.p->errorCode = 0;
            eb.p->flag = 0;
            FUN_1425fc510(eb.p, "Missing OAuth client id", FUN_14259b740("Missing OAuth client id"));
        }
    }
    else
    {
        flag = 1;
        if (!FUN_14267f810(this))
            FUN_14267e760(this);
        FUN_14267e9b0(this);
        FUN_14267eda0(this, token, 0);
        writer.BeginObject();
        char const* s;
        switch (scheme) {
            case AUTH_UNKNOWN: s = DAT_14305c608; break;
            case AUTH_1: s = DAT_14305c60c; break;
            case AUTH_2: s = "steam"; break;
            case AUTH_3: s = "google"; break;
            default: s = DAT_142c4bb83; break;
        }
        FUN_142606a30(&writer, "scheme", s);
        FUN_142606a30(&writer, "target_session_token", FUN_1425df9b0(&user));
        if (FUN_14264bc40(&info)->clientIdLen != 0)
            FUN_142606a30(&writer, "client_id", &FUN_14264bc40(&info)->clientId);
        FUN_142676060(&writer);
    }
}

} // namespace bnet
}   // namespace f4m_1426c74f0

// @f4 0x1426c76c0
namespace f4m_1426c76c0 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426c76c0 {
    ~Member_1426c76c0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c76c0 {
    void* vftable;
    ~Base_1426c76c0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c76c0 : public Base_1426c76c0 {
    char unk08[0x215d0];
    Member_1426c76c0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c76c0();
};

// src: PDB 1.10.155
HttpRequest_1426c76c0::~HttpRequest_1426c76c0() {
    vftable = &DAT_14306ef38;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c76c0

// @f4 0x1426c7720
namespace f4m_1426c7720 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426c7720 {
    ~Member_1426c7720() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c7720 {
    void* vftable;
    ~Base_1426c7720() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c7720 : public Base_1426c7720 {
    char unk08[0x215d0];
    Member_1426c7720 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c7720() {
        vftable = &DAT_14306ef38;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c7720(HttpRequest_1426c7720* p, unsigned int flags) {
    p->~HttpRequest_1426c7720();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426c7720

// @f4 0x1426c77b0
namespace f4m_1426c77b0 {
struct CbBase_1426d9e70;

// src: RTTI
class JsonWriter
{
public:
    void BeginObject();

private:
    std::aligned_storage<8, 8>::type state;
};

// src: reasoned from the OAuth client identifier access
struct OAuthClientSettings
{
    std::aligned_storage<0x1f8, 8>::type settings;
    char clientId[1];
};

// src: reasoned from the empty message check and assignment
struct ErrorMessage
{
    char* buffer;
    size_t length;
    char firstCharacter;
};

// src: reasoned from the request's error message access
struct RequestError
{
    std::aligned_storage<0xc60, 8>::type details;
    ErrorMessage message;
};

namespace bnet
{
// src: reasoned from the selected and rejected token strings
class SessionToken;

// src: reasoned from the missing client identifier path
enum class RequestStatus : uint64_t
{
    MissingOAuthClientId = 0x1000000000002ULL
};

// src: RTTI
class SessionTokenRequest
{
public:
    SessionTokenRequest(const void* context, const void* endpoint,
                        const CbBase_1426d9e70& callback);
    virtual ~SessionTokenRequest();

protected:
    std::aligned_storage<0x215d0, 8>::type requestState;
    JsonWriter json;
    std::aligned_storage<0x1068, 8>::type responseState;
    RequestError* error;
    std::aligned_storage<0x10, 8>::type resultState;
    RequestStatus status;
};

// src: RTTI
class GameAccountLinkConflictResolveRequest : public SessionTokenRequest
{
public:
    GameAccountLinkConflictResolveRequest(const void* context,
                                          const SessionToken& selectedToken,
                                          const SessionToken& rejectedToken,
                                          const CbBase_1426d9e70& callback);
    virtual ~GameAccountLinkConflictResolveRequest();
};
}

OAuthClientSettings* FUN_14264bc40(const void* context);
bool FUN_14267f810(bnet::SessionTokenRequest* request);
void FUN_14267e760(bnet::SessionTokenRequest* request);
void FUN_14267e9b0(bnet::SessionTokenRequest* request);
const char* FUN_1425df9b0(const bnet::SessionToken& token);
void FUN_142606a30(JsonWriter* writer, const char* name, const char* value);
void FUN_142676060(JsonWriter* writer);
size_t FUN_14259b740(const char* text);
void FUN_1425fc510(ErrorMessage* message, const char* text, size_t length);

// src: RTTI and the game account link resolution endpoint
bnet::GameAccountLinkConflictResolveRequest::GameAccountLinkConflictResolveRequest(
    const void* context, const SessionToken& selectedToken, const SessionToken& rejectedToken,
    const CbBase_1426d9e70& callback)
    : SessionTokenRequest(context, "/game-account/link/resolve", callback)
{
    const char* clientId = FUN_14264bc40(context)->clientId;
    if (!FUN_14267f810(this) && !clientId[0])
    {
        status = RequestStatus::MissingOAuthClientId;
        ErrorMessage& message = error->message;
        if (!message.length)
        {
            message.length = 0;
            message.firstCharacter = '\0';
            const char* text = "Missing OAuth client id";
            FUN_1425fc510(&message, text, FUN_14259b740(text));
        }
    }
    else
    {
        if (!FUN_14267f810(this))
            FUN_14267e760(this);
        FUN_14267e9b0(this);
        json.BeginObject();
        FUN_142606a30(&json, "selected_token", FUN_1425df9b0(selectedToken));
        FUN_142606a30(&json, "rejected_token", FUN_1425df9b0(rejectedToken));
        if (clientId && clientId[0])
            FUN_142606a30(&json, "client_id", clientId);
        FUN_142676060(&json);
    }
}
}   // namespace f4m_1426c77b0

// @f4 0x1426c7920
namespace f4m_1426c7920 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426c7920 {
    ~Member_1426c7920() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c7920 {
    void* vftable;
    ~Base_1426c7920() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c7920 : public Base_1426c7920 {
    char unk08[0x215d0];
    Member_1426c7920 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c7920();
};

// src: PDB 1.10.155
HttpRequest_1426c7920::~HttpRequest_1426c7920() {
    vftable = &DAT_14306ef38;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c7920

// @f4 0x1426c7980
namespace f4m_1426c7980 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426c7980 {
    ~Member_1426c7980() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c7980 {
    void* vftable;
    ~Base_1426c7980() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c7980 : public Base_1426c7980 {
    char unk08[0x215d0];
    Member_1426c7980 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c7980() {
        vftable = &DAT_14306ef38;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c7980(HttpRequest_1426c7980* p, unsigned int flags) {
    p->~HttpRequest_1426c7980();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426c7980

// @f4 0x1426c7a00
namespace f4m_1426c7a00 {
struct CbBase_1426d9e70;

// src: RTTI
class JsonWriter
{
public:
    void BeginObject();

private:
    std::aligned_storage<8, 8>::type state;
};

// src: reasoned from the OAuth client identifier access
struct OAuthClientSettings
{
    std::aligned_storage<0x1f8, 8>::type settings;
    char clientId[1];
};

// src: reasoned from the empty message check and assignment
struct ErrorMessage
{
    char* buffer;
    size_t length;
    char firstCharacter;
};

// src: reasoned from the request's error message access
struct RequestError
{
    std::aligned_storage<0xc60, 8>::type details;
    ErrorMessage message;
};

namespace bnet
{
// src: reasoned from the selected and rejected token strings
class SessionToken;

// src: reasoned from the missing client identifier path
enum class RequestStatus : uint64_t
{
    MissingOAuthClientId = 0x1000000000002ULL
};

// src: RTTI
class SessionTokenRequest
{
public:
    SessionTokenRequest(const void* context, const void* endpoint,
                        const CbBase_1426d9e70& callback);
    virtual ~SessionTokenRequest();

protected:
    std::aligned_storage<0x215d0, 8>::type requestState;
    JsonWriter json;
    std::aligned_storage<0x1068, 8>::type responseState;
    RequestError* error;
    std::aligned_storage<0x10, 8>::type resultState;
    RequestStatus status;
};

// src: RTTI
class GameAccountExternalLinkConflictResolveRequest : public SessionTokenRequest
{
public:
    GameAccountExternalLinkConflictResolveRequest(const void* context,
                                          const SessionToken& selectedToken,
                                          const SessionToken& rejectedToken,
                                          const CbBase_1426d9e70& callback);
    virtual ~GameAccountExternalLinkConflictResolveRequest();
};
}

OAuthClientSettings* FUN_14264bc40(const void* context);
bool FUN_14267f810(bnet::SessionTokenRequest* request);
void FUN_14267e760(bnet::SessionTokenRequest* request);
void FUN_14267e9b0(bnet::SessionTokenRequest* request);
const char* FUN_1425df9b0(const bnet::SessionToken& token);
void FUN_142606a30(JsonWriter* writer, const char* name, const char* value);
void FUN_142676060(JsonWriter* writer);
size_t FUN_14259b740(const char* text);
void FUN_1425fc510(ErrorMessage* message, const char* text, size_t length);

// src: RTTI and the game account external link resolution endpoint
bnet::GameAccountExternalLinkConflictResolveRequest::GameAccountExternalLinkConflictResolveRequest(
    const void* context, const SessionToken& selectedToken, const SessionToken& rejectedToken,
    const CbBase_1426d9e70& callback)
    : SessionTokenRequest(context, "/game-account/external-link/resolve", callback)
{
    const char* clientId = FUN_14264bc40(context)->clientId;
    if (!FUN_14267f810(this) && !clientId[0])
    {
        status = RequestStatus::MissingOAuthClientId;
        ErrorMessage& message = error->message;
        if (!message.length)
        {
            message.length = 0;
            message.firstCharacter = '\0';
            const char* text = "Missing OAuth client id";
            FUN_1425fc510(&message, text, FUN_14259b740(text));
        }
    }
    else
    {
        if (!FUN_14267f810(this))
            FUN_14267e760(this);
        FUN_14267e9b0(this);
        json.BeginObject();
        FUN_142606a30(&json, "selected_token", FUN_1425df9b0(selectedToken));
        FUN_142606a30(&json, "rejected_token", FUN_1425df9b0(rejectedToken));
        if (clientId && clientId[0])
            FUN_142606a30(&json, "client_id", clientId);
        FUN_142676060(&json);
    }
}
}   // namespace f4m_1426c7a00

// @f4 0x1426c7b70
namespace f4m_1426c7b70 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426c7b70 {
    ~Member_1426c7b70() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c7b70 {
    void* vftable;
    ~Base_1426c7b70() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c7b70 : public Base_1426c7b70 {
    char unk08[0x215d0];
    Member_1426c7b70 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c7b70();
};

// src: PDB 1.10.155
HttpRequest_1426c7b70::~HttpRequest_1426c7b70() {
    vftable = &DAT_14306ef38;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c7b70

// @f4 0x1426c7bd0
namespace f4m_1426c7bd0 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426c7bd0 {
    ~Member_1426c7bd0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c7bd0 {
    void* vftable;
    ~Base_1426c7bd0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c7bd0 : public Base_1426c7bd0 {
    char unk08[0x215d0];
    Member_1426c7bd0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c7bd0() {
        vftable = &DAT_14306ef38;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c7bd0(HttpRequest_1426c7bd0* p, unsigned int flags) {
    p->~HttpRequest_1426c7bd0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426c7bd0

// @f4 0x1426c7c50
namespace f4m_1426c7c50 {
struct CbBase_1426d9e70;

class JsonWriter {
public:
    void BeginObject();
};

// A string with its characters in place: the length at +8 and room for 511 characters from +0x10.
struct FixedString512 {
    void* unk00;
    size_t uiLength;
    char acBuffer[0x200];

    void Clear() {
        uiLength = 0;
        acBuffer[0] = '\0';
    }
    void Assign(const char* apText);
};

size_t FUN_14259b740(const char* apText);                                      // length of a C string (0 when empty)
void FUN_1425fc510(FixedString512* apString, const char* apText, size_t auiLength); // appends to a FixedString

inline void FixedString512::Assign(const char* apText) {
    Clear();
    FUN_1425fc510(this, apText, FUN_14259b740(apText));
}

void FUN_142606a30(JsonWriter* apWriter, const char* apKey, const char* apValue);   // writes "key": "value"
void FUN_142676060(JsonWriter* apWriter);
int FUN_14264bbd0(const void* apContext);       // the context's language
char* FUN_14264bc40(const void* apContext);     // the context's client settings
int RemapCodes8And11(int aiLanguage);
const char* FUN_1425acaf0(int aiLanguage);      // the language's code

namespace bnet {

class SessionTokenRequest {
public:
    SessionTokenRequest(const void* apContext, const void* apPath, const CbBase_1426d9e70& arCallback);
    virtual ~SessionTokenRequest();

protected:
    // Fields of the HTTP request base that this constructor uses; the layout before them is not known yet.
    JsonWriter& Json() { return *reinterpret_cast<JsonWriter*>(reinterpret_cast<char*>(this) + 0x215d8); }
    char* ResponseInfo() { return *reinterpret_cast<char**>(reinterpret_cast<char*>(this) + 0x22648); }
    uint64_t& Result() { return *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 0x22660); }
};

class GameAccountAuthenticationRequest : public SessionTokenRequest {
public:
    GameAccountAuthenticationRequest(const void* apContext, const char* apUsername, const char* apPassword,
                                     const char* apUnused, const CbBase_1426d9e70& arCallback);
    virtual ~GameAccountAuthenticationRequest();
};

}  // namespace bnet

bool FUN_14267f810(bnet::GameAccountAuthenticationRequest* apRequest);
void FUN_14267e760(bnet::GameAccountAuthenticationRequest* apRequest);
void FUN_14267e9b0(bnet::GameAccountAuthenticationRequest* apRequest);

// src: reasoned name 0x1426c7c50: the constructor that stores GameAccountAuthenticationRequest's vftable (named in the
// shared map), shaped like SessionAuthRequest's. It posts the username, password, the configured client id and the
// language to /game-account/login.
bnet::GameAccountAuthenticationRequest::GameAccountAuthenticationRequest(const void* apContext, const char* apUsername,
                                                                         const char* apPassword, const char* apUnused,
                                                                         const CbBase_1426d9e70& arCallback)
    : SessionTokenRequest(apContext, "/game-account/login", arCallback) {
    if (!FUN_14267f810(this) && reinterpret_cast<FixedString512*>(FUN_14264bc40(apContext) + 0x1e8)->uiLength == 0) {
        Result() = 0x1000000000002;
        if (reinterpret_cast<FixedString512*>(ResponseInfo() + 0xc60)->uiLength == 0)
            reinterpret_cast<FixedString512*>(ResponseInfo() + 0xc60)->Assign("Missing OAuth client id");
        return;
    }
    FUN_14267e760(this);
    FUN_14267e9b0(this);
    JsonWriter& rJson = Json();
    rJson.BeginObject();
    FUN_142606a30(&rJson, "username", apUsername);
    FUN_142606a30(&rJson, "password", apPassword);
    if (reinterpret_cast<FixedString512*>(FUN_14264bc40(apContext) + 0x1e8)->uiLength != 0)
        FUN_142606a30(&rJson, "client_id", reinterpret_cast<FixedString512*>(FUN_14264bc40(apContext) + 0x1e8)->acBuffer);
    FUN_142606a30(&rJson, "language", FUN_1425acaf0(RemapCodes8And11(FUN_14264bbd0(apContext))));
    FUN_142676060(&rJson);
}
}   // namespace f4m_1426c7c50

// @f4 0x1426c7dd0
namespace f4m_1426c7dd0 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426c7dd0 {
    ~Member_1426c7dd0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c7dd0 {
    void* vftable;
    ~Base_1426c7dd0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c7dd0 : public Base_1426c7dd0 {
    char unk08[0x215d0];
    Member_1426c7dd0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c7dd0();
};

// src: PDB 1.10.155
HttpRequest_1426c7dd0::~HttpRequest_1426c7dd0() {
    vftable = &DAT_14306ef38;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c7dd0

// @f4 0x1426c7e30
namespace f4m_1426c7e30 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426c7e30 {
    ~Member_1426c7e30() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c7e30 {
    void* vftable;
    ~Base_1426c7e30() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c7e30 : public Base_1426c7e30 {
    char unk08[0x215d0];
    Member_1426c7e30 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c7e30() {
        vftable = &DAT_14306ef38;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c7e30(HttpRequest_1426c7e30* p, unsigned int flags) {
    p->~HttpRequest_1426c7e30();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426c7e30

// @f4 0x1426c7eb0
namespace f4m_1426c7eb0 {
struct CbBase_1426d9e70;
struct WRef { void* p; };
struct ErrorText { char* data; size_t length; char local[16]; };
struct SessionError { char state[0xc60]; ErrorText message; };
bool FUN_14267f810(void*);
size_t FUN_14259b740(const char*);
void FUN_1425fc510(ErrorText*,const char*,size_t);
void FUN_14267e760(void*);
void FUN_14267e9b0(void*);
void FUN_142675f20(void*);
void FUN_142606a30(void*,const char*,const char*);
void FUN_142676060(void*);
int FUN_1425ac9f0(int);
const char* FUN_1425acaf0(int);
extern const char DAT_14305c608[], DAT_14305c60c[], DAT_142c4bb83[];
extern unsigned char DAT_143072038[];
struct ExternalCredentials { void* provider; unsigned scheme; const char* token; size_t length; const char* inlineMarker; size_t capacity; char inlineToken[16]; };
struct OptionalLanguage { int code; bool present; OptionalLanguage(const OptionalLanguage& other):code(other.code),present(other.present) {} ~OptionalLanguage() { if (present) present=false; } };
namespace bnet {
class SessionTokenRequest {
public:
    SessionTokenRequest(const void*,const void*,const CbBase_1426d9e70&);
    virtual ~SessionTokenRequest();
protected:
    char requestData[0x215d0];
    char payload[0x1070];
    SessionError* error;
    char responseData[16];
    unsigned __int64 status;
};
class SessionExternalAuthRequest_1426c7eb0 : public SessionTokenRequest {
public:
    SessionExternalAuthRequest_1426c7eb0(const void*, const ExternalCredentials&,const char*,const void*,OptionalLanguage,const CbBase_1426d9e70&);
};
SessionExternalAuthRequest_1426c7eb0::SessionExternalAuthRequest_1426c7eb0(const void* session,const ExternalCredentials& credentials,const char* clientId,const void*,OptionalLanguage language,const CbBase_1426d9e70& callback)
: SessionTokenRequest(session,"/game-account/external-login",callback) {
    *(void**)this = (void*)DAT_143072038;
    if (FUN_14267f810(this) || *clientId) {
        FUN_14267e760(this);
        FUN_14267e9b0(this);
        WRef writer={(void*)payload};
        FUN_142675f20(writer.p);
        const char* scheme;
        switch(credentials.scheme) {
        case 0: scheme=DAT_14305c608; break;
        case 1: scheme=DAT_14305c60c; break;
        case 2: scheme="steam"; break;
        case 3: scheme="google"; break;
        default: scheme=DAT_142c4bb83; break;
        }
        FUN_142606a30(writer.p,"scheme",scheme);
        FUN_142606a30(writer.p,"token",credentials.inlineMarker==credentials.token ? credentials.inlineToken : credentials.token);
        if (clientId && *clientId) FUN_142606a30(writer.p,"client_id",clientId);
        if (language.present) FUN_142606a30(writer.p,"language",FUN_1425acaf0(FUN_1425ac9f0(language.code)));
        FUN_142676060(writer.p);
    } else {
        status = 0x1000000000002ull;
        ErrorText& message=error->message;
        if (!message.length) {
            message.length=0;
            message.local[0]=0;
            FUN_1425fc510(&message,"Missing OAuth client id",FUN_14259b740("Missing OAuth client id"));
        }
    }
}
}
}   // namespace f4m_1426c7eb0
