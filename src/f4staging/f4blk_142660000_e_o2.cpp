// src/f4staging/f4blk_142660000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <memory>

// @f4 0x14266e290
namespace f4m_14266e290 {
extern "C" char DAT_14304e2d8;
extern "C" char DAT_143038348;
extern "C" void FUN_1425ff040(void*);

struct Obj
{
    void* m_vtable;
    unsigned __int64 m_f00;
    unsigned __int64 m_f08;
    unsigned __int64 m_f10;
    unsigned __int64 m_f18;
    unsigned __int64 m_f20;
    unsigned __int64 m_f28;
    unsigned __int64 m_f30;
    unsigned __int64 m_f38;
};

// src: PC_PDB_2019 0x14266e290
void FUN_14266e290(Obj* self)
{
    try {
        self->m_vtable = &DAT_14304e2d8;
        FUN_1425ff040((char*)self + 24);
        try { self->m_vtable = &DAT_143038348; } catch (...) { self->m_vtable = &DAT_143038348; }
    } catch (...) { self->m_vtable = &DAT_143038348; }
}
}   // namespace f4m_14266e290

// @f4 0x14266e2d0
namespace f4m_14266e2d0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14266e2d0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14266e2d0

// @f4 0x14266e330
namespace f4m_14266e330 {
namespace bnet {

class HttpResponseInfo;
class SessionAuthResult;

class BaseCallback
{
public:
    virtual ~BaseCallback() throw() {}
    char pad08[0x10];
};

class Target_FUN_1425ff040
{
public:
    ~Target_FUN_1425ff040();
    char data[0x20];
};

template <class R, class A>
class Callback : public BaseCallback
{
public:
    virtual ~Callback();
    void* FUN_14266e330(uint32_t flags);
    Target_FUN_1425ff040 m_target;      // 0x18
};

typedef Callback<SessionAuthResult, HttpResponseInfo> SessionAuthCallback;

}

template <>
bnet::SessionAuthCallback::~Callback()
{
}

// src: PC_PDB_2019 0x14266e330 (deleting destructor)
template <>
void* bnet::SessionAuthCallback::FUN_14266e330(uint32_t flags)
{
    this->bnet::SessionAuthCallback::~Callback();
    if (flags & 1)
        operator delete(this);
    return this;
}

template class bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>;
}   // namespace f4m_14266e330

