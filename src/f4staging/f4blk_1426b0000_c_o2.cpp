// src/f4staging/f4blk_1426b0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include <new>

// @f4 0x1426bc320
namespace f4m_1426bc320 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_1426bc320();
};

void* DataContainer::FUN_1426bc320()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_1426bc320

// @f4 0x1426bc340
namespace f4m_1426bc340 {
extern const char DAT_1430594c8[];  // "Possible causes:\n    -  Missing request parameters"

// FUN_14267f480: first slot returns a constant string for the null case
__int64 FUN_14267f480();

// Member layout of the request object: a pointer at +0x22648 that points to
// the response description block whose string sits 0x258 bytes in.
struct HttpRequestLayout {
    char pad_0[0x22648];        // src: reasoned
    const char* pDescription;   // src: reasoned
};

// FUN_1426bc340: real name with provenance tag, takes this (rcx) and a2 (edx)
// src: RTTI
__int64 FUN_1426bc340(__int64 this_, int a2) {
    if (a2 == 400) {
        return (__int64)DAT_1430594c8;
    }
    HttpRequestLayout* self = (HttpRequestLayout*)this_;
    const char* pInfo = self->pDescription;
    if (pInfo != nullptr) {
        return (__int64)(pInfo + 0x258);
    }
    return FUN_14267f480();
}
}   // namespace f4m_1426bc340

