// src/f4staging/f4blk_142630000_d_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>

// @f4 0x14263d140
namespace f4m_14263d140 {
// src: RTTI (??_7UgcListByEntitlementIdsRequest@bnet@@6B@; bases HttpRequest<Callback<UniquePtr<FixedVector<UgcContent,25>>,
// HttpResponseInfo>> and BaseHttpRequest). Builds the "list by entitlement ids" query URL into a temporary, hands it to the
// HttpRequest base (request kind 6), then fills the request.

namespace bnet
{
    class Session;
    class UgcContentListCallback;
    // A view of the entitlement ids (passed by value).
    struct EntitlementIdList
    {
        const uint64_t* pIds;
        uint64_t        uiCount;
    };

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

    QueryString FUN_14263da00(EntitlementIdList akIds, const char* apEndpoint);

    class BaseHttpRequest;
    class HttpRequestUgcContentList;
    void FUN_14262e470(HttpRequestUgcContentList* apThis, int aeKind, const Session* apSession, const char* apUrl,
        int aiFlags, const UgcContentListCallback& akCallback, bool abFlag);
    void FUN_14267e800(BaseHttpRequest* apThis);
    void FUN_14267e8f0(BaseHttpRequest* apThis);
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

    class UgcListByEntitlementIdsRequest : public HttpRequestUgcContentList
    {
    public:
        UgcListByEntitlementIdsRequest(const Session* apSession, EntitlementIdList akIds, const char* apEndpoint,
            const UgcContentListCallback& akCallback);
        virtual ~UgcListByEntitlementIdsRequest();
    };

    UgcListByEntitlementIdsRequest::UgcListByEntitlementIdsRequest(const Session* apSession, EntitlementIdList akIds,
        const char* apEndpoint, const UgcContentListCallback& akCallback) :
        HttpRequestUgcContentList(6, apSession, FUN_14263da00(akIds, apEndpoint).c_str(), 0, akCallback, false)
    {
        FUN_14267e800(this);
        FUN_14267e8f0(this);
        FUN_14267e950(this);
    }
}
}   // namespace f4m_14263d140

// @f4 0x14263d230
namespace f4m_14263d230 {
extern void* DAT_143056bd8[];
extern void (*DAT_1465a34c0)(void*);

namespace bnet {

struct IdList {
    const void* data;
    unsigned long long count;
};

struct PathBuffer {
    char* begin;
    char* end;
    char* capacity;
    char pad[8];
    char inlineData[0xfb0];
    const char* c_str() const { return capacity == begin ? inlineData : begin; }
    ~PathBuffer()
    {
        if (begin) {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            capacity = 0;
        }
    }
};

PathBuffer FUN_14263da00(IdList ids, const void* entitlements);

namespace FUN_14262e470 {

struct Request {
    Request(int method, const void* host, const char* path, int flags, const void* extra, bool b);
    ~Request();
    void FUN_14267e800();
    void FUN_14267e8f0();
    void FUN_14267eca0(const void* auth, bool b);
    void FUN_14267e950();
};

}

struct UgcListByEntitlementIdsRequest : FUN_14262e470::Request {
    UgcListByEntitlementIdsRequest(const void* auth, const void* host, IdList ids, const void* entitlements, const void* extra);
};

// src: RTTI
UgcListByEntitlementIdsRequest::UgcListByEntitlementIdsRequest(const void* auth, const void* host, IdList ids, const void* entitlements, const void* extra)
    : Request(6, host, FUN_14263da00(ids, entitlements).c_str(), 0, extra, false)
{
    *reinterpret_cast<void***>(this) = DAT_143056bd8;
    FUN_14267e800();
    FUN_14267e8f0();
    FUN_14267eca0(auth, true);
    FUN_14267e950();
}

}
}   // namespace f4m_14263d230

