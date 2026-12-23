// src/f4staging/f4blk_1425e0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include <new>

// @f4 0x1425e3170
namespace f4m_1425e3170 {
void operator delete(void*, void*) throw();

// src: symbol map for Source and Handle.
struct Source
{
    std::aligned_storage<0x2e8, 8>::type state;
};

class Handle
{
public:
    Handle(Source* source);
    ~Handle();

private:
    Source* source;
};

// src: reasoned names for the request interfaces and their shared context.
struct RequestContext
{
};

struct Submission;

class RequestClock
{
public:
    virtual void ReservedOperation0();
    virtual void ReservedOperation1();
    virtual void ReservedOperation2();
    virtual int64_t GetRequestTime();
};

class RequestQueue
{
public:
    virtual void Submit(const Submission& submission);
};

struct RequestServices
{
    void* serviceTable;
    RequestClock clock;
    RequestQueue queue;
    std::aligned_storage<0x398, 8>::type serviceState;
    RequestContext context;
};

// src: reasoned name for the request with the constructor at 0x14261f260.
class Request_FUN_14261f260
{
public:
    Request_FUN_14261f260(int64_t requestData, int64_t options, int64_t userData, int64_t callback,
        int64_t extraData, RequestContext* const& context, int64_t requestTime);

    void* operator new(size_t, void* storage)
    {
        return storage;
    }


    Source* GetSource()
    {
        return &source;
    }

private:
    std::aligned_storage<0x120, 8>::type requestState;
    Source source;
};

// src: reasoned name for the object passed to the submission queue.
struct Submission
{
    Submission(const Submission& other);

    Request_FUN_14261f260* request;
    void* ownership;
};

extern RequestServices* DAT_1466a3978;
extern void* (*DAT_1465a34b8)(size_t);
Submission FUN_1425aed20(Request_FUN_14261f260* request);

// src: reasoned signature for constructing, submitting and returning a request handle.
Handle FUN_1425e3170(int64_t, int64_t requestData, int64_t callback, int64_t options,
    int64_t userData, int64_t extraData)
{
    RequestServices& services = *DAT_1466a3978;
    // Q14: Bind the clock before taking the address of the context.
    RequestClock& clock = services.clock;
    RequestContext* context = &services.context;
    const int64_t requestTime = clock.GetRequestTime();

    void* storage = DAT_1465a34b8(sizeof(Request_FUN_14261f260));
    Request_FUN_14261f260* request = new (storage) Request_FUN_14261f260(
        requestData, options, userData, callback, extraData, context, requestTime);

    RequestServices& submitServices = *DAT_1466a3978;
    RequestQueue& queue = submitServices.queue;
    // Q14: Form the submission before dispatching the queue operation.
    [&queue](const Submission& submission) { queue.Submit(submission); }(FUN_1425aed20(request));

    return Handle(request ? request->GetSource() : nullptr);
}
}   // namespace f4m_1425e3170

// @f4 0x1425e3270
namespace f4m_1425e3270 {
struct _FUN_14262d400;
struct _FUN_1425e0700;
struct InitTag {
    InitTag() {}
};


namespace bnet {
class AsyncOperationProxy {
public:
    void* ptr;
    void (*deleter)(void*);
    ~AsyncOperationProxy();
};
}

void operator delete(void*, void*) throw();

struct ObjectManager {
    bnet::AsyncOperationProxy FUN_1425f5910(const _FUN_1425e0700& handle);
};

extern "C" {
extern void* (*DAT_1465a34b8)(size_t);
extern ObjectManager* DAT_1466a3978;
}

struct _FUN_14262d400 {
    uint8_t data[0x22668];

    _FUN_14262d400(void* a1, const InitTag& a2, void* a3, void* a4, void* a5);

    static void* operator new(size_t, void* p) {
        return p;
    }
};

struct _FUN_1425e0700 {
    void* ptr;
    void (*dtor)(void*);

