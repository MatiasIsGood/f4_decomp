// src/f4staging/f4blk_142630000_c_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14263c740
namespace f4m_14263c740 {
// src: RTTI (??_7UgcListFeaturedContentRequest@bnet@@6B@; bases HttpRequest<Callback<UniquePtr<FixedVector<UgcContent,25>>,
// HttpResponseInfo>> and BaseHttpRequest). Builds the "list featured content" query URL into a temporary, hands it to the
// HttpRequest base (request kind 6), then fills the request.

namespace bnet
{
    class Session;
    class UgcContentListCallback;
    struct UgcListFeaturedContentOptions;

    // bnet's free hook (set at startup).
    extern void (*DAT_1465a34c0)(void* apMemory);

    // Fixed-capacity string with heap overflow, as built by the query builders.
    class QueryString
    {
    public:
        ~QueryString()
        {
            if (m_pHeapBegin)
            {
                DAT_1465a34c0(m_pHeapBegin);
                m_pHeapBegin = 0;
                m_pHeapEnd = 0;
                m_pHeapCapacity = 0;
            }
        }

        const char* c_str() const { return m_pHeapCapacity == m_pHeapBegin ? m_acBuffer : m_pHeapBegin; }

        char*    m_pHeapBegin;     // 00
        char*    m_pHeapEnd;       // 08
        char*    m_pHeapCapacity;  // 10
        uint64_t m_uiLength;       // 18
        char     m_acBuffer[0xFB0];// 20
    };

    QueryString FUN_14263cdf0(const Session* apSession, const char* apEndpoint, const UgcListFeaturedContentOptions& akOptions);

    class BaseHttpRequest;
    class HttpRequestUgcContentList;
    void FUN_14262e470(HttpRequestUgcContentList* apThis, int aeKind, const Session* apSession, const char* apUrl,
        int aiFlags, const UgcContentListCallback& akCallback, bool abFlag);
    void FUN_14267e800(BaseHttpRequest* apThis);
    void FUN_14267e8f0(BaseHttpRequest* apThis);
    void FUN_14267eca0(BaseHttpRequest* apThis, const char* apBody, bool abFlag);
    void FUN_14267e950(BaseHttpRequest* apThis);

    class __declspec(novtable) BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
    };

    // HttpRequest<Callback<UniquePtr<FixedVector<UgcContent,25>>, HttpResponseInfo>>
    class __declspec(novtable) HttpRequestUgcContentList : public BaseHttpRequest
    {
    public:
        HttpRequestUgcContentList(int aeKind, const Session* apSession, const char* apUrl, int aiFlags,
            const UgcContentListCallback& akCallback, bool abFlag)
        {
            FUN_14262e470(this, aeKind, apSession, apUrl, aiFlags, akCallback, abFlag);
        }
    };

    class UgcListFeaturedContentRequest : public HttpRequestUgcContentList
    {
    public:
        UgcListFeaturedContentRequest(const Session* apSession, const char* apEndpoint,
            const UgcListFeaturedContentOptions& akOptions, const UgcContentListCallback& akCallback);
        virtual ~UgcListFeaturedContentRequest();
    };

    UgcListFeaturedContentRequest::UgcListFeaturedContentRequest(const Session* apSession, const char* apEndpoint,
        const UgcListFeaturedContentOptions& akOptions, const UgcContentListCallback& akCallback) :
        HttpRequestUgcContentList(6, apSession, FUN_14263cdf0(apSession, apEndpoint, akOptions).c_str(), 0, akCallback, false)
    {
        FUN_14267e800(this);
        FUN_14267e8f0(this);
        FUN_14267e950(this);
    }
}
}   // namespace f4m_14263c740

// @f4 0x14263c820
namespace f4m_14263c820 {
// src: RTTI (??_7UgcListFeaturedContentRequest@bnet@@6B@; bases HttpRequest<Callback<UniquePtr<FixedVector<UgcContent,25>>,
// HttpResponseInfo>> and BaseHttpRequest). Builds the "list featured content" query URL into a temporary, hands it to the
// HttpRequest base (request kind 6), then fills the request.

namespace bnet
{
    class Session;
    class UgcContentListCallback;
    struct UgcListFeaturedContentOptions;

    // bnet's free hook (set at startup).
    extern void (*DAT_1465a34c0)(void* apMemory);

    // Fixed-capacity string with heap overflow, as built by the query builders.
    class QueryString
    {
    public:
        ~QueryString()
        {
            if (m_pHeapBegin)
            {
                DAT_1465a34c0(m_pHeapBegin);
                m_pHeapBegin = 0;
                m_pHeapEnd = 0;
                m_pHeapCapacity = 0;
            }
        }

