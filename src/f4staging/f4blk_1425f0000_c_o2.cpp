// src/f4staging/f4blk_1425f0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <algorithm>
#include <atomic>
#include "BSSpinLock.h"

// @f4 0x1425fc020
namespace f4m_1425fc020 {
namespace bnet { namespace _detail {
struct Composite {
    virtual ~Composite();
};
} }

// src: reasoned tail-call wrapper for bnet::_detail::Composite::~Composite
void __cdecl CompositeDestructorThunk(bnet::_detail::Composite* composite)
{
    composite->bnet::_detail::Composite::~Composite();
}
}   // namespace f4m_1425fc020

// @f4 0x1425fc030
namespace f4m_1425fc030 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14304dad0[];
}

void FUN_1425fc030(void* self)
{
    *(void**)self = DAT_14304dad0;
}
}   // namespace f4m_1425fc030

// @f4 0x1425fc040
namespace f4m_1425fc040 {
extern void FUN_1425fc630(void*);
extern void FUN_1425fc150(void*);
extern void FUN_1429372a8(void*,unsigned __int64,int,void(*)(void*));
namespace bnet { class Job; template<class T> class UniquePtr; template<class T> class IProducerConsumerQueue { public: virtual ~IProducerConsumerQueue(){} unsigned __int64 field08; }; }
struct JobStorage { virtual ~JobStorage(); unsigned __int64 field08,field10; };
struct JobCollectionStorage { virtual ~JobCollectionStorage(); unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; unsigned __int64 field80; unsigned __int64 field88; unsigned __int64 field90; unsigned __int64 field98; unsigned __int64 fielda0; unsigned __int64 fielda8; unsigned __int64 fieldb0; unsigned __int64 fieldb8; unsigned __int64 fieldc0; unsigned __int64 fieldc8; unsigned __int64 fieldd0; unsigned __int64 fieldd8; };
struct JobBase_FUN_1425ec3a0 : JobStorage, JobCollectionStorage { virtual ~JobBase_FUN_1425ec3a0(); };
struct QueueEntry { unsigned __int64 field00,field08,field10; };
struct Queue { bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job> > interface; QueueEntry entries[2]; ~Queue(){FUN_1429372a8(entries,sizeof(QueueEntry),2,FUN_1425fc150);} };
// Never final classes, so they have no tables of their own.
struct __declspec(novtable) FlowStorage : JobBase_FUN_1425ec3a0 { virtual ~FlowStorage() {} };
struct __declspec(novtable) ImplStorage : FlowStorage { Queue queue; virtual ~ImplStorage() {} };
struct AsyncOperationStorage { virtual ~AsyncOperationStorage() {} };
struct ObservableStorage : public AsyncOperationStorage {
    unsigned __int64 field08, field10, field18, field20;
    virtual ~ObservableStorage() { FUN_1425fc630(this); }
};
struct CallbackHandle { void* pointer; void(*destroy)(void*); ~CallbackHandle(){if(destroy)destroy(pointer);pointer=0;} };
class FUN_1425fc040 : public ImplStorage, public ObservableStorage { public: CallbackHandle callback; virtual ~FUN_1425fc040(); };
// src: RTTI SuspendFlow destructor and its Job, IJobCollection and operation vtables, 0x1425fc040
FUN_1425fc040::~FUN_1425fc040(){FUN_1425fc630(static_cast<ObservableStorage*>(this));}
}   // namespace f4m_1425fc040

// @f4 0x1425fc110
namespace f4m_1425fc110 {
struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
    long weakCount;
};

struct RefHolder
{
    uint8_t unknown000[8];
    RefCounted* object;
};

void FUN_1425fc110(RefHolder* holder)
{
    RefCounted* object = holder->object;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            object->unknown000();
            if (_InterlockedDecrement(&object->weakCount) == 0)
                object->unknown008();
        }
    }
}
}   // namespace f4m_1425fc110

// @f4 0x1425fc150
namespace f4m_1425fc150 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1425b0d40();

void FUN_1425fc150(void)
{
    FUN_1425b0d40();
    return;
}
}   // namespace f4m_1425fc150

// @f4 0x1425fc160
namespace f4m_1425fc160 {
extern "C" void FUN_1425fc510(void* dst, const char* src, void* ptr);

struct _Base_1425fc160 {
    uint8_t pad00[0x8];
    void* ptr;
};

struct _MoveObj_1425fc160 : _Base_1425fc160 {
    char buf[8];

