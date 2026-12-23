// src/f4staging/f4blk_142640000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <memory>
#include <windows.h>
#include <bitset>
#include <atomic>
#include <vector>
#include <chrono>

// @f4 0x14264a000
namespace f4m_14264a000 {
extern const void* const DAT_143058d18[];
extern uint8_t* FUN_1425fdff0(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback(uint8_t* dest, const uint8_t* source) {
    FUN_1425fdff0(dest, source);
    *reinterpret_cast<const void* const**>(dest) = DAT_143058d18;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace f4m_14264a000

// @f4 0x14264a060
namespace f4m_14264a060 {
// src: PC_PDB_2019 0x14264a060 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_14304e2d8[];
extern uint8_t DAT_143058d18[];
uint64_t FUN_1425fea60(uint8_t*);

uint64_t FUN_14264a060(uint8_t* a0, uint64_t a1)
{
    *(uint64_t*)(a0 + 0x8) = 0xffffffffffffffffull;
    *(uint8_t*)(a0 + 0x10) = (uint8_t)0x0;
    *(uint64_t*)(a0) = (uint64_t)DAT_14304e2d8;
    FUN_1425fea60((a0 + 0x18));
    *(uint64_t*)(a0 + 0xa40) = (uint64_t)0;
    ((uint64_t*)(a0 + 0xa48))[0] = 0xffffffffffffffffull;
    *(uint64_t*)(a0 + 0xa58) = (uint64_t)0;
    *(uint8_t*)(a0 + 0xa60) = (uint8_t)0x0;
    *(uint64_t*)(a0 + 0xc68) = (uint64_t)0;
    *(uint8_t*)(a0 + 0xc70) = (uint8_t)0x0;
    *(uint64_t*)(a0) = (uint64_t)DAT_143058d18;
    *(uint64_t*)(a0 + 0xe70) = *(uint64_t*)((uint8_t*)(uint8_t*)a1);
    *(uint64_t*)(a0 + 0xe78) = *(uint64_t*)((uint8_t*)(uint8_t*)a1 + 0x8);
    *(uint64_t*)(a0 + 0xe80) = *(uint64_t*)((uint8_t*)(uint8_t*)a1 + 0x10);
    return (uint64_t)a0;
}
}   // namespace f4m_14264a060

// @f4 0x14264a100
namespace f4m_14264a100 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_143058d18[];
    void __fastcall FUN_1425fea60(void* p);
}

struct _14264a100_Sub1 {
    uint64_t m00;
    _14264a100_Sub1() : m00((uint64_t)-1) {}
};

struct _14264a100_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14264a100_Sub2() : m00(0), m08(0) {}
};

struct _14264a100_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14264a100_Base(const _14264a100_Base& o) {
        vtbl = DAT_14304e2d8;
        m08 = o.m08;
        m10 = o.m10;
        FUN_1425fea60(inner18);
    }
};

struct _14264a100_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14264a100_CallbackWrapper : public _14264a100_Base {
    uint64_t a40;
    _14264a100_Sub1 s1;
    uint8_t padA50[8];
    _14264a100_Sub2 s2;
    uint8_t padA68[0x200];
    _14264a100_Sub2 s3;
    uint8_t padC78[0x1f8];
    _14264a100_Tail tail;

    _14264a100_CallbackWrapper(const _14264a100_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_14264a100_CallbackWrapper::_14264a100_CallbackWrapper(const _14264a100_CallbackWrapper& o)
    : _14264a100_Base(o)
    , a40(0)
{
    vtbl = DAT_143058d18;
    tail = o.tail;
}
}   // namespace f4m_14264a100

// @f4 0x14264a1d0
namespace f4m_14264a1d0 {
// src: PC_PDB_2019 0x14264a1d0

namespace bnet
{
	class Job
	{
	public:
		virtual ~Job();
		virtual void Run();
		unsigned long long unk08;
		unsigned long long unk10;
	};

