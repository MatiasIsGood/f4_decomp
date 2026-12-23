// src/f4staging/f4blk_1426c0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>

// @f4 0x1426c30a0
namespace f4m_1426c30a0 {
extern "C" {
    extern void* DAT_143070a58;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426c30a0 {
    ~Member_1426c30a0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c30a0 {
    void* vftable;
    ~Base_1426c30a0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c30a0 : public Base_1426c30a0 {
    char unk08[0x215d0];
    Member_1426c30a0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c30a0();
};

// src: PDB 1.10.155
HttpRequest_1426c30a0::~HttpRequest_1426c30a0() {
    vftable = &DAT_143070a58;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c30a0

// @f4 0x1426c3100
namespace f4m_1426c3100 {
extern "C" {
    extern void* DAT_143070a58;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426c3100 {
    ~Member_1426c3100() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c3100 {
    void* vftable;
    ~Base_1426c3100() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c3100 : public Base_1426c3100 {
    char unk08[0x215d0];
    Member_1426c3100 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c3100();
};

// src: PDB 1.10.155
HttpRequest_1426c3100::~HttpRequest_1426c3100() {
    vftable = &DAT_143070a58;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c3100

// @f4 0x1426c3160
namespace f4m_1426c3160 {
extern "C" {
    extern void* DAT_143070a58;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426c3160 {
    ~Member_1426c3160() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c3160 {
    void* vftable;
    ~Base_1426c3160() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c3160 : public Base_1426c3160 {
    char unk08[0x215d0];
    Member_1426c3160 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c3160();
};

// src: PDB 1.10.155
HttpRequest_1426c3160::~HttpRequest_1426c3160() {
    vftable = &DAT_143070a58;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c3160

// @f4 0x1426c31e0
namespace f4m_1426c31e0 {
extern "C" {
    extern void* DAT_143070a58;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426c31e0 {
    ~Member_1426c31e0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c31e0 {
    void* vftable;
    ~Base_1426c31e0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c31e0 : public Base_1426c31e0 {
    char unk08[0x215d0];
    Member_1426c31e0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c31e0() {
        vftable = &DAT_143070a58;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c31e0(HttpRequest_1426c31e0* p, unsigned int flags) {
    p->~HttpRequest_1426c31e0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426c31e0

// @f4 0x1426c3260
namespace f4m_1426c3260 {
extern "C" {
    extern void* DAT_143070a58;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426c3260 {
    ~Member_1426c3260() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c3260 {
    void* vftable;
    ~Base_1426c3260() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c3260 : public Base_1426c3260 {
    char unk08[0x215d0];
    Member_1426c3260 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c3260() {
        vftable = &DAT_143070a58;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c3260(HttpRequest_1426c3260* p, unsigned int flags) {
    p->~HttpRequest_1426c3260();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426c3260

// @f4 0x1426c32e0
namespace f4m_1426c32e0 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_1426c32e0();
};

void* DataContainer::FUN_1426c32e0()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_1426c32e0

// @f4 0x1426c3300
namespace f4m_1426c3300 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_1426c3300(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_1426c3300

// @f4 0x1426c3320
namespace f4m_1426c3320 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_1426c3320(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_1426c3320

// @f4 0x1426c3330
namespace f4m_1426c3330 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_1426c3330(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_1426c3330

// @f4 0x1426c3340
namespace f4m_1426c3340 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_1426c3340(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1426c3340

// @f4 0x1426c3350
namespace f4m_1426c3350 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_1426c3350(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_1426c3350

// @f4 0x1426c3360
namespace f4m_1426c3360 {
void FUN_14260caf0(void* apArg1);

void FUN_1426c3360(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_1426c3360

// @f4 0x1426c3390
namespace f4m_1426c3390 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_1426c3390(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_1426c3390

// @f4 0x1426c33a0
namespace f4m_1426c33a0 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_1426c2f20(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_1426c33a0(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_1426c2f20(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_1426c33a0

// @f4 0x1426c33e0
namespace f4m_1426c33e0 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_1426c33e0(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_1426c33e0

// @f4 0x1426c33f0
namespace f4m_1426c33f0 {
void FUN_1426c33f0(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_1426c33f0

// @f4 0x1426c3400
namespace f4m_1426c3400 {
struct Object_1426c3400
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_1426c3400(const Object_1426c3400* object)
{
    return object->value;
}
}   // namespace f4m_1426c3400

// @f4 0x1426c3410
namespace f4m_1426c3410 {
struct ExternalCredentials {
    void* provider;
    unsigned scheme;
    const char* token;
    size_t length;
    const char* inlineMarker;
    size_t capacity;
    char inlineToken[16];
};
extern void* DAT_1438bc720;
extern const char DAT_14305c608[], DAT_14305c60c[], DAT_142c4bb83[];
void FUN_14267e9b0(void*);
int FUN_14264bbd0(void*);
int RemapCodes8And11(int);
void FUN_142675f20(void*);
void FUN_142606a30(void*,const char*,const char*);
void FUN_142675d90(void*,const char*);
void FUN_142676060(void*);
const char* FUN_1425acaf0(int);
bool FUN_14264bd20(void*);
const char* FUN_14264bb50(void*);
namespace bnet {
class BeamAuthenticationRequest {
public:
    BeamAuthenticationRequest(void*,void*,void*);
    virtual ~BeamAuthenticationRequest();
protected:
    char requestState[0x215d0];
    char payload;
};
class BeamExternalAuthenticationRequest : public BeamAuthenticationRequest {
public:
    BeamExternalAuthenticationRequest(void*, const ExternalCredentials&, void*, void*);
};
// src: RTTI BeamExternalAuthenticationRequest
BeamExternalAuthenticationRequest::BeamExternalAuthenticationRequest(void* session, const ExternalCredentials& credentials, void*, void* context)
 : BeamAuthenticationRequest(session,DAT_1438bc720,context) {
    FUN_14267e9b0(this);
    int language = RemapCodes8And11(FUN_14264bbd0(session));
    FUN_142675f20(&payload);
    const char* scheme;
    switch(credentials.scheme) {
    case 0: scheme = DAT_14305c608; break;
    case 1: scheme = DAT_14305c60c; break;
    case 2: scheme = "steam"; break;
    case 3: scheme = "google"; break;
    default: scheme = DAT_142c4bb83; break;
    }
    FUN_142606a30(&payload,"scheme",scheme);
    FUN_142675d90(&payload,"payload");
    FUN_142606a30(&payload,"token",credentials.inlineMarker == credentials.token ? credentials.inlineToken : credentials.token);
    FUN_142676060(&payload);
    FUN_142606a30(&payload,"language",FUN_1425acaf0(RemapCodes8And11(language)));
    if (FUN_14264bd20(session)) FUN_142606a30(&payload,"format",FUN_14264bb50(session));
    FUN_142676060(&payload);
}
}
}   // namespace f4m_1426c3410

// @f4 0x1426c3570
namespace f4m_1426c3570 {
extern "C" {
    extern void* DAT_143070a58;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426c3570 {
    ~Member_1426c3570() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c3570 {
    void* vftable;
    ~Base_1426c3570() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c3570 : public Base_1426c3570 {
    char unk08[0x215d0];
    Member_1426c3570 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c3570();
};

// src: PDB 1.10.155
HttpRequest_1426c3570::~HttpRequest_1426c3570() {
    vftable = &DAT_143070a58;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c3570

// @f4 0x1426c35d0
namespace f4m_1426c35d0 {
extern "C" {
    extern void* DAT_143070a58;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426c35d0 {
    ~Member_1426c35d0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c35d0 {
    void* vftable;
    ~Base_1426c35d0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c35d0 : public Base_1426c35d0 {
    char unk08[0x215d0];
    Member_1426c35d0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c35d0() {
        vftable = &DAT_143070a58;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c35d0(HttpRequest_1426c35d0* p, unsigned int flags) {
    p->~HttpRequest_1426c35d0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426c35d0

// @f4 0x1426c3650
namespace f4m_1426c3650 {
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
int FUN_14264bbd0(const void*);
int RemapCodes8And11(int);
const char* FUN_1425acaf0(int);
extern const char DAT_14305c608[], DAT_14305c60c[], DAT_142c4bb83[];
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
class SessionExternalAuthRequest : public SessionTokenRequest {
public:
    SessionExternalAuthRequest(const void*, const ExternalCredentials&,const char*,const void*,OptionalLanguage,const CbBase_1426d9e70&);
};
// src: RTTI bnet::SessionExternalAuthRequest
SessionExternalAuthRequest::SessionExternalAuthRequest(const void* session,const ExternalCredentials& credentials,const char* clientId,const void*,OptionalLanguage language,const CbBase_1426d9e70& callback)
: SessionTokenRequest(session,"/external-login",callback) {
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
        if (language.present) FUN_142606a30(writer.p,"language",FUN_1425acaf0(RemapCodes8And11(language.code)));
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
}   // namespace f4m_1426c3650

// @f4 0x1426c3810
namespace f4m_1426c3810 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426c3810 {
    ~Member_1426c3810() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c3810 {
    void* vftable;
    ~Base_1426c3810() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c3810 : public Base_1426c3810 {
    char unk08[0x215d0];
    Member_1426c3810 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c3810();
};

// src: PDB 1.10.155
HttpRequest_1426c3810::~HttpRequest_1426c3810() {
    vftable = &DAT_14306ef38;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c3810

// @f4 0x1426c3870
namespace f4m_1426c3870 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426c3870 {
    ~Member_1426c3870() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c3870 {
    void* vftable;
    ~Base_1426c3870() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c3870 : public Base_1426c3870 {
    char unk08[0x215d0];
    Member_1426c3870 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c3870() {
        vftable = &DAT_14306ef38;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c3870(HttpRequest_1426c3870* p, unsigned int flags) {
    p->~HttpRequest_1426c3870();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426c3870

// @f4 0x1426c3900
namespace f4m_1426c3900 {
struct GlobalInfo;

struct JsonBuilder
{
    char m_json[4096];
    char m_editionStack[24];
};

struct _FUN_1426d9f70
{
    const void* const* vftable;
    char gap_08[0x215d0];

    ~_FUN_1426d9f70();
    _FUN_1426d9f70(GlobalInfo* info, const char* url, void* callback);
};

struct GameCodeAuthRequest : _FUN_1426d9f70
{
    JsonBuilder m_builder;

    GameCodeAuthRequest(GlobalInfo& info, char* code, char* clientId, void* callback);
};

extern const void* const DAT_143070e08[];

void FUN_142675f20(JsonBuilder* builder);
void FUN_142606a30(JsonBuilder* builder, const char* key, const char* value);
void FUN_142676060(JsonBuilder* builder);

// src: RTTI
GameCodeAuthRequest::GameCodeAuthRequest(GlobalInfo& info, char* code, char* clientId, void* callback)
    : _FUN_1426d9f70(&info, "/game-code-login", callback)
{
    vftable = DAT_143070e08;
    FUN_142675f20(&m_builder);
    FUN_142606a30(&m_builder, "code", code);

    if (clientId != 0 && *clientId != 0)
        FUN_142606a30(&m_builder, "client_id", clientId);

    FUN_142676060(&m_builder);
}
}   // namespace f4m_1426c3900

// @f4 0x1426c39b0
namespace f4m_1426c39b0 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426c39b0 {
    ~Member_1426c39b0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c39b0 {
    void* vftable;
    ~Base_1426c39b0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c39b0 : public Base_1426c39b0 {
    char unk08[0x215d0];
    Member_1426c39b0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c39b0();
};

// src: PDB 1.10.155
HttpRequest_1426c39b0::~HttpRequest_1426c39b0() {
    vftable = &DAT_14306ef38;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c39b0

// @f4 0x1426c3a10
namespace f4m_1426c3a10 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426c3a10 {
    ~Member_1426c3a10() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c3a10 {
    void* vftable;
    ~Base_1426c3a10() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c3a10 : public Base_1426c3a10 {
    char unk08[0x215d0];
    Member_1426c3a10 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c3a10() {
        vftable = &DAT_14306ef38;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c3a10(HttpRequest_1426c3a10* p, unsigned int flags) {
    p->~HttpRequest_1426c3a10();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426c3a10

// @f4 0x1426c3bf0
namespace f4m_1426c3bf0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1426c3c70(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1426c3bf0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1426c3c70);
}
}   // namespace f4m_1426c3bf0

// @f4 0x1426c3c30
namespace f4m_1426c3c30 {
extern "C" void* DAT_1465a34c0;

struct FUN_1426c3c30_Struct {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void FUN_1426c3c30(FUN_1426c3c30_Struct* self)
{
    if (self == nullptr) {
        return;
    }
    void* p = self->unk00;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self);
}
}   // namespace f4m_1426c3c30

// @f4 0x1426c3c70
namespace f4m_1426c3c70 {
extern "C" void* DAT_1465a34c0;

struct FUN_1426c3c30_Struct {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void FUN_1426c3c70(FUN_1426c3c30_Struct* self)
{
    if (self == nullptr) {
        return;
    }
    void* p = self->unk00;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self);
}
}   // namespace f4m_1426c3c70

// @f4 0x1426c3cb0
namespace f4m_1426c3cb0 {
extern void* (*DAT_1465a34b8)(size_t);
struct FixedString_1426501b0 {
 char* data; char* end; char* capacity; unsigned __int64 length; char local[0x450];
 FixedString_1426501b0(FixedString_1426501b0&&);
 ~FixedString_1426501b0();
};
struct StringValue {
 FixedString_1426501b0 text; unsigned int type;
 StringValue(StringValue&& other):text(static_cast<FixedString_1426501b0&&>(other.text)),type(other.type){}
};
struct StringOption:public StringValue {
 bool enabled;
 StringOption(StringValue&& other,const bool& option):StringValue(static_cast<StringValue&&>(other)),enabled(option){}
};
StringOption* FUN_1426c3cb0(StringValue&& value,const bool& enabled) {
 return new(DAT_1465a34b8(0x480)) StringOption(static_cast<StringValue&&>(value),enabled);
}
}   // namespace f4m_1426c3cb0

// @f4 0x1426c3d30
namespace f4m_1426c3d30 {
struct MovePair_1426c3d30 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_1426c3d30& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_1426c3d30 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_1426c3d30 pair;

    void FUN_1426c3d30(MovePair_1426c3d30* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_1426c3d30::FUN_1426c3d30(MovePair_1426c3d30* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_1426c3d30

// @f4 0x1426c3d80
namespace f4m_1426c3d80 {
namespace bnet {

class BaseTarget_1426c3d80 {};
class DerivedSource_1426c3d80 : public BaseTarget_1426c3d80 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426c3d80> FUN_1426c3d80(
    bnet::UniquePtr<bnet::DerivedSource_1426c3d80>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426c3d80*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426c3d80> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426c3d80>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426c3d80>(static_cast<bnet::BaseTarget_1426c3d80*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426c3d80

// @f4 0x1426c3db0
namespace f4m_1426c3db0 {
extern const char DAT_1425fbb30[];
void FUN_1426c3d80(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_1426c3db0(void* self, void* input, const void*, uintptr_t key)
{
    FUN_1426c3d80(self, input, DAT_1425fbb30, key, 0);
    return self;
}
}   // namespace f4m_1426c3db0

// @f4 0x1426c3df0
namespace f4m_1426c3df0 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_1426c3df0;
void FUN_14260e0f0(SmallVec_1426c3df0* self, size_t cap);
void FUN_142610640(SmallVec_1426c3df0* self, const char* const* val);

struct SmallVec_1426c3df0 {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            FUN_142610640(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                FUN_14260e0f0(this, next);
                FUN_142610640(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot_1426c3df0 {
    uint8_t unk00[0x18];
    ~CbSlot_1426c3df0();
};

struct CbBase_1426c3df0 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_1426c3df0 Clone() const;
};

struct Member215d8_1426c3df0;
void FUN_142674c80(Member215d8_1426c3df0* self);
struct Member215d8_1426c3df0 {
    uint8_t unk00[0x1070];
    Member215d8_1426c3df0() { FUN_142674c80(this); }
    ~Member215d8_1426c3df0();
};

struct HttpRequestBase_1426c3df0;
void FUN_14267e320(HttpRequestBase_1426c3df0* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_1426c3df0 {
    virtual ~HttpRequestBase_1426c3df0();
    uint8_t unk08[0x1158];
    SmallVec_1426c3df0 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_1426c3df0(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_1426c4310 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class UpgradeTokenResult;
template <class Cb>
class HttpRequest : public HttpRequestBase_1426c3df0 {
public:
    Member215d8_1426c3df0 m_215d8;
    CbSlot_1426c3df0 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426c3df0& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::UpgradeTokenResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426c3df0& cb, bool a7)
    : HttpRequestBase_1426c3df0(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_1426c4310*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_1426c3df0

// @f4 0x1426c3f00
namespace f4m_1426c3f00 {
struct Object_1426c3f00 {
    char pad00[0x470];
    uint32_t id;  // 470
};
void FUN_1426501b0(Object_1426c3f00* object, void* argument);

// Initializes through FUN_1426501b0 and stores the id at +0x470.
Object_1426c3f00* FUN_1426c3f00(Object_1426c3f00* object, void* argument, uint32_t id)
{
    FUN_1426501b0(object, argument);
    object->id = id;
    return object;
}
}   // namespace f4m_1426c3f00

// @f4 0x1426c3f30
namespace f4m_1426c3f30 {
struct CbBase_1426c3df0;
extern const char* DAT_1438bc7d8;
struct RequestBodyWriter {
    void FUN_142675f20();
    void FUN_142606a30(const char* name, const char* value);
    void FUN_1426c3b50(const char* name, int value);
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
class UpgradeTokenResult;
typedef UniquePtr<UpgradeTokenResult> TokenUpgradeResultValue;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<TokenUpgradeResultValue,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_1426c3df0&, bool);
    virtual ~HttpRequest();
    void FUN_14267e850();
    void FUN_14267e8f0();
    void FUN_14267e8d0(const char*);
    void FUN_14267eca0(const void*, bool);
    void FUN_14267e9b0();
};
typedef HttpRequest<Callback<TokenUpgradeResultValue,HttpResponseInfo> > TokenUpgradeBase;
struct UpgradeDetails {
    int desiredTokenType;
    const char* username;
    const char* password;
    int securityQuestion;
    const char* securityAnswer;
};
const char* FUN_1426c47c0(int tokenType);
class TokenUpgradeRequest : public TokenUpgradeBase {
public:
    TokenUpgradeRequest(const void* service, const void* session, const UpgradeDetails& details, int, const CbBase_1426c3df0& callback);
private:
    unsigned char beforeWriter[0x215d8 - sizeof(TokenUpgradeBase)];
    RequestBodyWriter writer;
    unsigned char afterWriter[0x22668 - 0x215d8 - sizeof(RequestBodyWriter)];
    int desiredTokenType;
};
// src: TokenUpgradeRequest RTTI, the bound base constructor and its JSON field names.
TokenUpgradeRequest::TokenUpgradeRequest(const void* service, const void* session, const UpgradeDetails& details, int, const CbBase_1426c3df0& callback)
    : TokenUpgradeBase(1, service, DAT_1438bc7d8, 1, callback, false),
      desiredTokenType(details.desiredTokenType)
{
    FUN_14267e850();
    FUN_14267e8f0();
    FUN_14267e8d0("application/json");
    FUN_14267eca0(session, true);
    FUN_14267e9b0();
    writer.FUN_142675f20();
    writer.FUN_142606a30("desired_token_type", FUN_1426c47c0(details.desiredTokenType));
    writer.FUN_142606a30("username", details.username);
    writer.FUN_142606a30("password", details.password);
    writer.FUN_1426c3b50("security_question", details.securityQuestion);
    writer.FUN_142606a30("security_answer", details.securityAnswer);
    writer.FUN_142676060();
}
}
}   // namespace f4m_1426c3f30