    _FUN_1425e0700(_FUN_14262d400* obj);
    ~_FUN_1425e0700() {
        if (dtor) {
            dtor(ptr);
        }
    }
};


// src: reasoned name 0x1425e3270
bnet::AsyncOperationProxy CreateAndRegisterObject(void* a1, void* a2, void* a3, void* a4) {
    return DAT_1466a3978->FUN_1425f5910(
        _FUN_1425e0700(new (DAT_1465a34b8(sizeof(_FUN_14262d400))) _FUN_14262d400(a1, InitTag(), a2, a3, a4)));
}
}   // namespace f4m_1425e3270

// @f4 0x1425e3340
namespace f4m_1425e3340 {
extern void* (*DAT_1465a34b8)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session;

    namespace FUN_14262e120
    {
        struct Job
        {
            Job(Session* apSession, Tag akTag, const void* apArg1, const void* apArg2, int aiArg3, const void* apArg4);

            char data[0x22668];
        };
    }
    using FUN_14262e120::Job;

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
AsyncOperationProxy FUN_1425e3340(Session* apSession, const void* apArg1, const void* apArg2, int aiArg3, const void* apArg4)
{
    return DAT_1466a3978->FUN_1425f5910(JobPtr(new (DAT_1465a34b8(sizeof(Job)))
        Job(apSession, Tag(), apArg1, apArg2, aiArg3, apArg4)));
}
}
}   // namespace f4m_1425e3340

// @f4 0x1425e3410
namespace f4m_1425e3410 {
// src: string "/ugc-content/follow" in 0x1425e3410
extern void* (*DAT_1465a34b8)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session;
    struct SessionRef
    {
        Session* pSession;
    };

    namespace FUN_1426249a0
    {
        struct Job
        {
            Job(Session* apSession, Tag akTag, const void* apArg1, const char* apPath, int aiMethod, const void* apArg2);

            char data[0x22668];
        };
    }
    using FUN_1426249a0::Job;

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
AsyncOperationProxy FUN_1425e3410(const SessionRef& arSession, const void* apArg1, const void* apArg2)
{
    Session* pSession = arSession.pSession;
    return DAT_1466a3978->FUN_1425f5910(JobPtr(new (DAT_1465a34b8(sizeof(Job)))
        Job(pSession, Tag(), apArg1, "/ugc-content/follow", 1, apArg2)));
}
}
}   // namespace f4m_1425e3410

// @f4 0x1425e3860
namespace f4m_1425e3860 {
extern void* (*DAT_1465a34b8)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    namespace FUN_142629a10
    {
        struct Job
        {
            Job(const void* apArg1, Tag akTag, const void* apArg2, const void* apArg3);

            char data[0x22668];
        };
    }
    using FUN_142629a10::Job;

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
AsyncOperationProxy FUN_1425e3860(const void* apArg1, const void* apArg2, const void* apArg3)
{
    return DAT_1466a3978->FUN_1425f5910(JobPtr(new (DAT_1465a34b8(sizeof(Job)))
        Job(apArg1, Tag(), apArg2, apArg3)));
}
}
}   // namespace f4m_1425e3860

// @f4 0x1425e3960
namespace f4m_1425e3960 {
extern void* (*DAT_1465a34b8)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    namespace FUN_14262a5c0
    {
        struct Job
        {
            Job(const void* apArg1, Tag akTag, const void* apArg2, const void* apArg3);

            char data[0x22668];
        };
    }
    using FUN_14262a5c0::Job;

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
AsyncOperationProxy FUN_1425e3960(const void* apArg1, const void* apArg2, const void* apArg3)
{
    return DAT_1466a3978->FUN_1425f5910(JobPtr(new (DAT_1465a34b8(sizeof(Job)))
        Job(apArg1, Tag(), apArg2, apArg3)));
}
}
}   // namespace f4m_1425e3960

