// src/f4staging/f4blk_142650000_c_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <emmintrin.h>

// @f4 0x14265c830
namespace f4m_14265c830 {
extern void* (*DAT_1465a34b8)(unsigned int size);   // SDK alloc

struct GlobalInfo
{
};
enum AuthScheme { kAuthSchemeNone };
enum Platform { kPlatformNone };
struct CbBase_142625850
{
    virtual ~CbBase_142625850() {}
};

namespace bnet_std
{
struct void_t {};
}

namespace bnet
{
typedef void (*Deleter)(void*);
class HttpResponseInfo
{
public:
    __int64 m_code;
};
enum BNetError : unsigned __int64 { kBNetErrorNone, kBNetErrorCancelled = 0x3000000000008 };

struct ConvertTag
{
    void* m_unused;
    ConvertTag() : m_unused(0) {}
};

class AccountUnlinkingRequest
{
public:
    AccountUnlinkingRequest(GlobalInfo& info, char* token, AuthScheme scheme, Platform platform, const CbBase_142625850& callback);
};
}

namespace bnet
{
namespace FUN_1425e0700
{
class RequestOwner
{
public:
    void* m_ptr;
    Deleter m_deleter;
    explicit RequestOwner(AccountUnlinkingRequest* ptr);
    ~RequestOwner()
    {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
};
}
using FUN_1425e0700::RequestOwner;

namespace FUN_142647d80
{
class HttpOwner
{
public:
    void* m_ptr;
    Deleter m_deleter;
    HttpOwner(RequestOwner&& other, ConvertTag tag = ConvertTag());
    ~HttpOwner()
    {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
};
}
using FUN_142647d80::HttpOwner;

namespace FUN_1425eede0
{
class RequestPtr
{
public:
    void* m_ptr;
    Deleter m_deleter;
    RequestPtr(HttpOwner&& other);
    RequestPtr(const RequestPtr& other);
    ~RequestPtr();
};
}
using FUN_1425eede0::RequestPtr;

struct ShortText
{
    ShortText() : m_length(0) { m_text[0] = 0; }
    __int64 m_length;
    char m_text[0x208];
};

struct LongText
{
    LongText() : m_length(0) { m_text[0] = 0; }
    __int64 m_length;
    char m_text[0x200];
};


template <class R, class I>
class Callback : public CbBase_142625850
{
public:
    typedef R Result;
    Callback() : m_unk08(-1), m_unk10(false), m_unk18(0), m_unk20(-1) {}
    virtual ~Callback() {}
    virtual void Invoke(R& result, I info) = 0;

    __int64 m_unk08;
    bool m_unk10;
    R m_result;
    __int64 m_unk18;
    __int64 m_unk20;
    __int64 m_unk28;
    ShortText m_text30;
    LongText m_text240;
};

template <class C, class O>
class CallbackBind : public C
{
public:
    typedef typename C::Result R;
    typedef void (O::*Method)(R& result, HttpResponseInfo info);

    CallbackBind(O* obj, Method method) : m_obj(obj), m_method(method) {}
    virtual void Invoke(R& result, HttpResponseInfo info) {}

