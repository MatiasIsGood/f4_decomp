// src/f4staging/f4blk_142610000_8_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <new>
#include <intrin.h>
#include <utility>

// @f4 0x142618490
namespace f4m_142618490 {
struct K2Local
{
    unsigned __int64 f0;
    unsigned __int64 f8;
    unsigned __int64 f10;
    unsigned char f18;
    unsigned char pad1[0x207];
    unsigned __int64 f220;
    unsigned char f228;
    unsigned char rest[0x207];
};

extern "C" void FUN_142617400(void* self, void* p, K2Local* data);
extern "C" void* FUN_1426177a0();

void FUN_142618490(void* self, unsigned __int64 a2, unsigned __int64 a3, void* a4, K2Local* a5)
{
    *(unsigned __int64*)((char*)self + 0x288) = a3;
    if (a4)
    {
        FUN_142617400(self, a4, a5);
        return;
    }

    void* p = FUN_1426177a0();
    if (p)
    {
        K2Local local;
        local.f0 = (unsigned __int64)-1;
        local.f10 = 0;
        local.f18 = 0;
        local.f220 = 0;
        local.f228 = 0;
        FUN_142617400(self, p, &local);
    }
}
}   // namespace f4m_142618490

// @f4 0x142618520
namespace f4m_142618520 {
struct CbBase_142697a10
{
    virtual ~CbBase_142697a10() {}
};

extern void* (*DAT_1465a34b8)(unsigned int size);   // SDK alloc

namespace bnet_std
{
struct void_t {};
}

namespace bnet
{
typedef void (*Deleter)(void*);

struct ConvertTag
{
    void* m_unused;
    ConvertTag() : m_unused(0) {}
};

struct OptionalPlatform
{
    OptionalPlatform(const OptionalPlatform& other)
    {
        m_set = other.m_set;
        if (m_set)
            m_value = other.m_value;
    }
    int m_value;
    bool m_set;
};

class UgcChunkedUploadInitiationRequest
{
public:
    UgcChunkedUploadInitiationRequest(const void* uploader, const void* upload, const char* name, OptionalPlatform platform,
                                      const char* type, unsigned __int64 size, const CbBase_142697a10& callback);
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
    explicit RequestOwner(UgcChunkedUploadInitiationRequest* ptr);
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

struct Range
{
    Range() : m_first(-1), m_last(-1) {}
    int m_first;
    int m_last;
};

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

class HttpResponseInfo
{
public:
    __int64 m_code;
};

template <class R, class I>
class Callback : public CbBase_142697a10
{
public:
    typedef R Result;
    Callback() : m_unk08(-1), m_unk10(false), m_unk18(0) {}
    virtual ~Callback() {}
    virtual void Invoke(R& result, I info) = 0;

    __int64 m_unk08;
    bool m_unk10;
    R m_result;
    __int64 m_unk18;
    Range m_unk20;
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

struct Uploader;

struct UploaderRef
{
    std::shared_ptr<Uploader> FUN_14264c040();
};

class Text
{
public:
    char* Get()
    {
        char* text = m_begin;
        if (m_end == text)
            text = m_inline;
        return text;
    }
    char* m_begin;
    char* m_unk08;
    char* m_end;
    char* m_unk18;
    char m_inline[0x10];
};

class ChunkedUploadFlow : public Job, public IJobCollection
{
public:
    void FUN_142618520(void* sender, void* result, unsigned __int64 error, void* info);
    void FUN_142617400(unsigned __int64 error, void* info);
    void FUN_142618490(unsigned __int64& result, HttpResponseInfo info);

    char m_unk20[0x188];
    char m_upload[8];               // 1a8
    UploaderRef m_uploader;         // 1b0
    char m_unk1b1[0xf];
    Text m_name;                    // 1c0
    OptionalPlatform m_platform;    // 1f0
    Text m_type;                    // 1f8
    char m_unk228[0x50];
    unsigned __int64 m_size;        // 278
};

typedef CallbackBind<Callback<unsigned __int64, HttpResponseInfo>, ChunkedUploadFlow> ChunkCallback;

template <class T, unsigned int Size, class A1, class A2, class A3, class A4, class A5, class A6, class A7>
__forceinline T* New(const A1& a1, const A2& a2, const A3& a3, const A4& a4, const A5& a5, const A6& a6, const A7& a7)
{
    return new (DAT_1465a34b8(Size)) T(a1, a2, a3, a4, a5, a6, a7);
}
}

// src: RTTI (class name from the CallbackBind vtable this method installs)
void bnet::ChunkedUploadFlow::FUN_142618520(void* sender, void* result, unsigned __int64 error, void* info)
{
    std::shared_ptr<Uploader> uploader = m_uploader.FUN_14264c040();
    if (uploader)
    {
        Add(HttpOwner(RequestOwner(New<UgcChunkedUploadInitiationRequest, 0x22668>(
            uploader.get(), m_upload, m_name.Get(), m_platform, m_type.Get(), m_size,
            ChunkCallback(this, &ChunkedUploadFlow::FUN_142618490)))));
    }
    else
    {
        FUN_142617400(0x2000000000003, info);
    }
}
}   // namespace f4m_142618520

// @f4 0x142618750
namespace f4m_142618750 {
namespace bnet_std {
// src: PDB 1.10.155 bnet_std::void_t
struct void_t {
};
}

namespace bnet {

// src: PDB 1.10.155 bnet::BNetError
enum BNetError : __int64 {
};

class GlobalInfo {
};

class HttpResponseInfo {
public:
    // src: PDB 1.10.155 bnet::_impl::_detail::FixedString<char,512,0,0,bnet::_impl::StdAllocator<char> >
    struct FixedString512 {
        struct FakeVector {
        };
        FakeVector m_dynamicBuffer;
        unsigned __int64 m_length;
        char m_buffer[512];
        FixedString512() : m_length(0) { m_buffer[0] = 0; }
    };

