// src/f4staging/f4blk_1425e0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1425e4030
namespace f4m_1425e4030 {
extern void* (*DAT_1465a34b8)(size_t size);
void operator delete(void*, void*) throw();


namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* pImpl;
        ~AsyncOperationProxy();
    };
}

struct CbBase_14262f680
{
    uint8_t data[8];
};

struct RequestTag
{
    uint8_t unused;
};

namespace bnet
{
    class UgcListCategoriesRequest
    {
    public:
        static void* operator new(size_t, void* apMem)
        {
            return apMem;
        }


        UgcListCategoriesRequest(const void* apTag, bool abFlag, const CbBase_14262f680& arCallback);

        uint8_t data[0x22668];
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

bnet::AsyncOperationProxy FUN_1425e4030(const CbBase_14262f680& arCallback)
{
    RequestTag kTag;
    void* pMem = DAT_1465a34b8(sizeof(bnet::UgcListCategoriesRequest));
    return DAT_1466a3978->FUN_1425f5910(FUN_1425e0700::RequestPtr(new (pMem) bnet::UgcListCategoriesRequest(&kTag, true, arCallback)));
}
}   // namespace f4m_1425e4030

// @f4 0x1425e40d0
namespace f4m_1425e40d0 {
// src: reasoned UgcListDlcRequest wrapper 0x1425e40d0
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

struct CbBase_142631970;

namespace bnet
{
    struct UgcListDlcRequest
    {
        UgcListDlcRequest(const void* a_tag, const CbBase_142631970& a_callback);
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

extern void* (*DAT_1465a34b8)(unsigned long long a_size);
extern RequestManager_1425e0000* DAT_1466a3978;

RequestOwner_1425e0000 FUN_1425e0700(void* a_object);

bnet::AsyncOperationProxy FUN_1425e40d0(const CbBase_142631970& a_callback)
{
    AllocatorTag_1425e0000 tag;
    return DAT_1466a3978->FUN_1425f5910(FUN_1425e0700(bnet::_impl::Memory::PlacementNew<bnet::UgcListDlcRequest, const void*, const CbBase_142631970&>(DAT_1465a34b8(0x22668), &tag, a_callback)));
}
}   // namespace f4m_1425e40d0

// @f4 0x1425e4170
namespace f4m_1425e4170 {
extern void* (*DAT_1465a34b8)(size_t aSize);
extern const char DAT_14304ad90[];

namespace bnet
{
    class Session
    {
    };

    struct UgcListFeaturedContentOptions;
    class UgcContentListCallback;

    class Request
    {
    public:
        virtual ~Request();

        static void* operator new(size_t, void* apMemory) { return apMemory; }
        static void operator delete(void*, void*) {}
    };

    class UgcListFeaturedContentRequest : public Request
    {
    public:
        UgcListFeaturedContentRequest(const Session* apSession, const char* apPath, const UgcListFeaturedContentOptions& arOptions, const UgcContentListCallback& arCallback);

        unsigned char pad08[0x22668 - 8];
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData;
    };
}

struct RequestHandle
{
    ~RequestHandle()
    {
        if (pfnDestroy)
        {
            pfnDestroy(pRequest);
        }
        pRequest = 0;
    }

    bnet::Request* pRequest;
    void (*pfnDestroy)(bnet::Request* apRequest);
};

RequestHandle FUN_1425e0700(bnet::Request* apRequest);

class RequestManager
{
public:
    bnet::AsyncOperationProxy FUN_1425f5910(RequestHandle&& arHandle);
};

extern RequestManager* DAT_1466a3978;

bnet::AsyncOperationProxy FUN_1425e4170(const bnet::UgcListFeaturedContentOptions& arOptions, const bnet::UgcContentListCallback& arCallback)
{
    bnet::Session session;
    return DAT_1466a3978->FUN_1425f5910(FUN_1425e0700(new (DAT_1465a34b8(sizeof(bnet::UgcListFeaturedContentRequest))) bnet::UgcListFeaturedContentRequest(&session, DAT_14304ad90, arOptions, arCallback)));
}
}   // namespace f4m_1425e4170

// @f4 0x1425e4230
namespace f4m_1425e4230 {
// src: string "/ugc-workshop/list/featured-mods" in 0x1425e4230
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
    class UgcContentListCallback;

