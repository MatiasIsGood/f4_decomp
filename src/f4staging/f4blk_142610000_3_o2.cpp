// src/f4staging/f4blk_142610000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <memory>

// @f4 0x142613030
namespace f4m_142613030 {
// src: reasoned. Bethesda.net job factory: allocates a 0x22668-byte request job through the library's allocation hook
// and constructs it from three arguments (the second one an int passed by reference and copied). The job constructor is
// unnamed in the symbol map, so its class sits in a FUN_<address> namespace.

extern void* (*DAT_1465a34b8)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    namespace FUN_14268ba20
    {
        // The request job; its constructor is unnamed in the symbol map.
        struct Job
        {
            Job(const void* apArg1, int aiArg2, const void* apArg3);

            char data[0x22668];
        };
    }
    using FUN_14268ba20::Job;

    Job* FUN_142613030(const void* apArg1, const int& arArg2, const void* apArg3)
    {
        return new (DAT_1465a34b8(sizeof(Job))) Job(apArg1, arArg2, apArg3);
    }
}
}   // namespace f4m_142613030

// @f4 0x1426130a0
namespace f4m_1426130a0 {
extern void* (*DAT_1465a34b8)(size_t size);   // allocator hook

// stand-in for the class constructed by FUN_14268f1f0
class Object_FUN_14268f1f0
{
public:
    Object_FUN_14268f1f0(void* a, uint64_t b, void* c, uint8_t d, void* e);
    static void* operator new(size_t size, void* where) { return where; }
    static void operator delete(void* p, void* where) {}
    char data[0x22678];
};

Object_FUN_14268f1f0* FUN_1426130a0(void* a, uint64_t* b, void* c, uint8_t* d, void* e)
{
    return new (DAT_1465a34b8(sizeof(Object_FUN_14268f1f0))) Object_FUN_14268f1f0(a, *b, c, *d, e);
}
}   // namespace f4m_1426130a0

// @f4 0x142613130
namespace f4m_142613130 {
// Allocate the object through the global big-object allocator function pointer.
extern "C" void* (*DAT_1465a34b8)(unsigned long long);

// The constructor is a raw FUN_<address>; keep it in a namespace so its
// decorated name carries the placeholder address and binds at that address.
// src: reasoned from the allocator call and constructor forwarding sequence.
namespace FUN_14268f0e0 {
struct Obj {
    Obj(void* a, void* b, void* c, void* d);
};
}

void* FUN_142613130(void* a, void** b, void* c, void* d)
{
    FUN_14268f0e0::Obj* p = new (DAT_1465a34b8(0x22678))
        FUN_14268f0e0::Obj(a, *b, c, d);
    return p;
}
}   // namespace f4m_142613130

// @f4 0x1426131b0
namespace f4m_1426131b0 {
struct GlobalInfo;
struct PageInfo;
struct Callback;

// bnet::VCCS::Catalog::ListItemsRequest: the catalog request object built below. Its constructor is
// FUN_14268f420 (src: PDB 1.10.155), so the type keeps that address in its name.
struct ListItemsRequest_FUN_14268f420
{
    ListItemsRequest_FUN_14268f420(GlobalInfo* info, int catalogId, PageInfo* pageInfo, bool includeFulfillments,
                                   Callback* callback);
};

extern "C" void* (*DAT_1465a34b8)(unsigned __int64 size);

// Allocates a ListItemsRequest (0x22678 bytes) and constructs it in place; a null allocation yields null.
// src: PDB 1.10.155  bnet::_impl::Memory::New<bnet::VCCS::Catalog::ListItemsRequest>
ListItemsRequest_FUN_14268f420* Memory_New_ListItemsRequest(GlobalInfo* info, int* catalogId, PageInfo* pageInfo,
                                                            bool* includeFulfillments, Callback* callback)
{
    void* memory = DAT_1465a34b8(0x22678);
    return new (memory) ListItemsRequest_FUN_14268f420(info, *catalogId, pageInfo, *includeFulfillments,
                                                      callback);
}
}   // namespace f4m_1426131b0

// @f4 0x142613240
namespace f4m_142613240 {
extern void* (*DAT_1465a34b8)(size_t);
// Opaque request type; the caller supplies the full allocation extent.
class _FUN_14268f310 { public: _FUN_14268f310(void*,unsigned int,void*,void*); };
_FUN_14268f310* FUN_142613240(void* first,const unsigned int& second,void* third,void* fourth) {
 return new(DAT_1465a34b8(0x22678)) _FUN_14268f310(first,second,third,fourth);
}
}   // namespace f4m_142613240