	class IJobCollection
	{
	public:
		virtual void Add();
		virtual void Remove();
	};
}

namespace FUN_1425f92f0
{
	class Processor : public bnet::Job, public bnet::IJobCollection
	{
	public:
		Processor(void* apOwner, void* apSource);
		unsigned long long unk20;
		unsigned long long unk28;
		unsigned long long unk30;
		unsigned long long unk38;
		unsigned long long unk40;
		unsigned long long unk48;
		unsigned long long unk50;
		unsigned long long unk58;
		unsigned long long unk60;
		unsigned long long unk68;
		unsigned long long unk70;
		unsigned long long unk78;
		unsigned long long unk80;
		unsigned long long unk88;
		unsigned long long unk90;
		unsigned long long unk98;
		unsigned long long unka0;
		unsigned long long unka8;
		unsigned long long unkb0;
		unsigned long long unkb8;
		unsigned long long unkc0;
		unsigned long long unkc8;
		unsigned long long unkd0;
		unsigned long long unkd8;
		unsigned long long unke0;
		unsigned long long unke8;
		unsigned long long unkf0;
		unsigned long long unkf8;
		unsigned long long unk100;
		unsigned long long unk108;
		unsigned long long unk110;
		unsigned long long unk118;
		unsigned long long unk120;
		unsigned long long unk128;
		unsigned long long unk130;
		unsigned long long unk138;
		unsigned long long unk140;
		unsigned long long unk148;
		unsigned long long unk150;
		unsigned long long unk158;
		unsigned long long unk160;
		unsigned long long unk168;
		unsigned long long unk170;
	};
}

namespace FUN_14264c010
{
	struct Member178
	{
		Member178(void* apOwner);
		~Member178();
		unsigned long long unk00;
		unsigned long long unk08;
	};
}

namespace FUN_142649ad0
{
	struct Member188
	{
		Member188();
		~Member188();
		unsigned long long unk00;
	};
}

namespace bnet
{
	class UserProcessor : public FUN_1425f92f0::Processor
	{
	public:
		UserProcessor(void* apOwner, void* const* apSource);
		virtual ~UserProcessor();
		virtual void Run();
		virtual void Add();
		virtual void Remove();

		FUN_14264c010::Member178 kMember178;
		FUN_142649ad0::Member188 kMember188;
		unsigned long long unk190;
		unsigned char unk198;
		unsigned long long unk1a0;
		void* pSource;  // 1a8
		unsigned int unk1b0;
	};
}

// src: PC_PDB_2019 0x14264a1d0
bnet::UserProcessor::UserProcessor(void* apOwner, void* const* apSource)
	: FUN_1425f92f0::Processor(apOwner, (void*)apSource)
	, kMember178(apOwner)
	, kMember188()
	, unk190(0)
	, unk198(0)
	, unk1a0(0)
	, pSource(*apSource)
	, unk1b0(0)
{
}
}   // namespace f4m_14264a1d0

// @f4 0x14264a270
namespace f4m_14264a270 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
// src: PDB 1.10.155 0x1425fedb0
// src: PDB 1.10.155 0x1425ff040

namespace bnet {

class SessionAuthResult {
public:
    void FUN_1425ff040();
};

class HttpResponseInfo {
};

class BaseCallback {
public:
    virtual ~BaseCallback() {}
    void* m_userData;
    void* m_callback;
};

template <class Result, class Response>
class Callback : public BaseCallback {
public:
    virtual ~Callback() { m_result.FUN_1425ff040(); }
    Result m_result;
};

}

void FUN_14264a270(bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>* self) {
    self->bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>::~Callback();
}
}   // namespace f4m_14264a270

// @f4 0x14264a2b0
namespace f4m_14264a2b0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14264a2b0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14264a2b0

