// src/f4staging/f4blk_142650000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x142655040
namespace f4m_142655040 {
class CallbackBind_142655040;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142655040Ptr
{
public:
    ~CallbackBind_142655040Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142655040* m_ptr;
    void (*m_deleter)(CallbackBind_142655040*);
};

CallbackBind_142655040Ptr FUN_1426547a0(CallbackBind_142655040& source);
FUN_1425fee70 FUN_142654a10(CallbackBind_142655040Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142655040.
class CallbackBind_142655040
{
public:
    virtual FUN_1425fee70 MakePtr();
};

// src: PDB 1.10.155 0x142655040
FUN_1425fee70 CallbackBind_142655040::MakePtr()
{
    return FUN_142654a10(FUN_1426547a0(*this));
}
}   // namespace f4m_142655040

// @f4 0x1426550a0
namespace f4m_1426550a0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426550a0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426550a0

// @f4 0x142655100
namespace f4m_142655100 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142655280(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142655100(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142655280);
}
}   // namespace f4m_142655100

// @f4 0x142655130
namespace f4m_142655130 {
// A bnet callback wrapper (a Callback with its handler), as far as used here.
struct CallbackWrapper_142655130
{
	void* m_vtable;
};

typedef void* (*AllocateHook_142655130)(unsigned long long a_size);
extern AllocateHook_142655130 DAT_1465a34b8;

typedef std::unique_ptr<CallbackWrapper_142655130, void (*)(CallbackWrapper_142655130*)> CallbackPtr_142655130;

CallbackWrapper_142655130* FUN_142655590(void* a_memory, const CallbackWrapper_142655130& a_other);
CallbackPtr_142655130 FUN_142655100(CallbackWrapper_142655130* a_wrapper);

// Copies the callback wrapper into a block from the allocation hook and hands it back owned by a unique_ptr
// whose deleter destroys it and frees the block.
CallbackPtr_142655130 FUN_142655130(const CallbackWrapper_142655130& a_other)
{
	void* memory = DAT_1465a34b8(0xe88);
	return FUN_142655100(memory ? FUN_142655590(memory, a_other) : 0);
}
}   // namespace f4m_142655130

