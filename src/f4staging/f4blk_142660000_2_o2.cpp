// src/f4staging/f4blk_142660000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include <atomic>
#include <memory>
#include <new>

// @f4 0x142662030
namespace f4m_142662030 {
void FUN_142661be0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142662030(void* apArg1, int apArg2)
{
    FUN_142661be0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142662030

// @f4 0x142662060
namespace f4m_142662060 {
extern void FUN_1425fc630(void*);
extern void FUN_142661be0(void*);
struct RootStorage {  unsigned __int64 field000; unsigned __int64 field008; unsigned __int64 field010; unsigned __int64 field018; unsigned __int64 field020; unsigned __int64 field028; unsigned __int64 field030; unsigned __int64 field038; unsigned __int64 field040; unsigned __int64 field048; unsigned __int64 field050; unsigned __int64 field058; unsigned __int64 field060; unsigned __int64 field068; unsigned __int64 field070; unsigned __int64 field078; unsigned __int64 field080; unsigned __int64 field088; unsigned __int64 field090; unsigned __int64 field098; unsigned __int64 field0a0; unsigned __int64 field0a8; unsigned __int64 field0b0; unsigned __int64 field0b8; unsigned __int64 field0c0; unsigned __int64 field0c8; unsigned __int64 field0d0; unsigned __int64 field0d8; unsigned __int64 field0e0; unsigned __int64 field0e8; unsigned __int64 field0f0; unsigned __int64 field0f8; unsigned __int64 field100; unsigned __int64 field108; unsigned __int64 field110; unsigned __int64 field118; unsigned __int64 field120; unsigned __int64 field128; unsigned __int64 field130; unsigned __int64 field138; unsigned __int64 field140; unsigned __int64 field148; unsigned __int64 field150; unsigned __int64 field158; unsigned __int64 field160; unsigned __int64 field168; unsigned __int64 field170; unsigned __int64 field178; unsigned __int64 field180; unsigned __int64 field188; unsigned __int64 field190; ~RootStorage(){FUN_142661be0(this);} };
struct AsyncOperationStorage { virtual ~AsyncOperationStorage() {} };
struct ObservableStorage : public AsyncOperationStorage {
    unsigned __int64 field08, field10, field18, field20;
    virtual ~ObservableStorage() { FUN_1425fc630(this); }
};
struct Record:public RootStorage { ObservableStorage operation; };
extern void FreeDefaultAlignedAllocation(void*);
// src: RTTI RetrieveExternalAccountJob deleting destructor, 0x142662060
void* FUN_142662060(Record* object,unsigned int flags){object->~Record();if(flags&1)FreeDefaultAlignedAllocation(object);return object;}
}   // namespace f4m_142662060

// @f4 0x1426620e0
namespace f4m_1426620e0 {
// src: PC_PDB_2019 0x1426620e0

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_1426620e0 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_1426620e0> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_1426620e0::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_1426620e0

// @f4 0x142662150
namespace f4m_142662150 {
// src: PDB 1.10.155

struct UniquePtr_142662150 {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr_142662150() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr_142662150& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr_142662150() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3_142662150 {
    uint8_t data[0x428];
};

struct BaseA_142662150 { int a; };
struct BaseB_142662150 { int b; };
struct TargetObj_142662150 : BaseA_142662150, BaseB_142662150 {};

struct CallbackBind_142662150 {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr_142662150 up;
    void* arg2;
    Arg3_142662150 arg3;
    TargetObj_142662150* obj;
    void (TargetObj_142662150::*fn)(void*, UniquePtr_142662150&, void*, const Arg3_142662150&);

    void Call();
};

void CallbackBind_142662150::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr_142662150 tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace f4m_142662150

// @f4 0x1426621e0
namespace f4m_1426621e0 {
// The record that holds this part at 0x198 (virtual 0x20).
class FUN_1426621e0_Outer
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Send(uint64_t message); // 0x20
};

struct FUN_1426621e0_Inner
{
    void FUN_1426621e0();
};

// Sends message 0x3000000000008 to the record.
void FUN_1426621e0_Inner::FUN_1426621e0()
{
    reinterpret_cast<FUN_1426621e0_Outer*>(reinterpret_cast<char*>(this) - 0x198)->Send(0x3000000000008ull);
}
}   // namespace f4m_1426621e0

// @f4 0x142662200
namespace f4m_142662200 {
class CallbackBind_142662200;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142661d30
{
public:
    ~FUN_142661d30();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142662200Ptr
{
public:
    ~CallbackBind_142662200Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142662200* m_ptr;
    void (*m_deleter)(CallbackBind_142662200*);
};

CallbackBind_142662200Ptr FUN_142661040(const CallbackBind_142662200& source);
FUN_142661d30 FUN_142661560(CallbackBind_142662200Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142662200.
class CallbackBind_142662200
{
public:
    virtual FUN_142661d30 Clone() const;
};

// src: PDB 1.10.155 0x142662200
FUN_142661d30 CallbackBind_142662200::Clone() const
{
    return FUN_142661560(FUN_142661040(*this));
}
}   // namespace f4m_142662200

// @f4 0x142662260
namespace f4m_142662260 {
// BaseCallbackJob<...>::DoAbort: abort the composite job under its job lock,
// then mark the job aborted.

struct WinSRWMutex_impl {
    long state;
};

void FUN_142649b50(WinSRWMutex_impl* self);

struct ScopedMutex_impl {
    WinSRWMutex_impl* mutex;
    ~ScopedMutex_impl()
    {
        if (mutex)
            FUN_142649b50(mutex);
    }
};

// The job's locking base; named with its address placeholder so the undefined
// member symbol binds to that address.
struct FUN_1425faee0 {
    ScopedMutex_impl JobLock();
};

void FUN_1425ecbc0(void* self);

struct BaseCallbackJob_impl : FUN_1425faee0 {
    uint8_t unk_0000[0x17c];
    long abortFlag;
};

void FUN_142662260(BaseCallbackJob_impl* self)
{
    {
        ScopedMutex_impl lock = self->JobLock();
        FUN_1425ecbc0(self);
    }
    _InterlockedExchange(&self->abortFlag, 1);
}
}   // namespace f4m_142662260

// @f4 0x1426622b0
namespace f4m_1426622b0 {
struct Guard;
struct Record { unsigned char pad00[0x178]; long count; };
extern void FUN_1425faf10(Record*,Guard*);
extern bool FUN_1425ecc30(Record*);
extern void FUN_142649b60(void*);
struct Guard { void* lock; Guard(Record* object) { FUN_1425faf10(object,this); } ~Guard() { if(lock) FUN_142649b60(lock); } };
bool FUN_1426622b0(Record* object) {
 bool result;
 { Guard guard(object); result=FUN_1425ecc30(object); }
 return result && _InterlockedOr(&object->count,0) != 0;
}
}   // namespace f4m_1426622b0

// @f4 0x142662330
namespace f4m_142662330 {
struct CallbackResult_142662330;
struct CallbackSink_142662330;
struct Cleanup_142662330;

struct CallbackResult_142662330
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void* unk18() = 0;
};

struct CallbackSink_142662330
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18(const Cleanup_142662330& result) = 0;

    uint64_t unk08Data;
    uint64_t unk10Data;
    uint64_t unk18Data;
    uint64_t unk20Data;
    volatile uint64_t unk28Data;
};

struct Cleanup_142662330
{
    CallbackSink_142662330* context;
    void (*callback)(void*);

    Cleanup_142662330(CallbackSink_142662330*& aContext, void (*&aCallback)(void*)) : context(aContext), callback(aCallback)
    {
        aContext = nullptr;
        aCallback = nullptr;
    }
    ~Cleanup_142662330()
    {
        if (callback != nullptr)
            callback(context);
    }
};

struct BaseCallbackJob
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual bool unk48() = 0;

    volatile long long refFlag; // +0x8
    uint8_t padding[0x168]; // +0x10
    long state; // +0x178
    CallbackSink_142662330* sink; // +0x180
    CallbackSink_142662330* pendingSink; // +0x188
    void (*pendingCallback)(void*); // +0x190

    void FUN_142662330();
};

extern "C" int FUN_1426175e0(BaseCallbackJob* job);

static inline void DispatchResult(CallbackSink_142662330* sink, const Cleanup_142662330& result)
{
    if (sink != nullptr) {
        sink->unk18(result);
    } else {
        (&result.context)[0]->unk08();
    }
}

void BaseCallbackJob::FUN_142662330()
{
    FUN_1426175e0(this);

    if (!this->unk48())
        return;

    if (_InterlockedOr(&this->state, 0) != 0)
        return;

    long long oldRef = _InterlockedOr64(&this->refFlag, 0);
    if (oldRef != 0)
    {
        CallbackSink_142662330* sink = this->pendingSink;
        void** vtable = *(void***)sink;
        CallbackResult_142662330* result = ((CallbackResult_142662330* (*)(CallbackSink_142662330*))vtable[3])(sink);
        if (result == nullptr)
        {
            long long oldRef2 = _InterlockedOr64(&this->refFlag, 0);
            (&this->pendingSink->unk28Data)[0] = oldRef2;
        }
    }

    {
      Cleanup_142662330 cleanup(this->pendingSink, this->pendingCallback);

      DispatchResult(this->sink, cleanup);
    }

    const int& done = 1;
    _InterlockedExchange((long*)&this->state, done);
}
}   // namespace f4m_142662330

// @f4 0x142662450
namespace f4m_142662450 {
// FUN_142662450: 8-byte field getter at offset 0x28.
// src: reasoned â€” plain qword getter shape.
struct Self142662450 {
    long long f00, f08, f10, f18, f20;
    long long value;
};

long long FUN_142662450(Self142662450* self) {
    return self->value;
}
}   // namespace f4m_142662450

// @f4 0x142662460
namespace f4m_142662460 {
// Object whose second pointer field is read by the accessor below.
struct PointerPair
{
    void* first;
    void* second;  // 0x08
};

// Returns the second pointer.
void* FUN_142662460(const PointerPair* pair)
{
    return pair->second;
}
}   // namespace f4m_142662460

// @f4 0x142662470
namespace f4m_142662470 {
extern "C" float DAT_142c48d60;

struct VTable_142662470 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    bool (*func28)(void*);
};

extern "C" float FUN_142662470(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self) - 0x198;
    VTable_142662470* vtbl = *reinterpret_cast<VTable_142662470**>(base);
    if (vtbl->func28(base)) {
        return DAT_142c48d60;
    }
    return 0.0f;
}
}   // namespace f4m_142662470

// @f4 0x1426624b0
namespace f4m_1426624b0 {
// Reasoned: atomically reads the flag (0x17c) and returns whether it is set.
struct FUN_1426624b0_Object
{
    bool FUN_1426624b0();

