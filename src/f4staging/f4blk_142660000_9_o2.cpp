// src/f4staging/f4blk_142660000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x142669040
namespace f4m_142669040 {
class CallbackBind_142669040;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142669040Ptr
{
public:
    ~CallbackBind_142669040Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142669040* m_ptr;
    void (*m_deleter)(CallbackBind_142669040*);
};

CallbackBind_142669040Ptr FUN_1426686d0(const CallbackBind_142669040& source);
FUN_1425fee70 FUN_142668a80(CallbackBind_142669040Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142669040.
class CallbackBind_142669040
{
public:
    virtual FUN_1425fee70 Clone() const;
};

// src: PDB 1.10.155 0x142669040
FUN_1425fee70 CallbackBind_142669040::Clone() const
{
    return FUN_142668a80(FUN_1426686d0(*this));
}
}   // namespace f4m_142669040

// @f4 0x1426690a0
namespace f4m_1426690a0 {
class CallbackBind_1426690a0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1426690a0Ptr
{
public:
    ~CallbackBind_1426690a0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426690a0* m_ptr;
    void (*m_deleter)(CallbackBind_1426690a0*);
};

CallbackBind_1426690a0Ptr FUN_142668730(CallbackBind_1426690a0& source);
FUN_1425fee70 FUN_142668a80(CallbackBind_1426690a0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1426690a0.
class CallbackBind_1426690a0
{
public:
    virtual FUN_1425fee70 MakePtr();
};

// src: PDB 1.10.155 0x1426690a0
FUN_1425fee70 CallbackBind_1426690a0::MakePtr()
{
    return FUN_142668a80(FUN_142668730(*this));
}
}   // namespace f4m_1426690a0

// @f4 0x142669100
namespace f4m_142669100 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142669100(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142669100

// @f4 0x142669160
namespace f4m_142669160 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1426692e0(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142669160(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1426692e0);
}
}   // namespace f4m_142669160

// @f4 0x142669190
namespace f4m_142669190 {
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
Created* FUN_1426696a0(void* memory, Source* source);

// An owning pointer to the created object.  src: reasoned name
struct OwnedPtr {
    char unknown000[8];
};

// Takes ownership of the created object.  src: reasoned name
OwnedPtr* FUN_142669160(OwnedPtr* owner, Created* created);

// Allocates and constructs the object, then hands it to an owning pointer.
OwnedPtr* FUN_142669190(OwnedPtr* result, Source* source, void* second, void* third)
{
    void* memory = DAT_1465a34b8(sizeof(Created), source, second, third, 0);
    Created* created = memory ? FUN_1426696a0(memory, source) : nullptr;
    FUN_142669160(result, created);
    return result;
}
}   // namespace f4m_142669190

// @f4 0x1426691f0
namespace f4m_1426691f0 {
// src: PDB 1.10.155

extern "C" void* (*DAT_1465a34b8)(size_t);

struct BaseCb_1426691f0;
void FUN_1425fdff0(BaseCb_1426691f0* self, const BaseCb_1426691f0* other);

struct __declspec(novtable) BaseCb_1426691f0 {
    virtual ~BaseCb_1426691f0();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_1426691f0(const BaseCb_1426691f0& o) {
        FUN_1425fdff0(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountLinkConflictResolveFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_1426691f0 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_1426691f0(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountLinkConflictResolveFlow> BindT_1426691f0;

struct SharedPtr_1426691f0;
void FUN_142669160(SharedPtr_1426691f0* self, BindT_1426691f0* ptr);

struct SharedPtr_1426691f0 {
    void* p;
    SharedPtr_1426691f0(BindT_1426691f0* ptr) { FUN_142669160(this, ptr); }
    ~SharedPtr_1426691f0();
};

SharedPtr_1426691f0 Create_1426691f0(const BindT_1426691f0& src)
{
    void* mem = DAT_1465a34b8(sizeof(BindT_1426691f0));
    return SharedPtr_1426691f0(new (mem) BindT_1426691f0(src));
}
}   // namespace f4m_1426691f0

// @f4 0x1426692b0
namespace f4m_1426692b0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426692b0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426692b0

// @f4 0x1426692e0
namespace f4m_1426692e0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426692e0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426692e0

// @f4 0x142669310
namespace f4m_142669310 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305e6f8[];
    void FUN_1425fea60(void*);
}

struct MemFnPtr_142669310 {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj_142669310 {
    uint8_t buf[0xA28];
    InnerObj_142669310() { FUN_1425fea60(this); }
    ~InnerObj_142669310();
};

struct SubA_142669310 {
    uint64_t f0;
    uint64_t f8;
    SubA_142669310() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf_142669310 {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf_142669310() : ptr(0), flag(0) {}
};

struct CallbackBase_142669310 {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj_142669310 inner;
    SubA_142669310 subA;
    SubBuf_142669310 subB;
    SubBuf_142669310 subC;

    CallbackBase_142669310()
        : vftable(DAT_14304e2d8), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase_142669310();
};

struct CallbackBind_142669310 : CallbackBase_142669310 {
    void* target;
    MemFnPtr_142669310 fn;

    CallbackBind_142669310(void* t, MemFnPtr_142669310 f) : CallbackBase_142669310(), target(t), fn(f) {
        vftable = DAT_14305e6f8;
    }
};

CallbackBind_142669310 FUN_142669310(void* target, MemFnPtr_142669310 fn) {
    return CallbackBind_142669310(target, fn);
}
}   // namespace f4m_142669310

// @f4 0x1426693c0
namespace f4m_1426693c0 {
extern "C" __declspec(dllimport) void* __stdcall FUN_1465a34b8(int);

void FUN_1426696a0(void*, void*);

void FUN_1426693c0(void* apArg1)
{
    void* result = FUN_1465a34b8(0xe88);
    if (result != 0)
    {
        FUN_1426696a0(result, apArg1);
    }
}
}   // namespace f4m_1426693c0

// @f4 0x1426693f0
namespace f4m_1426693f0 {
// src: PDB 1.10.155

extern "C" void* (*DAT_1465a34b8)(size_t);

struct BaseCb_1426693f0;
void FUN_1425fdff0(BaseCb_1426693f0* self, const BaseCb_1426693f0* other);

struct __declspec(novtable) BaseCb_1426693f0 {
    virtual ~BaseCb_1426693f0();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_1426693f0(const BaseCb_1426693f0& o) {
        FUN_1425fdff0(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountLinkConflictResolveFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_1426693f0 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_1426693f0(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountLinkConflictResolveFlow> BindT_1426693f0;

BindT_1426693f0* New_1426693f0(const BindT_1426693f0& src)
{
    void* mem = DAT_1465a34b8(sizeof(BindT_1426693f0));
    return new (mem) BindT_1426693f0(src);
}
}   // namespace f4m_1426693f0

// @f4 0x142669480
namespace f4m_142669480 {
extern void* (*DAT_1465a34b8)(size_t);

class Object_FUN_1426c77b0
{
public:
    Object_FUN_1426c77b0(void* a, void* b, void* c, void* d);

    char data[0x22670];
};

Object_FUN_1426c77b0* FUN_142669480(void* a, void* b, void* c, void* d)
{
    return new (DAT_1465a34b8(sizeof(Object_FUN_1426c77b0))) Object_FUN_1426c77b0(a, b, c, d);
}
}   // namespace f4m_142669480

// @f4 0x142669500
namespace f4m_142669500 {
namespace bnet {

class BaseTarget_142669500 {};
class DerivedSource_142669500 : public BaseTarget_142669500 {};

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
bnet::UniquePtr<bnet::BaseTarget_142669500> FUN_142669500(
    bnet::UniquePtr<bnet::DerivedSource_142669500>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142669500*))
{
    bnet::UniquePtr<bnet::DerivedSource_142669500> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142669500>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142669500>(static_cast<bnet::BaseTarget_142669500*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142669500

// @f4 0x142669530
namespace f4m_142669530 {
extern const char DAT_1425fd830[];
void FUN_142669500(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_142669530(void* self, void* input, const void*, uintptr_t key)
{
    FUN_142669500(self, input, DAT_1425fd830, key, 0);
    return self;
}
}   // namespace f4m_142669530

// @f4 0x1426695a0
namespace f4m_1426695a0 {
extern const void* const DAT_14305e6f8[];
extern uint8_t* FUN_1425fdff0(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback_1426695a0(uint8_t* dest, const uint8_t* source) {
    FUN_1425fdff0(dest, source);
    *reinterpret_cast<const void* const**>(dest) = DAT_14305e6f8;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace f4m_1426695a0

// @f4 0x142669600
namespace f4m_142669600 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305e6f8[];
    void __fastcall FUN_1425fea60(void* p);
}

struct _142669600_Pair {
    uint64_t a;
    uint64_t b;
};

struct _142669600_Sub1 {
    uint64_t m00;
    _142669600_Sub1() : m00((uint64_t)-1) {}
};

struct _142669600_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142669600_Sub2() : m00(0), m08(0) {}
};

struct _142669600_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _142669600_Base() {
        vtbl = DAT_14304e2d8;
        m08 = (uint64_t)-1;
        m10 = 0;
        FUN_1425fea60(inner18);
    }
};

struct _142669600_CallbackBind : public _142669600_Base {
    uint64_t a40;
    _142669600_Sub1 s1;
    uint8_t padA50[8];
    _142669600_Sub2 s2;
    uint8_t padA68[0x200];
    _142669600_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _142669600_Pair fn;

    _142669600_CallbackBind(void* tgt, const _142669600_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_142669600_CallbackBind::_142669600_CallbackBind(void* tgt, const _142669600_Pair* method)
    : _142669600_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = DAT_14305e6f8;
    fn = *method;
}
}   // namespace f4m_142669600

// @f4 0x1426696a0
namespace f4m_1426696a0 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305e6f8[];
    void __fastcall FUN_1425fea60(void* p);
}

struct _1426696a0_Sub1 {
    uint64_t m00;
    _1426696a0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426696a0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426696a0_Sub2() : m00(0), m08(0) {}
};

struct _1426696a0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _1426696a0_Base(const _1426696a0_Base& o) {
        vtbl = DAT_14304e2d8;
        m08 = o.m08;
        m10 = o.m10;
        FUN_1425fea60(inner18);
    }
};

struct _1426696a0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426696a0_CallbackWrapper : public _1426696a0_Base {
    uint64_t a40;
    _1426696a0_Sub1 s1;
    uint8_t padA50[8];
    _1426696a0_Sub2 s2;
    uint8_t padA68[0x200];
    _1426696a0_Sub2 s3;
    uint8_t padC78[0x1f8];
    _1426696a0_Tail tail;

    _1426696a0_CallbackWrapper(const _1426696a0_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_1426696a0_CallbackWrapper::_1426696a0_CallbackWrapper(const _1426696a0_CallbackWrapper& o)
    : _1426696a0_Base(o)
    , a40(0)
{
    vtbl = DAT_14305e6f8;
    tail = o.tail;
}
}   // namespace f4m_1426696a0

// @f4 0x142669920
namespace f4m_142669920 {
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

// src: PC_PDB_2019 0x142669920
void FUN_142669920(Obj* self)
{
    try {
        self->m_vtable = &DAT_14304e2d8;
        FUN_1425ff040((char*)self + 24);
        try { self->m_vtable = &DAT_143038348; } catch (...) { self->m_vtable = &DAT_143038348; }
    } catch (...) { self->m_vtable = &DAT_143038348; }
}
}   // namespace f4m_142669920

// @f4 0x142669960
namespace f4m_142669960 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142669960(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142669960

// @f4 0x1426699c0
namespace f4m_1426699c0 {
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
    virtual ~Callback() {}
    void* FUN_1426699c0(uint32_t flags);
    Target_FUN_1425ff040 m_target;      // 0x18
};

typedef Callback<SessionAuthResult, HttpResponseInfo> SessionAuthCallback;

}

// Scalar deleting destructor.
template <>
void* bnet::SessionAuthCallback::FUN_1426699c0(uint32_t flags)
{
    this->bnet::SessionAuthCallback::~Callback();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1426699c0

// @f4 0x142669a20
namespace f4m_142669a20 {
void FUN_1426befa0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142669a20(void* apArg1, int apArg2)
{
    FUN_1426befa0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142669a20

// @f4 0x142669a50
namespace f4m_142669a50 {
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
void FUN_142669a50(Obj* self) {
    void* r9 = self->pA40;
    if (!self->flag10) {
        FUN_1425fd700(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, r9, &self->uA48);
}
}   // namespace f4m_142669a50

// @f4 0x142669ab0
namespace f4m_142669ab0 {
class CallbackBind_142669ab0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142669ab0Ptr
{
public:
    ~CallbackBind_142669ab0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142669ab0* m_ptr;
    void (*m_deleter)(CallbackBind_142669ab0*);
};

CallbackBind_142669ab0Ptr FUN_142669190(const CallbackBind_142669ab0& source);
FUN_1425fee70 FUN_142669530(CallbackBind_142669ab0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142669ab0.
class CallbackBind_142669ab0
{
public:
    virtual FUN_1425fee70 Clone() const;
};

// src: PDB 1.10.155 0x142669ab0
FUN_1425fee70 CallbackBind_142669ab0::Clone() const
{
    return FUN_142669530(FUN_142669190(*this));
}
}   // namespace f4m_142669ab0

// @f4 0x142669b10
namespace f4m_142669b10 {
class CallbackBind_142669b10;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142669b10Ptr
{
public:
    ~CallbackBind_142669b10Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142669b10* m_ptr;
    void (*m_deleter)(CallbackBind_142669b10*);
};

CallbackBind_142669b10Ptr FUN_1426691f0(CallbackBind_142669b10& source);
FUN_1425fee70 FUN_142669530(CallbackBind_142669b10Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142669b10.
class CallbackBind_142669b10
{
public:
    virtual FUN_1425fee70 MakePtr();
};

// src: PDB 1.10.155 0x142669b10
FUN_1425fee70 CallbackBind_142669b10::MakePtr()
{
    return FUN_142669530(FUN_1426691f0(*this));
}
}   // namespace f4m_142669b10

// @f4 0x142669b70
namespace f4m_142669b70 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142669b70(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142669b70

// @f4 0x142669bd0
namespace f4m_142669bd0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142669d50(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142669bd0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142669d50);
}
}   // namespace f4m_142669bd0

// @f4 0x142669c00
namespace f4m_142669c00 {
// The engine allocator the callback object is taken from.  src: reasoned name
extern "C" void* (*DAT_1465a34b8)(size_t size);

// A holder that owns one callback object together with its release function.
// src: reasoned name
struct CallbackHolder {
    void* object;
    void (*release)(void*);
};

// The state word published while the callback is being attached.  src: reasoned name
struct AttachState {
    volatile int32_t state;
    char pad[0x0c];
};

// Builds the bound callback and installs it on the holder.  src: reasoned name
extern "C" void* FUN_14266a110(void* memory, void* source);
extern "C" CallbackHolder* FUN_142669bd0(CallbackHolder* holder, void* callback);

extern "C" CallbackHolder* FUN_142669c00(CallbackHolder* holder, void* source)
{
    AttachState state = { 0 };
    void* callback = 0;
    void* memory = DAT_1465a34b8(0xe88);
    if (memory)
        callback = FUN_14266a110(memory, source);
    FUN_142669bd0(holder, callback);
    return holder;
}
}   // namespace f4m_142669c00

// @f4 0x142669c60
namespace f4m_142669c60 {
// src: PDB 1.10.155

extern "C" void* (*DAT_1465a34b8)(size_t);

struct BaseCb_142669c60;
void FUN_1425fdff0(BaseCb_142669c60* self, const BaseCb_142669c60* other);

struct __declspec(novtable) BaseCb_142669c60 {
    virtual ~BaseCb_142669c60();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_142669c60(const BaseCb_142669c60& o) {
        FUN_1425fdff0(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountExternalLinkConflictResolveFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_142669c60 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_142669c60(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountExternalLinkConflictResolveFlow> BindT_142669c60;

struct SharedPtr_142669c60;
void FUN_142669bd0(SharedPtr_142669c60* self, BindT_142669c60* ptr);

struct SharedPtr_142669c60 {
    void* p;
    SharedPtr_142669c60(BindT_142669c60* ptr) { FUN_142669bd0(this, ptr); }
    ~SharedPtr_142669c60();
};

SharedPtr_142669c60 Create_142669c60(const BindT_142669c60& src)
{
    void* mem = DAT_1465a34b8(sizeof(BindT_142669c60));
    return SharedPtr_142669c60(new (mem) BindT_142669c60(src));
}
}   // namespace f4m_142669c60

// @f4 0x142669d20
namespace f4m_142669d20 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142669d20(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142669d20

// @f4 0x142669d50
namespace f4m_142669d50 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142669d50(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142669d50

// @f4 0x142669d80
namespace f4m_142669d80 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305e918[];
    void FUN_1425fea60(void*);
}

struct MemFnPtr_142669d80 {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj_142669d80 {
    uint8_t buf[0xA28];
    InnerObj_142669d80() { FUN_1425fea60(this); }
    ~InnerObj_142669d80();
};

struct SubA_142669d80 {
    uint64_t f0;
    uint64_t f8;
    SubA_142669d80() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf_142669d80 {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf_142669d80() : ptr(0), flag(0) {}
};

struct CallbackBase_142669d80 {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj_142669d80 inner;
    SubA_142669d80 subA;
    SubBuf_142669d80 subB;
    SubBuf_142669d80 subC;

    CallbackBase_142669d80()
        : vftable(DAT_14304e2d8), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase_142669d80();
};

struct CallbackBind_142669d80 : CallbackBase_142669d80 {
    void* target;
    MemFnPtr_142669d80 fn;

    CallbackBind_142669d80(void* t, MemFnPtr_142669d80 f) : CallbackBase_142669d80(), target(t), fn(f) {
        vftable = DAT_14305e918;
    }
};

CallbackBind_142669d80 FUN_142669d80(void* target, MemFnPtr_142669d80 fn) {
    return CallbackBind_142669d80(target, fn);
}
}   // namespace f4m_142669d80

// @f4 0x142669e30
namespace f4m_142669e30 {
extern "C" __declspec(dllimport) void* __stdcall FUN_1465a34b8(int);

void FUN_14266a110(void*, void*);

void FUN_142669e30(void* apArg1)
{
    void* result = FUN_1465a34b8(0xe88);
    if (result != 0)
    {
        FUN_14266a110(result, apArg1);
    }
}
}   // namespace f4m_142669e30

// @f4 0x142669e60
namespace f4m_142669e60 {
// src: RTTI (vtable and class names from the image's type information)

extern "C" void* (*DAT_1465a34b8)(size_t size);

namespace bnet {

class SessionAuthResult;
class HttpResponseInfo;
class GameAccountExternalLinkConflictResolveFlow;

// The callback payload; its copy constructor is out of line in the game.
class _FUN_1425fdff0
{
public:
    _FUN_1425fdff0(const _FUN_1425fdff0& other);
    virtual ~_FUN_1425fdff0();

private:
    char m_payload[0xe68];
};

template <class Result, class Info>
class Callback;

template <class Bound, class Bind>
class CallbackBind : public _FUN_1425fdff0
{
public:
    CallbackBind(const CallbackBind& other)
        : _FUN_1425fdff0(other), m_boundObject(other.m_boundObject),
          m_boundHandler(other.m_boundHandler), m_boundExtra(other.m_boundExtra) {}
    virtual ~CallbackBind();

    static void* operator new(size_t bytes, void* where) { return where; }
    static void operator delete(void* memory, void* where) {}

private:
    void* m_boundObject;    // 0xe70
    void* m_boundHandler;   // 0xe78
    void* m_boundExtra;     // 0xe80
};

} // namespace bnet

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>,
                           bnet::GameAccountExternalLinkConflictResolveFlow> ExternalLinkCallback;

ExternalLinkCallback* FUN_142669e60(const ExternalLinkCallback& value)
{
    ExternalLinkCallback* object = (ExternalLinkCallback*)DAT_1465a34b8(sizeof(ExternalLinkCallback));
    return new (object) ExternalLinkCallback(value);
}
}   // namespace f4m_142669e60

// @f4 0x142669ef0
namespace f4m_142669ef0 {
extern void* (*DAT_1465a34b8)(size_t);

class Object_FUN_1426c7a00
{
public:
    Object_FUN_1426c7a00(void* a, void* b, void* c, void* d);

    char data[0x22670];
};

Object_FUN_1426c7a00* FUN_142669ef0(void* a, void* b, void* c, void* d)
{
    return new (DAT_1465a34b8(sizeof(Object_FUN_1426c7a00))) Object_FUN_1426c7a00(a, b, c, d);
}
}   // namespace f4m_142669ef0

// @f4 0x142669f70
namespace f4m_142669f70 {
namespace bnet {

class BaseTarget_142669f70 {};
class DerivedSource_142669f70 : public BaseTarget_142669f70 {};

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
bnet::UniquePtr<bnet::BaseTarget_142669f70> FUN_142669f70(
    bnet::UniquePtr<bnet::DerivedSource_142669f70>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142669f70*))
{
    bnet::UniquePtr<bnet::DerivedSource_142669f70> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142669f70>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142669f70>(static_cast<bnet::BaseTarget_142669f70*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142669f70

// @f4 0x142669fa0
namespace f4m_142669fa0 {
extern const char DAT_1425fd830[];
void FUN_142669f70(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_142669fa0(void* self, void* input, const void*, uintptr_t key)
{
    FUN_142669f70(self, input, DAT_1425fd830, key, 0);
    return self;
}
}   // namespace f4m_142669fa0