// @f4 0x14266e390
namespace f4m_14266e390 {
void FUN_1426befa0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14266e390(void* apArg1, int apArg2)
{
    FUN_1426befa0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14266e390

// @f4 0x14266e3c0
namespace f4m_14266e3c0 {
extern "C" void FUN_1425fd700(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void FUN_14266e3c0(Obj* self) {
    void* r9 = self->pA40;
    if (!self->flag10) {
        FUN_1425fd700(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, r9, &self->uA48);
}
}   // namespace f4m_14266e3c0

// @f4 0x14266e420
namespace f4m_14266e420 {
class CallbackBind_14266e420;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266e420Ptr
{
public:
    ~CallbackBind_14266e420Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266e420* m_ptr;
    void (*m_deleter)(CallbackBind_14266e420*);
};

CallbackBind_14266e420Ptr FUN_14266dad0(const CallbackBind_14266e420& source);
FUN_1425fee70 FUN_14266de70(CallbackBind_14266e420Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266e420.
class CallbackBind_14266e420
{
public:
    virtual FUN_1425fee70 Clone() const;
};

// src: PDB 1.10.155 0x14266e420
FUN_1425fee70 CallbackBind_14266e420::Clone() const
{
    return FUN_14266de70(FUN_14266dad0(*this));
}
}   // namespace f4m_14266e420

// @f4 0x14266e480
namespace f4m_14266e480 {
class CallbackBind_14266e480;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266e480Ptr
{
public:
    ~CallbackBind_14266e480Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266e480* m_ptr;
    void (*m_deleter)(CallbackBind_14266e480*);
};

CallbackBind_14266e480Ptr FUN_14266db30(CallbackBind_14266e480& source);
FUN_1425fee70 FUN_14266de70(CallbackBind_14266e480Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266e480.
class CallbackBind_14266e480
{
public:
    virtual FUN_1425fee70 MakePtr();
};

// src: PDB 1.10.155 0x14266e480
FUN_1425fee70 CallbackBind_14266e480::MakePtr()
{
    return FUN_14266de70(FUN_14266db30(*this));
}
}   // namespace f4m_14266e480

// @f4 0x14266e4e0
namespace f4m_14266e4e0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14266e4e0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14266e4e0

// @f4 0x14266e530
namespace f4m_14266e530 {
extern "C" void FUN_14266e6b0(void* object);

// A holder that owns one object together with the function that releases it.
// src: reasoned name
struct Holder {
    void* object;
    void (*release)(void*);
};

// The state word published while the holder is attached.  src: reasoned name
struct AttachState {
    volatile int32_t state;
    char pad[0x0c];
};

// Attaches an object to a holder and installs its release function.
// src: reasoned name
extern "C" Holder* FUN_14266e530(Holder* out, void* object)
{
    AttachState state = { 0 };
    out->object = object;
    out->release = &FUN_14266e6b0;
    return out;
}
}   // namespace f4m_14266e530

// @f4 0x14266e560
namespace f4m_14266e560 {
// The SDK's allocation hook; the creator's extra arguments are handed on to it.  src: reasoned name
extern void* (*DAT_1465a34b8)(size_t size, void* first, void* second, void* third, int flags);

// The argument passed on to the new object.  src: reasoned name
struct Source {
    char unknown000[1];
};

// The object being created.  src: reasoned name
struct Created {
    char unknown000[0xe88];
};

// Constructs the object in the given memory.  src: reasoned name
Created* FUN_14266ea60(void* memory, Source* source);

// An owning pointer to the created object.  src: reasoned name
struct OwnedPtr {
    char unknown000[8];
};

// Takes ownership of the created object.  src: reasoned name
OwnedPtr* FUN_14266e530(OwnedPtr* owner, Created* created);

// Allocates and constructs the object, then hands it to an owning pointer.
OwnedPtr* FUN_14266e560(OwnedPtr* result, Source* source, void* second, void* third)
{
    void* memory = DAT_1465a34b8(sizeof(Created), source, second, third, 0);
    Created* created = memory ? FUN_14266ea60(memory, source) : nullptr;
    FUN_14266e530(result, created);
    return result;
}
}   // namespace f4m_14266e560

// @f4 0x14266e5c0
namespace f4m_14266e5c0 {
// src: PDB 1.10.155

extern "C" void* (*DAT_1465a34b8)(size_t);

struct BaseCb_14266e5c0;
void FUN_1425fdff0(BaseCb_14266e5c0* self, const BaseCb_14266e5c0* other);

struct __declspec(novtable) BaseCb_14266e5c0 {
    virtual ~BaseCb_14266e5c0();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_14266e5c0(const BaseCb_14266e5c0& o) {
        FUN_1425fdff0(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class SessionResumeFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_14266e5c0 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_14266e5c0(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::SessionResumeFlow> BindT_14266e5c0;

struct SharedPtr_14266e5c0;
void FUN_14266e530(SharedPtr_14266e5c0* self, BindT_14266e5c0* ptr);

struct SharedPtr_14266e5c0 {
    void* p;
    SharedPtr_14266e5c0(BindT_14266e5c0* ptr) { FUN_14266e530(this, ptr); }
    ~SharedPtr_14266e5c0();
};

SharedPtr_14266e5c0 Create_14266e5c0(const BindT_14266e5c0& src)
{
    void* mem = DAT_1465a34b8(sizeof(BindT_14266e5c0));
    return SharedPtr_14266e5c0(new (mem) BindT_14266e5c0(src));
}
}   // namespace f4m_14266e5c0

// @f4 0x14266e680
namespace f4m_14266e680 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_14266e680(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14266e680

// @f4 0x14266e6b0
namespace f4m_14266e6b0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_14266e6b0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14266e6b0

// @f4 0x14266e6e0
namespace f4m_14266e6e0 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305f668[];
    void FUN_1425fea60(void*);
}

struct MemFnPtr_14266e6e0 {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj_14266e6e0 {
    uint8_t buf[0xA28];
    InnerObj_14266e6e0() { FUN_1425fea60(this); }
    ~InnerObj_14266e6e0();
};

struct SubA_14266e6e0 {
    uint64_t f0;
    uint64_t f8;
    SubA_14266e6e0() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf_14266e6e0 {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf_14266e6e0() : ptr(0), flag(0) {}
};

struct CallbackBase_14266e6e0 {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj_14266e6e0 inner;
    SubA_14266e6e0 subA;
    SubBuf_14266e6e0 subB;
    SubBuf_14266e6e0 subC;

    CallbackBase_14266e6e0()
        : vftable(DAT_14304e2d8), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase_14266e6e0();
};

struct CallbackBind_14266e6e0 : CallbackBase_14266e6e0 {
    void* target;
    MemFnPtr_14266e6e0 fn;

    CallbackBind_14266e6e0(void* t, MemFnPtr_14266e6e0 f) : CallbackBase_14266e6e0(), target(t), fn(f) {
        vftable = DAT_14305f668;
    }
};

CallbackBind_14266e6e0 FUN_14266e6e0(void* target, MemFnPtr_14266e6e0 fn) {
    return CallbackBind_14266e6e0(target, fn);
}
}   // namespace f4m_14266e6e0

// @f4 0x14266e790
namespace f4m_14266e790 {
extern "C" __declspec(dllimport) void* __stdcall FUN_1465a34b8(int);

void FUN_14266ea60(void*, void*);

void FUN_14266e790(void* apArg1)
{
    void* result = FUN_1465a34b8(0xe88);
    if (result != 0)
    {
        FUN_14266ea60(result, apArg1);
    }
}
}   // namespace f4m_14266e790

// @f4 0x14266e7c0
namespace f4m_14266e7c0 {
// src: PDB 1.10.155

extern "C" void* (*DAT_1465a34b8)(size_t);

struct BaseCb_14266e7c0;
void FUN_1425fdff0(BaseCb_14266e7c0* self, const BaseCb_14266e7c0* other);

struct __declspec(novtable) BaseCb_14266e7c0 {
    virtual ~BaseCb_14266e7c0();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_14266e7c0(const BaseCb_14266e7c0& o) {
        FUN_1425fdff0(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class SessionResumeFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_14266e7c0 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_14266e7c0(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::SessionResumeFlow> BindT_14266e7c0;

BindT_14266e7c0* New_14266e7c0(const BindT_14266e7c0& src)
{
    void* mem = DAT_1465a34b8(sizeof(BindT_14266e7c0));
    return new (mem) BindT_14266e7c0(src);
}
}   // namespace f4m_14266e7c0

// @f4 0x14266e850
namespace f4m_14266e850 {
extern void* (*DAT_1465a34b8)(size_t);
// Opaque request type; the caller supplies the full allocation extent.
class _FUN_1426b9ec0 { public: _FUN_1426b9ec0(void*,void*,void*); };
_FUN_1426b9ec0* FUN_14266e850(void* const& first,void* second,void* third) {
 return new(DAT_1465a34b8(0x22670)) _FUN_1426b9ec0(first,second,third);
}
}   // namespace f4m_14266e850

// @f4 0x14266e8c0
namespace f4m_14266e8c0 {
namespace bnet {

class BaseTarget_14266e8c0 {};
class DerivedSource_14266e8c0 : public BaseTarget_14266e8c0 {};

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
bnet::UniquePtr<bnet::BaseTarget_14266e8c0> FUN_14266e8c0(
    bnet::UniquePtr<bnet::DerivedSource_14266e8c0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14266e8c0*))
{
    bnet::UniquePtr<bnet::DerivedSource_14266e8c0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14266e8c0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14266e8c0>(static_cast<bnet::BaseTarget_14266e8c0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14266e8c0

// @f4 0x14266e8f0
namespace f4m_14266e8f0 {
struct Request14266e8f0;
// The completion callback.
void FUN_1425fd830(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_14266e8c0(Request14266e8f0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request14266e8f0 {
    Request14266e8f0* FUN_14266e8f0(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425fd830 as its callback.
Request14266e8f0* Request14266e8f0::FUN_14266e8f0(void* name, void* unused, void* context)
{
    FUN_14266e8c0(this, name, FUN_1425fd830, context, 0);
    return this;
}
}   // namespace f4m_14266e8f0

// @f4 0x14266e960
namespace f4m_14266e960 {
extern const void* const DAT_14305f668[];
extern uint8_t* FUN_1425fdff0(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback_14266e960(uint8_t* dest, const uint8_t* source) {
    FUN_1425fdff0(dest, source);
    *reinterpret_cast<const void* const**>(dest) = DAT_14305f668;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace f4m_14266e960

// @f4 0x14266e9c0
namespace f4m_14266e9c0 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305f668[];
    void __fastcall FUN_1425fea60(void* p);
}

struct _14266e9c0_Pair {
    uint64_t a;
    uint64_t b;
};

struct _14266e9c0_Sub1 {
    uint64_t m00;
    _14266e9c0_Sub1() : m00((uint64_t)-1) {}
};

struct _14266e9c0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266e9c0_Sub2() : m00(0), m08(0) {}
};

struct _14266e9c0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14266e9c0_Base() {
        vtbl = DAT_14304e2d8;
        m08 = (uint64_t)-1;
        m10 = 0;
        FUN_1425fea60(inner18);
    }
};

struct _14266e9c0_CallbackBind : public _14266e9c0_Base {
    uint64_t a40;
    _14266e9c0_Sub1 s1;
    uint8_t padA50[8];
    _14266e9c0_Sub2 s2;
    uint8_t padA68[0x200];
    _14266e9c0_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _14266e9c0_Pair fn;

    _14266e9c0_CallbackBind(void* tgt, const _14266e9c0_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_14266e9c0_CallbackBind::_14266e9c0_CallbackBind(void* tgt, const _14266e9c0_Pair* method)
    : _14266e9c0_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = DAT_14305f668;
    fn = *method;
}
}   // namespace f4m_14266e9c0

// @f4 0x14266ea60
namespace f4m_14266ea60 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305f668[];
    void __fastcall FUN_1425fea60(void* p);
}

struct _14266ea60_Sub1 {
    uint64_t m00;
    _14266ea60_Sub1() : m00((uint64_t)-1) {}
};

struct _14266ea60_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266ea60_Sub2() : m00(0), m08(0) {}
};

struct _14266ea60_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14266ea60_Base(const _14266ea60_Base& o) {
        vtbl = DAT_14304e2d8;
        m08 = o.m08;
        m10 = o.m10;
        FUN_1425fea60(inner18);
    }
};

struct _14266ea60_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14266ea60_CallbackWrapper : public _14266ea60_Base {
    uint64_t a40;
    _14266ea60_Sub1 s1;
    uint8_t padA50[8];
    _14266ea60_Sub2 s2;
    uint8_t padA68[0x200];
    _14266ea60_Sub2 s3;
    uint8_t padC78[0x1f8];
    _14266ea60_Tail tail;

    _14266ea60_CallbackWrapper(const _14266ea60_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_14266ea60_CallbackWrapper::_14266ea60_CallbackWrapper(const _14266ea60_CallbackWrapper& o)
    : _14266ea60_Base(o)
    , a40(0)
{
    vtbl = DAT_14305f668;
    tail = o.tail;
}
}   // namespace f4m_14266ea60

// @f4 0x14266ed10
namespace f4m_14266ed10 {
extern "C" char DAT_14304e2d8;
extern "C" char DAT_143038348;
extern "C" void FUN_1425ff040(void*);

struct Obj
{
    void* m_vtable;
    unsigned __int64 m_f00;
    unsigned __int64 m_f08;
    unsigned __int64 m_f10;
    unsigned __int64 m_f18;
    unsigned __int64 m_f20;
    unsigned __int64 m_f28;
    unsigned __int64 m_f30;
    unsigned __int64 m_f38;
};

// src: PC_PDB_2019 0x14266ed10
void FUN_14266ed10(Obj* self)
{
    try {
        self->m_vtable = &DAT_14304e2d8;
        FUN_1425ff040((char*)self + 24);
        try { self->m_vtable = &DAT_143038348; } catch (...) { self->m_vtable = &DAT_143038348; }
    } catch (...) { self->m_vtable = &DAT_143038348; }
}
}   // namespace f4m_14266ed10

// @f4 0x14266ed50
namespace f4m_14266ed50 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14266ed50(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14266ed50

// @f4 0x14266edb0
namespace f4m_14266edb0 {
// src: placeholder name FUN_14266edb0 (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
// Scalar deleting destructor written as the real destructor chain: the Callback vtable is stored, the
// bound member is destroyed, then the base step stores the BaseCallback vtable; free when the flag is set.
extern void *DAT_14304e2d8;
extern void *DAT_143038348;
void FUN_1425ff040(void *member);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundMember {
	char storage[1];
	~BoundMember() { FUN_1425ff040(this); }
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &DAT_143038348; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundMember bound;
};

void *FUN_14266edb0(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14304e2d8;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_14266edb0

// @f4 0x14266ee10
namespace f4m_14266ee10 {
void FUN_1426befa0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14266ee10(void* apArg1, int apArg2)
{
    FUN_1426befa0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14266ee10

// @f4 0x14266ee40
namespace f4m_14266ee40 {
extern "C" void FUN_1425fd700(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void FUN_14266ee40(Obj* self) {
    void* r9 = self->pA40;
    if (!self->flag10) {
        FUN_1425fd700(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, r9, &self->uA48);
}
}   // namespace f4m_14266ee40

// @f4 0x14266eea0
namespace f4m_14266eea0 {
class CallbackBind_14266eea0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266eea0Ptr
{
public:
    ~CallbackBind_14266eea0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266eea0* m_ptr;
    void (*m_deleter)(CallbackBind_14266eea0*);
};

CallbackBind_14266eea0Ptr FUN_14266e560(const CallbackBind_14266eea0& source);
FUN_1425fee70 FUN_14266e8f0(CallbackBind_14266eea0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266eea0.
class CallbackBind_14266eea0
{
public:
    virtual FUN_1425fee70 Clone() const;
};

// src: PDB 1.10.155 0x14266eea0
FUN_1425fee70 CallbackBind_14266eea0::Clone() const
{
    return FUN_14266e8f0(FUN_14266e560(*this));
}
}   // namespace f4m_14266eea0

// @f4 0x14266ef00
namespace f4m_14266ef00 {
class CallbackBind_14266ef00;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266ef00Ptr
{
public:
    ~CallbackBind_14266ef00Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266ef00* m_ptr;
    void (*m_deleter)(CallbackBind_14266ef00*);
};

CallbackBind_14266ef00Ptr FUN_14266e5c0(CallbackBind_14266ef00& source);
FUN_1425fee70 FUN_14266e8f0(CallbackBind_14266ef00Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266ef00.
class CallbackBind_14266ef00
{
public:
    virtual FUN_1425fee70 MakePtr();
};

// src: PDB 1.10.155 0x14266ef00
FUN_1425fee70 CallbackBind_14266ef00::MakePtr()
{
    return FUN_14266e8f0(FUN_14266e5c0(*this));
}
}   // namespace f4m_14266ef00

// @f4 0x14266ef60
namespace f4m_14266ef60 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14266ef60(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14266ef60

// @f4 0x14266efb0
namespace f4m_14266efb0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_14266f110(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_14266efb0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_14266f110);
}
}   // namespace f4m_14266efb0

// @f4 0x14266efe0
namespace f4m_14266efe0 {
// The base and bound vtables of the callback, and the engine callback allocator.
// src: RTTI, and the allocator is shared by every bnet callback clone
extern "C" char DAT_14303b2f8[];
extern "C" char DAT_14305f838[];
extern "C" void* (*DAT_1465a34b8)(size_t size);

// The stack scratch the callback factory keeps while it builds the clone.
// src: reasoned name
struct CallbackAllocState {
    volatile int32_t state;   // 0x00
    uint8_t pad04[12];        // 0x04
};

// The base half of the callback object: its vtable, the handler it copies from
// the source and the fields a fresh clone clears.  src: RTTI (bnet::Callback)
struct CallbackBase {
    void* vptr;                        // 0x000
    void* field008;                    // 0x008
    bool field010;                     // 0x010
    uint8_t pad011[7];                 // 0x011
    void* field018;                    // 0x018
    uint64_t field020;                 // 0x020
    uint8_t pad028[8];                 // 0x028
    void* field030;                    // 0x030
    bool field038;                     // 0x038
    uint8_t pad039[0x240 - 0x039];     // 0x039
    void* field240;                    // 0x240
    bool field248;                     // 0x248
    uint8_t pad249[0x448 - 0x249];     // 0x249

    CallbackBase(const CallbackBase& source)
        : vptr(DAT_14303b2f8)
        , field008(source.field008)
        , field010(source.field010)
        , field018(0)
        , field020(0xFFFFFFFFFFFFFFFFull)
        , field030(0)
        , field038(0)
        , field240(0)
        , field248(0)
    {
    }
};

// The bound callback: the base half plus the three pointers that bind it to the
// flow object.  src: RTTI (bnet::CallbackBind)
struct CallbackBind : CallbackBase {
    void* field448;   // 0x448
    void* field450;   // 0x450
    void* field458;   // 0x458

    CallbackBind(const CallbackBind& source)
        : CallbackBase(source)
    {
        vptr = DAT_14305f838;
        field448 = source.field448;
        field450 = source.field450;
        field458 = source.field458;
    }

    // The clone is taken from the engine's callback allocator.  src: reasoned name
    static void* operator new(size_t size) { return DAT_1465a34b8(size); }
};

// Installs a callback object into the holder.  src: reasoned name
extern "C" void* FUN_14266efb0(void* holder, void* object);

// Clones the source callback and installs the clone in the holder.
// src: reasoned name
void* FUN_14266efe0(void* self, const CallbackBind* source)
{
    CallbackAllocState state;
    state.state = 0;

    CallbackBind* copy = new CallbackBind(*source);

    FUN_14266efb0(self, copy);
    return self;
}
}   // namespace f4m_14266efe0
