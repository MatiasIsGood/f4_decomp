// src/f4staging/f4blk_142660000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <memory>

// @f4 0x14266f0a0
namespace f4m_14266f0a0 {
void* FUN_14266f240(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_14266efb0(void* self, void* value);

void* FUN_14266f0a0(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_14266f240(input, input, settings, extra, 0);
    FUN_14266efb0(self, value);
    return self;
}
}   // namespace f4m_14266f0a0

// @f4 0x14266f0e0
namespace f4m_14266f0e0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_14266f0e0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14266f0e0

// @f4 0x14266f110
namespace f4m_14266f110 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_14266f110(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14266f110

// @f4 0x14266f140
namespace f4m_14266f140 {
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

	class NewGameSessionFlow;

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

	class __multiple_inheritance NewGameSessionFlow;
}

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, bnet::NewGameSessionFlow> NewGameSessionFlowCallback;

// Builds the bound HTTP-response callback for NewGameSessionFlow and returns it by value
// (the caller's return slot is constructed in place; the dead [rsp] dword is its constructed flag).
NewGameSessionFlowCallback FUN_14266f140(bnet::NewGameSessionFlow* a_object, NewGameSessionFlowCallback::Method a_method)
{
	return NewGameSessionFlowCallback(a_object, a_method);
}
}   // namespace f4m_14266f140

// @f4 0x14266f1a0
namespace f4m_14266f1a0 {
extern void* (*DAT_1465a34b8)(size_t size);
extern const void* DAT_14303b2f8[];
extern const void* DAT_14305f838[];

class NewGameSessionFlow;

struct ResponseId
{
    int64_t value;

    ResponseId() : value(-1) {}
};

// Fixed-capacity text buffer: an empty string on construction.
struct ResponseBody
{
    uint64_t length;
    char text[0x208];

    ResponseBody() : length(0) { text[0] = 0; }
};

struct ResponseHeader
{
    uint64_t length;
    char text[0x200];

    ResponseHeader() : length(0) { text[0] = 0; }
};

// Response details handed to the callback: starts out empty on every copy.
struct ResponseInfo
{
    uint64_t unk00;
    ResponseId unk08;
    uint64_t unk10;
    ResponseBody body;
    ResponseHeader header;

    ResponseInfo() : unk00(0) {}
};

struct ResponseCallback
{
    const void* const* vtable;
    void* context;
    bool enabled;
    ResponseInfo info;

    ResponseCallback(const ResponseCallback& other) : vtable(DAT_14303b2f8), context(other.context), enabled(other.enabled) {}

    static void* operator new(size_t size) { return DAT_1465a34b8(size); }
    static void operator delete(void* block);
};

// Bound callback: the response callback plus the flow object and member function to call.
struct SessionCallbackBind : ResponseCallback
{
    NewGameSessionFlow* flow;
    void* method;
    uint64_t methodAdjust;

    SessionCallbackBind(const SessionCallbackBind& other) : ResponseCallback(other)
    {
        vtable = DAT_14305f838;
        flow = other.flow;
        method = other.method;
        methodAdjust = other.methodAdjust;
    }

    SessionCallbackBind* FUN_14266f1a0() const;
};

// Copies the bound callback into a new heap block.
SessionCallbackBind* SessionCallbackBind::FUN_14266f1a0() const
{
    return new SessionCallbackBind(*this);
}
}   // namespace f4m_14266f1a0

// @f4 0x14266f240
namespace f4m_14266f240 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_14303b2f8[];
    extern void* DAT_14305f838[];
}

struct _14266f240_Sub1 {
    uint64_t m00;
    _14266f240_Sub1() : m00((uint64_t)-1) {}
};

struct _14266f240_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266f240_Sub2() : m00(0), m08(0) {}
};

struct _14266f240_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t p18;
    _14266f240_Sub1 s1;
    uint8_t pad28[8];
    _14266f240_Sub2 s2;
    uint8_t pad40[0x200];
    _14266f240_Sub2 s3;
    uint8_t pad250[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _14266f240_Base(_14266f240_Base& o)
        : vtbl(DAT_14303b2f8), m08(o.m08), m10(o.m10), p18(o.p18), s1(), s2(), s3()
    {
    }
};

struct _14266f240_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14266f240_CallbackBind : public _14266f240_Base {
    _14266f240_Tail tail;