    _MoveObj_1425fc160* MoveConstruct_1425fc160(_MoveObj_1425fc160* rhs);
};

// Move-constructs by zeroing destination, transferring payload via FUN_1425fc510, and clearing source.
// src: reasoned name
_MoveObj_1425fc160* _MoveObj_1425fc160::MoveConstruct_1425fc160(_MoveObj_1425fc160* rhs) {
    ptr = 0;
    buf[0] = 0;
    FUN_1425fc510(this, rhs->buf, rhs->ptr);
    rhs->ptr = 0;
    rhs->buf[0] = 0;
    return this;
}
}   // namespace f4m_1425fc160

// @f4 0x1425fc1b0
namespace f4m_1425fc1b0 {
extern "C" void FUN_1425fc510(void* dst, const char* src, void* ptr);

struct _Base_1425fc1b0 {
    uint8_t pad00[0x8];
    void* ptr;
};

struct _MoveObj_1425fc1b0 : _Base_1425fc1b0 {
    char buf[8];

    _MoveObj_1425fc1b0* MoveConstruct_1425fc1b0(_MoveObj_1425fc1b0* rhs);
};

// Move-constructs by zeroing destination, transferring payload via FUN_1425fc510, and clearing source.
// src: reasoned name
_MoveObj_1425fc1b0* _MoveObj_1425fc1b0::MoveConstruct_1425fc1b0(_MoveObj_1425fc1b0* rhs) {
    ptr = 0;
    buf[0] = 0;
    FUN_1425fc510(this, rhs->buf, rhs->ptr);
    rhs->ptr = 0;
    rhs->buf[0] = 0;
    return this;
}
}   // namespace f4m_1425fc1b0

// @f4 0x1425fc200
namespace f4m_1425fc200 {
struct Inner {
    uint64_t pad0;
    uint64_t x;
    uint8_t f;
};

struct Src {
    uint32_t a;
    uint32_t b;
};

extern "C" void FUN_1425fc510(void* dst, void* src, uint64_t v);

struct Thing {
    uint32_t a;
    uint32_t b;
};

static inline void MoveInner(Inner* dst, Inner* s)
{
    dst->x = 0;
    dst->f = 0;
    FUN_1425fc510(dst, (uint8_t*)s + 0x10, s->x);
    s->x = 0;
    s->f = 0;
}

Thing* FUN_1425fc200(Thing* self, Src* src)
{
    self->a = src->a;
    self->b = src->b;
    MoveInner((Inner*)((uint8_t*)self + 8), (Inner*)((uint8_t*)src + 8));
    MoveInner((Inner*)((uint8_t*)self + 0x218), (Inner*)((uint8_t*)src + 0x218));
    return self;
}
}   // namespace f4m_1425fc200

// @f4 0x1425fc320
namespace f4m_1425fc320 {
namespace bnet {
class Job;
template<class T> class UniquePtr;
template<class T> class IProducerConsumerQueue {
public:
    virtual ~IProducerConsumerQueue() {}
};
}
namespace FUN_1425fc150 {
struct QueueBuffer { char storage[24]; ~QueueBuffer(); };
}
struct JobQueue : bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job> > {
    uintptr_t activeBuffer;
    FUN_1425fc150::QueueBuffer buffers[2];
};
namespace FUN_1425ec3a0 {
class WorkerBase {
    char threadState[0xe0];
public:
    ~WorkerBase();
};
}
void FreeDefaultAlignedAllocation(void*);
// the worker with nothing of its own to destroy
struct WorkerThread : FUN_1425ec3a0::WorkerBase {
    ~WorkerThread() {}
};

struct JobWorker : WorkerThread {
    JobQueue queue;
    JobWorker* FUN_1425fc320(unsigned flags);
};
JobWorker* JobWorker::FUN_1425fc320(unsigned flags) {
    this->~JobWorker();
    if (flags & 1)
        FreeDefaultAlignedAllocation(this);
    return this;
}
}   // namespace f4m_1425fc320

