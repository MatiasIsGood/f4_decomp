// src/f4staging/f4blk_142650000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>

// @f4 0x14265d100
namespace f4m_14265d100 {
extern "C" {
    extern void* DAT_1430593a8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14265d100 {
    ~Member_14265d100() {
        FUN_14260c2a0(this);
    }
};

struct Base_14265d100 {
    void* vftable;
    ~Base_14265d100() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14265d100 : public Base_14265d100 {
    char unk08[0x215d0];
    Member_14265d100 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14265d100();
};

// src: PDB 1.10.155
HttpRequest_14265d100::~HttpRequest_14265d100() {
    vftable = &DAT_1430593a8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14265d100

// @f4 0x14265d160
namespace f4m_14265d160 {
extern "C" {
    extern void* DAT_1430593a8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14265d160 {
    ~Member_14265d160() {
        FUN_14260c2a0(this);
    }
};

struct Base_14265d160 {
    void* vftable;
    ~Base_14265d160() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14265d160 : public Base_14265d160 {
    char unk08[0x215d0];
    Member_14265d160 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14265d160() {
        vftable = &DAT_1430593a8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14265d160(HttpRequest_14265d160* p, unsigned int flags) {
    p->~HttpRequest_14265d160();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14265d160

// @f4 0x14265d1e0
namespace f4m_14265d1e0 {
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

// src: RTTI bnet::VerifyFingerprintRequest, slot 3. Method name inferred from CheckEmailRequest.
bnet::CallbackOwner bnet::VerifyFingerprintRequest::HandleResponse(HttpResp_14264ce70& response, void* pUnknown)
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

    bool added = false;
    if (FUN_14269f780(FUN_142682760(&response), "added", &added))
    {
        Callback<bool, HttpResponseInfo>* current = callbackOwner.pObject;
        current->hasData = true;
        current->added = false;
        UnknownVirtual30("\"added\" not found in Json");
        return FinishWithError((BNetError)0x2000000000005ULL);
    }

    callbackOwner.pObject->result = result;
    Callback<bool, HttpResponseInfo>* current = callbackOwner.pObject;
    current->hasData = true;
    current->added = added;
    return FUN_14264c720(callbackOwner);
}
}   // namespace f4m_14265d1e0

// @f4 0x14265d2f0
namespace f4m_14265d2f0 {
struct AddFingerprintRequest;
struct Object2;

struct AddFingerprintRequest
{
    uint8_t pad0[0x22648];
    Object2* m22648;
};

struct Object2
{
    uint8_t pad0[0x248];
    unsigned char m248;
};

extern char DAT_14305b070[];
extern char DAT_14305b020[];
extern char DAT_14305afa0[];

const char* FUN_14267f480(AddFingerprintRequest*, int, void*);

const char* FUN_14265d2f0(AddFingerprintRequest* apArg1, int apArg2, void* apArg3)
{
    bool is199 = false;
    switch (apArg2)
    {
    case 0x190:
        return DAT_14305afa0;
    case 0x191:
        return DAT_14305b020;
    case 0x199:
        is199 = true;
        break;
    }
    if (is199)
    {
        return DAT_14305b070;
    }
    if (apArg1->m22648 != 0)
    {
        return (const char*)((uint8_t*)apArg1->m22648 + 0x248);
    }
    return FUN_14267f480(apArg1, apArg2, apArg3);
}
}   // namespace f4m_14265d2f0

// @f4 0x14265d340
namespace f4m_14265d340 {
extern "C" {
    extern const void* DAT_1438ba040;
    void FUN_14267e850(void* self);
    void FUN_14267e8f0(void* self);
}

void FUN_14267ebd0(void* self, const void*);

struct _FUN_14264c750 {
    _FUN_14264c750(uint32_t, const void*, const void*, uint32_t, const void*, bool);
    virtual ~_FUN_14264c750();
    uint8_t pad[0x22660];
};

namespace bnet {

class VerifyLinkRequest : public _FUN_14264c750 {
public:
    VerifyLinkRequest(const void* arg2, const void* arg3, const uint32_t& arg4, const void* arg5);
    virtual ~VerifyLinkRequest();

    uint32_t field22668;
};

// src: RTTI 0x14265d340
VerifyLinkRequest::VerifyLinkRequest(const void* arg2, const void* arg3, const uint32_t& arg4, const void* arg5)
    : _FUN_14264c750(1, arg2, DAT_1438ba040, 0, arg5, false)
    , field22668(arg4)
{
    FUN_14267e850(this);
    FUN_14267e8f0(this);
    FUN_14267ebd0(this, arg3);
}

} // namespace bnet
}   // namespace f4m_14265d340

// @f4 0x14265d3e0
namespace f4m_14265d3e0 {
extern "C" {
    extern void* DAT_1430593a8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14265d3e0 {
    ~Member_14265d3e0() {
        FUN_14260c2a0(this);
    }
};

struct Base_14265d3e0 {
    void* vftable;
    ~Base_14265d3e0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14265d3e0 : public Base_14265d3e0 {
    char unk08[0x215d0];
    Member_14265d3e0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14265d3e0();
};

// src: PDB 1.10.155
HttpRequest_14265d3e0::~HttpRequest_14265d3e0() {
    vftable = &DAT_1430593a8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14265d3e0

// @f4 0x14265d440
namespace f4m_14265d440 {
extern void FUN_142594b90(void* string, const char* suffix);
// src: reasoned name; callee diagnostic identifies FixedString append operation.
void* AppendFixedStringAndReturn(void* string, const char* suffix)
{
    FUN_142594b90(string, suffix);
    return string;
}
}   // namespace f4m_14265d440

// @f4 0x14265d460
namespace f4m_14265d460 {
void FreeDefaultAlignedAllocation(void* a_ptr);

namespace bnet_std { struct void_t {}; }

namespace bnet
{
	class HttpResponseInfo;

	struct RequestBuffers
	{
		~RequestBuffers() { FUN_14260c2a0(); }
		void FUN_14260c2a0();
		uint8_t unk00[0x1070];
	};

	class __declspec(novtable) HttpRequestBase
	{
	public:
		virtual ~HttpRequestBase() { FUN_14260c030(); }
		void FUN_14260c030();
		uint8_t unk08[0x215D0];
	};

	template <class R, class A> class Callback
	{
	public:
		~Callback()
		{
			if (release)
				release(context);
			context = 0;
		}
		void* context;
		void (*release)(void*);
	};

	template <class C> class HttpRequest : public HttpRequestBase
	{
	public:
		virtual ~HttpRequest() {}
		static void operator delete(void* a_ptr) { FreeDefaultAlignedAllocation(a_ptr); }

		RequestBuffers buffers;  // 215D8
		C callback;              // 22648
	};

	template class HttpRequest<Callback<bool, HttpResponseInfo> >;
}
}   // namespace f4m_14265d460

// @f4 0x14265d730
namespace f4m_14265d730 {
// The singleton returned for the alternate object type.  src: reasoned name
extern "C" char DAT_14305c3a0[];

extern "C" char* FUN_14267f480(void* self, uint32_t type);

// Host object holding the secondary data block.  src: reasoned name
struct Host {
    char pad00[0x22648];
    char* data;          // +0x22648
};

// Picks the object row for a requested type.  src: reasoned name
char* FUN_14265d730(Host* self, uint32_t type)
{
    if (type == 0x191)
        return DAT_14305c3a0;

    char* data = self->data;
    if (data != NULL)
        return data + 0x248;

    return FUN_14267f480(self, type);
}
}   // namespace f4m_14265d730

// @f4 0x14265d760
namespace f4m_14265d760 {
// Answers the block's secondary link.
void* FUN_14265d760(void** block)
{
    return block[1];
}
}   // namespace f4m_14265d760

// @f4 0x14265d770
namespace f4m_14265d770 {
// Answers the block's secondary link.
void* FUN_14265d770(void** block)
{
    return block[1];
}
}   // namespace f4m_14265d770

// @f4 0x14265d780
namespace f4m_14265d780 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};



Object* FUN_14265d780(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	unsigned __int64 v0 = apArg1->u8;
	apThis->u8 = v0;
	apArg1->u0 = 0;
	apArg1->u8 = 0;
	return apThis;
}
}   // namespace f4m_14265d780

// @f4 0x14265d7a0
namespace f4m_14265d7a0 {
// Allocator slot bound to DAT_1465a34b8.  // src: RTTI (callback types)
typedef void* (*AllocFn)(size_t);
extern AllocFn DAT_1465a34b8;

// Allocates a fixed-size block through the global allocator slot.
void* FUN_14265d7a0()
{
    return DAT_1465a34b8(0x130);
}
}   // namespace f4m_14265d7a0

// @f4 0x14265d7b0
namespace f4m_14265d7b0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_14265d820(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_14265d7b0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_14265d820);
}
}   // namespace f4m_14265d7b0

// @f4 0x14265d7f0
namespace f4m_14265d7f0 {
extern void* DAT_1465a34c0;

void FUN_14265ddd0(void* apArg1);

void FUN_14265d7f0(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_14265ddd0(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_14265d7f0

// @f4 0x14265d820
namespace f4m_14265d820 {
extern void* DAT_1465a34c0;

void FUN_14265ddd0(void* apArg1);

void FUN_14265d820(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_14265ddd0(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_14265d820

// @f4 0x14265d850
namespace f4m_14265d850 {
extern void* (*DAT_1465a34b8)(size_t);
struct UniqueHandle {
 void* pointer; void(*destroy)(void*);
 UniqueHandle(UniqueHandle& other):pointer(other.pointer),destroy(other.destroy) { other.pointer=0; other.destroy=0; }
 ~UniqueHandle(){if(destroy) destroy(pointer);}
};
class _FUN_14265db80 { public: _FUN_14265db80(UniqueHandle); };
_FUN_14265db80* FUN_14265d850(UniqueHandle& parameter) { return new(DAT_1465a34b8(0x130)) _FUN_14265db80(parameter); }
}   // namespace f4m_14265d850

// @f4 0x14265d8d0
namespace f4m_14265d8d0 {
struct MovePair_14265d8d0 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_14265d8d0& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_14265d8d0 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_14265d8d0 pair;

    void FUN_14265d8d0(MovePair_14265d8d0* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_14265d8d0::FUN_14265d8d0(MovePair_14265d8d0* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_14265d8d0

// @f4 0x14265d920
namespace f4m_14265d920 {
namespace bnet {

class BaseTarget_14265d920 {};
class DerivedSource_14265d920 : public BaseTarget_14265d920 {};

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
bnet::UniquePtr<bnet::BaseTarget_14265d920> FUN_14265d920(
    bnet::UniquePtr<bnet::DerivedSource_14265d920>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14265d920*))
{
    bnet::UniquePtr<bnet::DerivedSource_14265d920> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14265d920>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14265d920>(static_cast<bnet::BaseTarget_14265d920*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14265d920

// @f4 0x14265d950
namespace f4m_14265d950 {
extern const char DAT_1425fbb30[];
void FUN_14265d920(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_14265d950(void* self, void* input, const void*, uintptr_t key)
{
    FUN_14265d920(self, input, DAT_1425fbb30, key, 0);
    return self;
}
}   // namespace f4m_14265d950

// @f4 0x14265d9c0
namespace f4m_14265d9c0 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_14265d9c0;
void FUN_14260e0f0(SmallVec_14265d9c0* self, size_t cap);
void FUN_142610640(SmallVec_14265d9c0* self, const char* const* val);

struct SmallVec_14265d9c0 {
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

struct CbSlot_14265d9c0 {
    uint8_t unk00[0x18];
    ~CbSlot_14265d9c0();
};

struct CbBase_14265d9c0 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_14265d9c0 Clone() const;
};

struct Member215d8_14265d9c0;
void FUN_142674c80(Member215d8_14265d9c0* self);
struct Member215d8_14265d9c0 {
    uint8_t unk00[0x1070];
    Member215d8_14265d9c0() { FUN_142674c80(this); }
    ~Member215d8_14265d9c0();
};

struct HttpRequestBase_14265d9c0;
void FUN_14267e320(HttpRequestBase_14265d9c0* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_14265d9c0 {
    virtual ~HttpRequestBase_14265d9c0();
    uint8_t unk08[0x1158];
    SmallVec_14265d9c0 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_14265d9c0(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14265e020 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class TwitchAccountInfoResult;
template <class Cb>
class HttpRequest : public HttpRequestBase_14265d9c0 {
public:
    Member215d8_14265d9c0 m_215d8;
    CbSlot_14265d9c0 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14265d9c0& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::TwitchAccountInfoResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14265d9c0& cb, bool a7)
    : HttpRequestBase_14265d9c0(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14265e020*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_14265d9c0

// @f4 0x14265db00
namespace f4m_14265db00 {
// src: RTTI (??_7TwitchAccountInfoRequest@bnet@@6B@; an HttpRequest<Callback<UniquePtr<TwitchAccountInfoResult>,
// HttpResponseInfo>> over BaseHttpRequest). Hands the "/accounts/me" path to the HttpRequest base (request kind 1),
// then fills the request.

struct CbBase_14265d9c0;

namespace bnet
{
    class TwitchAccountInfoResult;
    class HttpResponseInfo;
    template <class T> class UniquePtr;
    template <class TResult, class TInfo> class Callback;

    class BaseHttpRequest;
    void FUN_14267e850(BaseHttpRequest* apThis);
    void FUN_14267e8f0(BaseHttpRequest* apThis);
    void FUN_14267ebd0(BaseHttpRequest* apThis, const char* apAccessToken);

    // "/accounts/me"
    extern const char* DAT_1438ba078;

    class __declspec(novtable) BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
    };

    template <class TCallback>
    class __declspec(novtable) HttpRequest : public BaseHttpRequest
    {
    public:
        HttpRequest(unsigned int auiKind, const void* apSession, const void* apPath, unsigned int auiFlags,
            const CbBase_14265d9c0& akCallback, bool abFlag);
    };

    class TwitchAccountInfoRequest : public HttpRequest<Callback<UniquePtr<TwitchAccountInfoResult>, HttpResponseInfo> >
    {
    public:
        TwitchAccountInfoRequest(const void* apSession, const char* apAccessToken, const CbBase_14265d9c0& akCallback);
        virtual ~TwitchAccountInfoRequest();
    };

    TwitchAccountInfoRequest::TwitchAccountInfoRequest(const void* apSession, const char* apAccessToken,
        const CbBase_14265d9c0& akCallback) :
        HttpRequest<Callback<UniquePtr<TwitchAccountInfoResult>, HttpResponseInfo> >(1, apSession, DAT_1438ba078, 0, akCallback, false)
    {
        FUN_14267e850(this);
        FUN_14267e8f0(this);
        FUN_14267ebd0(this, apAccessToken);
    }
}
}   // namespace f4m_14265db00

// @f4 0x14265db80
namespace f4m_14265db80 {
namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator;

namespace _detail
{
// src: The three pointers describe the dynamically allocated string range.
template <class Char>
struct StringAllocation
{
    StringAllocation() : begin(nullptr), end(nullptr), allocationEnd(nullptr) {}
    ~StringAllocation();

    bool hasStorage() const
    {
        return allocationEnd - begin != 0;
    }

    Char* begin;
    Char* end;
    Char* allocationEnd;
};

// src: FixedString Append symbols and the inline storage layout.
template <class Char, size_t Capacity, bool AllowOverflow, bool NullTerminated, class Allocator>
class FixedString
{
public:
    FixedString(const Char* text)
        : allocation(), inlineLength(0)
    {
        inlineBuffer[0] = Char();
        allocation.end = allocation.begin;
        Append(text);
    }

    ~FixedString();

    const Char* c_str() const
    {
        if (AllowOverflow && allocation.hasStorage())
            return allocation.begin;
        return inlineBuffer;
    }

private:
    void Append(const Char* text);

    StringAllocation<Char> allocation;
    size_t inlineLength;
    Char inlineBuffer[Capacity];
};

typedef FixedString<char, 40, true, true, StdAllocator<char> > AccountId;
}
}

void FUN_1425ab7e0(_impl::_detail::AccountId* string, const char* text);

template <class T>
class UniquePtr
{
public:
    ~UniquePtr()
    {
        if (deleter)
            deleter(pointer);
        pointer = nullptr;
    }

    T* operator->() const { return pointer; }

private:
    T* pointer;
    void (*deleter)(T*);
};

namespace _impl
{
namespace _detail
{
template <>
inline void AccountId::Append(const char* text)
{
    FUN_1425ab7e0(this, text);
}
}
}

// src: TwitchAccountInfoResult appears in the associated response callback type.
class TwitchAccountInfoResult
{
    typedef _impl::_detail::FixedString<char, 64, true, true, _impl::StdAllocator<char> > AccountName;
    typedef _impl::_detail::FixedString<char, 96, true, true, _impl::StdAllocator<char> > AccountText;

public:
    TwitchAccountInfoResult(UniquePtr<TwitchAccountInfoResult> result);

private:
    _impl::_detail::AccountId accountId;
    AccountName accountName;
    AccountText accountText;
    bool linked;
};

TwitchAccountInfoResult::TwitchAccountInfoResult(UniquePtr<TwitchAccountInfoResult> result)
    : accountId(result->accountId.c_str()),
      accountName(result->accountName.c_str()),
      accountText(result->accountText.c_str()),
      linked(result->linked)
{
}
}
}   // namespace f4m_14265db80

// @f4 0x14265dc90
namespace f4m_14265dc90 {
extern "C" {
    extern void* DAT_14305c898;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14265dc90 {
    ~Member_14265dc90() {
        FUN_14260c2a0(this);
    }
};

struct Base_14265dc90 {
    void* vftable;
    ~Base_14265dc90() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14265dc90 : public Base_14265dc90 {
    char unk08[0x215d0];
    Member_14265dc90 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14265dc90();
};

// src: PDB 1.10.155
HttpRequest_14265dc90::~HttpRequest_14265dc90() {
    vftable = &DAT_14305c898;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14265dc90

// @f4 0x14265dcf0
namespace f4m_14265dcf0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14265dcf0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14265dcf0

// @f4 0x14265dd30
namespace f4m_14265dd30 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14265dd30(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14265dd30

// @f4 0x14265dd70
namespace f4m_14265dd70 {
extern "C" {
    extern void* DAT_14305c898;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14265dd70 {
    ~Member_14265dd70() {
        FUN_14260c2a0(this);
    }
};

struct Base_14265dd70 {
    void* vftable;
    ~Base_14265dd70() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14265dd70 : public Base_14265dd70 {
    char unk08[0x215d0];
    Member_14265dd70 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14265dd70();
};

// src: PDB 1.10.155
HttpRequest_14265dd70::~HttpRequest_14265dd70() {
    vftable = &DAT_14305c898;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14265dd70

// @f4 0x14265ddd0
namespace f4m_14265ddd0 {
// Deallocation hook the network allocator calls for its dynamic buffers.
extern void (__cdecl *DAT_1465a34c0)(void* pBuffer);

struct DynamicBuffer
{
    char* m_pData;
    char* m_pEnd;
    char* m_pCapacityEnd;
};

// Fixed-size string with a heap overflow buffer.
template <int N>
struct FixedString
{
    DynamicBuffer m_dynamicBuffer;
    __int64 m_length;
    char m_buffer[N];

    ~FixedString()
    {
        if (m_dynamicBuffer.m_pData != nullptr) {
            DAT_1465a34c0(m_dynamicBuffer.m_pData);
            m_dynamicBuffer.m_pData = nullptr;
            m_dynamicBuffer.m_pEnd = nullptr;
            m_dynamicBuffer.m_pCapacityEnd = nullptr;
        }
    }
};

struct TwitchAccountInfoResult // src: PDB 1.10.155
{
    FixedString<40> m_userId;
    FixedString<64> m_userName;
    FixedString<96> m_userEmail;
    bool m_dataValid;
};

// bnet::TwitchAccountInfoResult::~TwitchAccountInfoResult  // src: PDB 1.10.155
void FUN_14265ddd0(TwitchAccountInfoResult* self)
{
    self->m_userEmail.~FixedString<96>();
    self->m_userName.~FixedString<64>();
    self->m_userId.~FixedString<40>();
}
}   // namespace f4m_14265ddd0

// @f4 0x14265de50
namespace f4m_14265de50 {
struct Resource;
typedef void (*ResourceRelease)(Resource* resource);

struct ResourceOwner
{
    Resource* resource;
    ResourceRelease release;

    ResourceOwner& FUN_14265de50(ResourceOwner&& source);
};

ResourceOwner& ResourceOwner::FUN_14265de50(ResourceOwner&& source)
{
    ResourceRelease oldRelease = release;
    release = source.release;
    Resource* incoming = source.resource;
    source.release = oldRelease;

    Resource* previous = resource;
    resource = incoming;
    ResourceRelease cleanup = source.release;
    source.resource = previous;
    if (cleanup)
        cleanup(previous);
    source.resource = 0;
    return *this;
}
}   // namespace f4m_14265de50

// @f4 0x14265def0
namespace f4m_14265def0 {
extern "C" {
    extern void* DAT_14305c898;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14265def0 {
    ~Member_14265def0() {
        FUN_14260c2a0(this);
    }
};

struct Base_14265def0 {
    void* vftable;
    ~Base_14265def0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14265def0 : public Base_14265def0 {
    char unk08[0x215d0];
    Member_14265def0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14265def0() {
        vftable = &DAT_14305c898;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14265def0(HttpRequest_14265def0* p, unsigned int flags) {
    p->~HttpRequest_14265def0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14265def0

// @f4 0x14265df70
namespace f4m_14265df70 {
extern "C" {
    extern void* DAT_14305c898;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14265df70 {
    ~Member_14265df70() {
        FUN_14260c2a0(this);
    }
};

struct Base_14265df70 {
    void* vftable;
    ~Base_14265df70() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14265df70 : public Base_14265df70 {
    char unk08[0x215d0];
    Member_14265df70 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14265df70() {
        vftable = &DAT_14305c898;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14265df70(HttpRequest_14265df70* p, unsigned int flags) {
    p->~HttpRequest_14265df70();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14265df70

// @f4 0x14265dff0
namespace f4m_14265dff0 {
void FUN_14265ddd0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14265dff0(void* apArg1, int apArg2)
{
    FUN_14265ddd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14265dff0
