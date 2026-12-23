// src/f4staging/f4blk_1425b0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <assert.h>
#include <intrin.h>
#include <type_traits>

// @f4 0x1425b0050
namespace f4m_1425b0050 {
typedef void* (*AllocateCallback)(size_t);
typedef void (*FreeCallback)(void*);
typedef void (*ReleaseCallback)(void*);

struct AllocatorCallbacks
{
    AllocateCallback allocate;
    FreeCallback free;
};

struct StartupOptions
{
    AllocatorCallbacks allocator;
    char reserved[8];
    void* serviceContext;
    int serviceFlags;
    void* platformContext;
};

struct CallbackOwner
{
    void* context;
    ReleaseCallback release;

    // Release callbacks must return without propagating exceptions.
    __declspec(nothrow) ~CallbackOwner()
    {
        if (release)
            release(context);
    }

    void Reset()
    {
        if (release)
            release(context);
        context = 0;
    }

    void Replace(CallbackOwner&& incoming)
    {
        ReleaseCallback previousRelease = release;
        release = incoming.release;
        incoming.release = previousRelease;

        void* previousContext = context;
        context = incoming.context;
        incoming.context = previousContext;

        incoming.Reset();
    }
};

struct CallbackFactory
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual CallbackOwner Create();
};

extern bool DAT_1465a31e8;
extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern bool DAT_1465a34b0;
extern AllocatorCallbacks DAT_1465a34b8;
extern CallbackOwner DAT_1465a31f0;
extern const wchar_t DAT_1430430f0[];
extern const wchar_t DAT_1430430d0[];
extern char DAT_14257a1b0[];
extern char DAT_14257ab30[];
extern char DAT_1425b07c0[];

struct Session_FUN_1425f9730
{
    Session_FUN_1425f9730(void* title, int environment, void* platform,
        const StartupOptions* options, void* dispatcher, CallbackOwner* logger,
        CallbackOwner* callbacks);

    static void* operator new(size_t, void* memory) throw()
    {
        return memory;
    }


    char state[0x1c820];
};

extern Session_FUN_1425f9730* DAT_1466a3978;

bool FUN_1425ae510(const StartupOptions* options);
void FUN_14259b530(void* platformContext);
void FUN_1425a7e90(AllocatorCallbacks* destination, const AllocatorCallbacks* source);
void FUN_1425ea5f0();
void FUN_1425fba10(const void* const* callbacks, const int* count, void* handler);
void FUN_1425fbb00();
struct CallbackSlot
{
    void* context;
    ReleaseCallback release;
};
CallbackOwner* FUN_1425af5e0(CallbackSlot* storage, CallbackFactory* factory);

__forceinline int InstallAllocator(const AllocatorCallbacks& allocator)
{
    if (DAT_1465a34b0)
        return 1;
    FUN_1425a7e90(&DAT_1465a34b8, &allocator);
    DAT_1465a34b0 = true;
    return 0;
}

int FUN_1425b0050(void* title, int environment, void* platform,
    CallbackFactory* callbackFactory, CallbackFactory* loggerFactory,
    const StartupOptions* options, void* dispatcher)
{
    if (DAT_1465a31e8)
        return 1;

    if (!FUN_1425ae510(options))
        return 2;

    DAT_1465a31e8 = true;
    const int serviceFlags = options->serviceFlags;
    DAT_1465a22c8 = options->serviceContext;
    DAT_1438b09d4 = serviceFlags;
    FUN_14259b530(options->platformContext);

    if (options->allocator.allocate && options->allocator.free)
    {
        const bool installed = InstallAllocator(options->allocator) == 0;
        if (!installed)
            _wassert(DAT_1430430f0, DAT_1430430d0, 110);
    }

    FUN_1425ea5f0();
    {
        const void* callbacks[] = { DAT_14257a1b0, DAT_14257ab30 };
        int count = 8;
        FUN_1425fba10(callbacks, &count, DAT_1425b07c0);
    }
    FUN_1425fbb00();

    DAT_1465a31f0.Replace(callbackFactory->Create());

    CallbackSlot logger;
    CallbackOwner* activeLogger = FUN_1425af5e0(&logger, loggerFactory);
    Session_FUN_1425f9730* session = new (DAT_1465a34b8.allocate(sizeof(Session_FUN_1425f9730)))
        Session_FUN_1425f9730(title, environment, platform, options,
            dispatcher, activeLogger, &DAT_1465a31f0);
    DAT_1466a3978 = session;
    if (logger.release)
        logger.release(logger.context);
    return 0;
}
}   // namespace f4m_1425b0050