// @f4 0x1425e3a40
namespace f4m_1425e3a40 {
// src: string "/ugc-content/list/me" in 0x1425e3a40
struct RequestOwner_1425e0000
{
    void* m_object;
    void (*m_deleter)(void*);
    ~RequestOwner_1425e0000()
    {
        if (m_deleter)
            m_deleter(m_object);
        m_object = 0;
    }
};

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

struct RequestManager_1425e0000
{
    bnet::AsyncOperationProxy FUN_1425f5910(const RequestOwner_1425e0000& a_request);
};

struct CbBase_14262e470;

namespace bnet
{
    class User;

    class UgcListContentRequest
    {
    public:
        UgcListContentRequest(const void* a_user, const void* a_tag, const void* a_path, const CbBase_14262e470& a_callback);
    };
}

struct MemoryFourArgs_1425e0000
{
    template <class T, class A, class B, class C, class D>
    static T* PlacementNew(void* a_memory, A a_first, B a_second, C a_third, D a_fourth)
    {
        return ::new (a_memory) T(a_first, a_second, a_third, a_fourth);
    }
};

extern void* (*DAT_1465a34b8)(unsigned long long a_size);
extern RequestManager_1425e0000* DAT_1466a3978;

RequestOwner_1425e0000 FUN_1425e0700(void* a_object);

bnet::AsyncOperationProxy FUN_1425e3a40(const bnet::User& a_user, const CbBase_14262e470& a_callback)
{
    AllocatorTag_1425e0000 tag;
    return DAT_1466a3978->FUN_1425f5910(FUN_1425e0700(MemoryFourArgs_1425e0000::PlacementNew<bnet::UgcListContentRequest, const void*, const void*, const void*, const CbBase_14262e470&>(DAT_1465a34b8(0x22668), &a_user, &tag, "/ugc-content/list/me", a_callback)));
}
}   // namespace f4m_1425e3a40

// @f4 0x1425e3b00
namespace f4m_1425e3b00 {
void operator delete(void*, void*) throw();

namespace bnet {
class AsyncOperationProxy {
public:
    uint64_t val;
    ~AsyncOperationProxy();
};
}

typedef void* (*BnetAllocFn)(size_t size);
typedef void (*BnetFreeFn)(void* ptr);
extern BnetAllocFn DAT_1465a34b8;
extern BnetFreeFn DAT_1465a34c0;

struct BrowseBase {
    uint8_t pad00[0x1258];
};

struct BrowseListener {
    uint8_t dummy;
};

struct BrowseCallback : BrowseBase, BrowseListener {};

namespace FUN_142621da0 {
struct UgcBrowseRequest {
    uint8_t data[0x22668];

    void* operator new(size_t, void* p) {
        return p;
    }

    UgcBrowseRequest(
        void* a1,
        void* a2,
        const char* endpoint,
        BrowseListener* listener,
        BrowseCallback* callback,
        void* reserved,
        void* userData);
};
}

namespace FUN_1425e0700 {
struct SmartPtr {
    void* ptr;
    void (*deleter)(void*);

    SmartPtr(void* p);
    ~SmartPtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};
}



struct RequestMgr {
    bnet::AsyncOperationProxy FUN_1425f5910(const FUN_1425e0700::SmartPtr& sp);
};

extern RequestMgr* DAT_1466a3978;

bnet::AsyncOperationProxy FUN_1425e3b00(void* a1, BrowseCallback* callback, void* userData) {
    uint8_t tag;
    void* mem = DAT_1465a34b8(sizeof(FUN_142621da0::UgcBrowseRequest));
    return DAT_1466a3978->FUN_1425f5910(
        FUN_1425e0700::SmartPtr(
            new (mem) FUN_142621da0::UgcBrowseRequest(
                a1, &tag, "/ugc-content/list/me", callback, callback, 0, userData)));
}
}   // namespace f4m_1425e3b00

