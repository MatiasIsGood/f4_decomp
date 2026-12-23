// src/f4staging/f4blk_142660000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <memory>

// @f4 0x14266c000
namespace f4m_14266c000 {
// src: PDB 1.10.155

extern "C" void* (*DAT_1465a34b8)(size_t);

struct BaseCb_14266c000;
void FUN_1425fdff0(BaseCb_14266c000* self, const BaseCb_14266c000* other);

struct __declspec(novtable) BaseCb_14266c000 {
    virtual ~BaseCb_14266c000();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_14266c000(const BaseCb_14266c000& o) {
        FUN_1425fdff0(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountExternalAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_14266c000 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_14266c000(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountExternalAuthenticationFlow> BindT_14266c000;

BindT_14266c000* New_14266c000(const BindT_14266c000& src)
{
    void* mem = DAT_1465a34b8(sizeof(BindT_14266c000));
    return new (mem) BindT_14266c000(src);
}
}   // namespace f4m_14266c000

// @f4 0x14266c090
namespace f4m_14266c090 {
extern "C" void* (*DAT_1465a34b8)(unsigned long long);
namespace FUN_1426c7eb0 {
struct Stack { unsigned int value; unsigned char flag; };
struct Obj { Obj(void* b, void* c, void* d, unsigned int e, FUN_1426c7eb0::Stack* s, void* g); };
}
// FUN_14266c090: allocate a 0x22670-byte object and construct it in place. src: reasoned
void* FUN_14266c090(void* a1, void* a2, void** a3, unsigned int* a4, unsigned int* a5, void* a6)
{
    FUN_1426c7eb0::Stack s;
    return new (DAT_1465a34b8(0x22670)) FUN_1426c7eb0::Obj(
        a1, a2, *a3, *a4, (s.flag = 1, s.value = *a5, &s), a6);
}
}   // namespace f4m_14266c090

// @f4 0x14266c140
namespace f4m_14266c140 {
class UpdateFirstPartyEntitlementRequest {
public:
    UpdateFirstPartyEntitlementRequest(void *, void *, unsigned int, void *, void *, void *);
};
extern void* (*DAT_1465a34b8)(size_t);

// src: reasoned from the allocation and UpdateFirstPartyEntitlementRequest constructor
UpdateFirstPartyEntitlementRequest* CreateUpdateFirstPartyEntitlementRequest(void * const& first, void * second, unsigned int const& third, void * fourth, void * const& fifth, void * sixth) {
    void* storage = DAT_1465a34b8(140904);
    return new (storage) UpdateFirstPartyEntitlementRequest(first, second, third, fourth, fifth, sixth);
}
}   // namespace f4m_14266c140

// @f4 0x14266c1e0
namespace f4m_14266c1e0 {
// src: PDB 1.10.155
namespace bnet_std {
    struct void_t;
}

namespace bnet {
    class HttpResponseInfo;
    class GameAccountExternalAuthenticationFlow;
    template <class Result, class Arg> class Callback {};
    template <class Base, class Owner> class CallbackBind : public Base {};

    typedef Callback<bnet_std::void_t, HttpResponseInfo> ResponseCallback;
    typedef CallbackBind<ResponseCallback, GameAccountExternalAuthenticationFlow> BoundCallback;

    // src: reasoned from the returned UniquePtr<ResponseCallback>.
    // Its only out-of-line member is the destructor, which supplies the placeholder name.
    class ResponseCallbackPtr_FUN_142590ef0 {
    public:
        typedef void (*Deleter)(ResponseCallback*);

        ResponseCallbackPtr_FUN_142590ef0(ResponseCallback* callback, Deleter destroy)
            : ptr(callback), deleter(destroy) {}

        ResponseCallbackPtr_FUN_142590ef0(ResponseCallbackPtr_FUN_142590ef0&& other)
            : ptr(other.ptr), deleter(other.deleter) {
            other.ptr = nullptr;
        }

        ~ResponseCallbackPtr_FUN_142590ef0();

    private:
        ResponseCallback* ptr;
        Deleter deleter;
    };

    typedef ResponseCallbackPtr_FUN_142590ef0 ResponseCallbackPtr;

    template <class T>
    class UniquePtr {
    public:
        UniquePtr(UniquePtr&& other) : ptr(other.Release()), deleter(other.deleter) {}

        ~UniquePtr() {
            if (ptr)
                deleter(ptr);
        }

        T* Release() {
            T* result = ptr;
            ptr = nullptr;
            return result;
        }

    protected:
        static ResponseCallbackPtr StaticCast(UniquePtr&& source, ResponseCallbackPtr::Deleter deleter);

    private:
        T* ptr;
        void (*deleter)(T*);
    };

    // src: PDB 1.10.155
    template <>
    ResponseCallbackPtr UniquePtr<BoundCallback>::StaticCast(UniquePtr&& source,
                                                            ResponseCallbackPtr::Deleter deleter) {
        UniquePtr owner(static_cast<UniquePtr&&>(source));
        ResponseCallbackPtr result(static_cast<ResponseCallback*>(owner.Release()), deleter);
        return result;
    }
}
}   // namespace f4m_14266c1e0

// @f4 0x14266c210
namespace f4m_14266c210 {
struct Request14266c210;
// The completion callback.
void FUN_142587520(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_14266c1e0(Request14266c210* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request14266c210 {
    Request14266c210* FUN_14266c210(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_142587520 as its callback.
Request14266c210* Request14266c210::FUN_14266c210(void* name, void* unused, void* context)
{
    FUN_14266c1e0(this, name, FUN_142587520, context, 0);
    return this;
}
}   // namespace f4m_14266c210

// @f4 0x14266c240
namespace f4m_14266c240 {
namespace bnet {

class BaseTarget_14266c240 {};
class DerivedSource_14266c240 : public BaseTarget_14266c240 {};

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
bnet::UniquePtr<bnet::BaseTarget_14266c240> FUN_14266c240(
    bnet::UniquePtr<bnet::DerivedSource_14266c240>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14266c240*))
{
    bnet::UniquePtr<bnet::DerivedSource_14266c240> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14266c240>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14266c240>(static_cast<bnet::BaseTarget_14266c240*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14266c240

// @f4 0x14266c270
namespace f4m_14266c270 {
// FUN_14266c270: initialises the object through the general initialiser, supplying the default
// handler FUN_1425fd830 and a zero option. Returns the object.

typedef void (*DefaultHandler)();

void FUN_1425fd830();

struct HandlerObject
{
    HandlerObject* FUN_14266c270(void* a_source, void* a_unused, void* a_context);
    void FUN_14266c240(void* a_source, DefaultHandler a_handler, void* a_context, int a_option);
};

HandlerObject* HandlerObject::FUN_14266c270(void* a_source, void* a_unused, void* a_context)
{
    FUN_14266c240(a_source, FUN_1425fd830, a_context, 0);
    return this;
}
}   // namespace f4m_14266c270

// @f4 0x14266c480
namespace f4m_14266c480 {
extern const void* const DAT_14305efc8[];
extern uint8_t* FUN_1425fdff0(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback_14266c480(uint8_t* dest, const uint8_t* source) {
    FUN_1425fdff0(dest, source);
    *reinterpret_cast<const void* const**>(dest) = DAT_14305efc8;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace f4m_14266c480

// @f4 0x14266c4e0
namespace f4m_14266c4e0 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305efc8[];
    void __fastcall FUN_1425fea60(void* p);
}

struct _14266c4e0_Pair {
    uint64_t a;
    uint64_t b;
};

struct _14266c4e0_Sub1 {
    uint64_t m00;
    _14266c4e0_Sub1() : m00((uint64_t)-1) {}
};

struct _14266c4e0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266c4e0_Sub2() : m00(0), m08(0) {}
};

struct _14266c4e0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14266c4e0_Base() {
        vtbl = DAT_14304e2d8;
        m08 = (uint64_t)-1;
        m10 = 0;
        FUN_1425fea60(inner18);
    }
};

struct _14266c4e0_CallbackBind : public _14266c4e0_Base {
    uint64_t a40;
    _14266c4e0_Sub1 s1;
    uint8_t padA50[8];
    _14266c4e0_Sub2 s2;
    uint8_t padA68[0x200];
    _14266c4e0_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _14266c4e0_Pair fn;

    _14266c4e0_CallbackBind(void* tgt, const _14266c4e0_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_14266c4e0_CallbackBind::_14266c4e0_CallbackBind(void* tgt, const _14266c4e0_Pair* method)
    : _14266c4e0_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = DAT_14305efc8;
    fn = *method;
}
}   // namespace f4m_14266c4e0

// @f4 0x14266c580
namespace f4m_14266c580 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305efc8[];
    void __fastcall FUN_1425fea60(void* p);
}

struct _14266c580_Sub1 {
    uint64_t m00;
    _14266c580_Sub1() : m00((uint64_t)-1) {}
};

struct _14266c580_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266c580_Sub2() : m00(0), m08(0) {}
};

struct _14266c580_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14266c580_Base(const _14266c580_Base& o) {
        vtbl = DAT_14304e2d8;
        m08 = o.m08;
        m10 = o.m10;
        FUN_1425fea60(inner18);
    }
};

struct _14266c580_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14266c580_CallbackWrapper : public _14266c580_Base {
    uint64_t a40;
    _14266c580_Sub1 s1;
    uint8_t padA50[8];
    _14266c580_Sub2 s2;
    uint8_t padA68[0x200];
    _14266c580_Sub2 s3;
    uint8_t padC78[0x1f8];
    _14266c580_Tail tail;

    _14266c580_CallbackWrapper(const _14266c580_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_14266c580_CallbackWrapper::_14266c580_CallbackWrapper(const _14266c580_CallbackWrapper& o)
    : _14266c580_Base(o)
    , a40(0)
{
    vtbl = DAT_14305efc8;
    tail = o.tail;
}
}   // namespace f4m_14266c580

// @f4 0x14266c890
namespace f4m_14266c890 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void FUN_14266c890(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_14266c890

// @f4 0x14266c8a0
namespace f4m_14266c8a0 {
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

// src: PC_PDB_2019 0x14266c8a0
void FUN_14266c8a0(Obj* self)
{
    try {
        self->m_vtable = &DAT_14304e2d8;
        FUN_1425ff040((char*)self + 24);
        try { self->m_vtable = &DAT_143038348; } catch (...) { self->m_vtable = &DAT_143038348; }
    } catch (...) { self->m_vtable = &DAT_143038348; }
}
}   // namespace f4m_14266c8a0

// @f4 0x14266c8e0
namespace f4m_14266c8e0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14266c8e0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14266c8e0

// @f4 0x14266c920
namespace f4m_14266c920 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14266c920(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14266c920

// @f4 0x14266c960
namespace f4m_14266c960 {
// Destructor of a bnet object with a bnet::ExternalAuthInfo member at 0x180; the base part is destroyed by FUN_1426befa0.
extern void (*DAT_1465a34c0)(void* p); // bnet free

struct Buffer_14266c960
{
    void* first;
    void* last;
    void* end;
    ~Buffer_14266c960()
    {
        if (first)
        {
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

namespace bnet {
class ExternalAuthInfo
{
public:
    virtual ~ExternalAuthInfo() {}
    void* unk08;
    Buffer_14266c960 data; // 0x10
};
}

struct Base_14266c960
{
    ~Base_14266c960() { FUN_1426befa0(this); }
    static void FUN_1426befa0(Base_14266c960* self); // base destructor body
    char pad[0x180];
};

struct Object_14266c960 : Base_14266c960
{
    bnet::ExternalAuthInfo authInfo; // 0x180
};

void FUN_14266c960(Object_14266c960* p)
{
    p->~Object_14266c960();
}
}   // namespace f4m_14266c960

// @f4 0x14266c9d0
namespace f4m_14266c9d0 {
extern const void* const DAT_143038348[];
void FUN_140003110(void* storage);

// src: RTTI BnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetGameAccountExternalAuthenticationFlow; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetGameAccountExternalAuthenticationFlow(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143038348;
    if (flags & 1) {
        FUN_140003110(object);
    }
    return object;
}
}   // namespace f4m_14266c9d0

// @f4 0x14266ca00
namespace f4m_14266ca00 {
// src: placeholder name FUN_14266ca00 (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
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

void *FUN_14266ca00(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14304e2d8;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_14266ca00

// @f4 0x14266cae0
namespace f4m_14266cae0 {
typedef void (*Callback)(uint8_t*, uint64_t, uint8_t*, uint64_t, uint8_t*);

struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
    uint8_t unknown011;
    uint8_t unknown012[6];
    uint64_t unknown018;
    uint8_t unknown020;
    uint8_t unknown021[0x427];
    uint8_t* base448;
    Callback callback450;
    int32_t index458;
};

void FUN_14266cae0(Object* object)
{
    object->callback450(
        object->base448 + object->index458,
        object->unknown008,
        &object->unknown011,
        object->unknown018,
        &object->unknown020);
}
}   // namespace f4m_14266cae0

// @f4 0x14266cb20
namespace f4m_14266cb20 {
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
void FUN_14266cb20(Obj* self) {
    void* r9 = self->pA40;
    if (!self->flag10) {
        FUN_1425fd700(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, r9, &self->uA48);
}
}   // namespace f4m_14266cb20

// @f4 0x14266cb80
namespace f4m_14266cb80 {
class CallbackBind_14266cb80;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266cb80Ptr
{
public:
    ~CallbackBind_14266cb80Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266cb80* m_ptr;
    void (*m_deleter)(CallbackBind_14266cb80*);
};

CallbackBind_14266cb80Ptr FUN_14266ba60(const CallbackBind_14266cb80& source);
FUN_142590ef0 FUN_14266c210(CallbackBind_14266cb80Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266cb80.
class CallbackBind_14266cb80
{
public:
    virtual FUN_142590ef0 Clone() const;
};

// src: PDB 1.10.155 0x14266cb80
FUN_142590ef0 CallbackBind_14266cb80::Clone() const
{
    return FUN_14266c210(FUN_14266ba60(*this));
}
}   // namespace f4m_14266cb80

// @f4 0x14266cbe0
namespace f4m_14266cbe0 {
class CallbackBind_14266cbe0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266cbe0Ptr
{
public:
    ~CallbackBind_14266cbe0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266cbe0* m_ptr;
    void (*m_deleter)(CallbackBind_14266cbe0*);
};

CallbackBind_14266cbe0Ptr FUN_14266bb80(const CallbackBind_14266cbe0& source);
FUN_1425fee70 FUN_14266c270(CallbackBind_14266cbe0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266cbe0.
class CallbackBind_14266cbe0
{
public:
    virtual FUN_1425fee70 Clone() const;
};

// src: PDB 1.10.155 0x14266cbe0
FUN_1425fee70 CallbackBind_14266cbe0::Clone() const
{
    return FUN_14266c270(FUN_14266bb80(*this));
}
}   // namespace f4m_14266cbe0

// @f4 0x14266cc40
namespace f4m_14266cc40 {
class CallbackBind_14266cc40;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266cc40Ptr
{
public:
    ~CallbackBind_14266cc40Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266cc40* m_ptr;
    void (*m_deleter)(CallbackBind_14266cc40*);
};

CallbackBind_14266cc40Ptr FUN_14266bb20(CallbackBind_14266cc40& source);
FUN_142590ef0 FUN_14266c210(CallbackBind_14266cc40Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266cc40.
class CallbackBind_14266cc40
{
public:
    virtual FUN_142590ef0 MakePtr();
};

// src: PDB 1.10.155 0x14266cc40
FUN_142590ef0 CallbackBind_14266cc40::MakePtr()
{
    return FUN_14266c210(FUN_14266bb20(*this));
}
}   // namespace f4m_14266cc40

// @f4 0x14266cca0
namespace f4m_14266cca0 {
class CallbackBind_14266cca0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266cca0Ptr
{
public:
    ~CallbackBind_14266cca0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266cca0* m_ptr;
    void (*m_deleter)(CallbackBind_14266cca0*);
};

CallbackBind_14266cca0Ptr FUN_14266bbe0(CallbackBind_14266cca0& source);
FUN_1425fee70 FUN_14266c270(CallbackBind_14266cca0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266cca0.
class CallbackBind_14266cca0
{
public:
    virtual FUN_1425fee70 MakePtr();
};

// src: PDB 1.10.155 0x14266cca0
FUN_1425fee70 CallbackBind_14266cca0::MakePtr()
{
    return FUN_14266c270(FUN_14266bbe0(*this));
}
}   // namespace f4m_14266cca0

// @f4 0x14266ced0
namespace f4m_14266ced0 {
namespace bnet {

class HttpResponseInfo;

class RequestOutcome
{
public:
    void FUN_1426bfa00(int failed, uint64_t error, const HttpResponseInfo& response);
};

struct FlowContext
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8;
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8;
    uint64_t unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8;
    uint64_t unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5a0, unk5a8, unk5b0, unk5b8;
    uint64_t unk5c0, unk5c8, unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6a0, unk6a8, unk6b0, unk6b8;
    uint64_t unk6c0, unk6c8, unk6d0, unk6d8, unk6e0, unk6e8, unk6f0, unk6f8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7a0, unk7a8, unk7b0, unk7b8;
    uint64_t unk7c0, unk7c8, unk7d0, unk7d8, unk7e0, unk7e8, unk7f0, unk7f8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8a0, unk8a8, unk8b0, unk8b8;
    uint64_t unk8c0, unk8c8, unk8d0, unk8d8, unk8e0, unk8e8, unk8f0, unk8f8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988;
    RequestOutcome outcome;         // 0x990
};

class AuthenticationFlow
{
public:
    void FUN_14266ced0(uint64_t requestId, void* requestResult, uint64_t error, const HttpResponseInfo& response);

private:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140;
    FlowContext* context;       // 0x148
};

// Completion of the entitlement update that the flow sends before it goes on: notes the outcome in the context.
void AuthenticationFlow::FUN_14266ced0(uint64_t, void*, uint64_t error, const HttpResponseInfo& response)
{
    if (context)
        context->outcome.FUN_1426bfa00(error != 0, error, response);
}

}
}   // namespace f4m_14266ced0

// @f4 0x14266cf10
namespace f4m_14266cf10 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14266cf10(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14266cf10

// @f4 0x14266cf50
namespace f4m_14266cf50 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14266cf50(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14266cf50

// @f4 0x14266cfb0
namespace f4m_14266cfb0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_14266d130(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_14266cfb0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_14266d130);
}
}   // namespace f4m_14266cfb0

// @f4 0x14266cfe0
namespace f4m_14266cfe0 {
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
Created* FUN_14266d520(void* memory, Source* source);

// An owning pointer to the created object.  src: reasoned name
struct OwnedPtr {
    char unknown000[8];
};

// Takes ownership of the created object.  src: reasoned name
OwnedPtr* FUN_14266cfb0(OwnedPtr* owner, Created* created);

// Allocates and constructs the object, then hands it to an owning pointer.
OwnedPtr* FUN_14266cfe0(OwnedPtr* result, Source* source, void* second, void* third)
{
    void* memory = DAT_1465a34b8(sizeof(Created), source, second, third, 0);
    Created* created = memory ? FUN_14266d520(memory, source) : nullptr;
    FUN_14266cfb0(result, created);
    return result;
}
}   // namespace f4m_14266cfe0
