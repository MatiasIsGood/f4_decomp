// src/f4staging/f4blk_142600000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142605070
namespace f4m_142605070 {
// src: RTTI RecoverUsernameRequest in 0x142605070
namespace bnet
{
    struct GlobalInfo
    {
    };

    struct HttpResponseInfo;

    template <class Result, class Response>
    struct Callback;

    extern void* (*DAT_1465a34b8)(size_t bytes);

    class RecoverUsernameRequest_FUN_14265eb00
    {
    public:
        RecoverUsernameRequest_FUN_14265eb00(const GlobalInfo& globalInfo, const char* email,
            Callback<bool, HttpResponseInfo>& callback);

        enum StorageSize
        {
            RequestStorageSize = 0x22668
        };
    };

    struct OwnedRequest
    {
        RecoverUsernameRequest_FUN_14265eb00* request;
        void (*destroy)(RecoverUsernameRequest_FUN_14265eb00* request);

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
    OwnedRequest FUN_1425e0700(RecoverUsernameRequest_FUN_14265eb00* request);

    AsyncOperationProxy FUN_142605070(const char* email, Callback<bool, HttpResponseInfo>& callback)
    {
        GlobalInfo globalInfo;
        return DAT_1466a3978->FUN_1425f5910(FUN_1425e0700(
            new (DAT_1465a34b8(RecoverUsernameRequest_FUN_14265eb00::RequestStorageSize))
                RecoverUsernameRequest_FUN_14265eb00(globalInfo, email, callback)));
    }
}
}   // namespace f4m_142605070

// @f4 0x142605120
namespace f4m_142605120 {
// src: RTTI ResendVerificationRequest in 0x142605120
namespace bnet
{
    class Session
    {
    };

    class ResendVerificationCallback;

    extern void* (*DAT_1465a34b8)(size_t bytes);

    class ResendVerificationRequest
    {
    public:
        ResendVerificationRequest(const Session* session, const char* email,
            const ResendVerificationCallback& callback);

        enum StorageSize
        {
            RequestStorageSize = 0x22668
        };
    };

    struct OwnedRequest
    {
        ResendVerificationRequest* request;
        void (*destroy)(ResendVerificationRequest* request);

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
    OwnedRequest FUN_1425e0700(ResendVerificationRequest* request);

    AsyncOperationProxy FUN_142605120(const char* email, const ResendVerificationCallback& callback)
    {
        Session session;
        return DAT_1466a3978->FUN_1425f5910(FUN_1425e0700(
            new (DAT_1465a34b8(ResendVerificationRequest::RequestStorageSize))
                ResendVerificationRequest(&session, email, callback)));
    }
}
}   // namespace f4m_142605120

// @f4 0x1426052e0
namespace f4m_1426052e0 {
// src: reasoned RetrieveAccountFromExternalId wrapper 0x1426052e0
struct AllocatorTag_1425e0000
{
    AllocatorTag_1425e0000() {}
};

namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* m_observer;
        ~AsyncOperationProxy();
    };
}

namespace FUN_142665120
{
    struct RetrieveAccountRequest;
}

namespace FUN_142601650
{
    struct RequestGuard
    {
        RequestGuard(FUN_142665120::RetrieveAccountRequest* a_request);
        ~RequestGuard()
        {
            if (m_deleter)
                m_deleter(m_object);
            m_object = 0;
        }

        void* m_object;
        void (*m_deleter)(void*);
    };
}

struct RequestOwner_1426052e0
{
    RequestOwner_1426052e0(FUN_142601650::RequestGuard&& a_guard)
    {
        m_object = a_guard.m_object;
        m_deleter = a_guard.m_deleter;
        a_guard.m_object = 0;
        a_guard.m_deleter = 0;
    }
    ~RequestOwner_1426052e0()
    {
        if (m_deleter)
            m_deleter(m_object);
        m_object = 0;
    }

