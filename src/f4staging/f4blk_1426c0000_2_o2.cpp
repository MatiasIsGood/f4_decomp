// src/f4staging/f4blk_1426c0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1426c2250
namespace f4m_1426c2250 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_1426c2250();
};

void* DataContainer::FUN_1426c2250()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_1426c2250

// @f4 0x1426c2270
namespace f4m_1426c2270 {
struct AddFingerprintRequest;
struct Object2;

struct AddFingerprintRequest
{
    uint8_t pad0[0x22648];
    Object2* m22648;
};

struct Object2
{
    uint8_t pad0[0x258];
    unsigned char m248;
};

extern char DAT_143070480[];
extern char DAT_14305c3a0[];
extern char DAT_143059ea8[];

const char* FUN_14267f480(AddFingerprintRequest*, int, void*);

const char* FUN_1426c2270(AddFingerprintRequest* apArg1, int apArg2, void* apArg3)
{
    bool is199 = false;
    switch (apArg2)
    {
    case 0x190:
        return DAT_143059ea8;
    case 0x191:
        return DAT_14305c3a0;
    case 0x199:
        is199 = true;
        break;
    }
    if (is199)
    {
        return DAT_143070480;
    }
    if (apArg1->m22648 != 0)
    {
        return (const char*)((uint8_t*)apArg1->m22648 + 0x258);
    }
    return FUN_14267f480(apArg1, apArg2, apArg3);
}
}   // namespace f4m_1426c2270

