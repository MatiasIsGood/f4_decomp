// src/f4staging/f4blk_142650000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <memory>
#include <new>

// @f4 0x142654010
namespace f4m_142654010 {
struct Request142654010;
// The completion callback.
void FUN_1425fd830(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_142653fe0(Request142654010* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142654010 {
    Request142654010* FUN_142654010(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425fd830 as its callback.
Request142654010* Request142654010::FUN_142654010(void* name, void* unused, void* context)
{
    FUN_142653fe0(this, name, FUN_1425fd830, context, 0);
    return this;
}
}   // namespace f4m_142654010

// @f4 0x142654080
namespace f4m_142654080 {
extern const void* const DAT_14305a7f8[];
extern uint8_t* FUN_1425fdff0(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback_142654080(uint8_t* dest, const uint8_t* source) {
    FUN_1425fdff0(dest, source);
    *reinterpret_cast<const void* const**>(dest) = DAT_14305a7f8;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace f4m_142654080

// @f4 0x1426540e0
namespace f4m_1426540e0 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305a7f8[];
    void __fastcall FUN_1425fea60(void* p);
}

struct _1426540e0_Pair {
    uint64_t a;
    uint64_t b;
};

struct _1426540e0_Sub1 {
    uint64_t m00;
    _1426540e0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426540e0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426540e0_Sub2() : m00(0), m08(0) {}
};

struct _1426540e0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _1426540e0_Base() {
        vtbl = DAT_14304e2d8;
        m08 = (uint64_t)-1;
        m10 = 0;
        FUN_1425fea60(inner18);
    }
};

struct _1426540e0_CallbackBind : public _1426540e0_Base {
    uint64_t a40;
    _1426540e0_Sub1 s1;
    uint8_t padA50[8];
    _1426540e0_Sub2 s2;
    uint8_t padA68[0x200];
    _1426540e0_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _1426540e0_Pair fn;

    _1426540e0_CallbackBind(void* tgt, const _1426540e0_Pair* method);
};

// src: reasoned name
_1426540e0_CallbackBind::_1426540e0_CallbackBind(void* tgt, const _1426540e0_Pair* method)
    : _1426540e0_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = DAT_14305a7f8;
    fn = *method;
}
}   // namespace f4m_1426540e0

// @f4 0x142654180
namespace f4m_142654180 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305a7f8[];
    void __fastcall FUN_1425fea60(void* p);
}

struct _142654180_Sub1 {
    uint64_t m00;
    _142654180_Sub1() : m00((uint64_t)-1) {}
};

struct _142654180_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142654180_Sub2() : m00(0), m08(0) {}
};

struct _142654180_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _142654180_Base(const _142654180_Base& o) {
        vtbl = DAT_14304e2d8;
        m08 = o.m08;
        m10 = o.m10;
        FUN_1425fea60(inner18);
    }
};

struct _142654180_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142654180_CallbackWrapper : public _142654180_Base {
    uint64_t a40;
    _142654180_Sub1 s1;
    uint8_t padA50[8];
    _142654180_Sub2 s2;
    uint8_t padA68[0x200];
    _142654180_Sub2 s3;
    uint8_t padC78[0x1f8];
    _142654180_Tail tail;