// @f4 0x1425e3be0
namespace f4m_1425e3be0 {
// src: reasoned UgcListBlacklistedRequest wrapper 0x1425e3be0
struct RequestOwner_1425e0000
{
    void* m_object;
    void (*m_deleter)(void*);
    ~RequestOwner_1425e0000()
    {
        if (m_deleter)
            m_deleter(m_object);
        m_object = 0;
    }
};

namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* m_observer;
        ~AsyncOperationProxy();
    };

    class Session
    {
    public:
        Session() {}
    };
    class BlacklistCallback;

    class UgcListBlacklistedRequest
    {
    public:
        UgcListBlacklistedRequest(const Session* a_session, const BlacklistCallback& a_callback);
    };

    namespace _impl
    {
        struct Memory
        {
            template <class T, class A, class B>
            static T* PlacementNew(void* a_memory, A a_first, B a_second)
            {
                return ::new (a_memory) T(a_first, a_second);
            }
        };
    }
}

struct RequestManager_1425e0000
{
    bnet::AsyncOperationProxy FUN_1425f5910(const RequestOwner_1425e0000& a_request);
};

extern void* (*DAT_1465a34b8)(unsigned long long a_size);
extern RequestManager_1425e0000* DAT_1466a3978;

RequestOwner_1425e0000 FUN_1425e0700(void* a_object);

bnet::AsyncOperationProxy FUN_1425e3be0(const bnet::BlacklistCallback& a_callback)
{
    bnet::Session session;
    return DAT_1466a3978->FUN_1425f5910(FUN_1425e0700(bnet::_impl::Memory::PlacementNew<bnet::UgcListBlacklistedRequest, const bnet::Session*, const bnet::BlacklistCallback&>(DAT_1465a34b8(0x22668), &session, a_callback)));
}
}   // namespace f4m_1425e3be0

// @f4 0x1425e3c80
namespace f4m_1425e3c80 {
extern void* (*DAT_1465a34b8)(size_t size);

struct CbBase_14262f680
{
    uint8_t m_callbackData[8];
};

struct RequestTag
{
    uint8_t m_tag;
};

namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* pImpl;
        ~AsyncOperationProxy();
    };

    class UgcListCategoriesRequest
    {
    public:
        UgcListCategoriesRequest(const void* apTag, bool abFlag, const CbBase_14262f680& arCallback);

        uint8_t m_requestData[0x22668];
    };

    struct Ugc
    {
        static AsyncOperationProxy ListCategories(const CbBase_14262f680& arCallback);
    };
}

namespace FUN_1425e0700
{
    struct RequestPtr
    {
        void* pObj;
        void (*pDeleter)(void*);

        explicit RequestPtr(bnet::UgcListCategoriesRequest* apRequest);

        ~RequestPtr()
        {
            if (pDeleter)
            {
                pDeleter(pObj);
            }
        }
    };
}

class RequestDispatcher
{
public:
    bnet::AsyncOperationProxy FUN_1425f5910(const FUN_1425e0700::RequestPtr& arRequest);
};

extern RequestDispatcher* DAT_1466a3978;

// src: reasoned from bnet::UgcListCategoriesRequest (0x14262f850)
bnet::AsyncOperationProxy bnet::Ugc::ListCategories(const CbBase_14262f680& arCallback)
{
    RequestTag kTag;
    void* pMem = DAT_1465a34b8(sizeof(bnet::UgcListCategoriesRequest));
    return DAT_1466a3978->FUN_1425f5910(FUN_1425e0700::RequestPtr(new (pMem) bnet::UgcListCategoriesRequest(&kTag, false, arCallback)));
}
}   // namespace f4m_1425e3c80

// @f4 0x1425e3d20
namespace f4m_1425e3d20 {
// src: RTTI UgcCategoryCountRequest in 0x1425e3d20
namespace bnet
{
    struct GlobalInfo
    {
    };

    struct HttpResponseInfo;

    template <class Result, class Response>
    struct Callback;

    extern void* (*DAT_1465a34b8)(size_t bytes);

    class UgcCategoryCountRequest_FUN_142625a70
    {
    public:
        UgcCategoryCountRequest_FUN_142625a70(const GlobalInfo& globalInfo, const char* category,
            Callback<bool, HttpResponseInfo>& callback);

        enum StorageSize
        {
            RequestStorageSize = 0x22668
        };
    };