    class UgcListFeaturedContentRequest
    {
    public:
        UgcListFeaturedContentRequest(const Session* a_session, const char* a_path, const UgcContentListCallback& a_callback);
    };
}

struct RequestManager_1425e0000
{
    bnet::AsyncOperationProxy FUN_1425f5910(const RequestOwner_1425e0000& a_request);
};

struct MemoryThreeArgs_1425e0000
{
    template <class T, class A, class B, class C>
    static T* PlacementNew(void* a_memory, A a_first, B a_second, C a_third)
    {
        return ::new (a_memory) T(a_first, a_second, a_third);
    }
};

extern void* (*DAT_1465a34b8)(unsigned long long a_size);
extern RequestManager_1425e0000* DAT_1466a3978;

RequestOwner_1425e0000 FUN_1425e0700(void* a_object);

bnet::AsyncOperationProxy FUN_1425e4230(const bnet::UgcContentListCallback& a_callback)
{
    bnet::Session session;
    return DAT_1466a3978->FUN_1425f5910(FUN_1425e0700(MemoryThreeArgs_1425e0000::PlacementNew<bnet::UgcListFeaturedContentRequest, const bnet::Session*, const char*, const bnet::UgcContentListCallback&>(DAT_1465a34b8(0x22668), &session, "/ugc-workshop/list/featured-mods", a_callback)));
}
}   // namespace f4m_1425e4230

// @f4 0x1425e42d0
namespace f4m_1425e42d0 {
extern "C" void* (*g_1465a34b8)(size_t aSize);

// src: string "/ugc-workshop/list/featured-cc-mods" in 0x1425e42d0
namespace bnet
{
    class Session
    {
    };

    struct UgcListFeaturedContentOptions;
    class UgcContentListCallback;

    class Request
    {
    public:
        virtual ~Request();

        static void* operator new(size_t, void* apMemory) { return apMemory; }
        static void operator delete(void*, void*) {}
    };

    class UgcListFeaturedContentRequest : public Request
    {
    public:
        UgcListFeaturedContentRequest(const Session* apSession, const char* apPath, const UgcListFeaturedContentOptions& arOptions, const UgcContentListCallback& arCallback);

        unsigned char pad08[0x22668 - 8];
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData;
    };
}

struct RequestHandle
{
    ~RequestHandle()
    {
        if (pfnDestroy)
        {
            pfnDestroy(pRequest);
        }
        pRequest = 0;
    }

    bnet::Request* pRequest;
    void (*pfnDestroy)(bnet::Request* apRequest);
};

RequestHandle FUN_1425e0700(bnet::Request* apRequest);

class RequestManager
{
public:
    bnet::AsyncOperationProxy FUN_1425f5910(RequestHandle&& arHandle);
};

extern RequestManager* g_1466a3978;

bnet::AsyncOperationProxy FUN_1425e42d0(const bnet::UgcListFeaturedContentOptions& arOptions, const bnet::UgcContentListCallback& arCallback)
{
    bnet::Session session;
    return g_1466a3978->FUN_1425f5910(FUN_1425e0700(new (g_1465a34b8(sizeof(bnet::UgcListFeaturedContentRequest))) bnet::UgcListFeaturedContentRequest(&session, "/ugc-workshop/list/featured-cc-mods", arOptions, arCallback)));
}
}   // namespace f4m_1425e42d0

// @f4 0x1425e4390
namespace f4m_1425e4390 {
// src: string "/ugc-workshop/list/featured-cc-mods" in 0x1425e4390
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
    class UgcContentListCallback;