// @f4 0x14263d430
namespace f4m_14263d430 {
extern const char DAT_142c4bde0[];
extern void (*DAT_1465a34c0)(void* ptr);

struct EntryRecord {
    uint32_t value;
    uint32_t extra;
};

template <class T>
struct BNetAllocator {
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind {
        typedef BNetAllocator<U> other;
    };

    BNetAllocator() {}
    template <class U>
    BNetAllocator(const BNetAllocator<U>&) {}

    pointer allocate(size_type count);
    void deallocate(pointer ptr, size_type)
    {
        DAT_1465a34c0(ptr);
    }

    void construct(pointer ptr, const T& val) { new (ptr) T(val); }
    void destroy(pointer ptr) { ptr->~T(); }
    size_type max_size() const { return static_cast<size_type>(-1) / sizeof(T); }
};

template <size_t BufferSize>
class DynFixedString {
public:
    DynFixedString()
        : heapBuffer(), length(0)
    {
        buffer[0] = '\0';
        heapBuffer.clear();
    }

    const char* CStr() const
    {
        return (heapBuffer.capacity() == 0) ? buffer : &heapBuffer[0];
    }

    std::vector<char, BNetAllocator<char>> heapBuffer;
    size_t length;
    char buffer[BufferSize];
};

struct JsonWriter;
void FUN_1426b5540(JsonWriter* writer);
void FUN_1426b5500(JsonWriter* writer);
void FUN_1426b56e0(JsonWriter* writer, const char* text, bool escape);
DynFixedString<0x20>* FUN_1425e5c50(DynFixedString<0x20>* out, const char* format, ...);

struct JsonWriter {
    JsonWriter()
        : text(), depth(0), needComma(true), compact(true)
    {}

    DynFixedString<500> text;
    uint64_t depth;
    bool needComma;
    bool compact;
};

struct EntryList {
    EntryRecord* items;
    size_t count;

    JsonWriter FUN_14263d430() const;
};

JsonWriter EntryList::FUN_14263d430() const
{
    JsonWriter writer;
    FUN_1426b5540(&writer);

    EntryRecord* current = items;
    EntryRecord* finish = current + count;
    for (; current != finish; ++current) {
        DynFixedString<0x20> formatted;
        DynFixedString<0x20>* result = FUN_1425e5c50(&formatted, DAT_142c4bde0, current->value);
        FUN_1426b56e0(&writer, result->CStr(), false);
    }

    FUN_1426b5500(&writer);
    return writer;
}
}   // namespace f4m_14263d430

// @f4 0x14263d7c0
namespace f4m_14263d7c0 {
struct BNetResponseData_14263d7c0;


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

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_14263d7c0;


struct BNetPayload_14263d7c0 {
    uint64_t f0;
    uint64_t f8;
    uint64_t f10;
    uint64_t f18;
    uint8_t rest[0x12bce0];
};

struct BNetScopedData_14263d7c0 {
    BNetPayload_14263d7c0* ptr;
    void (*deleter)(void*);