        const char* c_str() const { return m_pHeapCapacity == m_pHeapBegin ? m_acBuffer : m_pHeapBegin; }

        char*    m_pHeapBegin;     // 00
        char*    m_pHeapEnd;       // 08
        char*    m_pHeapCapacity;  // 10
        uint64_t m_uiLength;       // 18
        char     m_acBuffer[0xFB0];// 20
    };

    int FUN_1425de000();
    QueryString FUN_14263ced0(const Session* apSession, const char* apEndpoint, int aePlatform);

    class BaseHttpRequest;
    class HttpRequestUgcContentList;
    void FUN_14262e470(HttpRequestUgcContentList* apThis, int aeKind, const Session* apSession, const char* apUrl,
        int aiFlags, const UgcContentListCallback& akCallback, bool abFlag);
    void FUN_14267e800(BaseHttpRequest* apThis);
    void FUN_14267e8f0(BaseHttpRequest* apThis);
    void FUN_14267eca0(BaseHttpRequest* apThis, const char* apBody, bool abFlag);
    void FUN_14267e950(BaseHttpRequest* apThis);

    class __declspec(novtable) BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
    };

    // HttpRequest<Callback<UniquePtr<FixedVector<UgcContent,25>>, HttpResponseInfo>>
    class __declspec(novtable) HttpRequestUgcContentList : public BaseHttpRequest
    {
    public:
        HttpRequestUgcContentList(int aeKind, const Session* apSession, const char* apUrl, int aiFlags,
            const UgcContentListCallback& akCallback, bool abFlag)
        {
            FUN_14262e470(this, aeKind, apSession, apUrl, aiFlags, akCallback, abFlag);
        }
    };

    class UgcListFeaturedContentRequest : public HttpRequestUgcContentList
    {
    public:
        UgcListFeaturedContentRequest(const Session* apSession, const char* apEndpoint,
            const UgcContentListCallback& akCallback);
        virtual ~UgcListFeaturedContentRequest();
    };

    UgcListFeaturedContentRequest::UgcListFeaturedContentRequest(const Session* apSession, const char* apEndpoint,
        const UgcContentListCallback& akCallback) :
        HttpRequestUgcContentList(6, apSession, FUN_14263ced0(apSession, apEndpoint, FUN_1425de000()).c_str(), 0, akCallback, false)
    {
        FUN_14267e800(this);
        FUN_14267e8f0(this);
        FUN_14267e950(this);
    }
}
}   // namespace f4m_14263c820

// @f4 0x14263c910
namespace f4m_14263c910 {
// src: RTTI (??_7UgcListFeaturedContentRequest@bnet@@6B@; bases HttpRequest<Callback<UniquePtr<FixedVector<UgcContent,25>>,
// HttpResponseInfo>> and BaseHttpRequest). Builds the "list featured content" query URL into a temporary, hands it to the
// HttpRequest base (request kind 6), then fills the request.

namespace bnet
{
    class Session;
    class UgcContentListCallback;
    struct UgcListFeaturedContentOptions;

    // bnet's free hook (set at startup).
    extern void (*DAT_1465a34c0)(void* apMemory);

    // Fixed-capacity string with heap overflow, as built by the query builders.
    class QueryString
    {
    public:
        ~QueryString()
        {
            if (m_pHeapBegin)
            {
                DAT_1465a34c0(m_pHeapBegin);
                m_pHeapBegin = 0;
                m_pHeapEnd = 0;
                m_pHeapCapacity = 0;
            }
        }

        const char* c_str() const { return m_pHeapCapacity == m_pHeapBegin ? m_acBuffer : m_pHeapBegin; }

        char*    m_pHeapBegin;     // 00
        char*    m_pHeapEnd;       // 08
        char*    m_pHeapCapacity;  // 10
        uint64_t m_uiLength;       // 18
        char     m_acBuffer[0xFB0];// 20
    };

    QueryString FUN_14263cdf0(const Session* apSession, const char* apEndpoint, const UgcListFeaturedContentOptions& akOptions);

    class BaseHttpRequest;
    class HttpRequestUgcContentList;
    void FUN_14262e470(HttpRequestUgcContentList* apThis, int aeKind, const Session* apSession, const char* apUrl,
        int aiFlags, const UgcContentListCallback& akCallback, bool abFlag);
    void FUN_14267e800(BaseHttpRequest* apThis);
    void FUN_14267e8f0(BaseHttpRequest* apThis);
    void FUN_14267eca0(BaseHttpRequest* apThis, const char* apBody, bool abFlag);
    void FUN_14267e950(BaseHttpRequest* apThis);