    void* m_object;
    void (*m_deleter)(void*);
};

struct RequestManager_1425e0000
{
    bnet::AsyncOperationProxy FUN_1425f5910(const RequestOwner_1426052e0& a_request);
};

struct ArrayView_1426052e0
{
    const char** m_data;
    unsigned long long m_size;
};

namespace FUN_142665120
{
    struct RetrieveAccountRequest
    {
        RetrieveAccountRequest(void* a_tag, unsigned long long a_user, int a_scheme, ArrayView_1426052e0 a_view, const void* a_callback);
    };
}

struct MemoryFiveArgs_1425e0000
{
    template <class T, class A, class B, class C, class D, class E>
    static T* PlacementNew(void* a_memory, A a_first, B a_second, C a_third, D a_fourth, E a_fifth)
    {
        return ::new (a_memory) T(a_first, a_second, a_third, a_fourth, a_fifth);
    }
};

extern void* (*DAT_1465a34b8)(unsigned long long a_size);
extern RequestManager_1425e0000* DAT_1466a3978;

unsigned long long FUN_1425df9b0(const void* a_user);

bnet::AsyncOperationProxy FUN_1426052e0(const void* a_user, int a_scheme, ArrayView_1426052e0 a_view, const void* a_callback)
{
    AllocatorTag_1425e0000 tag;
    unsigned long long user = FUN_1425df9b0(a_user);
    return DAT_1466a3978->FUN_1425f5910(RequestOwner_1426052e0(FUN_142601650::RequestGuard(MemoryFiveArgs_1425e0000::PlacementNew<FUN_142665120::RetrieveAccountRequest, void*, unsigned long long, int, const ArrayView_1426052e0&, const void*>(DAT_1465a34b8(0x22668), &tag, user, a_scheme, a_view, a_callback))));
}
}   // namespace f4m_1426052e0

// @f4 0x142605400
namespace f4m_142605400 {
// bnet::Account::RetrieveExternalAccount -- src: PDB 1.10.155 (names and signatures)

struct Source {
    char m_data[0x28];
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

struct ExternalAuthInfo {
    char m_pad[0x10];
};

class ExternalAccountInfo;
class HttpResponseInfo;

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

namespace FUN_1426619e0 {
class RetrieveExternalAccountJob;
}
using FUN_1426619e0::RetrieveExternalAccountJob;

class IJobCollection {
public:
    virtual void Add(UniquePtr<RetrieveExternalAccountJob> job) {}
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
    char m_pad[0x198];
};

// The job constructor (0x1426619e0) is not in the shared symbol map: the class sits in a scope named with that
// address placeholder so its undefined constructor symbol binds there.
namespace FUN_1426619e0 {
class RetrieveExternalAccountJob : public FlowBase, public Source {
public:
    RetrieveExternalAccountJob(const GlobalInfo& info, const ExternalAuthInfo& auth,
                               const OnOperationCompleted& done,
                               const Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo>& cb);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
}  // namespace FUN_1426619e0
using FUN_1426619e0::RetrieveExternalAccountJob;

// _impl::UniquePtrFactory::Create<RetrieveExternalAccountJob> (PDB 1.10.155), not in the shared symbol map
UniquePtr<RetrieveExternalAccountJob> FUN_1426017a0(RetrieveExternalAccountJob* p);

class AsyncOperationProxy : public Handle {
public:
    explicit AsyncOperationProxy(Source* s) : Handle(s) {}
};

class Account {
public:
    static AsyncOperationProxy RetrieveExternalAccount(
        const ExternalAuthInfo& auth,
        const Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo>& cb);
};

}  // namespace bnet

extern bnet::Service* DAT_1466a3978;

bnet::AsyncOperationProxy bnet::Account::RetrieveExternalAccount(
    const ExternalAuthInfo& auth,
    const Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo>& cb)
{
    Service* service = DAT_1466a3978;
    GlobalInfo gi;
    OnOperationCompleted done(&service->m_target);
    RetrieveExternalAccountJob* flow = new (DAT_1465a34b8(sizeof(RetrieveExternalAccountJob))) RetrieveExternalAccountJob(gi, auth, done, cb);
    {
        UniquePtr<RetrieveExternalAccountJob> owned = FUN_1426017a0(flow);
        RetrieveExternalAccountJob* p = owned.Get();
        AsyncOperationProxy proxy(p);
        IJobCollection& jobs = DAT_1466a3978->m_jobs;
        jobs.Add(UniquePtr<RetrieveExternalAccountJob>(owned, p));
        return proxy;
    }
}
}   // namespace f4m_142605400

// @f4 0x142605610
namespace f4m_142605610 {
void operator delete(void*, void*) throw();

struct EmptyTag
{
    EmptyTag() {}
};
struct InputArg;
struct ParamArg;
struct ServiceField
{
    uint64_t unk00;
};

struct Source
{
    uint64_t unk00;
};

struct Handle
{
    uint64_t unk00;