    class UgcListFeaturedContentRequest
    {
    public:
        UgcListFeaturedContentRequest(const Session* a_session, const char* a_path, const UgcContentListCallback& a_callback);
    };
}

struct RequestManager_1425e0000
{
    bnet::AsyncOperationProxy FUN_1425f5910(const RequestOwner_1425e0000& a_request);
};

struct MemoryThreeArgs_1425e0000
{
    template <class T, class A, class B, class C>
    static T* PlacementNew(void* a_memory, A a_first, B a_second, C a_third)
    {
        return ::new (a_memory) T(a_first, a_second, a_third);
    }
};

extern void* (*DAT_1465a34b8)(unsigned long long a_size);
extern RequestManager_1425e0000* DAT_1466a3978;

RequestOwner_1425e0000 FUN_1425e0700(void* a_object);

bnet::AsyncOperationProxy FUN_1425e4390(const bnet::UgcContentListCallback& a_callback)
{
    bnet::Session session;
    return DAT_1466a3978->FUN_1425f5910(FUN_1425e0700(MemoryThreeArgs_1425e0000::PlacementNew<bnet::UgcListFeaturedContentRequest, const bnet::Session*, const char*, const bnet::UgcContentListCallback&>(DAT_1465a34b8(0x22668), &session, "/ugc-workshop/list/featured-cc-mods", a_callback)));
}
}   // namespace f4m_1425e4390

// @f4 0x1425e4430
namespace f4m_1425e4430 {
// src: string "/ugc-workshop/list/featured-cc-mods" in 0x1425e4430
namespace bnet
{
    template <class T> class UniquePtr
    {
    public:
        T* ptr;
        void (*release)(T*);

        ~UniquePtr()
        {
            if (release)
                release(ptr);
            ptr = 0;
        }
    };

    class Session;
    struct UgcListFeaturedContentOptions;
    class UgcContentListCallback;

    struct HttpRequestBase
    {
    };

    class AsyncOperationProxy
    {
    public:
        void* value;
        ~AsyncOperationProxy();
    };

    struct HttpClient
    {
        AsyncOperationProxy FUN_1425f5910(const UniquePtr<HttpRequestBase>& request);
    };

    extern void* (*DAT_1465a34b8)(size_t size);
    extern HttpClient* DAT_1466a3978;

    class UgcListFeaturedContentRequest : public HttpRequestBase
    {
    public:
        UgcListFeaturedContentRequest(const char* apEndpoint, const Session* apSession, const char* apPath,
                                      const UgcListFeaturedContentOptions& arOptions, const UgcContentListCallback& arCallback);
    };

    UniquePtr<HttpRequestBase> FUN_1425e0700(UgcListFeaturedContentRequest* apRequest);

    class Session
    {
    public:
        Session() {}
    };

    AsyncOperationProxy FUN_1425e4430(const char* apEndpoint, const UgcListFeaturedContentOptions& arOptions, const UgcContentListCallback& arCallback)
    {
        Session session;
        return DAT_1466a3978->FUN_1425f5910(FUN_1425e0700(new (DAT_1465a34b8(0x22668)) UgcListFeaturedContentRequest(
            apEndpoint, &session, "/ugc-workshop/list/featured-cc-mods", arOptions, arCallback)));
    }
}
}   // namespace f4m_1425e4430

// @f4 0x1425e44f0
namespace f4m_1425e44f0 {
// src: string "/ugc-workshop/list/featured-cc-mods" in 0x1425e44f0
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

    class User;
    class Session
    {
    public:
        Session() {}
    };
    class UgcContentListCallback;

    class UgcListFeaturedContentRequest
    {
    public:
        UgcListFeaturedContentRequest(const char* a_user, const Session* a_tag, const char* a_path, const UgcContentListCallback& a_callback);
    };
}

struct RequestManager_1425e0000
{
    bnet::AsyncOperationProxy FUN_1425f5910(const RequestOwner_1425e0000& a_request);
};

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

bnet::AsyncOperationProxy FUN_1425e44f0(const bnet::User& a_user, const bnet::UgcContentListCallback& a_callback)
{
    bnet::Session tag;
    return DAT_1466a3978->FUN_1425f5910(FUN_1425e0700(MemoryFourArgs_1425e0000::PlacementNew<bnet::UgcListFeaturedContentRequest, const char*, const bnet::Session*, const char*, const bnet::UgcContentListCallback&>(DAT_1465a34b8(0x22668), reinterpret_cast<const char*>(&a_user), &tag, "/ugc-workshop/list/featured-cc-mods", a_callback)));
}
}   // namespace f4m_1425e44f0