    uint8_t       unk00[0x17c];
    volatile long flag; // 0x17c
};

bool FUN_1426624b0_Object::FUN_1426624b0()
{
    return _InterlockedOr(&flag, 0) != 0;
}
}   // namespace f4m_1426624b0

// @f4 0x1426624e0
namespace f4m_1426624e0 {
class StreamSource
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual int64_t GetPosition();
};

class StreamReader
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual StreamSource* GetSource();

    int64_t unk08;
    int64_t unk10;
    int64_t unk18;
    int64_t unk20;
    int64_t unk28;
    int64_t unk30;
    int64_t offset;
    uint8_t unk40;
    long& GetState() { return *reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(this) + 0x17c); }

    bool FUN_1426624e0();
};

bool StreamReader::FUN_1426624e0()
{
    if (_InterlockedOr(&GetState(), 0) != 0)
    {
        StreamSource* source = GetSource();
        int64_t start = offset;
        if (start + source->GetPosition() == 0)
            return true;
    }
    return false;
}
}   // namespace f4m_1426624e0

// @f4 0x142662540
namespace f4m_142662540 {
// FUN_142662540: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_142662540 {
    Result_142662540();
    Result_142662540(const Result_142662540& a_other);

    uint64_t unk00;  // 00
};

class Object_142662540 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_142662540 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_142662540 FUN_142662540(void* a_arg1, void* a_arg2);
};

