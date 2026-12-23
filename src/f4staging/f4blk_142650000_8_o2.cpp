// src/f4staging/f4blk_142650000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <memory>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x142658000
namespace f4m_142658000 {
void* FUN_1426585d0(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_142657fa0(void* self, void* value);

void* FUN_142658000(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_1426585d0(input, input, settings, extra, 0);
    FUN_142657fa0(self, value);
    return self;
}
}   // namespace f4m_142658000

// @f4 0x142658030
namespace f4m_142658030 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142658290(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142658030(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142658290);
}
}   // namespace f4m_142658030

// @f4 0x142658060
namespace f4m_142658060 {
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
Created* FUN_142658f10(void* memory, Source* source);

// An owning pointer to the created object.  src: reasoned name
struct OwnedPtr {
    char unknown000[8];
};

// Takes ownership of the created object.  src: reasoned name
OwnedPtr* FUN_142658030(OwnedPtr* owner, Created* created);

// Allocates and constructs the object, then hands it to an owning pointer.
OwnedPtr* FUN_142658060(OwnedPtr* result, Source* source, void* second, void* third)
{
    void* memory = DAT_1465a34b8(sizeof(Created), source, second, third, 0);
    Created* created = memory ? FUN_142658f10(memory, source) : nullptr;
    FUN_142658030(result, created);
    return result;
}
}   // namespace f4m_142658060