    class __declspec(novtable) BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
    };

    // HttpRequest<Callback<UniquePtr<FixedVector<UgcContent,25>>, HttpResponseInfo>>
    class __declspec(novtable) HttpRequestUgcContentList : public BaseHttpRequest
    {
    public:
        HttpRequestUgcContentList(int aeKind, const Session* apSession, const char* apUrl, int aiFlags,
            const UgcContentListCallback& akCallback, bool abFlag)
        {
            FUN_14262e470(this, aeKind, apSession, apUrl, aiFlags, akCallback, abFlag);
        }
    };

    class UgcListFeaturedContentRequest : public HttpRequestUgcContentList
    {
    public:
        UgcListFeaturedContentRequest(const char* apBody, const Session* apSession, const char* apEndpoint,
            const UgcListFeaturedContentOptions& akOptions, const UgcContentListCallback& akCallback);
        virtual ~UgcListFeaturedContentRequest();
    };

    UgcListFeaturedContentRequest::UgcListFeaturedContentRequest(const char* apBody, const Session* apSession,
        const char* apEndpoint, const UgcListFeaturedContentOptions& akOptions, const UgcContentListCallback& akCallback) :
        HttpRequestUgcContentList(6, apSession, FUN_14263cdf0(apSession, apEndpoint, akOptions).c_str(), 0, akCallback, false)
    {
        FUN_14267e800(this);
        FUN_14267e8f0(this);
        FUN_14267eca0(this, apBody, true);
        FUN_14267e950(this);
    }
}
}   // namespace f4m_14263c910

// @f4 0x14263ca10
namespace f4m_14263ca10 {
// src: RTTI (??_7UgcListFeaturedContentRequest@bnet@@6B@; bases HttpRequest<Callback<UniquePtr<FixedVector<UgcContent,25>>,
// HttpResponseInfo>> and BaseHttpRequest). Builds the "list featured content" query URL into a temporary, hands it to the
// HttpRequest base (request kind 6), then fills the request.

namespace bnet
{
    class Session;
    class UgcContentListCallback;
    struct UgcListFeaturedContentOptions;

    // bnet's free hook (set at startup).
    extern void (*DAT_1465a34c0)(void* apMemory);

    // Fixed-capacity string with heap overflow, as built by the query builders.
    class QueryString
    {
    public:
        ~QueryString()
        {
            if (m_pHeapBegin)
            {
                DAT_1465a34c0(m_pHeapBegin);
                m_pHeapBegin = 0;
                m_pHeapEnd = 0;
                m_pHeapCapacity = 0;
            }
        }

        const char* c_str() const { return m_pHeapCapacity == m_pHeapBegin ? m_acBuffer : m_pHeapBegin; }

        char*    m_pHeapBegin;     // 00
        char*    m_pHeapEnd;       // 08
        char*    m_pHeapCapacity;  // 10
        uint64_t m_uiLength;       // 18
        char     m_acBuffer[0xFB0];// 20
    };

    int FUN_1425de000();
    QueryString FUN_14263ced0(const Session* apSession, const char* apEndpoint, int aePlatform);

    class BaseHttpRequest;
    class HttpRequestUgcContentList;
    void FUN_14262e470(HttpRequestUgcContentList* apThis, int aeKind, const Session* apSession, const char* apUrl,
        int aiFlags, const UgcContentListCallback& akCallback, bool abFlag);
    void FUN_14267e800(BaseHttpRequest* apThis);
    void FUN_14267e8f0(BaseHttpRequest* apThis);
    void FUN_14267eca0(BaseHttpRequest* apThis, const char* apBody, bool abFlag);
    void FUN_14267e950(BaseHttpRequest* apThis);

    class __declspec(novtable) BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
    };

    // HttpRequest<Callback<UniquePtr<FixedVector<UgcContent,25>>, HttpResponseInfo>>
    class __declspec(novtable) HttpRequestUgcContentList : public BaseHttpRequest
    {
    public:
        HttpRequestUgcContentList(int aeKind, const Session* apSession, const char* apUrl, int aiFlags,
            const UgcContentListCallback& akCallback, bool abFlag)
        {
            FUN_14262e470(this, aeKind, apSession, apUrl, aiFlags, akCallback, abFlag);
        }
    };

    class UgcListFeaturedContentRequest : public HttpRequestUgcContentList
    {
    public:
        UgcListFeaturedContentRequest(const char* apBody, const Session* apSession, const char* apEndpoint,
            const UgcContentListCallback& akCallback);
        virtual ~UgcListFeaturedContentRequest();
    };

