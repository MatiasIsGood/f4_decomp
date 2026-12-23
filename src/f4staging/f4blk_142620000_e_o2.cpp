// src/f4staging/f4blk_142620000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <memory>
#include <stdexcept>

// @f4 0x14262e010
namespace f4m_14262e010 {
extern unsigned char DAT_142d12238[];
extern unsigned char DAT_1430501f8[];
extern unsigned char DAT_143052db8[];
extern unsigned char DAT_143054660[];
extern unsigned char DAT_143054748[];
extern unsigned char DAT_1430547b8[];
extern unsigned char DAT_1430547c8[];
void FUN_142606a30(__int64, __int64, __int64);
void FUN_14260aed0(__int64, int, __int64, __int64, int, __int64, unsigned char);
void FUN_14262df80(__int64, __int64, int);
void FUN_142675f20(__int64);
void FUN_142676060(__int64);
void FUN_14267e800(__int64);
void FUN_14267e8d0(__int64, __int64);
void FUN_14267e8f0(__int64);
void FUN_14267eca0(__int64, __int64, unsigned char);

struct M0_14262e010_FUN_14260bd40 { __int64 d[1]; M0_14262e010_FUN_14260bd40(int p0, __int64 p1, __int64 p2, int p3, __int64 p4, unsigned char p5) { FUN_14260aed0((__int64)this, p0, p1, p2, p3, p4, p5); } ~M0_14262e010_FUN_14260bd40(); };
struct C_14262e010 {
    M0_14262e010_FUN_14260bd40 m0;
    C_14262e010(__int64 value, __int64 arg2, __int64 value2, __int64 value3, __int64 value4, int value5, __int64 arg7);
};
C_14262e010::C_14262e010(__int64 value, __int64 arg2, __int64 value2, __int64 value3, __int64 value4, int value5, __int64 arg7)
    : m0(6, arg2, (__int64)DAT_143054660, 1, arg7, 0)
{
    __int64 self = (__int64)this;
    *(__int64*)self = (__int64)DAT_143054748;
    FUN_14267e800(self);
    FUN_14267e8f0(self);
    FUN_14267eca0(self, value, 1);
    FUN_14267e8d0(self, (__int64)DAT_1430501f8);
    __int64 value6 = self + 136664;
    FUN_142675f20(value6);
    FUN_142606a30(value6, (__int64)DAT_143052db8, value2);
    FUN_142606a30(value6, (__int64)DAT_1430547c8, value3);
    FUN_142606a30(value6, (__int64)DAT_142d12238, value4);
    FUN_14262df80(value6, (__int64)DAT_1430547b8, (unsigned int)value5);
    FUN_142676060(value6);
}
}   // namespace f4m_14262e010

// @f4 0x14262e120
namespace f4m_14262e120 {
extern void* DAT_143054748[];

namespace bnet {

struct JsonWriter {
    void FUN_142675f20();
    void FUN_142606a30(const char* key, const void* value);
    void FUN_14262df80(const char* key, int value);
    void FUN_142676060();
};

namespace FUN_14260aed0 {

struct Request {
    Request(int method, const void* host, const char* path, int flags, const void* extra, bool b);
    ~Request();
    void FUN_14267e800();
    void FUN_14267e8f0();
    void FUN_14267eca0(const void* auth, bool b);
    void FUN_14267e8d0(const char* contentType);
    char pad[0x215d8];
    JsonWriter json;
};

}

struct UgcFlagRequest : FUN_14260aed0::Request {
    UgcFlagRequest(const void* auth, const void* host, const void* contentId, const void* message, int abuseType, const void* extra);
};

// src: RTTI
UgcFlagRequest::UgcFlagRequest(const void* auth, const void* host, const void* contentId, const void* message, int abuseType, const void* extra)
    : Request(6, host, "/ugc-content/flag", 1, extra, false)
{
    *reinterpret_cast<void***>(this) = DAT_143054748;
    FUN_14267e800();
    FUN_14267e8f0();
    FUN_14267eca0(auth, true);
    FUN_14267e8d0("application/json");
    json.FUN_142675f20();
    json.FUN_142606a30("content_id", contentId);
    json.FUN_142606a30("message", message);
    json.FUN_14262df80("abuse_type", abuseType);
    json.FUN_142676060();
}

}
}   // namespace f4m_14262e120

// @f4 0x14262e230
namespace f4m_14262e230 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14262e230 {
    ~Member_14262e230() {
        FUN_14260c2a0(this);
    }
};

