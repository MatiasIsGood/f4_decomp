// src/f4staging/f4blk_142680000_f_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <type_traits>

// @f4 0x14268f0e0
namespace f4m_14268f0e0 {
namespace bnet
{
class HttpResponseInfo;
template <class Result, class ResponseInfo>
class Callback;

namespace CCS
{
namespace Catalog
{
class ListItemsResult;
}
}

namespace VCCS
{
namespace Catalog
{
// src: reasoned name for the two pagination values saved with the request.
struct PageInfo
{
    size_t start;
    size_t count;
};

// src: reasoned name for a request option whose value is absent by default.
struct IncludeFulfillments
{
    bool value;
    bool hasValue;

    IncludeFulfillments() : hasValue(false) {}
};

// src: reasoned name for the serialized body with inline and heap storage.
struct RequestBody
{
    union
    {
        __m128i heapBounds;
        struct
        {
            char* begin;
            char* end;
        } heap;
    };
    char* capacity;
    size_t inlineLength;
    char inlineData[0xfb0];

    ~RequestBody();

    const char* GetData() const
    {
        const char* data = heap.begin;
        return capacity == data ? inlineData : data;
    }
};

extern void (*DAT_1465a34c0)(void*);
typedef const void* Filter;
RequestBody FUN_14268d1f0(const Filter& filter, const PageInfo& page,
                           const IncludeFulfillments& includeFulfillments);

inline RequestBody::~RequestBody()
{
    if (heap.begin) {
        DAT_1465a34c0(heap.begin);
        heapBounds = _mm_setzero_si128();
        capacity = nullptr;
    }
}
}
}
}

struct CbBase_142625850; // src: symbol for the HTTP request constructor.

namespace bnet
{
template <class ResponseCallback>
class HttpRequest
{
public:
    HttpRequest(unsigned int operation, const void* config, const void* body,
                unsigned int flags, const CbBase_142625850& callback, bool queued);
    virtual ~HttpRequest();

private:
    // The HTTP request constructor and destructor manage the base's private state.
    typename std::aligned_storage<0x22660, __alignof(void*)>::type requestState;
};

namespace VCCS
{
namespace Catalog
{
typedef HttpRequest<Callback<CCS::Catalog::ListItemsResult, HttpResponseInfo> > ListItemsHttpRequest;

// src: RTTI
class ListItemsRequest : public ListItemsHttpRequest
{
public:
    ListItemsRequest(const void* config, Filter filter, const PageInfo& page,
                     const CbBase_142625850& callback);
    virtual ~ListItemsRequest();

private:
    PageInfo page;
};

void FUN_14267e800(ListItemsRequest* request);
void FUN_14267e8f0(ListItemsRequest* request);
void FUN_14267edd0(ListItemsRequest* request);

// src: RTTI
ListItemsRequest::ListItemsRequest(const void* config, Filter filter, const PageInfo& page,
                                   const CbBase_142625850& callback)
    : ListItemsHttpRequest(10, config, FUN_14268d1f0(filter, page, IncludeFulfillments()).GetData(),
                           0, callback, false),
      page(page)
{
    FUN_14267e800(this);
    FUN_14267e8f0(this);
    FUN_14267edd0(this);
}
}
}
}
}   // namespace f4m_14268f0e0

// @f4 0x14268f1f0
namespace f4m_14268f1f0 {
extern void (*DAT_1465a34c0)(void*);
extern unsigned char DAT_143069db8[];

struct GlobalInfo;
struct PageInfo;
struct Callback;

struct RequestBuildBuffer
{
    void* f0;
    void* f8;
    void* f10;
    uint64_t rest[503];

    ~RequestBuildBuffer()
    {
        if (f0 != 0)
        {
            DAT_1465a34c0(f0);
            f0 = 0;
            f8 = 0;
            f10 = 0;
        }
    }
};

struct Flags
{
    uint8_t a;
    uint8_t b;
    Flags(uint8_t x)
    {
        b = 1;
        a = x;
    }
};

RequestBuildBuffer FUN_14268d1f0(const void*, const void*, const void*);
void FUN_14268e910(void*, int, const void*, const void*, int, const void*, bool);
void FUN_14267e800(void*);
void FUN_14267e8f0(void*);
void FUN_14267edd0(void*);

static inline const char* GetItems(const RequestBuildBuffer& buf)
{
    const char* items = (const char*)buf.f0;
    if ((const char*)buf.f10 == items)
    {
        items = (const char*)&buf.rest[1];
    }
    return items;
}

struct HttpRequest
{
    HttpRequest(int a, const GlobalInfo& globalInfo, const char* items, int b, const Callback& callback, bool c)
    {
        FUN_14268e910(this, a, &globalInfo, items, b, &callback, c);
    }
    ~HttpRequest();
};

struct FUN_14268f1f0 : public HttpRequest
{
    FUN_14268f1f0(const GlobalInfo& globalInfo, const char* url,
                  const PageInfo& pageInfo, uint8_t includeFulfillments,
                  const Callback& callback);
};

FUN_14268f1f0::FUN_14268f1f0(
    const GlobalInfo& globalInfo, const char* url, const PageInfo& pageInfo,
    uint8_t includeFulfillments, const Callback& callback)
    : HttpRequest(10, globalInfo,
                  GetItems(FUN_14268d1f0(&url, &pageInfo, &Flags(includeFulfillments))),
                  0, callback, false)
{
    ((void**)this)[0] = (void*)&DAT_143069db8;
    *(uint64_t*)((uint8_t*)this + 0x22668) = *(const uint64_t*)&pageInfo;
    *(uint64_t*)((uint8_t*)this + 0x22670) = *((const uint64_t*)&pageInfo + 1);
    FUN_14267e800(this);
    FUN_14267e8f0(this);
    FUN_14267edd0(this);
}
}   // namespace f4m_14268f1f0