// @f4 0x1425fc3a0
namespace f4m_1425fc3a0 {
extern void FUN_1425fc630(void*);
extern void FreeDefaultAlignedAllocation(void*);
struct AsyncOperationStorage { virtual ~AsyncOperationStorage() {} };
struct ObservableStorage : public AsyncOperationStorage {
    unsigned __int64 field08, field10, field18, field20;
    virtual ~ObservableStorage() { FUN_1425fc630(this); }
};
// src: RTTI Observable<AsyncOperation,BNetError> deleting destructor, 0x1425fc3a0
void* FUN_1425fc3a0(ObservableStorage* object,unsigned int flags) { object->ObservableStorage::~ObservableStorage(); if(flags&1) FreeDefaultAlignedAllocation(object); return object; }
}   // namespace f4m_1425fc3a0

// @f4 0x1425fc400
namespace f4m_1425fc400 {
namespace bnet {
class Job;
template<class T> class UniquePtr;
template<class T> class IProducerConsumerQueue {
public:
    virtual ~IProducerConsumerQueue() {}
};
}
namespace FUN_1425fc150 {
struct QueueBuffer { char storage[24]; ~QueueBuffer(); };
}
struct JobQueue : bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job> > {
    uintptr_t activeBuffer;
    FUN_1425fc150::QueueBuffer buffers[2];
};
namespace FUN_1425ec3a0 {
class WorkerBase {
    char threadState[0xe0];
public:
    ~WorkerBase();
};
}
void FreeDefaultAlignedAllocation(void*);
// the worker with nothing of its own to destroy
struct WorkerThread : FUN_1425ec3a0::WorkerBase {
    ~WorkerThread() {}
};

struct JobWorker : WorkerThread {
    JobQueue queue;
    JobWorker* FUN_1425fc400(unsigned flags);
};
JobWorker* JobWorker::FUN_1425fc400(unsigned flags) {
    this->~JobWorker();
    if (flags & 1)
        FreeDefaultAlignedAllocation(this);
    return this;
}
}   // namespace f4m_1425fc400