// @f4 0x142613340
namespace f4m_142613340 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142613340(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142613340

// @f4 0x142613380
namespace f4m_142613380 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142613380(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142613380

// @f4 0x1426133c0
namespace f4m_1426133c0 {
namespace bnet {
class AsyncOperationProxy {
public:
    void* m0;
    void* m8;
    ~AsyncOperationProxy();
};
}

struct CbBase_142625850;

// src: the object whose address the request takes; its default construction needs no code
struct RequestContext
{
    RequestContext() {}
};



struct UniquePtr2
{
    void* ptr;
    void (*dtor)(void*);

    ~UniquePtr2()
    {
        if (dtor)
        {
            dtor(ptr);
        }
        ptr = 0;
    }
};

struct UniquePtr
{
    void* ptr;
    void (*dtor)(void*);

    UniquePtr(const UniquePtr2& other)
    {
        ptr = other.ptr;
        dtor = other.dtor;
        const_cast<UniquePtr2&>(other).ptr = 0;
        const_cast<UniquePtr2&>(other).dtor = 0;
    }

    ~UniquePtr()
    {
        if (dtor)
        {
            dtor(ptr);
        }
        ptr = 0;
    }
};

namespace bnet
{
    struct CatalogAddress
    {
        CatalogAddress() {}
    };

    namespace VCCS
    {
        class Catalog
        {
        public:
            class GetItemRequest
            {
            public:
                GetItemRequest(const void* data, const CatalogAddress& address, unsigned __int64 size, const CbBase_142625850& callback);
                // src: the game's class-specific placement forms of this class
                void* operator new(size_t size, void* p) { return p; }
            };

            // src: the operation maker of the catalog service (no symbol-map name)
            bnet::AsyncOperationProxy FUN_1425f5910(const UniquePtr& request);
        };
    }
}

// src: the game's global operator new, reached through its import slot
extern void* (*DAT_1465a34b8)(size_t);
extern bnet::VCCS::Catalog* DAT_1466a3978;

// src: wraps a request in the unique pointer of the catalog service (no symbol-map name)
UniquePtr2 FUN_142612c50(bnet::VCCS::Catalog::GetItemRequest* request);

// src: PC_PDB_2019 0x1426133c0 (no symbol-map name)
bnet::AsyncOperationProxy FUN_1426133c0(const bnet::CatalogAddress& a, unsigned __int64 b, const CbBase_142625850& c)
{
    RequestContext context;
    // src: sizeof(bnet::VCCS::Catalog::GetItemRequest) in the game's build
    return DAT_1466a3978->FUN_1425f5910(UniquePtr(FUN_142612c50(
        new ((*DAT_1465a34b8)(0x22668)) bnet::VCCS::Catalog::GetItemRequest(&context, a, b, c))));
}
}   // namespace f4m_1426133c0

// @f4 0x1426134b0
namespace f4m_1426134b0 {
// src: reasoned bnet request factory 0x1426134b0
extern void* (*DAT_1465a34b8)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    class Job;

    struct Option
    {
        bool bValue;
    };

    namespace FUN_14268b730
    {
        struct Request
        {
            Request(Tag akTag, const void* apFirst, const void* apSecond, Option akOption, const void* apExtra);

            char data[0x22668];
        };
    }
    using FUN_14268b730::Request;

    namespace FUN_142612c50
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
    using FUN_142612c50::RequestPtr;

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
AsyncOperationProxy FUN_1426134b0(const void* apFirst, const void* apSecond, Option akOption, const void* apExtra)
{
    return DAT_1466a3978->FUN_1425f5910(JobPtr(RequestPtr(new (DAT_1465a34b8(sizeof(Request))) Request(Tag(), apFirst, apSecond, akOption, apExtra))));
}
}
}   // namespace f4m_1426134b0

// @f4 0x1426135b0
namespace f4m_1426135b0 {
void operator delete(void*, void*) throw();

namespace bnet {
class AsyncOperationProxy {
public:
    void* value;
    ~AsyncOperationProxy();
};
}

extern void* (*DAT_1465a34b8)(size_t size);   // bnet allocator hook
extern void (*DAT_1465a34c0)(void* memory);   // bnet free hook

struct CbBase_142625850;

// Empty tag object (no data); its address is passed to the request.
struct Tag_1426135b0 {
};

namespace bnet { namespace VCCS { namespace Catalog {
class GetItemRequest {
public:
    GetItemRequest(const void* tag, const char* id, unsigned int count, const CbBase_142625850& callback);
    static void* operator new(size_t size, void* memory) { return memory; }
    char storage[0x22668];
};
} } }

struct JobHolder_1426135b0 {
    ~JobHolder_1426135b0()
    {
        if (destroy)
            destroy(object);
    }
    void* object;
    void (*destroy)(void*);
};

struct JobPtr_1426135b0 {
    JobPtr_1426135b0(JobHolder_1426135b0&& other) : object(other.object), destroy(other.destroy)
    {
        other.object = 0;
        other.destroy = 0;
    }
    ~JobPtr_1426135b0()
    {
        if (destroy)
            destroy(object);
        object = 0;
    }
    void* object;
    void (*destroy)(void*);
};



struct Service_1426135b0 {
    bnet::AsyncOperationProxy FUN_1425f5910(JobPtr_1426135b0&& job);
};

extern Service_1426135b0* DAT_1466a3978;

JobHolder_1426135b0 FUN_142612c50(bnet::VCCS::Catalog::GetItemRequest* request);

bnet::AsyncOperationProxy FUN_1426135b0(const char* id, unsigned int count, const CbBase_142625850& callback)
{
    Tag_1426135b0 tag;
    void* memory = DAT_1465a34b8(sizeof(bnet::VCCS::Catalog::GetItemRequest));
    return DAT_1466a3978->FUN_1425f5910(FUN_142612c50(new (memory) bnet::VCCS::Catalog::GetItemRequest(&tag, id, count, callback)));
}
}   // namespace f4m_1426135b0

// @f4 0x1426136a0
namespace f4m_1426136a0 {
// src: PC_PDB_2019 0x1426136a0

struct CbBase_142625850;

extern void* (*DAT_1465a34b8)(size_t);

namespace bnet {
class AsyncOperationProxy {
public:
    void* unk00;
    AsyncOperationProxy(const AsyncOperationProxy& arOther);
    ~AsyncOperationProxy();
};

namespace VCCS {
namespace Catalog {
class GetItemRequest {
public:
    GetItemRequest(const void* apOwner, const char* apItemId, unsigned int auiCount, bool abFlag, const CbBase_142625850& arCallback);
    static void* operator new(size_t, void* apMem) { return apMem; }
    static void operator delete(void*, void*) {}
    char aRequestData[0x22668];
};
}
}
}

struct ItemRequestHolder {
    void* pObject;
    void (*pfnRelease)(void* apObject);
    ~ItemRequestHolder()
    {
        if (pfnRelease)
            pfnRelease(pObject);
        pObject = 0;
    }
};

struct RequestHolder {
    void* pObject;
    void (*pfnRelease)(void* apObject);
    RequestHolder(ItemRequestHolder&& arOther) : pObject(arOther.pObject), pfnRelease(arOther.pfnRelease)
    {
        arOther.pObject = 0;
        arOther.pfnRelease = 0;
    }
    ~RequestHolder()
    {
        if (pfnRelease)
            pfnRelease(pObject);
        pObject = 0;
    }
};

ItemRequestHolder FUN_142612c50(bnet::VCCS::Catalog::GetItemRequest* apRequest);

class Context {
public:
    bnet::AsyncOperationProxy FUN_1425f5910(const RequestHolder& arHolder);
};
extern Context* DAT_1466a3978;

struct OptionalBool {
    bool bValue;
    operator bool() const { return bValue; }
};

bnet::AsyncOperationProxy FUN_1426136a0(const char* apItemId, unsigned int auiCount, OptionalBool abFlag, const CbBase_142625850& arCallback)
{
    char kUnused;
    return DAT_1466a3978->FUN_1425f5910(RequestHolder(FUN_142612c50(new (DAT_1465a34b8(sizeof(bnet::VCCS::Catalog::GetItemRequest))) bnet::VCCS::Catalog::GetItemRequest(&kUnused, apItemId, auiCount, abFlag, arCallback))));
}
}   // namespace f4m_1426136a0

// @f4 0x1426137a0
namespace f4m_1426137a0 {
// src: reasoned bnet request factory 0x1426137a0
extern void* (*DAT_1465a34b8)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    class Job;

    namespace FUN_14268ba20
    {
        struct Request
        {
            Request(Tag akTag, int aiType, const void* apData);

            char data[0x22668];
        };
    }
    using FUN_14268ba20::Request;

    namespace FUN_142612c50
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
    using FUN_142612c50::RequestPtr;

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
AsyncOperationProxy FUN_1426137a0(int aiType, const void* apData)
{
    return DAT_1466a3978->FUN_1425f5910(JobPtr(RequestPtr(new (DAT_1465a34b8(sizeof(Request))) Request(Tag(), aiType, apData))));
}
}
}   // namespace f4m_1426137a0