// @f4 0x1425e45b0
namespace f4m_1425e45b0 {
// src: string "/ugc-content/list/followed" in 0x1425e45b0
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

bnet::AsyncOperationProxy FUN_1425e45b0(const bnet::User& a_user, const CbBase_14262e470& a_callback)
{
    AllocatorTag_1425e0000 tag;
    return DAT_1466a3978->FUN_1425f5910(FUN_1425e0700(MemoryFourArgs_1425e0000::PlacementNew<bnet::UgcListContentRequest, const void*, const void*, const void*, const CbBase_14262e470&>(DAT_1465a34b8(0x22668), &a_user, &tag, "/ugc-content/list/followed", a_callback)));
}
}   // namespace f4m_1425e45b0

// @f4 0x1425e4670
namespace f4m_1425e4670 {
// src: string in the exe ("/ugc-content/list/followed") in 0x1425e4670
extern void* (*DAT_1465a34b8)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
    };

    class UgcBrowseRequest
    {
    public:
        UgcBrowseRequest(void* apSession, void* apTag, void* apPath, void* apListener, void* apOwner, void* apContext,
            void* apCallback);

        char data[0x22668];
    };

    struct OwnerBase
    {
        char header[0x1258];
    };
    struct OwnerContext
    {
        char context[0x60];
    };
    struct OwnerListener
    {
        void* listener;
    };
    struct Owner : public OwnerBase, public OwnerContext, public OwnerListener
    {
    };

    namespace FUN_1425e0700
    {
        struct JobPtr
        {
            JobPtr(UgcBrowseRequest* apJob);
            ~JobPtr()
            {
                if (pDeleter)
                    pDeleter(pJob);
                pJob = 0;
            }

            UgcBrowseRequest* pJob;
            void (*pDeleter)(UgcBrowseRequest*);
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
    AsyncOperationProxy FUN_1425e4670(void* apSession, Owner* apOwner, void* apCallback)
    {
        Tag kTag;
        return DAT_1466a3978->FUN_1425f5910(JobPtr(new (DAT_1465a34b8(sizeof(UgcBrowseRequest)))
            UgcBrowseRequest(apSession, &kTag, const_cast<char*>("/ugc-content/list/followed"), static_cast<OwnerListener*>(apOwner), apOwner,
                static_cast<OwnerContext*>(apOwner), apCallback)));
    }
}
}   // namespace f4m_1425e4670

// @f4 0x1425e4760
namespace f4m_1425e4760 {
// src: inferred bnet request helper 0x1425e4760
extern void* (*DAT_1465a34b8)(size_t auiSize);

struct EmptyArg {
    EmptyArg() {}
};

namespace bnet {
class AsyncOperationProxy {
public:
    uint64_t uiData;
    ~AsyncOperationProxy();
};
}

namespace FUN_1426374b0 {
struct DerivedRequest {
    uint8_t ucData[0x22668];
    DerivedRequest(const void* apArg1, const EmptyArg& arArg3, const void* apArg2);
};
}

namespace FUN_1425e0700 {
struct ManagedPtr {
    void* pPtr;
    void (*pDeleter)(void*);

