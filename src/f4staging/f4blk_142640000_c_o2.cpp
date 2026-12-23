// src/f4staging/f4blk_142640000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <intrin.h>
#include <new>

// @f4 0x14264c010
namespace f4m_14264c010 {
void FUN_14264c060(void* apThis);

void* FUN_14264c010(void* apThis)
{
	FUN_14264c060(apThis);
	return apThis;
}
}   // namespace f4m_14264c010

// @f4 0x14264c040
namespace f4m_14264c040 {
void FUN_14264c1c0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 FUN_14264c040(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_14264c1c0(auiArg0, auiArg1, auiArg2, auiArg3, 0);
	return auiArg1;
}
}   // namespace f4m_14264c040

// @f4 0x14264c060
namespace f4m_14264c060 {
std::weak_ptr<int> FUN_14264c060(const std::weak_ptr<int>& other)
{
    return other;
}
}   // namespace f4m_14264c060

// @f4 0x14264c0c0
namespace f4m_14264c0c0 {
struct RefCounted_1425f6c50 {
    void** vtable;
    volatile long refCount;
    volatile long refCount2;
};

struct Holder_1425f6c50 {
    void* ptr;
    RefCounted_1425f6c50* ref;
};

extern "C" void FUN_14264c0c0(Holder_1425f6c50* self, void* a, RefCounted_1425f6c50* b)
{
    RefCounted_1425f6c50* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            typedef void (*VFunc)(void*);
            reinterpret_cast<VFunc>(ref->vtable[0])(ref);
            if (_InterlockedDecrement(&ref->refCount2) == 0) {
                reinterpret_cast<VFunc>(ref->vtable[1])(ref);
            }
        }
    }
    self->ref = b;
    self->ptr = a;
}
}   // namespace f4m_14264c0c0

// @f4 0x14264c140
namespace f4m_14264c140 {
struct RefCountBlock_14264c140
{
    void* unk00;                     
    long useCount;                   
};

struct ExceptionStorage_14264c140
{
    void* vtable;                    
    uint64_t unk08;                  
    uint64_t unk10;                  
};

extern "C" {
    extern void (*DAT_142c17b08)(void*);
    extern void* DAT_14304ca80[];
    extern uint8_t DAT_1436c5070[];
}

__declspec(noreturn) void FUN_142937684(void* object, const void* throwInfo);
void FUN_14264c0c0(void* sharedPtr, void* objectPtr, RefCountBlock_14264c140* block);

void FUN_14264c140(void* sharedPtr, void* objectPtr, RefCountBlock_14264c140* block, bool throwOnExpired)
{
    if (block != 0) {
        long count = block->useCount;
        while (count != 0) {
            if (_InterlockedCompareExchange(&block->useCount, count + 1, count) == count)
                return FUN_14264c0c0(sharedPtr, objectPtr, block);
            count = block->useCount;
        }
    }
    if (throwOnExpired) {
        ExceptionStorage_14264c140 exceptionStorage;
        DAT_142c17b08(&exceptionStorage);
        void* vtable = DAT_14304ca80;
        const void* throwInfo = DAT_1436c5070;
        exceptionStorage.vtable = vtable;
        FUN_142937684(&exceptionStorage, throwInfo);
    }
}
}   // namespace f4m_14264c140