// @f4 0x14264a2f0
namespace f4m_14264a2f0 {
// src: RTTI 0x14264a2f0 (vtables in the code)
// The destructor of bnet::UserProcessor: shuts the processor down, releases its ref-counted member, destroys the
// job queue, then runs the base destructor.

// bnet::UserProcessor vftables (for its Job and IJobCollection bases)
extern const void* const DAT_143058cb8[];
extern const void* const DAT_143058d08[];
// bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job>> vftable
extern const void* const DAT_143043068[];

// `eh vector destructor iterator'
void FUN_1429372a8(void* apArray, unsigned __int64 auiSize, int aiCount, void (*apDtor)(void*));
// the destructor of one queue slot
void FUN_1425afd50(void* apSlot);

namespace bnet {

// src: RTTI (a ref-counted object released through its second virtual)
class RefCountedObject {
public:
    virtual ~RefCountedObject();
    virtual void Destroy();

    char unk08[0x0c - 0x08];
    volatile long lRefCount;   // 0c
};

// src: RTTI (an intrusive reference to it)
template <class T>
class RefPtr {
public:
    ~RefPtr()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(&pOld->lRefCount) == 0)
            pOld->Destroy();
    }

    T* pObject;
};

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

class UserProcessor;

// the base destructor
void FUN_1425ec3a0(void* apThis);

// src: RTTI (bnet::UserProcessor's base part, destroyed out of line)
struct UserProcessorBase {
    ~UserProcessorBase() { FUN_1425ec3a0(this); }

    const void* const* pJobVftable;             // 000
    char unk008[0x18 - 0x08];
    const void* const* pJobCollectionVftable;   // 018
    char unk020[0xe8 - 0x20];
};

// UserProcessor shutdown, run first by the destructor
void FUN_14264ab70(UserProcessor* apThis);

// src: RTTI (bnet::UserProcessor)
class UserProcessor : public UserProcessorBase {
public:
    __forceinline ~UserProcessor()
    {
        pJobVftable = DAT_143058cb8;
        pJobCollectionVftable = DAT_143058d08;
        FUN_14264ab70(this);
    }

    void FUN_14264a2f0();

    JobQueue Jobs;                         // 0e8
    char unk178[0x180 - 0x178];
    RefPtr<RefCountedObject> spObject;     // 180
};

// The destructor body (the target has no symbol of its own).
void UserProcessor::FUN_14264a2f0()
{
    this->UserProcessor::~UserProcessor();
}

}
}   // namespace f4m_14264a2f0

