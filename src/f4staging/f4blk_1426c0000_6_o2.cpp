// src/f4staging/f4blk_1426c0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <memory>
#include <new>

// @f4 0x1426c6120
namespace f4m_1426c6120 {
extern uint64_t (*DAT_1465a34c0)(uint64_t);

void FUN_1426c6120(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x4c0);
    if (!(value131 == 0)) {
        DAT_1465a34c0(value131);
        *reinterpret_cast<uint64_t*>(arg1 + 0x4c0) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x4c8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x4d0) = static_cast<uint64_t>(0);
    }
    const uint64_t value541 = *reinterpret_cast<const uint64_t*>(arg1 + 0x478);
    if (!(value541 == 0)) {
        DAT_1465a34c0(value541);
        *reinterpret_cast<uint64_t*>(arg1 + 0x478) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x480) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x488) = static_cast<uint64_t>(0);
    }
    const uint64_t value931 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value931 == 0)) {
        DAT_1465a34c0(value931);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    }
}
}   // namespace f4m_1426c6120

// @f4 0x1426c61c0
namespace f4m_1426c61c0 {
void FUN_1426c6120(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1426c61c0(void* apArg1, int apArg2)
{
    FUN_1426c6120(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1426c61c0

// @f4 0x1426c61f0
namespace f4m_1426c61f0 {
// src: reasoned (a JSON value handle: document node and allocator, empty until a lookup fills it)
struct JsonValue
{
    JsonValue() : pNode(0), pDocument(0) {}

    void* pNode;
    void* pDocument;
};

struct JsonObject;
struct ErrorString;

// src: reasoned (the request result code: 0 is success)
typedef unsigned __int64 ResultCode;
const ResultCode RESULT_JSON_FIELD_MISSING = 0x2000000000005ULL;

// src: reasoned (account fields filled from the JSON; their string types are not known yet)
struct AccountInfo
{
    unsigned char id[0x48];             // 00
    unsigned char username[0x60];       // 48
    unsigned char emailAddress[0x80];   // a8
    bool verified;                      // 128
};

// src: reasoned (what the optional-field readers need to report an error)
struct ConvertContext
{
    const char* pFunction;
    const JsonObject* pJson;
    ResultCode* pResult;
    ErrorString* pError;
};

int FUN_1426a0030(const JsonObject* json, const char* key, JsonValue* value);   // finds a member
void FUN_1426629d0(const JsonValue* value, void* id);
void FUN_142624c00(const JsonValue* value, void* username);
void FUN_142699720(const JsonValue* value, void* emailAddress);
void FUN_1426de750(const ConvertContext* context, const char* key, bool* value, bool required);
void FUN_142694bc0(ErrorString* error, const char* format, ...);

// src: string in the executable ("ConvertAccountInfoResult", the function name its error messages carry)
// Converts the JSON answer of an account-info request into AccountInfo; a missing required field sets the error.
void ConvertAccountInfoResult(const JsonObject* json, AccountInfo* info, ResultCode* result, ErrorString* error)
{
    *result = 0;
    const char* function = "ConvertAccountInfoResult";
    ConvertContext context = { function, json, result, error };
    {
        JsonValue value;
        if (FUN_1426a0030(json, "id", &value) == 0)
            FUN_1426629d0(&value, info->id);
        else
        {
            FUN_142694bc0(error, "%s: \"%s\" not found in JSON", function, "id");
            *result = RESULT_JSON_FIELD_MISSING;
            return;
        }
    }
    {
        JsonValue value;
        if (FUN_1426a0030(json, "username", &value) == 0)
            FUN_142624c00(&value, info->username);
        else
        {
            FUN_142694bc0(error, "%s: \"%s\" not found in JSON", function, "username");
            *result = RESULT_JSON_FIELD_MISSING;
            return;
        }
    }
    {
        JsonValue value;
        if (FUN_1426a0030(json, "email_address", &value) == 0)
            FUN_142699720(&value, info->emailAddress);
        else
        {
            FUN_142694bc0(error, "%s: \"%s\" not found in JSON", function, "email_address");
            *result = RESULT_JSON_FIELD_MISSING;
            return;
        }
    }
    FUN_1426de750(&context, "verified", &info->verified, false);
}
}   // namespace f4m_1426c61f0

// @f4 0x1426c6890
namespace f4m_1426c6890 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1426c6900(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1426c6890(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1426c6900);
}
}   // namespace f4m_1426c6890

// @f4 0x1426c68d0
namespace f4m_1426c68d0 {
extern void* DAT_1465a34c0;

void FUN_1426c6c90(void* apArg1);

void FUN_1426c68d0(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_1426c6c90(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_1426c68d0

// @f4 0x1426c6900
namespace f4m_1426c6900 {
extern void* DAT_1465a34c0;

void FUN_1426c6c90(void* apArg1);

void FUN_1426c6900(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_1426c6c90(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_1426c6900

// @f4 0x1426c6930
namespace f4m_1426c6930 {
extern void* (*DAT_1465a34b8)(int);

void FUN_1426c6b00(void*);

void FUN_1426c6930()
{
    void* result = DAT_1465a34b8(264);
    if (result != 0) {
        FUN_1426c6b00(result);
    }
}
}   // namespace f4m_1426c6930

// @f4 0x1426c6970
namespace f4m_1426c6970 {
namespace bnet {

class BaseTarget_1426c6970 {};
class DerivedSource_1426c6970 : public BaseTarget_1426c6970 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426c6970> FUN_1426c6970(
    bnet::UniquePtr<bnet::DerivedSource_1426c6970>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426c6970*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426c6970> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426c6970>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426c6970>(static_cast<bnet::BaseTarget_1426c6970*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426c6970

// @f4 0x1426c69a0
namespace f4m_1426c69a0 {
struct Request1426c69a0;
// The completion callback.
void FUN_1425fbb30(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_1426c6970(Request1426c69a0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1426c69a0 {
    Request1426c69a0* FUN_1426c69a0(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425fbb30 as its callback.
Request1426c69a0* Request1426c69a0::FUN_1426c69a0(void* name, void* unused, void* context)
{
    FUN_1426c6970(this, name, FUN_1425fbb30, context, 0);
    return this;
}
}   // namespace f4m_1426c69a0

// @f4 0x1426c69d0
namespace f4m_1426c69d0 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_1426c69d0;
void FUN_14260e0f0(SmallVec_1426c69d0* self, size_t cap);
void FUN_142610640(SmallVec_1426c69d0* self, const char* const* val);

struct SmallVec_1426c69d0 {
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

struct CbSlot_1426c69d0 {
    uint8_t unk00[0x18];
    ~CbSlot_1426c69d0();
};

struct CbBase_1426c69d0 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_1426c69d0 Clone() const;
};

struct Member215d8_1426c69d0;
void FUN_142674c80(Member215d8_1426c69d0* self);
struct Member215d8_1426c69d0 {
    uint8_t unk00[0x1070];
    Member215d8_1426c69d0() { FUN_142674c80(this); }
    ~Member215d8_1426c69d0();
};

struct HttpRequestBase_1426c69d0;
void FUN_14267e320(HttpRequestBase_1426c69d0* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_1426c69d0 {
    virtual ~HttpRequestBase_1426c69d0();
    uint8_t unk08[0x1158];
    SmallVec_1426c69d0 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_1426c69d0(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_1426c6ee0 { void AddUserAgentHeader(const void* globalInfo); };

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
class ExternalAccountInfo;
template <class Cb>
class HttpRequest : public HttpRequestBase_1426c69d0 {
public:
    Member215d8_1426c69d0 m_215d8;
    CbSlot_1426c69d0 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426c69d0& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::ExternalAccountInfo>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426c69d0& cb, bool a7)
    : HttpRequestBase_1426c69d0(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_1426c6ee0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_1426c69d0

// @f4 0x1426c6b00
namespace f4m_1426c6b00 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0x1f];
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    void* m58; // +0x58
    unsigned char m60; // +0x60
    uint8_t pad61[0x1f];
    void* m80; // +0x80
    void* m88; // +0x88
    void* m90; // +0x90
    void* m98; // +0x98
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x1f];
    void* mc0; // +0xc0
    void* mc8; // +0xc8
    void* md0; // +0xd0
    void* md8; // +0xd8
    unsigned char me0; // +0xe0
    uint8_t pade1[0x23];
    unsigned char m104; // +0x104
};


Object* FUN_1426c6b00(Object* apArg1)
{
    apArg1->m0 = 0;
    (&apArg1->m8)[0] = 0;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    (&apArg1->m20)[0] = 0;
    (&apArg1->m8)[0] = apArg1->m0;
    apArg1->m40 = 0;
    (&apArg1->m48)[0] = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    (&apArg1->m60)[0] = 0;
    (&apArg1->m48)[0] = apArg1->m40;
    apArg1->m80 = 0;
    (&apArg1->m88)[0] = 0;
    apArg1->m90 = 0;
    apArg1->m98 = 0;
    (&apArg1->ma0)[0] = 0;
    (&apArg1->m88)[0] = apArg1->m80;
    apArg1->mc0 = 0;
    (&apArg1->mc8)[0] = 0;
    apArg1->md0 = 0;
    apArg1->md8 = 0;
    (&apArg1->me0)[0] = 0;
    (&apArg1->mc8)[0] = apArg1->mc0;
    apArg1->m104 = 0;
    return apArg1;
}
}   // namespace f4m_1426c6b00

// @f4 0x1426c6ba0
namespace f4m_1426c6ba0 {
// src: RTTI (??_7RetrieveExternalAccountRequest@bnet@@6B@; an HttpRequest<Callback<UniquePtr<ExternalAccountInfo>,
// HttpResponseInfo>> over BaseHttpRequest). Hands the "/accounts/retrieve_external_account" path to the HttpRequest
// base (request kind 1), sets the JSON content type, then writes the request body.

struct CbBase_1426c69d0;

namespace bnet
{
    class ExternalAccountInfo;
    class HttpResponseInfo;
    template <class T> class UniquePtr;
    template <class TResult, class TInfo> class Callback;

    class BaseHttpRequest;
    void FUN_14267e850(BaseHttpRequest* apThis);
    void FUN_14267e8f0(BaseHttpRequest* apThis);
    void FUN_14267e8d0(BaseHttpRequest* apThis, const char* apContentType);
    void FUN_14267e9b0(BaseHttpRequest* apThis);

    class __declspec(novtable) BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
    };

    template <class TCallback>
    class __declspec(novtable) HttpRequest : public BaseHttpRequest
    {
    public:
        HttpRequest(unsigned int auiKind, const void* apSession, const void* apPath, unsigned int auiFlags,
            const CbBase_1426c69d0& akCallback, bool abFlag);
    };

    class RetrieveExternalAccountRequest : public HttpRequest<Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo> >
    {
    public:
        RetrieveExternalAccountRequest(const void* apSession, const void* apAccount, const CbBase_1426c69d0& akCallback);
        virtual ~RetrieveExternalAccountRequest();
    };

    void FUN_1426c71d0(RetrieveExternalAccountRequest* apThis, const void* apAccount);

    RetrieveExternalAccountRequest::RetrieveExternalAccountRequest(const void* apSession, const void* apAccount,
        const CbBase_1426c69d0& akCallback) :
        HttpRequest<Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo> >(1, apSession, "/accounts/retrieve_external_account", 1, akCallback, false)
    {
        FUN_14267e850(this);
        FUN_14267e8f0(this);
        FUN_14267e8d0(this, "application/json");
        FUN_14267e9b0(this);
        FUN_1426c71d0(this, apAccount);
    }
}
}   // namespace f4m_1426c6ba0

// @f4 0x1426c6c30
namespace f4m_1426c6c30 {
extern "C" {
    extern void* DAT_1430719f8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426c6c30 {
    ~Member_1426c6c30() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c6c30 {
    void* vftable;
    ~Base_1426c6c30() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c6c30 : public Base_1426c6c30 {
    char unk08[0x215d0];
    Member_1426c6c30 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c6c30();
};

// src: PDB 1.10.155
HttpRequest_1426c6c30::~HttpRequest_1426c6c30() {
    vftable = &DAT_1430719f8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c6c30

// @f4 0x1426c6c90
namespace f4m_1426c6c90 {
extern "C" void* DAT_1465a34c0;

struct Cls_1426c6c90 {
    void* unk00;
    void* unk08;
    void* unk10;
    uint8_t unk18[0x28];
    void* unk40;
    void* unk48;
    void* unk50;
    uint8_t unk58[0x28];
    void* unk80;
    void* unk88;
    void* unk90;
    uint8_t unk98[0x28];
    void* unk_c0;
    void* unk_c8;
    void* unk_d0;
    uint8_t unk_d8[0x2c];
    uint8_t unk104;
};

extern "C" void FUN_1426c6c90(Cls_1426c6c90* self)
{
    if (self->unk104 != 0) {
        self->unk104 = 0;
    }
    if (self->unk_c0 != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->unk_c0);
        self->unk_c0 = nullptr;
        self->unk_c8 = nullptr;
        self->unk_d0 = nullptr;
    }
    if (self->unk80 != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->unk80);
        self->unk80 = nullptr;
        self->unk88 = nullptr;
        self->unk90 = nullptr;
    }
    if (self->unk40 != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->unk40);
        self->unk40 = nullptr;
        self->unk48 = nullptr;
        self->unk50 = nullptr;
    }
    if (self->unk00 != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->unk00);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
}
}   // namespace f4m_1426c6c90

// @f4 0x1426c6d40
namespace f4m_1426c6d40 {
extern "C" {
    extern void* DAT_1430719f8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426c6d40 {
    ~Member_1426c6d40() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c6d40 {
    void* vftable;
    ~Base_1426c6d40() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c6d40 : public Base_1426c6d40 {
    char unk08[0x215d0];
    Member_1426c6d40 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c6d40();
};

// src: PDB 1.10.155
HttpRequest_1426c6d40::~HttpRequest_1426c6d40() {
    vftable = &DAT_1430719f8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c6d40

// @f4 0x1426c6db0
namespace f4m_1426c6db0 {
extern "C" {
    extern void* DAT_1430719f8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426c6db0 {
    ~Member_1426c6db0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c6db0 {
    void* vftable;
    ~Base_1426c6db0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c6db0 : public Base_1426c6db0 {
    char unk08[0x215d0];
    Member_1426c6db0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c6db0() {
        vftable = &DAT_1430719f8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c6db0(HttpRequest_1426c6db0* p, unsigned int flags) {
    p->~HttpRequest_1426c6db0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426c6db0

// @f4 0x1426c6e30
namespace f4m_1426c6e30 {
void FUN_1426c6c90(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1426c6e30(void* apArg1, int apArg2)
{
    FUN_1426c6c90(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1426c6e30

// @f4 0x1426c6e60
namespace f4m_1426c6e60 {
extern "C" {
    extern void* DAT_1430719f8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426c6e60 {
    ~Member_1426c6e60() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c6e60 {
    void* vftable;
    ~Base_1426c6e60() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c6e60 : public Base_1426c6e60 {
    char unk08[0x215d0];
    Member_1426c6e60 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c6e60() {
        vftable = &DAT_1430719f8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c6e60(HttpRequest_1426c6e60* p, unsigned int flags) {
    p->~HttpRequest_1426c6e60();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426c6e60