    Handle(Source* apSource);
    ~Handle();
};

namespace FUN_1425aed20
{
struct JobPtr
{
    void* pJob;
    void* pRefCount;

    JobPtr(void* apJob);
    JobPtr(const JobPtr& arOther);
    ~JobPtr();
};
}

struct Dispatcher
{
    virtual void Submit(FUN_1425aed20::JobPtr aJob);
};

struct ClientGlobal
{
    uint64_t unk00[2];
    Dispatcher m_dispatcher;
    uint8_t unk18[0x398];
    ServiceField m_service;
};

extern ClientGlobal* DAT_1466a3978;
typedef void* (*AllocFn)(size_t);
extern AllocFn DAT_1465a34b8;

namespace FUN_14266f5f0
{
struct NewGameSessionFlow
{
    uint8_t unk000[0x120];
    Source m_source;
    uint8_t unk128[0x40];

    static void* operator new(size_t, void* apMem) { return apMem; }

    NewGameSessionFlow(const EmptyTag& arTag, InputArg* apInput, ServiceField* const& arService, ParamArg* apParam);
};
}

// src: RTTI (bnet::NewGameSessionFlow launcher)
Handle FUN_142605610(InputArg* apInput, ParamArg* apParam)
{
    ServiceField* pService = &DAT_1466a3978->m_service;
    FUN_14266f5f0::NewGameSessionFlow* pFlow =
        new (DAT_1465a34b8(sizeof(FUN_14266f5f0::NewGameSessionFlow)))
            FUN_14266f5f0::NewGameSessionFlow(EmptyTag(), apInput, pService, apParam);
    Dispatcher& dispatcher = DAT_1466a3978->m_dispatcher;
    dispatcher.Submit(FUN_1425aed20::JobPtr(pFlow));
    return Handle(pFlow ? &pFlow->m_source : 0);
}
}   // namespace f4m_142605610

// @f4 0x1426058c0
namespace f4m_1426058c0 {
// src: reasoned SessionValidateRequest factory 0x1426058c0
extern void* (*DAT_1465a34b8)(unsigned __int64 size);
extern const char* FUN_1425df9b0(void* apSession);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    class Job;

    namespace FUN_14265f520
    {
        struct Request
        {
            Request(const char* apToken, Tag akTag, void* apCallback);

            char data[0x22668];
        };
    }
    using FUN_14265f520::Request;

    namespace FUN_1426017d0
    {
        struct RequestPtr
        {
            RequestPtr(Request* apRequest);
            ~RequestPtr()
            {
                if (pDeleter)
                    pDeleter(pRequest);
                pRequest = 0;
            }

            Request* pRequest;
            void (*pDeleter)(Request*);
        };
    }
    using FUN_1426017d0::RequestPtr;

    struct JobPtr
    {
        JobPtr(RequestPtr&& arPtr) :
            pJob((Job*)arPtr.pRequest),
            pDeleter((void (*)(Job*))arPtr.pDeleter)
        {
            arPtr.pRequest = 0;
            arPtr.pDeleter = 0;
        }
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };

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
AsyncOperationProxy FUN_1426058c0(void* apSession, void* apCallback)
{
    const char* pToken = FUN_1425df9b0(apSession);
    return DAT_1466a3978->FUN_1425f5910(JobPtr(RequestPtr(new (DAT_1465a34b8(sizeof(Request))) Request(pToken, Tag(), apCallback))));
}
}
}   // namespace f4m_1426058c0

// @f4 0x1426059b0
namespace f4m_1426059b0 {
// src: RTTI UsernameValidationRequest in 0x1426059b0
namespace bnet
{
    struct GlobalInfo
    {
    };

    struct HttpResponseInfo;

    template <class Result, class Response>
    struct Callback;

