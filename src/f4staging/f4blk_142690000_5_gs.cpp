// src/f4staging/f4blk_142690000_5_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1426957e0
namespace f4m_1426957e0 {
typedef void (*DeallocateFn)(void* pBlock);

extern DeallocateFn DAT_1465a34c0;  // allocator's deallocate entry

struct CbBase_142695620;  // callback wrapper base the request constructor forwards to

// Heap block the text buffer uses when the inline characters do not fit.  // src: PDB 1.10.155
struct DynamicBuffer
{
    char* _Myfirst;
    char* _Mylast;
    char* _Myend;
};

// Fixed-capacity text buffer with a large inline character array.
struct UrlText
{
    DynamicBuffer m_dynamicBuffer;             // +0x00
    __declspec(align(16)) char mBuffer[4016];  // +0x20 inline characters

    // The heap block is empty for a short text: its characters live inline.
    const char* Text() const
    {
        return m_dynamicBuffer._Myend == m_dynamicBuffer._Myfirst ? mBuffer : m_dynamicBuffer._Myfirst;
    }

    ~UrlText()
    {
        if (m_dynamicBuffer._Myfirst)
        {
            DAT_1465a34c0(m_dynamicBuffer._Myfirst);
            m_dynamicBuffer._Myfirst = 0;
            m_dynamicBuffer._Mylast = 0;
            m_dynamicBuffer._Myend = 0;
        }
    }
};

UrlText FUN_142695fc0(unsigned int productId);  // Builds the service URL
void FUN_14267e800(void* request);              // Adds the BNET key to the request

namespace bnet
{
class GlobalInfo;
class HttpResponseInfo;

template <typename T>
class UniquePtr;

template <typename T, typename U>
class Callback;

template <typename T>
class HttpRequest
{
public:
    HttpRequest(unsigned int method, const void* host, const void* path, unsigned int flags,
                const CbBase_142695620& callback, bool async);
    virtual ~HttpRequest();
};

namespace Status
{
class ExtServerStatusResult;

class GetExtServerStatusRequest : public HttpRequest<Callback<UniquePtr<ExtServerStatusResult>, HttpResponseInfo>>
{
public:
    GetExtServerStatusRequest(GlobalInfo& info, unsigned int productId, const CbBase_142695620& callback);
};
}
}

// bnet::Status::GetExtServerStatusRequest::GetExtServerStatusRequest(
//     bnet::GlobalInfo&, bnet::Status::ProductId,
//     bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>&)
// src: PDB 1.10.155
bnet::Status::GetExtServerStatusRequest::GetExtServerStatusRequest(
    GlobalInfo& info, unsigned int productId, const CbBase_142695620& callback)
    : HttpRequest<Callback<UniquePtr<ExtServerStatusResult>, HttpResponseInfo>>(
          0, &info, FUN_142695fc0(productId).Text(), 0, callback, false)
{
    FUN_14267e800(this);
}
}   // namespace f4m_1426957e0

// @f4 0x142695cb0
namespace f4m_142695cb0 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_142695cb0 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_142695cb0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_142695cb0 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_142695cb0() : ptr(0), len(0) {}
    ~NetStringBase_142695cb0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_142695cb0 : NetStringBase_142695cb0 {
    wchar_t buf[48];

    NetString48_142695cb0(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_142695cb0() {}
};

NetString2000_142695cb0 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_142695cb0& name, const NetString2000_142695cb0& val);

