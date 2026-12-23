// src/f4staging/f4blk_142660000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x142661010
namespace f4m_142661010 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142661210(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142661010(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142661210);
}
}   // namespace f4m_142661010

// @f4 0x142661040
namespace f4m_142661040 {
void* FUN_1426612f0(void* first, void* second, void* third, void* fourth, int flags);

struct Value_142661040
{
    Value_142661040(void* first, void* second, void* third);

    void* data;
};

void FUN_142661010(Value_142661040* value, void* source);

// Initialises the value from FUN_1426612f0 of the arguments (the first is passed for both leading parameters).
Value_142661040::Value_142661040(void* first, void* second, void* third)
{
    FUN_142661010(this, FUN_1426612f0(first, first, second, third, 0));
}
}   // namespace f4m_142661040

// @f4 0x142661070
namespace f4m_142661070 {
void* FUN_1426613a0(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_142661010(void* self, void* value);

void* FUN_142661070(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_1426613a0(input, input, settings, extra, 0);
    FUN_142661010(self, value);
    return self;
}
}   // namespace f4m_142661070

// @f4 0x1426610a0
namespace f4m_1426610a0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142661240(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1426610a0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142661240);
}
}   // namespace f4m_1426610a0

// @f4 0x142661100
namespace f4m_142661100 {
// src: placeholder name FUN_142661100 (no PDB entry for this address)
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x18];
	DeleterPtrStub owned;
};