// @f4 0x14264c1c0
namespace f4m_14264c1c0 {
// The reference block a smart pointer points at.  src: reasoned name
struct RefBlock {
    uint8_t m_pad00[8];
    volatile long m_count;  // +0x08
};

// The intrusive smart pointer being copied into.  src: reasoned name
struct SmartPointer {
    void* m_object;    // +0x00
    RefBlock* m_ref;   // +0x08
};

// Releases the destination's previous reference and stores the new pair.
// src: reasoned name
extern "C" void FUN_14264c0c0(SmartPointer* dest, void* object, RefBlock* ref);

// Copy-constructs a smart pointer into the caller's storage, keeping a
// reference only when the source still owns one.  src: reasoned name
SmartPointer* CopyPointer(const SmartPointer* source, SmartPointer* dest)
{
    dest->m_object = 0;
    dest->m_ref = 0;

    RefBlock* ref = source->m_ref;
    void* object = source->m_object;

    if (ref == 0)
        return dest;

    long count = ref->m_count;
    if (count == 0)
        return dest;

    do {
        if (_InterlockedCompareExchange(&ref->m_count, count + 1, count) == count) {
            FUN_14264c0c0(dest, object, ref);
            return dest;
        }
        count = ref->m_count;
    } while (count != 0);

    return dest;
}
}   // namespace f4m_14264c1c0

// @f4 0x14264c220
namespace f4m_14264c220 {
struct ControlBlock_14264c220
{
    uint64_t vtable;
    long uses;

    bool IncrefNz()
    {
        long count = uses;
        while (count != 0)
        {
            if (_InterlockedCompareExchange(&uses, count + 1, count) == count)
                return true;
            count = uses;
        }
        return false;
    }

    void DecRef();
};

struct PtrBase_14264c220;

void FUN_14264c0c0(PtrBase_14264c220* self, void* ptr, ControlBlock_14264c220* rep);

struct PtrBase_14264c220
{
    void* ptr;
    ControlBlock_14264c220* rep;

    PtrBase_14264c220()
        : ptr(0)
        , rep(0)
    {
    }

    bool Reset(void* otherPtr, ControlBlock_14264c220* otherRep, bool shouldThrow)
    {
        if (otherRep && otherRep->IncrefNz())
        {
            FUN_14264c0c0(this, otherPtr, otherRep);
            return true;
        }
        if (shouldThrow)
            throw std::bad_weak_ptr();
        return false;
    }
};

struct WeakPtr_14264c220 : public PtrBase_14264c220
{
};

struct SharedPtr_14264c220 : public PtrBase_14264c220
{
    explicit SharedPtr_14264c220(const WeakPtr_14264c220& other, bool shouldThrow = true)
    {
        Reset(other.ptr, other.rep, shouldThrow);
    }

    ~SharedPtr_14264c220()
    {
        if (rep)
            rep->DecRef();
    }
};

struct EnableSharedHolder_14264c220
{
    WeakPtr_14264c220 wptr;

    SharedPtr_14264c220 FUN_14264c220();
};

SharedPtr_14264c220 EnableSharedHolder_14264c220::FUN_14264c220()
{
    return SharedPtr_14264c220(wptr);
}
}   // namespace f4m_14264c220

// @f4 0x14264c2e0
namespace f4m_14264c2e0 {
extern void* (*DAT_1465a34b8)(size_t);
class _FUN_1426b9a80 { public: _FUN_1426b9a80(void*,void*,void*,int,void*); };
_FUN_1426b9a80* FUN_14264c2e0(void* const& first,void* second,void* const& third,const int& fourth,void* fifth) {
 return new(DAT_1465a34b8(0x22670)) _FUN_1426b9a80(first,second,third,fourth,fifth);
}
}   // namespace f4m_14264c2e0

// @f4 0x14264c370
namespace f4m_14264c370 {
// src: reasoned name, twin of CreateSessionResumeTokenRequest (0x1426bda70); the constructed object's vtable is
// ??_7SessionResumeRequest@bnet@@6B@ (path "/login/token-login").
// Allocates a Bethesda.net session-resume request (0x22670 bytes) with the bnet allocation hook and constructs it.

extern void* (*DAT_1465a34b8)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    namespace FUN_1426b9ec0
    {
        // bnet::SessionResumeRequest; its constructor is unnamed in the symbol map.
        struct SessionResumeRequest
        {
            SessionResumeRequest(void* apSession, void* apToken, void* apCallback);
            char data[0x22670];
        };
    }
    using FUN_1426b9ec0::SessionResumeRequest;
}