    O* m_obj;
    Method m_method;
};

class SessionToken
{
public:
    char* Token()
    {
        return Size() == 0 ? m_inline : m_begin;
    }
    unsigned __int64 Size() const { return m_end - m_begin; }
    char* m_begin;
    char* m_unk08;
    char* m_end;
    char* m_unk18;
    char m_inline[0x200];
};

class UpgradeTokenResult
{
public:
    SessionToken m_token;
};

template <class T>
class UniquePtr
{
public:
    T* operator->() const { return m_ptr; }
    T* m_ptr;
    Deleter m_deleter;
};

struct Operation
{
    // The fields before the error code are not mapped yet: reached by offset.
    BNetError& Error() { return *reinterpret_cast<BNetError*>(reinterpret_cast<char*>(this) + 0x18); }
    void FUN_1426005f0(const HttpResponseInfo& info);
};

class IOperationSink
{
public:
    virtual void V0();
    virtual void V1();
};

struct SinkRef
{
    IOperationSink* m_sink;
};

struct SinkPtr
{
    IOperationSink* m_ptr;
    Deleter m_deleter;
    ~SinkPtr() { if (m_deleter) m_deleter(m_ptr); }
};

SinkPtr FUN_1425fbba0(Operation*& operation);

class IListener
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void Complete(const SinkPtr& sink);
};

class Job
{
public:
    virtual void V0();
    __int64 m_unk08;
    __int64 m_unk10;
};

class IJobCollection
{
public:
    virtual void Add(RequestPtr request);
};

class UnlinkAccountFlow : public Job, public IJobCollection
{
public:
    void OnTokenUpgraded(unsigned __int64 tokenId, UniquePtr<UpgradeTokenResult>&& result, BNetError error, const HttpResponseInfo& info);
    void FUN_14265c710(bnet_std::void_t& result, HttpResponseInfo info);

    // The fields past the two bases are not mapped yet: reached by offset.
    IListener*& Listener() { return *reinterpret_cast<IListener**>(reinterpret_cast<char*>(this) + 0x148); }
    Operation*& CurrentOperation() { return *reinterpret_cast<Operation**>(reinterpret_cast<char*>(this) + 0x150); }
    bool& Cancelled() { return *reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x161); }
    float& Progress() { return *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x164); }
    AuthScheme& Scheme() { return *reinterpret_cast<AuthScheme*>(reinterpret_cast<char*>(this) + 0x168); }

    __forceinline void Notify(const SinkPtr& sink)
    {
        if (Listener())
            Listener()->Complete(sink);
        else
            sink.m_ptr->V1();
    }
};

typedef CallbackBind<Callback<bnet_std::void_t, HttpResponseInfo>, UnlinkAccountFlow> UnlinkCallback;

template <class T, unsigned int Size, class A2, class A3, class A4, class A5>
__forceinline T* New(const A2& a2, const A3& a3, const A4& a4, const A5& a5)
{
    GlobalInfo info;
    return new (DAT_1465a34b8(Size)) T(info, a2, a3, a4, const_cast<A5&>(a5));
}
}

Platform FUN_1425de000();

// src: PDB 1.10.155
void bnet::UnlinkAccountFlow::OnTokenUpgraded(unsigned __int64 tokenId, UniquePtr<UpgradeTokenResult>&& result, BNetError error, const HttpResponseInfo& info)
{
    (void)tokenId;
    if (!error)
    {
        Progress() = 0.5f;
        Add(HttpOwner(RequestOwner(New<AccountUnlinkingRequest, 0x22668>(
            result->m_token.Token(), Scheme(), FUN_1425de000(), UnlinkCallback(this, &UnlinkAccountFlow::FUN_14265c710)))));
    }
    else
    {
        CurrentOperation()->Error() = error;
        CurrentOperation()->FUN_1426005f0(info);
        if (Cancelled())
            CurrentOperation()->Error() = kBNetErrorCancelled;
        Notify(FUN_1425fbba0(CurrentOperation()));
    }
}
}   // namespace f4m_14265c830

// @f4 0x14265cb70
namespace f4m_14265cb70 {
extern "C" void(__cdecl* DAT_1465a34c0)(void* pBuffer);
extern "C" const char* DAT_1438b9fc0;
extern const void* const DAT_14305c308[];

namespace bnet {

struct DynamicBuffer
{
    char* m_pData;
    char* m_pEnd;
    char* m_pCapacityEnd;
};

struct UrlString
{
    DynamicBuffer m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[4000];

    ~UrlString()
    {
        if (m_dynamicBuffer.m_pData != nullptr) {
            DAT_1465a34c0(m_dynamicBuffer.m_pData);
            m_dynamicBuffer.m_pData = nullptr;
            m_dynamicBuffer.m_pEnd = nullptr;
            m_dynamicBuffer.m_pCapacityEnd = nullptr;
        }
    }
};

struct Url
{
    UrlString m_url;
    bool m_queryStarted;
    char m_querySeparator;