// @f4 0x1425b0280
namespace f4m_1425b0280 {
extern void* DAT_1438b0ae0;

void* FUN_1425b0280()
{
    return DAT_1438b0ae0;
}
}   // namespace f4m_1425b0280

// @f4 0x1425b0290
namespace f4m_1425b0290 {
// Global pointer-sized value read by the getter.
extern void* DAT_14304e3c0;

// Returns the global value.
void* FUN_1425b0290()
{
    return DAT_14304e3c0;
}
}   // namespace f4m_1425b0290

// @f4 0x1425b02a0
namespace f4m_1425b02a0 {
struct Manager_1425b02a0
{
    uint8_t       unk00[0x1b120];
    volatile long state; // 0x1b120
};

extern Manager_1425b02a0* DAT_1466a3978;

// Reads the manager's state atomically; 15 when there is no manager.
long FUN_1425b02a0()
{
    if (DAT_1466a3978)
    {
        return _InterlockedOr(&DAT_1466a3978->state, 0);
    }
    return 15;
}
}   // namespace f4m_1425b02a0

// @f4 0x1425b02e0
namespace f4m_1425b02e0 {
struct Object {
    uint8_t pad0[0x1b120];
    long value;
};

long FUN_1425b02e0(Object* obj)
{
    return _InterlockedOr(&obj->value, 0);
}
}   // namespace f4m_1425b02e0

// @f4 0x1425b0300
namespace f4m_1425b0300 {
// A block whose third pointer slot sits at offset 0x18.
struct OwnedBlockC {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Returns the block's pointer field at 0x18.
void* FUN_1425b0300(OwnedBlockC* self)
{
    return self->unk18;
}
}   // namespace f4m_1425b0300

// @f4 0x1425b0310
namespace f4m_1425b0310 {
struct Record_1425b0310
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
};
int FUN_1425b0310(const Record_1425b0310* record)
{
    return record->unk20;
}
}   // namespace f4m_1425b0310

// @f4 0x1425b0320
namespace f4m_1425b0320 {
void* FUN_1425b0320(void* value)
{
    return value;
}
}   // namespace f4m_1425b0320

// @f4 0x1425b0330
namespace f4m_1425b0330 {
// src: REASONED writes the address of the selected field and returns the output pointer.
const uint8_t** WriteFieldAddressAt3B0ToOutput0(const uint8_t* fields, const uint8_t** output) {
    output[0] = fields + 944;
    return output;
}
}   // namespace f4m_1425b0330

// @f4 0x1425b0340
namespace f4m_1425b0340 {
void FUN_1425b0050(const uint8_t* first, const uint8_t* second, const uint8_t* third,
                   const uint8_t* fourth, const uint8_t* fifth, const uint8_t* sixth,
                   uint8_t* result);

struct Result {
    uint8_t value;
};

void FUN_1425b0340(const uint8_t* first, const uint8_t* second, const uint8_t* third,
                   const uint8_t* fourth, const uint8_t* fifth, const uint8_t* sixth)
{
    Result result = {};
    FUN_1425b0050(first, second, third, fourth, fifth, sixth, &result.value);
}
}   // namespace f4m_1425b0340