    _142654180_CallbackWrapper(const _142654180_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_142654180_CallbackWrapper::_142654180_CallbackWrapper(const _142654180_CallbackWrapper& o)
    : _142654180_Base(o)
    , a40(0)
{
    vtbl = DAT_14305a7f8;
    tail = o.tail;
}
}   // namespace f4m_142654180

// @f4 0x142654460
namespace f4m_142654460 {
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

// src: PC_PDB_2019 0x142654460
void FUN_142654460(Obj* self)
{
    try {
        self->m_vtable = &DAT_14304e2d8;
        FUN_1425ff040((char*)self + 24);
        try { self->m_vtable = &DAT_143038348; } catch (...) { self->m_vtable = &DAT_143038348; }
    } catch (...) { self->m_vtable = &DAT_143038348; }
}
}   // namespace f4m_142654460

// @f4 0x1426544a0
namespace f4m_1426544a0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426544a0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426544a0

// @f4 0x142654500
namespace f4m_142654500 {
// src: placeholder name FUN_142654500 (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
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

void *FUN_142654500(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14304e2d8;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_142654500

// @f4 0x142654560
namespace f4m_142654560 {
void FUN_1426befa0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142654560(void* apArg1, int apArg2)
{
    FUN_1426befa0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142654560

// @f4 0x142654590
namespace f4m_142654590 {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint8_t unknown018[0xa28];
    void* unknowna40;
    uint8_t unknowna48[0x428];
    uint8_t* unknowne70;
    void (*unknowne78)(uint8_t*, void*, uint8_t*, void*, uint8_t*);
    int32_t unknowne80;
};

void FUN_1425fd700(Object* object);

void FUN_142654590(Object* object)
{
    void* field = object->unknowna40;
    if (object->unknown010 == 0)
        FUN_1425fd700(object);
    object->unknowne78(object->unknowne80 + object->unknowne70, object->unknown008, object->unknown018, field, object->unknowna48);
}
}   // namespace f4m_142654590

// @f4 0x1426545f0
namespace f4m_1426545f0 {
class CallbackBind_1426545f0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1426545f0Ptr
{
public:
    ~CallbackBind_1426545f0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426545f0* m_ptr;
    void (*m_deleter)(CallbackBind_1426545f0*);
};

CallbackBind_1426545f0Ptr FUN_142653c60(const CallbackBind_1426545f0& source);
FUN_1425fee70 FUN_142654010(CallbackBind_1426545f0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426545f0.
class CallbackBind_1426545f0
{
public:
    virtual FUN_1425fee70 Clone() const;
};

// src: PDB 1.10.155 0x1426545f0
FUN_1425fee70 CallbackBind_1426545f0::Clone() const
{
    return FUN_142654010(FUN_142653c60(*this));
}
}   // namespace f4m_1426545f0

// @f4 0x142654650
namespace f4m_142654650 {
class CallbackBind_142654650;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142654650Ptr
{
public:
    ~CallbackBind_142654650Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142654650* m_ptr;
    void (*m_deleter)(CallbackBind_142654650*);
};

CallbackBind_142654650Ptr FUN_142653cc0(CallbackBind_142654650& source);
FUN_1425fee70 FUN_142654010(CallbackBind_142654650Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142654650.
class CallbackBind_142654650
{
public:
    virtual FUN_1425fee70 MakePtr();
};

// src: PDB 1.10.155 0x142654650
FUN_1425fee70 CallbackBind_142654650::MakePtr()
{
    return FUN_142654010(FUN_142653cc0(*this));
}
}   // namespace f4m_142654650

// @f4 0x1426546b0
namespace f4m_1426546b0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426546b0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426546b0

// @f4 0x142654710
namespace f4m_142654710 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142654890(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142654710(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142654890);
}
}   // namespace f4m_142654710

// @f4 0x142654740
namespace f4m_142654740 {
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
Created* FUN_142654b80(void* memory, Source* source);

// An owning pointer to the created object.  src: reasoned name
struct OwnedPtr {
    char unknown000[8];
};

// Takes ownership of the created object.  src: reasoned name
OwnedPtr* FUN_142654710(OwnedPtr* owner, Created* created);

// Allocates and constructs the object, then hands it to an owning pointer.
OwnedPtr* FUN_142654740(OwnedPtr* result, Source* source, void* second, void* third)
{
    void* memory = DAT_1465a34b8(sizeof(Created), source, second, third, 0);
    Created* created = memory ? FUN_142654b80(memory, source) : nullptr;
    FUN_142654710(result, created);
    return result;
}
}   // namespace f4m_142654740

// @f4 0x1426547a0
namespace f4m_1426547a0 {
// src: PDB 1.10.155

extern "C" void* (*DAT_1465a34b8)(size_t);

struct BaseCb_1426547a0;
void FUN_1425fdff0(BaseCb_1426547a0* self, const BaseCb_1426547a0* other);

struct __declspec(novtable) BaseCb_1426547a0 {
    virtual ~BaseCb_1426547a0();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_1426547a0(const BaseCb_1426547a0& o) {
        FUN_1425fdff0(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class SessionAnonymousCreateFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_1426547a0 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_1426547a0(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::SessionAnonymousCreateFlow> BindT_1426547a0;

struct SharedPtr_1426547a0;
void FUN_142654710(SharedPtr_1426547a0* self, BindT_1426547a0* ptr);

struct SharedPtr_1426547a0 {
    void* p;
    SharedPtr_1426547a0(BindT_1426547a0* ptr) { FUN_142654710(this, ptr); }
    ~SharedPtr_1426547a0();
};

SharedPtr_1426547a0 Create_1426547a0(const BindT_1426547a0& src)
{
    void* mem = DAT_1465a34b8(sizeof(BindT_1426547a0));
    return SharedPtr_1426547a0(new (mem) BindT_1426547a0(src));
}
}   // namespace f4m_1426547a0

// @f4 0x142654860
namespace f4m_142654860 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142654860(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142654860

// @f4 0x142654890
namespace f4m_142654890 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142654890(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142654890

// @f4 0x1426548c0
namespace f4m_1426548c0 {
extern "C" __declspec(dllimport) void* __stdcall FUN_1465a34b8(int);

void FUN_142654b80(void*, void*);

void FUN_1426548c0(void* apArg1)
{
    void* result = FUN_1465a34b8(0xe88);
    if (result != 0)
    {
        FUN_142654b80(result, apArg1);
    }
}
}   // namespace f4m_1426548c0

// @f4 0x1426548f0
namespace f4m_1426548f0 {
typedef void* (*AllocateFunction)(size_t size);
extern AllocateFunction DAT_1465a34b8;   // the library's allocation hook

namespace bnet {

    class SessionAuthResult;
    class HttpResponseInfo;
    class SessionAnonymousCreateFlow;

    template <class Result, class Info>
    class Callback;

    // The callback base; its copy constructor is out of line.
    class CallbackBase_FUN_1425fdff0 {
    public:
        CallbackBase_FUN_1425fdff0(const CallbackBase_FUN_1425fdff0& other);
        virtual ~CallbackBase_FUN_1425fdff0();

        char m_pad08[0xe68];
    };

    // A callback bound to a listener's member function.
    template <class CallbackT, class Listener>
    class CallbackBind : public CallbackBase_FUN_1425fdff0 {
    public:
        Listener* m_listener;
        void* m_fct;
        void* m_fctAdjust;
    };

}

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::SessionAnonymousCreateFlow> SessionAnonymousCreateBind;

// Clones the bound callback through the library's allocation hook.
SessionAnonymousCreateBind* FUN_1426548f0(const SessionAnonymousCreateBind* self)
{
    return new (DAT_1465a34b8(sizeof(SessionAnonymousCreateBind))) SessionAnonymousCreateBind(*self);
}
}   // namespace f4m_1426548f0

// @f4 0x142654980
namespace f4m_142654980 {
extern void* (*DAT_1465a34b8)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    // src: RTTI (??_7SessionAnonymousAccountCreateRequest@bnet@@6B@ is the vtable its constructor stores);
    // the request posts to "/create-anonymous-account". The constructor is unnamed in the symbol map.
    namespace FUN_1426c2760
    {
        class SessionAnonymousAccountCreateRequest
        {
        public:
            SessionAnonymousAccountCreateRequest(void* apSession, void* apParams);

            char data[0x22670];
        };
    }
    using FUN_1426c2760::SessionAnonymousAccountCreateRequest;

    // Allocates the request through the bnet allocation hook and constructs it. Real name unknown.
    SessionAnonymousAccountCreateRequest* FUN_142654980(void* apSession, void* apParams)
    {
        SessionAnonymousAccountCreateRequest* pRequest =
            new (DAT_1465a34b8(sizeof(SessionAnonymousAccountCreateRequest))) SessionAnonymousAccountCreateRequest(apSession, apParams);
        return pRequest;
    }
}
}   // namespace f4m_142654980

// @f4 0x1426549e0
namespace f4m_1426549e0 {
namespace bnet {

class BaseTarget_1426549e0 {};
class DerivedSource_1426549e0 : public BaseTarget_1426549e0 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426549e0> FUN_1426549e0(
    bnet::UniquePtr<bnet::DerivedSource_1426549e0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426549e0*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426549e0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426549e0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426549e0>(static_cast<bnet::BaseTarget_1426549e0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426549e0

// @f4 0x142654a10
namespace f4m_142654a10 {
struct Request142654a10;
// The completion callback.
void FUN_1425fd830(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_1426549e0(Request142654a10* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142654a10 {
    Request142654a10* FUN_142654a10(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425fd830 as its callback.
Request142654a10* Request142654a10::FUN_142654a10(void* name, void* unused, void* context)
{
    FUN_1426549e0(this, name, FUN_1425fd830, context, 0);
    return this;
}
}   // namespace f4m_142654a10

// @f4 0x142654a80
namespace f4m_142654a80 {
extern "C" void FUN_1425fdff0(void* self, const void* other);
extern "C" uint8_t DAT_14305aa18[];

// A callback binding: the shared base has its own copy step, and this class
// keeps three pointers above it.  src: RTTI (class key
// ??_7?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionAnonymousCreateFlow@2@@bnet@@6B@)
struct CallbackBind
{
    void* m_pVtable;               // 0x0000
    uint8_t m_auRest[0xe70 - 8];   // 0x0008
    uint64_t m_uiFieldE70;         // 0x0e70
    uint64_t m_uiFieldE78;         // 0x0e78
    uint64_t m_uiFieldE80;         // 0x0e80
};

CallbackBind* CopyCallbackBind(CallbackBind* self, const CallbackBind* other)
{
    FUN_1425fdff0(self, other);
    self->m_pVtable = DAT_14305aa18;
    self->m_uiFieldE70 = other->m_uiFieldE70;
    self->m_uiFieldE78 = other->m_uiFieldE78;
    self->m_uiFieldE80 = other->m_uiFieldE80;
    return self;
}
}   // namespace f4m_142654a80

// @f4 0x142654ae0
namespace f4m_142654ae0 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305aa18[];
    void __fastcall FUN_1425fea60(void* p);
}

struct _142654ae0_Pair {
    uint64_t a;
    uint64_t b;
};

struct _142654ae0_Sub1 {
    uint64_t m00;
    _142654ae0_Sub1() : m00((uint64_t)-1) {}
};

struct _142654ae0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142654ae0_Sub2() : m00(0), m08(0) {}
};

struct _142654ae0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _142654ae0_Base() {
        vtbl = DAT_14304e2d8;
        m08 = (uint64_t)-1;
        m10 = 0;
        FUN_1425fea60(inner18);
    }
};

struct _142654ae0_CallbackBind : public _142654ae0_Base {
    uint64_t a40;
    _142654ae0_Sub1 s1;
    uint8_t padA50[8];
    _142654ae0_Sub2 s2;
    uint8_t padA68[0x200];
    _142654ae0_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _142654ae0_Pair fn;

    _142654ae0_CallbackBind(void* tgt, const _142654ae0_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_142654ae0_CallbackBind::_142654ae0_CallbackBind(void* tgt, const _142654ae0_Pair* method)
    : _142654ae0_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = DAT_14305aa18;
    fn = *method;
}
}   // namespace f4m_142654ae0

// @f4 0x142654b80
namespace f4m_142654b80 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305aa18[];
    void __fastcall FUN_1425fea60(void* p);
}

struct _142654b80_Sub1 {
    uint64_t m00;
    _142654b80_Sub1() : m00((uint64_t)-1) {}
};

struct _142654b80_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142654b80_Sub2() : m00(0), m08(0) {}
};

struct _142654b80_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _142654b80_Base(const _142654b80_Base& o) {
        vtbl = DAT_14304e2d8;
        m08 = o.m08;
        m10 = o.m10;
        FUN_1425fea60(inner18);
    }
};

struct _142654b80_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142654b80_CallbackWrapper : public _142654b80_Base {
    uint64_t a40;
    _142654b80_Sub1 s1;
    uint8_t padA50[8];
    _142654b80_Sub2 s2;
    uint8_t padA68[0x200];
    _142654b80_Sub2 s3;
    uint8_t padC78[0x1f8];
    _142654b80_Tail tail;

    _142654b80_CallbackWrapper(const _142654b80_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_142654b80_CallbackWrapper::_142654b80_CallbackWrapper(const _142654b80_CallbackWrapper& o)
    : _142654b80_Base(o)
    , a40(0)
{
    vtbl = DAT_14305aa18;
    tail = o.tail;
}
}   // namespace f4m_142654b80

// @f4 0x142654e50
namespace f4m_142654e50 {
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

// src: PC_PDB_2019 0x142654e50
void FUN_142654e50(Obj* self)
{
    try {
        self->m_vtable = &DAT_14304e2d8;
        FUN_1425ff040((char*)self + 24);
        try { self->m_vtable = &DAT_143038348; } catch (...) { self->m_vtable = &DAT_143038348; }
    } catch (...) { self->m_vtable = &DAT_143038348; }
}
}   // namespace f4m_142654e50

// @f4 0x142654e90
namespace f4m_142654e90 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142654e90(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142654e90

// @f4 0x142654ef0
namespace f4m_142654ef0 {
// `scalar deleting destructor' of bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>
// (written out by hand: the compiler-generated one cannot be named per address).
void FreeDefaultAlignedAllocation(void* p); // operator delete
void FUN_1425ff040(void* self);             // destroys the stored result

namespace bnet {

class SessionAuthResult;
class HttpResponseInfo;

class BaseCallback
{
public:
    virtual ~BaseCallback() {}
    void* pad[2];
};

struct CallbackResult_142654ef0
{
    ~CallbackResult_142654ef0() { FUN_1425ff040(this); }
    void* data[2];
};

template <class Result, class Info> class Callback : public BaseCallback
{
public:
    virtual ~Callback() {}
    CallbackResult_142654ef0 result;
};

}

void* FUN_142654ef0(bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>* p, unsigned int flags)
{
    p->bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>::~Callback();
    if (flags & 1)
        FreeDefaultAlignedAllocation(p);
    return p;
}
}   // namespace f4m_142654ef0

// @f4 0x142654f50
namespace f4m_142654f50 {
void FUN_140003110(void* allocation);

namespace bnet {
class AuthenticationFlow {
public:
    void FUN_1426befa0();
    AuthenticationFlow* FUN_142654f50(uint32_t deleteFlags);
};

AuthenticationFlow* AuthenticationFlow::FUN_142654f50(uint32_t deleteFlags)
{
    FUN_1426befa0();
    if (deleteFlags & 1) {
        FUN_140003110(this);
    }
    return this;
}
}
}   // namespace f4m_142654f50

// @f4 0x142654f80
namespace f4m_142654f80 {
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
void FUN_142654f80(Obj* self) {
    void* r9 = self->pA40;
    if (!self->flag10) {
        FUN_1425fd700(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, r9, &self->uA48);
}
}   // namespace f4m_142654f80

// @f4 0x142654fe0
namespace f4m_142654fe0 {
class CallbackBind_142654fe0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142654fe0Ptr
{
public:
    ~CallbackBind_142654fe0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142654fe0* m_ptr;
    void (*m_deleter)(CallbackBind_142654fe0*);
};

CallbackBind_142654fe0Ptr FUN_142654740(const CallbackBind_142654fe0& source);
FUN_1425fee70 FUN_142654a10(CallbackBind_142654fe0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142654fe0.
class CallbackBind_142654fe0
{
public:
    virtual FUN_1425fee70 Clone() const;
};

// src: PDB 1.10.155 0x142654fe0
FUN_1425fee70 CallbackBind_142654fe0::Clone() const
{
    return FUN_142654a10(FUN_142654740(*this));
}
}   // namespace f4m_142654fe0