    int m_status;
    int m_code;
    FixedString512 m_serverMessage;
    FixedString512 m_additionalInformation;

    HttpResponseInfo() : m_status(-1), m_code(-1) {}
};

class BaseCallback {
public:
    virtual ~BaseCallback() {}
};

template <class Result, class Info>
class Callback : public BaseCallback {
public:
    virtual ~Callback() {}
    virtual void Invoke(Result aResult, Info& arInfo);
    Callback() : m_operationId(-1), m_dataSet(false), m_error((BNetError)0) {}

    unsigned __int64 m_operationId;
    bool m_dataSet;
    Result m_data;
    BNetError m_error;
    Info m_status;
};

class ChunkedUploadFlow;

template <class Cb, class Owner>
struct CallbackBind : public Cb {
    typedef void (Owner::*Method)(unsigned __int64, unsigned __int64, BNetError, HttpResponseInfo&);
    CallbackBind(Owner* apOwner, Method apMethod) : pOwner(apOwner), pMethod(apMethod) {}
    virtual void Invoke(bnet_std::void_t aResult, HttpResponseInfo& arInfo);
    Owner* pOwner;
    Method pMethod;
};

typedef CallbackBind<Callback<bnet_std::void_t, HttpResponseInfo>, ChunkedUploadFlow> RetryCallback;

struct SharedCount {
    virtual void Dispose();
    virtual void Destroy();
    volatile long iUses;
    volatile long iWeaks;
};

struct SharedUser {
    void* pData;
    SharedCount* pCount;
    ~SharedUser()
    {
        SharedCount* pShared = pCount;
        if (pShared) {
            if (_InterlockedDecrement(&pShared->iUses) == 0) {
                pShared->Dispose();
                if (_InterlockedDecrement(&pShared->iWeaks) == 0)
                    pShared->Destroy();
            }
        }
    }
};

struct UserProvider {
    SharedUser FUN_14264c040();
    SharedUser m_user;
};

struct OwnedRequest {
    void* job;
    void (*destroy)(void*);
    ~OwnedRequest() {
        if (destroy) destroy(job);
        job = 0;
    }
};

struct OwnedJob {
    void* job;
    void (*destroy)(void*);
    ~OwnedJob() {
        if (destroy) destroy(job);
        job = 0;
    }
};

struct JobOptions {
    void* context;
    JobOptions() : context(0) {}
};

struct JobHandle_FUN_1425eede0 {
    JobHandle_FUN_1425eede0(OwnedJob&&);
    void* job;
    void (*destroy)(void*);
};

void* FUN_142615a80(void* apUser, GlobalInfo* apGlobalInfo, unsigned __int64* apUploadId, const RetryCallback& arCallback);
extern OwnedRequest FUN_1425e0700(void* apRequest);
extern OwnedJob FUN_142647d80(OwnedRequest&& arJob, JobOptions aOptions);

struct JobBase {
    virtual ~JobBase();
    char jobState[16];
};

struct JobCollection {
    virtual void SubmitJob(const JobHandle_FUN_1425eede0& arHandle);
    char collectionStorage[0x188];
};

// src: PDB 1.10.155 bnet::ChunkedUploadFlow
class ChunkedUploadFlow : public JobBase, public JobCollection {
public:
    void OnUploadInitiated(unsigned __int64 uiFirst, unsigned __int64 uiSecond, BNetError error, HttpResponseInfo& arInfo);
    void FUN_142618520(unsigned __int64 uiFirst, unsigned __int64 uiSecond, BNetError error, HttpResponseInfo& arInfo);
    BNetError FUN_1426177a0();
    void FUN_142617400(BNetError error, HttpResponseInfo& arInfo);

    GlobalInfo m_globalInfo;
    UserProvider m_userProvider;
    char reserved1[0xc8];
    unsigned __int64 m_uiUploadId;
};

// src: PDB 1.10.155 bnet::ChunkedUploadFlow::OnUploadInitiated
void ChunkedUploadFlow::OnUploadInitiated(unsigned __int64 uiFirst, unsigned __int64 uiSecond, BNetError error, HttpResponseInfo& arInfo)
{
    (void)uiFirst;
    m_uiUploadId = uiSecond;
    if (error != (BNetError)0) {
        if (arInfo.m_code == 5051) {
            SharedUser user = m_userProvider.FUN_14264c040();
            if (user.pData != 0) {
                SubmitJob(std::move(JobHandle_FUN_1425eede0(FUN_142647d80(
                    FUN_1425e0700(FUN_142615a80(user.pData, &m_globalInfo, &m_uiUploadId,
                        RetryCallback(this, &ChunkedUploadFlow::FUN_142618520))),
                    JobOptions()))));
            } else {
                FUN_142617400((BNetError)0x2000000000003ULL, arInfo);
            }
        } else {
            FUN_142617400(error, arInfo);
        }
    } else {
        BNetError nextError = FUN_1426177a0();
        if (nextError != (BNetError)0) {
            HttpResponseInfo responseInfo;
            FUN_142617400(nextError, responseInfo);
        }
    }
}

} // namespace bnet
}   // namespace f4m_142618750