// @f4 0x1425b0390
namespace f4m_1425b0390 {
void FUN_1425b0050(const uint8_t* first, const uint8_t* second, const uint8_t* third,
                   const uint8_t* fourth, const uint8_t* fifth, const uint8_t* sixth,
                   uint8_t* result);

struct Result {
    uint8_t value;
};

void FUN_1425b0390(const uint8_t* first, const uint8_t* second, const uint8_t* third,
                   const uint8_t* fourth, const uint8_t* fifth, const uint8_t* sixth)
{
    Result result = {};
    FUN_1425b0050(first, second, third, fourth, fifth, sixth, &result.value);
}
}   // namespace f4m_1425b0390

// @f4 0x1425b06f0
namespace f4m_1425b06f0 {
extern unsigned char DAT_1465a34b0;
extern unsigned char DAT_1465a34b8[];
void FUN_1425a7e90(void*, void*);

int FUN_1425b06f0(void* apArg1)
{
    if (DAT_1465a34b0 != 0)
    {
        return 1;
    }
    FUN_1425a7e90(DAT_1465a34b8, apArg1);
    DAT_1465a34b0 = 1;
    return 0;
}
}   // namespace f4m_1425b06f0

// @f4 0x1425b0730
namespace f4m_1425b0730 {
extern "C" void FUN_1425fba10(void* a, void* b, void* c);
extern "C" void* DAT_14257a1b0;
extern "C" void* DAT_14257ab30;
extern "C" void* DAT_1425b07c0;

extern "C" void FUN_1425b0730()
{
    struct {
        void* p0;
        void* p8;
    } local;
    uint32_t count;
    local.p0 = &DAT_14257a1b0;
    local.p8 = &DAT_14257ab30;
    count = 8;
    FUN_1425fba10(&local, &count, &DAT_1425b07c0);
}
}   // namespace f4m_1425b0730

// @f4 0x1425b07c0
namespace f4m_1425b07c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1425b07c0()
{
}
}   // namespace f4m_1425b07c0

// @f4 0x1425b07d0
namespace f4m_1425b07d0 {
class EmptyTerminationCB_1425b07d0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142579190
{
public:
    ~FUN_142579190();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class EmptyTerminationCB_1425b07d0Ptr
{
public:
    ~EmptyTerminationCB_1425b07d0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    EmptyTerminationCB_1425b07d0* m_ptr;
    void (*m_deleter)(EmptyTerminationCB_1425b07d0*);
};

EmptyTerminationCB_1425b07d0Ptr FUN_1425aec80(EmptyTerminationCB_1425b07d0& source);
FUN_142579190 FUN_1425af1b0(EmptyTerminationCB_1425b07d0Ptr&& source);

// bnet::EmptyTerminationCB, the instance whose MakePtr is at 0x1425b07d0.
class EmptyTerminationCB_1425b07d0
{
public:
    virtual FUN_142579190 MakePtr();
};

// src: PDB 1.10.155 0x1425b07d0
FUN_142579190 EmptyTerminationCB_1425b07d0::MakePtr()
{
    return FUN_1425af1b0(FUN_1425aec80(*this));
}
}   // namespace f4m_1425b07d0

// @f4 0x1425b0830
namespace f4m_1425b0830 {
extern void* DAT_1466a3978;  // the shared instance

void FUN_1425fb030(void* instance);

// Hands the shared instance DAT_1466a3978 to FUN_1425fb030 when there is one.
void FUN_1425b0830()
{
    if (DAT_1466a3978) {
        FUN_1425fb030(DAT_1466a3978);
    }
}
}   // namespace f4m_1425b0830

// @f4 0x1425b0850
namespace f4m_1425b0850 {
struct ResumeFlowCallback;
// src: reasoned from the result subobject accepted by Handle
struct Source
{
    std::aligned_storage<0x50, 8>::type state;
};
struct Handle;
extern void* (*DAT_1465a34b8)(size_t);

namespace bnet
{
class Job;

// src: RTTI
template <class T>
class UniquePtr
{
public:
    UniquePtr(UniquePtr&& other);
    ~UniquePtr();

private:
    UniquePtr(const UniquePtr& other);

