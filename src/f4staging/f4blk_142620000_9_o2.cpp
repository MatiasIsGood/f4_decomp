// src/f4staging/f4blk_142620000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <new>

// @f4 0x142629040
namespace f4m_142629040 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142629040 {
    ~Member_142629040() {
        FUN_14260c2a0(this);
    }
};

struct Base_142629040 {
    void* vftable;
    ~Base_142629040() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142629040 : public Base_142629040 {
    char unk08[0x215d0];
    Member_142629040 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142629040() {
        vftable = &DAT_143050228;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142629040(HttpRequest_142629040* p, unsigned int flags) {
    p->~HttpRequest_142629040();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142629040

// @f4 0x1426290c0
namespace f4m_1426290c0 {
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
void* FUN_1426290c0(Owner* owner, void* output, Input* input, void* extra)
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
}   // namespace f4m_1426290c0

// @f4 0x142629170
namespace f4m_142629170 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1426291e0(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142629170(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1426291e0);
}
}   // namespace f4m_142629170

// @f4 0x1426291b0
namespace f4m_1426291b0 {
extern void* DAT_1465a34c0;

void FUN_142622920(void* apArg1);

void FUN_1426291b0(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_142622920(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_1426291b0

// @f4 0x1426291e0
namespace f4m_1426291e0 {
extern void* DAT_1465a34c0;

void FUN_142622920(void* apArg1);

void FUN_1426291e0(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_142622920(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_1426291e0

// @f4 0x142629210
namespace f4m_142629210 {
extern void* (*DAT_1465a34b8)(size_t);
class _FUN_142629670 { public: _FUN_142629670(); };
_FUN_142629670* FUN_142629210() { return new(DAT_1465a34b8(0xbfe0)) _FUN_142629670; }
}   // namespace f4m_142629210

// @f4 0x142629260
namespace f4m_142629260 {
// Move-assign a payload-and-destroyer pair into this object and release the
// pair the argument was holding. src: reasoned name (34 byte-identical copies)

struct Inner142629260 {
    void* object;                 // 0x00
    void (*destroy)(void*);       // 0x08
};

struct Outer142629260 {
    uint64_t unknown0;            // 0x00
    uint64_t unknown8;            // 0x08
    bool     hasValue;            // 0x10
    uint32_t unknown14;           // 0x14
    Inner142629260 inner;         // 0x18
};

void FUN_142629260(Outer142629260* self, Inner142629260* other)
{
    self->hasValue = true;

    Inner142629260& mine = self->inner;
    void (*selfDestroy)(void*) = mine.destroy;
    void (*otherDestroy)(void*) = other->destroy;
    Inner142629260* src = other;
    mine.destroy = otherDestroy;
    src->destroy = selfDestroy;

    void* selfObject = mine.object;
    void* otherObject = src->object;
    mine.object = otherObject;
    src->object = selfObject;

    if (src->destroy)
        src->destroy(src->object);
    src->object = 0;
}
}   // namespace f4m_142629260

// @f4 0x1426292b0
namespace f4m_1426292b0 {
namespace bnet {

class BaseTarget_1426292b0 {};
class DerivedSource_1426292b0 : public BaseTarget_1426292b0 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426292b0> FUN_1426292b0(
    bnet::UniquePtr<bnet::DerivedSource_1426292b0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426292b0*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426292b0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426292b0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426292b0>(static_cast<bnet::BaseTarget_1426292b0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426292b0

// @f4 0x1426292e0
namespace f4m_1426292e0 {
struct Request1426292e0;
// The completion callback.
void FUN_1425fbb30(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_1426292b0(Request1426292e0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1426292e0 {
    Request1426292e0* FUN_1426292e0(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425fbb30 as its callback.
Request1426292e0* Request1426292e0::FUN_1426292e0(void* name, void* unused, void* context)
{
    FUN_1426292b0(this, name, FUN_1425fbb30, context, 0);
    return this;
}
}   // namespace f4m_1426292e0

// @f4 0x1426293e0
namespace f4m_1426293e0 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_1426293e0;
void FUN_14260e0f0(SmallVec_1426293e0* self, size_t cap);
void FUN_142610640(SmallVec_1426293e0* self, const char* const* val);

struct SmallVec_1426293e0 {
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

struct CbSlot_1426293e0 {
    uint8_t unk00[0x18];
    ~CbSlot_1426293e0();
};

struct CbBase_1426293e0 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_1426293e0 Clone() const;
};

struct Member215d8_1426293e0;
void FUN_142674c80(Member215d8_1426293e0* self);
struct Member215d8_1426293e0 {
    uint8_t unk00[0x1070];
    Member215d8_1426293e0() { FUN_142674c80(this); }
    ~Member215d8_1426293e0();
};

struct HttpRequestBase_1426293e0;
void FUN_14267e320(HttpRequestBase_1426293e0* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_1426293e0 {
    virtual ~HttpRequestBase_1426293e0();
    uint8_t unk08[0x1158];
    SmallVec_1426293e0 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_1426293e0(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142629ce0 { void AddUserAgentHeader(const void* globalInfo); };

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
class HttpRequest : public HttpRequestBase_1426293e0 {
public:
    Member215d8_1426293e0 m_215d8;
    CbSlot_1426293e0 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426293e0& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426293e0& cb, bool a7)
    : HttpRequestBase_1426293e0(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142629ce0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_1426293e0

// @f4 0x142629670
namespace f4m_142629670 {
extern "C" {
    extern void (*DAT_1465a34c0)(void* ptr) throw();
    const char* FUN_1425acaf0(int idx);
    void FUN_142594930(void* dst, const char* src) throw(...);
}

struct BNetStrBase_142629670 {
    void* ptr;
    void* cur;
    uint64_t cap;
    uint64_t len;
    uint8_t flag;
    uint8_t pad[7];

    BNetStrBase_142629670() {
        for (int i = 0; i < 0x21; ++i) {
            reinterpret_cast<uint8_t*>(this)[i] = 0;
        }
        cur = ptr;
    }
    ~BNetStrBase_142629670() throw() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct BNetStr_142629670 : BNetStrBase_142629670 {
    BNetStr_142629670() : BNetStrBase_142629670() {}
    BNetStr_142629670(const char* s) : BNetStrBase_142629670() {
        FUN_142594930(this, s);
    }
};

struct BNetVec4_142629670 {
    uint64_t f0;
    uint64_t f8;
    uint64_t f10;
    uint64_t f18;

    BNetVec4_142629670() : f0(0), f8(0), f10(0), f18(0) {}
    ~BNetVec4_142629670() throw() {
        if (f0) {
            DAT_1465a34c0(reinterpret_cast<void*>(f0));
        }
    }
};

struct BNetSub21D0_142629670 {
    int64_t f0;
    int32_t f8;
    uint32_t padC;
    uint64_t f10;
    BNetStr_142629670 s18;

    BNetSub21D0_142629670() : f0(-1), f8(-1), f10(0), s18() {}
};

struct BNetPayload_142629670 {
    BNetStr_142629670 s0;
    uint8_t pad28[8];
    BNetStr_142629670 s30;
    uint8_t pad58[0x78];
    BNetStr_142629670 sd0;
    uint8_t padf8[0x1f8];
    BNetStr_142629670 s2f0;
    uint8_t pad318[0x78];
    BNetStr_142629670 s390;
    uint8_t pad3b8[0x20];
    BNetStr_142629670 s3d8;
    uint8_t pad400[0x20];
    BNetVec4_142629670 v420;
    uint8_t pad440[0xf00];
    BNetVec4_142629670 v1340;
    uint8_t pad1360[0x300];
    BNetVec4_142629670 v1660;
    uint8_t pad1680[0xa00];
    BNetStr_142629670 s2080;
    uint8_t pada8[0x30];
    BNetVec4_142629670 v20d8;
    uint8_t pad20f8[0x30];
    BNetStr_142629670 s2128;
    uint8_t pad2150[0x20];
    BNetStr_142629670 s2170;
    uint8_t pad2198[0x38];
    BNetSub21D0_142629670 sub21d0;
    uint8_t pad2210[0xf8];
    BNetVec4_142629670 v2308;
    BNetStr_142629670 s2328;
    uint8_t pad2350[0x20];
    uint8_t b2370;
    uint8_t pad2371[3];
    uint32_t dw2374;
    uint32_t dw2378;
    uint8_t b237c;
    uint8_t pad237d[3];
    BNetVec4_142629670 v2380;
    uint8_t pad23a0[0x3160];
    BNetVec4_142629670 v5500;
    uint8_t pad5520[0x1180];
    BNetVec4_142629670 v66a0;
    uint8_t pad66c0[0x1fe0];
    BNetVec4_142629670 v86a0;
    uint8_t pad86c0[0x28];
    BNetVec4_142629670 v86e8;
    uint8_t pad8708[0x28];
    uint8_t b8730;
    uint8_t pad8731[3];
    int32_t dw8734;
    BNetVec4_142629670 v8738;
    uint8_t pad8758[0x3880];
    uint8_t bbfd8;
    uint8_t padbfd9[7];

    BNetPayload_142629670();
};

// Initializes a BNet payload structure with empty buffers, vectors, and default sentinel fields.
// src: reasoned name
BNetPayload_142629670::BNetPayload_142629670()
    : s0(), s30(), sd0(), s2f0(), s390(), s3d8(), v420(), v1340(), v1660(),
      s2080(FUN_1425acaf0(2)), v20d8(), s2128(), s2170(), sub21d0(),
      v2308(), s2328(), b2370(0), dw2374(0), dw2378(0), b237c(1),
      v2380(), v5500(), v66a0(), v86a0(), v86e8(),
      b8730(0), dw8734(-1), v8738(), bbfd8(0)
{
}
}   // namespace f4m_142629670

// @f4 0x142629b00
namespace f4m_142629b00 {
extern "C" {
    extern void* DAT_143053b68;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142629b00 {
    ~Member_142629b00() {
        FUN_14260c2a0(this);
    }
};

struct Base_142629b00 {
    void* vftable;
    ~Base_142629b00() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142629b00 : public Base_142629b00 {
    char unk08[0x215d0];
    Member_142629b00 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142629b00();
};

// src: PDB 1.10.155
HttpRequest_142629b00::~HttpRequest_142629b00() {
    vftable = &DAT_143053b68;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142629b00

// @f4 0x142629b60
namespace f4m_142629b60 {
extern "C" {
    extern void* DAT_143053b68;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142629b60 {
    ~Member_142629b60() {
        FUN_14260c2a0(this);
    }
};

struct Base_142629b60 {
    void* vftable;
    ~Base_142629b60() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142629b60 : public Base_142629b60 {
    char unk08[0x215d0];
    Member_142629b60 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142629b60();
};

// src: PDB 1.10.155
HttpRequest_142629b60::~HttpRequest_142629b60() {
    vftable = &DAT_143053b68;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142629b60

// @f4 0x142629be0
namespace f4m_142629be0 {
extern "C" {
    extern void* DAT_143053b68;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142629be0 {
    ~Member_142629be0() {
        FUN_14260c2a0(this);
    }
};

struct Base_142629be0 {
    void* vftable;
    ~Base_142629be0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142629be0 : public Base_142629be0 {
    char unk08[0x215d0];
    Member_142629be0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142629be0() {
        vftable = &DAT_143053b68;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142629be0(HttpRequest_142629be0* p, unsigned int flags) {
    p->~HttpRequest_142629be0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142629be0

// @f4 0x142629c60
namespace f4m_142629c60 {
extern "C" {
    extern void* DAT_143053b68;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142629c60 {
    ~Member_142629c60() {
        FUN_14260c2a0(this);
    }
};

struct Base_142629c60 {
    void* vftable;
    ~Base_142629c60() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142629c60 : public Base_142629c60 {
    char unk08[0x215d0];
    Member_142629c60 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142629c60() {
        vftable = &DAT_143053b68;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142629c60(HttpRequest_142629c60* p, unsigned int flags) {
    p->~HttpRequest_142629c60();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142629c60

// @f4 0x142629fc0
namespace f4m_142629fc0 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_142629fc0();
};

void* DataContainer::FUN_142629fc0()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_142629fc0

// @f4 0x142629fe0
namespace f4m_142629fe0 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_142629fe0(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_142629fe0
