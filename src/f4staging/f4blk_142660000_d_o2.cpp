// src/f4staging/f4blk_142660000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <memory>

// @f4 0x14266d040
namespace f4m_14266d040 {
// src: PDB 1.10.155

extern "C" void* (*DAT_1465a34b8)(size_t);

struct BaseCb_14266d040;
void FUN_1425fdff0(BaseCb_14266d040* self, const BaseCb_14266d040* other);

struct __declspec(novtable) BaseCb_14266d040 {
    virtual ~BaseCb_14266d040();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_14266d040(const BaseCb_14266d040& o) {
        FUN_1425fdff0(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountExternalLinkFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_14266d040 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_14266d040(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountExternalLinkFlow> BindT_14266d040;

struct SharedPtr_14266d040;
void FUN_14266cfb0(SharedPtr_14266d040* self, BindT_14266d040* ptr);

struct SharedPtr_14266d040 {
    void* p;
    SharedPtr_14266d040(BindT_14266d040* ptr) { FUN_14266cfb0(this, ptr); }
    ~SharedPtr_14266d040();
};

SharedPtr_14266d040 Create_14266d040(const BindT_14266d040& src)
{
    void* mem = DAT_1465a34b8(sizeof(BindT_14266d040));
    return SharedPtr_14266d040(new (mem) BindT_14266d040(src));
}
}   // namespace f4m_14266d040

// @f4 0x14266d100
namespace f4m_14266d100 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_14266d100(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14266d100

// @f4 0x14266d130
namespace f4m_14266d130 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_14266d130(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14266d130

// @f4 0x14266d160
namespace f4m_14266d160 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305f228[];
    void FUN_1425fea60(void*);
}

struct MemFnPtr_14266d160 {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj_14266d160 {
    uint8_t buf[0xA28];
    InnerObj_14266d160() { FUN_1425fea60(this); }
    ~InnerObj_14266d160();
};

struct SubA_14266d160 {
    uint64_t f0;
    uint64_t f8;
    SubA_14266d160() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf_14266d160 {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf_14266d160() : ptr(0), flag(0) {}
};

struct CallbackBase_14266d160 {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj_14266d160 inner;
    SubA_14266d160 subA;
    SubBuf_14266d160 subB;
    SubBuf_14266d160 subC;

    CallbackBase_14266d160()
        : vftable(DAT_14304e2d8), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase_14266d160();
};

struct CallbackBind_14266d160 : CallbackBase_14266d160 {
    void* target;
    MemFnPtr_14266d160 fn;

    CallbackBind_14266d160(void* t, MemFnPtr_14266d160 f) : CallbackBase_14266d160(), target(t), fn(f) {
        vftable = DAT_14305f228;
    }
};

CallbackBind_14266d160 FUN_14266d160(void* target, MemFnPtr_14266d160 fn) {
    return CallbackBind_14266d160(target, fn);
}
}   // namespace f4m_14266d160

// @f4 0x14266d210
namespace f4m_14266d210 {
struct Obj3720;
extern void* (*DAT_1465a34b8)(unsigned __int64 size);
Obj3720* FUN_14266d520(Obj3720* self, void* arg);

Obj3720* FUN_14266d210(void* arg)
{
    Obj3720* mem = (Obj3720*)DAT_1465a34b8(0xe88);
    if (mem) {
        return FUN_14266d520(mem, arg);
    }
    return 0;
}
}   // namespace f4m_14266d210

// @f4 0x14266d240
namespace f4m_14266d240 {
// src: PDB 1.10.155

extern "C" void* (*DAT_1465a34b8)(size_t);

struct BaseCb_14266d240;
void FUN_1425fdff0(BaseCb_14266d240* self, const BaseCb_14266d240* other);

struct __declspec(novtable) BaseCb_14266d240 {
    virtual ~BaseCb_14266d240();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_14266d240(const BaseCb_14266d240& o) {
        FUN_1425fdff0(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountExternalLinkFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_14266d240 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_14266d240(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountExternalLinkFlow> BindT_14266d240;

BindT_14266d240* New_14266d240(const BindT_14266d240& src)
{
    void* mem = DAT_1465a34b8(sizeof(BindT_14266d240));
    return new (mem) BindT_14266d240(src);
}
}   // namespace f4m_14266d240

// @f4 0x14266d2d0
namespace f4m_14266d2d0 {
extern "C" void* (*DAT_1465a34b8)(unsigned long long);

namespace FUN_1426c8150 {
struct Stack {
    unsigned int value;
    unsigned char flag;
};
struct Obj {
    Obj(void* a, void* b, void* c, unsigned int d, Stack* e, void* f);
};
}

// FUN_14266d2d0: allocate an object from the big-object allocator and construct
// it in place, forwarding the caller's arguments plus a small settings temp.
// src: reasoned from the allocator call and constructor forwarding sequence.
void* FUN_14266d2d0(void* a, void* b, void* c, unsigned int* d, unsigned int* e, void* f)
{
    FUN_1426c8150::Stack s;
    FUN_1426c8150::Obj* o = new (DAT_1465a34b8(0x22670))
        FUN_1426c8150::Obj(a, b, c, *d, (s.flag = 1, s.value = *e, &s), f);
    return o;
}
}   // namespace f4m_14266d2d0

// @f4 0x14266d380
namespace f4m_14266d380 {
namespace bnet {

class BaseTarget_14266d380 {};
class DerivedSource_14266d380 : public BaseTarget_14266d380 {};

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
bnet::UniquePtr<bnet::BaseTarget_14266d380> FUN_14266d380(
    bnet::UniquePtr<bnet::DerivedSource_14266d380>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14266d380*))
{
    bnet::UniquePtr<bnet::DerivedSource_14266d380> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14266d380>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14266d380>(static_cast<bnet::BaseTarget_14266d380*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14266d380

// @f4 0x14266d3b0
namespace f4m_14266d3b0 {
extern const char DAT_1425fd830[];
void FUN_14266d380(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_14266d3b0(void* self, void* input, const void*, uintptr_t key)
{
    FUN_14266d380(self, input, DAT_1425fd830, key, 0);
    return self;
}
}   // namespace f4m_14266d3b0

// @f4 0x14266d420
namespace f4m_14266d420 {
extern const void* const DAT_14305f228[];
extern uint8_t* FUN_1425fdff0(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback_14266d420(uint8_t* dest, const uint8_t* source) {
    FUN_1425fdff0(dest, source);
    *reinterpret_cast<const void* const**>(dest) = DAT_14305f228;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace f4m_14266d420

// @f4 0x14266d480
namespace f4m_14266d480 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305f228[];
    void __fastcall FUN_1425fea60(void* p);
}

struct _14266d480_Pair {
    uint64_t a;
    uint64_t b;
};

struct _14266d480_Sub1 {
    uint64_t m00;
    _14266d480_Sub1() : m00((uint64_t)-1) {}
};

struct _14266d480_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266d480_Sub2() : m00(0), m08(0) {}
};

struct _14266d480_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14266d480_Base() {
        vtbl = DAT_14304e2d8;
        m08 = (uint64_t)-1;
        m10 = 0;
        FUN_1425fea60(inner18);
    }
};

struct _14266d480_CallbackBind : public _14266d480_Base {
    uint64_t a40;
    _14266d480_Sub1 s1;
    uint8_t padA50[8];
    _14266d480_Sub2 s2;
    uint8_t padA68[0x200];
    _14266d480_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _14266d480_Pair fn;

    _14266d480_CallbackBind(void* tgt, const _14266d480_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_14266d480_CallbackBind::_14266d480_CallbackBind(void* tgt, const _14266d480_Pair* method)
    : _14266d480_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = DAT_14305f228;
    fn = *method;
}
}   // namespace f4m_14266d480

// @f4 0x14266d520
namespace f4m_14266d520 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305f228[];
    void __fastcall FUN_1425fea60(void* p);
}

struct _14266d520_Sub1 {
    uint64_t m00;
    _14266d520_Sub1() : m00((uint64_t)-1) {}
};

struct _14266d520_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266d520_Sub2() : m00(0), m08(0) {}
};

struct _14266d520_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14266d520_Base(const _14266d520_Base& o) {
        vtbl = DAT_14304e2d8;
        m08 = o.m08;
        m10 = o.m10;
        FUN_1425fea60(inner18);
    }
};

struct _14266d520_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14266d520_CallbackWrapper : public _14266d520_Base {
    uint64_t a40;
    _14266d520_Sub1 s1;
    uint8_t padA50[8];
    _14266d520_Sub2 s2;
    uint8_t padA68[0x200];
    _14266d520_Sub2 s3;
    uint8_t padC78[0x1f8];
    _14266d520_Tail tail;

    _14266d520_CallbackWrapper(const _14266d520_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_14266d520_CallbackWrapper::_14266d520_CallbackWrapper(const _14266d520_CallbackWrapper& o)
    : _14266d520_Base(o)
    , a40(0)
{
    vtbl = DAT_14305f228;
    tail = o.tail;
}
}   // namespace f4m_14266d520

// @f4 0x14266d7f0
namespace f4m_14266d7f0 {
namespace bnet {

class SessionAuthResult;
class HttpResponseInfo;

void FUN_1425ff040(SessionAuthResult* result);

class SessionAuthResult
{
public:
    ~SessionAuthResult() { FUN_1425ff040(this); }

    void* pBuffer;
};

class BaseCallback
{
public:
    virtual ~BaseCallback() {}

    void* unk08;
    void* unk10;
};

template <class R, class I>
class Callback : public BaseCallback
{
public:
    virtual ~Callback();

    R result;
};

// src: RTTI
template <>
Callback<SessionAuthResult, HttpResponseInfo>::~Callback()
{
}

} // namespace bnet
}   // namespace f4m_14266d7f0

// @f4 0x14266d830
namespace f4m_14266d830 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14266d830(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14266d830

// @f4 0x14266d890
namespace f4m_14266d890 {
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
    void* FUN_14266d890(uint32_t flags);
    Target_FUN_1425ff040 m_target;      // 0x18
};

typedef Callback<SessionAuthResult, HttpResponseInfo> SessionAuthCallback;

}

template <>
bnet::SessionAuthCallback::~Callback()
{
}

// src: PC_PDB_2019 0x14266d890 (deleting destructor)
template <>
void* bnet::SessionAuthCallback::FUN_14266d890(uint32_t flags)
{
    this->bnet::SessionAuthCallback::~Callback();
    if (flags & 1)
        operator delete(this);
    return this;
}

template class bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>;
}   // namespace f4m_14266d890

// @f4 0x14266d8f0
namespace f4m_14266d8f0 {
void FreeDefaultAlignedAllocation(void* memory);

// Account-link flow object of the online service layer.
struct ExternalLinkFlow
{
    void FUN_1426befa0();
    ExternalLinkFlow* FUN_14266d8f0(uint32_t flags);
};

// Deleting destructor: destroys the flow and frees it when asked to.
ExternalLinkFlow* ExternalLinkFlow::FUN_14266d8f0(uint32_t flags)
{
    FUN_1426befa0();
    if (flags & 1)
        FreeDefaultAlignedAllocation(this);
    return this;
}
}   // namespace f4m_14266d8f0

// @f4 0x14266d920
namespace f4m_14266d920 {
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
void FUN_14266d920(Obj* self) {
    void* r9 = self->pA40;
    if (!self->flag10) {
        FUN_1425fd700(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, r9, &self->uA48);
}
}   // namespace f4m_14266d920

// @f4 0x14266d980
namespace f4m_14266d980 {
class CallbackBind_14266d980;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266d980Ptr
{
public:
    ~CallbackBind_14266d980Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266d980* m_ptr;
    void (*m_deleter)(CallbackBind_14266d980*);
};

CallbackBind_14266d980Ptr FUN_14266cfe0(const CallbackBind_14266d980& source);
FUN_1425fee70 FUN_14266d3b0(CallbackBind_14266d980Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266d980.
class CallbackBind_14266d980
{
public:
    virtual FUN_1425fee70 Clone() const;
};

// src: PDB 1.10.155 0x14266d980
FUN_1425fee70 CallbackBind_14266d980::Clone() const
{
    return FUN_14266d3b0(FUN_14266cfe0(*this));
}
}   // namespace f4m_14266d980

// @f4 0x14266d9e0
namespace f4m_14266d9e0 {
class CallbackBind_14266d9e0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266d9e0Ptr
{
public:
    ~CallbackBind_14266d9e0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266d9e0* m_ptr;
    void (*m_deleter)(CallbackBind_14266d9e0*);
};

CallbackBind_14266d9e0Ptr FUN_14266d040(CallbackBind_14266d9e0& source);
FUN_1425fee70 FUN_14266d3b0(CallbackBind_14266d9e0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266d9e0.
class CallbackBind_14266d9e0
{
public:
    virtual FUN_1425fee70 MakePtr();
};

// src: PDB 1.10.155 0x14266d9e0
FUN_1425fee70 CallbackBind_14266d9e0::MakePtr()
{
    return FUN_14266d3b0(FUN_14266d040(*this));
}
}   // namespace f4m_14266d9e0

// @f4 0x14266da40
namespace f4m_14266da40 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14266da40(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14266da40

// @f4 0x14266daa0
namespace f4m_14266daa0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_14266dc20(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_14266daa0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_14266dc20);
}
}   // namespace f4m_14266daa0

// @f4 0x14266dad0
namespace f4m_14266dad0 {
// A bnet callback wrapper (a Callback with its handler), as far as used here.
struct CallbackWrapper_14266dad0
{
	void* m_vtable;
};

typedef void* (*AllocateHook_14266dad0)(unsigned long long a_size);
extern AllocateHook_14266dad0 DAT_1465a34b8;

typedef std::unique_ptr<CallbackWrapper_14266dad0, void (*)(CallbackWrapper_14266dad0*)> CallbackPtr_14266dad0;

CallbackWrapper_14266dad0* FUN_14266dfe0(void* a_memory, const CallbackWrapper_14266dad0& a_other);
CallbackPtr_14266dad0 FUN_14266daa0(CallbackWrapper_14266dad0* a_wrapper);

// Copies the callback wrapper into a block from the allocation hook and hands it back owned by a unique_ptr
// whose deleter destroys it and frees the block.
CallbackPtr_14266dad0 FUN_14266dad0(const CallbackWrapper_14266dad0& a_other)
{
	void* memory = DAT_1465a34b8(0xe88);
	return FUN_14266daa0(memory ? FUN_14266dfe0(memory, a_other) : 0);
}
}   // namespace f4m_14266dad0

// @f4 0x14266db30
namespace f4m_14266db30 {
// src: PDB 1.10.155

extern "C" void* (*DAT_1465a34b8)(size_t);

struct BaseCb_14266db30;
void FUN_1425fdff0(BaseCb_14266db30* self, const BaseCb_14266db30* other);

struct __declspec(novtable) BaseCb_14266db30 {
    virtual ~BaseCb_14266db30();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_14266db30(const BaseCb_14266db30& o) {
        FUN_1425fdff0(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountGameCodeAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_14266db30 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_14266db30(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountGameCodeAuthenticationFlow> BindT_14266db30;

struct SharedPtr_14266db30;
void FUN_14266daa0(SharedPtr_14266db30* self, BindT_14266db30* ptr);

struct SharedPtr_14266db30 {
    void* p;
    SharedPtr_14266db30(BindT_14266db30* ptr) { FUN_14266daa0(this, ptr); }
    ~SharedPtr_14266db30();
};

SharedPtr_14266db30 Create_14266db30(const BindT_14266db30& src)
{
    void* mem = DAT_1465a34b8(sizeof(BindT_14266db30));
    return SharedPtr_14266db30(new (mem) BindT_14266db30(src));
}
}   // namespace f4m_14266db30

// @f4 0x14266dbf0
namespace f4m_14266dbf0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_14266dbf0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14266dbf0

// @f4 0x14266dc20
namespace f4m_14266dc20 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_14266dc20(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14266dc20

// @f4 0x14266dc50
namespace f4m_14266dc50 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305f448[];
    void FUN_1425fea60(void*);
}

struct MemFnPtr_14266dc50 {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj_14266dc50 {
    uint8_t buf[0xA28];
    InnerObj_14266dc50() { FUN_1425fea60(this); }
    ~InnerObj_14266dc50();
};

struct SubA_14266dc50 {
    uint64_t f0;
    uint64_t f8;
    SubA_14266dc50() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf_14266dc50 {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf_14266dc50() : ptr(0), flag(0) {}
};

struct CallbackBase_14266dc50 {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj_14266dc50 inner;
    SubA_14266dc50 subA;
    SubBuf_14266dc50 subB;
    SubBuf_14266dc50 subC;

    CallbackBase_14266dc50()
        : vftable(DAT_14304e2d8), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase_14266dc50();
};

struct CallbackBind_14266dc50 : CallbackBase_14266dc50 {
    void* target;
    MemFnPtr_14266dc50 fn;

    CallbackBind_14266dc50(void* t, MemFnPtr_14266dc50 f) : CallbackBase_14266dc50(), target(t), fn(f) {
        vftable = DAT_14305f448;
    }
};

CallbackBind_14266dc50 FUN_14266dc50(void* target, MemFnPtr_14266dc50 fn) {
    return CallbackBind_14266dc50(target, fn);
}
}   // namespace f4m_14266dc50

// @f4 0x14266dd00
namespace f4m_14266dd00 {
extern "C" __declspec(dllimport) void* __stdcall FUN_1465a34b8(int);

void FUN_14266dfe0(void*, void*);

void FUN_14266dd00(void* apArg1)
{
    void* result = FUN_1465a34b8(0xe88);
    if (result != 0)
    {
        FUN_14266dfe0(result, apArg1);
    }
}
}   // namespace f4m_14266dd00

// @f4 0x14266dd30
namespace f4m_14266dd30 {
// src: PDB 1.10.155

extern "C" void* (*DAT_1465a34b8)(size_t);

struct BaseCb_14266dd30;
void FUN_1425fdff0(BaseCb_14266dd30* self, const BaseCb_14266dd30* other);

struct __declspec(novtable) BaseCb_14266dd30 {
    virtual ~BaseCb_14266dd30();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_14266dd30(const BaseCb_14266dd30& o) {
        FUN_1425fdff0(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountGameCodeAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_14266dd30 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_14266dd30(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountGameCodeAuthenticationFlow> BindT_14266dd30;

BindT_14266dd30* New_14266dd30(const BindT_14266dd30& src)
{
    void* mem = DAT_1465a34b8(sizeof(BindT_14266dd30));
    return new (mem) BindT_14266dd30(src);
}
}   // namespace f4m_14266dd30

// @f4 0x14266ddc0
namespace f4m_14266ddc0 {
extern void* (*DAT_1465a34b8)(size_t);
class _FUN_1426c8420 { public: _FUN_1426c8420(void*,void*,void*,void*); };
_FUN_1426c8420* FUN_14266ddc0(void* first,void* const& second,void* const& third,void* fourth) {
 return new(DAT_1465a34b8(0x22670)) _FUN_1426c8420(first,second,third,fourth);
}
}   // namespace f4m_14266ddc0

// @f4 0x14266de40
namespace f4m_14266de40 {
namespace bnet {

class BaseTarget_14266de40 {};
class DerivedSource_14266de40 : public BaseTarget_14266de40 {};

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
bnet::UniquePtr<bnet::BaseTarget_14266de40> FUN_14266de40(
    bnet::UniquePtr<bnet::DerivedSource_14266de40>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14266de40*))
{
    bnet::UniquePtr<bnet::DerivedSource_14266de40> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14266de40>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14266de40>(static_cast<bnet::BaseTarget_14266de40*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14266de40

// @f4 0x14266de70
namespace f4m_14266de70 {
extern const char DAT_1425fd830[];
void FUN_14266de40(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_14266de70(void* self, void* input, const void*, uintptr_t key)
{
    FUN_14266de40(self, input, DAT_1425fd830, key, 0);
    return self;
}
}   // namespace f4m_14266de70

// @f4 0x14266dee0
namespace f4m_14266dee0 {
extern const void* const DAT_14305f448[];
extern uint8_t* FUN_1425fdff0(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback_14266dee0(uint8_t* dest, const uint8_t* source) {
    FUN_1425fdff0(dest, source);
    *reinterpret_cast<const void* const**>(dest) = DAT_14305f448;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace f4m_14266dee0

// @f4 0x14266df40
namespace f4m_14266df40 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305f448[];
    void __fastcall FUN_1425fea60(void* p);
}

struct _14266df40_Pair {
    uint64_t a;
    uint64_t b;
};

struct _14266df40_Sub1 {
    uint64_t m00;
    _14266df40_Sub1() : m00((uint64_t)-1) {}
};

struct _14266df40_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266df40_Sub2() : m00(0), m08(0) {}
};

struct _14266df40_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14266df40_Base() {
        vtbl = DAT_14304e2d8;
        m08 = (uint64_t)-1;
        m10 = 0;
        FUN_1425fea60(inner18);
    }
};

struct _14266df40_CallbackBind : public _14266df40_Base {
    uint64_t a40;
    _14266df40_Sub1 s1;
    uint8_t padA50[8];
    _14266df40_Sub2 s2;
    uint8_t padA68[0x200];
    _14266df40_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _14266df40_Pair fn;

    _14266df40_CallbackBind(void* tgt, const _14266df40_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_14266df40_CallbackBind::_14266df40_CallbackBind(void* tgt, const _14266df40_Pair* method)
    : _14266df40_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = DAT_14305f448;
    fn = *method;
}
}   // namespace f4m_14266df40

// @f4 0x14266dfe0
namespace f4m_14266dfe0 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305f448[];
    void __fastcall FUN_1425fea60(void* p);
}

struct _14266dfe0_Sub1 {
    uint64_t m00;
    _14266dfe0_Sub1() : m00((uint64_t)-1) {}
};

struct _14266dfe0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266dfe0_Sub2() : m00(0), m08(0) {}
};

struct _14266dfe0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14266dfe0_Base(const _14266dfe0_Base& o) {
        vtbl = DAT_14304e2d8;
        m08 = o.m08;
        m10 = o.m10;
        FUN_1425fea60(inner18);
    }
};

struct _14266dfe0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14266dfe0_CallbackWrapper : public _14266dfe0_Base {
    uint64_t a40;
    _14266dfe0_Sub1 s1;
    uint8_t padA50[8];
    _14266dfe0_Sub2 s2;
    uint8_t padA68[0x200];
    _14266dfe0_Sub2 s3;
    uint8_t padC78[0x1f8];
    _14266dfe0_Tail tail;

    _14266dfe0_CallbackWrapper(const _14266dfe0_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_14266dfe0_CallbackWrapper::_14266dfe0_CallbackWrapper(const _14266dfe0_CallbackWrapper& o)
    : _14266dfe0_Base(o)
    , a40(0)
{
    vtbl = DAT_14305f448;
    tail = o.tail;
}
}   // namespace f4m_14266dfe0