// @f4 0x142613880
namespace f4m_142613880 {
namespace bnet {
class AsyncOperationProxy {
public:
    void* pData[4];
    ~AsyncOperationProxy();
};
}

extern void* (*DAT_1465a34b8)(unsigned __int64 size);

struct CbBase_142625850
{
};

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    class Job;

    namespace VCCS
    {
        namespace Catalog
        {
            struct GetItemFlag
            {
                bool bValue;
            };

            struct GetItemRequest
            {
                GetItemRequest(const void* apData, unsigned int auiType, bool abFlag, const CbBase_142625850& arCb);

                char data[0x22668];
            };
        }
    }

    namespace FUN_142612c50
    {
        struct RequestPtr
        {
            RequestPtr(VCCS::Catalog::GetItemRequest* apRequest);
            ~RequestPtr()
            {
                if (pDeleter)
                    pDeleter(pRequest);
            }

            VCCS::Catalog::GetItemRequest* pRequest;
            void (*pDeleter)(VCCS::Catalog::GetItemRequest*);
        };
    }
    using FUN_142612c50::RequestPtr;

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

    

    struct JobManager
    {
        bnet::AsyncOperationProxy FUN_1425f5910(const JobPtr& arJob);
    };
}

extern bnet::JobManager* DAT_1466a3978;