    explicit ManagedPtr(FUN_1426374b0::DerivedRequest* apReq);
    ~ManagedPtr() {
        if (pDeleter) {
            pDeleter(pPtr);
        }
        pPtr = 0;
    }
};
}

struct RequestManager {
    bnet::AsyncOperationProxy FUN_1425f5910(const FUN_1425e0700::ManagedPtr& arReq);
};

extern RequestManager* DAT_1466a3978;

bnet::AsyncOperationProxy FUN_1425e4760(const void* apArg1, const void* apArg2) {
    return DAT_1466a3978->FUN_1425f5910(
        FUN_1425e0700::ManagedPtr(
            new (DAT_1465a34b8(sizeof(FUN_1426374b0::DerivedRequest)))
                FUN_1426374b0::DerivedRequest(apArg1, EmptyArg(), apArg2)));
}
}   // namespace f4m_1425e4760

// @f4 0x1425e4810
namespace f4m_1425e4810 {
extern void* (*DAT_1465a34b8)(size_t);

struct EmptyTag {
};

namespace FUN_1426386b0 {
struct RequestObject {
    uint8_t storage[0x22668];

    void* operator new(size_t, void* memory) {
        return memory;
    }

    RequestObject(const void* requestData, const EmptyTag* tag, uint32_t flags, const void* callback);
};
}

void operator delete(void*, void*) throw();

namespace bnet {
class AsyncOperationProxy {
public:
    uint64_t data[2];

    ~AsyncOperationProxy();
};
}

namespace FUN_1425e0700 {
struct ScopedRequest {
    void* ptr;
    void (*deleter)(void*);

    ScopedRequest(FUN_1426386b0::RequestObject* obj);

    ~ScopedRequest() {
        if (deleter) {
            deleter(ptr);
        }
    }
};
}

struct FlowManager {
    bnet::AsyncOperationProxy FUN_1425f5910(const FUN_1425e0700::ScopedRequest& request);
};

extern FlowManager* DAT_1466a3978;

bnet::AsyncOperationProxy FUN_1425e4810(const void* requestData, uint32_t flags, const void* callback) {
    EmptyTag tag;
    return DAT_1466a3978->FUN_1425f5910(
        FUN_1425e0700::ScopedRequest(
            new (DAT_1465a34b8(sizeof(FUN_1426386b0::RequestObject)))
                FUN_1426386b0::RequestObject(requestData, &tag, flags, callback)));
}
}   // namespace f4m_1425e4810

// @f4 0x1425e48d0
namespace f4m_1425e48d0 {
// src: reasoned ListPlatformsRequest wrapper 0x1425e48d0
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

namespace FUN_142633a70
{
    struct ListPlatformsRequest
    {
        ListPlatformsRequest(void* a_tag, void* a_callback);
    };
}

namespace bnet
{
    namespace _impl
    {
        struct Memory
        {
            template <class T>
            static T* PlacementNew(void* a_memory, void* a_tag, void* a_callback)
            {
                return ::new (a_memory) T(a_tag, a_callback);
            }
        };
    }
}

extern void* (*DAT_1465a34b8)(unsigned long long a_size);
extern RequestManager_1425e0000* DAT_1466a3978;

RequestOwner_1425e0000 FUN_1425e0700(void* a_object);

bnet::AsyncOperationProxy FUN_1425e48d0(void* a_callback)
{
    AllocatorTag_1425e0000 tag;
    return DAT_1466a3978->FUN_1425f5910(FUN_1425e0700(bnet::_impl::Memory::PlacementNew<FUN_142633a70::ListPlatformsRequest>(DAT_1465a34b8(0x22668), &tag, a_callback)));
}
}   // namespace f4m_1425e48d0

// @f4 0x1425e4970
namespace f4m_1425e4970 {
// src: reasoned ListProducts wrapper 0x1425e4970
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

struct ListProductsRequest
{
    ListProductsRequest(void* a_tag, void* a_callback);
};

namespace bnet
{
    namespace _impl
    {
        struct Memory
        {
            template <class T>
            static T* PlacementNew(void* a_memory, void* a_tag, void* a_callback)
            {
                return ::new (a_memory) T(a_tag, a_callback);
            }
        };
    }
}

extern void* (*DAT_1465a34b8)(unsigned long long a_size);
extern RequestManager_1425e0000* DAT_1466a3978;

RequestOwner_1425e0000 FUN_1425e0700(void* a_object);

bnet::AsyncOperationProxy FUN_1425e4970(void* a_callback)
{
    AllocatorTag_1425e0000 tag;
    return DAT_1466a3978->FUN_1425f5910(FUN_1425e0700(bnet::_impl::Memory::PlacementNew<ListProductsRequest>(DAT_1465a34b8(0x22668), &tag, a_callback)));
}
}   // namespace f4m_1425e4970