    _14266f240_CallbackBind(_14266f240_CallbackBind& o)
        : _14266f240_Base(o)
    {
        vtbl = DAT_14305f838;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _14266f240_CallbackBind* Clone_14266f240();
};

_14266f240_CallbackBind* _14266f240_CallbackBind::Clone_14266f240() {
    return new _14266f240_CallbackBind(*this);
}
}   // namespace f4m_14266f240

// @f4 0x14266f2f0
namespace f4m_14266f2f0 {
extern void* (*DAT_1465a34b8)(size_t);

namespace bnet { namespace EventLog {
struct EventTime {
    int64_t ticks;
};

struct LogEventRequest_FUN_142676b30 {
    LogEventRequest_FUN_142676b30(const void* context, uint64_t productId, const char* path,
                                 uint64_t eventType, uint64_t reason, EventTime timestamp,
                                 const char* persistentUuid, const char* buid, const void* callback);
};
} }

bnet::EventLog::LogEventRequest_FUN_142676b30* FUN_14266f2f0(
    const void* context, const uint64_t& productId, const char* const& path,
    const uint64_t& eventType, const uint64_t& reason, const bnet::EventLog::EventTime& timestamp,
    const char* const& persistentUuid, const char* const& buid, const void* callback)
{
    return new (DAT_1465a34b8(0x23628)) bnet::EventLog::LogEventRequest_FUN_142676b30(
        context, productId, path, eventType, reason, timestamp, persistentUuid, buid, callback);
}
}   // namespace f4m_14266f2f0

