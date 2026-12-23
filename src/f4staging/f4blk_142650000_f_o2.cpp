// src/f4staging/f4blk_142650000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <new>

// @f4 0x14265f020
namespace f4m_14265f020 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14265f020 {
    ~Member_14265f020() {
        FUN_14260c2a0(this);
    }
};

struct Base_14265f020 {
    void* vftable;
    ~Base_14265f020() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14265f020 : public Base_14265f020 {
    char unk08[0x215d0];
    Member_14265f020 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14265f020() {
        vftable = &DAT_143050228;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14265f020(HttpRequest_14265f020* p, unsigned int flags) {
    p->~HttpRequest_14265f020();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14265f020

// @f4 0x14265f0a0
namespace f4m_14265f0a0 {
uint64_t FUN_142679c70(uint32_t, uint32_t);
uint32_t FUN_142682670(int64_t);
uint64_t FUN_142682760(int64_t);
char FUN_142682e30(int64_t);
int FUN_14269f780(uint64_t, const char *, bool *);

struct Result_FUN_14265f0a0 {
    int64_t data;
    int64_t extra;

    Result_FUN_14265f0a0(Result_FUN_14265f0a0 &other)
    {
        data = other.data;
        extra = other.extra;
        other.data = 0;
        other.extra = 0;
    }
};

class Handler_FUN_14265f0a0 {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual Result_FUN_14265f0a0 Finish(uint64_t code);
    virtual void Unk_05();
    virtual void ReportError(const char *message);

    uint8_t FUN_14260f250(int64_t, int64_t, uint64_t, uint32_t);
    Result_FUN_14265f0a0 FUN_14265f0a0(int64_t a3, uint64_t a4);
};

Result_FUN_14265f0a0 Handler_FUN_14265f0a0::FUN_14265f0a0(int64_t a3, uint64_t a4)
{
    uint32_t v1;
    uint32_t v3;
    uint64_t v5;
    bool resent;

    FUN_14260f250(a3,a3,a4,0);
    v1 = *(uint32_t *)(a3 + 4);
    v3 = FUN_142682670(a3);
    v5 = FUN_142679c70(v1,v3);
    if (FUN_142682e30(a3) != '\0') {
        return Finish(v5);
    }
    if (FUN_14269f780(FUN_142682760(a3),"resent",&resent) != 0) {
        ReportError("\"resent\" not found in JSON");
        return Finish(0x2000000000005);
    }
    if (!resent) {
        return Finish(0x4000000000030);
    }
    Result_FUN_14265f0a0 *pending = (Result_FUN_14265f0a0 *)((uint8_t *)this + 0x22648);
    *(uint64_t *)(pending->data + 0x18) = v5;
    return *pending;
}
}   // namespace f4m_14265f0a0

// @f4 0x14265f1c0
namespace f4m_14265f1c0 {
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
// The original function is local to its source file; this namespace stands in for that file.
namespace ResendVerification
{
// src: PDB 1.10.155 0x14265f1c0
Url BuildUrl(const char* account)
{
    Url url("/accounts/resend_verification");
    FUN_142684860(&url, account);
    return url;
}
}
}
}   // namespace f4m_14265f1c0

// @f4 0x14265f250
namespace f4m_14265f250 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_14265f2c0(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_14265f250(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_14265f2c0);
}
}   // namespace f4m_14265f250

// @f4 0x14265f290
namespace f4m_14265f290 {
extern void* DAT_1465a34c0;

void FUN_14265f880(void* apArg1);

void FUN_14265f290(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_14265f880(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_14265f290

// @f4 0x14265f2c0
namespace f4m_14265f2c0 {
extern void* DAT_1465a34c0;

void FUN_14265f880(void* apArg1);

void FUN_14265f2c0(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_14265f880(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_14265f2c0

// @f4 0x14265f2f0
namespace f4m_14265f2f0 {
extern void* (*DAT_1465a34b8)(int);

void FUN_14265f5d0(void*);

void FUN_14265f2f0()
{
    void* result = DAT_1465a34b8(672);
    if (result != 0) {
        FUN_14265f5d0(result);
    }
}
}   // namespace f4m_14265f2f0

// @f4 0x14265f330
namespace f4m_14265f330 {
struct MovePair_14265f330 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_14265f330& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_14265f330 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_14265f330 pair;

    void FUN_14265f330(MovePair_14265f330* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_14265f330::FUN_14265f330(MovePair_14265f330* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_14265f330

// @f4 0x14265f380
namespace f4m_14265f380 {
namespace bnet {

class BaseTarget_14265f380 {};
class DerivedSource_14265f380 : public BaseTarget_14265f380 {};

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
bnet::UniquePtr<bnet::BaseTarget_14265f380> FUN_14265f380(
    bnet::UniquePtr<bnet::DerivedSource_14265f380>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14265f380*))
{
    bnet::UniquePtr<bnet::DerivedSource_14265f380> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14265f380>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14265f380>(static_cast<bnet::BaseTarget_14265f380*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14265f380

// @f4 0x14265f3b0
namespace f4m_14265f3b0 {
struct Request14265f3b0;
// The completion callback.
void FUN_1425fbb30(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_14265f380(Request14265f3b0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request14265f3b0 {
    Request14265f3b0* FUN_14265f3b0(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425fbb30 as its callback.
Request14265f3b0* Request14265f3b0::FUN_14265f3b0(void* name, void* unused, void* context)
{
    FUN_14265f380(this, name, FUN_1425fbb30, context, 0);
    return this;
}
}   // namespace f4m_14265f3b0

// @f4 0x14265f410
namespace f4m_14265f410 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_14265f410;
void FUN_14260e0f0(SmallVec_14265f410* self, size_t cap);
void FUN_142610640(SmallVec_14265f410* self, const char* const* val);

struct SmallVec_14265f410 {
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

struct CbSlot_14265f410 {
    uint8_t unk00[0x18];
    ~CbSlot_14265f410();
};

struct CbBase_14265f410 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_14265f410 Clone() const;
};

struct Member215d8_14265f410;
void FUN_142674c80(Member215d8_14265f410* self);
struct Member215d8_14265f410 {
    uint8_t unk00[0x1070];
    Member215d8_14265f410() { FUN_142674c80(this); }
    ~Member215d8_14265f410();
};

struct HttpRequestBase_14265f410;
void FUN_14267e320(HttpRequestBase_14265f410* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_14265f410 {
    virtual ~HttpRequestBase_14265f410();
    uint8_t unk08[0x1158];
    SmallVec_14265f410 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_14265f410(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14265fb00 { void AddUserAgentHeader(const void* globalInfo); };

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
class SessionValidateResult;
template <class Cb>
class HttpRequest : public HttpRequestBase_14265f410 {
public:
    Member215d8_14265f410 m_215d8;
    CbSlot_14265f410 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14265f410& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::SessionValidateResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14265f410& cb, bool a7)
    : HttpRequestBase_14265f410(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14265fb00*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_14265f410

// @f4 0x14265f520
namespace f4m_14265f520 {
struct CbBase_14265f410;
struct RequestBodyWriter {
    void FUN_142675f20();
    void FUN_142606a30(const char* name, const char* value);
    void FUN_142676060();
};
extern const char* DAT_1438ba220;

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class SessionValidateResult;
typedef UniquePtr<SessionValidateResult> SessionValidateResultCallbackValue;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<SessionValidateResultCallbackValue,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_14265f410&, bool);
    virtual ~HttpRequest();
    void FUN_14267e8f0();
    void FUN_14267e8d0(const char* contentType);
};
typedef HttpRequest<Callback<SessionValidateResultCallbackValue,HttpResponseInfo> > SessionValidateResultRequestBase;
class SessionValidateRequest : public SessionValidateResultRequestBase {
public:
    SessionValidateRequest(const char* token, const void* service, const CbBase_14265f410& callback);
private:
    unsigned char storage[0x215d8 - sizeof(SessionValidateResultRequestBase)];
    RequestBodyWriter writer;
};

// src: bnet::SessionValidateRequest RTTI and the bound HTTP base constructor.
SessionValidateRequest::SessionValidateRequest(const char* token, const void* service, const CbBase_14265f410& callback)
    : SessionValidateResultRequestBase(2, service, DAT_1438ba220, 1, callback, false)
{
    FUN_14267e8f0();
    FUN_14267e8d0("application/json");
    writer.FUN_142675f20();
    writer.FUN_142606a30("session_token", token);
    writer.FUN_142676060();
}
}
}   // namespace f4m_14265f520

// @f4 0x14265f5d0
namespace f4m_14265f5d0 {
// src: reasoned
struct RangeBuf {
    volatile uint64_t pBegin, pCur; uint64_t pEnd, pCap;
    volatile uint8_t bFlag;
    void Init() { pBegin = 0; pCur = 0; pEnd = 0; pCap = 0; bFlag = 0; pCur = pBegin; }
};
// src: reasoned
struct Triple {
    uint64_t a, b, c;
    void Init() { a = 0; b = 0; c = 0; }
};
struct Holder {
    RangeBuf r0;
    char pad0[0x48 - sizeof(RangeBuf)];
    RangeBuf r1;
    char pad1[0x90 - 0x48 - sizeof(RangeBuf)];
    RangeBuf r2;
    char pad2[0xf0 - 0x90 - sizeof(RangeBuf)];
    RangeBuf r3;
    char pad3[0x150 - 0xf0 - sizeof(RangeBuf)];
    Triple t;
    char pad4[0x170 - 0x150 - sizeof(Triple)];
    RangeBuf r4;
    char pad5[0x1d0 - 0x170 - sizeof(RangeBuf)];
    RangeBuf r5;
    char pad6[0x210 - 0x1d0 - sizeof(RangeBuf)];
    RangeBuf r6;
    char pad7[0x258 - 0x210 - sizeof(RangeBuf)];
    RangeBuf r7;
};

Holder* FUN_14265f5d0(Holder* self) {
    self->r0.Init();
    self->r1.Init();
    self->r2.Init();
    self->r3.Init();
    self->t.Init();
    self->r4.Init();
    self->r5.Init();
    self->r6.Init();
    self->r7.Init();
    return self;
}
}   // namespace f4m_14265f5d0

// @f4 0x14265f740
namespace f4m_14265f740 {
extern "C" {
    extern void* DAT_14305d018;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14265f740 {
    ~Member_14265f740() {
        FUN_14260c2a0(this);
    }
};

struct Base_14265f740 {
    void* vftable;
    ~Base_14265f740() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14265f740 : public Base_14265f740 {
    char unk08[0x215d0];
    Member_14265f740 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14265f740();
};

// src: PDB 1.10.155
HttpRequest_14265f740::~HttpRequest_14265f740() {
    vftable = &DAT_14305d018;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14265f740

// @f4 0x14265f7a0
namespace f4m_14265f7a0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14265f7a0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14265f7a0

// @f4 0x14265f7e0
namespace f4m_14265f7e0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14265f7e0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14265f7e0

// @f4 0x14265f820
namespace f4m_14265f820 {
extern "C" {
    extern void* DAT_14305d018;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14265f820 {
    ~Member_14265f820() {
        FUN_14260c2a0(this);
    }
};

struct Base_14265f820 {
    void* vftable;
    ~Base_14265f820() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14265f820 : public Base_14265f820 {
    char unk08[0x215d0];
    Member_14265f820 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14265f820();
};

// src: PDB 1.10.155
HttpRequest_14265f820::~HttpRequest_14265f820() {
    vftable = &DAT_14305d018;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14265f820

// @f4 0x14265f880
namespace f4m_14265f880 {
struct SessionExternalAccountInfo; // src: PDB 1.10.155

struct SessionValidateResult // src: PDB 1.10.155
{
    SessionExternalAccountInfo* field_0;
    char pad_8[0x40];
    SessionExternalAccountInfo* field_48;
    char pad_50[0x40];
    SessionExternalAccountInfo* field_90;
    char pad_98[0x58];
    SessionExternalAccountInfo* field_f0;
    char pad_f8[0x78];
};

void __fastcall FUN_1425df560(SessionExternalAccountInfo* self); // src: PDB 1.10.155
extern "C" unsigned __int64 DAT_1465a34c0;

void __fastcall FUN_14265f880(SessionValidateResult* self) // src: PDB 1.10.155
{
    FUN_1425df560((SessionExternalAccountInfo*)((char*)self + 0x170));

    if (self->field_f0 != nullptr)
    {
        ((void(*)(void*))*&DAT_1465a34c0)(self->field_f0);
        self->field_f0 = nullptr;
        *((unsigned __int64*)((char*)&self->field_f0 + 8)) = 0;
        *((unsigned __int64*)((char*)&self->field_f0 + 16)) = 0;
    }
    if (self->field_90 != nullptr)
    {
        ((void(*)(void*))*&DAT_1465a34c0)(self->field_90);
        self->field_90 = nullptr;
        *((unsigned __int64*)((char*)&self->field_90 + 8)) = 0;
        *((unsigned __int64*)((char*)&self->field_90 + 16)) = 0;
    }
    if (self->field_48 != nullptr)
    {
        ((void(*)(void*))*&DAT_1465a34c0)(self->field_48);
        self->field_48 = nullptr;
        *((unsigned __int64*)((char*)&self->field_48 + 8)) = 0;
        *((unsigned __int64*)((char*)&self->field_48 + 16)) = 0;
    }
    if (self->field_0 != nullptr)
    {
        ((void(*)(void*))*&DAT_1465a34c0)(self->field_0);
        self->field_0 = nullptr;
        *((unsigned __int64*)((char*)&self->field_0 + 8)) = 0;
        *((unsigned __int64*)((char*)&self->field_0 + 16)) = 0;
    }
}
}   // namespace f4m_14265f880

// @f4 0x14265f930
namespace f4m_14265f930 {
struct CallbackOwnedPointer14265f930 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer14265f930* MoveCallbackOwnedPointer_14265f930(CallbackOwnedPointer14265f930* destination, CallbackOwnedPointer14265f930* source)
{
    const CallbackOwnedPointer14265f930::Release sourceRelease = source->release;
    const CallbackOwnedPointer14265f930::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer14265f930::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_14265f930

// @f4 0x14265f9d0
namespace f4m_14265f9d0 {
extern "C" {
    extern void* DAT_14305d018;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14265f9d0 {
    ~Member_14265f9d0() {
        FUN_14260c2a0(this);
    }
};

struct Base_14265f9d0 {
    void* vftable;
    ~Base_14265f9d0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14265f9d0 : public Base_14265f9d0 {
    char unk08[0x215d0];
    Member_14265f9d0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14265f9d0() {
        vftable = &DAT_14305d018;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14265f9d0(HttpRequest_14265f9d0* p, unsigned int flags) {
    p->~HttpRequest_14265f9d0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14265f9d0

// @f4 0x14265fad0
namespace f4m_14265fad0 {
void FUN_14265f880(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14265fad0(void* apArg1, int apArg2)
{
    FUN_14265f880(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14265fad0

// @f4 0x14265fe20
namespace f4m_14265fe20 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_14265fe20();
};

void* DataContainer::FUN_14265fe20()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_14265fe20

// @f4 0x14265fe40
namespace f4m_14265fe40 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_14265fe40(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_14265fe40

// @f4 0x14265fe60
namespace f4m_14265fe60 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_14265fe60(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_14265fe60

// @f4 0x14265fe70
namespace f4m_14265fe70 {
// Answers the block's secondary link.
void* FUN_14265fe70(void** block)
{
    return block[1];
}
}   // namespace f4m_14265fe70

// @f4 0x14265fe80
namespace f4m_14265fe80 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_14265fe80(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_14265fe80

// @f4 0x14265fe90
namespace f4m_14265fe90 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_14265fe90(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14265fe90

// @f4 0x14265fea0
namespace f4m_14265fea0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_14265fea0(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_14265fea0

// @f4 0x14265feb0
namespace f4m_14265feb0 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_14265feb0(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_14265feb0

// @f4 0x14265fec0
namespace f4m_14265fec0 {
void FUN_14260caf0(void* apArg1);

void FUN_14265fec0(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_14265fec0

// @f4 0x14265fef0
namespace f4m_14265fef0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_14265fef0(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_14265fef0

// @f4 0x14265ff00
namespace f4m_14265ff00 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_14265f3b0(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_14265ff00(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_14265f3b0(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_14265ff00

// @f4 0x14265ff40
namespace f4m_14265ff40 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_14265ff40(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_14265ff40