    struct OwnedRequest
    {
        UgcCategoryCountRequest_FUN_142625a70* request;
        void (*destroy)(UgcCategoryCountRequest_FUN_142625a70* request);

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
    OwnedRequest FUN_1425e0700(UgcCategoryCountRequest_FUN_142625a70* request);

    AsyncOperationProxy FUN_1425e3d20(const char* category, Callback<bool, HttpResponseInfo>& callback)
    {
        GlobalInfo globalInfo;
        return DAT_1466a3978->FUN_1425f5910(FUN_1425e0700(
            new (DAT_1465a34b8(UgcCategoryCountRequest_FUN_142625a70::RequestStorageSize))
                UgcCategoryCountRequest_FUN_142625a70(globalInfo, category, callback)));
    }
}
}   // namespace f4m_1425e3d20

// @f4 0x1425e3dd0
namespace f4m_1425e3dd0 {
// src: string "/ugc-workshop/list" in 0x1425e3dd0
extern void* (*DAT_1465a34b8)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session;

    namespace FUN_142621ca0
    {
        struct Job
        {
            Job(Session* apSession, Tag akTag, const char* apPath, const void* apArg1, const void* apArg2, const void* apArg3);

            char data[0x22668];
        };
    }
    using FUN_142621ca0::Job;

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
AsyncOperationProxy FUN_1425e3dd0(Session* apSession, const void* apArg1, const void* apArg2, const void* apArg3)
{
    return DAT_1466a3978->FUN_1425f5910(JobPtr(new (DAT_1465a34b8(sizeof(Job)))
        Job(apSession, Tag(), "/ugc-workshop/list", apArg1, apArg2, apArg3)));
}
}
}   // namespace f4m_1425e3dd0

// @f4 0x1425e3ea0
namespace f4m_1425e3ea0 {
extern void* (*DAT_1465a34b8)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    namespace FUN_14263d140
    {
        struct Job
        {
            Job(Tag akTag, const void* apArg1, const void* apArg2, const void* apArg3);

            char data[0x22668];
        };
    }
    using FUN_14263d140::Job;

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
AsyncOperationProxy FUN_1425e3ea0(const void* apArg1, const void* apArg2, const void* apArg3)
{
    return DAT_1466a3978->FUN_1425f5910(JobPtr(new (DAT_1465a34b8(sizeof(Job)))
        Job(Tag(), apArg1, apArg2, apArg3)));
}
}
}   // namespace f4m_1425e3ea0

// @f4 0x1425e3f60
namespace f4m_1425e3f60 {
struct _FUN_14263d230;
struct _FUN_1425e0700;
struct InitTag {
    InitTag() {}
};


namespace bnet {
class AsyncOperationProxy {
public:
    void* ptr;
    void (*deleter)(void*);
    ~AsyncOperationProxy();
};
}

void operator delete(void*, void*) throw();

struct ObjectManager {
    bnet::AsyncOperationProxy FUN_1425f5910(const _FUN_1425e0700& handle);
};

extern "C" {
extern void* (*DAT_1465a34b8)(size_t);
extern ObjectManager* DAT_1466a3978;
}

struct _FUN_14263d230 {
    uint8_t data[0x22668];

    _FUN_14263d230(void* a1, const InitTag& a2, void* a3, void* a4, void* a5);

    static void* operator new(size_t, void* p) {
        return p;
    }
};

struct _FUN_1425e0700 {
    void* ptr;
    void (*dtor)(void*);

    _FUN_1425e0700(_FUN_14263d230* obj);
    ~_FUN_1425e0700() {
        if (dtor) {
            dtor(ptr);
        }
    }
};


// src: reasoned name 0x1425e3f60
bnet::AsyncOperationProxy FUN_1425e3f60(void* a1, void* a2, void* a3, void* a4) {
    return DAT_1466a3978->FUN_1425f5910(
        _FUN_1425e0700(new (DAT_1465a34b8(sizeof(_FUN_14263d230))) _FUN_14263d230(a1, InitTag(), a2, a3, a4)));
}
}   // namespace f4m_1425e3f60