// @f4 0x1425e4a10
namespace f4m_1425e4a10 {
// src: string "/ugc-content/list/subscribe" in 0x1425e4a10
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

bnet::AsyncOperationProxy FUN_1425e4a10(const bnet::User& a_user, const CbBase_14262e470& a_callback)
{
    AllocatorTag_1425e0000 tag;
    return DAT_1466a3978->FUN_1425f5910(FUN_1425e0700(MemoryFourArgs_1425e0000::PlacementNew<bnet::UgcListContentRequest, const void*, const void*, const void*, const CbBase_14262e470&>(DAT_1465a34b8(0x22668), &a_user, &tag, "/ugc-content/list/subscribe", a_callback)));
}
}   // namespace f4m_1425e4a10

// @f4 0x1425e4ad0
namespace f4m_1425e4ad0 {
// src: string in the exe ("/ugc-content/list/subscribe") in 0x1425e4ad0
extern void* (*DAT_1465a34b8)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
    };

    class UgcBrowseRequest
    {
    public:
        UgcBrowseRequest(void* apSession, void* apTag, void* apPath, void* apListener, void* apOwner, void* apContext,
            void* apCallback);

        char data[0x22668];
    };

    struct OwnerBase
    {
        char header[0x1258];
    };
    struct OwnerContext
    {
        char context[0x60];
    };
    struct OwnerListener
    {
        void* listener;
    };
    struct Owner : public OwnerBase, public OwnerContext, public OwnerListener
    {
    };

    namespace FUN_1425e0700
    {
        struct JobPtr
        {
            JobPtr(UgcBrowseRequest* apJob);
            ~JobPtr()
            {
                if (pDeleter)
                    pDeleter(pJob);
                pJob = 0;
            }

            UgcBrowseRequest* pJob;
            void (*pDeleter)(UgcBrowseRequest*);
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
    AsyncOperationProxy FUN_1425e4ad0(void* apSession, Owner* apOwner, void* apCallback)
    {
        Tag kTag;
        return DAT_1466a3978->FUN_1425f5910(JobPtr(new (DAT_1465a34b8(sizeof(UgcBrowseRequest)))
            UgcBrowseRequest(apSession, &kTag, const_cast<char*>("/ugc-content/list/subscribe"), static_cast<OwnerListener*>(apOwner), apOwner,
                static_cast<OwnerContext*>(apOwner), apCallback)));
    }
}
}   // namespace f4m_1425e4ad0

// @f4 0x1425e4bc0
namespace f4m_1425e4bc0 {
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


namespace FUN_14263e080 {
struct RequestObj {
    uint8_t data[0x22668];
    void* operator new(size_t, void* p) { return p; }
    RequestObj(void* context, void* tag, void* argument, int32_t id, void* options);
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

bnet::AsyncOperationProxy FUN_1425e4bc0(void* context, void* argument, int32_t id, void* options) {
    uint8_t tag;
    void* mem = DAT_1465a34b8(sizeof(FUN_14263e080::RequestObj));
    return DAT_1466a3978->FUN_1425f5910(
        FUN_1425e0700::SmartPtr(new (mem) FUN_14263e080::RequestObj(context, &tag, argument, id, options)));
}
}   // namespace f4m_1425e4bc0

// @f4 0x1425e4c90
namespace f4m_1425e4c90 {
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

    struct Arg
    {
        void* p0;
        void* p1;
    };

    namespace FUN_14263fab0
    {
        struct Job
        {
            Job(Session* apSession, Tag akTag, Arg akArg, const void* apArg1);