    const char* c_str() const
    {
        return m_url.m_dynamicBuffer.m_pCapacityEnd == m_url.m_dynamicBuffer.m_pData ? m_url.m_buffer
                                                                                     : m_url.m_dynamicBuffer.m_pData;
    }
};

Url FUN_1426bc610(const char* pServerUrl);

struct GlobalInfo;
struct HttpResponseInfo;
template <class T, class U>
struct Callback;

void FUN_14264c750(void* self, int server, const GlobalInfo& info, const char* pUrl, int method,
                   Callback<bool, HttpResponseInfo>& callback, bool deferred);
void FUN_14264c950(void* self);
void FUN_14267e850(void* self);
void FUN_14267e8f0(void* self);

struct HttpRequestBase
{
    void* m_pVTable;

    HttpRequestBase(int server, const GlobalInfo& info, const char* pUrl, int method,
                    Callback<bool, HttpResponseInfo>& callback, bool deferred)
    {
        FUN_14264c750(this, server, info, pUrl, method, callback, deferred);
    }
    ~HttpRequestBase() { FUN_14264c950(this); }
};

class UsernameValidationRequest : public HttpRequestBase
{
public:
    UsernameValidationRequest(const GlobalInfo& info, const char* pUsername, Callback<bool, HttpResponseInfo>& callback);
};

// src: PC_PDB_2019 0x14265cb70
UsernameValidationRequest::UsernameValidationRequest(const GlobalInfo& info, const char* pUsername,
                                                     Callback<bool, HttpResponseInfo>& callback)
    : HttpRequestBase(1, info, FUN_1426bc610(DAT_1438b9fc0).c_str(), 0, callback, false)
{
    m_pVTable = (void*)DAT_14305c308;
    FUN_14267e850(this);
    FUN_14267e8f0(this);
}

}  // namespace bnet
}   // namespace f4m_14265cb70

// @f4 0x14265ce60
namespace f4m_14265ce60 {
struct CbBase_142625850;
extern "C" void (*DAT_1465a34c0)(void*);
extern "C" void* DAT_1438ba000;
extern "C" uint8_t DAT_14305c518;

namespace bnet {
class HttpResponseInfo;
template <class R, class A> class Callback;

template <class T>
class HttpRequest {
public:
    HttpRequest(unsigned int a, const void* b, const void* c, unsigned int d, const CbBase_142625850& e, bool f);
    virtual ~HttpRequest();
    uint8_t unk08[0x215d0];
    uint8_t payload[0x28];
};

class VerifyFingerprintRequest : public HttpRequest<Callback<bool, HttpResponseInfo> > {
public:
    VerifyFingerprintRequest(const void* arg2, void* arg3, void* arg4, void* arg5, const CbBase_142625850& arg9);
};
}

extern "C++" {
struct DynFixedString_14265cfc0
{
    char* begin;
    uint64_t unk08;
    char* end;
    uint64_t unk18;
    char inlineData[0xfb0];
    char* GetText() { char* t = begin; if (end == t) t = inlineData; return t; }
    ~DynFixedString_14265cfc0()
    {
        if (begin) {
            DAT_1465a34c0(begin);
            _mm_store_si128((__m128i*)&begin, _mm_setzero_si128());
            end = 0;
        }
    }
};
}

const void* FUN_14264bba0(const void* arg);
DynFixedString_14265cfc0 FUN_1426bc800(void* global, const void* arg);
void FUN_14267e850(bnet::VerifyFingerprintRequest* request);
void FUN_14267e8f0(bnet::VerifyFingerprintRequest* request);
void FUN_14267e8d0(bnet::VerifyFingerprintRequest* request, const char* type);
void FUN_14267ebd0(bnet::VerifyFingerprintRequest* request, void* arg);
void FUN_142675f20(uint8_t* data);
void FUN_142606a30(uint8_t* data, const uint8_t* source, void* arg);
void FUN_142676060(uint8_t* data);

// src: PC_PDB_2019 0x14265ce60
bnet::VerifyFingerprintRequest::VerifyFingerprintRequest(const void* arg2, void* arg3, void* arg4, void* arg5, const CbBase_142625850& arg9)
    : HttpRequest<Callback<bool, HttpResponseInfo> >(1, arg2, FUN_1426bc800(DAT_1438ba000, FUN_14264bba0(arg2)).GetText(), 1, arg9, false)
{
    FUN_14267e850(this);
    FUN_14267e8f0(this);
    FUN_14267e8d0(this, "application/json");
    FUN_14267ebd0(this, arg3);
    FUN_142675f20(payload);
    FUN_142606a30(payload, &DAT_14305c518, arg4);
    FUN_142606a30(payload, reinterpret_cast<const uint8_t*>("location"), arg5);
    FUN_142676060(payload);
}
}   // namespace f4m_14265ce60