bnet::SessionResumeRequest* CreateSessionResumeRequest(void* const* apSession, void* apToken, void* apCallback)
{
    return new (DAT_1465a34b8(sizeof(bnet::SessionResumeRequest)))
        bnet::SessionResumeRequest(*apSession, apToken, apCallback);
}
}   // namespace f4m_14264c370

// @f4 0x14264c430
namespace f4m_14264c430 {
extern void* (*DAT_1465a34b8)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}

        struct Settings* FUN_14264bc40();
    };

    struct Settings
    {
        char header[0x1f8];
        char options[1];
    };

    int FUN_1425de000();

    struct Session
    {
        char header[0x578];
        const char* pName;
        char pad580[8];
        const char* pNameEnd;
        char pad590[8];
        char acNameBuffer[1];

        const char* GetName() const
        {
            const char* pResult = pName;
            if (pNameEnd == pResult)
                pResult = acNameBuffer;
            return pResult;
        }
    };

    namespace FUN_1426b9a80
    {
        struct Job
        {
            Job(const char* apName, const Tag& arTag, char* apOptions, int aiValue, const void* apArg);

            static __forceinline Job* Create(Session* apSession, const Tag& arTag, char* apOptions, int aiValue, const void* apArg)
            {
                const char* pName = apSession->GetName();
                return new (DAT_1465a34b8(sizeof(Job))) Job(pName, arTag, apOptions, aiValue, apArg);
            }

            char data[0x22670];
        };
    }
    using FUN_1426b9a80::Job;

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
AsyncOperationProxy FUN_14264c430(Session* apSession, const void* apArg)
{
    Tag kTag;
    return DAT_1466a3978->FUN_1425f5910(JobPtr(Job::Create(apSession, kTag, kTag.FUN_14264bc40()->options,
        FUN_1425de000(), apArg)));
}
}
}   // namespace f4m_14264c430

// @f4 0x14264c520
namespace f4m_14264c520 {
extern void* (*DAT_1465a34b8)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session
    {
        char header[0x15e0];
        const char* pName;
        char pad15e8[8];
        const char* pNameEnd;
        char pad15f8[8];
        char acNameBuffer[1];

        const char* GetName() const
        {
            const char* pResult = pName;
            if (pNameEnd == pResult)
                pResult = acNameBuffer;
            return pResult;
        }
    };

    namespace FUN_1426b9ec0
    {
        struct Job
        {
            Job(const char* apName, const Tag& arTag, const void* apArg);

            static __forceinline Job* Create(Session* apSession, const Tag& arTag, const void* apArg)
            {
                const char* pName = apSession->GetName();
                return new (DAT_1465a34b8(sizeof(Job))) Job(pName, arTag, apArg);
            }

            char data[0x22670];
        };
    }
    using FUN_1426b9ec0::Job;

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
AsyncOperationProxy FUN_14264c520(Session* apSession, const void* apArg)
{
    Tag kTag;
    return DAT_1466a3978->FUN_1425f5910(JobPtr(Job::Create(apSession, kTag, apArg)));
}
}
}   // namespace f4m_14264c520

// @f4 0x14264c610
namespace f4m_14264c610 {
int FUN_14259b6d0(const char* name, const char* candidate);

namespace bnet
{
    // enumerator names are reasoned from the strings; the PDB has only the enum name
    enum SessionAuthType
    {
        SessionAuthType_Basic = 0,
        SessionAuthType_Anonymous = 1,
        SessionAuthType_LegalDocs = 2
    };

    struct NullOptT {};

    // class and method names from PDB 1.10.155 symbols
    namespace detail
    {
        template <class T>
        class Optional
        {
        public:
            Optional(NullOptT) : hasData(false) {}
            Optional(const T& a_value) : hasData(true) { new (&data) T(a_value); }  // Q14: placement new gives the flag-then-value store order
            ~Optional() { DestroyData(); }
            bool HasData() const { return hasData; }

        private:
            void DestroyData() { hasData = false; }