// @f4 0x1426c22c0
namespace f4m_1426c22c0 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_1426c22c0(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_1426c22c0

// @f4 0x1426c22e0
namespace f4m_1426c22e0 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_1426c22e0(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_1426c22e0

// @f4 0x1426c22f0
namespace f4m_1426c22f0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_1426c22f0(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_1426c22f0

// @f4 0x1426c2300
namespace f4m_1426c2300 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_1426c2300(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1426c2300

// @f4 0x1426c2310
namespace f4m_1426c2310 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_1426c2310(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_1426c2310

// @f4 0x1426c2320
namespace f4m_1426c2320 {
void FUN_14260caf0(void* apArg1);

void FUN_1426c2320(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_1426c2320

// @f4 0x1426c2350
namespace f4m_1426c2350 {
// Stand-in for the object holding the pointer at +0x28.
struct SlotTarget28 {
    void* unk00;    // +0x00
    void* unk08;    // +0x08
    void* unk10;    // +0x10
    void* unk18;    // +0x18
    void* unk20;    // +0x20
    void* ptr28;    // +0x28
};

void FUN_1426c2350(SlotTarget28* self, void* value)
{
    self->ptr28 = value;
}
}   // namespace f4m_1426c2350

// @f4 0x1426c2360
namespace f4m_1426c2360 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_1426c1a20(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_1426c2360(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_1426c1a20(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_1426c2360

// @f4 0x1426c23a0
namespace f4m_1426c23a0 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_1426c23a0(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_1426c23a0

// @f4 0x1426c2500
namespace f4m_1426c2500 {
void FUN_1426c2500(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_1426c2500

// @f4 0x1426c2510
namespace f4m_1426c2510 {
void* __cdecl FUN_1425fc200(void* destination, const void* source);

struct RequestPayloadHolder {
    __int64 unk0;
    __int64 unk8;
    __int64 unk10;
    __int64 unk18;
    __int64 unk20;
    __int64 unk28;
    __int64 payload;
};

// src: reasoned forwarder to the payload copy at 0x1425fc200
void* __cdecl ForwardRequestPayload(RequestPayloadHolder* holder, const void* source)
{
    return FUN_1425fc200(&holder->payload, source);
}
}   // namespace f4m_1426c2510

// @f4 0x1426c2520
namespace f4m_1426c2520 {
struct Object_1426c2520
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_1426c2520(const Object_1426c2520* object)
{
    return object->value;
}
}   // namespace f4m_1426c2520

// @f4 0x1426c2530
namespace f4m_1426c2530 {
// src: RTTI (??_7AnonymousAuthRequest@bnet@@6B@) + the "/login/anonymous" string.
// Builds the anonymous login request: the JSON body carries the account id, the client id when there is one, and the
// session's language. Without a client id (and no ready session) the request fails at once with an error message.

int RemapCodes8And11(int aiCode);

namespace bnet
{
    class Session;
    class AnonymousAuthCallback;

    // bnet::BNetError is 64 bits wide.
    enum BNetError : __int64
    {
        BNET_ERROR_MISSING_CLIENT_ID = 0x1000000000002
    };

    size_t FUN_14259b740(const char* apString);     // string length

    // bnet::_impl::FixedString as used for error messages (reduced)
    class MessageString
    {
    public:
        bool empty() const { return m_uiLength == 0; }
        void clear()
        {
            m_uiLength = 0;
            m_acBuffer[0] = 0;
        }
        void FUN_1425fc510(const char* apText, size_t auiLength);   // assigns the text

        void* m_pHeap;           // 00
        uint64_t m_uiLength;     // 08
        char m_acBuffer[0x10];   // 10
    };

    // A request's error details (only the message string).
    struct ErrorInfo
    {
        char unk000[0xc60];
        MessageString kMessage;  // c60
    };

    class JsonWriter;
    void FUN_142675f20(JsonWriter* apThis);                                         // begins the body object
    void FUN_142606a30(JsonWriter* apThis, const char* apName, const char* apValue); // adds a string member
    void FUN_142676060(JsonWriter* apThis);                                         // ends the body object

    int FUN_14264bbd0(const Session* apSession);                     // the session's language id
    const char* FUN_1425acaf0(int aeLanguage);                       // the language id's code

    class BaseHttpRequest;
    class HttpRequestAnonymousAuth;
    void FUN_1426d9f70(HttpRequestAnonymousAuth* apThis, const Session* apSession, const char* apPath,
        const AnonymousAuthCallback& akCallback);
    void FUN_14267e9b0(BaseHttpRequest* apThis);
    bool FUN_14267f810(BaseHttpRequest* apThis);

    class __declspec(novtable) BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
    };

    class __declspec(novtable) HttpRequestAnonymousAuth : public BaseHttpRequest
    {
    public:
        HttpRequestAnonymousAuth(const Session* apSession, const char* apPath, const AnonymousAuthCallback& akCallback)
        {
            FUN_1426d9f70(this, apSession, apPath, akCallback);
        }

        char m_acRequest[0x215d8 - 0x8];
    };

    class AnonymousAuthRequest : public HttpRequestAnonymousAuth
    {
    public:
        AnonymousAuthRequest(const Session* apSession, const char* apAccountId, const char* apClientId,
            const char* apUnused, const AnonymousAuthCallback& akCallback);
        virtual ~AnonymousAuthRequest();

        JsonWriter& Body() { return *(JsonWriter*)m_acBody; }

        void Fail(BNetError aeError, const char* apMessage)
        {
            m_eError = aeError;
            ErrorInfo* pInfo = m_pErrorInfo;
            if (pInfo->kMessage.empty())
            {
                pInfo->kMessage.clear();
                pInfo->kMessage.FUN_1425fc510(apMessage, FUN_14259b740(apMessage));
            }
        }

        char m_acBody[0x22648 - 0x215d8];   // 215d8
        ErrorInfo* m_pErrorInfo;            // 22648
        char unk22650[0x10];
        BNetError m_eError;                 // 22660
    };

    AnonymousAuthRequest::AnonymousAuthRequest(const Session* apSession, const char* apAccountId,
        const char* apClientId, const char* apUnused, const AnonymousAuthCallback& akCallback) :
        HttpRequestAnonymousAuth(apSession, "/login/anonymous", akCallback)
    {
        if (!FUN_14267f810(this) && !*apClientId)
        {
            Fail(BNET_ERROR_MISSING_CLIENT_ID, "Missing OAuth client id");
            return;
        }
        FUN_14267e9b0(this);
        FUN_142675f20(&Body());
        FUN_142606a30(&Body(), "account_id", apAccountId);
        if (apClientId && *apClientId)
            FUN_142606a30(&Body(), "client_id", apClientId);
        FUN_142606a30(&Body(), "language", FUN_1425acaf0(RemapCodes8And11(FUN_14264bbd0(apSession))));
        FUN_142676060(&Body());
    }
}
}   // namespace f4m_1426c2530

// @f4 0x1426c2680
namespace f4m_1426c2680 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426c2680 {
    ~Member_1426c2680() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c2680 {
    void* vftable;
    ~Base_1426c2680() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c2680 : public Base_1426c2680 {
    char unk08[0x215d0];
    Member_1426c2680 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c2680();
};

// src: PDB 1.10.155
HttpRequest_1426c2680::~HttpRequest_1426c2680() {
    vftable = &DAT_14306ef38;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c2680

// @f4 0x1426c26e0
namespace f4m_1426c26e0 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426c26e0 {
    ~Member_1426c26e0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c26e0 {
    void* vftable;
    ~Base_1426c26e0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c26e0 : public Base_1426c26e0 {
    char unk08[0x215d0];
    Member_1426c26e0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c26e0() {
        vftable = &DAT_14306ef38;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c26e0(HttpRequest_1426c26e0* p, unsigned int flags) {
    p->~HttpRequest_1426c26e0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426c26e0

// @f4 0x1426c2760
namespace f4m_1426c2760 {
// src: RTTI (??_7SessionAnonymousAccountCreateRequest@bnet@@6B@) + the "/create-anonymous-account" string.
// Builds the HTTP request that creates an anonymous Bethesda.net account: the JSON body carries the session's
// language and, when the session has one, its client id.

namespace bnet
{
    class Session;
    class AnonymousAccountCallback;

    struct SessionConfig
    {
        char unk000[0x1f8];
        char acClientId[0x40];  // 1f8
    };

    class JsonWriter;
    void FUN_142675f20(JsonWriter* apThis);                                         // begins the body object
    void FUN_142606a30(JsonWriter* apThis, const char* apName, const char* apValue); // adds a string member
    void FUN_142676060(JsonWriter* apThis);                                         // ends the body object

    int FUN_14264bbd0(const Session* apSession);                     // the session's language id
    const char* FUN_1425acaf0(int aeLanguage);                       // the language id's code
    const SessionConfig* FUN_14264bc40(const Session* apSession);    // the session's configuration

    class BaseHttpRequest;
    class HttpRequestAnonymousAccount;
    void FUN_1426d9f70(HttpRequestAnonymousAccount* apThis, const Session* apSession, const char* apPath,
        const AnonymousAccountCallback& akCallback);
    void FUN_14267e9b0(BaseHttpRequest* apThis);

    class __declspec(novtable) BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
    };

    class __declspec(novtable) HttpRequestAnonymousAccount : public BaseHttpRequest
    {
    public:
        HttpRequestAnonymousAccount(const Session* apSession, const char* apPath, const AnonymousAccountCallback& akCallback)
        {
            FUN_1426d9f70(this, apSession, apPath, akCallback);
        }

        char m_acRequest[0x215d8 - 0x8];
    };

    class SessionAnonymousAccountCreateRequest : public HttpRequestAnonymousAccount
    {
    public:
        SessionAnonymousAccountCreateRequest(const Session* apSession, const AnonymousAccountCallback& akCallback);
        virtual ~SessionAnonymousAccountCreateRequest();

        JsonWriter& Body() { return *(JsonWriter*)m_acBody; }

        char m_acBody[0x40];  // 215d8
    };

    SessionAnonymousAccountCreateRequest::SessionAnonymousAccountCreateRequest(const Session* apSession,
        const AnonymousAccountCallback& akCallback) :
        HttpRequestAnonymousAccount(apSession, "/create-anonymous-account", akCallback)
    {
        FUN_14267e9b0(this);
        FUN_142675f20(&Body());
        FUN_142606a30(&Body(), "language", FUN_1425acaf0(FUN_14264bbd0(apSession)));
        if (FUN_14264bc40(apSession)->acClientId[0])
            FUN_142606a30(&Body(), "client_id", FUN_14264bc40(apSession)->acClientId);
        FUN_142676060(&Body());
    }
}
}   // namespace f4m_1426c2760

// @f4 0x1426c2830
namespace f4m_1426c2830 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426c2830 {
    ~Member_1426c2830() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c2830 {
    void* vftable;
    ~Base_1426c2830() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c2830 : public Base_1426c2830 {
    char unk08[0x215d0];
    Member_1426c2830 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c2830();
};

// src: PDB 1.10.155
HttpRequest_1426c2830::~HttpRequest_1426c2830() {
    vftable = &DAT_14306ef38;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c2830

// @f4 0x1426c2890
namespace f4m_1426c2890 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426c2890 {
    ~Member_1426c2890() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c2890 {
    void* vftable;
    ~Base_1426c2890() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c2890 : public Base_1426c2890 {
    char unk08[0x215d0];
    Member_1426c2890 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c2890() {
        vftable = &DAT_14306ef38;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c2890(HttpRequest_1426c2890* p, unsigned int flags) {
    p->~HttpRequest_1426c2890();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426c2890

// @f4 0x1426c2bb0
namespace f4m_1426c2bb0 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426c2bb0 {
    ~Member_1426c2bb0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c2bb0 {
    void* vftable;
    ~Base_1426c2bb0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c2bb0 : public Base_1426c2bb0 {
    char unk08[0x215d0];
    Member_1426c2bb0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c2bb0();
};

// src: PDB 1.10.155
HttpRequest_1426c2bb0::~HttpRequest_1426c2bb0() {
    vftable = &DAT_14306ef38;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c2bb0

// @f4 0x1426c2c10
namespace f4m_1426c2c10 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426c2c10 {
    ~Member_1426c2c10() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c2c10 {
    void* vftable;
    ~Base_1426c2c10() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c2c10 : public Base_1426c2c10 {
    char unk08[0x215d0];
    Member_1426c2c10 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c2c10() {
        vftable = &DAT_14306ef38;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c2c10(HttpRequest_1426c2c10* p, unsigned int flags) {
    p->~HttpRequest_1426c2c10();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426c2c10

// @f4 0x1426c2c90
namespace f4m_1426c2c90 {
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

class SessionAuthRequest : public SessionTokenRequest {
public:
    SessionAuthRequest(const void* apContext, const char* apUsername, const char* apPassword, const char* apClientId,
                       const char* apUnused, const CbBase_1426d9e70& arCallback);
    virtual ~SessionAuthRequest();
};

}  // namespace bnet

bool FUN_14267f810(bnet::SessionAuthRequest* apRequest);
void FUN_14267e760(bnet::SessionAuthRequest* apRequest);
void FUN_14267e9b0(bnet::SessionAuthRequest* apRequest);

// src: reasoned name 0x1426c2c90: the constructor that stores SessionAuthRequest's vftable (named in the shared map),
// shaped like its sibling SessionExternalAuthRequest's. It posts the username, password, client id and language to /login.
bnet::SessionAuthRequest::SessionAuthRequest(const void* apContext, const char* apUsername, const char* apPassword,
                                             const char* apClientId, const char* apUnused,
                                             const CbBase_1426d9e70& arCallback)
    : SessionTokenRequest(apContext, "/login", arCallback) {
    if (!FUN_14267f810(this) && *apClientId == '\0') {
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
    if (apClientId && *apClientId)
        FUN_142606a30(&rJson, "client_id", apClientId);
    FUN_142606a30(&rJson, "language", FUN_1425acaf0(RemapCodes8And11(FUN_14264bbd0(apContext))));
    FUN_142676060(&rJson);
}
}   // namespace f4m_1426c2c90

// @f4 0x1426c2e10
namespace f4m_1426c2e10 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426c2e10 {
    ~Member_1426c2e10() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c2e10 {
    void* vftable;
    ~Base_1426c2e10() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c2e10 : public Base_1426c2e10 {
    char unk08[0x215d0];
    Member_1426c2e10 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c2e10();
};

// src: PDB 1.10.155
HttpRequest_1426c2e10::~HttpRequest_1426c2e10() {
    vftable = &DAT_14306ef38;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c2e10

// @f4 0x1426c2e70
namespace f4m_1426c2e70 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426c2e70 {
    ~Member_1426c2e70() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c2e70 {
    void* vftable;
    ~Base_1426c2e70() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c2e70 : public Base_1426c2e70 {
    char unk08[0x215d0];
    Member_1426c2e70 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c2e70() {
        vftable = &DAT_14306ef38;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c2e70(HttpRequest_1426c2e70* p, unsigned int flags) {
    p->~HttpRequest_1426c2e70();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426c2e70

// @f4 0x1426c2ef0
namespace f4m_1426c2ef0 {
namespace bnet {

class BaseTarget_1426c2ef0 {};
class DerivedSource_1426c2ef0 : public BaseTarget_1426c2ef0 {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }

protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));

public:
    T* m_ptr;
    DeleterFn m_deleter;
};

} // namespace bnet

// Moves ownership from a derived bnet::UniquePtr to a base bnet::UniquePtr with a new deleter.
bnet::UniquePtr<bnet::BaseTarget_1426c2ef0> FUN_1426c2ef0(
    bnet::UniquePtr<bnet::DerivedSource_1426c2ef0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426c2ef0*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426c2ef0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426c2ef0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426c2ef0>(static_cast<bnet::BaseTarget_1426c2ef0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426c2ef0

// @f4 0x1426c2f20
namespace f4m_1426c2f20 {
struct Request1426c2f20;
// The completion callback.
void FUN_1425fbb30(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_1426c2ef0(Request1426c2f20* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1426c2f20 {
    Request1426c2f20* FUN_1426c2f20(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425fbb30 as its callback.
Request1426c2f20* Request1426c2f20::FUN_1426c2f20(void* name, void* unused, void* context)
{
    FUN_1426c2ef0(this, name, FUN_1425fbb30, context, 0);
    return this;
}
}   // namespace f4m_1426c2f20
