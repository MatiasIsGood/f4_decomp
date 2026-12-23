// src/f4staging/f4blk_142600000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <type_traits>

// @f4 0x142603090
namespace f4m_142603090 {
extern void* (*DAT_1465a34b8)(size_t);
class _FUN_14265bbf0 { public: _FUN_14265bbf0(void*,void*,void*,unsigned int,void*,void*,void*); };
_FUN_14265bbf0* FUN_142603090(void* first,void* second,void* third,const unsigned int& fourth,void* const& fifth,void* sixth,void* seventh) {
 return new(DAT_1465a34b8(0x170)) _FUN_14265bbf0(first,second,third,fourth,fifth,sixth,seventh);
}
}   // namespace f4m_142603090

// @f4 0x142603140
namespace f4m_142603140 {
extern void* (*DAT_1465a34b8)(size_t);
struct PrefixA { unsigned __int64 field00; };
struct InterfaceA { unsigned __int64 field00; };
struct ContextA:public PrefixA,public InterfaceA {};
struct PrefixB { unsigned __int64 field00,field08; };
struct InterfaceB { unsigned __int64 field00; };
struct ContextB:public PrefixB,public InterfaceB {};
class _FUN_1426572a0 { public: _FUN_1426572a0(void*,InterfaceA*,void*,void*,unsigned int,InterfaceB*,void*,void*); };
_FUN_1426572a0* FUN_142603140(void* first,ContextA* const& second,void* const& third,void* const& fourth,const unsigned int& fifth,ContextB* sixth,void* seventh,void* eighth) {
 return new(DAT_1465a34b8(0x180)) _FUN_1426572a0(first,static_cast<InterfaceA*>(second),third,fourth,fifth,static_cast<InterfaceB*>(sixth),seventh,eighth);
}
}   // namespace f4m_142603140

// @f4 0x142603210
namespace f4m_142603210 {
extern void* (*DAT_1465a34b8)(size_t);   // allocator hook

// stand-in for the class constructed by FUN_14265cb70
struct Obj_FUN_14265cb70 {
	char data[0x22668];
	Obj_FUN_14265cb70(void* a, void* b, void* c);
	static void* operator new(size_t size, void* where) { return where; }
	static void operator delete(void* p, void* where) {}
};
Obj_FUN_14265cb70* FUN_142603210(void* a, void** b, void* c)
{
	return new (DAT_1465a34b8(sizeof(Obj_FUN_14265cb70))) Obj_FUN_14265cb70(a, *b, c);
}
}   // namespace f4m_142603210

// @f4 0x142603280
namespace f4m_142603280 {
extern void* (*DAT_1465a34b8)(size_t);
void operator delete(void*, void*) {}

namespace FUN_14265ce60 {
struct RequestObject {
    uint8_t storage[0x22668];

    void* operator new(size_t, void* memory) {
        return memory;
    }


    RequestObject(void* context, void* endpoint, void* firstHandle, void* secondHandle, void* userData);
};
}

FUN_14265ce60::RequestObject* FUN_142603280(
    void* context,
    void* endpoint,
    void* const* firstHandle,
    void* const* secondHandle,
    void* userData) {
    void* memory = DAT_1465a34b8(sizeof(FUN_14265ce60::RequestObject));
    return new (memory) FUN_14265ce60::RequestObject(context, endpoint, *firstHandle, *secondHandle, userData);
}
}   // namespace f4m_142603280

// @f4 0x142603310
namespace f4m_142603310 {
extern "C" void* (*DAT_1465a34b8)(unsigned long long);

namespace FUN_14265cfc0 {
struct Obj {
    Obj(void* a, void* b, void* c, void* d);
};
}

// FUN_142603310: allocate a 0x22668-byte object from the game allocator and
// construct it in place from three arguments and the word a pointer refers to.
// src: reasoned
void* FUN_142603310(void* a, void* b, void** c, void* d)
{
    return new (DAT_1465a34b8(0x22668)) FUN_14265cfc0::Obj(a, b, *c, d);
}
}   // namespace f4m_142603310