// @f4 0x1426580c0
namespace f4m_1426580c0 {
// src: PDB 1.10.155

extern "C" void* (*DAT_1465a34b8)(size_t);

struct BaseCb_1426580c0;
void FUN_1425fdff0(BaseCb_1426580c0* self, const BaseCb_1426580c0* other);

struct __declspec(novtable) BaseCb_1426580c0 {
    virtual ~BaseCb_1426580c0();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_1426580c0(const BaseCb_1426580c0& o) {
        FUN_1425fdff0(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class ExternalAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_1426580c0 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_1426580c0(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::ExternalAuthenticationFlow> BindT_1426580c0;

struct SharedPtr_1426580c0;
void FUN_142658030(SharedPtr_1426580c0* self, BindT_1426580c0* ptr);

struct SharedPtr_1426580c0 {
    void* p;
    SharedPtr_1426580c0(BindT_1426580c0* ptr) { FUN_142658030(this, ptr); }
    ~SharedPtr_1426580c0();
};

SharedPtr_1426580c0 Create_1426580c0(const BindT_1426580c0& src)
{
    void* mem = DAT_1465a34b8(sizeof(BindT_1426580c0));
    return SharedPtr_1426580c0(new (mem) BindT_1426580c0(src));
}
}   // namespace f4m_1426580c0

// @f4 0x1426581a0
namespace f4m_1426581a0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426581a0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426581a0

// @f4 0x1426581d0
namespace f4m_1426581d0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426581d0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426581d0

// @f4 0x142658200
namespace f4m_142658200 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142658200(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142658200

// @f4 0x142658230
namespace f4m_142658230 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142658230(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142658230

// @f4 0x142658260
namespace f4m_142658260 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142658260(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142658260

// @f4 0x142658290
namespace f4m_142658290 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142658290(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142658290

// @f4 0x1426582c0
namespace f4m_1426582c0 {
namespace bnet_std
{
	struct void_t
	{
	};
}

namespace bnet
{
	class BaseCallback
	{
	public:
		virtual ~BaseCallback() {}
	};

	template <unsigned N>
	class FixedString
	{
	public:
		FixedString() : length(0) { buffer[0] = 0; }

		unsigned long long length;  // 00
		char buffer[N];             // 08
	};

	class HttpResponseInfo
	{
	public:
		HttpResponseInfo() : body(0), statusCode(-1) {}

		void* body;                 // 00
		long long statusCode;       // 08
		void* unk10;                // 10
		FixedString<0x200> url;     // 18
		void* unk220;               // 220
		FixedString<0x200> error;   // 228
	};

	template <class R, class A>
	class Callback : public BaseCallback
	{
	public:
		Callback() : code(-1), done(false) {}

		virtual void Invoke() = 0;

		long long code;             // 08
		bool done;                  // 10
		R result;                   // 11
		A info;                     // 18
	};

	class ExternalAuthenticationFlow;

	template <class C, class T>
	class CallbackBind : public C
	{
	public:
		typedef void (T::*Method)(long long, bool*, void*, void*);

		CallbackBind(T* a_object, Method a_method) : object(a_object), method(a_method) {}

		virtual void Invoke();

		T* object;                  // 448
		Method method;              // 450
	};

	class __multiple_inheritance ExternalAuthenticationFlow;
}

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, bnet::ExternalAuthenticationFlow> ExternalAuthenticationFlowCallback;

// Builds the bound HTTP-response callback for ExternalAuthenticationFlow and returns it by value
// (the caller's return slot is constructed in place; the dead [rsp] dword is its constructed flag).
ExternalAuthenticationFlowCallback FUN_1426582c0(bnet::ExternalAuthenticationFlow* a_object, ExternalAuthenticationFlowCallback::Method a_method)
{
	return ExternalAuthenticationFlowCallback(a_object, a_method);
}
}   // namespace f4m_1426582c0

// @f4 0x142658320
namespace f4m_142658320 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305bb50[];
    void FUN_1425fea60(void*);
}

struct MemFnPtr_142658320 {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj_142658320 {
    uint8_t buf[0xA28];
    InnerObj_142658320() { FUN_1425fea60(this); }
    ~InnerObj_142658320();
};

struct SubA_142658320 {
    uint64_t f0;
    uint64_t f8;
    SubA_142658320() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf_142658320 {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf_142658320() : ptr(0), flag(0) {}
};

struct CallbackBase_142658320 {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj_142658320 inner;
    SubA_142658320 subA;
    SubBuf_142658320 subB;
    SubBuf_142658320 subC;

    CallbackBase_142658320()
        : vftable(DAT_14304e2d8), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase_142658320();
};

struct CallbackBind_142658320 : CallbackBase_142658320 {
    void* target;
    MemFnPtr_142658320 fn;

    CallbackBind_142658320(void* t, MemFnPtr_142658320 f) : CallbackBase_142658320(), target(t), fn(f) {
        vftable = DAT_14305bb50;
    }
};

CallbackBind_142658320 FUN_142658320(void* target, MemFnPtr_142658320 fn) {
    return CallbackBind_142658320(target, fn);
}
}   // namespace f4m_142658320

// @f4 0x1426583d0
namespace f4m_1426583d0 {
// The SDK's allocation hook.  src: reasoned name
extern void* (*DAT_1465a34b8)(size_t size);

inline void* operator new(size_t, void* where) throw()
{
    return where;
}
inline void operator delete(void*, void*) throw()
{
}

namespace bnet_std {
struct void_t {
};
}  // namespace bnet_std

namespace bnet {

// A request handle that starts out empty.  src: reasoned name
struct RequestHandle {
    RequestHandle() : pointer(0) {}
    void* pointer;
};

// A pending request: its handle and id.  src: reasoned name
struct PendingRequest {
    PendingRequest() : id(-1) {}
    RequestHandle handle;
    int64_t id;
};

class HttpResponseInfo;
class ExternalAuthenticationFlow;

// A completion callback with its pending result.  src: RTTI bnet::Callback
template <class Result, class Info>
class Callback {
public:
    Callback(const Callback& other) : owner(other.owner), enabled(other.enabled), response(0), hasResponse(false), info(0), hasInfo(false)
    {
    }
    virtual ~Callback();

    void* owner;
    bool enabled;
    Result result;
    PendingRequest request;
    char unknown010[8];
    void* response;
    bool hasResponse;
    char unknown021[0x207];
    void* info;
    bool hasInfo;
    char unknown231[0x1ff];
};

// A callback bound to a flow's member function.  src: RTTI bnet::CallbackBind
template <class Base, class Flow>
class CallbackBind : public Base {
public:
    CallbackBind(const CallbackBind& other) : Base(other), flow(other.flow), method(other.method), adjust(other.adjust)
    {
    }

    Flow* flow;
    void* method;
    void* adjust;
};

}  // namespace bnet

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, bnet::ExternalAuthenticationFlow> BoundCallback;

// Makes a fresh copy of the bound callback.
BoundCallback* FUN_1426583d0(const BoundCallback* callback)
{
    return new (DAT_1465a34b8(sizeof(BoundCallback))) BoundCallback(*callback);
}
}   // namespace f4m_1426583d0

// @f4 0x142658470
namespace f4m_142658470 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_14303b2f8[];
    extern void* DAT_14305bb88[];
}

struct _142658470_Sub1 {
    uint64_t m00;
    _142658470_Sub1() : m00((uint64_t)-1) {}
};

struct _142658470_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142658470_Sub2() : m00(0), m08(0) {}
};

struct _142658470_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t p18;
    _142658470_Sub1 s1;
    uint8_t pad28[8];
    _142658470_Sub2 s2;
    uint8_t pad40[0x200];
    _142658470_Sub2 s3;
    uint8_t pad250[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _142658470_Base(_142658470_Base& o)
        : vtbl(DAT_14303b2f8), m08(o.m08), m10(o.m10), p18(o.p18), s1(), s2(), s3()
    {
    }
};

struct _142658470_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142658470_CallbackBind : public _142658470_Base {
    _142658470_Tail tail;

    _142658470_CallbackBind(_142658470_CallbackBind& o)
        : _142658470_Base(o)
    {
        vtbl = DAT_14305bb88;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _142658470_CallbackBind* Clone_142658470();
};

_142658470_CallbackBind* _142658470_CallbackBind::Clone_142658470() {
    return new _142658470_CallbackBind(*this);
}
}   // namespace f4m_142658470

// @f4 0x142658520
namespace f4m_142658520 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_14305b578[];
    extern void* DAT_14305bb18[];
}

struct _142658520_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _142658520_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _142658520_Sub1 {
    uint64_t m00;
    _142658520_Sub1() : m00((uint64_t)-1) {}
};

struct _142658520_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142658520_Sub2() : m00(0), m08(0) {}
};

struct _142658520_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142658520_Zero3 z;
    _142658520_Sub1 s1;
    uint8_t pad38[8];
    _142658520_Sub2 s2;
    uint8_t pad50[0x200];
    _142658520_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _142658520_Base(const _142658520_Base& o)
        : vtbl(DAT_14305b578), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _142658520_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142658520_CallbackBind : public _142658520_Base {
    _142658520_Tail tail;

    _142658520_CallbackBind(const _142658520_CallbackBind& o)
        : _142658520_Base(o)
    {
        vtbl = DAT_14305bb18;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _142658520_CallbackBind* Clone();
};

_142658520_CallbackBind* _142658520_CallbackBind::Clone() {
    return new _142658520_CallbackBind(*this);
}
}   // namespace f4m_142658520

// @f4 0x1426585d0
namespace f4m_1426585d0 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_14305b578[];
    extern void* DAT_14305bb18[];
}

struct _1426585d0_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1426585d0_MovePair(_1426585d0_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1426585d0_Sub1 {
    uint64_t m00;
    _1426585d0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426585d0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426585d0_Sub2() : m00(0), m08(0) {}
};

struct _1426585d0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426585d0_MovePair mp;
    uint64_t p28;
    _1426585d0_Sub1 s1;
    uint8_t pad38[8];
    _1426585d0_Sub2 s2;
    uint8_t pad50[0x200];
    _1426585d0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _1426585d0_Base(_1426585d0_Base& o)
        : vtbl(DAT_14305b578), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1426585d0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426585d0_CallbackBind : public _1426585d0_Base {
    _1426585d0_Tail tail;

    _1426585d0_CallbackBind(_1426585d0_CallbackBind& o)
        : _1426585d0_Base(o)
    {
        vtbl = DAT_14305bb18;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _1426585d0_CallbackBind* MoveClone();
};

_1426585d0_CallbackBind* _1426585d0_CallbackBind::MoveClone() {
    return new _1426585d0_CallbackBind(*this);
}
}   // namespace f4m_1426585d0

// @f4 0x142658690
namespace f4m_142658690 {
extern "C" __declspec(dllimport) void* __stdcall FUN_1465a34b8(int);

void FUN_142658f10(void*, void*);

void FUN_142658690(void* apArg1)
{
    void* result = FUN_1465a34b8(0xe88);
    if (result != 0)
    {
        FUN_142658f10(result, apArg1);
    }
}
}   // namespace f4m_142658690

// @f4 0x1426586c0
namespace f4m_1426586c0 {
// src: PDB 1.10.155

extern "C" void* (*DAT_1465a34b8)(size_t);

struct BaseCb_1426586c0;
void FUN_1425fdff0(BaseCb_1426586c0* self, const BaseCb_1426586c0* other);

struct __declspec(novtable) BaseCb_1426586c0 {
    virtual ~BaseCb_1426586c0();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_1426586c0(const BaseCb_1426586c0& o) {
        FUN_1425fdff0(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class ExternalAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_1426586c0 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_1426586c0(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::ExternalAuthenticationFlow> BindT_1426586c0;

BindT_1426586c0* New_1426586c0(const BindT_1426586c0& src)
{
    void* mem = DAT_1465a34b8(sizeof(BindT_1426586c0));
    return new (mem) BindT_1426586c0(src);
}
}   // namespace f4m_1426586c0

// @f4 0x142658750
namespace f4m_142658750 {
// src: allocation/factory thunk; callee ctor has no decorated name in the symbol map.
extern "C" void* (*DAT_1465a34b8)(unsigned long long);

namespace FUN_1426c3410 { struct Obj {
    Obj(void* a, void* b, int c, void* d);
}; }

void* FUN_142658750(void* a, void* b, int* c, void* d)
{
    return ::new (DAT_1465a34b8(0x22668)) FUN_1426c3410::Obj(a, b, *c, d);
}
}   // namespace f4m_142658750

// @f4 0x1426587d0
namespace f4m_1426587d0 {
extern "C" void* (*DAT_1465a34b8)(unsigned long long);
namespace FUN_1426c3650 {
struct Stack { unsigned int value; unsigned char flag; };
struct Obj { Obj(void* b, void* c, void* d, unsigned int e, FUN_1426c3650::Stack* s, void* g); };
}
// FUN_1426587d0: allocate a 0x22670-byte object and construct it in place. src: reasoned
void* FUN_1426587d0(void* a1, void* a2, void** a3, unsigned int* a4, unsigned int* a5, void* a6)
{
    FUN_1426c3650::Stack s;
    return new (DAT_1465a34b8(0x22670)) FUN_1426c3650::Obj(
        a1, a2, *a3, *a4, (s.flag = 1, s.value = *a5, &s), a6);
}
}   // namespace f4m_1426587d0

// @f4 0x142658880
namespace f4m_142658880 {
extern void* (*DAT_1465a34b8)(size_t size);

class Object_FUN_14268a790
{
public:
    Object_FUN_14268a790(void* a, void* b, uint32_t c, void* d, void* e, void* f);
    static void* operator new(size_t, void* p) { return p; }
    char data[0x22668];
};

Object_FUN_14268a790* FUN_142658880(void** a, void* b, const uint32_t* c, void* d, void** e, void* f)
{
    return new (DAT_1465a34b8(sizeof(Object_FUN_14268a790))) Object_FUN_14268a790(*a, b, *c, d, *e, f);
}
}   // namespace f4m_142658880

// @f4 0x142658930
namespace f4m_142658930 {
namespace bnet {

class BaseTarget_142658930 {};
class DerivedSource_142658930 : public BaseTarget_142658930 {};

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
bnet::UniquePtr<bnet::BaseTarget_142658930> FUN_142658930(
    bnet::UniquePtr<bnet::DerivedSource_142658930>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142658930*))
{
    bnet::UniquePtr<bnet::DerivedSource_142658930> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142658930>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142658930>(static_cast<bnet::BaseTarget_142658930*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142658930

// @f4 0x142658960
namespace f4m_142658960 {
extern const char DAT_142587520[];
void FUN_142658930(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_142658960(void* self, void* input, const void*, uintptr_t key)
{
    FUN_142658930(self, input, DAT_142587520, key, 0);
    return self;
}
}   // namespace f4m_142658960

// @f4 0x142658990
namespace f4m_142658990 {
namespace bnet {

class BaseTarget_142658990 {};
class DerivedSource_142658990 : public BaseTarget_142658990 {};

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
bnet::UniquePtr<bnet::BaseTarget_142658990> FUN_142658990(
    bnet::UniquePtr<bnet::DerivedSource_142658990>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142658990*))
{
    bnet::UniquePtr<bnet::DerivedSource_142658990> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142658990>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142658990>(static_cast<bnet::BaseTarget_142658990*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142658990

// @f4 0x1426589c0
namespace f4m_1426589c0 {
struct Request1426589c0;
// The completion callback.
void FUN_1426567f0(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_142658990(Request1426589c0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1426589c0 {
    Request1426589c0* FUN_1426589c0(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1426567f0 as its callback.
Request1426589c0* Request1426589c0::FUN_1426589c0(void* name, void* unused, void* context)
{
    FUN_142658990(this, name, FUN_1426567f0, context, 0);
    return this;
}
}   // namespace f4m_1426589c0

// @f4 0x1426589f0
namespace f4m_1426589f0 {
// src: PDB 1.10.155
namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class ExternalAuthenticationFlow;
template <class Result, class Info> class Callback {};
template <class Base, class Flow> class CallbackBind : public Base {};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr(UniquePtr&& other) : ptr(other.Release()), deleter(other.deleter) {}

    ~UniquePtr() {
        if (ptr)
            deleter(ptr);
    }

    T* Release() {
        T* value = ptr;
        ptr = nullptr;
        return value;
    }

private:
    T* ptr;
    Deleter deleter;
};

typedef Callback<SessionAuthResult, HttpResponseInfo> AuthCallback;
typedef CallbackBind<AuthCallback, ExternalAuthenticationFlow> AuthBinding;

// src: reasoned name for UniquePtr<AuthCallback> with its out-of-line destructor
class AuthCallbackPtr_dtor_FUN_1425fee70 {
public:
    typedef void (*Deleter)(AuthCallback*);

    AuthCallbackPtr_dtor_FUN_1425fee70(AuthCallback* value, Deleter destroy)
        : ptr(value), deleter(destroy) {}
    ~AuthCallbackPtr_dtor_FUN_1425fee70();

private:
    AuthCallback* ptr;
    Deleter deleter;
};

typedef AuthCallbackPtr_dtor_FUN_1425fee70 AuthCallbackPtr;

}

using namespace bnet;

// src: PDB 1.10.155
// UniquePtr<AuthBinding>::StaticCast<AuthCallback, AuthBinding>
AuthCallbackPtr FUN_1426589f0(UniquePtr<AuthBinding>&& src, void (*destroy)(AuthCallback*)) {
    UniquePtr<AuthBinding> binding(static_cast<UniquePtr<AuthBinding>&&>(src));
    return AuthCallbackPtr(binding.Release(), destroy);
}
}   // namespace f4m_1426589f0

// @f4 0x142658a20
namespace f4m_142658a20 {
extern const char DAT_1425fd830[];
void FUN_1426589f0(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_142658a20(void* self, void* input, const void*, uintptr_t key)
{
    FUN_1426589f0(self, input, DAT_1425fd830, key, 0);
    return self;
}
}   // namespace f4m_142658a20

// @f4 0x142658e10
namespace f4m_142658e10 {
extern const void* const DAT_14305bb50[];
extern uint8_t* FUN_1425fdff0(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback_142658e10(uint8_t* dest, const uint8_t* source) {
    FUN_1425fdff0(dest, source);
    *reinterpret_cast<const void* const**>(dest) = DAT_14305bb50;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace f4m_142658e10

// @f4 0x142658e70
namespace f4m_142658e70 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305bb50[];
    void __fastcall FUN_1425fea60(void* p);
}

struct _142658e70_Pair {
    uint64_t a;
    uint64_t b;
};

struct _142658e70_Sub1 {
    uint64_t m00;
    _142658e70_Sub1() : m00((uint64_t)-1) {}
};

struct _142658e70_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142658e70_Sub2() : m00(0), m08(0) {}
};

struct _142658e70_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _142658e70_Base() {
        vtbl = DAT_14304e2d8;
        m08 = (uint64_t)-1;
        m10 = 0;
        FUN_1425fea60(inner18);
    }
};

struct _142658e70_CallbackBind : public _142658e70_Base {
    uint64_t a40;
    _142658e70_Sub1 s1;
    uint8_t padA50[8];
    _142658e70_Sub2 s2;
    uint8_t padA68[0x200];
    _142658e70_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _142658e70_Pair fn;

    _142658e70_CallbackBind(void* tgt, const _142658e70_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_142658e70_CallbackBind::_142658e70_CallbackBind(void* tgt, const _142658e70_Pair* method)
    : _142658e70_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = DAT_14305bb50;
    fn = *method;
}
}   // namespace f4m_142658e70

// @f4 0x142658f10
namespace f4m_142658f10 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305bb50[];
    void __fastcall FUN_1425fea60(void* p);
}

struct _142658f10_Sub1 {
    uint64_t m00;
    _142658f10_Sub1() : m00((uint64_t)-1) {}
};

struct _142658f10_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142658f10_Sub2() : m00(0), m08(0) {}
};

struct _142658f10_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _142658f10_Base(const _142658f10_Base& o) {
        vtbl = DAT_14304e2d8;
        m08 = o.m08;
        m10 = o.m10;
        FUN_1425fea60(inner18);
    }
};

struct _142658f10_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142658f10_CallbackWrapper : public _142658f10_Base {
    uint64_t a40;
    _142658f10_Sub1 s1;
    uint8_t padA50[8];
    _142658f10_Sub2 s2;
    uint8_t padA68[0x200];
    _142658f10_Sub2 s3;
    uint8_t padC78[0x1f8];
    _142658f10_Tail tail;

    _142658f10_CallbackWrapper(const _142658f10_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_142658f10_CallbackWrapper::_142658f10_CallbackWrapper(const _142658f10_CallbackWrapper& o)
    : _142658f10_Base(o)
    , a40(0)
{
    vtbl = DAT_14305bb50;
    tail = o.tail;
}
}   // namespace f4m_142658f10