// @f4 0x14264a5f0
namespace f4m_14264a5f0 {
// src: placeholder name FUN_14264a5f0 (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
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

void *FUN_14264a5f0(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14304e2d8;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_14264a5f0

// @f4 0x14264a650
namespace f4m_14264a650 {
void FUN_14264a2f0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14264a650(void* apArg1, int apArg2)
{
    FUN_14264a2f0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14264a650

// @f4 0x14264a680
namespace f4m_14264a680 {
extern "C" void FUN_1425fd700(void* self);
extern "C" void FUN_14264a3a0(void* a, void* b, void* c, void* d, void* e);

struct Cls_14264a680 {
    uint8_t unk00[8];
    void* f08;
    uint8_t unk10[0xa30];
    void* f0a40;
    uint8_t unk0a48[0x428];
    uint8_t f0e70;
};

extern "C" void FUN_14264a680(Cls_14264a680* self)
{
    void* rdi = self->f0a40;
    if (self->unk10[0] == 0) {
        FUN_1425fd700(self);
    }
    FUN_14264a3a0(&self->f0e70, self->f08, &self->unk10[8], rdi, &self->unk0a48[0]);
}
}   // namespace f4m_14264a680

// @f4 0x14264a6d0
namespace f4m_14264a6d0 {
class CallbackWrapper_14264a6d0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_14264a6d0Ptr
{
public:
    ~CallbackWrapper_14264a6d0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_14264a6d0* m_ptr;
    void (*m_deleter)(CallbackWrapper_14264a6d0*);
};

CallbackWrapper_14264a6d0Ptr FUN_142649be0(const CallbackWrapper_14264a6d0& source);
FUN_1425fee70 FUN_142649ee0(CallbackWrapper_14264a6d0Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x14264a6d0.
class CallbackWrapper_14264a6d0
{
public:
    virtual FUN_1425fee70 Clone() const;
};

// src: PDB 1.10.155 0x14264a6d0
FUN_1425fee70 CallbackWrapper_14264a6d0::Clone() const
{
    return FUN_142649ee0(FUN_142649be0(*this));
}
}   // namespace f4m_14264a6d0

// @f4 0x14264a730
namespace f4m_14264a730 {
struct Holder_14264a730
{
    void* p;
    Holder_14264a730(void* self);
    ~Holder_14264a730() { if (p) FUN_142649b50(p); }
    static void FUN_142649b50(void* p) throw();
};

void FUN_1425faee0(void* self, Holder_14264a730* out);
inline Holder_14264a730::Holder_14264a730(void* self) { FUN_1425faee0(self, this); }
void FUN_1425ecbc0(void* self);
void FUN_14264ab70(void* self);

void FUN_14264a730(void* self)
{
    {
        Holder_14264a730 h(self);
        FUN_1425ecbc0(self);
    }
    FUN_14264ab70(self);
}
}   // namespace f4m_14264a730

// @f4 0x14264a780
namespace f4m_14264a780 {
struct _RTL_SRWLOCK;

// ReleaseSRWLockShared thunk
void FUN_142649b60(_RTL_SRWLOCK* apLock);

namespace bnet
{
    // src: reasoned (a shared hold on an SRW lock, released when it goes out of scope)
    class ReadLockGuard
    {
    public:
        ~ReadLockGuard()
        {
            if (pLock)
                FUN_142649b60(pLock);
        }

        _RTL_SRWLOCK* pLock;
    };

    class User;

    // src: RTTI (bnet::UserProcessor, reduced)
    class UserProcessor
    {
    public:
        virtual bool FUN_14264a780();

        ReadLockGuard FUN_1425faf10();              // shared lock on the processor state
        bool FUN_1425ecc30();                       // whether the processor is running
        std::shared_ptr<User> FUN_1425fcae0();      // the current user

        char unk08[0x1b0 - 0x08];
        int iPendingRequests;   // 1b0
    };

    // src: RTTI (vtable slot 5 of bnet::UserProcessor): true when the processor runs, has nothing pending and no
    // user yet
    bool UserProcessor::FUN_14264a780()
    {
        bool bRunning;
        {
            ReadLockGuard kLock = FUN_1425faf10();
            bRunning = FUN_1425ecc30();
        }
        if (bRunning && iPendingRequests == 0)
            return FUN_1425fcae0().get() == 0;
        return false;
    }
}
}   // namespace f4m_14264a780

// @f4 0x14264a830
namespace f4m_14264a830 {
struct Guard;
struct Record { unsigned __int64 field00; unsigned __int64 field08; unsigned int field10; long count; };
extern void FUN_1425faf10(Record*,Guard*);
extern bool FUN_1425ecc30(Record*);
extern void FUN_142649b60(void*);
struct Guard { void* lock; Guard(Record* object) { FUN_1425faf10(object,this); } ~Guard() { if(lock) FUN_142649b60(lock); } };
bool FUN_1425fac00(Record* object) {
 bool result;
 { Guard guard(object); result=FUN_1425ecc30(object); }
 return result && _InterlockedOr(&object->count,0) != 0;
}
}   // namespace f4m_14264a830

// @f4 0x14264a8a0
namespace f4m_14264a8a0 {
namespace bnet {
class InternalUser;
class BaseCallback;
class NetworkLoop;

template<class T> struct UniquePtr {
    T* object;
    void (*destroy)(void*);
};

class Job {
public:
    virtual ~Job();
    virtual void FUN_142642880(); // Called once before the first update.
    virtual void Tick(); // guessed name for Job slot 2
    // Field names are guesses from the Job dispatch at 0x142642890.
    std::atomic<uint64_t> error;
    std::atomic<uint32_t> started;
    std::atomic<uint32_t> errorReported;
};
class IJobCollection {
public:
    virtual void Submit(UniquePtr<Job> job); // guessed name
};

namespace ta { struct ThreadSafe; }
namespace _impl {
template<class T> class StdAllocator {};
template <class T, unsigned N, bool B, class A>
class FixedVector
{
public:
    T* pFirst;
    T* pLast;
    T* pEnd;
    uint64_t uiSize;
    char aStorage[N * sizeof(T)];   // inline storage for the first N items
};
template <unsigned N, bool B1, bool B2, class A>
class FixedString
{
public:
    uint64_t uiUnknown00; // meaning unknown
    size_t length;
    char text[N]; // inline character storage
};
}

template<class T, class Policy> class ProducerConsumerQueue {
    virtual void SwapBuffers(); // guessed name
    unsigned readIndex;
    struct Buffer {
        CRITICAL_SECTION lock;
        std::vector<T> items;
    };
    Buffer buffers[2]; // Producer and consumer each use one buffer.
};

template<class Policy> class Composite : public Job, public IJobCollection {
    typedef UniquePtr<Job> JobPtr;
    _impl::FixedVector<JobPtr, 10, true, _impl::StdAllocator<JobPtr> > jobs;
    SRWLOCK lock;
    ProducerConsumerQueue<JobPtr, Policy> pending;
};

// Field names in the network and session layouts are inferred.
struct SessionRefreshState {
    int64_t deadline;
    bool expired;
};
class UserProcessor : public Composite<ta::ThreadSafe> {
    std::weak_ptr<InternalUser> user;
    SRWLOCK userLock;
    SessionRefreshState refreshState;
public:
    void FUN_1425fac70();
    std::shared_ptr<InternalUser> FUN_1425fcae0();
    virtual void Tick() override;
};

}

template<class C, size_t N> struct InlineString { // guessed name
    C* first;
    C* last;
    C* limit;
    size_t length;
    C text[N]; // Character storage includes the terminator.
};

struct ServerConnectionInfo {
    InlineString<wchar_t, 128> host;
    InlineString<wchar_t, 128> uiUnknown120; // meaning unknown
    uint16_t port;
    bool secure;
    uint32_t uiUnknown244; // meaning unknown
    InlineString<char, 2048> path;
};
class ConnectionInfo {
    ServerConnectionInfo servers[20]; // Indexed by BNetServer in SetServer.
    uint64_t uiUnknownD020; // meaning unknown; the record copy at 0x142643d80 does not touch it
};

namespace bnet {
struct NetworkSettings {
    ConnectionInfo connections;
    std::bitset<20> enabledServers;
    int loopSleepMilliseconds;
    class Network* uiUnknownD030; // meaning unknown
    class Network* uiUnknownD038; // meaning unknown
    class Network* uiUnknownD040; // meaning unknown
};
struct NetworkLoops {
    NetworkSettings settings;
    size_t count;
    NetworkLoop* loops;
};

struct NetworkError { // guessed name for the queued code and message
    uint64_t code;
    _impl::FixedString<256, true, true, _impl::StdAllocator<char> > message;
};
template<class T> class IDispenser { virtual UniquePtr<T> Dispense(); }; // guessed name
class IHttpConnectionProvider { virtual bool CanConnect(uint32_t id); }; // guessed name
class Network : public IDispenser<Job>, public IHttpConnectionProvider, public IJobCollection {
    _impl::FixedVector<NetworkError, 3, true, _impl::StdAllocator<NetworkError> > errors;
    CRITICAL_SECTION errorLock;
    bool wsaInitialized;
    ProducerConsumerQueue<UniquePtr<BaseCallback>, ta::ThreadSafe> callbacks;
    uint64_t transportOption;
    bool hasTransportOption;
    ProducerConsumerQueue<UniquePtr<Job>, ta::ThreadSafe> jobs;
    size_t nextJob;
    CRITICAL_SECTION jobsLock;
    NetworkSettings settings;
    NetworkLoops loops;
    UniquePtr<BaseCallback> callback;
    uint64_t uiUnknown1A5C0; // meaning unknown
    long uiUnknown1A5C8; // meaning unknown
public:
    long uiUnknown1A5CC; // meaning unknown
};
class InternalBNet : public Network {};
}

extern bnet::InternalBNet* DAT_1466a3978;
void FUN_14264a9e0(bnet::SessionRefreshState*, bnet::UserProcessor*, bnet::InternalUser*, int64_t);

// src: reasoned from the Job dispatch at 0x142642890 and the UserProcessor vtable, slot 2
void bnet::UserProcessor::Tick()
{
    FUN_1425fac70();
    std::shared_ptr<InternalUser> currentUser = FUN_1425fcae0();
    if (currentUser && _InterlockedOr(&DAT_1466a3978->uiUnknown1A5CC, 0) == 0)
    {
        const std::chrono::system_clock::time_point now = std::chrono::system_clock::now();
        FUN_14264a9e0(&refreshState, this, currentUser.get(), now.time_since_epoch().count());
    }
}
}   // namespace f4m_14264a8a0

// @f4 0x14264a980
namespace f4m_14264a980 {
class CallbackWrapper_14264a980;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_14264a980Ptr
{
public:
    ~CallbackWrapper_14264a980Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_14264a980* m_ptr;
    void (*m_deleter)(CallbackWrapper_14264a980*);
};

CallbackWrapper_14264a980Ptr FUN_142649c40(CallbackWrapper_14264a980& source);
FUN_1425fee70 FUN_142649ee0(CallbackWrapper_14264a980Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x14264a980.
class CallbackWrapper_14264a980
{
public:
    virtual FUN_1425fee70 MakePtr();
};

// src: PDB 1.10.155 0x14264a980
FUN_1425fee70 CallbackWrapper_14264a980::MakePtr()
{
    return FUN_142649ee0(FUN_142649c40(*this));
}
}   // namespace f4m_14264a980

// @f4 0x14264ab40
namespace f4m_14264ab40 {
struct CountedObject
{
    virtual void unknown000();
    virtual void unknown008();
    uint8_t unknown010[2];
    long refCount;
};

struct RefHolder
{
    CountedObject* object;
    CountedObject* previous;
};

void FUN_14264ab40(RefHolder* holder)
{
    CountedObject* object = holder->previous;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->unknown008();
    }
    holder->previous = NULL;
    holder->object = NULL;
}
}   // namespace f4m_14264ab40

// @f4 0x14264ab70
namespace f4m_14264ab70 {
struct RefObject
{
    virtual void vf0();
    virtual void vf1();
    uint32_t pad8; // +0x8
    long refCount; // +0xc
};

struct Processor
{
    uint8_t pad0[0x178]; // +0x0
    void* previous; // +0x178
    RefObject* current; // +0x180
    void* lock; // +0x188
};

void FUN_142649af0(void*);
void FUN_142649b50(void*);

struct ScopedLock
{
    void* lock; // +0x0
    ScopedLock(void* p) : lock(p) { if (p) FUN_142649af0(p); }
    ~ScopedLock() { if (lock) FUN_142649b50(lock); }
};

void FUN_14264ab70(Processor* self)
{
    ScopedLock guard((uint8_t*)self + 0x188);
    RefObject* user = self->current;
    if (user != nullptr)
    {
        if (_InterlockedDecrement(&user->refCount) == 0)
        {
            user->vf1();
        }
    }
    self->current = nullptr;
    self->previous = nullptr;
}
}   // namespace f4m_14264ab70

// @f4 0x14264ac10
namespace f4m_14264ac10 {
struct CountedObject
{
    virtual void unknown000();
    virtual void unknown008();
    uint8_t unknown010[2];
    long refCount;
};

struct RefHolder
{
    CountedObject* object;
    CountedObject* previous;
};

void FUN_14264ac10(RefHolder* holder)
{
    CountedObject* object = holder->previous;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->unknown008();
    }
    holder->previous = NULL;
    holder->object = NULL;
}
}   // namespace f4m_14264ac10

// @f4 0x14264ac40
namespace f4m_14264ac40 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14264ac40(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14264ac40

// @f4 0x14264ac80
namespace f4m_14264ac80 {
struct CountedObject
{
    virtual void unknown000();
    virtual void unknown008();
    uint8_t unknown010[2];
    long refCount;
};

struct RefHolder
{
    CountedObject* object;
    CountedObject* previous;
};

void FUN_14264ac80(RefHolder* holder)
{
    CountedObject* object = holder->previous;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->unknown008();
    }
    holder->previous = NULL;
    holder->object = NULL;
}
}   // namespace f4m_14264ac80

// @f4 0x14264ad20
namespace f4m_14264ad20 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14264ad20(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14264ad20

// @f4 0x14264ae00
namespace f4m_14264ae00 {
// The current system time as whole seconds and the microseconds past them.
void FUN_14264ae00(int64_t* seconds, int64_t* microseconds)
{
    std::chrono::system_clock::duration now = std::chrono::system_clock::now().time_since_epoch();
    int64_t whole = std::chrono::duration_cast<std::chrono::seconds>(now).count();
    *seconds = whole;
    *microseconds = std::chrono::duration_cast<std::chrono::microseconds>(now).count() - whole * 1000000;
}
}   // namespace f4m_14264ae00

// @f4 0x14264ae70
namespace f4m_14264ae70 {
// Splits a count of 100-nanosecond ticks into whole seconds and the remaining microseconds.
void FUN_14264ae70(int64_t ticks, int64_t* seconds, int64_t* microseconds)
{
    int64_t wholeSeconds = ticks / 10000000;
    *seconds = wholeSeconds;
    *microseconds = ticks / 10 - wholeSeconds * 1000000;
}
}   // namespace f4m_14264ae70

// @f4 0x14264aec0
namespace f4m_14264aec0 {
struct Object_14264aec0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_14264aec0(const Object_14264aec0* object)
{
    return object->value;
}
}   // namespace f4m_14264aec0

// @f4 0x14264aed0
namespace f4m_14264aed0 {
struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned char u20;
	char pad21[0xf];
	unsigned __int64 u30;
	unsigned short u38;
};
void FUN_14264b670(Object* apThis);

Object* FUN_14264aed0(Object* apThis)
{
	apThis->u20 = 1;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	FUN_14264b670(apThis);
	return apThis;
}
}   // namespace f4m_14264aed0

// @f4 0x14264af00
namespace f4m_14264af00 {
// A buffer holder with two blocks, a size flag and two ownership flags.  src: reasoned name
struct BufferHolder {
    char pad00[0x10];       // +0x00
    void* first;            // +0x10
    char pad18[8];          // +0x18
    uint8_t firstOwned;     // +0x20
    char pad21[0x0f];       // +0x21
    void* second;           // +0x30
    uint8_t secondOwned;    // +0x38
    uint8_t secondShared;   // +0x39
};

// The allocator's block release entry point.  src: reasoned name
extern "C" void (*DAT_1466a3998)(void* block);

extern "C" void FUN_141b586a0(void* block);
extern "C" void FUN_141b657d0(void* block);

// Releases both blocks the holder owns.  src: reasoned name
void ReleaseBlocks(BufferHolder* self)
{
    if (self->second != NULL) {
        if (self->secondOwned) {
            if (self->secondShared)
                FUN_141b657d0(self->second);
            else
                FUN_141b586a0(self->second);
        }
        DAT_1466a3998(self->second);
    }

    if (self->firstOwned && self->first != NULL)
        DAT_1466a3998(self->first);
}
}   // namespace f4m_14264af00