struct Base_14262e230 {
    void* vftable;
    ~Base_14262e230() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14262e230 : public Base_14262e230 {
    char unk08[0x215d0];
    Member_14262e230 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14262e230();
};

// src: PDB 1.10.155
HttpRequest_14262e230::~HttpRequest_14262e230() {
    vftable = &DAT_143050228;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14262e230

// @f4 0x14262e290
namespace f4m_14262e290 {
void FreeDefaultAlignedAllocation(void* p);
void FUN_14260c2a0(void* p);
void FUN_14260c030(void* p);

namespace bnet_std {
struct void_t {};
}

namespace bnet {

class HttpResponseInfo {};

template <typename R, typename A>
class Callback {
public:
    void* pObj;
    void (*pDestroy)(void*);
};

class __declspec(novtable) HttpRequestBase {
public:
    virtual ~HttpRequestBase() {
        FUN_14260c030(this);
    }
    uint8_t pad08[0x215d0];
};

class HttpRequestMember {
public:
    uint8_t data[0x1070];
    ~HttpRequestMember() {
        FUN_14260c2a0(this);
    }
};

template <typename CallbackT>
class HttpRequest : public HttpRequestBase {
public:
    HttpRequestMember member;
    CallbackT callback;

    virtual ~HttpRequest() {
        if (callback.pDestroy) {
            callback.pDestroy(callback.pObj);
        }
        callback.pObj = 0;
    }

    static void operator delete(void* p) {
        FreeDefaultAlignedAllocation(p);
    }
};

}  // namespace bnet

// src: RTTI (scalar deleting destructor of bnet::HttpRequest<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>>)
void* FUN_14262e290(
    bnet::HttpRequest<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> >* self,
    unsigned int flags) {
    self->bnet::HttpRequest<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> >::~HttpRequest();
    if (flags & 1) {
        bnet::HttpRequest<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> >::operator delete(self);
    }
    return self;
}
}   // namespace f4m_14262e290

// @f4 0x14262e310
namespace f4m_14262e310 {
struct Input
{
    uint32_t field_0;
    uint32_t field_4;
};

struct Target
{
    uint8_t field_0[0x18];
    void* field_18;
};

struct Owner
{
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4(void* output, void* value);
    uint8_t field_8[0x22640];
    Target* target;
};

void FUN_14260f250(Owner* owner, Input* input, Input* again, void* extra, int flags);
uint32_t FUN_142682670(Input* input);
void* FUN_142679c70(uint32_t first, uint32_t second);
char FUN_142682e30(Input* input);
void FUN_1425fbba0(void* output, Target** target);

// Reads an input record, derives a value from it, then hands it to a virtual call or stores it in the target.
void* FUN_14262e310(Owner* owner, void* output, Input* input, void* extra)
{
    FUN_14260f250(owner, input, input, extra, 0);
    uint32_t first = input->field_4;
    uint32_t second = FUN_142682670(input);
    void* value = FUN_142679c70(first, second);
    if (FUN_142682e30(input))
    {
        owner->slot_4(output, value);
    }
    else
    {
        owner->target->field_18 = value;
        FUN_1425fbba0(output, &owner->target);
    }
    return output;
}
}   // namespace f4m_14262e310

// @f4 0x14262e3c0
namespace f4m_14262e3c0 {
struct ExchangeState
{
    unsigned char pad00[0x10];
    uint8_t flag10;
    unsigned char pad11[0x07];
    void* value18;
    void* value20;
};

struct ExchangeOther
{
    void* value00;
    void* deleter08;
};

// src: reasoned name (no PDB entry for 0x1426dbf10)
void FUN_14262e3c0(ExchangeState* state, ExchangeOther* other)
{
    state->flag10 = 1;

    void* temp20;
    temp20 = (&other->deleter08)[0];
    void* __restrict old20 = (&state->value20)[0];
    (&state->value20)[0] = temp20;
    (&other->deleter08)[0] = old20;

    void* __restrict old18;
    old18 = (&state->value18)[0];
    auto t1 = other->value00;
    (&state->value18)[0] = (t1);
    void* deleter;
    deleter = (&other->deleter08)[0];
    (&other->value00)[0] = old18;

    if (deleter)
        reinterpret_cast<void (*)(void*)>(deleter)(old18);

    other->value00 = nullptr;
}
}   // namespace f4m_14262e3c0

// @f4 0x14262e410
namespace f4m_14262e410 {
namespace bnet {

class BaseTarget_14262e410 {};
class DerivedSource_14262e410 : public BaseTarget_14262e410 {};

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
bnet::UniquePtr<bnet::BaseTarget_14262e410> FUN_14262e410(
    bnet::UniquePtr<bnet::DerivedSource_14262e410>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14262e410*))
{
    bnet::UniquePtr<bnet::DerivedSource_14262e410> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14262e410>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14262e410>(static_cast<bnet::BaseTarget_14262e410*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14262e410

// @f4 0x14262e440
namespace f4m_14262e440 {
extern const char DAT_1425fbb30[];
void FUN_14262e410(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_14262e440(void* self, void* input, const void*, uintptr_t key)
{
    FUN_14262e410(self, input, DAT_1425fbb30, key, 0);
    return self;
}
}   // namespace f4m_14262e440

// @f4 0x14262e470
namespace f4m_14262e470 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_14262e470;
void FUN_14260e0f0(SmallVec_14262e470* self, size_t cap);
void FUN_142610640(SmallVec_14262e470* self, const char* const* val);

struct SmallVec_14262e470 {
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

struct CbSlot_14262e470 {
    uint8_t unk00[0x18];
    ~CbSlot_14262e470();
};

struct CbBase_14262e470 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_14262e470 Clone() const;
};

struct Member215d8_14262e470;
void FUN_142674c80(Member215d8_14262e470* self);
struct Member215d8_14262e470 {
    uint8_t unk00[0x1070];
    Member215d8_14262e470() { FUN_142674c80(this); }
    ~Member215d8_14262e470();
};

struct HttpRequestBase_14262e470;
void FUN_14267e320(HttpRequestBase_14262e470* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_14262e470 {
    virtual ~HttpRequestBase_14262e470();
    uint8_t unk08[0x1158];
    SmallVec_14262e470 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_14262e470(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14262e7e0 { void AddUserAgentHeader(const void* globalInfo); };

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
class UgcContent;
template <class Cb>
class HttpRequest : public HttpRequestBase_14262e470 {
public:
    Member215d8_14262e470 m_215d8;
    CbSlot_14262e470 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14262e470& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25, 1, bnet::_impl::StdAllocator<bnet::UgcContent> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14262e470& cb, bool a7)
    : HttpRequestBase_14262e470(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14262e7e0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_14262e470

// @f4 0x14262e570
namespace f4m_14262e570 {
struct CbBase_14262e470;

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class UgcContent;
typedef _impl::FixedVector<UgcContent, 25, true, _impl::StdAllocator<UgcContent> > UgcContentList;
typedef UniquePtr<UgcContentList> UgcContentResultType;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<UgcContentResultType,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_14262e470&, bool);
    virtual ~HttpRequest();
    void FUN_14267e800();
    void FUN_14267e8f0();
    void FUN_14267eca0(const void* options, bool enabled);
    void FUN_14267e950();
};
typedef HttpRequest<Callback<UgcContentResultType,HttpResponseInfo> > UgcListContentRequestBase;
class UgcListContentRequest : public UgcListContentRequestBase {
public:
    UgcListContentRequest(const void* options, const void* service, const void* url, const CbBase_14262e470& callback);
};

// src: RTTI for bnet::UgcListContentRequest and the bound HTTP base constructor.
UgcListContentRequest::UgcListContentRequest(const void* options, const void* service, const void* url, const CbBase_14262e470& callback)
    : UgcListContentRequestBase(6, service, url, 0, callback, false)
{
    FUN_14267e800();
    FUN_14267e8f0();
    FUN_14267eca0(options, true);
    FUN_14267e950();
}
}
}   // namespace f4m_14262e570

// @f4 0x14262e600
namespace f4m_14262e600 {
extern "C" {
    extern void* DAT_143054948;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14262e600 {
    ~Member_14262e600() {
        FUN_14260c2a0(this);
    }
};

struct Base_14262e600 {
    void* vftable;
    ~Base_14262e600() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14262e600 : public Base_14262e600 {
    char unk08[0x215d0];
    Member_14262e600 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14262e600();
};

// src: PDB 1.10.155
HttpRequest_14262e600::~HttpRequest_14262e600() {
    vftable = &DAT_143054948;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14262e600

// @f4 0x14262e660
namespace f4m_14262e660 {
extern "C" {
    extern void* DAT_143054948;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14262e660 {
    ~Member_14262e660() {
        FUN_14260c2a0(this);
    }
};

struct Base_14262e660 {
    void* vftable;
    ~Base_14262e660() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14262e660 : public Base_14262e660 {
    char unk08[0x215d0];
    Member_14262e660 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14262e660();
};

// src: PDB 1.10.155
HttpRequest_14262e660::~HttpRequest_14262e660() {
    vftable = &DAT_143054948;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14262e660

// @f4 0x14262e6e0
namespace f4m_14262e6e0 {
extern "C" {
    extern void* DAT_143054948;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14262e6e0 {
    ~Member_14262e6e0() {
        FUN_14260c2a0(this);
    }
};

struct Base_14262e6e0 {
    void* vftable;
    ~Base_14262e6e0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14262e6e0 : public Base_14262e6e0 {
    char unk08[0x215d0];
    Member_14262e6e0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14262e6e0() {
        vftable = &DAT_143054948;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14262e6e0(HttpRequest_14262e6e0* p, unsigned int flags) {
    p->~HttpRequest_14262e6e0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14262e6e0

// @f4 0x14262e760
namespace f4m_14262e760 {
extern "C" {
    extern void* DAT_143054948;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14262e760 {
    ~Member_14262e760() {
        FUN_14260c2a0(this);
    }
};

struct Base_14262e760 {
    void* vftable;
    ~Base_14262e760() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14262e760 : public Base_14262e760 {
    char unk08[0x215d0];
    Member_14262e760 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14262e760() {
        vftable = &DAT_143054948;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14262e760(HttpRequest_14262e760* p, unsigned int flags) {
    p->~HttpRequest_14262e760();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14262e760

// @f4 0x14262eac0
namespace f4m_14262eac0 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_14262eac0();
};

void* DataContainer::FUN_14262eac0()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_14262eac0

// @f4 0x14262eae0
namespace f4m_14262eae0 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_14262eae0(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_14262eae0

// @f4 0x14262eb00
namespace f4m_14262eb00 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_14262eb00(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_14262eb00

// @f4 0x14262eb10
namespace f4m_14262eb10 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_14262eb10(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_14262eb10

// @f4 0x14262eb20
namespace f4m_14262eb20 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_14262eb20(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14262eb20

// @f4 0x14262eb30
namespace f4m_14262eb30 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_14262eb30(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_14262eb30

// @f4 0x14262eb40
namespace f4m_14262eb40 {
void FUN_14260caf0(void* apArg1);

void FUN_14262eb40(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_14262eb40

// @f4 0x14262eb70
namespace f4m_14262eb70 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_14262eb70(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_14262eb70

// @f4 0x14262eb80
namespace f4m_14262eb80 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_14262e440(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_14262eb80(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_14262e440(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_14262eb80

// @f4 0x14262ebc0
namespace f4m_14262ebc0 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_14262ebc0(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_14262ebc0

// @f4 0x14262ed20
namespace f4m_14262ed20 {
void FUN_14262ed20(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_14262ed20

// @f4 0x14262ed30
namespace f4m_14262ed30 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_14262ed30(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_14262ed30

// @f4 0x14262ed40
namespace f4m_14262ed40 {
__int64 FUN_14262ed40(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14262ed40

// @f4 0x14262ed50
namespace f4m_14262ed50 {
// FUN_14262ed50: calls the function the global DAT_1465a34b8 points to with 0xf20.
// src: reasoned (name unknown)
extern void (*DAT_1465a34b8)(uint32_t a_value);

void FUN_14262ed50()
{
    DAT_1465a34b8(0xf20);
}
}   // namespace f4m_14262ed50

// @f4 0x14262ed60
namespace f4m_14262ed60 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};



void FUN_14262ed60(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u8;
	unsigned __int64 v1 = apThis->u0;
	apArg1->u0 = v1;
	apArg1->u8 = v0;
}
}   // namespace f4m_14262ed60

// @f4 0x14262ed70
namespace f4m_14262ed70 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_14262ee00(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_14262ed70(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_14262ee00);
}
}   // namespace f4m_14262ed70

// @f4 0x14262edb0
namespace f4m_14262edb0 {
struct ObjectState_14262ee00
{
    void* unk00;                     
    void* unk08;                     
    uint64_t unk10;                  
    void* unk18;                     
};

void FUN_142595d00(ObjectState_14262ee00* state);
void FUN_142599b90(ObjectState_14262ee00* state);
void FUN_142599230(ObjectState_14262ee00* state);
extern void (*DAT_1465a34c0)(ObjectState_14262ee00* state);

struct Finalizer_14262ee00
{
    ObjectState_14262ee00* state;    

    Finalizer_14262ee00(ObjectState_14262ee00* s) : state(s) {}
    ~Finalizer_14262ee00()
    {
        FUN_142599230(state);
        DAT_1465a34c0(state);
    }
};

void FUN_14262ee00(ObjectState_14262ee00* state)
{
    if (state == 0)
        return;

    Finalizer_14262ee00 finalizer(state);

    if (state->unk00 == state->unk08)
        FUN_142595d00(state);
    else
        FUN_142599b90(state);

    state->unk18 = 0;
}
}   // namespace f4m_14262edb0

// @f4 0x14262ee00
namespace f4m_14262ee00 {
struct ObjectState_14262ee00
{
    void* unk00;                     
    void* unk08;                     
    uint64_t unk10;                  
    void* unk18;                     
};

void FUN_142595d00(ObjectState_14262ee00* state);
void FUN_142599b90(ObjectState_14262ee00* state);
void FUN_142599230(ObjectState_14262ee00* state);
extern void (*DAT_1465a34c0)(ObjectState_14262ee00* state);

struct Finalizer_14262ee00
{
    ObjectState_14262ee00* state;    

    Finalizer_14262ee00(ObjectState_14262ee00* s) : state(s) {}
    ~Finalizer_14262ee00()
    {
        FUN_142599230(state);
        DAT_1465a34c0(state);
    }
};

void FUN_14262ee00(ObjectState_14262ee00* state)
{
    if (state == 0)
        return;

    Finalizer_14262ee00 finalizer(state);

    if (state->unk00 == state->unk08)
        FUN_142595d00(state);
    else
        FUN_142599b90(state);

    state->unk18 = 0;
}
}   // namespace f4m_14262ee00

// @f4 0x14262ee50
namespace f4m_14262ee50 {
struct StringView {
  const char *text;
  size_t length;
};
struct ResponseValue {
  unsigned type;
  char metadata[20];
  StringView string;
  char children[32];
};
struct ArrayElements {
  size_t count;
  ResponseValue *items;
  ResponseValue *begin() const { return items; }
  ResponseValue *end() const { return items + count; }
};
struct ResponseNode {
  char header[48];
  ArrayElements elements;
};
int FUN_14269fb20(const ResponseNode *, const char *, const ResponseNode **,
                  unsigned);

struct ResponseStrings {
  StringView *first, *last, *limit;
  size_t count;
  StringView fixed[40];
  void FUN_142630670(size_t capacity);
  void FUN_142630710(size_t additional);
  void FUN_142630130(size_t needed);

  void reserve(size_t size) {
    if (size > (first != last ? size_t(limit - first) : 40) &&
        size_t(limit - first) < size) {
      if (size > size_t(-1) / sizeof(StringView))
        std::_Xlength_error("vector<T> too long");
      FUN_142630670(size);
    }
  }
  void appendDynamic(const StringView &value) {
    if (&value < last && first <= &value) {
      const size_t index = &value - first;
      if (last == limit)
        FUN_142630710(1);
      const StringView &existing = first[index];
      new (last) StringView(existing);
    } else {
      if (last == limit)
        FUN_142630710(1);
      new (last) StringView(value);
    }
    ++last;
    count = last - first;
  }
  void push(const StringView &value) {
    if (first != last) {
      appendDynamic(value);
    } else {
      const size_t next = count + 1;
      if (next > 40) {
        FUN_142630130(next);
        appendDynamic(value);
      } else {
        new (fixed + (next - 1)) StringView(value);
        ++count;
      }
    }
  }
};
int FUN_14262ee50(const ResponseNode *root, const char *key,
                  ResponseStrings *output) {
  if (output->first != output->last)
    output->last = output->first;
  output->count = 0;
  const ResponseNode *array;
  int result = FUN_14269fb20(root, key, &array, 2);
  if (result == 0) {
    ResponseValue *item = array->elements.begin();
    output->reserve(array->elements.count);
    for (; item != array->elements.end(); ++item) {
      if (item->type != 3)
        return 26;
      StringView value = item->string;
      output->push(value);
    }
  }
  return result;
}
}   // namespace f4m_14262ee50