// @f4 0x14268f310
namespace f4m_14268f310 {
extern void (*DAT_1465a34c0)(void*);
extern unsigned char DAT_143069db8[];

struct GlobalInfo;
struct PageInfo;
struct Callback;

struct RequestBuildBuffer
{
    void* f0;
    void* f8;
    void* f10;
    uint64_t rest[503];

    ~RequestBuildBuffer()
    {
        if (f0 != 0)
        {
            DAT_1465a34c0(f0);
            f0 = 0;
            f8 = 0;
            f10 = 0;
        }
    }
};

struct Flags
{
    uint8_t a;
    uint8_t b;
    Flags()
    {
        b = 0;
    }
};

RequestBuildBuffer FUN_14268d380(const uint32_t*, const void*, const void*);
void FUN_14268e910(void*, int, const void*, const void*, int, const void*, bool);
void FUN_14267e800(void*);
void FUN_14267e8f0(void*);
void FUN_14267edd0(void*);

static inline const char* GetItems(const RequestBuildBuffer& buf)
{
    const char* items = (const char*)buf.f0;
    if ((const char*)buf.f10 == items)
    {
        items = (const char*)&buf.rest[1];
    }
    return items;
}

struct HttpRequest
{
    HttpRequest(int a, const GlobalInfo& globalInfo, const char* items, int b, const Callback& callback, bool c)
    {
        FUN_14268e910(this, a, &globalInfo, items, b, &callback, c);
    }
    ~HttpRequest();
};

struct FUN_14268f310 : public HttpRequest
{
    FUN_14268f310(const GlobalInfo& globalInfo, uint32_t catalogId,
                  const PageInfo& pageInfo, const Callback& callback);
};

FUN_14268f310::FUN_14268f310(
    const GlobalInfo& globalInfo, uint32_t catalogId,
    const PageInfo& pageInfo, const Callback& callback)
    : HttpRequest(10, globalInfo,
                  GetItems(FUN_14268d380(&catalogId, &pageInfo, &Flags())),
                  0, callback, false)
{
    ((void**)this)[0] = (void*)&DAT_143069db8;
    *(uint64_t*)((uint8_t*)this + 0x22668) = *(const uint64_t*)&pageInfo;
    *(uint64_t*)((uint8_t*)this + 0x22670) = *((const uint64_t*)&pageInfo + 1);
    FUN_14267e800(this);
    FUN_14267e8f0(this);
    FUN_14267edd0(this);
}
}   // namespace f4m_14268f310

// @f4 0x14268f420
namespace f4m_14268f420 {
// src: RTTI (??_7ListItemsRequest@Catalog@VCCS@bnet@@6B@)

typedef void (*CleanupFn)(void*);
extern CleanupFn DAT_1465a34c0;

struct Items {
    void* data;
    size_t count;
};

struct Options {
    bool includeFulfillments;
    bool addQuery;
    Options(bool a, bool b) { addQuery = b; includeFulfillments = a; }
};

struct Builder {
    void* data;
    void* end;
    void* capacity;
    void* extra;
    char inlineBuf[16];
    char rest[0xfa0];

    const char* c_str() const {
        const char* result = static_cast<const char*>(data);
        if (capacity == result)
            return inlineBuf;
        return result;
    }

    ~Builder() {
        if (data) {
            DAT_1465a34c0(data);
            data = nullptr;
            end = nullptr;
            capacity = nullptr;
        }
    }
};

extern Builder FUN_14268d380(const int& limit, const Items& items, const Options& options);
extern void FUN_14268e910(void* self, int requestType, void* callback, const char* url,
                          int stack0, void* stack1, unsigned char stack2);
extern void FUN_14267e800(void* self);
extern void FUN_14267e8f0(void* self);
extern void FUN_14267edd0(void* self);

extern void* DAT_143069db8;

namespace bnet {
namespace VCCS {
namespace Catalog {

class RequestBase {
public:
    void* vftable;
    RequestBase(int requestType, void* callback, const char* url, int stack0, void* stack1, unsigned char stack2) {
        FUN_14268e910(this, requestType, callback, url, stack0, stack1, stack2);
    }
    ~RequestBase();
};

class ListItemsRequest : public RequestBase {
public:
    ListItemsRequest(void* callback, int limit, const Items& items, bool flag, void* context);

    char pad[0x22660];
    void* first;
    void* second;
};

ListItemsRequest::ListItemsRequest(void* callback, int limit, const Items& items, bool flag, void* context)
    : RequestBase(10, callback, FUN_14268d380(limit, items, Options(flag, true)).c_str(), 0, context, 0)
{
    vftable = &DAT_143069db8;
    first = items.data;
    second = reinterpret_cast<void*>(items.count);
    FUN_14267e800(this);
    FUN_14267e8f0(this);
    FUN_14267edd0(this);
}

}
}
}
}   // namespace f4m_14268f420