    T* object;
    void (*destroy)(T*);
};

// src: RTTI
template <class T>
class IDispenser
{
public:
    virtual T* Take() = 0; // src: reasoned from the dispenser interface
};

// src: RTTI
class IHttpConnectionProvider
{
public:
    virtual ~IHttpConnectionProvider();
};

// src: RTTI
class IJobCollection
{
public:
    virtual void Submit(UniquePtr<Job> job); // src: reasoned from the ownership transfer
};

// src: RTTI
class Network : public IDispenser<Job>, public IHttpConnectionProvider
{
public:
    IJobCollection& GetJobs()
    {
        return jobs;
    }

    IJobCollection jobs;
    std::aligned_storage<0x398, 8>::type networkState;
    void* callbacks;
};
}

extern bnet::Network* DAT_1466a3978;

// src: RTTI
class ResumeFlow
{
public:
    ResumeFlow(void* context, const uint64_t& token, const ResumeFlowCallback& callback);

    std::aligned_storage<0x120, 8>::type jobState;
    Source resultSource;
};

bnet::UniquePtr<bnet::Job> FUN_1425aed20(ResumeFlow* flow);

// src: reasoned from the constructor that binds to the result source
struct Handle
{
public:
    Handle(Source* source);
    ~Handle();

private:
    Source* source;
};

struct SuspendContext {}; // src: reasoned from the constructor's address-only argument

Handle FUN_1425b0850(const ResumeFlowCallback& request)
{
    using namespace bnet;

    SuspendContext context;
    uint64_t token = reinterpret_cast<uint64_t>(&DAT_1466a3978->callbacks);
    ResumeFlow* flow = new (DAT_1465a34b8(sizeof(ResumeFlow))) ResumeFlow(&context, token, request);
    Network* network = DAT_1466a3978;
    network->GetJobs().Submit(FUN_1425aed20(flow));
    return Handle(flow ? &flow->resultSource : nullptr);
}
}   // namespace f4m_1425b0850

// @f4 0x1425b0910
namespace f4m_1425b0910 {
// FUN_1425b0910: takes the value the source object returns, swaps it into
// the holder, then releases the holder's previous value.
// Names are guesses; only the layout and vtable slot 4 are known.
struct Releaser {
    void* pData;
    void (*pfnRelease)(void*);

