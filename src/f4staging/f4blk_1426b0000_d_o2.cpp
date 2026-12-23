// src/f4staging/f4blk_1426b0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <vector>
#include <xmemory0>
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <type_traits>

// @f4 0x1426bd010
namespace f4m_1426bd010 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426bd010(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426bd010

// @f4 0x1426bd040
namespace f4m_1426bd040 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426bd040(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426bd040

// @f4 0x1426bd070
namespace f4m_1426bd070 {
// Deletes a bnet object holding two {data, release} pairs (released in reverse order) with the bnet free.
extern void (*DAT_1465a34c0)(void* p); // bnet free

struct ReleaseSlot_1426bd070
{
    void* data;
    void (*release)(void* data);
    ~ReleaseSlot_1426bd070()
    {
        if (release)
            release(data);
        data = 0;
    }
};

struct Object_1426bd070
{
    ReleaseSlot_1426bd070 first;
    ReleaseSlot_1426bd070 second;
};

void FUN_1426bd070(Object_1426bd070* p)
{
    if (p)
    {
        p->~Object_1426bd070();
        DAT_1465a34c0(p);
    }
}
}   // namespace f4m_1426bd070

// @f4 0x1426bd0d0
namespace f4m_1426bd0d0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426bd0d0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426bd0d0

// @f4 0x1426bd100
namespace f4m_1426bd100 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426bd100(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426bd100

// @f4 0x1426bd130
namespace f4m_1426bd130 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426bd130(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426bd130

// @f4 0x1426bd160
namespace f4m_1426bd160 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426bd160(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426bd160

// @f4 0x1426bd190
namespace f4m_1426bd190 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426bd190(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426bd190

// @f4 0x1426bd1c0
namespace f4m_1426bd1c0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426bd1c0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426bd1c0

// @f4 0x1426bd1f0
namespace f4m_1426bd1f0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426bd1f0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426bd1f0

// @f4 0x1426bd220
namespace f4m_1426bd220 {
// Deletes a bnet object holding two {data, release} pairs (released in reverse order) with the bnet free.
extern void (*DAT_1465a34c0)(void* p); // bnet free

struct ReleaseSlot_1426bd220
{
    void* data;
    void (*release)(void* data);
    ~ReleaseSlot_1426bd220()
    {
        if (release)
            release(data);
        data = 0;
    }
};

struct Object_1426bd220
{
    ReleaseSlot_1426bd220 first;
    ReleaseSlot_1426bd220 second;
};

void FUN_1426bd220(Object_1426bd220* p)
{
    if (p)
    {
        p->~Object_1426bd220();
        DAT_1465a34c0(p);
    }
}
}   // namespace f4m_1426bd220

// @f4 0x1426bd280
namespace f4m_1426bd280 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426bd280(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426bd280

// @f4 0x1426bd2b0
namespace f4m_1426bd2b0 {
// Virtual table of the callback wrapper (bnet::CallbackWrapper<...>::vftable).
extern const unsigned char DAT_1430701b8[];

typedef volatile int64_t vint64;
typedef volatile uint8_t vuint8;

struct VolLocal { volatile uint32_t count; char rest[8]; };

// bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >
// src: PDB 1.10.155
struct CallbackObject
{
    const void* vtable;   // +0x000
    vint64 operationId;   // +0x008
    vuint8 dataSet;       // +0x010
    char pad11[7];
    vint64 field18;       // +0x018
    vint64 field20;       // +0x020
    vint64 pad28;
    vint64 field30;       // +0x030
    vuint8 field38;       // +0x038
    char pad39[0x207];
    vint64 field240;      // +0x240
    vuint8 field248;      // +0x248
    char pad249[0x1b7];
};

// bnet::MakeCallback<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >  // src: PDB 1.10.155
CallbackObject* FUN_1426bd2b0(CallbackObject* self, const void* lambda)
{
    VolLocal vl;
    self->operationId = -1;
    memset((void*)&self->dataSet, 0, 1);
    self->field18 = 0;
    self->field20 = -1;
    self->field30 = 0;
    self->field38 = 0;
    self->field240 = 0;
    self->field248 = 0;
    vl.count = 0;
    self->vtable = DAT_1430701b8;
    return self;
}
}   // namespace f4m_1426bd2b0

// @f4 0x1426bd300
namespace f4m_1426bd300 {
// FUN_1426bd300: builds the callback that AuthenticationFlow binds to one of its member functions for a request
// whose result is a 40-character string, and returns it by value. Everything is constructed in place in the caller's
// return slot: the Callback base (request id, done flag, its vtable), the string (an empty std::vector, size 0,
// terminated inline buffer, end = begin), the response status, code and the two response buffers, then the owner,
// the 16-byte pointer-to-member and the derived vtable. The FixedString header is the layout the move ctor
// (0x1426a90a0) and the N=9 twin's copy ctor (0x14261ad70) show: vector begin/end/capacity, uiExtra, inline buffer.
namespace bnet { namespace _impl {
template <class T>
class StdAllocator : public std::allocator<T> {
public:
    template <class U> struct rebind { typedef StdAllocator<U> other; };
    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}
};
template <int N, int A, int B, class Allocator>
class FixedString {
public:
    FixedString() : m_vec(), uiExtra(0) { cInline[0] = 0; m_vec.clear(); }

    std::vector<char, Allocator> m_vec;   // 0x00
    uint64_t uiExtra;                     // 0x18
    char cInline[N];                      // 0x20
};

} }

namespace bnet {

template <int N>
class HttpBuffer {
public:
    HttpBuffer() : uiSize(0) { cData[0] = 0; }

    uint64_t uiSize;      // 0x00
    char cData[N];        // 0x08
};

class HttpResponseInfo {
public:
    HttpResponseInfo() : headers(), body() {}

    HttpBuffer<0x200> headers;   // 0x00
    uint64_t pad280;
    HttpBuffer<0x200> body;      // 0x208
};

namespace _impl {

}  // namespace _impl

template <class Result, class Info>
class Callback
{
public:
    Callback() : iRequestID(-1), bDone(false), result(), iStatus(0), iCode(-1), info() {}
    virtual ~Callback() {}
    virtual void Invoke() {}

    int64_t iRequestID;   // 0x08
    bool bDone;           // 0x10
    Result result;        // 0x18
    uint64_t iStatus;     // 0x60
    int64_t iCode;        // 0x68
    uint64_t pad70;
    Info info;            // 0x78
};

class AuthenticationFlow;

template <class CallbackT, class Owner>
class CallbackBind : public CallbackT {
public:
    typedef void (Owner::*Handler)(CallbackT&);

    CallbackBind(Owner* apOwner, Handler apHandler) : pOwner(apOwner), pHandler(apHandler) {}
    virtual void Invoke() { (pOwner->*pHandler)(*this); }

    Owner* pOwner;      // 0x490
    Handler pHandler;   // 0x498
};

class AuthenticationFlowBase1 { public: virtual ~AuthenticationFlowBase1(); };
class AuthenticationFlowBase2 { public: virtual ~AuthenticationFlowBase2(); };
class AuthenticationFlow : public AuthenticationFlowBase1, public AuthenticationFlowBase2 {
};

}  // namespace bnet

typedef bnet::CallbackBind<bnet::Callback<bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo>, bnet::AuthenticationFlow> TokenCallbackBind;

TokenCallbackBind FUN_1426bd300(bnet::AuthenticationFlow* apOwner, TokenCallbackBind::Handler apHandler)
{
    return TokenCallbackBind(apOwner, apHandler);
}
}   // namespace f4m_1426bd300

// @f4 0x1426bd390
namespace f4m_1426bd390 {
namespace bnet
{
class LegalDocument {};

namespace _impl
{
template <class T>
class StdAllocator {};

template <class T, int N, int M, class Alloc>
class FixedVector {};
}

template <class T>
class UniquePtr {};

class HttpResponseInfo {};
class AuthenticationFlow {};

struct MethodPtr
{
    char raw[16];
};

class FixedString512
{
public:
    void* pHeap;          // +0x000
    bool  bSet;           // +0x008
    char  szBuf[0x1ff];   // +0x009

    FixedString512() : pHeap(0), bSet(false) {}
};

// no virtuals: the error fields live in their own base
class CallbackState
{
public:
    int64_t m_errorCode;  // +0x030
    int64_t m_unk38;      // +0x038

    CallbackState() : m_errorCode(-1) {}
};

class CallbackCore
{
public:
    virtual ~CallbackCore();

    int64_t m_requestId;  // +0x008
    bool    m_hasResult;  // +0x010
    void*   m_ptr18;      // +0x018
    void*   m_ptr20;      // +0x020
    void*   m_ptr28;      // +0x028

    CallbackCore()
        : m_requestId(-1)
        , m_hasResult(false)
        , m_ptr18(0)
        , m_ptr20(0)
        , m_ptr28(0)
    {
    }
};

template <class TResult, class TInfo>
class Callback : public CallbackCore, public CallbackState
{
public:
    FixedString512 m_str1;   // +0x040
    char           m_pad248[8]; // +0x248
    FixedString512 m_str2;   // +0x250
};

template <class TCallback, class TOwner>
class CallbackBind : public TCallback
{
public:
    TOwner*   m_owner;    // +0x458
    MethodPtr m_method;   // +0x460

    CallbackBind(TOwner* apOwner, MethodPtr aMethod)
        : m_method(aMethod)
    {
        m_owner = apOwner;
    }

    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<
    bnet::Callback<
        bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1, bnet::_impl::StdAllocator<bnet::LegalDocument> > >,
        bnet::HttpResponseInfo>,
    bnet::AuthenticationFlow>
    AuthLegalDocsCallbackBind;

// src: RTTI (bnet::CallbackBind for AuthenticationFlow)
AuthLegalDocsCallbackBind FUN_1426bd390(bnet::AuthenticationFlow* apOwner, bnet::MethodPtr aMethod)
{
    return AuthLegalDocsCallbackBind(apOwner, aMethod);
}
}   // namespace f4m_1426bd390

// @f4 0x1426bd400
namespace f4m_1426bd400 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    volatile unsigned char m38; // +0x38
    uint8_t pad39[0x27];
    void* m60; // +0x60
    __int64 m68; // +0x68
    int8_t pad70[0x8];
    void* m78; // +0x78
    unsigned char m80; // +0x80
    bool pad81[0x207];
    void* m288; // +0x288
    unsigned char m290; // +0x290
    uint8_t pad291[0x1ff];
    void* m490; // +0x490
    void* m498; // +0x498
    void* m4a0; // +0x4a0
    ~Object() throw() {}
    Object& operator=(const Object& rhs_) { m0 = rhs_.m0; m8 = rhs_.m8; m10 = rhs_.m10; m18 = rhs_.m18; m20 = rhs_.m20; m28 = rhs_.m28; m30 = rhs_.m30; m38 = rhs_.m38; m60 = rhs_.m60; m68 = rhs_.m68; m78 = rhs_.m78; m80 = rhs_.m80; m288 = rhs_.m288; m290 = rhs_.m290; m490 = rhs_.m490; m498 = rhs_.m498; m4a0 = rhs_.m4a0; memcpy(pad11, rhs_.pad11, sizeof(pad11)); memcpy(pad39, rhs_.pad39, sizeof(pad39)); memcpy(pad70, rhs_.pad70, sizeof(pad70)); memcpy(pad81, rhs_.pad81, sizeof(pad81)); memcpy(pad291, rhs_.pad291, sizeof(pad291)); return *this; }
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x47f];
    void* m490; // +0x490
    void* m498; // +0x498
    void* m4a0; // +0x4a0
    Object* FUN_1426bd400();
    Object2(const Object2& rhs_) { m8 = rhs_.m8; m10 = rhs_.m10; m490 = (&rhs_.m490)[0]; m498 = rhs_.m498; m4a0 = rhs_.m4a0; memcpy(pad0, rhs_.pad0, sizeof(pad0)); memcpy(pad11, rhs_.pad11, sizeof(pad11)); }
    Object2() {}
    __forceinline Object2& operator=(const Object2& rhs_) { m8 = (&rhs_.m8)[0]; m10 = rhs_.m10; m490 = rhs_.m490; m498 = rhs_.m498; m4a0 = rhs_.m4a0; memcpy(pad0, rhs_.pad0, sizeof(pad0)); memcpy(pad11, rhs_.pad11, sizeof(pad11)); return *this; }
};

extern unsigned char DAT_143070020[];
extern unsigned char DAT_143070180[];
extern Object* (*DAT_1465a34b8)(int);

Object* Object2::FUN_1426bd400()
{
    
    Object* ret_p2;
    {
      Object* result = (Object*)DAT_1465a34b8(0x4a8);
      if (0 != result)
      {
          result->m0 = DAT_143070020;
          result->m8 = this->m8;
          result->m10 = this->m10;
          (&result->m18)[0] = 0;
          result->m20 = 0;
          (&result->m28)[0] = 0;
          result->m30 = 0;
          result->m38 = 0;
          (&result->m20)[0] = (&result->m18)[0];
          result->m60 = 0;
          result->m68 = -1;
          result->m78 = 0;
          result->m80 = 0;
          result->m288 = 0;
          result->m290 = 0;
          result->m0 = DAT_143070180;
          result->m490 = this->m490;
          result->m498 = this->m498;
          result->m4a0 = (&this->m4a0)[0];
          { ret_p2 = result; goto exit_p2; }
      }
      ret_p2 = 0;
    }
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_1426bd400

// @f4 0x1426bd4c0
namespace f4m_1426bd4c0 {
// src: PDB 1.10.155

extern "C" void* (*DAT_1465a34b8)(size_t);

struct BaseCb_1426bd4c0;
void FUN_1426be020(BaseCb_1426bd4c0* self, const BaseCb_1426bd4c0* other);

struct __declspec(novtable) BaseCb_1426bd4c0 {
    virtual ~BaseCb_1426bd4c0();
    uint8_t unk08[0x488];
    __forceinline BaseCb_1426bd4c0(const BaseCb_1426bd4c0& o) {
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
class CallbackBind : public BaseCb_1426bd4c0 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_1426bd4c0(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo>, bnet::AuthenticationFlow> BindT_1426bd4c0;

BindT_1426bd4c0* New_1426bd4c0(const BindT_1426bd4c0& src)
{
    void* mem = DAT_1465a34b8(sizeof(BindT_1426bd4c0));
    return new (mem) BindT_1426bd4c0(src);
}
}   // namespace f4m_1426bd4c0

// @f4 0x1426bd550
namespace f4m_1426bd550 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_143045de8[];
    extern void* DAT_143070148[];
}

struct _1426bd550_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _1426bd550_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _1426bd550_Sub1 {
    uint64_t m00;
    _1426bd550_Sub1() : m00((uint64_t)-1) {}
};

struct _1426bd550_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426bd550_Sub2() : m00(0), m08(0) {}
};

struct _1426bd550_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426bd550_Zero3 z;
    _1426bd550_Sub1 s1;
    uint8_t pad38[8];
    _1426bd550_Sub2 s2;
    uint8_t pad50[0x200];
    _1426bd550_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _1426bd550_Base(const _1426bd550_Base& o)
        : vtbl(DAT_143045de8), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _1426bd550_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426bd550_CallbackBind : public _1426bd550_Base {
    _1426bd550_Tail tail;

    _1426bd550_CallbackBind(const _1426bd550_CallbackBind& o)
        : _1426bd550_Base(o)
    {
        vtbl = DAT_143070148;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _1426bd550_CallbackBind* Clone();
};

_1426bd550_CallbackBind* _1426bd550_CallbackBind::Clone() {
    return new _1426bd550_CallbackBind(*this);
}
}   // namespace f4m_1426bd550

// @f4 0x1426bd600
namespace f4m_1426bd600 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_143045de8[];
    extern void* DAT_143070148[];
}

struct _1426bd600_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1426bd600_MovePair(_1426bd600_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1426bd600_Sub1 {
    uint64_t m00;
    _1426bd600_Sub1() : m00((uint64_t)-1) {}
};

struct _1426bd600_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426bd600_Sub2() : m00(0), m08(0) {}
};

struct _1426bd600_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426bd600_MovePair mp;
    uint64_t p28;
    _1426bd600_Sub1 s1;
    uint8_t pad38[8];
    _1426bd600_Sub2 s2;
    uint8_t pad50[0x200];
    _1426bd600_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _1426bd600_Base(_1426bd600_Base& o)
        : vtbl(DAT_143045de8), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1426bd600_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426bd600_CallbackBind : public _1426bd600_Base {
    _1426bd600_Tail tail;

    _1426bd600_CallbackBind(_1426bd600_CallbackBind& o)
        : _1426bd600_Base(o)
    {
        vtbl = DAT_143070148;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _1426bd600_CallbackBind* MoveClone();
};

_1426bd600_CallbackBind* _1426bd600_CallbackBind::MoveClone() {
    return new _1426bd600_CallbackBind(*this);
}
}   // namespace f4m_1426bd600

// @f4 0x1426bd6c0
namespace f4m_1426bd6c0 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_1430700d8[];
    extern void* DAT_143070110[];
}

struct _1426bd6c0_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _1426bd6c0_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _1426bd6c0_Sub1 {
    uint64_t m00;
    _1426bd6c0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426bd6c0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426bd6c0_Sub2() : m00(0), m08(0) {}
};

struct _1426bd6c0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426bd6c0_Zero3 z;
    _1426bd6c0_Sub1 s1;
    uint8_t pad38[8];
    _1426bd6c0_Sub2 s2;
    uint8_t pad50[0x200];
    _1426bd6c0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _1426bd6c0_Base(const _1426bd6c0_Base& o)
        : vtbl(DAT_1430700d8), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _1426bd6c0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426bd6c0_CallbackBind : public _1426bd6c0_Base {
    _1426bd6c0_Tail tail;

    _1426bd6c0_CallbackBind(const _1426bd6c0_CallbackBind& o)
        : _1426bd6c0_Base(o)
    {
        vtbl = DAT_143070110;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _1426bd6c0_CallbackBind* Clone();
};

_1426bd6c0_CallbackBind* _1426bd6c0_CallbackBind::Clone() {
    return new _1426bd6c0_CallbackBind(*this);
}
}   // namespace f4m_1426bd6c0

// @f4 0x1426bd770
namespace f4m_1426bd770 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_1430700d8[];
    extern void* DAT_143070110[];
}

struct _1426bd770_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1426bd770_MovePair(_1426bd770_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1426bd770_Sub1 {
    uint64_t m00;
    _1426bd770_Sub1() : m00((uint64_t)-1) {}
};

struct _1426bd770_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426bd770_Sub2() : m00(0), m08(0) {}
};

struct _1426bd770_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426bd770_MovePair mp;
    uint64_t p28;
    _1426bd770_Sub1 s1;
    uint8_t pad38[8];
    _1426bd770_Sub2 s2;
    uint8_t pad50[0x200];
    _1426bd770_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _1426bd770_Base(_1426bd770_Base& o)
        : vtbl(DAT_1430700d8), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1426bd770_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426bd770_CallbackBind : public _1426bd770_Base {
    _1426bd770_Tail tail;

    _1426bd770_CallbackBind(_1426bd770_CallbackBind& o)
        : _1426bd770_Base(o)
    {
        vtbl = DAT_143070110;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _1426bd770_CallbackBind* MoveClone();
};

_1426bd770_CallbackBind* _1426bd770_CallbackBind::MoveClone() {
    return new _1426bd770_CallbackBind(*this);
}
}   // namespace f4m_1426bd770

// @f4 0x1426bd830
namespace f4m_1426bd830 {
extern void* (*DAT_1465a34b8)(size_t);
extern const void* const DAT_14303b2f8[];
extern const void* const DAT_1430701b8[];

// src: reasoned name from the callback's inline callable storage.
struct CallbackFunctionStorage
{
    void* callable;
    bool ownsCallable;
    __declspec(align(16)) std::aligned_storage<512, 16>::type inlineCallable;

    CallbackFunctionStorage() : callable(nullptr), ownsCallable(false) {}
};

// src: RTTI identifies the HTTP response callback and its wrapper.
struct HttpResponseCallback
{
    const void* const* virtualTable;
    void* context;
    bool enabled;

    HttpResponseCallback(const HttpResponseCallback& callback)
        : virtualTable(DAT_14303b2f8), context(callback.context), enabled(callback.enabled)
    {
    }
};

// src: reasoned name for the pending request pointer and its invalid ID.
struct CallbackRequestState
{
    CallbackRequestState()
    {
        // Q14: Clear the stored request pointer before setting the invalid ID.
        memset(&request, 0, sizeof(request));
        id = -1;
    }

    void* request;
    int64_t id;
};

// src: RTTI identifies the wrapper for the HTTP response callback.
struct HttpResponseCallbackWrapper : HttpResponseCallback
{
    CallbackRequestState pendingRequest;
    CallbackFunctionStorage onResponse;
    CallbackFunctionStorage onError;

    static void* operator new(size_t bytes) throw()
    {
        return DAT_1465a34b8(bytes);
    }

    static void operator delete(void* memory);

    explicit HttpResponseCallbackWrapper(const HttpResponseCallback& callback)
        : HttpResponseCallback(callback)
    {
        virtualTable = DAT_1430701b8;
    }
};

// src: reasoned name for allocating and initializing an HTTP response callback wrapper.
HttpResponseCallbackWrapper* CreateHttpResponseWrapper_bfa368bf(const HttpResponseCallback* callback)
{
    return new HttpResponseCallbackWrapper(*callback);
}
}   // namespace f4m_1426bd830

// @f4 0x1426bd8a0
namespace f4m_1426bd8a0 {
// The bnet library's allocation hook.  src: reasoned name
typedef void* (*BnetAllocate)(size_t size);
extern BnetAllocate DAT_1465a34b8;

// bnet::Callback<void_t, HttpResponseInfo> vtable.  src: RTTI
extern void* DAT_14303b2f8[];
// bnet::CallbackWrapper<..., lambda> vtable.  src: RTTI
extern void* DAT_1430701b8[];

// bnet::Callback<void_t, HttpResponseInfo>.  src: RTTI
struct ResponseCallback {
    void** vtable;

    ResponseCallback() { vtable = DAT_14303b2f8; }
};

// The captured state of the HTTP response lambda.  src: reasoned name
struct ResponseLambda {
    void* owner;
    bool flag;
    void* context;

    ResponseLambda(const ResponseLambda& other) : owner(other.owner), flag(other.flag), context(other.context) {}
};

// One buffer of the response (pointer, flag and inline storage).  src: reasoned name
struct ResponseBuffer {
    void* data;
    bool owned;
    char storage[0x207];

    ResponseBuffer() : data(0), owned(false) {}
};

// The result slot the wrapper fills in.  src: reasoned name
struct ResponseResult {
    int64_t status;
    int64_t unknown008;
    ResponseBuffer header;
    ResponseBuffer body;

    ResponseResult() : status(-1) {}
};

// bnet::CallbackWrapper holding an HTTP response lambda.  src: RTTI
struct ResponseCallbackWrapper : ResponseCallback {
    ResponseLambda lambda;
    ResponseResult result;

    ResponseCallbackWrapper(const ResponseCallbackWrapper& other) : lambda(other.lambda) { vtable = DAT_1430701b8; }

    ResponseCallbackWrapper* FUN_1426bd8a0() const;
};

// Makes a heap copy of this callback.
ResponseCallbackWrapper* ResponseCallbackWrapper::FUN_1426bd8a0() const
{
    ResponseCallbackWrapper* copy = 0;
    void* memory = DAT_1465a34b8(sizeof(ResponseCallbackWrapper));
    if (memory)
        copy = new (memory) ResponseCallbackWrapper(*this);
    return copy;
}
}   // namespace f4m_1426bd8a0

// @f4 0x1426bd920
namespace f4m_1426bd920 {
extern void* (*DAT_1465a34b8)(size_t size);
struct Block_1426bd920 {
    void* a;
    void* b;
    void* c;
    void* d;
};

// Clears the block's four pointers.
inline Block_1426bd920* InitBlock_1426bd920(Block_1426bd920* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    block->d = 0;
    return block;
}

// Allocates a cleared four-pointer block through the function at 0x1465a34b8.
Block_1426bd920* FUN_1426bd920()
{
    void* memory = DAT_1465a34b8(0x20);
    return memory ? InitBlock_1426bd920(static_cast<Block_1426bd920*>(memory)) : 0;
}
}   // namespace f4m_1426bd920

// @f4 0x1426bd960
namespace f4m_1426bd960 {
extern "C" void* (*DAT_1465a34b8)(unsigned int);
struct _FUN_1426dc3b0
{
    char storage[0x22668];
    static void* operator new(unsigned __int64 n, void* p) { return p; }
    static void operator delete(void* p, void*) {}
    _FUN_1426dc3b0(void*, void*, unsigned int, void*);
};
_FUN_1426dc3b0* FUN_1426bd960(void* a1, void** a2, unsigned int* a3, void* a4)
{
    return new (DAT_1465a34b8(0x22668u)) _FUN_1426dc3b0(a1, *a2, *a3, a4);
}
}   // namespace f4m_1426bd960

// @f4 0x1426bd9e0
namespace f4m_1426bd9e0 {
extern void* (*DAT_1465a34b8)(size_t);
// Opaque request type; the caller supplies the full allocation extent.
class _FUN_1426bb9f0 { public: _FUN_1426bb9f0(void*,void*,int,int,void*); };
_FUN_1426bb9f0* FUN_1426bd9e0(void* first,void* second,const int& third,const int& fourth,void* fifth) {
 return new(DAT_1465a34b8(0x22668)) _FUN_1426bb9f0(first,second,third,fourth,fifth);
}
}   // namespace f4m_1426bd9e0

// @f4 0x1426bda70
namespace f4m_1426bda70 {
namespace bnet { class SessionResumeTokenRequest {
public:
    SessionResumeTokenRequest(void *, void *, void *);
}; }
extern void* (*DAT_1465a34b8)(size_t);

// src: reasoned from the allocation and SessionResumeTokenRequest constructor
bnet::SessionResumeTokenRequest* CreateSessionResumeTokenRequest(void * first, void * second, void * third) {
    void* storage = DAT_1465a34b8(140904);
    return new (storage) bnet::SessionResumeTokenRequest(first, second, third);
}
}   // namespace f4m_1426bda70

// @f4 0x1426bdae0
namespace f4m_1426bdae0 {
struct MovePair_1426bdae0 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_1426bdae0& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_1426bdae0 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_1426bdae0 pair;

    void FUN_1426bdae0(MovePair_1426bdae0* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_1426bdae0::FUN_1426bdae0(MovePair_1426bdae0* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_1426bdae0

// @f4 0x1426bdb70
namespace f4m_1426bdb70 {
namespace bnet {

class BaseTarget_1426bdb70 {};
class DerivedSource_1426bdb70 : public BaseTarget_1426bdb70 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426bdb70> FUN_1426bdb70(
    bnet::UniquePtr<bnet::DerivedSource_1426bdb70>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426bdb70*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426bdb70> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426bdb70>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426bdb70>(static_cast<bnet::BaseTarget_1426bdb70*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426bdb70

// @f4 0x1426bdba0
namespace f4m_1426bdba0 {
extern const char DAT_142587520[];
void FUN_1426bdb70(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_1426bdba0(void* self, void* input, const void*, uintptr_t key)
{
    FUN_1426bdb70(self, input, DAT_142587520, key, 0);
    return self;
}
}   // namespace f4m_1426bdba0

// @f4 0x1426bdbd0
namespace f4m_1426bdbd0 {
namespace bnet {

class BaseTarget_1426bdbd0 {};
class DerivedSource_1426bdbd0 : public BaseTarget_1426bdbd0 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426bdbd0> FUN_1426bdbd0(
    bnet::UniquePtr<bnet::DerivedSource_1426bdbd0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426bdbd0*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426bdbd0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426bdbd0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426bdbd0>(static_cast<bnet::BaseTarget_1426bdbd0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426bdbd0

// @f4 0x1426bdc00
namespace f4m_1426bdc00 {
extern const char DAT_1426bd100[];
void FUN_1426bdbd0(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_1426bdc00(void* self, void* input, const void*, uintptr_t key)
{
    FUN_1426bdbd0(self, input, DAT_1426bd100, key, 0);
    return self;
}
}   // namespace f4m_1426bdc00

// @f4 0x1426bdc30
namespace f4m_1426bdc30 {
namespace bnet {

class BaseTarget_1426bdc30 {};
class DerivedSource_1426bdc30 : public BaseTarget_1426bdc30 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426bdc30> FUN_1426bdc30(
    bnet::UniquePtr<bnet::DerivedSource_1426bdc30>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426bdc30*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426bdc30> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426bdc30>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426bdc30>(static_cast<bnet::BaseTarget_1426bdc30*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426bdc30

// @f4 0x1426bdc60
namespace f4m_1426bdc60 {
struct Request1426bdc60;
// The completion callback.
void FUN_1425b9260(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_1426bdc30(Request1426bdc60* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1426bdc60 {
    Request1426bdc60* FUN_1426bdc60(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425b9260 as its callback.
Request1426bdc60* Request1426bdc60::FUN_1426bdc60(void* name, void* unused, void* context)
{
    FUN_1426bdc30(this, name, FUN_1425b9260, context, 0);
    return this;
}
}   // namespace f4m_1426bdc60

// @f4 0x1426bdc90
namespace f4m_1426bdc90 {
namespace bnet {

class BaseTarget_1426bdc90 {};
class DerivedSource_1426bdc90 : public BaseTarget_1426bdc90 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426bdc90> FUN_1426bdc90(
    bnet::UniquePtr<bnet::DerivedSource_1426bdc90>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426bdc90*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426bdc90> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426bdc90>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426bdc90>(static_cast<bnet::BaseTarget_1426bdc90*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426bdc90

// @f4 0x1426bdcc0
namespace f4m_1426bdcc0 {
extern const char DAT_1426bd130[];
void FUN_1426bdc90(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_1426bdcc0(void* self, void* input, const void*, uintptr_t key)
{
    FUN_1426bdc90(self, input, DAT_1426bd130, key, 0);
    return self;
}
}   // namespace f4m_1426bdcc0

// @f4 0x1426bdcf0
namespace f4m_1426bdcf0 {
// src: PDB 1.10.155
namespace bnet {
class BaseCallback {};
class AccountResult;
class AccountAuthenticationStatus;
template <class Result, class Status>
class Callback : public BaseCallback {};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr(T* ptr, Deleter deleter) : ptr(ptr), deleter(deleter) {}
    UniquePtr(UniquePtr&& other) : ptr(other.Release()), deleter(other.deleter) {}
    ~UniquePtr()
    {
        if (ptr)
            deleter(ptr);
    }

    T* Release()
    {
        T* result = ptr;
        ptr = 0;
        return result;
    }

    template <class Base, class Derived>
    static UniquePtr<Base> StaticCast(UniquePtr<Derived>&& src, void (*deleter)(Base*));

private:
    T* ptr;
    Deleter deleter;
};

typedef Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> AccountCallback;

// src: PDB 1.10.155
template <>
template <>
UniquePtr<BaseCallback> UniquePtr<AccountCallback>::StaticCast<BaseCallback, AccountCallback>(
    UniquePtr<AccountCallback>&& src, void (*deleter)(BaseCallback*))
{
    UniquePtr<AccountCallback> owner(static_cast<UniquePtr<AccountCallback>&&>(src));
    UniquePtr<BaseCallback> result(static_cast<BaseCallback*>(owner.Release()), deleter);
    return result;
}
}
}   // namespace f4m_1426bdcf0

// @f4 0x1426bdd20
namespace f4m_1426bdd20 {
struct Request1426bdd20;
// The completion callback.
void FUN_1425fbb30(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_1426bdcf0(Request1426bdd20* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1426bdd20 {
    Request1426bdd20* FUN_1426bdd20(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425fbb30 as its callback.
Request1426bdd20* Request1426bdd20::FUN_1426bdd20(void* name, void* unused, void* context)
{
    FUN_1426bdcf0(this, name, FUN_1425fbb30, context, 0);
    return this;
}
}   // namespace f4m_1426bdd20

// @f4 0x1426bdd50
namespace f4m_1426bdd50 {
struct BnetStringView_1426bdd50 { const char* data; size_t size; };
struct BnetBuffer_1426bdd50;
void FUN_1425ab850(BnetBuffer_1426bdd50* self, const char* data, size_t size);
struct BnetBuffer_1426bdd50 { char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
  void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
  BnetBuffer_1426bdd50& Assign(const BnetStringView_1426bdd50& v); };
BnetBuffer_1426bdd50& BnetBuffer_1426bdd50::Assign(const BnetStringView_1426bdd50& v) { Clear(); FUN_1425ab850(this, v.data, v.size); return *this; }
}   // namespace f4m_1426bdd50

// @f4 0x1426bdd90
namespace f4m_1426bdd90 {
struct BnetStringView_1426bdd90 { const char* data; size_t size; };
struct BnetBuffer_1426bdd90;
void FUN_142594c00(BnetBuffer_1426bdd90* self, const char* data, size_t size);
struct BnetBuffer_1426bdd90 { char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
  void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
  BnetBuffer_1426bdd90& Assign(const BnetStringView_1426bdd90& v); };
BnetBuffer_1426bdd90& BnetBuffer_1426bdd90::Assign(const BnetStringView_1426bdd90& v) { Clear(); FUN_142594c00(this, v.data, v.size); return *this; }
}   // namespace f4m_1426bdd90