// @f4 0x14266f3c0
namespace f4m_14266f3c0 {
namespace bnet {

class BaseTarget_14266f3c0 {};
class DerivedSource_14266f3c0 : public BaseTarget_14266f3c0 {};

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
bnet::UniquePtr<bnet::BaseTarget_14266f3c0> FUN_14266f3c0(
    bnet::UniquePtr<bnet::DerivedSource_14266f3c0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14266f3c0*))
{
    bnet::UniquePtr<bnet::DerivedSource_14266f3c0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14266f3c0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14266f3c0>(static_cast<bnet::BaseTarget_14266f3c0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14266f3c0

// @f4 0x14266f3f0
namespace f4m_14266f3f0 {
struct Request14266f3f0;
// The completion callback.
void FUN_142587520(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_14266f3c0(Request14266f3f0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request14266f3f0 {
    Request14266f3f0* FUN_14266f3f0(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_142587520 as its callback.
Request14266f3f0* Request14266f3f0::FUN_14266f3f0(void* name, void* unused, void* context)
{
    FUN_14266f3c0(this, name, FUN_142587520, context, 0);
    return this;
}
}   // namespace f4m_14266f3f0

// @f4 0x14266f960
namespace f4m_14266f960 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void FUN_14266f960(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_14266f960

// @f4 0x14266f970
namespace f4m_14266f970 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14266f970(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14266f970

// @f4 0x14266f9b0
namespace f4m_14266f9b0 {
// src: RTTI 0x14266f9b0 (vtables in the code)
// The destructor of bnet::NewGameSessionFlow: removes its observers, releases its result, destroys the
// Observable<AsyncOperation, BNetError> base and the job queue, then runs the base destructor.

// bnet::NewGameSessionFlow vftables (for its Job, IJobCollection and Observable bases)
extern const void* const DAT_14305f7b8[];
extern const void* const DAT_14305f808[];
extern const void* const DAT_14305f818[];
// bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> vftable
extern const void* const DAT_14304dc58[];
// bnet::_impl::AsyncOperation vftable
extern const void* const DAT_14304dad0[];
// bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job>> vftable
extern const void* const DAT_143043068[];

// `eh vector destructor iterator'
void FUN_1429372a8(void* apArray, unsigned __int64 auiSize, int aiCount, void (*apDtor)(void*));
// the destructor of one queue slot (a UniquePtr<Job>)
void FUN_1425fc150(void* apSlot);
// the base destructor
void FUN_1425ec3a0(void* apThis);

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

// src: RTTI (the job base part, destroyed out of line)
struct FlowJobBase {
    ~FlowJobBase() { FUN_1425ec3a0(this); }

    const void* const* pJobVftable;             // 000
    char unk008[0x18 - 0x08];
    const void* const* pJobCollectionVftable;   // 018
    char unk020[0xe0 - 0x20];
};

// src: RTTI (bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job>>, vftable only)
struct IProducerConsumerQueueJob {
    ~IProducerConsumerQueueJob() { pVftable = DAT_143043068; }

    const void* const* pVftable;   // 00
};

// One slot of the queue (a UniquePtr<Job>, 0x18 bytes).
struct JobQueueSlot {
    char Storage[0x18];
};

// src: RTTI (the fixed two-slot producer/consumer job queue)
struct JobQueue : public IProducerConsumerQueueJob {
    ~JobQueue() { FUN_1429372a8(Slots, sizeof(JobQueueSlot), 2, FUN_1425fc150); }

    void* pHead;              // 08
    JobQueueSlot Slots[2];    // 10
};

namespace _impl {

// src: RTTI (bnet::_impl::AsyncOperation, vftable only)
struct AsyncOperation {
    ~AsyncOperation() { pVftable = DAT_14304dad0; }

    const void* const* pVftable;   // 00
};

struct Observable;
void FUN_1425fc630(Observable* apThis);   // Observable::RemoveObservers

// src: RTTI (bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError>)
struct Observable : public AsyncOperation {
    ~Observable()
    {
        pVftable = DAT_14304dc58;
        FUN_1425fc630(this);
    }

    void* pObservers;   // 08
    void* pUnk10;       // 10
    void* pUnk18;       // 18
    void* pUnk20;       // 20
};

}

class NewGameSessionResult;

// src: RTTI (bnet::NewGameSessionFlow)
class NewGameSessionFlow : public FlowJobBase, public JobQueue, public _impl::Observable {
public:
    __forceinline ~NewGameSessionFlow()
    {
        pJobVftable = DAT_14305f7b8;
        pJobCollectionVftable = DAT_14305f808;
        _impl::Observable::pVftable = DAT_14305f818;
        _impl::FUN_1425fc630(this);
    }

    void FUN_14266f9b0();

    UniquePtr<NewGameSessionResult> Result;   // 148
};

// The destructor body (the target has no symbol of its own).
void NewGameSessionFlow::FUN_14266f9b0()
{
    this->NewGameSessionFlow::~NewGameSessionFlow();
}

}
}   // namespace f4m_14266f9b0

// @f4 0x14266fab0
namespace f4m_14266fab0 {
extern const void* const DAT_143038348[];
void FUN_140003110(void* storage);

// src: RTTI BnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetNewGameSessionFlow; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetNewGameSessionFlow(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143038348;
    if (flags & 1) {
        FUN_140003110(object);
    }
    return object;
}
}   // namespace f4m_14266fab0

// @f4 0x14266fae0
namespace f4m_14266fae0 {
void FUN_14266f9b0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14266fae0(void* apArg1, int apArg2)
{
    FUN_14266f9b0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14266fae0

// @f4 0x14266fb10
namespace f4m_14266fb10 {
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

void FUN_14266fb10(Object* object)
{
    object->callback450(
        object->base448 + object->index458,
        object->unknown008,
        &object->unknown011,
        object->unknown018,
        &object->unknown020);
}
}   // namespace f4m_14266fb10

// @f4 0x14266fb50
namespace f4m_14266fb50 {
// The record that holds this part at 0x120 (virtual 0x20).
class FUN_14266fb50_Outer
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Send(uint64_t message); // 0x20
};

struct FUN_14266fb50_Inner
{
    void FUN_14266fb50();
};

// Sends message 0x3000000000008 to the record.
void FUN_14266fb50_Inner::FUN_14266fb50()
{
    reinterpret_cast<FUN_14266fb50_Outer*>(reinterpret_cast<char*>(this) - 0x120)->Send(0x3000000000008ull);
}
}   // namespace f4m_14266fb50

// @f4 0x14266fb70
namespace f4m_14266fb70 {
class CallbackBind_14266fb70;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266fb70Ptr
{
public:
    ~CallbackBind_14266fb70Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266fb70* m_ptr;
    void (*m_deleter)(CallbackBind_14266fb70*);
};

CallbackBind_14266fb70Ptr FUN_14266efe0(const CallbackBind_14266fb70& source);
FUN_142590ef0 FUN_14266f3f0(CallbackBind_14266fb70Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266fb70.
class CallbackBind_14266fb70
{
public:
    virtual FUN_142590ef0 Clone() const;
};

// src: PDB 1.10.155 0x14266fb70
FUN_142590ef0 CallbackBind_14266fb70::Clone() const
{
    return FUN_14266f3f0(FUN_14266efe0(*this));
}
}   // namespace f4m_14266fb70

// @f4 0x14266fbd0
namespace f4m_14266fbd0 {
extern "C" {
    bool FUN_1425ecc30(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_148;
};

bool FUN_14266fbd0(TargetObject* self) {
    if (FUN_1425ecc30(self)) {
        if (self->unk_field_148 == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14266fbd0

// @f4 0x14266fc00
namespace f4m_14266fc00 {
struct SourceObject_14266fc00;
struct ListenerObject_14266fc00;
struct ResolvedHandle_14266fc00;
struct Cleanup_14266fc00;

struct ResolvedHandle_14266fc00
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
};

struct Cleanup_14266fc00
{
    ResolvedHandle_14266fc00* context;
    void (*callback)(void*);

    ~Cleanup_14266fc00()
    {
        if (callback != nullptr)
            callback(context);
    }
};

struct SourceObject_14266fc00
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void* unk18() = 0;

    uint64_t unk08Data;
    uint64_t unk10Data;
    uint64_t unk18Data;
};

struct ListenerObject_14266fc00
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18(const Cleanup_14266fc00& resolved) = 0;
};

struct NewGameSessionFlow
{
    uint64_t unk00;
    volatile long long refFlag;
    uint8_t unk10[0x130];
    void* cachedResult;
    SourceObject_14266fc00* source;
    uint64_t unk150;
    ListenerObject_14266fc00* listener;
    uint32_t unk160;
    volatile long state;

    void FUN_14266fc00();
};

void FUN_1425fc720(NewGameSessionFlow* owner);
Cleanup_14266fc00 FUN_1425fbba0(SourceObject_14266fc00** src);

static inline void DispatchResolved(ListenerObject_14266fc00* listener, const Cleanup_14266fc00& resolved)
{
    if (listener) {
        listener->unk18(resolved);
    } else {
        resolved.context->unk08();
    }
}

void NewGameSessionFlow::FUN_14266fc00()
{
    FUN_1425fc720(this);

    if ((_InterlockedOr(&this->state, 0)) != 0)
        return;

    if (this->source == 0)
        return;

    long long oldRef = _InterlockedOr64(&this->refFlag, 0);
    if (0x3000000000008i64 == oldRef)
        this->source->unk18Data = 0x3000000000008i64;

    this->cachedResult = this->source->unk18();

    DispatchResolved(this->listener, FUN_1425fbba0(&this->source));
}
}   // namespace f4m_14266fc00

// @f4 0x14266fcf0
namespace f4m_14266fcf0 {
extern "C" float DAT_142c5bf74;
extern "C" float DAT_142c48d60;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" float FUN_14266fcf0(TargetStruct* self)
{
    float val = self->unk40;
    float threshold = DAT_142c5bf74;

    if (val > threshold)
    {
        return DAT_142c48d60;
    }

    return val;
}
}   // namespace f4m_14266fcf0

// @f4 0x14266fd10
namespace f4m_14266fd10 {
class CallbackBind_14266fd10;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266fd10Ptr
{
public:
    ~CallbackBind_14266fd10Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266fd10* m_ptr;
    void (*m_deleter)(CallbackBind_14266fd10*);
};

CallbackBind_14266fd10Ptr FUN_14266f0a0(CallbackBind_14266fd10& source);
FUN_142590ef0 FUN_14266f3f0(CallbackBind_14266fd10Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266fd10.
class CallbackBind_14266fd10
{
public:
    virtual FUN_142590ef0 MakePtr();
};

// src: PDB 1.10.155 0x14266fd10
FUN_142590ef0 CallbackBind_14266fd10::MakePtr()
{
    return FUN_14266f3f0(FUN_14266f0a0(*this));
}
}   // namespace f4m_14266fd10

// @f4 0x14266fd70
namespace f4m_14266fd70 {
namespace bnet {

class NewGameSessionFlow
{
public:
    void FUN_14266fd70();

private:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158;
    float progress;                   // 0x160
    volatile long pendingRequests;    // 0x164
};

// Completion of one of the flow's two first requests: half of the work is done and one request less is pending.
void NewGameSessionFlow::FUN_14266fd70()
{
    progress += 0.5;
    _InterlockedExchangeAdd(&pendingRequests, -1);
}

}
}   // namespace f4m_14266fd70

// @f4 0x14266fda0
namespace f4m_14266fda0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14266fda0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14266fda0

// @f4 0x14266fe10
namespace f4m_14266fe10 {
struct BNetOwnedObject
{
    virtual void* Destroy(unsigned int flags) = 0;
};

void DAT_14266fed0(BNetOwnedObject* object);

typedef std::unique_ptr<BNetOwnedObject, void (*)(BNetOwnedObject*)> BNetOwnedObjectPtr;

// src: reasoned name (bnet object pointer wrapped with its delete function)
BNetOwnedObjectPtr MakeBNetUniquePtr_14266fe10(BNetOwnedObject* object)
{
    return BNetOwnedObjectPtr(object, DAT_14266fed0);
}
}   // namespace f4m_14266fe10

// @f4 0x14266fe50
namespace f4m_14266fe50 {
extern "C" void FUN_142670eb0(void* self);
extern "C" void* DAT_1465a34c0;

struct Container_14266fe50 {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacity;
};

extern "C" void FUN_14266fe50(Container_14266fe50* self)
{
    if (self == nullptr) {
        return;
    }

    uint8_t* begin = self->begin;
    if (begin != nullptr) {
        uint8_t* end = self->end;
        if (begin != end) {
            uint8_t* p = begin;
            do {
                if (p != nullptr) {
                    FUN_142670eb0(p);
                }
                p += 0x518;
            } while (p != end);
        }
        ((void(*)(void*))DAT_1465a34c0)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
    ((void(*)(void*))DAT_1465a34c0)(self);
}
}   // namespace f4m_14266fe50

// @f4 0x14266fed0
namespace f4m_14266fed0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14266fe50();

void FUN_14266fed0(void)
{
    FUN_14266fe50();
    return;
}
}   // namespace f4m_14266fed0

// @f4 0x14266fee0
namespace f4m_14266fee0 {
extern void* (*DAT_1465a34b8)(size_t size);
struct Block_14268d730 {
    void* a;
    void* b;
    void* c;
};

// Clears the block's three pointers.
inline Block_14268d730* InitBlock_14268d730(Block_14268d730* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    return block;
}

// Allocates a cleared three-pointer block through the function at 0x1465a34b8.
Block_14268d730* FUN_14266fee0()
{
    void* memory = DAT_1465a34b8(0x18);
    return memory ? InitBlock_14268d730(static_cast<Block_14268d730*>(memory)) : 0;
}
}   // namespace f4m_14266fee0

// @f4 0x14266ff30
namespace f4m_14266ff30 {
namespace FUN_1426707e0
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

FUN_1426707e0::Entitlement* FUN_14266ff30(void* ptr, const FUN_1426707e0::Entitlement& value)
{
    return ::new (ptr) FUN_1426707e0::Entitlement(value);
}
}   // namespace f4m_14266ff30

// @f4 0x14266ff70
namespace f4m_14266ff70 {
struct MovePair_14266ff70 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_14266ff70& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_14266ff70 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_14266ff70 pair;

    void FUN_14266ff70(MovePair_14266ff70* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_14266ff70::FUN_14266ff70(MovePair_14266ff70* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_14266ff70

// @f4 0x14266ffc0
namespace f4m_14266ffc0 {
namespace bnet {

class BaseTarget_14266ffc0 {};
class DerivedSource_14266ffc0 : public BaseTarget_14266ffc0 {};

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
bnet::UniquePtr<bnet::BaseTarget_14266ffc0> FUN_14266ffc0(
    bnet::UniquePtr<bnet::DerivedSource_14266ffc0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14266ffc0*))
{
    bnet::UniquePtr<bnet::DerivedSource_14266ffc0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14266ffc0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14266ffc0>(static_cast<bnet::BaseTarget_14266ffc0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14266ffc0

// @f4 0x14266fff0
namespace f4m_14266fff0 {
struct Request14266fff0;
// The completion callback.
void FUN_1425fbb30(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_14266ffc0(Request14266fff0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request14266fff0 {
    Request14266fff0* FUN_14266fff0(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425fbb30 as its callback.
Request14266fff0* Request14266fff0::FUN_14266fff0(void* name, void* unused, void* context)
{
    FUN_14266ffc0(this, name, FUN_1425fbb30, context, 0);
    return this;
}
}   // namespace f4m_14266fff0