// src: reasoned (allocates bnet::VCCS::Catalog::GetItemRequest, wraps in RequestPtr/JobPtr, and queues on JobManager)
bnet::AsyncOperationProxy FUN_142613880(unsigned int auiType, bnet::VCCS::Catalog::GetItemFlag akFlag, const CbBase_142625850& arCb)
{
    bnet::Tag kTag;
    return DAT_1466a3978->FUN_1425f5910(
        bnet::JobPtr(
            bnet::RequestPtr(
                new (DAT_1465a34b8(sizeof(bnet::VCCS::Catalog::GetItemRequest)))
                    bnet::VCCS::Catalog::GetItemRequest(&kTag, auiType, akFlag.bValue, arCb)
            )
        )
    );
}
}   // namespace f4m_142613880

// @f4 0x142613970
namespace f4m_142613970 {
// src: RTTI (bnet::VCCS::Catalog::ListItemsRequest) and the string "/catalog/v4/catalog-item/list" in its constructor;
// reasoned name bnet::VCCS::Catalog::ListItems.
// Queues a Bethesda.net catalog item list request (0x22678 bytes) on the global job manager and returns its proxy.

extern void* (*DAT_1465a34b8)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Job;

    struct JobPtr
    {
        template <class P>
        JobPtr(P&& arOther) : pJob((Job*)arOther.pRequest), pDeleter((void (*)(Job*))arOther.pDeleter)
        {
            arOther.pRequest = 0;
            arOther.pDeleter = 0;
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

    namespace VCCS { namespace Catalog {
        // src: RTTI (bnet::VCCS::Catalog::ListItemsRequest)
        namespace FUN_14268f0e0
        {
            struct ListItemsRequest
            {
                ListItemsRequest(Tag akTag, const void* apArg1, const void* apArg2, const void* apArg3);

                char data[0x22678];
            };
        }
        using FUN_14268f0e0::ListItemsRequest;

        namespace FUN_142612c80
        {
            struct RequestPtr
            {
                RequestPtr(ListItemsRequest* apRequest);
                ~RequestPtr()
                {
                    if (pDeleter)
                        pDeleter(pRequest);
                    pRequest = 0;
                }

                ListItemsRequest* pRequest;
                void (*pDeleter)(ListItemsRequest*);
            };
        }
        using FUN_142612c80::RequestPtr;
    }}
}

extern bnet::JobManager* DAT_1466a3978;

namespace bnet { namespace VCCS { namespace Catalog {

AsyncOperationProxy ListItems(const void* apArg1, const void* apArg2, const void* apArg3)
{
    return DAT_1466a3978->FUN_1425f5910(JobPtr(RequestPtr(new (DAT_1465a34b8(sizeof(ListItemsRequest)))
        ListItemsRequest(Tag(), apArg1, apArg2, apArg3))));
}

}}}
}   // namespace f4m_142613970

// @f4 0x142613a60
namespace f4m_142613a60 {
namespace bnet
{
    class AsyncOperationProxy
    {
     public:
        void* m_handle;
        ~AsyncOperationProxy();
    };