// @f4 0x1425fc480
namespace f4m_1425fc480 {
void FUN_1425ec3a0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1425fc480(void* apArg1, int apArg2)
{
    FUN_1425ec3a0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1425fc480

// @f4 0x1425fc4b0
namespace f4m_1425fc4b0 {
struct DispatchReleaser1425fc4b0 { const void* dispatch; };
extern const char DAT_14304dad0[];
void FUN_140003110(DispatchReleaser1425fc4b0* self);

DispatchReleaser1425fc4b0* FUN_1425fc4b0(DispatchReleaser1425fc4b0* self, uint32_t flags)
{
    self->dispatch = DAT_14304dad0;
    if ((flags & 1) != 0) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1425fc4b0

// @f4 0x1425fc4e0
namespace f4m_1425fc4e0 {
void FUN_1425fc040(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1425fc4e0(void* apArg1, int apArg2)
{
    FUN_1425fc040(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1425fc4e0

// @f4 0x1425fc510
namespace f4m_1425fc510 {
// src: PC_PDB_2019 0x1425fc510 -- bnet::FixedString append
// (name inferred from the "Appending FixedString with nullptr" literal)

extern "C" {
    extern void* const DAT_1465a22c8;
    extern int DAT_1438b09d4;
    extern int DAT_1438b09d8;
    extern char const DAT_1430383c0[];
}

namespace bnet {

class BdkMemoryLogT;

enum LoggerSeverity {
    LoggerSeverity_Info = 0,
    LoggerSeverity_Warning = 4,
};

class Logger {
public:
    template <class T>
    static void Log(LoggerSeverity severity, char const* format, ...);
};

} // namespace bnet

struct FixedString_1425fc510 {
    uint64_t m_pad00;
    size_t   m_length;
    char     m_data[0x200];
};

void FUN_1425fc510(FixedString_1425fc510* self, char const* source, size_t count)
{
    if (source) {
        if (!count)
            return;

        size_t room = 0x1ff - self->m_length;
        size_t n = std::min(room, count);
        memcpy(self->m_data + self->m_length, source, n);
        self->m_length += n;
        self->m_data[self->m_length] = 0;
    } else {
        if (!count)
            return;
        if (DAT_1465a22c8 && (int)DAT_1438b09d4 <= 4 && (int)DAT_1438b09d8 >= 0)
            bnet::Logger::Log<bnet::BdkMemoryLogT>(
                bnet::LoggerSeverity_Warning, DAT_1430383c0,
                "Appending FixedString with nullptr");
    }
}
}   // namespace f4m_1425fc510

// @f4 0x1425fc610
namespace f4m_1425fc610 {
// A polymorphic object whose fifth virtual function takes one 64-bit argument.
struct VirtualTarget {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(uint64_t arg);
};

// FUN_1425fc610: forwards to the object that contains this sub-object, 0x120 bytes before it.  src: reasoned name (placeholder kept)
void FUN_1425fc610(char* self)
{
    VirtualTarget* owner = (VirtualTarget*)(self - 0x120);
    owner->unk20(0x3000000000008ULL);
}
}   // namespace f4m_1425fc610

// @f4 0x1425fc630
namespace f4m_1425fc630 {
extern void (*DAT_1465a34c0)(void*);

void FUN_1425ddfd0(void* lock);
void FUN_1425ddfe0(void* lock);

struct Shared_1425fc630
{
    virtual void Destroy(int flags);
    int refCount;               // 0x08
    uint8_t pad0c[4];
    uint8_t lock[8];            // 0x10
};

struct Node_1425fc630
{
    void* next;                 // 0x00
    void* value;                // 0x08
    Shared_1425fc630* guard;    // 0x10
};

struct Obj_1425fc630
{
    uint8_t pad00[0x10];
    Node_1425fc630* node;       // 0x10
    Shared_1425fc630* shared;   // 0x18
    void* value;                // 0x20

    void FUN_1425fc630();
};

struct Lock_1425fc630
{
    Shared_1425fc630* s;
    explicit Lock_1425fc630(Shared_1425fc630* p) : s(p) { FUN_1425ddfd0(s->lock); }
    ~Lock_1425fc630() { FUN_1425ddfe0(s->lock); }
};

void Obj_1425fc630::FUN_1425fc630()
{
    if (shared)
    {
        {
            Lock_1425fc630 outer(shared);
            Node_1425fc630* n = node;
            if (n)
            {
                Shared_1425fc630* g = n->guard;
                if (g)
                    FUN_1425ddfd0(g->lock);
                n->value = value;
                n->next = 0;
                if (g)
                    FUN_1425ddfe0(g->lock);
            }
        }
        Shared_1425fc630* r = shared;
        if (_InterlockedDecrement((long*)&r->refCount) <= 0 && r)
        {
            r->Destroy(0);
            DAT_1465a34c0(r);
        }
        shared = 0;
    }
}
}   // namespace f4m_1425fc630

// @f4 0x1425fc6f0
namespace f4m_1425fc6f0 {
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

bool FUN_1425fc6f0(TargetObject* self) {
    if (FUN_1425ecc30(self)) {
        if (self->unk_field_148 == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1425fc6f0

// @f4 0x1425fc720
namespace f4m_1425fc720 {
namespace bnet {
namespace ta { struct NonThreadSafe; struct ErrorPropagation; }

class Job {
public:
    virtual ~Job();
    virtual void UnknownVirtual08();
    virtual void Tick();
    virtual void UnknownVirtual18();
    virtual void SetError(uint64_t error); // inferred from error propagation
    virtual bool IsFinished(); // inferred
    std::atomic<uint64_t> error;
    std::atomic<uint32_t> started;
    std::atomic<uint32_t> errorReported;
};

class IJobCollection {
public:
    virtual void UnknownVirtual00();
};

template<class T> struct UniquePtr {
    T* ptr;
    void (*deleter)(T*);
};

template<class T, size_t N> struct SmallVector { // inferred
    T* first;
    T* last;
    T* limit;
    size_t count;
    T local[N]; // ten jobs fit inline before the vector allocates

    T* begin() { return first != last ? first : local; }
    T* end() { return first != last ? first + count : local + count; }
};

namespace _detail {
class Composite : public Job, public IJobCollection {
public:
    virtual void CollectFinished(); // inferred
    SmallVector<UniquePtr<Job>, 10> jobs;
};
}

template<class ThreadPolicy, class ErrorPolicy> class Sequence;
template<> class Sequence<ta::NonThreadSafe, ta::ErrorPropagation> : public _detail::Composite {
public:
    void Tick();
};
}

typedef bnet::Sequence<bnet::ta::NonThreadSafe, bnet::ta::ErrorPropagation> SequenceType;
void FUN_1425ecc80(bnet::_detail::Composite*); // Composite's own Tick (its vtable slot 2)
bool FUN_142642890(bnet::Job*);

// src: reasoned 0x1425fc720, advances the first job in the sequence
void SequenceType::Tick()
{
    FUN_1425ecc80(this);
    if (jobs.begin() != jobs.end()) {
        Job* job = jobs.begin()->ptr;
        FUN_142642890(job);
        if (job->error.load())
            SetError(job->error.load());
    }
    CollectFinished();
}
}   // namespace f4m_1425fc720

// @f4 0x1425fc7e0
namespace f4m_1425fc7e0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace bnet {

struct LogoutResult {
    virtual void VFunc0();
    virtual void Release();
    virtual void VFunc2();
    virtual uint64_t GetResult();

    uint64_t pad08;
    uint64_t pad10;
    uint64_t m_status;
};

struct LogoutGuard {
    LogoutResult* m_ptr;
    void (*m_dtor)(LogoutResult*);

    ~LogoutGuard() {
        if (m_dtor) {
            m_dtor(m_ptr);
        }
    }
};

struct LogoutHandler {
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void OnComplete(const LogoutGuard& guard);
};

extern "C" void FUN_1425fc720(void* self);
LogoutGuard FUN_1425fbba0(LogoutResult** ppResult);

class LogoutFlow {
public:
    virtual ~LogoutFlow();
    virtual void VFunc1();
    virtual void Update_1425fc7e0();

    __forceinline void Dispatch(const LogoutGuard& guard) {
        if (m_handler != nullptr) {
            m_handler->OnComplete(guard);
        } else {
            guard.m_ptr->Release();
        }
    }

    std::atomic<uint64_t> m_state;
    uint8_t pad10[0x130];
    uint64_t m_result;
    LogoutResult* m_logoutResult;
    uint64_t pad150;
    LogoutHandler* m_handler;
    uint64_t pad160;
    std::atomic<uint32_t> m_completed;
};

// src: reasoned name 0x142614f10
void LogoutFlow::Update_1425fc7e0() {
    FUN_1425fc720(this);
    if (m_completed.load() == 0 && m_logoutResult != nullptr) {
        if (m_state.load() == 0x3000000000008ULL) {
            m_logoutResult->m_status = 0x3000000000008ULL;
        }
        m_result = m_logoutResult->GetResult();
        Dispatch(FUN_1425fbba0(&m_logoutResult));
    }
}

} // namespace bnet
}   // namespace f4m_1425fc7e0

// @f4 0x1425fc900
namespace f4m_1425fc900 {
struct Slot_1425fc900 {
    char bytes[0x18];
};

struct Queue_1425fc900 {
    void* vtable;
    int current;
    int unusedC;
    Slot_1425fc900 slots[1];
};

void FUN_1425fc920(Slot_1425fc900* slot, void* argument);

// Hands the queue's current slot (0x18-byte slots from +0x10, index at +0x8) and the argument to FUN_1425fc920.
void FUN_1425fc900(Queue_1425fc900* queue, void* argument)
{
    FUN_1425fc920(&queue->slots[queue->current], argument);
}
}   // namespace f4m_1425fc900

// @f4 0x1425fc920
namespace f4m_1425fc920 {
extern "C" void FUN_1425ecf50(void* self, int32_t flag);

struct Container_1425ed3c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_1425fc920(Container_1425ed3c0* self, uint64_t param)
{
    uint64_t end = self->unk08;
    uint64_t ptr;

    if (param < end && self->unk00 <= param) {
        ptr = param - self->unk00;
        if (end == self->unk10) {
            FUN_1425ecf50(self, 1);
        }
        ptr = (ptr & 0xFFFFFFFFFFFFFFF0ULL) + self->unk00;
    } else {
        if (end == self->unk10) {
            FUN_1425ecf50(self, 1);
        }
        ptr = param;
    }

    uint64_t dst = self->unk08;
    if (dst != 0) {
        *(uint64_t*)dst = *(uint64_t*)ptr;
        *(uint64_t*)(dst + 8) = *(uint64_t*)(ptr + 8);
        *(uint64_t*)ptr = 0;
        *(uint64_t*)(ptr + 8) = 0;
    }
    self->unk08 += 0x10;
}
}   // namespace f4m_1425fc920

// @f4 0x1425fc9b0
namespace f4m_1425fc9b0 {
struct EmptyTag {};

extern void FUN_1425fc920(uint64_t, uint64_t);

void FUN_1425fc9b0(int64_t argument1, uint64_t job, EmptyTag tag)
{
  int64_t index = (int64_t)*(int *)(argument1 + 8);
  char *element = (char *)argument1 + index * 0x18;
  FUN_1425fc920((uint64_t)(element + 0x10), job);
}
}   // namespace f4m_1425fc9b0

// @f4 0x1425fc9e0
namespace f4m_1425fc9e0 {
struct FUN_1425fc9e0_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t FUN_1425fc9e0(FUN_1425fc9e0_Context* self) {
    int32_t val = self->field_08;
    uint64_t rax = static_cast<uint64_t>(val ^ 1);
    
    
    rax = rax * 3;
    
    
    rax += 2;
    
    
    
    uint64_t result = reinterpret_cast<uintptr_t>(self) + (rax << 3);
    
    return result;
}
}   // namespace f4m_1425fc9e0

// @f4 0x1425fca00
namespace f4m_1425fca00 {
struct FUN_1425fc9e0_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t FUN_1425fca00(FUN_1425fc9e0_Context* self) {
    int32_t val = self->field_08;
    uint64_t rax = static_cast<uint64_t>(val ^ 1);
    
    
    rax = rax * 3;
    
    
    rax += 2;
    
    
    
    uint64_t result = reinterpret_cast<uintptr_t>(self) + (rax << 3);
    
    return result;
}
}   // namespace f4m_1425fca00

// @f4 0x1425fca20
namespace f4m_1425fca20 {
struct FUN_1425fc9e0_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t FUN_1425fca20(FUN_1425fc9e0_Context* self) {
    int32_t val = self->field_08;
    uint64_t rax = static_cast<uint64_t>(val ^ 1);
    
    
    rax = rax * 3;
    
    
    rax += 2;
    
    
    
    uint64_t result = reinterpret_cast<uintptr_t>(self) + (rax << 3);
    
    return result;
}
}   // namespace f4m_1425fca20

// @f4 0x1425fca40
namespace f4m_1425fca40 {
struct FUN_1425fc9e0_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t FUN_1425fca40(FUN_1425fc9e0_Context* self) {
    int32_t val = self->field_08;
    uint64_t rax = static_cast<uint64_t>(val ^ 1);
    
    
    rax = rax * 3;
    
    
    rax += 2;
    
    
    
    uint64_t result = reinterpret_cast<uintptr_t>(self) + (rax << 3);
    
    return result;
}
}   // namespace f4m_1425fca40

// @f4 0x1425fca60
namespace f4m_1425fca60 {
struct Object {
    uint8_t pad0[0x8];
    int64_t value;
};

int64_t FUN_1425fca60(Object* obj)
{
    return _InterlockedOr64(&obj->value, 0);
}
}   // namespace f4m_1425fca60

// @f4 0x1425fca80
namespace f4m_1425fca80 {
struct FUN_1425fca80_Entry
{
    uint8_t data[0x18];
};

// Reasoned: the current entry (index at 0x08, 24-byte entries from 0x10).
struct FUN_1425fca80_List
{
    FUN_1425fca80_Entry* FUN_1425fca80();

    uint64_t            unk00;
    int32_t             current; // 0x08
    uint32_t            unk0C;
    FUN_1425fca80_Entry entries[1]; // 0x10
};

FUN_1425fca80_Entry* FUN_1425fca80_List::FUN_1425fca80()
{
    return &entries[current];
}
}   // namespace f4m_1425fca80

// @f4 0x1425fcaa0
namespace f4m_1425fcaa0 {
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

extern "C" float FUN_1425fcaa0(TargetStruct* self)
{
    float val = self->unk40;
    float threshold = DAT_142c5bf74;

    if (val > threshold)
    {
        return DAT_142c48d60;
    }

    return val;
}
}   // namespace f4m_1425fcaa0

// @f4 0x1425fcac0
namespace f4m_1425fcac0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1425fcac0(Obj* self) { return (Obj*)((char*)self + 0xe0); }
}   // namespace f4m_1425fcac0

// @f4 0x1425fcad0
namespace f4m_1425fcad0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1425fcad0(Obj* self) { return (Obj*)((char*)self + 0xe0); }
}   // namespace f4m_1425fcad0

// @f4 0x1425fcae0
namespace f4m_1425fcae0 {
// The lock at +0x188 of the owner; locked and unlocked out of line.
struct OwnerLock {
    uint32_t uiState;
};

void FUN_142649b00(OwnerLock* apLock);   // lock
void FUN_142649b60(OwnerLock* apLock);   // unlock

template <class T>
struct OwnerLockPolicy {
    static void Lock(T& arLock) { FUN_142649b00(&arLock); }
    static void Unlock(T& arLock) { FUN_142649b60(&arLock); }
};

// bnet::UserLock, named after its destructor.
class FUN_1425fc110 {
public:
    ~FUN_1425fc110();

    void* pData;
};

typedef FUN_1425fc110 UserLock;

class Source {
public:
    UserLock FUN_14264c040();   // builds the value into the caller's slot

    char pad00[0x10];
};

namespace bnet {
class UserProcessor {
public:
    UserLock GetUser();

    char pad000[0x178];
    Source kSource;      // 0x178
    OwnerLock kLock;     // 0x188
};
}

// src: PDB 1.10.155 0x1425fcae0
UserLock bnet::UserProcessor::GetUser()
{
    BSAutoLock<OwnerLock, OwnerLockPolicy> lock(&kLock);
    return kSource.FUN_14264c040();
}
}   // namespace f4m_1425fcae0

// @f4 0x1425fcb90
namespace f4m_1425fcb90 {
// Answers whether both of the queue's lists are empty (+0x10 equals +0x18 and +0x28 equals +0x30).
bool FUN_1425fcb90(const char* queue)
{
    const void* const* fields = reinterpret_cast<const void* const*>(queue);
    if (fields[2] == fields[3] && fields[5] == fields[6]) {
        return true;
    }
    return false;
}
}   // namespace f4m_1425fcb90

// @f4 0x1425fcbb0
namespace f4m_1425fcbb0 {
struct Object_1425fcbb0
{
    bool FUN_1425fcbb0() const;

    void* first; // 0x00
    void* last; // 0x08
};

// Whether the range is empty.
bool Object_1425fcbb0::FUN_1425fcbb0() const
{
    return first == last;
}
}   // namespace f4m_1425fcbb0

// @f4 0x1425fcbc0
namespace f4m_1425fcbc0 {
// Reasoned: atomically reads the flag (0x1a5cc) and returns whether it is set.
struct FUN_1425fcbc0_Object
{
    bool FUN_1425fcbc0();

    uint8_t       unk00[0x1a5cc];
    volatile long flag; // 0x1a5cc
};

bool FUN_1425fcbc0_Object::FUN_1425fcbc0()
{
    return _InterlockedOr(&flag, 0) != 0;
}
}   // namespace f4m_1425fcbc0

// @f4 0x1425fcbf0
namespace f4m_1425fcbf0 {
// Always false (a trivial override).
bool FUN_1425fcbf0()
{
    return false;
}
}   // namespace f4m_1425fcbf0

// @f4 0x1425fcc00
namespace f4m_1425fcc00 {
class NiObject {
public:
    bool IsValid();

    void* vtable;
};

bool NiObject::IsValid()
{
    return vtable != 0;
}
}   // namespace f4m_1425fcc00

// @f4 0x1425fcc10
namespace f4m_1425fcc10 {
// src: PDB 1.10.155
// bnet::ta::Sequence<bnet::ta::NonThreadSafe, bnet::ta::ErrorPropagation>::OnError(Job*, ErrorPropagation)
//
// Reads the job's 64-bit state word twice under a full barrier: the first read decides whether the
// error has to be reported at all, the second hands the observed value to the sequence's error handler.
// Reproducing the two hand-written barrier loops (an interlocked OR with an empty mask) is what keeps
// the compare-exchange shape and the handler call's vtable slot.

namespace bnet
{
namespace ta
{

struct NonThreadSafe { };
struct ErrorPropagation { };

class Job
{
public:
    long long pad0;
    volatile __int64 state;     // 0x08
};

class Sequence
{
public:
    virtual void OnJobStarted();
    virtual void OnJobFinished();
    virtual void OnJobCancelled();
    virtual void OnJobSucceeded();
    virtual void OnErrorReported(__int64 state);
};

} // namespace ta
} // namespace bnet

void FUN_1425fcc10(bnet::ta::Sequence* self, bnet::ta::Job* job, bnet::ta::ErrorPropagation propagation)
{
    const __int64 state = _InterlockedOr64(&job->state, 0);
    if (state != 0)
    {
        const __int64 flags = _InterlockedOr64(&job->state, 0);
        self->OnErrorReported(flags);
    }
}
}   // namespace f4m_1425fcc10

// @f4 0x1425fcc60
namespace f4m_1425fcc60 {
extern "C" void FUN_1425ddfd0(void* self);
extern "C" void FUN_1425ddfe0(void* self);

struct Cls_1425fcc60 {
    void* unk00;
    void* unk08;
};

extern "C" void FUN_1425fcc60(Cls_1425fcc60* self, void** src)
{
    void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (rbx != nullptr) {
        FUN_1425ddfd0(reinterpret_cast<uint8_t*>(rbx) + 0x10);
    }
    void* rax = *src;
    self->unk00 = nullptr;
    self->unk08 = rax;
    if (rbx != nullptr) {
        FUN_1425ddfe0(reinterpret_cast<uint8_t*>(rbx) + 0x10);
    }
}
}   // namespace f4m_1425fcc60

// @f4 0x1425fcef0
namespace f4m_1425fcef0 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
	unsigned __int64 u28;
	unsigned __int64 u30;
};



unsigned __int64 FUN_1425fcef0(Object* apThis)
{

	return ((__int64)(apThis->u30 - apThis->u28) >> 4) + ((__int64)(apThis->u18 - apThis->u10) >> 4);
}
}   // namespace f4m_1425fcef0

// @f4 0x1425fcf10
namespace f4m_1425fcf10 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};



unsigned __int64 FUN_1425fcf10(Object* apThis)
{

	return (__int64)(apThis->u8 - apThis->u0) >> 4;
}
}   // namespace f4m_1425fcf10

// @f4 0x1425fcf20
namespace f4m_1425fcf20 {
void FUN_1425fc630();

void FUN_1425fcf20(void)
{
    FUN_1425fc630();
    return;
}
}   // namespace f4m_1425fcf20

// @f4 0x1425fcf30
namespace f4m_1425fcf30 {
struct Entry10
{
	void* pA;
	void* pB;
};

Entry10* FUN_1425fcf30(Entry10* apThis, __int64 aiIndex)
{
	return &apThis[aiIndex + 2];
}
}   // namespace f4m_1425fcf30

// @f4 0x1425fcf40
namespace f4m_1425fcf40 {
extern "C" {
    struct VTable_1425fcf40 {
        void* unk_0x00;
        void* unk_0x08;
        void (*func_0x10)(void*);
    };
}

void FUN_1425fcf40(void* self) {
    VTable_1425fcf40* vtable = *(VTable_1425fcf40**)self;
    vtable->func_0x10(self);
    int32_t* field_ptr = (int32_t*)((uint8_t*)self + 8);
    *field_ptr ^= 1;
}
}   // namespace f4m_1425fcf40

// @f4 0x1425fcf60
namespace f4m_1425fcf60 {
extern "C" {
    struct VTable_1425fcf40 {
        void* unk_0x00;
        void* unk_0x08;
        void (*func_0x10)(void*);
    };
}

void FUN_1425fcf60(void* self) {
    VTable_1425fcf40* vtable = *(VTable_1425fcf40**)self;
    vtable->func_0x10(self);
    int32_t* field_ptr = (int32_t*)((uint8_t*)self + 8);
    *field_ptr ^= 1;
}
}   // namespace f4m_1425fcf60

// @f4 0x1425fcf80
namespace f4m_1425fcf80 {
extern "C" __declspec(dllimport) long long __cdecl _Xtime_get_ticks();

// Stamps the object's time (+0x1628) with the current tick count.
void FUN_1425fcf80(char* object)
{
    *reinterpret_cast<long long*>(object + 0x1628) = _Xtime_get_ticks();
}
}   // namespace f4m_1425fcf80