    ~Releaser() { if (pfnRelease) pfnRelease(pData); }
    void Swap(Releaser& akOther)
    {
        void (*pfnTemp)(void*) = pfnRelease;
        pfnRelease = akOther.pfnRelease;
        akOther.pfnRelease = pfnTemp;
        void* pTemp = pData;
        pData = akOther.pData;
        akOther.pData = pTemp;
    }
    void Reset()
    {
        if (pfnRelease)
            pfnRelease(pData);
        pData = 0;
    }
};

struct ReleaserSource {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Releaser* Get(Releaser* apResult);
};

void FUN_1425b0910(Releaser* apThis, ReleaserSource* apSource)
{
    Releaser kTemp;
    Releaser* pOther = apSource->Get(&kTemp);
    apThis->Swap(*pOther);
    pOther->Reset();
}
}   // namespace f4m_1425b0910

// @f4 0x1425b09a0
namespace f4m_1425b09a0 {
extern "C" {
    void* FUN_1425ea490(void* param_rcx);
    void FUN_1425eac90(void* param_rcx, void* param_rdx, void* param_r8);
}

void FUN_1425b09a0(void* param_rcx, void* param_rdx) {
    void* result_rax = FUN_1425ea490(param_rcx);
    void* arg_r8 = param_rdx;
    void* arg_rdx = param_rcx;
    void* arg_rcx = result_rax;

    FUN_1425eac90(arg_rcx, arg_rdx, arg_r8);
}
}   // namespace f4m_1425b09a0

// @f4 0x1425b09d0
namespace f4m_1425b09d0 {
unsigned __int64 FUN_1425ea490();
void FUN_1425ead40(unsigned __int64, unsigned __int64, unsigned int);

void FUN_1425b09d0(unsigned __int64 auiArg0, unsigned int auiArg1)
{
	unsigned __int64 r0 = FUN_1425ea490();
	FUN_1425ead40(r0, auiArg0, (unsigned int)auiArg1);
}
}   // namespace f4m_1425b09d0

// @f4 0x1425b0a00
namespace f4m_1425b0a00 {
unsigned __int64 FUN_1425ea490();
void FUN_1425eadd0(unsigned __int64, unsigned __int64, float);

void FUN_1425b0a00(unsigned __int64 auiArg0, float afArg1)
{
	unsigned __int64 r0 = FUN_1425ea490();
	FUN_1425eadd0(r0, auiArg0, afArg1);
}
}   // namespace f4m_1425b0a00

// @f4 0x1425b0a30
namespace f4m_1425b0a30 {
extern "C" {
    void* FUN_1425ea490(void* param_rcx);
    void FUN_1425eae60(void* param_rcx, void* param_rdx, void* param_r8);
}

void FUN_1425b0a30(void* param_rcx, void* param_rdx) {
    void* result_rax = FUN_1425ea490(param_rcx);
    void* arg_r8 = param_rdx;
    void* arg_rdx = param_rcx;
    void* arg_rcx = result_rax;

    FUN_1425eae60(arg_rcx, arg_rdx, arg_r8);
}
}   // namespace f4m_1425b0a30

// @f4 0x1425b0a60
namespace f4m_1425b0a60 {
extern void *FUN_1425ea490();
extern void FUN_1425eaef0(void *service, void *owner, uint8_t enabled);
// src: reasoned forwarding of an owner and byte option through the active service.
void ForwardOwnerOption(void *owner, uint8_t enabled) {
  FUN_1425eaef0(FUN_1425ea490(), owner, enabled);
}
}   // namespace f4m_1425b0a60

// @f4 0x1425b0ae0
namespace f4m_1425b0ae0 {
struct Arg3;
// src: reasoned from the result subobject accepted by Handle
struct Source
{
    std::aligned_storage<0x50, 8>::type state;
};
struct Handle;
extern void* (*DAT_1465a34b8)(size_t);

namespace bnet
{
class Job;

// src: RTTI
template <class T>
class UniquePtr
{
public:
    UniquePtr(UniquePtr&& other);
    ~UniquePtr();

private:
    UniquePtr(const UniquePtr& other);

    T* object;
    void (*destroy)(T*);
};

// src: RTTI
template <class T>
class IDispenser
{
public:
    virtual T* Take() = 0; // src: reasoned from the dispenser interface
};

// src: RTTI
class IHttpConnectionProvider
{
public:
    virtual ~IHttpConnectionProvider();
};

// src: RTTI
class IJobCollection
{
public:
    virtual void Submit(UniquePtr<Job> job); // src: reasoned from the ownership transfer
};

// src: RTTI
class Network : public IDispenser<Job>, public IHttpConnectionProvider
{
public:
    IJobCollection& GetJobs()
    {
        return jobs;
    }

    IJobCollection jobs;
    std::aligned_storage<0x398, 8>::type networkState;
    void* callbacks;
};
}

extern bnet::Network* DAT_1466a3978;

namespace bnet
{
// src: RTTI
class SuspendFlow
{
public:
    SuspendFlow(void* context, void** callbacks, Arg3* request);