    BNetScopedData_14263d7c0(BNetPayload_14263d7c0* p);
    ~BNetScopedData_14263d7c0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_14263d7c0 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData_14263d7c0 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_14263d7c0 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_14263d7c0 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_14263d7c0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_14263d7c0* result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse_14263d7c0(BNetHttpResponse_14263d7c0* resp);
};

extern "C" {
extern void* (*DAT_1465a34b8)(size_t size);
void FUN_14262ebd0(BNetHandler_14263d7c0* self, BNetHttpResponse_14263d7c0* resp);
uint32_t FUN_142682670(BNetHttpResponse_14263d7c0* resp);
uint64_t FUN_142679c70(uint32_t status, uint32_t sub);
bool FUN_142682e30(BNetHttpResponse_14263d7c0* resp);
void* FUN_142682760(BNetHttpResponse_14263d7c0* resp);
int FUN_14269fb10(void* json, const char* key, void** outNode);
__declspec(noalias) void FUN_142620c40(BNetScopedData_14263d7c0* self, void* ptr) throw(...);
void FUN_1426aea20(void* node, bool flag, void* dst, uint64_t* errCode, BNetErrorBuf_14263d7c0* errBuf);
void FUN_14262e440(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData_14263d7c0** src) throw(...);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    FUN_14262e440(this, (BNetResponseData_14263d7c0**)&other);
}


inline BNetScopedData_14263d7c0::BNetScopedData_14263d7c0(BNetPayload_14263d7c0* p) {
    FUN_142620c40(this, p);
}



static inline BNetPayload_14263d7c0* AllocPayload_14263d7c0() {
    void* mem = DAT_1465a34b8(sizeof(BNetPayload_14263d7c0));
    if (mem) {
        BNetPayload_14263d7c0* p = static_cast<BNetPayload_14263d7c0*>(mem);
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
bnet::UniquePtr<bnet::BaseCallback> BNetHandler_14263d7c0::HandleResponse_14263d7c0(BNetHttpResponse_14263d7c0* resp) {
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

    BNetScopedData_14263d7c0 holder(AllocPayload_14263d7c0());
    uint64_t parseErr = 0;
    BNetErrorBuf_14263d7c0 errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    BNetPayload_14263d7c0* payload = holder.ptr;
    FUN_1426aea20(node, true, payload, &parseErr, &errBuf);
    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }

    this->result->statusCode = errCode;
    BNetResponseData_14263d7c0* res = this->result;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    BNetPayload_14263d7c0* tmpPtr = res->data.ptr;
    res->data.ptr = payload;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    return *reinterpret_cast<bnet::UniquePtr<bnet::BaseCallback>*>(&this->result);
}
}   // namespace f4m_14263d7c0

// @f4 0x14263da00
namespace f4m_14263da00 {
// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

class FUN_14260c320
{
public:
    FUN_14260c320(const FUN_14260c320& other);
    ~FUN_14260c320();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

extern void (*DAT_1465a34c0)(void*);

namespace bnet
{
namespace _detail
{
class UgcFilterInfo
{
public:
    uint8_t unk0000[0x1258];
};

class UgcAuthorFilterInfo
{
public:
    uint8_t unk00[0x60];
};

class UgcPageFilterInfo
{
public:
    int sort;
    int order;
    int page;
    int numberResults;
};
}

class UgcBrowseInfo : public _detail::UgcFilterInfo, public _detail::UgcAuthorFilterInfo, public _detail::UgcPageFilterInfo
{
};
}

// Text joined from the ids; it frees its heap block.
struct IdListText
{
    void* first;
    uint8_t unk08[0x228];
    ~IdListText()
    {
        if (first)
            DAT_1465a34c0(first);
    }
};

// bnet::ArrayView<bnet::VCCS::Fulfillment::EntitlementId>
struct EntitlementIdView
{
    const void* first;
    const void* last;
    EntitlementIdView(const EntitlementIdView& other) : first(other.first), last(other.last) {}
    // The ids as one text.
    IdListText FUN_14263d430() const;
};

// bnet::UgcUtil::GenerateBrowseUrl
Url FUN_1426b4f20(const char* basePath, const bnet::_detail::UgcPageFilterInfo* pageFilter,
                  const bnet::_detail::UgcFilterInfo* filter, const bnet::_detail::UgcAuthorFilterInfo* authorFilter);
void FUN_142684910(Url* url, const char* key, const IdListText& value);

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace WorkshopListFile
{
// src: PDB 1.10.155 0x14263da00
Url BuildUrl(EntitlementIdView entitlementIds, const UgcBrowseInfo& info)
{
    Url url = FUN_1426b4f20("/ugc-workshop/list", &info, &info, &info);
    EntitlementIdView ids(entitlementIds);
    IdListText text = ids.FUN_14263d430();
    FUN_142684910(&url, "entitlement_ids", text);
    return url;
}
}
}
}   // namespace f4m_14263da00