    UgcListFeaturedContentRequest::UgcListFeaturedContentRequest(const char* apBody, const Session* apSession,
        const char* apEndpoint, const UgcContentListCallback& akCallback) :
        HttpRequestUgcContentList(6, apSession, FUN_14263ced0(apSession, apEndpoint, FUN_1425de000()).c_str(), 0, akCallback, false)
    {
        FUN_14267e800(this);
        FUN_14267e8f0(this);
        FUN_14267eca0(this, apBody, true);
        FUN_14267e950(this);
    }
}
}   // namespace f4m_14263ca10

// @f4 0x14263cbf0
namespace f4m_14263cbf0 {
struct BNetResponseData_14263cbf0;


namespace bnet {
class BaseCallback;
template <class T>
class UniquePtr {
public:
    void* ptr;
    void* pad;
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();
};
}

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_14263cbf0;


struct BNetPayload_14263cbf0 {
    uint64_t f0;
    uint64_t f8;
    uint64_t f10;
    uint64_t f18;
    uint8_t rest[0x12bce0];
};

struct BNetScopedData_14263cbf0 {
    BNetPayload_14263cbf0* ptr;
    void (*deleter)(void*);

    BNetScopedData_14263cbf0(BNetPayload_14263cbf0* p);
    ~BNetScopedData_14263cbf0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_14263cbf0 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData_14263cbf0 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_14263cbf0 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_14263cbf0 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_14263cbf0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_14263cbf0* result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse_14263cbf0(BNetHttpResponse_14263cbf0* resp);
};

extern "C" {
extern void* (*DAT_1465a34b8)(size_t size);
void FUN_14262ebd0(BNetHandler_14263cbf0* self, BNetHttpResponse_14263cbf0* resp);
uint32_t FUN_142682670(BNetHttpResponse_14263cbf0* resp);
uint64_t FUN_142679c70(uint32_t status, uint32_t sub);
bool FUN_142682e30(BNetHttpResponse_14263cbf0* resp);
void* FUN_142682760(BNetHttpResponse_14263cbf0* resp);
int FUN_14269fb10(void* json, const char* key, void** outNode);
__declspec(noalias) void FUN_142620c40(BNetScopedData_14263cbf0* self, void* ptr) throw(...);
void FUN_1426aea20(void* node, bool flag, void* dst, uint64_t* errCode, BNetErrorBuf_14263cbf0* errBuf);
void FUN_14262e440(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData_14263cbf0** src) throw(...);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    FUN_14262e440(this, (BNetResponseData_14263cbf0**)&other);
}


inline BNetScopedData_14263cbf0::BNetScopedData_14263cbf0(BNetPayload_14263cbf0* p) {
    FUN_142620c40(this, p);
}



static inline BNetPayload_14263cbf0* AllocPayload_14263cbf0() {
    void* mem = DAT_1465a34b8(sizeof(BNetPayload_14263cbf0));
    if (mem) {
        BNetPayload_14263cbf0* p = static_cast<BNetPayload_14263cbf0*>(mem);
        p->f0 = 0;
        p->f8 = 0;
        p->f10 = 0;
        p->f18 = 0;
        return p;
    }
    return 0;
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
bnet::UniquePtr<bnet::BaseCallback> BNetHandler_14263cbf0::HandleResponse_14263cbf0(BNetHttpResponse_14263cbf0* resp) {
    FUN_14262ebd0(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = FUN_142682670(resp);
    uint64_t errCode = FUN_142679c70(status, sub);
    if (FUN_142682e30(resp)) {
        return this->MakeError(errCode);
    }

    void* node;
    if (FUN_14269fb10(FUN_142682760(resp), "platform.response", &node) != 0) {
        this->LogError("\"platform.response\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }

    BNetScopedData_14263cbf0 holder(AllocPayload_14263cbf0());
    uint64_t parseErr = 0;
    BNetErrorBuf_14263cbf0 errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    BNetPayload_14263cbf0* payload = holder.ptr;
    FUN_1426aea20(node, true, payload, &parseErr, &errBuf);
    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }

    this->result->statusCode = errCode;
    BNetResponseData_14263cbf0* res = this->result;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    BNetPayload_14263cbf0* tmpPtr = res->data.ptr;
    res->data.ptr = payload;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    return *reinterpret_cast<bnet::UniquePtr<bnet::BaseCallback>*>(&this->result);
}
}   // namespace f4m_14263cbf0