    class HttpResponseInfo;

    template <class TResult, class TError>
    class Callback;

    namespace VCCS
    {
        namespace Catalog
        {
            class PageInfo;
            class ListItemsResult;

            struct IncludeFulfillmentsT
            {
                uint8_t value;
            };
        }
    }
}

struct Tag_142613a60
{
    Tag_142613a60() {}
};

struct TempPtr_142613a60
{
    void* obj;
    void (*fn)(void*);

    ~TempPtr_142613a60()
    {
        if (fn)
        {
            fn(obj);
        }
    }
};

struct MovePtr_142613a60
{
    void* obj;
    void (*fn)(void*);

    ~MovePtr_142613a60()
    {
        if (fn)
        {
            fn(obj);
        }
        obj = 0;
    }
};

struct CatalogManager_142613a60
{
    bnet::AsyncOperationProxy FUN_1425f5910(MovePtr_142613a60&);
};

extern "C" {
extern void* (*DAT_1465a34b8)(size_t);
extern CatalogManager_142613a60* DAT_1466a3978;
}

struct ListItemsRequest_FUN_14268f1f0
{
    uint8_t unk00[0x22678];

    ListItemsRequest_FUN_14268f1f0(
        const Tag_142613a60&,
        const char*,
        const bnet::VCCS::Catalog::PageInfo&,
        bnet::VCCS::Catalog::IncludeFulfillmentsT,
        const bnet::Callback<bnet::VCCS::Catalog::ListItemsResult, bnet::HttpResponseInfo>&);

    void* operator new(size_t, void* p)
    {
        return p;
    }

    void operator delete(void*, void*)
    {
    }
};

TempPtr_142613a60* FUN_142612c80(TempPtr_142613a60*, ListItemsRequest_FUN_14268f1f0*);

namespace bnet
{
    namespace VCCS
    {
        namespace Catalog
        {
            // src: PDB 1.10.155
            AsyncOperationProxy ListItems(
                const char* path,
                const PageInfo& pageInfo,
                IncludeFulfillmentsT includeFulfillments,
                const Callback<ListItemsResult, HttpResponseInfo>& callback)
            {
                TempPtr_142613a60 tmp3;
                TempPtr_142613a60* p = FUN_142612c80(
                    &tmp3,
                    new (DAT_1465a34b8(sizeof(ListItemsRequest_FUN_14268f1f0)))
                        ListItemsRequest_FUN_14268f1f0(Tag_142613a60(), path, pageInfo, includeFulfillments, callback));
                MovePtr_142613a60 tmp4;
                tmp4.obj = p->obj;
                tmp4.fn = p->fn;
                p->obj = 0;
                p->fn = 0;
                return DAT_1466a3978->FUN_1425f5910(tmp4);
            }
        }
    }
}
}   // namespace f4m_142613a60

// @f4 0x142613b60
namespace f4m_142613b60 {
extern void* (*DAT_1465a34b8)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Job;

    struct JobPtr
    {
        template <class P>
        JobPtr(P&& arOther) : pJob((Job*)arOther.pRequest), pDeleter((void (*)(Job*))arOther.pDeleter)
        {
            arOther.pRequest = 0;
            arOther.pDeleter = 0;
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

    namespace VCCS { namespace Catalog {
        namespace FUN_14268f310
        {
            struct CatalogRequest
            {
                CatalogRequest(Tag akTag, unsigned int auiArg1, const void* apArg2, const void* apArg3);

                char data[0x22678];
            };
        }

        namespace FUN_142612c80
        {
            struct CatalogRequestPtr
            {
                CatalogRequestPtr(FUN_14268f310::CatalogRequest* apRequest);
                ~CatalogRequestPtr()
                {
                    if (pDeleter)
                        pDeleter(pRequest);
                    pRequest = 0;
                }

                FUN_14268f310::CatalogRequest* pRequest;
                void (*pDeleter)(FUN_14268f310::CatalogRequest*);
            };
        }
    }}
}

extern bnet::JobManager* DAT_1466a3978;

namespace bnet { namespace VCCS { namespace Catalog {

AsyncOperationProxy FUN_142613b60(unsigned int auiArg1, const void* apArg2, const void* apArg3)
{
    return DAT_1466a3978->FUN_1425f5910(JobPtr(FUN_142612c80::CatalogRequestPtr(new (DAT_1465a34b8(sizeof(FUN_14268f310::CatalogRequest)))
        FUN_14268f310::CatalogRequest(Tag(), auiArg1, apArg2, apArg3))));
}

}}}
}   // namespace f4m_142613b60

// @f4 0x142613c50
namespace f4m_142613c50 {
struct Items; // src: constructor symbol

namespace bnet
{
    class AsyncOperationProxy // src: catalog function symbols
    {
    public:
        ~AsyncOperationProxy();
    };