    extern void* (*DAT_1465a34b8)(size_t bytes);

    class UsernameValidationRequest
    {
    public:
        UsernameValidationRequest(const GlobalInfo& globalInfo, const char* username,
            Callback<bool, HttpResponseInfo>& callback);

        enum StorageSize
        {
            RequestStorageSize = 0x22668
        };
    };

    struct OwnedRequest
    {
        UsernameValidationRequest* request;
        void (*destroy)(UsernameValidationRequest* request);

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
    OwnedRequest FUN_1425e0700(UsernameValidationRequest* request);

    AsyncOperationProxy FUN_1426059b0(const char* username, Callback<bool, HttpResponseInfo>& callback)
    {
        GlobalInfo globalInfo;
        return DAT_1466a3978->FUN_1425f5910(FUN_1425e0700(
            new (DAT_1465a34b8(UsernameValidationRequest::RequestStorageSize))
                UsernameValidationRequest(globalInfo, username, callback)));
    }
}
}   // namespace f4m_1426059b0

// @f4 0x142605a60
namespace f4m_142605a60 {
extern void* (*DAT_1465a34b8)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    namespace FUN_14265ce60
    {
        struct Job
        {
            Job(Tag* apTag, const void* apArg1, const void* apArg2,
                const void* apArg3, const void* apArg4);
            ~Job();

            char data[0x22668];
        };
    }
    using FUN_14265ce60::Job;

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
AsyncOperationProxy FUN_142605a60(const void* apArg1, const void* apArg2,
                        const void* apArg3, const void* apArg4)
{
    Tag kTag;
    return DAT_1466a3978->FUN_1425f5910(JobPtr(new (DAT_1465a34b8(sizeof(Job)))
        Job(&kTag, apArg1, apArg2, apArg3, apArg4)));
}
}
}   // namespace f4m_142605a60

// @f4 0x142605b30
namespace f4m_142605b30 {
extern void* (*DAT_1465a34b8)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    namespace FUN_14265cfc0
    {
        struct Job
        {
            Job(Tag akTag, const void* apArg1, const void* apArg2, const void* apArg3);

            char data[0x22668];
        };
    }
    using FUN_14265cfc0::Job;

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
AsyncOperationProxy FUN_142605b30(const void* apArg1, const void* apArg2, const void* apArg3)
{
    return DAT_1466a3978->FUN_1425f5910(JobPtr(new (DAT_1465a34b8(sizeof(Job)))
        Job(Tag(), apArg1, apArg2, apArg3)));
}
}
}   // namespace f4m_142605b30

// @f4 0x142605bf0
namespace f4m_142605bf0 {
extern void* (*DAT_1465a34b8)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    namespace FUN_14265d340
    {
        struct Job
        {
            Job(Tag akTag, const void* apArg1, const void* apArg2, const void* apArg3);

            char data[0x22670];
        };
    }
    using FUN_14265d340::Job;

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
AsyncOperationProxy FUN_142605bf0(const void* apArg1, const void* apArg2, const void* apArg3)
{
    return DAT_1466a3978->FUN_1425f5910(JobPtr(new (DAT_1465a34b8(sizeof(Job)))
        Job(Tag(), apArg1, apArg2, apArg3)));
}
}
}   // namespace f4m_142605bf0

// @f4 0x142605d30
namespace f4m_142605d30 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142605d30(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142605d30

// @f4 0x142605d70
namespace f4m_142605d70 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142605d70(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142605d70

// @f4 0x142605db0
namespace f4m_142605db0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142605db0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142605db0

// @f4 0x142605df0
namespace f4m_142605df0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142605df0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142605df0

// @f4 0x142605e30
namespace f4m_142605e30 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142605e30(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142605e30

// @f4 0x142605e70
namespace f4m_142605e70 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142605e70(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142605e70

// @f4 0x142605eb0
namespace f4m_142605eb0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142605eb0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142605eb0

// @f4 0x142605ef0
namespace f4m_142605ef0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142605ef0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142605ef0

// @f4 0x142605f30
namespace f4m_142605f30 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142605f30(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142605f30

// @f4 0x142605f70
namespace f4m_142605f70 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142605f70(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142605f70