            T data;
            bool hasData;
        };
    }

    template <class T, int N>
    class Optional : public detail::Optional<T>
    {
    public:
        Optional(NullOptT a_null) : detail::Optional<T>(a_null) {}
        Optional(const T& a_value) : detail::Optional<T>(a_value) {}
    };

    Optional<SessionAuthType, 1> SessionAuthTypeStringToEnum(const char* name);
}

// src: PDB 1.10.155 symbol bnet::SessionAuthTypeStringToEnum
bnet::Optional<bnet::SessionAuthType, 1> bnet::SessionAuthTypeStringToEnum(const char* name)
{
    if (FUN_14259b6d0(name, "basic") == 0)
        return SessionAuthType_Basic;
    if (FUN_14259b6d0(name, "anonymous") == 0 || FUN_14259b6d0(name, "anonymous-account") == 0)
        return SessionAuthType_Anonymous;
    if (FUN_14259b6d0(name, "legal documents") == 0 || FUN_14259b6d0(name, "legal-docs") == 0)
        return SessionAuthType_LegalDocs;
    return NullOptT();
}
}   // namespace f4m_14264c610

// @f4 0x14264c6f0
namespace f4m_14264c6f0 {
namespace bnet {

class BaseTarget_14264c6f0 {};
class DerivedSource_14264c6f0 : public BaseTarget_14264c6f0 {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }

protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));

public:
    T* m_ptr;
    DeleterFn m_deleter;
};

} // namespace bnet