    namespace VCCS
    {
        namespace Catalog
        {
            struct IncludeFulfillmentsT // src: neighboring ListItems overload symbol
            {
                bool value;
            };

            class ListItemsRequest // src: RTTI
            {
            public:
                ListItemsRequest(void* context, int count, const Items& items, bool flag, void* options);
            };
        }
    }
}

using bnet::AsyncOperationProxy;
using bnet::VCCS::Catalog::ListItemsRequest;

// src: reasoned names for typed ownership with a type-erased deleter
template <class Request>
struct RequestOwner
{
    Request* request;
    void (*destroy)(void*);

    template <class OtherRequest>
    RequestOwner(RequestOwner<OtherRequest>&& source)
        : request(source.request), destroy(source.destroy)
    {
        source.request = nullptr;
        source.destroy = nullptr;
    }

    ~RequestOwner()
    {
        if (destroy)
            destroy(request);
        request = nullptr;
    }
};

// src: reasoned name for the service that dispatches the request
struct RequestDispatcher
{
    AsyncOperationProxy FUN_1425f5910(const RequestOwner<void>& request);
};

extern "C" void* (*DAT_1465a34b8)(size_t size);
extern "C" RequestDispatcher* DAT_1466a3978;

RequestOwner<ListItemsRequest> FUN_142612c80(ListItemsRequest* request);

namespace bnet
{
    namespace VCCS
    {
        namespace Catalog
        {
            // src: reasoned overload name from the ListItemsRequest constructor and neighboring ListItems symbol
            AsyncOperationProxy ListItems(int count, const Items& items, IncludeFulfillmentsT includeFulfillments,
                                          void* options)
            {
                struct RequestContext {} context; // src: reasoned name for the constructor context
                const size_t requestSize = 0x22678;
                void* storage = DAT_1465a34b8(requestSize);
                return DAT_1466a3978->FUN_1425f5910(RequestOwner<void>(FUN_142612c80(
                    new (storage) ListItemsRequest(&context, count, items, includeFulfillments.value, options))));
            }
        }
    }
}
}   // namespace f4m_142613c50

// @f4 0x142613d50
namespace f4m_142613d50 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142613d50(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142613d50

// @f4 0x142613d90
namespace f4m_142613d90 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142613d90(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142613d90

// @f4 0x142613de0
namespace f4m_142613de0 {
class CmsListMessagesRequest {
public:
    CmsListMessagesRequest(void *, int, int, int, void *);
};
extern void* (*DAT_1465a34b8)(size_t);

// src: reasoned from the allocation and CmsListMessagesRequest constructor
CmsListMessagesRequest* CreateCmsListMessagesRequest(void * first, int const& second, int const& third, int const& fourth, void * fifth) {
    void* storage = DAT_1465a34b8(140904);
    return new (storage) CmsListMessagesRequest(first, second, third, fourth, fifth);
}
}   // namespace f4m_142613de0

// @f4 0x142613ea0
namespace f4m_142613ea0 {
// src: reasoned CmsListMessagesRequest wrapper 0x142613ea0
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

class CmsListMessagesRequest
{
public:
    CmsListMessagesRequest(void* a_tag, int a_product, int a_type, int a_count, void* a_callback);
};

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

int FUN_1425de000();
RequestOwner_1425e0000 FUN_1425e0700(void* a_object);

bnet::AsyncOperationProxy FUN_142613ea0(int a_type, int a_count, void* a_callback)
{
    AllocatorTag_1425e0000 tag;
    int product = FUN_1425de000();
    return DAT_1466a3978->FUN_1425f5910(FUN_1425e0700(MemoryFiveArgs_1425e0000::PlacementNew<CmsListMessagesRequest, void*, int, int, int, void*>(DAT_1465a34b8(0x22668), &tag, product, a_type, a_count, a_callback)));
}
}   // namespace f4m_142613ea0

// @f4 0x142613fc0
namespace f4m_142613fc0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142614030(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142613fc0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142614030);
}
}   // namespace f4m_142613fc0