struct HttpRequest_142695cb0 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_142695cb0::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_142695cb0(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_142695cb0

// @f4 0x142695d90
namespace f4m_142695d90 {
struct BNetResponseData_142695d90;


namespace bnet {
class BaseCallback;
template <class T>
class UniquePtr {
public:
    BNetResponseData_142695d90* ptr;
    void* pad;
    UniquePtr(UniquePtr&& other) : ptr(other.ptr), pad(other.pad) { other.ptr = 0; other.pad = 0; }
    ~UniquePtr();
};
}

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_142695d90;


struct BNetScopedData_142695d90 {
    void* ptr;
    void (*deleter)(void*);

    BNetScopedData_142695d90(void* node, uint64_t* errCode, void* errBuf);
    ~BNetScopedData_142695d90() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_142695d90 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData_142695d90 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_142695d90 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_142695d90 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_142695d90 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    bnet::UniquePtr<bnet::BaseCallback> result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse_142695d90(BNetHttpResponse_142695d90* resp);
};

extern "C" {
void __fastcall FUN_1426966e0(BNetHandler_142695d90* self, BNetHttpResponse_142695d90* resp);
uint32_t __fastcall FUN_142682670(BNetHttpResponse_142695d90* resp);
uint64_t __fastcall FUN_142679c70(uint32_t status, uint32_t sub);
bool __fastcall FUN_142682e30(BNetHttpResponse_142695d90* resp);
void* __fastcall FUN_142682760(BNetHttpResponse_142695d90* resp);
int __fastcall FUN_14269fb10(void* json, const char* key, void** outNode);
void __fastcall FUN_142696210(BNetScopedData_142695d90* self, void* node, uint64_t* errCode, void* errBuf) throw(...);
}

inline BNetScopedData_142695d90::BNetScopedData_142695d90(void* node, uint64_t* errCode, void* errBuf) {
    FUN_142696210(this, node, errCode, errBuf);
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
bnet::UniquePtr<bnet::BaseCallback> BNetHandler_142695d90::HandleResponse_142695d90(BNetHttpResponse_142695d90* resp) {
    FUN_1426966e0(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = FUN_142682670(resp);
    uint64_t errCode = FUN_142679c70(status, sub);
    if (FUN_142682e30(resp)) {
        return this->MakeError(errCode);
    }

    void* node;
    if (FUN_14269fb10(FUN_142682760(resp), "platform.response", &node) != 0) {
        this->LogError("\"platform.response\" not found in JSON");
        return this->MakeError(0x2000000000005ULL);
    }

    uint64_t parseErr;
    BNetErrorBuf_142695d90 errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    BNetScopedData_142695d90 holder(node, &parseErr, &errBuf);
    uint64_t err = parseErr;
    if (!holder.ptr || err != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(err);
    }

    this->result.ptr->statusCode = 0;
    BNetResponseData_142695d90* res = this->result.ptr;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    void* tmpPtr = res->data.ptr;
    res->data.ptr = holder.ptr;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    return static_cast<bnet::UniquePtr<bnet::BaseCallback>&&>(this->result);
}
}   // namespace f4m_142695d90

// @f4 0x142695fc0
namespace f4m_142695fc0 {
// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

void FUN_142684270(Url* url, const char* text);
void FUN_1426848d0(Url* url, const char* key, const char* value);
extern const char DAT_1430604b4[];

class FUN_14260c320
{
public:
    FUN_14260c320(const char* text) { FUN_142684270(this, text); }
    ~FUN_14260c320();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

extern void (*DAT_1465a34c0)(void*);

// A number formatted as text.
struct NumberText
{
    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[16];

    NumberText() : first(nullptr), limit(nullptr), length(0)
    {
        local[0] = 0;
        last = first;
    }
    ~NumberText()
    {
        if (first)
            DAT_1465a34c0(first);
    }
    const char* Data() const { return limit == first ? local : first; }
    NumberText& FUN_142696df0(const char* format, ...);
};

namespace bnet
{
namespace Status
{
enum ProductId : unsigned int;
}
}

namespace bnet
{
namespace Status
{
// The original function is local to its source file; this namespace stands in for that file.
namespace ServerStatusFile
{
// src: PDB 1.10.155 0x142695fc0
Url BuildUrl(ProductId productId)
{
    Url url("/status/ext-server-status");
    FUN_1426848d0(&url, "product_id", NumberText().FUN_142696df0(DAT_1430604b4, productId).Data());
    return url;
}
}
}
}
}   // namespace f4m_142695fc0