void FUN_142661100(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_142661100

// @f4 0x142661150
namespace f4m_142661150 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142661150(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142661150

// @f4 0x142661180
namespace f4m_142661180 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142661180(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142661180

// @f4 0x1426611b0
namespace f4m_1426611b0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426611b0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426611b0

// @f4 0x1426611e0
namespace f4m_1426611e0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426611e0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426611e0

// @f4 0x142661210
namespace f4m_142661210 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142661210(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142661210

// @f4 0x142661240
namespace f4m_142661240 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142661240(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142661240

// @f4 0x142661280
namespace f4m_142661280 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace bnet
{
class ExternalAccountInfo {};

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
class RetrieveExternalAccountJob {};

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
        bnet::UniquePtr<bnet::ExternalAccountInfo>,
        bnet::HttpResponseInfo>,
    bnet::RetrieveExternalAccountJob>
    AuthLegalDocsCallbackBind;

// src: RTTI (bnet::CallbackBind for AuthenticationFlow)
AuthLegalDocsCallbackBind FUN_142661280(bnet::RetrieveExternalAccountJob* apOwner, bnet::MethodPtr aMethod)
{
    return AuthLegalDocsCallbackBind(apOwner, aMethod);
}
}   // namespace f4m_142661280

// @f4 0x1426612f0
namespace f4m_1426612f0 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_14305d6c8[];
    extern void* DAT_14305d870[];
}

struct _1426612f0_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _1426612f0_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _1426612f0_Sub1 {
    uint64_t m00;
    _1426612f0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426612f0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426612f0_Sub2() : m00(0), m08(0) {}
};

struct _1426612f0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426612f0_Zero3 z;
    _1426612f0_Sub1 s1;
    uint8_t pad38[8];
    _1426612f0_Sub2 s2;
    uint8_t pad50[0x200];
    _1426612f0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _1426612f0_Base(const _1426612f0_Base& o)
        : vtbl(DAT_14305d6c8), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _1426612f0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426612f0_CallbackBind : public _1426612f0_Base {
    _1426612f0_Tail tail;

    _1426612f0_CallbackBind(const _1426612f0_CallbackBind& o)
        : _1426612f0_Base(o)
    {
        vtbl = DAT_14305d870;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _1426612f0_CallbackBind* Clone();
};

_1426612f0_CallbackBind* _1426612f0_CallbackBind::Clone() {
    return new _1426612f0_CallbackBind(*this);
}
}   // namespace f4m_1426612f0

// @f4 0x1426613a0
namespace f4m_1426613a0 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_14305d6c8[];
    extern void* DAT_14305d870[];
}

struct _1426613a0_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1426613a0_MovePair(_1426613a0_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1426613a0_Sub1 {
    uint64_t m00;
    _1426613a0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426613a0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426613a0_Sub2() : m00(0), m08(0) {}
};

struct _1426613a0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426613a0_MovePair mp;
    uint64_t p28;
    _1426613a0_Sub1 s1;
    uint8_t pad38[8];
    _1426613a0_Sub2 s2;
    uint8_t pad50[0x200];
    _1426613a0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _1426613a0_Base(_1426613a0_Base& o)
        : vtbl(DAT_14305d6c8), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1426613a0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426613a0_CallbackBind : public _1426613a0_Base {
    _1426613a0_Tail tail;

    _1426613a0_CallbackBind(_1426613a0_CallbackBind& o)
        : _1426613a0_Base(o)
    {
        vtbl = DAT_14305d870;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _1426613a0_CallbackBind* MoveClone();
};

_1426613a0_CallbackBind* _1426613a0_CallbackBind::MoveClone() {
    return new _1426613a0_CallbackBind(*this);
}
}   // namespace f4m_1426613a0

// @f4 0x142661460
namespace f4m_142661460 {
extern void* (*DAT_1465a34b8)(size_t);

struct Callback_FUN_1426c6ba0 {
    Callback_FUN_1426c6ba0(void* a, void* b, void* c);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    char storage[0x22668];
};

Callback_FUN_1426c6ba0* FUN_142661460(void* a, void* b, void* c)
{
    return new (DAT_1465a34b8(sizeof(Callback_FUN_1426c6ba0))) Callback_FUN_1426c6ba0(a, b, c);
}
}   // namespace f4m_142661460

// @f4 0x1426614d0
namespace f4m_1426614d0 {
struct MovePair_1426614d0 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_1426614d0& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_1426614d0 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_1426614d0 pair;

    void FUN_1426614d0(MovePair_1426614d0* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_1426614d0::FUN_1426614d0(MovePair_1426614d0* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_1426614d0

// @f4 0x142661530
namespace f4m_142661530 {
namespace bnet {

class BaseTarget_142661530 {};
class DerivedSource_142661530 : public BaseTarget_142661530 {};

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
bnet::UniquePtr<bnet::BaseTarget_142661530> FUN_142661530(
    bnet::UniquePtr<bnet::DerivedSource_142661530>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142661530*))
{
    bnet::UniquePtr<bnet::DerivedSource_142661530> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142661530>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142661530>(static_cast<bnet::BaseTarget_142661530*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142661530

// @f4 0x142661560
namespace f4m_142661560 {
extern const char DAT_1426611e0[];
void FUN_142661530(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_142661560(void* self, void* input, const void*, uintptr_t key)
{
    FUN_142661530(self, input, DAT_1426611e0, key, 0);
    return self;
}
}   // namespace f4m_142661560

// @f4 0x142661620
namespace f4m_142661620 {
// bnet::BaseCallbackJob<Sequence<ThreadSafe, ErrorPropagation>, Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo>, ThreadSafe>
// constructor.  src: RTTI (vtable names ??_7?$BaseCallbackJob@...@6BJob@1@@ / 6BIJobCollection@1@@)
namespace bnet {

namespace ta {
struct ThreadSafe;
struct ErrorPropagation;

template <class T>
class Atomic
{
public:
    Atomic(T v) { _InterlockedExchange(&value, v); }
    long value;
};
}

class ExternalAccountInfo;
class HttpResponseInfo;
template <class T> class UniquePtr;

class Job
{
public:
    virtual ~Job();
    virtual void Run();
    void* jobData[2];
};

class IJobCollection
{
public:
    virtual void Add();
};

// Composite<ThreadSafe> (out-of-line ctor 0x1425f92f0)
class Composite_FUN_1425f92f0 : public Job, public IJobCollection
{
public:
    Composite_FUN_1425f92f0();
    ~Composite_FUN_1425f92f0();
    char compositeData[0x178 - 0x20];
};

template <class P, class E>
class Sequence : public Composite_FUN_1425f92f0
{
public:
    Sequence() {}
};

// type-erased callable stored in place; copies itself into a destination buffer
class CallbackImpl
{
public:
    virtual ~CallbackImpl();
    virtual void Invoke();
    virtual void Unused2();
    virtual void Unused3();
    virtual void CloneTo(void* where) const;
};

template <class R, class A>
class Callback
{
public:
    void* storage[4];
};

template <class Base, class CB, class P>
class BaseCallbackJob : public Base
{
public:
    BaseCallbackJob(void* const& context, const CallbackImpl& cb);

    ta::Atomic<long> state;
    ta::Atomic<long> result;
    void* context;
    CB callback;
};

template <class Base, class CB, class P>
BaseCallbackJob<Base, CB, P>::BaseCallbackJob(void* const& ctx, const CallbackImpl& cb)
    : state(0), result(0), context(ctx)
{
    cb.CloneTo(&callback);
}

template BaseCallbackJob<Sequence<ta::ThreadSafe, ta::ErrorPropagation>, Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo>, ta::ThreadSafe>::BaseCallbackJob(void* const&, const CallbackImpl&);

}
}   // namespace f4m_142661620

// @f4 0x142661930
namespace f4m_142661930 {
extern void* DAT_14305d778[];
extern void* DAT_14305d7d0[];
void FUN_142661620(void* apThis);

void** FUN_142661930(void** apThis)
{
	FUN_142661620(apThis);
	apThis[0] = DAT_14305d778;
	apThis[3] = DAT_14305d7d0;
	return apThis;
}
}   // namespace f4m_142661930

// @f4 0x142661be0
namespace f4m_142661be0 {
// src: RTTI 0x142661be0 (vtables in the code)
// The destructor of bnet::BaseCallbackJob<bnet::Sequence<bnet::ta::ThreadSafe, bnet::ta::ErrorPropagation>,
// bnet::Callback<bnet::UniquePtr<bnet::ExternalAccountInfo>, bnet::HttpResponseInfo>, bnet::ta::ThreadSafe>:
// releases the callback, destroys the job queue, then runs the base destructor.

// bnet::BaseCallbackJob<...> vftables (for its Job and IJobCollection bases)
extern const void* const DAT_14305d708[];
extern const void* const DAT_14305d760[];
// bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job>> vftable
extern const void* const DAT_143043068[];

// `eh vector destructor iterator'
void FUN_1429372a8(void* apArray, unsigned __int64 auiSize, int aiCount, void (*apDtor)(void*));
// the destructor of one queue slot
void FUN_1425afd50(void* apSlot);

namespace bnet {

// src: RTTI (bnet::UniquePtr<T>)
template <class T>
class UniquePtr {
public:
    ~UniquePtr()
    {
        if (pDeleter)
            pDeleter(pObject);
        pObject = 0;
    }

    T* pObject;               // 00
    void (*pDeleter)(T*);     // 08
};

class ExternalAccountInfo;

// src: RTTI (bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job>>, vftable only)
struct IProducerConsumerQueueJob {
    ~IProducerConsumerQueueJob() { pVftable = DAT_143043068; }

    const void* const* pVftable;   // 00
};

// One slot of the queue (0x40 bytes).
struct JobQueueSlot {
    char Storage[0x40];
};

// src: RTTI (the fixed two-slot producer/consumer job queue)
struct JobQueue : public IProducerConsumerQueueJob {
    ~JobQueue() { FUN_1429372a8(Slots, sizeof(JobQueueSlot), 2, FUN_1425afd50); }

    void* pHead;              // 08
    JobQueueSlot Slots[2];    // 10
};

class ExternalAccountInfoCallbackJob;

// the base destructor
void FUN_1425ec3a0(void* apThis);

// src: RTTI (bnet::BaseCallbackJob's base part, destroyed out of line)
struct CallbackJobBase {
    ~CallbackJobBase() { FUN_1425ec3a0(this); }

    const void* const* pJobVftable;             // 000
    char unk008[0x18 - 0x08];
    const void* const* pJobCollectionVftable;   // 018
    char unk020[0xe8 - 0x20];
};

// src: RTTI (bnet::BaseCallbackJob<..., Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo>, ...>)
class ExternalAccountInfoCallbackJob : public CallbackJobBase {
public:
    __forceinline ~ExternalAccountInfoCallbackJob()
    {
        pJobVftable = DAT_14305d708;
        pJobCollectionVftable = DAT_14305d760;
    }

    void FUN_142661be0();

    JobQueue Jobs;                              // 0e8
    char unk178[0x188 - 0x178];
    UniquePtr<ExternalAccountInfo> Result;      // 188
};

// The destructor body (the target has no symbol of its own).
void ExternalAccountInfoCallbackJob::FUN_142661be0()
{
    this->ExternalAccountInfoCallbackJob::~ExternalAccountInfoCallbackJob();
}

}
}   // namespace f4m_142661be0

// @f4 0x142661c80
namespace f4m_142661c80 {
extern "C" {
    extern void* DAT_14305d6c8;
    extern void* DAT_143038348;
}

struct CallbackBase_142661c80 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_142661c80() {
        vftable = &DAT_143038348;
    }
};

struct Callback_142661c80 : public CallbackBase_142661c80 {
    ~Callback_142661c80();
};

// src: PDB 1.10.155
Callback_142661c80::~Callback_142661c80() {
    vftable = &DAT_14305d6c8;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142661c80

// @f4 0x142661cd0
namespace f4m_142661cd0 {
extern "C" {
    extern void* DAT_14305d6c8;
    extern void* DAT_143038348;
}

struct CallbackBase_142661cd0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_142661cd0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_142661cd0 : public CallbackBase_142661cd0 {
    ~Callback_142661cd0();
};

// src: PDB 1.10.155
Callback_142661cd0::~Callback_142661cd0() {
    vftable = &DAT_14305d6c8;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142661cd0

// @f4 0x142661d20
namespace f4m_142661d20 {
void FUN_142661be0();

void FUN_142661d20(void)
{
    FUN_142661be0();
    return;
}
}   // namespace f4m_142661d20

// @f4 0x142661d30
namespace f4m_142661d30 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142661d30(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142661d30

// @f4 0x142661d70
namespace f4m_142661d70 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142661d70(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142661d70

// @f4 0x142661db0
namespace f4m_142661db0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142661db0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142661db0

// @f4 0x142661df0
namespace f4m_142661df0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142661df0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142661df0

// @f4 0x142661e30
namespace f4m_142661e30 {
extern char DAT_14304dc58[],DAT_14304dad0[];
extern void FUN_1425fc630(void*);
extern void FUN_142661be0(void*);
struct RootStorage {  unsigned __int64 field000; unsigned __int64 field008; unsigned __int64 field010; unsigned __int64 field018; unsigned __int64 field020; unsigned __int64 field028; unsigned __int64 field030; unsigned __int64 field038; unsigned __int64 field040; unsigned __int64 field048; unsigned __int64 field050; unsigned __int64 field058; unsigned __int64 field060; unsigned __int64 field068; unsigned __int64 field070; unsigned __int64 field078; unsigned __int64 field080; unsigned __int64 field088; unsigned __int64 field090; unsigned __int64 field098; unsigned __int64 field0a0; unsigned __int64 field0a8; unsigned __int64 field0b0; unsigned __int64 field0b8; unsigned __int64 field0c0; unsigned __int64 field0c8; unsigned __int64 field0d0; unsigned __int64 field0d8; unsigned __int64 field0e0; unsigned __int64 field0e8; unsigned __int64 field0f0; unsigned __int64 field0f8; unsigned __int64 field100; unsigned __int64 field108; unsigned __int64 field110; unsigned __int64 field118; unsigned __int64 field120; unsigned __int64 field128; unsigned __int64 field130; unsigned __int64 field138; unsigned __int64 field140; unsigned __int64 field148; unsigned __int64 field150; unsigned __int64 field158; unsigned __int64 field160; unsigned __int64 field168; unsigned __int64 field170; unsigned __int64 field178; unsigned __int64 field180; unsigned __int64 field188; unsigned __int64 field190; ~RootStorage(){FUN_142661be0(this);} };
struct AsyncOperationStorage { void* vtable; ~AsyncOperationStorage(){vtable=DAT_14304dad0;} };
struct ObservableStorage:public AsyncOperationStorage { unsigned __int64 field08,field10,field18,field20; ~ObservableStorage(){vtable=DAT_14304dc58;FUN_1425fc630(this);} };
class FUN_142661e30:public RootStorage { public: ObservableStorage operation; ~FUN_142661e30(); };
// src: RTTI Observable<AsyncOperation,BNetError> base cleanup at +0x198, 0x142661e30
FUN_142661e30::~FUN_142661e30(){}
}   // namespace f4m_142661e30

// @f4 0x142661e90
namespace f4m_142661e90 {
struct CallbackOwnedPointer142661e90 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer142661e90* MoveCallbackOwnedPointer_142661e90(CallbackOwnedPointer142661e90* destination, CallbackOwnedPointer142661e90* source)
{
    const CallbackOwnedPointer142661e90::Release sourceRelease = source->release;
    const CallbackOwnedPointer142661e90::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer142661e90::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_142661e90

// @f4 0x142661f20
namespace f4m_142661f20 {
void FUN_142661be0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142661f20(void* apArg1, int apArg2)
{
    FUN_142661be0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142661f20

// @f4 0x142661f50
namespace f4m_142661f50 {
namespace bnet {

// src: PDB 1.10.155
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    char pad[0x10];
};

class ExternalAccountInfo;
class HttpResponseInfo;
template <class T> class UniquePtr;

template <class T, class U>
class Callback : public BaseCallback {
public:
    virtual ~Callback()
    {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
    void* m_ctx;                 // src: reasoned
    void (*m_fn)(void*);         // src: reasoned
};

template class Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo>;

}
}   // namespace f4m_142661f50

// @f4 0x142661fc0
namespace f4m_142661fc0 {
namespace bnet {

class ExternalAccountInfo;
class HttpResponseInfo;
class RetrieveExternalAccountJob;
template <class T> class UniquePtr {};

class BaseCallback
{
public:
    virtual ~BaseCallback() {}
    char pad08[0x10];
};

template <class R, class A>
class Callback : public BaseCallback
{
public:
    virtual ~Callback()
    {
        if (cleanup)
            cleanup(context);
        context = 0;
    }
    void* context;           // 0x18
    void (*cleanup)(void*);  // 0x20
    char pad28[0x420];
};

template <class C, class T>
class CallbackBind : public C
{
public:
    virtual ~CallbackBind() {}
    void* FUN_142661fc0(unsigned int flags);
    void* object;
};

template <class C, class T>
void* CallbackBind<C, T>::FUN_142661fc0(unsigned int flags)
{
    this->CallbackBind::~CallbackBind();
    if (flags & 1)
        operator delete(this);
    return this;
}

template class CallbackBind<Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo>, RetrieveExternalAccountJob>;

}
}   // namespace f4m_142661fc0