// Moves ownership from a derived bnet::UniquePtr to a base bnet::UniquePtr with a new deleter.
bnet::UniquePtr<bnet::BaseTarget_14264c6f0> FUN_14264c6f0(
    bnet::UniquePtr<bnet::DerivedSource_14264c6f0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14264c6f0*))
{
    bnet::UniquePtr<bnet::DerivedSource_14264c6f0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14264c6f0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14264c6f0>(static_cast<bnet::BaseTarget_14264c6f0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14264c6f0

// @f4 0x14264c720
namespace f4m_14264c720 {
struct Request14264c720;
// The completion callback.
void FUN_1425fbb30(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_14264c6f0(Request14264c720* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request14264c720 {
    Request14264c720* FUN_14264c720(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425fbb30 as its callback.
Request14264c720* Request14264c720::FUN_14264c720(void* name, void* unused, void* context)
{
    FUN_14264c6f0(this, name, FUN_1425fbb30, context, 0);
    return this;
}
}   // namespace f4m_14264c720

// @f4 0x14264c750
namespace f4m_14264c750 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_142625850;
void FUN_14260e0f0(SmallVec_142625850* self, size_t cap);
void FUN_142610640(SmallVec_142625850* self, const char* const* val);

struct SmallVec_142625850 {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            FUN_142610640(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                FUN_14260e0f0(this, next);
                FUN_142610640(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot_142625850 {
    uint8_t unk00[0x18];
    ~CbSlot_142625850();
};

struct CbBase_142625850 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142625850 Clone() const;
};

struct Member215d8_142625850;
void FUN_142674c80(Member215d8_142625850* self);
struct Member215d8_142625850 {
    uint8_t unk00[0x1070];
    Member215d8_142625850() { FUN_142674c80(this); }
    ~Member215d8_142625850();
};

struct HttpRequestBase_142625850;
void FUN_14267e320(HttpRequestBase_142625850* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142625850 {
    virtual ~HttpRequestBase_142625850();
    uint8_t unk08[0x1158];
    SmallVec_142625850 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142625850(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14264cb30 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector_14264c750 {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class HttpRequest : public HttpRequestBase_142625850 {
public:
    Member215d8_142625850 m_215d8;
    CbSlot_142625850 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142625850& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bool, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142625850& cb, bool a7)
    : HttpRequestBase_142625850(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14264cb30*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_14264c750

// @f4 0x14264c950
namespace f4m_14264c950 {
namespace bnet
{
    class HttpResponseInfo;

    template <typename Sig, typename Arg>
    class Callback;

    class HttpRequestBase_FUN_14260c030
    {
    public:
        ~HttpRequestBase_FUN_14260c030();
        virtual void* FUN_vdtor(uint32_t flags);
        char base[0x215d0];
    };

    class Buffer_FUN_14260c2a0
    {
    public:
        ~Buffer_FUN_14260c2a0();
        char data[0x70];
    };

    template <typename T>
    class HttpRequest : public HttpRequestBase_FUN_14260c030
    {
    public:
        virtual ~HttpRequest();

        Buffer_FUN_14260c2a0 buffer;    // 0x215d8
        char pad[0x22648 - 0x215d8 - 0x70];
        void* callbackContext;          // 0x22648
        void (*callbackRelease)(void*); // 0x22650
    };

    template <typename T>
    HttpRequest<T>::~HttpRequest()
    {
        if (callbackRelease)
            callbackRelease(callbackContext);
        callbackContext = 0;
    }

    template class HttpRequest<Callback<bool, HttpResponseInfo> >;
}
}   // namespace f4m_14264c950

// @f4 0x14264c9b0
namespace f4m_14264c9b0 {
// src: solved twin 0x14264c950

namespace bnet
{
    class HttpResponseInfo;

    template <typename Sig, typename Arg>
    class Callback;

    class HttpRequestBase_FUN_14260c030
    {
    public:
        ~HttpRequestBase_FUN_14260c030();
        virtual void* FUN_vdtor(uint32_t flags);
        char base[0x215d0];
    };

    class Buffer_FUN_14260c2a0
    {
    public:
        ~Buffer_FUN_14260c2a0();
        char data[0x70];
    };

    template <typename T>
    class __declspec(novtable) HttpRequest_14264c9b0 : public HttpRequestBase_FUN_14260c030
    {
    public:
        virtual ~HttpRequest_14264c9b0();

        Buffer_FUN_14260c2a0 buffer;    // 0x215d8
        char pad[0x22648 - 0x215d8 - 0x70];
        void* callbackContext;          // 0x22648
        void (*callbackRelease)(void*); // 0x22650
    };

extern "C" char DAT_1430593a8[];

    template <typename T>
    HttpRequest_14264c9b0<T>::~HttpRequest_14264c9b0()
    {
        *(void**)this = DAT_1430593a8;
        if (callbackRelease)
            callbackRelease(callbackContext);
        callbackContext = 0;
    }

    template class HttpRequest_14264c9b0<Callback<bool, HttpResponseInfo> >;
}
}   // namespace f4m_14264c9b0

// @f4 0x14264ca30
namespace f4m_14264ca30 {
// HttpRequest vftable installed while the base subobjects are destroyed.  // src: PDB 1.10.155
extern const unsigned char DAT_1430593a8[];

extern "C" {
// MemoryManager deallocation used by the deleting destructor path.
void FUN_140003110(void* block);
// bnet::BaseHttpRequest::~BaseHttpRequest  // src: PDB 1.10.155
void FUN_14260c030(void* self);
// bnet::_impl::JsonBuilder::~JsonBuilder  // src: PDB 1.10.155
void FUN_14260c2a0(void* self);
}

// bnet::HttpRequest<bnet::Callback<bool,bnet::HttpResponseInfo>> layout.  // src: PDB 1.10.155
struct HttpRequest {
    const unsigned char* vftable;                       // 0x0000
    char pad0[0x215d8 - 0x08];                          // 0x0008
    char jsonBuilder[0x22648 - 0x215d8];                // 0x215d8
    void* callbackArgument;                             // 0x22648
    void* callbackFunction;                             // 0x22650
};

// bnet::HttpRequest<bnet::Callback<bool,bnet::HttpResponseInfo>>::`scalar deleting destructor'  // src: PDB 1.10.155
HttpRequest* FUN_14264ca30(HttpRequest* self, int flags)
{
    try {
        self->vftable = DAT_1430593a8;

        void (*callback)(void*) = (void (*)(void*))self->callbackFunction;
        if (callback != nullptr)
            callback(self->callbackArgument);
        self->callbackArgument = nullptr;

        FUN_14260c2a0(&self->jsonBuilder);
        __nop();
        FUN_14260c030(self);

        if ((flags & 1) != 0)
            FUN_140003110(self);

        return self;
    } catch (...) {
        FUN_140003110(self);
        throw;
    }
}
}   // namespace f4m_14264ca30

// @f4 0x14264cab0
namespace f4m_14264cab0 {
namespace bnet
{
    class HttpResponseInfo;

    template <typename Sig, typename Arg>
    class Callback;

    class HttpRequestBase_FUN_14260c030
    {
    public:
        ~HttpRequestBase_FUN_14260c030();
        virtual void* FUN_vdtor(uint32_t flags);
        char base[0x215d0];
    };

    class Buffer_FUN_14260c2a0
    {
    public:
        ~Buffer_FUN_14260c2a0();
        char data[0x70];
    };

    template <typename T>
    class HttpRequest : public HttpRequestBase_FUN_14260c030
    {
    public:
        virtual ~HttpRequest();
        void* FUN_14264cab0(uint32_t flags);

        Buffer_FUN_14260c2a0 buffer;    // 0x215d8
        char pad[0x22648 - 0x215d8 - 0x70];
        void* callbackContext;          // 0x22648
        void (*callbackRelease)(void*); // 0x22650
    };

    template <typename T>
    HttpRequest<T>::~HttpRequest()
    {
        if (callbackRelease)
            callbackRelease(callbackContext);
        callbackContext = 0;
    }

    template <typename T>
    void* HttpRequest<T>::FUN_14264cab0(uint32_t flags)
    {
        this->HttpRequest<T>::~HttpRequest();
        if (flags & 1)
            operator delete(this);
        return this;
    }

    template class HttpRequest<Callback<bool, HttpResponseInfo> >;
}
}   // namespace f4m_14264cab0

// @f4 0x14264cc10
namespace f4m_14264cc10 {
struct HttpResp_14264ce70
{
    int responseKind; // inferred
    int httpStatus;
};

namespace bnet
{
    enum BNetError : uint64_t;

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
    };

    class HttpResponseInfo;
    template<class T, class Info> class Callback : public BaseCallback
    {
    public:
        uint64_t operationId;
        bool hasData;
        T added;
        BNetError result;
    };

    // The owner carries both the callback and its deleter.
    template<class T> struct UniquePtr
    {
        T* pObject;
        void (*pDeleter)(void*);
        ~UniquePtr();
    };

    typedef UniquePtr<BaseCallback> CallbackOwner;

    // Field names are inferred from construction, append and destruction.
    template<class T, size_t N> struct FixedStorage
    {
        T* first;
        T* last;
        T* limit;
        size_t length;
        T local[N]; // Inline elements used until the container grows.
    };

    template<class T> struct OptionalValue
    {
        T value;
        bool present;
    };

    struct HttpHeader
    {
        FixedStorage<wchar_t, 48> name;
        FixedStorage<wchar_t, 4048> value;
    };

    struct JsonLevel
    {
        int kind;
        bool needsComma;
    };

    class BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
        // Slot 8 reads the error recorded by the request. Method names are inferred.
        virtual BNetError GetError();
        virtual void UnknownVirtual10();
        virtual CallbackOwner HandleResponse(HttpResp_14264ce70& response, void* pUnknown) = 0;
        virtual CallbackOwner FinishWithError(BNetError result) = 0;
        virtual const char* UnknownVirtual28(int httpStatus, int platformStatus);
        virtual void UnknownVirtual30(const char* pMessage);

        OptionalValue<unsigned> service;
        OptionalValue<FixedStorage<char, 128> > host;
        uint16_t port;
        OptionalValue<FixedStorage<char, 128> > uiUnknownC0; // meaning unknown
        void* connectionProvider;
        uint64_t uiUnknown170; // meaning unknown
        void* session;
        void* connection;
        bool secure;
        uint64_t connectionResult;
        unsigned uiUnknown198; // meaning unknown
        FixedStorage<wchar_t, 2000> url;
        FixedStorage<const wchar_t*, 3> acceptedTypes;
        FixedStorage<HttpHeader, 16> headers;
        bool uiUnknown215B8; // meaning unknown
        const void* context;
        bool uiUnknown215C8; // meaning unknown
        bool uiUnknown215C9; // meaning unknown
        int64_t deadline;
    };

    template<class C> class HttpRequest : public BaseHttpRequest
    {
    public:
        virtual CallbackOwner FinishWithError(BNetError result);
        FixedStorage<char, 4096> json;
        FixedStorage<JsonLevel, 6> levels;
        UniquePtr<C> callbackOwner;
    };

    class VerifyFingerprintRequest : public HttpRequest<Callback<bool, HttpResponseInfo>>
    {
    public:
        virtual CallbackOwner HandleResponse(HttpResp_14264ce70& response, void* pUnknown);
    };

    // The request class whose response handler reads "accepted" (vtable slot 3; class name unknown).
    class AcceptRequest_14264cc10 : public HttpRequest<Callback<bool, HttpResponseInfo>>
    {
    public:
        CallbackOwner FUN_14264cc10(HttpResp_14264ce70& response, void* pUnknown);
    };
}

// Placeholder class from the symbol map; its handler works on the request object itself.
struct ReqHandler_14264ce70
{
    void OnHttpError(HttpResp_14264ce70* pResponse);
};
int FUN_142682670(HttpResp_14264ce70* pResponse);
bnet::BNetError FUN_142679c70(int httpStatus, int platformStatus);
bool FUN_142682e30(HttpResp_14264ce70* pResponse);
void* FUN_142682760(HttpResp_14264ce70* pResponse);
int FUN_14269f780(void* pJson, const char* pKey, bool* pValue);

bnet::CallbackOwner FUN_14264c720(bnet::UniquePtr<bnet::Callback<bool, bnet::HttpResponseInfo> >& owner);

// src: reasoned - twin of bnet::VerifyFingerprintRequest slot 3 (0x14265d1e0), reads the "accepted" flag; class name unknown.
bnet::CallbackOwner bnet::AcceptRequest_14264cc10::FUN_14264cc10(HttpResp_14264ce70& response, void* pUnknown)
{
    reinterpret_cast<ReqHandler_14264ce70*>(this)->OnHttpError(&response);
    int httpStatus = response.httpStatus;
    BNetError result = FUN_142679c70(httpStatus, FUN_142682670(&response));
    if (FUN_142682e30(&response))
    {
        Callback<bool, HttpResponseInfo>* current = callbackOwner.pObject;
        current->hasData = true;
        current->added = false;
        return FinishWithError(result);
    }

    bool accepted = false;
    if (FUN_14269f780(FUN_142682760(&response), "accepted", &accepted))
    {
        Callback<bool, HttpResponseInfo>* current = callbackOwner.pObject;
        current->hasData = true;
        current->added = false;
        UnknownVirtual30("\"accepted\" not found in Json");
        return FinishWithError((BNetError)0x2000000000005ULL);
    }

    callbackOwner.pObject->result = result;
    Callback<bool, HttpResponseInfo>* current = callbackOwner.pObject;
    current->hasData = true;
    current->added = accepted;
    return FUN_14264c720(callbackOwner);
}
}   // namespace f4m_14264cc10

// @f4 0x14264cd20
namespace f4m_14264cd20 {
struct LargeObject
{
    uint8_t pad00[0x22648];
    void* unk22648;
};

void* FUN_14267f480();

void* FUN_14264cd20(LargeObject* obj)
{
    if (obj->unk22648 != 0)
        return (char*)obj->unk22648 + 0x248;
    return FUN_14267f480();
}
}   // namespace f4m_14264cd20

// @f4 0x14264cd40
namespace f4m_14264cd40 {
struct LegalDocResponse {
  char pad0[0x248];
  char additionalInfo[1];
};

struct AcceptLegalDocRequest {
  char pad0[0x22648];
  const LegalDocResponse *response;
};

extern const char DAT_1430594c8[];
extern const char DAT_143059500[];
extern const char *FUN_14267f480(const AcceptLegalDocRequest *, int, int);

static const char *GetStatusInfo(int statusCode)
{
  switch (statusCode) {
  case 400:
    return DAT_1430594c8;
  case 401:
    return DAT_143059500;
  default:
    return 0;
  }
}

const char *FUN_14264cd40(const AcceptLegalDocRequest *self, int statusCode, int errorCode)
{
  const char *info = GetStatusInfo(statusCode);
  if (info) {
    return info;
  }
  if (self->response) {
    return self->response->additionalInfo;
  }
  return FUN_14267f480(self, statusCode, errorCode);
}
}   // namespace f4m_14264cd40

// @f4 0x14264cd80
namespace f4m_14264cd80 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_14264cd80(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_14264cd80

// @f4 0x14264cda0
namespace f4m_14264cda0 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_14264cda0(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_14264cda0

// @f4 0x14264cdb0
namespace f4m_14264cdb0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_14264cdb0(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_14264cdb0

// @f4 0x14264cdc0
namespace f4m_14264cdc0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_14264cdc0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14264cdc0

// @f4 0x14264cdd0
namespace f4m_14264cdd0 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_14264cdd0(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_14264cdd0

// @f4 0x14264cde0
namespace f4m_14264cde0 {
struct SubObject
{
    uint8_t unknown000[8];
    uint64_t unknown238;
    uint8_t unknown240;
};

struct Object
{
    uint8_t unknown000[0x238];
    SubObject sub;
};

struct Root
{
    uint8_t unknown000[0x22648];
    Object* unknown22648;
};

void FUN_14260caf0(SubObject* sub);

void FUN_14264cde0(Root* root)
{
    Object* object = root->unknown22648;
    if (object->sub.unknown238 != 0)
        return;
    SubObject* sub = &object->sub;
    sub->unknown238 = 0;
    sub->unknown240 = 0;
    FUN_14260caf0(sub);
}
}   // namespace f4m_14264cde0

// @f4 0x14264ce10
namespace f4m_14264ce10 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void FUN_14264ce10(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_14264ce10

// @f4 0x14264ce20
namespace f4m_14264ce20 {
struct Nested {
    uint8_t unknown000[0x18];
    void* unknown018;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_14264c720(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_14264ce20(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown018 = value;
    FUN_14264c720(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_14264ce20

// @f4 0x14264ce60
namespace f4m_14264ce60 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_14264ce60(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_14264ce60

// @f4 0x14264cfc0
namespace f4m_14264cfc0 {
void FUN_14264cfc0(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_14264cfc0

// @f4 0x14264cfd0
namespace f4m_14264cfd0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_1425fc200(void*);

void FUN_14264cfd0(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m20);
}
}   // namespace f4m_14264cfd0

// @f4 0x14264cfe0
namespace f4m_14264cfe0 {
struct Object_14264cfe0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_14264cfe0(const Object_14264cfe0* object)
{
    return object->value;
}
}   // namespace f4m_14264cfe0

// @f4 0x14264cff0
namespace f4m_14264cff0 {
// FUN_14264cff0: calls the function the global DAT_1465a34b8 points to with 0x460.
// src: reasoned (name unknown)
extern void (*DAT_1465a34b8)(uint32_t a_value);

void FUN_14264cff0()
{
    DAT_1465a34b8(0x460);
}
}   // namespace f4m_14264cff0