    std::aligned_storage<0x120, 8>::type jobState;
    Source resultSource;
};
}

bnet::UniquePtr<bnet::Job> FUN_1425aed20(bnet::SuspendFlow* flow);

// src: reasoned from the constructor that binds to the result source
struct Handle
{
public:
    Handle(Source* source);
    ~Handle();

private:
    Source* source;
};

struct SuspendContext {}; // src: reasoned from the constructor's address-only argument

// src: reasoned from creation and submission of the suspend flow
Handle FUN_1425b0ae0(Arg3* request)
{
    using namespace bnet;

    SuspendContext context;
    void* callbacks = &DAT_1466a3978->callbacks;
    SuspendFlow* flow = new (DAT_1465a34b8(sizeof(SuspendFlow))) SuspendFlow(&context, &callbacks, request);
    Network* network = DAT_1466a3978;
    network->GetJobs().Submit(FUN_1425aed20(flow));
    return Handle(flow ? &flow->resultSource : nullptr);
}
}   // namespace f4m_1425b0ae0

// @f4 0x1425b0ba0
namespace f4m_1425b0ba0 {
// When the feature flag DAT_1465a31e8 is set and the object at DAT_1466a3978 exists, forwards to FUN_1425fb630 on it.

struct Object1466a3978
{
	void FUN_1425fb630();
};

extern bool DAT_1465a31e8;
extern Object1466a3978* DAT_1466a3978;

void FUN_1425b0ba0()
{
	if (DAT_1465a31e8 && DAT_1466a3978)
		DAT_1466a3978->FUN_1425fb630();
}
}   // namespace f4m_1425b0ba0

// @f4 0x1425b0bc0
namespace f4m_1425b0bc0 {
extern unsigned char DAT_1465a34b0;
extern unsigned char DAT_1465a34b8[];
void FUN_1425a7ee0(void*);

void FUN_1425b0bc0()
{
    FUN_1425a7ee0(DAT_1465a34b8);
    DAT_1465a34b0 = 0;
}
}   // namespace f4m_1425b0bc0

// @f4 0x1425b0c30
namespace f4m_1425b0c30 {
struct CallbackEntry
{
    void *context;
    void (*handler)(void *);
};

// src: reasoned name - invokes and then clears each stored callback in a range of entries
void ClearCallbackRange(void *owner, CallbackEntry *first, CallbackEntry *last)
{
    if (first == last)
        return;

    for (CallbackEntry *entry = first; entry != last; ++entry) {
        if (entry != 0) {
            if (entry->handler != 0) {
                void *context = entry->context;
                entry->handler(context);
            }
            entry->context = 0;
        }
    }
}
}   // namespace f4m_1425b0c30

// @f4 0x1425b0d40
namespace f4m_1425b0d40 {
extern "C" void* DAT_1465a34c0;

struct Element_1425b0d40 {
    void* ptr;
    void (*dtor)(void*);
};

struct Container_1425b0d40 {
    Element_1425b0d40* begin;
    Element_1425b0d40* end;
    uint64_t unk10;
};

extern "C" void FUN_1425b0d40(Container_1425b0d40* self)
{
    Element_1425b0d40* begin = self->begin;
    if (begin != nullptr) {
        Element_1425b0d40* end = self->end;
        Element_1425b0d40* p = begin;
        while (p != end) {
            if (p != nullptr) {
                void (*dtor)(void*) = p->dtor;
                if (dtor != nullptr) {
                    dtor(p->ptr);
                }
                p->ptr = nullptr;
            }
            ++p;
        }
        void (*freeFn)(void*) = reinterpret_cast<void (*)(void*)>(DAT_1465a34c0);
        freeFn(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->unk10 = 0;
    }
}
}   // namespace f4m_1425b0d40

// @f4 0x1425b0dc0
namespace f4m_1425b0dc0 {
// A three-pointer block that owns its first pointer.
struct OwnedBlock
{
    void* data;       // 0x00
    void* unk08;      // 0x08
    void* unk10;      // 0x10
};

// Deallocator the engine publishes for these blocks.
extern void (*DAT_1465a34c0)(void*);

// Releases the owned block and clears the three pointers.
void FUN_1425b0dc0(OwnedBlock* block)
{
    if (block->data != nullptr)
    {
        DAT_1465a34c0(block->data);
        block->data = nullptr;
        block->unk08 = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace f4m_1425b0dc0

// @f4 0x1425b0e30
namespace f4m_1425b0e30 {
struct CleanupObject
{
    void* pointer;
    void (*release)(void*);
};

void FUN_1425b0e30(void* context, CleanupObject* object)
{
    if (object == NULL)
        return;
    void (*release)(void*) = object->release;
    if (release != NULL)
        release(object->pointer);
    object->pointer = NULL;
}
}   // namespace f4m_1425b0e30

// @f4 0x1425b0ec0
namespace f4m_1425b0ec0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425b0ec0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425b0ec0

// @f4 0x1425b0f00
namespace f4m_1425b0f00 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425b0f00(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425b0f00

// @f4 0x1425b0f80
namespace f4m_1425b0f80 {
void FUN_1425b10b0();

void FUN_1425b0f80(void)
{
    FUN_1425b10b0();
    return;
}
}   // namespace f4m_1425b0f80

// @f4 0x1425b0f90
namespace f4m_1425b0f90 {
// Does nothing (an empty override or callback).
void FUN_1425b0f90()
{
}
}   // namespace f4m_1425b0f90

// @f4 0x1425b0fa0
namespace f4m_1425b0fa0 {
extern const char DAT_142c4bb83[];
extern const char DAT_143043410[];
extern const char DAT_143043430[];
extern void* DAT_142c18038;

struct StaticString_1425b0fa0
{
    uint8_t unk00[0x30];
    uint16_t length;
    uint8_t unk32[6];
};

struct AccountIdString_1425b0fa0
{
    char* data;
    uint16_t length;
    uint8_t unk0a[6];
};

struct EventManager_1425b0fa0
{
    StaticString_1425b0fa0 session;
    StaticString_1425b0fa0 persistent;
    AccountIdString_1425b0fa0 accountId;
    uint32_t menuType;
    uint8_t didInitial;
    uint8_t unk85[3];
};

extern "C" void FUN_1425b1340(EventManager_1425b0fa0* manager, uint32_t mode);
extern "C" void FUN_1425b1510(StaticString_1425b0fa0* str);
extern "C" bool FUN_140044040(AccountIdString_1425b0fa0* str, const char* value, uint64_t count);
extern "C" void FUN_1425b1600(uint32_t eventType, EventManager_1425b0fa0* manager, const char* label);

// src: PC_PDB_2019 0x1425b0fa0
void FUN_1425b0fa0(EventManager_1425b0fa0* manager, const char* accountId)
{
    if (manager->session.length == 0)
        FUN_1425b1340(manager, 0);

    if (manager->persistent.length == 0)
        FUN_1425b1510(&manager->persistent);

    char* raw = manager->accountId.data;
    const char* current = DAT_142c4bb83;
    if (raw)
        current = raw;

    if (accountId) {
        if (((int (__stdcall *)(const char*, const char*))DAT_142c18038)(current, accountId) == 0)
            goto skipReset;
    } else if (raw == nullptr) {
        goto skipReset;
    }

    FUN_140044040(&manager->accountId, DAT_142c4bb83, 0);

skipReset:
    uint32_t eventType;
    const char* label;
    if (manager->accountId.length == 0) {
        FUN_140044040(&manager->accountId, accountId, 0);
        label = DAT_143043410;
        eventType = 2;
    } else {
        label = DAT_143043430;
        eventType = 3;
    }
    return FUN_1425b1600(eventType, manager, label);
}
}   // namespace f4m_1425b0fa0