// @f4 0x142603390
namespace f4m_142603390 {
extern void* (*DAT_1465a34b8)(size_t);

class Object_FUN_14265d340
{
public:
    Object_FUN_14265d340(void* a, void* b, void* c, void* d);

    char data[0x22670];
};

Object_FUN_14265d340* FUN_142603390(void* a, void* b, void* c, void* d)
{
    return new (DAT_1465a34b8(sizeof(Object_FUN_14265d340))) Object_FUN_14265d340(a, b, c, d);
}
}   // namespace f4m_142603390

// @f4 0x142603600
namespace f4m_142603600 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142603600(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142603600

// @f4 0x142603640
namespace f4m_142603640 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142603640(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142603640

// @f4 0x142603680
namespace f4m_142603680 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142603680(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142603680

// @f4 0x1426036c0
namespace f4m_1426036c0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426036c0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426036c0

// @f4 0x142603700
namespace f4m_142603700 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142603700(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142603700

// @f4 0x142603740
namespace f4m_142603740 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142603740(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142603740

// @f4 0x142603780
namespace f4m_142603780 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142603780(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142603780

// @f4 0x1426037c0
namespace f4m_1426037c0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426037c0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426037c0

// @f4 0x142603800
namespace f4m_142603800 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142603800(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142603800

// @f4 0x142603840
namespace f4m_142603840 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142603840(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142603840

// @f4 0x142603880
namespace f4m_142603880 {
// src: RTTI AddFingerprintRequest in 0x142603880
namespace bnet
{
    struct GlobalInfo
    {
    };

    struct HttpResponseInfo;

    template <class Result, class Response>
    struct Callback;

    extern void* (*DAT_1465a34b8)(size_t bytes);

    class AddFingerprintRequest_FUN_142655e30
    {
    public:
        AddFingerprintRequest_FUN_142655e30(const GlobalInfo& globalInfo, const char* fingerprint,
            Callback<bool, HttpResponseInfo>& callback);

        enum StorageSize
        {
            RequestStorageSize = 0x22668
        };
    };

    struct OwnedRequest
    {
        AddFingerprintRequest_FUN_142655e30* request;
        void (*destroy)(AddFingerprintRequest_FUN_142655e30* request);

        ~OwnedRequest()
        {
            if (destroy)
                destroy(request);
            request = 0;
        }
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

    private:
        void* requestState;
    };

    struct RequestDispatcher
    {
        AsyncOperationProxy FUN_1425f5910(OwnedRequest&& request);
    };

    extern RequestDispatcher* DAT_1466a3978;
    OwnedRequest FUN_1425e0700(AddFingerprintRequest_FUN_142655e30* request);

    AsyncOperationProxy FUN_142603880(const char* fingerprint, Callback<bool, HttpResponseInfo>& callback)
    {
        GlobalInfo globalInfo;
        return DAT_1466a3978->FUN_1425f5910(FUN_1425e0700(
            new (DAT_1465a34b8(AddFingerprintRequest_FUN_142655e30::RequestStorageSize))
                AddFingerprintRequest_FUN_142655e30(globalInfo, fingerprint, callback)));
    }
}
}   // namespace f4m_142603880

// @f4 0x142603930
namespace f4m_142603930 {
// bnet::Account::AnonymousAccountAuthenticate -- src: PDB 1.10.155 (names and signatures)

struct Source {
    char m_data[0x60];
};

class Handle {
public:
    Handle(Source* source);
    ~Handle();
    void* m_h;
};

extern void* (*DAT_1465a34b8)(size_t);

namespace bnet {

class GlobalInfo {
public:
    int32_t m_value;
};
enum Platform { PLATFORM_UNKNOWN = 0 };
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr {
public:
    UniquePtr() : m_ptr(0), m_owner(0) {}
    UniquePtr(UniquePtr& o, T* p) : m_ptr(p), m_owner(o.m_owner) { o.m_ptr = 0; o.m_owner = 0; }
    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_owner(other.m_owner)
    {
        other.m_ptr = 0;
        other.m_owner = 0;
    }
    ~UniquePtr() { m_ptr = 0; }
    T* Get() const { return m_ptr; }
    T* m_ptr;
    void* m_owner;

private:
    UniquePtr(const UniquePtr&);
};

template <class A, class B>
class Callback {
public:
    void* m_impl;
};

class IBase0 {
public:
    virtual void Slot0();
};

class IHttpConnectionProvider {
public:
    virtual void Slot0();
};

namespace FUN_142654240 {
class AnonymousAuthenticationFlow;
}
using FUN_142654240::AnonymousAuthenticationFlow;

class IJobCollection {
public:
    virtual void Add(UniquePtr<AnonymousAuthenticationFlow> job) {}
};

class OnOperationCompleted {
public:
    explicit OnOperationCompleted(const void* t) : m_target(t) {}
    const void* m_target;
};

class Service : public IBase0 {
public:
    IHttpConnectionProvider m_http;
    IJobCollection m_jobs;
    char m_pad[0x3b0 - 0x18];
    char m_target;
};

class FlowBase {
public:
    char m_pad[0x120];
};

// The flow constructor (0x142654240) is not in the shared symbol map: the class sits in a scope named with that
// address placeholder so its undefined constructor symbol binds there.
namespace FUN_142654240 {
class AnonymousAuthenticationFlow : public FlowBase, public Source {
public:
    AnonymousAuthenticationFlow(const GlobalInfo& info, const IHttpConnectionProvider* provider, const char* name,
                                Platform platform, IJobCollection& jobs,
                                const OnOperationCompleted& done,
                                const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
}  // namespace FUN_142654240
using FUN_142654240::AnonymousAuthenticationFlow;

// _impl::UniquePtrFactory::Create<AnonymousAuthenticationFlow> (PDB 1.10.155), not in the shared symbol map
UniquePtr<AnonymousAuthenticationFlow> FUN_142601620(AnonymousAuthenticationFlow* p);

class AsyncOperationProxy : public Handle {
public:
    explicit AsyncOperationProxy(Source* s) : Handle(s) {}
};

// bnet::GetCurrentPlatform (PDB 1.10.155), not in the shared symbol map
Platform FUN_1425de000();

class Account {
public:
    static AsyncOperationProxy AnonymousAccountAuthenticate(
        const char* name,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
};

}  // namespace bnet

extern bnet::Service* DAT_1466a3978;


bnet::AsyncOperationProxy bnet::Account::AnonymousAccountAuthenticate(
    const char* name,
    const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb)
{
    Platform platform = FUN_1425de000();
    Service* service = DAT_1466a3978;
    Service* jobsOwner = DAT_1466a3978;
    GlobalInfo gi;
    OnOperationCompleted done(&service->m_target);
    AnonymousAuthenticationFlow* flow = new (DAT_1465a34b8(sizeof(AnonymousAuthenticationFlow))) AnonymousAuthenticationFlow(gi, service ? &service->m_http : 0, name, platform, *(jobsOwner ? &jobsOwner->m_jobs : 0), done, cb);
    {
    UniquePtr<AnonymousAuthenticationFlow> owned = FUN_142601620(flow);
    AnonymousAuthenticationFlow* p = owned.Get();
    AsyncOperationProxy proxy(p);
    IJobCollection& jobs = DAT_1466a3978->m_jobs;
    jobs.Add(UniquePtr<AnonymousAuthenticationFlow>(owned, p));
    return proxy;
    }
}
}   // namespace f4m_142603930

// @f4 0x142603a70
namespace f4m_142603a70 {
extern void* (*DAT_1465a34b8)(size_t uiSize);

// src: RTTI. The operation a Handle refers to: the AsyncOperation base of a flow, at +0x120 of a
// SessionAnonymousCreateFlow (inside its Observable<AsyncOperation, BNetError> base). Handle's constructor links
// itself in at +0x10 and takes a reference through +0x18 (FUN_1425ada70).
struct Source
{
    void* pVTable;
    void* unk08;
    void* pFirstHandle;
    void* unk18;
    std::aligned_storage<0x40, 8>::type unk20;
};

// src: the constructor the game binds to Handle::Handle(Source*) (FUN_1425ada70); 0x20 bytes
struct Handle
{
    Source* pSource;
    void* unk08;
    void* unk10;
    void* unk18;

    Handle(Source* apSource);
    ~Handle();
};

namespace bnet
{
class Job;

// src: reasoned from FUN_1425aed20 and the deleter it installs (FUN_1425aeeb0): the owning pointer a job queue
// takes, {object, deleter}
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
    virtual T* Take() = 0;
};

// src: the name in the flow's constructor signature (??0SessionAnonymousCreateFlow@bnet@@QEAA@PEAVSession@1@PEAUCredentials@1@...):
// the constructor (FUN_142654c40) calls its first slot with 2 and tests the result. Reasoned: the connection provider
// the network hands out derives from it, so its subobject converts to Credentials* without code.
struct Credentials
{
    virtual bool HasConnection(int eConnection);
};

// src: RTTI (bnet::Network's base at +8); that it derives from Credentials is reasoned, see Credentials
class IHttpConnectionProvider : public Credentials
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

// src: RTTI: IDispenser<Job> at +0 and IHttpConnectionProvider at +8; the constructor FUN_1425f12a0 builds the
// queue of finished callbacks (ProducerConsumerQueue<UniquePtr<BaseCallback>, ThreadSafe>) at +0x3b0
class Network : public IDispenser<Job>, public IHttpConnectionProvider
{
public:
    IJobCollection& GetJobs()
    {
        return jobs;
    }

    // Q14: the IJobCollection subobject of bnet::Network (RTTI) is modelled as a member: a call through it then
    // reads its vtable from +0x10 directly, as the original does
    IJobCollection jobs;
    std::aligned_storage<0x3b0 - 0x18, 8>::type unk18;
    void* m_callbackQueue;
};

// src: RTTI: the primary base of every flow; 0x18 bytes, the flow's IJobCollection base follows at +0x18
class Job
{
public:
    virtual ~Job();

    void* unk08;
    void* unk10;
};

// src: reasoned: only its address is taken (the flow's constructor passes it on), layout unknown
class Session
{
};

// src: RTTI: Job at +0, IJobCollection at +0x18, the AsyncOperation base at +0x120; 0x180 bytes
class SessionAnonymousCreateFlow : public Job, public IJobCollection
{
public:
    SessionAnonymousCreateFlow(Session* apSession, Credentials* apCredentials, void* apJobs, void* apCompleted,
        void* apCallback);

    std::aligned_storage<0x100, 8>::type unk020;
    Source unk120;
};

UniquePtr<Job> FUN_1425aed20(Job* apJob);
}

extern bnet::Network* DAT_1466a3978;

// src: reasoned: creates the job that opens an anonymous session, queues it on the network and returns a
// handle to its operation
Handle FUN_142603a70(void* pCallback)
{
    using namespace bnet;

    Session session;
    Network* pNetwork = DAT_1466a3978;
    // Q14: a second read of the global for the queue argument: with two distinct conditions the compiler lays
    // the two null checks out as separate blocks sharing one test, as the original does
    Network* pQueue = DAT_1466a3978;
    void* pCompleted = &pNetwork->m_callbackQueue;
    SessionAnonymousCreateFlow* pFlow = new (DAT_1465a34b8(sizeof(SessionAnonymousCreateFlow)))
        SessionAnonymousCreateFlow(&session, pNetwork ? static_cast<Credentials*>(pNetwork) : nullptr,
            pQueue ? &pQueue->jobs : nullptr, &pCompleted, pCallback);

    Network* pJobs = DAT_1466a3978;
    pJobs->GetJobs().Submit(FUN_1425aed20(pFlow));
    return Handle(pFlow ? &pFlow->unk120 : nullptr);
}
}   // namespace f4m_142603a70

// @f4 0x142603b50
namespace f4m_142603b50 {
extern void* (*DAT_1465a34b8)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    namespace FUN_142667b20
    {
        struct Job
        {
            Job(Tag akTag, const void* apArg1, const void* apArg2, const void* apArg3);

            char data[0x22668];
        };
    }
    using FUN_142667b20::Job;

    namespace FUN_1425e0700
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using FUN_1425e0700::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy FUN_1425f5910(const JobPtr& arJob);
    };
}

extern bnet::JobManager* DAT_1466a3978;

namespace bnet
{
AsyncOperationProxy FUN_142603b50(const void* apArg1, const void* apArg2, const void* apArg3)
{
    return DAT_1466a3978->FUN_1425f5910(JobPtr(new (DAT_1465a34b8(sizeof(Job)))
        Job(Tag(), apArg1, apArg2, apArg3)));
}
}
}   // namespace f4m_142603b50

// @f4 0x142603c10
namespace f4m_142603c10 {
// src: RTTI CheckEmailRequest in 0x142603c10
namespace bnet
{
    struct GlobalInfo
    {
    };

    struct HttpResponseInfo;

    template <class Result, class Response>
    struct Callback;

    extern void* (*DAT_1465a34b8)(size_t bytes);

    class CheckEmailRequest_FUN_14265e700
    {
    public:
        CheckEmailRequest_FUN_14265e700(const GlobalInfo& globalInfo, const char* email,
            Callback<bool, HttpResponseInfo>& callback);

        enum StorageSize
        {
            RequestStorageSize = 0x22668
        };
    };

    struct OwnedRequest
    {
        CheckEmailRequest_FUN_14265e700* request;
        void (*destroy)(CheckEmailRequest_FUN_14265e700* request);

        ~OwnedRequest()
        {
            if (destroy)
                destroy(request);
            request = 0;
        }
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

    private:
        void* requestState;
    };

    struct RequestDispatcher
    {
        AsyncOperationProxy FUN_1425f5910(OwnedRequest&& request);
    };

    extern RequestDispatcher* DAT_1466a3978;
    OwnedRequest FUN_1425e0700(CheckEmailRequest_FUN_14265e700* request);

    AsyncOperationProxy FUN_142603c10(const char* email, Callback<bool, HttpResponseInfo>& callback)
    {
        GlobalInfo globalInfo;
        return DAT_1466a3978->FUN_1425f5910(FUN_1425e0700(
            new (DAT_1465a34b8(CheckEmailRequest_FUN_14265e700::RequestStorageSize))
                CheckEmailRequest_FUN_14265e700(globalInfo, email, callback)));
    }
}
}   // namespace f4m_142603c10

// @f4 0x142603dd0
namespace f4m_142603dd0 {
// src: RTTI AccountDeletionRequest in 0x142603dd0
namespace bnet
{
    struct GlobalInfo
    {
    };

    struct HttpResponseInfo;

    template <class Result, class Response>
    struct Callback;

    extern void* (*DAT_1465a34b8)(size_t bytes);

    class AccountDeletionRequest_FUN_142655b60
    {
    public:
        AccountDeletionRequest_FUN_142655b60(const GlobalInfo& globalInfo, const char* account,
            Callback<bool, HttpResponseInfo>& callback);

        enum StorageSize
        {
            RequestStorageSize = 0x22668
        };
    };

    struct OwnedRequest
    {
        AccountDeletionRequest_FUN_142655b60* request;
        void (*destroy)(AccountDeletionRequest_FUN_142655b60* request);

        ~OwnedRequest()
        {
            if (destroy)
                destroy(request);
            request = 0;
        }
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

    private:
        void* requestState;
    };

    struct RequestDispatcher
    {
        AsyncOperationProxy FUN_1425f5910(OwnedRequest&& request);
    };

    extern RequestDispatcher* DAT_1466a3978;
    OwnedRequest FUN_1425e0700(AccountDeletionRequest_FUN_142655b60* request);

    AsyncOperationProxy FUN_142603dd0(const char* account, Callback<bool, HttpResponseInfo>& callback)
    {
        GlobalInfo globalInfo;
        return DAT_1466a3978->FUN_1425f5910(FUN_1425e0700(
            new (DAT_1465a34b8(AccountDeletionRequest_FUN_142655b60::RequestStorageSize))
                AccountDeletionRequest_FUN_142655b60(globalInfo, account, callback)));
    }
}
}   // namespace f4m_142603dd0