// @f4 0x14265cfc0
namespace f4m_14265cfc0 {
struct CbBase_142625850;
extern "C" void (*DAT_1465a34c0)(void*);
extern "C" void* DAT_1438ba000;
extern "C" uint8_t DAT_14305c518;

namespace bnet {
class HttpResponseInfo;
template <class R, class A> class Callback;

template <class T>
class HttpRequest {
public:
    HttpRequest(unsigned int a, const void* b, const void* c, unsigned int d, const CbBase_142625850& e, bool f);
    virtual ~HttpRequest();
    uint8_t unk08[0x215d0];
    uint8_t payload[0x28];
};

class VerifyFingerprintRequest : public HttpRequest<Callback<bool, HttpResponseInfo> > {
public:
    VerifyFingerprintRequest(const void* arg2, void* arg3, void* arg4, const CbBase_142625850& arg9);
};
}

extern "C++" {
struct DynFixedString_14265cfc0
{
    char* begin;
    uint64_t unk08;
    char* end;
    uint64_t unk18;
    char inlineData[0xfb0];
    char* GetText() { char* t = begin; if (end == t) t = inlineData; return t; }
    ~DynFixedString_14265cfc0()
    {
        if (begin) {
            DAT_1465a34c0(begin);
            _mm_store_si128((__m128i*)&begin, _mm_setzero_si128());
            end = 0;
        }
    }
};
}

const void* FUN_14264bba0(const void* arg);
DynFixedString_14265cfc0 FUN_1426bc800(void* global, const void* arg);
void FUN_14267e850(bnet::VerifyFingerprintRequest* request);
void FUN_14267e8f0(bnet::VerifyFingerprintRequest* request);
void FUN_14267e8d0(bnet::VerifyFingerprintRequest* request, const char* type);
void FUN_14267ebd0(bnet::VerifyFingerprintRequest* request, void* arg);
void FUN_142675f20(uint8_t* data);
void FUN_142606a30(uint8_t* data, const uint8_t* source, void* arg);
void FUN_142676060(uint8_t* data);

// src: PC_PDB_2019 0x14265cfc0
bnet::VerifyFingerprintRequest::VerifyFingerprintRequest(const void* arg2, void* arg3, void* arg4, const CbBase_142625850& arg9)
    : HttpRequest<Callback<bool, HttpResponseInfo> >(1, arg2, FUN_1426bc800(DAT_1438ba000, FUN_14264bba0(arg2)).GetText(), 1, arg9, false)
{
    FUN_14267e850(this);
    FUN_14267e8f0(this);
    FUN_14267e8d0(this, "application/json");
    FUN_14267ebd0(this, arg3);
    FUN_142675f20(payload);
    FUN_142606a30(payload, &DAT_14305c518, arg4);
    FUN_142676060(payload);
}
}   // namespace f4m_14265cfc0