// @f4 0x1426bc370
namespace f4m_1426bc370 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_1426bc370(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_1426bc370

// @f4 0x1426bc390
namespace f4m_1426bc390 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_1426bc390(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_1426bc390

// @f4 0x1426bc3a0
namespace f4m_1426bc3a0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_1426bc3a0(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_1426bc3a0

// @f4 0x1426bc3b0
namespace f4m_1426bc3b0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_1426bc3b0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1426bc3b0

// @f4 0x1426bc3c0
namespace f4m_1426bc3c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_1426bc3c0(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_1426bc3c0

// @f4 0x1426bc3d0
namespace f4m_1426bc3d0 {
void FUN_14260caf0(void* apArg1);

void FUN_1426bc3d0(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_1426bc3d0

// @f4 0x1426bc400
namespace f4m_1426bc400 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_14264dad0(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_1426bc400(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_14264dad0(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_1426bc400

// @f4 0x1426bc430
namespace f4m_1426bc430 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_1426bc430(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_1426bc430

// @f4 0x1426bc590
namespace f4m_1426bc590 {
void FUN_1426bc590(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_1426bc590

// @f4 0x1426bc5a0
namespace f4m_1426bc5a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_1426bc5a0(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_1426bc5a0

// @f4 0x1426bc5b0
namespace f4m_1426bc5b0 {
// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

void FUN_142684270(Url* url, const char* text);
void FUN_142684860(Url* url, const char* segment);
extern const char DAT_14306f838[];

class FUN_14260c320
{
public:
    FUN_14260c320(const char* text) { FUN_142684270(this, text); }
    ~FUN_14260c320();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
class AccountUtil
{
public:
    static Url GenerateAddFingerprintUrl(const char* basePath, const char* account);
};
}

// src: PDB 1.10.155 0x1426bc5b0
Url bnet::AccountUtil::GenerateAddFingerprintUrl(const char* basePath, const char* account)
{
    Url url(basePath);
    FUN_142684860(&url, account);
    FUN_142684860(&url, DAT_14306f838);
    return url;
}
}   // namespace f4m_1426bc5b0

// @f4 0x1426bc610
namespace f4m_1426bc610 {
// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

void FUN_142684270(Url* url, const char* text);
void FUN_142684860(Url* url, const char* segment);

class FUN_14260c320
{
public:
    FUN_14260c320(const char* text) { FUN_142684270(this, text); }
    ~FUN_14260c320();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
class AccountUtil
{
public:
    static Url GenerateAuthUrl(const char* basePath, const char* account);
};
}

// src: PDB 1.10.155 0x1426bc610
Url bnet::AccountUtil::GenerateAuthUrl(const char* basePath, const char* account)
{
    Url url(basePath);
    FUN_142684860(&url, account);
    return url;
}
}   // namespace f4m_1426bc610

// @f4 0x1426bc660
namespace f4m_1426bc660 {
// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

void FUN_142684270(Url* url, const char* text);
void FUN_142684860(Url* url, const char* segment);

class FUN_14260c320
{
public:
    FUN_14260c320(const char* text) { FUN_142684270(this, text); }
    ~FUN_14260c320();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
class AccountUtil
{
public:
    static Url GenerateDeletionUrl(const char* basePath, const char* account);
};
}

// src: PDB 1.10.155 0x1426bc660
Url bnet::AccountUtil::GenerateDeletionUrl(const char* basePath, const char* account)
{
    Url url(basePath);
    FUN_142684860(&url, account);
    return url;
}
}   // namespace f4m_1426bc660

// @f4 0x1426bc6b0
namespace f4m_1426bc6b0 {
struct Source_1426bc6b0 {
    char pad00[8];
    uint32_t id;  // 08
};
void FUN_1426bc6e0(void* result, void* a, uint32_t id, void* b, uint32_t c);

// Builds the result from a and the source's id.
void* FUN_1426bc6b0(void* result, void* a, Source_1426bc6b0* source, void* b)
{
    FUN_1426bc6e0(result, a, source->id, b, 0);
    return result;
}
}   // namespace f4m_1426bc6b0

// @f4 0x1426bc6e0
namespace f4m_1426bc6e0 {
// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

void FUN_142684270(Url* url, const char* text);
void FUN_142684860(Url* url, const char* segment);

class FUN_14260c320
{
public:
    FUN_14260c320(const char* text) { FUN_142684270(this, text); }
    ~FUN_14260c320();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
enum AuthScheme
{
    AuthScheme_Xb1,
    AuthScheme_Ps4,
    AuthScheme_Steam,
    AuthScheme_Google
};

class AccountUtil
{
public:
    static Url GenerateLinkAccountUrl(const char* basePath, AuthScheme scheme);
};
}

// src: PDB 1.10.155 0x1426bc6e0
Url bnet::AccountUtil::GenerateLinkAccountUrl(const char* basePath, AuthScheme scheme)
{
    Url url(basePath);
    const char* name;
    switch (scheme)
    {
    case AuthScheme_Xb1: name = "xb1"; break;
    case AuthScheme_Ps4: name = "ps4"; break;
    case AuthScheme_Steam: name = "steam"; break;
    case AuthScheme_Google: name = "google"; break;
    default: name = ""; break;
    }
    FUN_142684860(&url, name);
    return url;
}
}   // namespace f4m_1426bc6e0

// @f4 0x1426bc770
namespace f4m_1426bc770 {
// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

extern const char DAT_142c4bb83[];
extern const char DAT_14305c60c[];
extern const char DAT_14305c608[];

void FUN_142684270(Url* url, const char* text);
void FUN_142684860(Url* url, const char* segment);

class FUN_14260c320
{
public:
    FUN_14260c320(const char* text) { FUN_142684270(this, text); }
    ~FUN_14260c320();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
enum AuthScheme
{
    AuthScheme_0,
    AuthScheme_1,
    AuthScheme_Steam,
    AuthScheme_Google
};

class AccountUtil
{
public:
    static Url GenerateUnlinkAccountUrl(const char* basePath, const AuthScheme& scheme);
};
}

// src: PDB 1.10.155 0x1426bc770
Url bnet::AccountUtil::GenerateUnlinkAccountUrl(const char* basePath, const AuthScheme& scheme)
{
    Url url(basePath);
    const char* name;
    switch (scheme)
    {
    case AuthScheme_0: name = DAT_14305c608; break;
    case AuthScheme_1: name = DAT_14305c60c; break;
    case AuthScheme_Steam: name = "steam"; break;
    case AuthScheme_Google: name = "google"; break;
    default: name = DAT_142c4bb83; break;
    }
    FUN_142684860(&url, name);
    return url;
}
}   // namespace f4m_1426bc770

// @f4 0x1426bc9f0
namespace f4m_1426bc9f0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1426bd160(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1426bc9f0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1426bd160);
}
}   // namespace f4m_1426bc9f0

// @f4 0x1426bca20
namespace f4m_1426bca20 {
void* FUN_1426bd400(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_1426bc9f0(void* self, void* value);

void* FUN_1426bca20(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_1426bd400(input, input, settings, extra, 0);
    FUN_1426bc9f0(self, value);
    return self;
}
}   // namespace f4m_1426bca20

// @f4 0x1426bca50
namespace f4m_1426bca50 {
// src: PDB 1.10.155

extern "C" void* (*DAT_1465a34b8)(size_t);

struct BaseCb_1426bca50;
void FUN_1426be020(BaseCb_1426bca50* self, const BaseCb_1426bca50* other);

struct __declspec(novtable) BaseCb_1426bca50 {
    virtual ~BaseCb_1426bca50();
    uint8_t unk08[0x488];
    __forceinline BaseCb_1426bca50(const BaseCb_1426bca50& o) {
        FUN_1426be020(this, &o);
    }
};

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
}
class HttpResponseInfo;
class AuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_1426bca50 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_1426bca50(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo>, bnet::AuthenticationFlow> BindT_1426bca50;

struct SharedPtr_1426bca50;
void FUN_1426bc9f0(SharedPtr_1426bca50* self, BindT_1426bca50* ptr);

struct SharedPtr_1426bca50 {
    void* p;
    SharedPtr_1426bca50(BindT_1426bca50* ptr) { FUN_1426bc9f0(this, ptr); }
    ~SharedPtr_1426bca50();
};

SharedPtr_1426bca50 Create_1426bca50(const BindT_1426bca50& src)
{
    void* mem = DAT_1465a34b8(sizeof(BindT_1426bca50));
    return SharedPtr_1426bca50(new (mem) BindT_1426bca50(src));
}
}   // namespace f4m_1426bca50

// @f4 0x1426bcb00
namespace f4m_1426bcb00 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1426bd190(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1426bcb00(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1426bd190);
}
}   // namespace f4m_1426bcb00

// @f4 0x1426bcb30
namespace f4m_1426bcb30 {
void* FUN_1426bd550(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_1426bcb00(void* self, void* value);

void* FUN_1426bcb30(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_1426bd550(input, input, settings, extra, 0);
    FUN_1426bcb00(self, value);
    return self;
}
}   // namespace f4m_1426bcb30

// @f4 0x1426bcb60
namespace f4m_1426bcb60 {
void* FUN_1426bd600(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_1426bcb00(void* self, void* value);

void* FUN_1426bcb60(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_1426bd600(input, input, settings, extra, 0);
    FUN_1426bcb00(self, value);
    return self;
}
}   // namespace f4m_1426bcb60

// @f4 0x1426bcb90
namespace f4m_1426bcb90 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1426bd1c0(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1426bcb90(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1426bd1c0);
}
}   // namespace f4m_1426bcb90

// @f4 0x1426bcbc0
namespace f4m_1426bcbc0 {
void* FUN_1426bd6c0(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_1426bcb90(void* self, void* value);

void* FUN_1426bcbc0(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_1426bd6c0(input, input, settings, extra, 0);
    FUN_1426bcb90(self, value);
    return self;
}
}   // namespace f4m_1426bcbc0

// @f4 0x1426bcbf0
namespace f4m_1426bcbf0 {
void* FUN_1426bd770(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_1426bcb90(void* self, void* value);

void* FUN_1426bcbf0(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_1426bd770(input, input, settings, extra, 0);
    FUN_1426bcb90(self, value);
    return self;
}
}   // namespace f4m_1426bcbf0

// @f4 0x1426bcc20
namespace f4m_1426bcc20 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1426bd1f0(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1426bcc20(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1426bd1f0);
}
}   // namespace f4m_1426bcc20

// @f4 0x1426bcc50
namespace f4m_1426bcc50 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_1430701b8[];
    extern void* (__fastcall *DAT_1465a34b8)(size_t, const void*, void*, void*, uint32_t);
    void FUN_1426bcc20(void* self, void* cb);
}

template<size_t Cap>
struct RespText_1426bcc50 {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};

struct HttpResp_1426bcc50 {
    size_t status;
    uint64_t state;
    RespText_1426bcc50<0x208> textBuf;
    RespText_1426bcc50<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase_1426bcc50 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0x7];
    uint64_t m20;
    HttpResp_1426bcc50 resp;

    CallbackBase_1426bcc50(const CallbackBase_1426bcc50& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB_1426bcc50 : CallbackBase_1426bcc50 {
    DerivedCB_1426bcc50(const CallbackBase_1426bcc50& o)
        : CallbackBase_1426bcc50(o)
    {
        vtbl = DAT_1430701b8;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return DAT_1465a34b8(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};


struct CallbackHandle_1426bcc50 {
    void* cb;

    // src: reasoned name
    CallbackHandle_1426bcc50(const CallbackBase_1426bcc50* src, void* a3, void* a4);
};


// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle_1426bcc50::CallbackHandle_1426bcc50(const CallbackBase_1426bcc50* src, void* a3, void* a4)
{
    FUN_1426bcc20(this, new (src, a3, a4, 0) DerivedCB_1426bcc50(*src));
}
}   // namespace f4m_1426bcc50

// @f4 0x1426bccf0
namespace f4m_1426bccf0 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_1430701b8[];
    extern void* (__fastcall *DAT_1465a34b8)(size_t, const void*, void*, void*, uint32_t);
    void FUN_1426bcc20(void* self, void* cb);
}

template<size_t Cap>
struct RespText_1426bccf0 {
    size_t len;
    char text[Cap];

    void Clear() {
        len = 0;
        text[0] = '\0';
    }
};

struct HdrBuf_1426bccf0 {
    size_t len;
    char text[0x208];

    HdrBuf_1426bccf0() : len(0) {
        text[0] = '\0';
    }
};

struct CallbackBase_1426bccf0 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[7];
    uint64_t m18;
    struct Resp {
        size_t status;
        uint64_t state;
        RespText_1426bccf0<0x208> textBuf;

        void Reset() {
            status = (size_t)-1;
            textBuf.Clear();
        }
    } resp;

    CallbackBase_1426bccf0(const CallbackBase_1426bccf0& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), m18(o.m18)
    {
        resp.Reset();
    }
};

struct DerivedCB_1426bccf0 : CallbackBase_1426bccf0 {
    HdrBuf_1426bccf0 headerBuf;

    DerivedCB_1426bccf0(const CallbackBase_1426bccf0& o)
        : CallbackBase_1426bccf0(o)
    {
        vtbl = DAT_1430701b8;
    }
};


struct CallbackHandle_1426bccf0 {
    void* cb;

    // src: reasoned name
    CallbackHandle_1426bccf0(const CallbackBase_1426bccf0* src, void* a3, void* a4);
};


// Allocates and constructs a callback wrapper object, then registers it.
CallbackHandle_1426bccf0::CallbackHandle_1426bccf0(const CallbackBase_1426bccf0* src, void* a3, void* a4) {
    void* mem = DAT_1465a34b8(sizeof(DerivedCB_1426bccf0), src, a3, a4, 0);
    DerivedCB_1426bccf0* p = mem ? new (mem) DerivedCB_1426bccf0(*src) : 0;
    FUN_1426bcc20(this, p);
}
}   // namespace f4m_1426bccf0

// @f4 0x1426bcd90
namespace f4m_1426bcd90 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1426bd220(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1426bcd90(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1426bd220);
}
}   // namespace f4m_1426bcd90

// @f4 0x1426bcdc0
namespace f4m_1426bcdc0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1426bd280(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1426bcdc0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1426bd280);
}
}   // namespace f4m_1426bcdc0

// @f4 0x1426bcf00
namespace f4m_1426bcf00 {
// src: placeholder name FUN_1426bcf00 (no PDB entry for this address)
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x18];
	DeleterPtrStub owned;
};

void FUN_1426bcf00(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_1426bcf00

// @f4 0x1426bcf50
namespace f4m_1426bcf50 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426bcf50(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426bcf50

// @f4 0x1426bcf80
namespace f4m_1426bcf80 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426bcf80(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426bcf80

// @f4 0x1426bcfb0
namespace f4m_1426bcfb0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426bcfb0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426bcfb0

// @f4 0x1426bcfe0
namespace f4m_1426bcfe0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426bcfe0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426bcfe0