// @f4 0x142655190
namespace f4m_142655190 {
// src: PDB 1.10.155

extern "C" void* (*DAT_1465a34b8)(size_t);

struct BaseCb_142655190;
void FUN_1425fdff0(BaseCb_142655190* self, const BaseCb_142655190* other);

struct __declspec(novtable) BaseCb_142655190 {
    virtual ~BaseCb_142655190();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_142655190(const BaseCb_142655190& o) {
        FUN_1425fdff0(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class SessionQuickCreateFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_142655190 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_142655190(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::SessionQuickCreateFlow> BindT_142655190;

struct SharedPtr_142655190;
void FUN_142655100(SharedPtr_142655190* self, BindT_142655190* ptr);

struct SharedPtr_142655190 {
    void* p;
    SharedPtr_142655190(BindT_142655190* ptr) { FUN_142655100(this, ptr); }
    ~SharedPtr_142655190();
};

SharedPtr_142655190 Create_142655190(const BindT_142655190& src)
{
    void* mem = DAT_1465a34b8(sizeof(BindT_142655190));
    return SharedPtr_142655190(new (mem) BindT_142655190(src));
}
}   // namespace f4m_142655190

// @f4 0x142655250
namespace f4m_142655250 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142655250(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142655250

// @f4 0x142655280
namespace f4m_142655280 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142655280(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142655280

// @f4 0x1426552b0
namespace f4m_1426552b0 {
extern "C" __declspec(dllimport) void* __stdcall FUN_1465a34b8(int);

void FUN_142655590(void*, void*);

void FUN_1426552b0(void* apArg1)
{
    void* result = FUN_1465a34b8(0xe88);
    if (result != 0)
    {
        FUN_142655590(result, apArg1);
    }
}
}   // namespace f4m_1426552b0

// @f4 0x1426552e0
namespace f4m_1426552e0 {
// src: PDB 1.10.155

extern "C" void* (*DAT_1465a34b8)(size_t);

struct BaseCb_1426552e0;
void FUN_1425fdff0(BaseCb_1426552e0* self, const BaseCb_1426552e0* other);

struct __declspec(novtable) BaseCb_1426552e0 {
    virtual ~BaseCb_1426552e0();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_1426552e0(const BaseCb_1426552e0& o) {
        FUN_1425fdff0(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class SessionQuickCreateFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_1426552e0 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_1426552e0(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::SessionQuickCreateFlow> BindT_1426552e0;

BindT_1426552e0* New_1426552e0(const BindT_1426552e0& src)
{
    void* mem = DAT_1465a34b8(sizeof(BindT_1426552e0));
    return new (mem) BindT_1426552e0(src);
}
}   // namespace f4m_1426552e0

// @f4 0x142655370
namespace f4m_142655370 {
extern "C" void* (*DAT_1465a34b8)(unsigned long long);

// FUN_1426c2910: construct the allocated object in place. src: reasoned
namespace FUN_1426c2910 {
struct Obj {
    Obj(void* p1, void* p2, unsigned int p3, void* p4);
};
}

// FUN_142655370: allocate a 0x22670-byte object and construct it in place. src: reasoned
void* FUN_142655370(void* p1, void* p2, unsigned int* p3, void* p4)
{
    return new (DAT_1465a34b8(0x22670))
        FUN_1426c2910::Obj(p1, p2, *p3, p4);
}
}   // namespace f4m_142655370

// @f4 0x1426553f0
namespace f4m_1426553f0 {
namespace bnet {

class BaseTarget_1426553f0 {};
class DerivedSource_1426553f0 : public BaseTarget_1426553f0 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426553f0> FUN_1426553f0(
    bnet::UniquePtr<bnet::DerivedSource_1426553f0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426553f0*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426553f0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426553f0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426553f0>(static_cast<bnet::BaseTarget_1426553f0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426553f0

// @f4 0x142655420
namespace f4m_142655420 {
extern const char DAT_1425fd830[];
void FUN_1426553f0(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_142655420(void* self, void* input, const void*, uintptr_t key)
{
    FUN_1426553f0(self, input, DAT_1425fd830, key, 0);
    return self;
}
}   // namespace f4m_142655420

// @f4 0x142655490
namespace f4m_142655490 {
extern const void* const DAT_14305ac38[];
extern uint8_t* FUN_1425fdff0(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback_142655490(uint8_t* dest, const uint8_t* source) {
    FUN_1425fdff0(dest, source);
    *reinterpret_cast<const void* const**>(dest) = DAT_14305ac38;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace f4m_142655490

// @f4 0x1426554f0
namespace f4m_1426554f0 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305ac38[];
    void __fastcall FUN_1425fea60(void* p);
}

struct _1426554f0_Pair {
    uint64_t a;
    uint64_t b;
};

struct _1426554f0_Sub1 {
    uint64_t m00;
    _1426554f0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426554f0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426554f0_Sub2() : m00(0), m08(0) {}
};

struct _1426554f0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _1426554f0_Base() {
        vtbl = DAT_14304e2d8;
        m08 = (uint64_t)-1;
        m10 = 0;
        FUN_1425fea60(inner18);
    }
};

struct _1426554f0_CallbackBind : public _1426554f0_Base {
    uint64_t a40;
    _1426554f0_Sub1 s1;
    uint8_t padA50[8];
    _1426554f0_Sub2 s2;
    uint8_t padA68[0x200];
    _1426554f0_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _1426554f0_Pair fn;

    _1426554f0_CallbackBind(void* tgt, const _1426554f0_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_1426554f0_CallbackBind::_1426554f0_CallbackBind(void* tgt, const _1426554f0_Pair* method)
    : _1426554f0_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = DAT_14305ac38;
    fn = *method;
}
}   // namespace f4m_1426554f0

// @f4 0x142655590
namespace f4m_142655590 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305ac38[];
    void __fastcall FUN_1425fea60(void* p);
}

struct _142655590_Sub1 {
    uint64_t m00;
    _142655590_Sub1() : m00((uint64_t)-1) {}
};

struct _142655590_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142655590_Sub2() : m00(0), m08(0) {}
};

struct _142655590_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _142655590_Base(const _142655590_Base& o) {
        vtbl = DAT_14304e2d8;
        m08 = o.m08;
        m10 = o.m10;
        FUN_1425fea60(inner18);
    }
};

struct _142655590_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142655590_CallbackWrapper : public _142655590_Base {
    uint64_t a40;
    _142655590_Sub1 s1;
    uint8_t padA50[8];
    _142655590_Sub2 s2;
    uint8_t padA68[0x200];
    _142655590_Sub2 s3;
    uint8_t padC78[0x1f8];
    _142655590_Tail tail;

    _142655590_CallbackWrapper(const _142655590_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_142655590_CallbackWrapper::_142655590_CallbackWrapper(const _142655590_CallbackWrapper& o)
    : _142655590_Base(o)
    , a40(0)
{
    vtbl = DAT_14305ac38;
    tail = o.tail;
}
}   // namespace f4m_142655590

// @f4 0x1426558c0
namespace f4m_1426558c0 {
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

// src: PC_PDB_2019 0x1426558c0
void FUN_1426558c0(Obj* self)
{
    try {
        self->m_vtable = &DAT_14304e2d8;
        FUN_1425ff040((char*)self + 24);
        try { self->m_vtable = &DAT_143038348; } catch (...) { self->m_vtable = &DAT_143038348; }
    } catch (...) { self->m_vtable = &DAT_143038348; }
}
}   // namespace f4m_1426558c0

// @f4 0x142655900
namespace f4m_142655900 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142655900(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142655900

// @f4 0x142655960
namespace f4m_142655960 {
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

struct CallbackResult_142655960
{
    ~CallbackResult_142655960() { FUN_1425ff040(this); }
    void* data[2];
};

template <class Result, class Info> class Callback : public BaseCallback
{
public:
    virtual ~Callback() {}
    CallbackResult_142655960 result;
};

}

void* FUN_142655960(bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>* p, unsigned int flags)
{
    p->bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>::~Callback();
    if (flags & 1)
        FreeDefaultAlignedAllocation(p);
    return p;
}
}   // namespace f4m_142655960

// @f4 0x1426559c0
namespace f4m_1426559c0 {
void FUN_1426befa0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1426559c0(void* apArg1, int apArg2)
{
    FUN_1426befa0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1426559c0

// @f4 0x1426559f0
namespace f4m_1426559f0 {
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
void FUN_1426559f0(Obj* self) {
    void* r9 = self->pA40;
    if (!self->flag10) {
        FUN_1425fd700(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, r9, &self->uA48);
}
}   // namespace f4m_1426559f0

// @f4 0x142655a50
namespace f4m_142655a50 {
class CallbackBind_142655a50;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142655a50Ptr
{
public:
    ~CallbackBind_142655a50Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142655a50* m_ptr;
    void (*m_deleter)(CallbackBind_142655a50*);
};

CallbackBind_142655a50Ptr FUN_142655130(const CallbackBind_142655a50& source);
FUN_1425fee70 FUN_142655420(CallbackBind_142655a50Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142655a50.
class CallbackBind_142655a50
{
public:
    virtual FUN_1425fee70 Clone() const;
};

// src: PDB 1.10.155 0x142655a50
FUN_1425fee70 CallbackBind_142655a50::Clone() const
{
    return FUN_142655420(FUN_142655130(*this));
}
}   // namespace f4m_142655a50

// @f4 0x142655ac0
namespace f4m_142655ac0 {
class CallbackBind_142655ac0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142655ac0Ptr
{
public:
    ~CallbackBind_142655ac0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142655ac0* m_ptr;
    void (*m_deleter)(CallbackBind_142655ac0*);
};

CallbackBind_142655ac0Ptr FUN_142655190(CallbackBind_142655ac0& source);
FUN_1425fee70 FUN_142655420(CallbackBind_142655ac0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142655ac0.
class CallbackBind_142655ac0
{
public:
    virtual FUN_1425fee70 MakePtr();
};

// src: PDB 1.10.155 0x142655ac0
FUN_1425fee70 CallbackBind_142655ac0::MakePtr()
{
    return FUN_142655420(FUN_142655190(*this));
}
}   // namespace f4m_142655ac0

// @f4 0x142655b20
namespace f4m_142655b20 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142655b20(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142655b20

// @f4 0x142655c70
namespace f4m_142655c70 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142655c70 {
    ~Member_142655c70() {
        FUN_14260c2a0(this);
    }
};

struct Base_142655c70 {
    void* vftable;
    ~Base_142655c70() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142655c70 : public Base_142655c70 {
    char unk08[0x215d0];
    Member_142655c70 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142655c70();
};

// src: PDB 1.10.155
HttpRequest_142655c70::~HttpRequest_142655c70() {
    vftable = &DAT_143050228;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142655c70

// @f4 0x142655cd0
namespace f4m_142655cd0 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142655cd0 {
    ~Member_142655cd0() {
        FUN_14260c2a0(this);
    }
};

struct Base_142655cd0 {
    void* vftable;
    ~Base_142655cd0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142655cd0 : public Base_142655cd0 {
    char unk08[0x215d0];
    Member_142655cd0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142655cd0() {
        vftable = &DAT_143050228;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142655cd0(HttpRequest_142655cd0* p, unsigned int flags) {
    p->~HttpRequest_142655cd0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142655cd0

// @f4 0x142655d50
namespace f4m_142655d50 {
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
void* FUN_142655d50(Owner* owner, void* output, Input* input, void* extra)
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
}   // namespace f4m_142655d50

// @f4 0x142655df0
namespace f4m_142655df0 {
struct Object_6c4cf0;
struct Object2_6c4cf0;

struct Object_6c4cf0
{
    uint8_t pad0[0x22648];
    Object2_6c4cf0* m22648;
};

struct Object2_6c4cf0
{
    uint8_t pad0[0x248];
    unsigned char m248;
};

extern const char DAT_14305ae30[];
extern const char DAT_14305ad70[];

const char* FUN_14267f480(Object_6c4cf0*, int, void*);

const void* FUN_142655df0(Object_6c4cf0* apArg1, int apArg2, void* apArg3)
{
    bool is194 = false;
    switch (apArg2)
    {
    case 0x191:
        return DAT_14305ad70;
    case 0x194:
        is194 = true;
        break;
    }
    if (is194)
    {
        return DAT_14305ae30;
    }
    if (apArg1->m22648 != 0)
    {
        return &apArg1->m22648->m248;
    }
    return FUN_14267f480(apArg1, apArg2, apArg3);
}
}   // namespace f4m_142655df0

// @f4 0x142655f30
namespace f4m_142655f30 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142655f30 {
    ~Member_142655f30() {
        FUN_14260c2a0(this);
    }
};

struct Base_142655f30 {
    void* vftable;
    ~Base_142655f30() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142655f30 : public Base_142655f30 {
    char unk08[0x215d0];
    Member_142655f30 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142655f30();
};

// src: PDB 1.10.155
HttpRequest_142655f30::~HttpRequest_142655f30() {
    vftable = &DAT_143050228;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142655f30

// @f4 0x142655f90
namespace f4m_142655f90 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142655f90 {
    ~Member_142655f90() {
        FUN_14260c2a0(this);
    }
};

struct Base_142655f90 {
    void* vftable;
    ~Base_142655f90() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142655f90 : public Base_142655f90 {
    char unk08[0x215d0];
    Member_142655f90 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142655f90() {
        vftable = &DAT_143050228;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142655f90(HttpRequest_142655f90* p, unsigned int flags) {
    p->~HttpRequest_142655f90();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142655f90