            char data[0x22668];
        };
    }
    using FUN_14263fab0::Job;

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
AsyncOperationProxy FUN_1425e4c90(const SessionRef& arSession, const Arg* apArg, const void* apArg1)
{
    Session* pSession = arSession.pSession;
    return DAT_1466a3978->FUN_1425f5910(JobPtr(new (DAT_1465a34b8(sizeof(Job)))
        Job(pSession, Tag(), *apArg, apArg1)));
}
}
}   // namespace f4m_1425e4c90

// @f4 0x1425e4d60
namespace f4m_1425e4d60 {
struct _FUN_14263f840;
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

struct _FUN_14263f840 {
    uint8_t data[0x22668];

    _FUN_14263f840(void* a1, const InitTag& a2, void* a3, void* a4, void* a5);

    static void* operator new(size_t, void* p) {
        return p;
    }
};

struct _FUN_1425e0700 {
    void* ptr;
    void (*dtor)(void*);

    _FUN_1425e0700(_FUN_14263f840* obj);
    ~_FUN_1425e0700() {
        if (dtor) {
            dtor(ptr);
        }
    }
};


// src: reasoned name 0x1425e4d60
bnet::AsyncOperationProxy FUN_1425e4d60(void* a1, void* a2, void* a3, void* a4) {
    return DAT_1466a3978->FUN_1425f5910(
        _FUN_1425e0700(new (DAT_1465a34b8(sizeof(_FUN_14263f840))) _FUN_14263f840(a1, InitTag(), a2, a3, a4)));
}
}   // namespace f4m_1425e4d60

// @f4 0x1425e4e30
namespace f4m_1425e4e30 {
namespace bnet {
class AsyncOperationProxy {
public:
    void* pData[4];
    ~AsyncOperationProxy();
};
}

// The function keeps its placeholder name: no string or symbol names it.
// Queues a Bethesda.net request job (0x22680 bytes) on the global job manager and returns its handle.
// The job and job-pointer constructors are unnamed in the symbol map, so their classes sit in FUN_<address> namespaces.

extern void* (*DAT_1465a34b8)(unsigned __int64 size);   // bnet allocation hook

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

    namespace FUN_142628cf0
    {
        // The request job; its constructor is unnamed in the symbol map.
        struct Job
        {
            Job(Session* apSession, Tag akTag, const void* apArg1, const void* apArg2, const void* apArg3,
                const void* apArg4, const void* apArg5, const void* apArg6);

            char data[0x22680];
        };
    }
    using FUN_142628cf0::Job;

    // Owning job pointer with its deleter function.
    namespace FUN_1425e0700
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using FUN_1425e0700::JobPtr;

    

    struct JobManager
    {
        bnet::AsyncOperationProxy FUN_1425f5910(const JobPtr& arJob);
    };
}

extern bnet::JobManager* DAT_1466a3978;

namespace bnet
{
bnet::AsyncOperationProxy FUN_1425e4e30(Session* apSession, const void* apArg1, const void* apArg2, const void* apArg3,
    const void* apArg4, const void* apArg5, const void* apArg6)
{
    return DAT_1466a3978->FUN_1425f5910(JobPtr(new (DAT_1465a34b8(sizeof(Job)))
        Job(apSession, Tag(), apArg1, apArg2, apArg3, apArg4, apArg5, apArg6)));
}
}
}   // namespace f4m_1425e4e30

// @f4 0x1425e4f30
namespace f4m_1425e4f30 {
// src: string "/ugc-content/add-subscription" in 0x1425e4f30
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
AsyncOperationProxy FUN_1425e4f30(const SessionRef& arSession, const void* apArg1, const void* apArg2)
{
    Session* pSession = arSession.pSession;
    return DAT_1466a3978->FUN_1425f5910(JobPtr(new (DAT_1465a34b8(sizeof(Job)))
        Job(pSession, Tag(), apArg1, "/ugc-content/add-subscription", 1, apArg2)));
}
}
}   // namespace f4m_1425e4f30