Result_142662540 Object_142662540::FUN_142662540(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_142662540

// @f4 0x142662560
namespace f4m_142662560 {
class CallbackBind_142662560;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142661d30
{
public:
    ~FUN_142661d30();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142662560Ptr
{
public:
    ~CallbackBind_142662560Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142662560* m_ptr;
    void (*m_deleter)(CallbackBind_142662560*);
};

CallbackBind_142662560Ptr FUN_142661070(CallbackBind_142662560& source);
FUN_142661d30 FUN_142661560(CallbackBind_142662560Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142662560.
class CallbackBind_142662560
{
public:
    virtual FUN_142661d30 MakePtr();
};

// src: PDB 1.10.155 0x142662560
FUN_142661d30 CallbackBind_142662560::MakePtr()
{
    return FUN_142661560(FUN_142661070(*this));
}
}   // namespace f4m_142662560

// @f4 0x1426625c0
namespace f4m_1426625c0 {
// src: placeholder name FUN_1426625c0 (no PDB entry for this address)
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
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
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *FUN_1426625c0(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_1426625c0

// @f4 0x142662620
namespace f4m_142662620 {
extern "C" bool FUN_1426428f0(void* self);
extern "C" void FUN_1426627c0(void* self, void* arg);

struct Cls_142662620 {
    uint8_t unk00[0x188];
    void* unk188;
};

extern "C" void FUN_142662620(Cls_142662620* self, void* arg, void* arg3)
{
    if (FUN_1426428f0(self)) {
        void* p = self->unk188;
        if (p != nullptr) {
            FUN_1426627c0(p, arg3);
        }
    }
}
}   // namespace f4m_142662620

// @f4 0x142662660
namespace f4m_142662660 {
struct Task;
struct TaskKey;
struct TaskOptions;
struct TaskResult;

struct TaskCallback
{
    Task* task;
    void (*release)(Task* task);
};

struct TaskState
{
    void* dispatch;
    TaskResult* result;
    bool hasCallback;
    TaskCallback callback;
};

struct TaskOwner
{
    long& Pending()
    {
        return *reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(this) + 0x17c);
    }

    TaskState* State()
    {
        return *reinterpret_cast<TaskState**>(reinterpret_cast<uint8_t*>(this) + 0x188);
    }
};

bool FUN_1426428f0(TaskOwner* owner, const TaskKey* key);
void FUN_1426627c0(TaskState* state, const TaskOptions* options);

void FUN_142662660(TaskOwner* owner, const void* reserved, TaskCallback* callback,
                   const TaskKey* key, const TaskOptions* options)
{
    TaskState* preparedState = 0;
    if (key)
    {
        if (FUN_1426428f0(owner, key))
            preparedState = owner->State();
    }
    else
    {
        preparedState = owner->State();
    }
    if (preparedState)
        FUN_1426627c0(preparedState, options);
    TaskState* state = owner->State();
    if (state)
    {
        bool& hasCallback = state->hasCallback;
        hasCallback = true;
        const auto incomingRelease = callback->release;
        const auto previousRelease = state->callback.release;
        state->callback.release = incomingRelease;
        callback->release = previousRelease;

        Task* incomingTask = callback->task;
        Task* previousTask = state->callback.task;
        state->callback.task = incomingTask;
        callback->task = previousTask;

        if (callback->release)
            callback->release(previousTask);
        callback->task = 0;
    }
    _InterlockedExchange(&owner->Pending(), 1);
}
}   // namespace f4m_142662660

// @f4 0x142662700
namespace f4m_142662700 {
struct Cls_142662700 {
    uint8_t unk00[0x188];
    void* ptr188;
};

struct Cls_142662700_b {
    void* unk00;
    void* unk08;
};

extern "C" void FUN_142662700(Cls_142662700* self, Cls_142662700_b* other)
{
    void* p = self->ptr188;
    if (p != nullptr) {
        uint8_t* b = static_cast<uint8_t*>(p);
        b[0x10] = 1;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        void* rax = other->unk08;
        void* rcx = *reinterpret_cast<void**>(b + 0x20);
        *reinterpret_cast<void**>(b + 0x20) = rax;
        rax = other->unk00;
        other->unk08 = rcx;
        rcx = *reinterpret_cast<void**>(b + 0x18);
        *reinterpret_cast<void**>(b + 0x18) = rax;
        rax = other->unk08;
        other->unk00 = rcx;
        if (rax != nullptr) {
            reinterpret_cast<void(*)()>(rax)();
        }
        other->unk00 = nullptr;
    }
}
}   // namespace f4m_142662700

// @f4 0x1426627c0
namespace f4m_1426627c0 {
// A string in a fixed buffer: its length, then the characters.  src: reasoned name
struct FixedString;

// Replaces the string's contents with the given characters.  src: reasoned name
void FUN_1425fc510(FixedString* string, const char* text, size_t length);

// src: reasoned name
struct FixedString {
    void InitFrom(const FixedString& other)
    {
        length = 0;
        text[0] = 0;
        FUN_1425fc510(this, other.text, other.length);
    }

    char unknown000[8];
    size_t length;
    char text[0x200];
};


// A pair of ids with two strings.  src: reasoned name
struct EntryInfo {
    uint32_t first;
    uint32_t second;
    FixedString name;
    FixedString value;
};

// An object holding a copy of an entry.  src: reasoned name
struct EntryHolder {
    char unknown000[0x30];
    EntryInfo info;

    void FUN_1426627c0(const EntryInfo* source);
};

// Copies the entry in.
void EntryHolder::FUN_1426627c0(const EntryInfo* source)
{
    info.first = source->first;
    info.second = source->second;
    info.name.InitFrom(source->name);
    info.value.InitFrom(source->value);
}
}   // namespace f4m_1426627c0

// @f4 0x142662840
namespace f4m_142662840 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142662840(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142662840

// @f4 0x142662880
namespace f4m_142662880 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142662880(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142662880

// @f4 0x1426628c0
namespace f4m_1426628c0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426628c0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426628c0

// @f4 0x142662900
namespace f4m_142662900 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142662900(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142662900

// @f4 0x1426629d0
namespace f4m_1426629d0 {
struct TextSpan {
    char* data;
    size_t size;
};

char FUN_14260e980(char value);
void FUN_1425ab850(void* output, const char* bytes, unsigned int count);
size_t FUN_142663010(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void FUN_1426629d0(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + FUN_142663010(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = FUN_14260e980(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        FUN_1425ab850(output, &value, 1);
    }
}
}   // namespace f4m_1426629d0

// @f4 0x142662a80
namespace f4m_142662a80 {
struct TextSpan {
    char* data;
    size_t size;
};

char FUN_14260e980(char value);
void FUN_142665bb0(void* output, const char* bytes, unsigned int count);
size_t FUN_142663190(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void FUN_142662a80(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + FUN_142663190(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = FUN_14260e980(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        FUN_142665bb0(output, &value, 1);
    }
}
}   // namespace f4m_142662a80

// @f4 0x142662b30
namespace f4m_142662b30 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142662ba0(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142662b30(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142662ba0);
}
}   // namespace f4m_142662b30

// @f4 0x142662b70
namespace f4m_142662b70 {
extern void* DAT_1465a34c0;

void FUN_142665420(void* apArg1);

void FUN_142662b70(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_142665420(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_142662b70

// @f4 0x142662ba0
namespace f4m_142662ba0 {
extern void* DAT_1465a34c0;

void FUN_142665420(void* apArg1);

void FUN_142662ba0(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_142665420(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_142662ba0

// @f4 0x142662bd0
namespace f4m_142662bd0 {
extern void FUN_142626b60(void* self, size_t newCap);
extern void FUN_142626cf0(void* self, size_t count);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

    template <class T, class Alloc>
    class vector {
    public:
        T* _Myfirst;
        T* _Mylast;
        T* _Myend;

        void clear() {
            if (_Myfirst != _Mylast) {
                _Mylast = _Myfirst;
            }
        }
        bool empty() const { return _Myfirst == _Mylast; }
        size_t size() const { return static_cast<size_t>(_Mylast - _Myfirst); }
        size_t capacity() const { return static_cast<size_t>(_Myend - _Myfirst); }

        void reserve(size_t count) {
            if (capacity() < count) {
                if (count > static_cast<size_t>(0x1fffffffffffffffULL)) {
                    _Xlength_error("vector<T> too long");
                }
                FUN_142626b60(this, count);
            }
        }

        void push_back(const T& val) {
            if (&val < _Mylast && _Myfirst <= &val) {
                size_t idx = static_cast<size_t>(&val - _Myfirst);
                if (_Mylast == _Myend) {
                    FUN_142626cf0(this, 1);
                }
                new (_Mylast) T(_Myfirst[idx]);
                ++_Mylast;
            } else {
                if (_Mylast == _Myend) {
                    FUN_142626cf0(this, 1);
                }
                new (_Mylast) T(val);
                ++_Mylast;
            }
        }
    };
}

namespace bnet {
    class ElementNode;
    template <class T> class CustomArrayAllocator { void* unk00; };
}

extern int FUN_14269fb20(const bnet::ElementNode* self, const char* path, const bnet::ElementNode** outNode, int expectedType);
struct _142666220_Holder {
    void ReserveAndCopy(size_t newCap);
};

namespace bnet {
    namespace _impl {
        template <class T> class StdAllocator {};

        template <class T, class Alloc>
        class Array {
        public:
            Alloc m_alloc;
            size_t m_size;
            T* m_data;

            size_t Size() const { return m_size; }
            const T* Begin() const { return m_data; }
            const T* End() const { return m_data + m_size; }
        };

        template <class T, size_t N, bool B, class Alloc>
        class FixedVector {
        public:
            std::vector<T, Alloc> m_vec;
            size_t m_size;
            T m_inlineBuf[N];

            void Clear() {
                m_vec.clear();
                m_size = 0;
            }

            size_t Capacity() const {
                return !m_vec.empty() ? m_vec.capacity() : N;
            }

            void Reserve(size_t count) {
                if (count > Capacity()) {
                    m_vec.reserve(count);
                }
            }

            void PushBack(const T& val);
        };

        template <>
        inline void FixedVector<const ElementNode*, 32, true, StdAllocator<const ElementNode*> >::PushBack(const ElementNode* const& val) {
            if (!m_vec.empty()) {
                m_vec.push_back(val);
                m_size = m_vec.size();
            } else {
                size_t newSize = m_size + 1;
                if (newSize > 32) {
                    reinterpret_cast<_142666220_Holder*>(this)->ReserveAndCopy(newSize);
                    m_vec.push_back(val);
                    m_size = m_vec.size();
                } else {
                    new (&m_inlineBuf[newSize - 1]) (const ElementNode*)(val);
                    ++m_size;
                }
            }
        }
    }

    class ElementNode {
    public:
        enum ErrorCode {
            kOk = 0
        };

        uint8_t unk00[0x28];
        _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> > m_children;
        uint8_t unk40[0x08];

        const _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> >& GetChildren() const {
            return m_children;
        }

        template <class VecT>
        ErrorCode GetElementNodeArray(const char* path, VecT& out) const;
    };

    // src: PDB 1.10.155
    template <>
    ElementNode::ErrorCode ElementNode::GetElementNodeArray<_impl::FixedVector<const ElementNode*, 32, true, _impl::StdAllocator<const ElementNode*> > >(
        const char* path,
        _impl::FixedVector<const ElementNode*, 32, true, _impl::StdAllocator<const ElementNode*> >& out) const {
        out.Clear();
        const ElementNode* arrNode;
        ErrorCode err = static_cast<ErrorCode>(FUN_14269fb20(this, path, &arrNode, 2));
        if (err == kOk) {
            const ElementNode* it = arrNode->GetChildren().Begin();
            out.Reserve(arrNode->GetChildren().Size());
            for (; it != arrNode->GetChildren().End(); ++it) {
                out.PushBack(it);
            }
        }
        return err;
    }
}
}   // namespace f4m_142662bd0

// @f4 0x142662da0
namespace f4m_142662da0 {
extern "C" { extern void* (*DAT_1465a34b8)(unsigned int); }
void FUN_142667220(void* apDst, void* apSrc);

struct Wrapper
{
    void* data;
};

struct NodeStorage
{
    NodeStorage() : f0(0), f1(0), f2(0) {}
    ~NodeStorage();

    void* f0;
    void* f1;
    void* f2;
};
struct Node : NodeStorage
{
    Node(void* src) : f3(0) { FUN_142667220(this, src); }
    void* f3;
    char remainder[0x2a0];
};

// src: PC_PDB_2019 0x142662da0
Node* FUN_142662da0(Wrapper* apSource)
{
    void* memory = DAT_1465a34b8(0x2c0);
    return new (memory) Node(apSource->data);
}
}   // namespace f4m_142662da0

// @f4 0x142662e10
namespace f4m_142662e10 {
// The block deallocator used by both owned groups below.
extern "C" __declspec(dllimport) void DAT_1465a34c0(void* block);

// A triple of qwords owned by one allocation group: the block and its two counters.
struct OwnedBlockGroup {
    void* block;
    void* firstCount;
    void* secondCount;
};

// An object holding two independent owned block groups.
struct BlockOwner {
    OwnedBlockGroup firstGroup;
    char separator[0x30];
    OwnedBlockGroup secondGroup;
};

// FUN_142662e10: release both owned block groups of the object.
void FUN_142662e10(BlockOwner* owner) {
    if (owner == nullptr) {
        return;
    }

    if (owner->secondGroup.block != nullptr) {
        DAT_1465a34c0(owner->secondGroup.block);
        owner->secondGroup.block = nullptr;
        owner->secondGroup.firstCount = nullptr;
        owner->secondGroup.secondCount = nullptr;
    }

    if (owner->firstGroup.block != nullptr) {
        DAT_1465a34c0(owner->firstGroup.block);
        owner->firstGroup.block = nullptr;
        owner->firstGroup.firstCount = nullptr;
        owner->firstGroup.secondCount = nullptr;
    }
}
}   // namespace f4m_142662e10

// @f4 0x142662ec0
namespace f4m_142662ec0 {
namespace FUN_142665030
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

FUN_142665030::Entitlement* FUN_142662ec0(void* ptr, const FUN_142665030::Entitlement& value)
{
    return ::new (ptr) FUN_142665030::Entitlement(value);
}
}   // namespace f4m_142662ec0

// @f4 0x142662ef0
namespace f4m_142662ef0 {
struct MovePair_142662ef0 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_142662ef0& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_142662ef0 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_142662ef0 pair;

    void FUN_142662ef0(MovePair_142662ef0* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_142662ef0::FUN_142662ef0(MovePair_142662ef0* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_142662ef0

// @f4 0x142662fb0
namespace f4m_142662fb0 {
namespace bnet {

class BaseTarget_142662fb0 {};
class DerivedSource_142662fb0 : public BaseTarget_142662fb0 {};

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
bnet::UniquePtr<bnet::BaseTarget_142662fb0> FUN_142662fb0(
    bnet::UniquePtr<bnet::DerivedSource_142662fb0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142662fb0*))
{
    bnet::UniquePtr<bnet::DerivedSource_142662fb0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142662fb0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142662fb0>(static_cast<bnet::BaseTarget_142662fb0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142662fb0

// @f4 0x142662fe0
namespace f4m_142662fe0 {
extern const char DAT_1425fbb30[];
void FUN_142662fb0(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_142662fe0(void* self, void* input, const void*, uintptr_t key)
{
    FUN_142662fb0(self, input, DAT_1425fbb30, key, 0);
    return self;
}
}   // namespace f4m_142662fe0
