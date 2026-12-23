// src/f4staging/f4blk_1425f0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>

// @f4 0x1425fd260
namespace f4m_1425fd260 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1425fd860(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1425fd260(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1425fd860);
}
}   // namespace f4m_1425fd260

// @f4 0x1425fd290
namespace f4m_1425fd290 {
extern const void* const DAT_14303b2f8[];
extern const void* const DAT_14304e348[];

struct CallbackState {
    const void* const* dispatch;
    void* callbackData;
    uint8_t callbackFlags;

    CallbackState(const CallbackState& source)
        : dispatch(DAT_14303b2f8), callbackData(source.callbackData),
          callbackFlags(source.callbackFlags)
    {
    }
};

struct ResponseString {
    size_t length;
    char buffer[512];

    ResponseString() : length(0) { buffer[0] = '\0'; }
};

struct HttpResponseCallback;

extern void* (*DAT_1465a34b8)(size_t size, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag, unsigned int flags);

struct HttpResponseCallback : CallbackState {
    void* responseBuffer;
    int64_t expectedLength;
    void* responseHeaders;
    ResponseString responseText;
    void* completionContext;
    ResponseString requestUrl;
    void* completion;

    HttpResponseCallback(const HttpResponseCallback& source)
        : CallbackState(source), responseBuffer(0), expectedLength(-1)
    {
        dispatch = DAT_14304e348;
        completion = source.completion;
    }

    static void* operator new(size_t size, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag)
    {
        return DAT_1465a34b8(size, source, allocatorContext, allocationTag, 0);
    }

    static void operator delete(void* memory, const HttpResponseCallback* source,
                                void* allocatorContext, void* allocationTag);
};

struct ResponseHandler;

void FUN_1425fd260(ResponseHandler* handler, HttpResponseCallback* callback);

ResponseHandler* FUN_1425fd290(ResponseHandler* handler, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag)
{
    HttpResponseCallback* callback =
        new (source, allocatorContext, allocationTag) HttpResponseCallback(*source);
    FUN_1425fd260(handler, callback);
    return handler;
}
}   // namespace f4m_1425fd290

// @f4 0x1425fd340
namespace f4m_1425fd340 {
namespace bnet_std {
struct void_t {};
}

namespace bnet {
class HttpResponseInfo {};

struct FixedBuffer512 {
    FixedBuffer512() : length(0) {
        buf[0] = 0;
    }
    uint64_t length;
    char buf[0x200];
};

struct CallbackHeader {
    CallbackHeader(const CallbackHeader& other)
        : f08(other.f08), f10(other.f10), f18(other.f18) {}

    uint64_t f08;
    uint8_t f10;
    uint8_t pad11[7];
    uint64_t f18;
};

struct InitMinusOne {
    InitMinusOne() : value(-1) {}
    int64_t value;
};

template <class T, class U>
class Callback {
public:
    virtual ~Callback() {}

    CallbackHeader header;
    InitMinusOne f20;
    uint64_t pad28;
    FixedBuffer512 f30;
    uint64_t pad238;
    FixedBuffer512 f240;

    Callback(const Callback& other)
        : header(other.header) {}
};
}

extern "C" {
extern void* (*DAT_1465a34b8)(size_t);
extern void* DAT_14304e348[];
void FUN_1425fd260(void* outHandle, void* cb);
}

struct HttpResponseCallback : public bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> {
    uint64_t f448;

    HttpResponseCallback(const HttpResponseCallback& other)
        : bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>(other) {
        *reinterpret_cast<void***>(this) = DAT_14304e348;
        f448 = other.f448;
    }

    static void* operator new(size_t size) {
        return DAT_1465a34b8(size);
    }
};

struct CallbackHandle {
    ~CallbackHandle();
    uint64_t ptr;
    uint64_t ctrl;
};

// src: reasoned name 0x1425fd340
CallbackHandle CloneHttpResponseCallback(const HttpResponseCallback* src) {
    HttpResponseCallback* copy = new HttpResponseCallback(*src);
    CallbackHandle out;
    FUN_1425fd260(&out, copy);
    return out;
}
}   // namespace f4m_1425fd340

// @f4 0x1425fd3f0
namespace f4m_1425fd3f0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1425fd890(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1425fd3f0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1425fd890);
}
}   // namespace f4m_1425fd3f0

// @f4 0x1425fd420
namespace f4m_1425fd420 {
extern const void* const DAT_14303b2f8[];
extern const void* const DAT_14304e380[];

struct CallbackState {
    const void* const* dispatch;
    void* callbackData;
    uint8_t callbackFlags;

    CallbackState(const CallbackState& source)
        : dispatch(DAT_14303b2f8), callbackData(source.callbackData),
          callbackFlags(source.callbackFlags)
    {
    }
};

struct ResponseString {
    size_t length;
    char buffer[512];

    ResponseString() : length(0) { buffer[0] = '\0'; }
};

struct HttpResponseCallback;

extern void* (*DAT_1465a34b8)(size_t size, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag, unsigned int flags);

struct HttpResponseCallback : CallbackState {
    void* responseBuffer;
    int64_t expectedLength;
    void* responseHeaders;
    ResponseString responseText;
    void* completionContext;
    ResponseString requestUrl;
    void* completion;

    HttpResponseCallback(const HttpResponseCallback& source)
        : CallbackState(source), responseBuffer(0), expectedLength(-1)
    {
        dispatch = DAT_14304e380;
        completion = source.completion;
    }

    static void* operator new(size_t size, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag)
    {
        return DAT_1465a34b8(size, source, allocatorContext, allocationTag, 0);
    }

    static void operator delete(void* memory, const HttpResponseCallback* source,
                                void* allocatorContext, void* allocationTag);
};

struct ResponseHandler;

void FUN_1425fd3f0(ResponseHandler* handler, HttpResponseCallback* callback);

ResponseHandler* FUN_1425fd420(ResponseHandler* handler, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag)
{
    HttpResponseCallback* callback =
        new (source, allocatorContext, allocationTag) HttpResponseCallback(*source);
    FUN_1425fd3f0(handler, callback);
    return handler;
}
}   // namespace f4m_1425fd420

// @f4 0x1425fd4d0
namespace f4m_1425fd4d0 {
// bnet::CallbackFactory::Create<CallbackWrapper<Callback<void_t, HttpResponseInfo>, lambda>, const CallbackWrapper&>:
// heap-copies a callback wrapper (vtables from the RTTI names in the exe) and hands it to UniquePtrFactory::Create.
// The lambda type cannot be named, so the instance is written as a plain function.

extern void* (*DAT_1465a34b8)(unsigned __int64 size);   // allocator
extern const void* const DAT_14303b2f8[];               // ??_7?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@6B@
extern const void* const DAT_14304e380[];               // ??_7?$CallbackWrapper@...<lambda_934f5db8ee421f65975536d028146cb7>@@@bnet@@6B@

namespace bnet_std
{
    struct void_t
    {
        __int64 m_value;
    };
}

namespace bnet
{

    class HttpResponseInfo
    {
    public:
        HttpResponseInfo()
        {
            m_statusCode = -1;
            m_headersLength = 0;
            m_headers[0] = 0;
            m_bodyLength = 0;
            m_body[0] = 0;
        }

        __int64 m_statusCode;               // 000
        __int64 m_contentLength;            // 008
        unsigned __int64 m_headersLength;   // 010
        char m_headers[0x208];              // 018
        unsigned __int64 m_bodyLength;      // 220
        char m_body[0x200];                 // 228
    };

    template <class T>
    class UniquePtr
    {
    public:
        ~UniquePtr()
        {
            if (m_ptr)
                m_deleter(m_ptr);
        }

        T* m_ptr;
        void (*m_deleter)(T*);
    };

    struct VoidHttpCallback
    {
        VoidHttpCallback(const VoidHttpCallback& other)
            : m_vtable(DAT_14303b2f8), m_context(other.m_context), m_dataSet(other.m_dataSet), m_result(other.m_result)
        {
        }

        const void* const* m_vtable;        // 000
        void* m_context;                    // 008
        bool m_dataSet;                     // 010
        bnet_std::void_t m_result;          // 018
        HttpResponseInfo m_info;            // 020
    };

    struct HttpResponseLambda
    {
        void* m_capture;
    };

    struct VoidHttpCallbackWrapper : public VoidHttpCallback
    {
        VoidHttpCallbackWrapper(const VoidHttpCallbackWrapper& other) : VoidHttpCallback(other)
        {
            m_vtable = DAT_14304e380;
            m_lambda = other.m_lambda;
        }

        HttpResponseLambda m_lambda;        // 448
    };

    UniquePtr<VoidHttpCallbackWrapper> FUN_1425fd3f0(VoidHttpCallbackWrapper* ptr);   // _impl::UniquePtrFactory::Create<T>

    UniquePtr<VoidHttpCallbackWrapper> FUN_1425fd4d0(const VoidHttpCallbackWrapper& arg1)
    {
        return FUN_1425fd3f0(new (DAT_1465a34b8(sizeof(VoidHttpCallbackWrapper))) VoidHttpCallbackWrapper(arg1));
    }
}
}   // namespace f4m_1425fd4d0

// @f4 0x1425fd580
namespace f4m_1425fd580 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1425fd8c0(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1425fd580(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1425fd8c0);
}
}   // namespace f4m_1425fd580

// @f4 0x1425fd5b0
namespace f4m_1425fd5b0 {
// bnet::CallbackWrapper<Callback<SessionAuthResult, HttpResponseInfo>, lambda> (vtable names from RTTI), as far as used here.
struct CallbackWrapper_1425fd5b0
{
	void* m_vtable;
};

typedef void* (*AllocateHook_1425fd5b0)(unsigned long long a_size);
extern AllocateHook_1425fd5b0 DAT_1465a34b8;

typedef std::unique_ptr<CallbackWrapper_1425fd5b0, void (*)(CallbackWrapper_1425fd5b0*)> CallbackPtr_1425fd5b0;

CallbackWrapper_1425fd5b0* FUN_1425fe470(void* a_memory, const CallbackWrapper_1425fd5b0& a_other);
CallbackPtr_1425fd5b0 FUN_1425fd580(CallbackWrapper_1425fd5b0* a_wrapper);

// Copies the callback wrapper into a block from the allocation hook and hands it back owned by a unique_ptr
// whose deleter destroys it and frees the block.
CallbackPtr_1425fd5b0 FUN_1425fd5b0(const CallbackWrapper_1425fd5b0& a_other)
{
	void* memory = DAT_1465a34b8(0xe88);
	return FUN_1425fd580(memory ? FUN_1425fe470(memory, a_other) : 0);
}
}   // namespace f4m_1425fd5b0

// @f4 0x1425fd610
namespace f4m_1425fd610 {
// bnet::CallbackFactory::Create<CallbackWrapper<Callback<SessionAuthResult, HttpResponseInfo>, lambda>,
// const CallbackWrapper&>: copies the wrapper into memory from the bnet allocator and hands it to a UniquePtr.
// The lambda's type cannot be named in C++, so the copy is spelled out and the wrapper's vtable is data.

namespace bnet
{
	extern void* (*DAT_1465a34b8)(unsigned __int64 size);   // bnet allocator
	extern const void* const DAT_14304e310;                  // vtable of CallbackWrapper<Callback<SessionAuthResult, HttpResponseInfo>, lambda>

	// src: RTTI (bnet::SessionAuthResult)
	class SessionAuthResult
	{
	public:
		char m_data[0xa28];
	};

	// src: RTTI (bnet::HttpResponseInfo)
	class HttpResponseInfo
	{
	public:
		__int64 m_statusCode;
		__int64 m_contentLength;
		__int64 m_bytesReceived;
		unsigned __int64 m_headersLength;
		char m_headers[0x208];
		unsigned __int64 m_bodyLength;
		char m_body[0x200];
	};

	template <class T>
	class UniquePtr
	{
	public:
		~UniquePtr()
		{
			if (m_ptr)
				m_deleter(m_ptr);
		}

		T* m_ptr;
		void (*m_deleter)(T*);
	};

	// src: RTTI (bnet::Callback<SessionAuthResult, HttpResponseInfo>)
	class SessionAuthCallback
	{
	public:
		const void* m_vftable;        // 000
		void* m_context;              // 008
		bool m_dataSet;               // 010
		SessionAuthResult m_result;   // 018
		HttpResponseInfo m_info;      // A40
	};

	class SessionAuthCallbackWrapper;
	void FUN_1425fdff0(SessionAuthCallbackWrapper* self, const SessionAuthCallbackWrapper* other);   // Callback copy constructor
	UniquePtr<SessionAuthCallbackWrapper> FUN_1425fd580(SessionAuthCallbackWrapper* ptr);           // _impl::UniquePtrFactory::Create

	// src: RTTI (bnet::CallbackWrapper<Callback<SessionAuthResult, HttpResponseInfo>, lambda>)
	class SessionAuthCallbackWrapper : public SessionAuthCallback
	{
	public:
		SessionAuthCallbackWrapper(const SessionAuthCallbackWrapper& other)
		{
			FUN_1425fdff0(this, &other);
			m_vftable = &DAT_14304e310;
			m_owner = other.m_owner;
			m_listener = other.m_listener;
			m_function = other.m_function;
		}

		// the lambda's captures
		void* m_owner;      // E70
		void* m_listener;   // E78
		void* m_function;   // E80
	};

	UniquePtr<SessionAuthCallbackWrapper> FUN_1425fd610(const SessionAuthCallbackWrapper& arg1)
	{
		return FUN_1425fd580(new (DAT_1465a34b8(sizeof(SessionAuthCallbackWrapper))) SessionAuthCallbackWrapper(arg1));
	}
}
}   // namespace f4m_1425fd610

// @f4 0x1425fd770
namespace f4m_1425fd770 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425fd770(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425fd770

// @f4 0x1425fd7a0
namespace f4m_1425fd7a0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425fd7a0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425fd7a0

// @f4 0x1425fd7d0
namespace f4m_1425fd7d0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425fd7d0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425fd7d0

// @f4 0x1425fd800
namespace f4m_1425fd800 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425fd800(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425fd800

// @f4 0x1425fd830
namespace f4m_1425fd830 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425fd830(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425fd830

// @f4 0x1425fd860
namespace f4m_1425fd860 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425fd860(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425fd860

// @f4 0x1425fd890
namespace f4m_1425fd890 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425fd890(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425fd890

// @f4 0x1425fd8c0
namespace f4m_1425fd8c0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425fd8c0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425fd8c0

// @f4 0x1425fd8f0
namespace f4m_1425fd8f0 {
// Virtual table of the callback wrapper below (bnet::CallbackWrapper<...>::vftable).
extern "C" const void* DAT_14304e348[];

typedef volatile int64_t vint64;
typedef volatile uint8_t vuint8;

struct VolLocal { volatile uint32_t count; char rest[8]; };

// bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, ...>
// src: PDB 1.10.155
struct CallbackObject {
    const void* vtable;   // +0x000
    int64_t operationId;  // +0x008
    bool dataSet;         // +0x010
    char pad11[7];
    vint64 field18;       // +0x018
    vint64 field20;       // +0x020
    vint64 pad28;
    vint64 field30;       // +0x030
    vuint8 field38;       // +0x038
    char pad39[0x207];
    vint64 field240;      // +0x240
    vuint8 field248;      // +0x248
    char pad249[0x1ff];
    int64_t field448;     // +0x448
};

// bnet::MakeCallback<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >  // src: PDB 1.10.155
CallbackObject* FUN_1425fd8f0(CallbackObject* self, const int64_t* source) {
    VolLocal vl;
    self->operationId = -1;
    memset(&self->dataSet, 0, 1);
    self->field18 = 0;
    self->field20 = -1;
    self->field30 = 0;
    self->field38 = 0;
    self->field240 = 0;
    self->field248 = 0;
    vl.count = 0;
    self->vtable = DAT_14304e348;
    self->field448 = *source;
    return self;
}
}   // namespace f4m_1425fd8f0

// @f4 0x1425fd940
namespace f4m_1425fd940 {
// Virtual table of the callback wrapper below (bnet::CallbackWrapper<...>::vftable).
extern "C" const void* DAT_14304e380[];

typedef volatile int64_t vint64;
typedef volatile uint8_t vuint8;

struct VolLocal { volatile uint32_t count; char rest[8]; };

// bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, ...>
// src: PDB 1.10.155
struct CallbackObject {
    const void* vtable;   // +0x000
    int64_t operationId;  // +0x008
    bool dataSet;         // +0x010
    char pad11[7];
    vint64 field18;       // +0x018
    vint64 field20;       // +0x020
    vint64 pad28;
    vint64 field30;       // +0x030
    vuint8 field38;       // +0x038
    char pad39[0x207];
    vint64 field240;      // +0x240
    vuint8 field248;      // +0x248
    char pad249[0x1ff];
    int64_t field448;     // +0x448
};

// bnet::MakeCallback<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >  // src: PDB 1.10.155
CallbackObject* FUN_1425fd940(CallbackObject* self, const int64_t* source) {
    VolLocal vl;
    self->operationId = -1;
    memset(&self->dataSet, 0, 1);
    self->field18 = 0;
    self->field20 = -1;
    self->field30 = 0;
    self->field38 = 0;
    self->field240 = 0;
    self->field248 = 0;
    vl.count = 0;
    self->vtable = DAT_14304e380;
    self->field448 = *source;
    return self;
}
}   // namespace f4m_1425fd940

// @f4 0x1425fd990
namespace f4m_1425fd990 {
void FUN_1425fe3d0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 FUN_1425fd990(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_1425fe3d0(auiArg0, auiArg1, auiArg2, auiArg3, 0);
	return auiArg0;
}
}   // namespace f4m_1425fd990

// @f4 0x1425fd9b0
namespace f4m_1425fd9b0 {
// The SDK's allocation hook.  src: reasoned name
extern void* (*DAT_1465a34b8)(size_t size);

// The lambda-bound callback's vtable.  src: RTTI bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, lambda>
extern void* DAT_14304e348[];

namespace bnet_std {
// src: RTTI
struct void_t {};
}

namespace bnet {

// A string in a fixed buffer.  src: reasoned name
struct ResponseText {
    char unknown000[8];
    size_t length;
    char text[0x200];

    ResponseText() : length(0) { text[0] = 0; }
};

// What a web request answered.  src: RTTI
class HttpResponseInfo {
public:
    HttpResponseInfo() : status(-1) {}

    int64_t status;
    ResponseText body;
    ResponseText headers;
};

// A pending web request's callback.  src: RTTI
template <class R, class I>
class Callback {
public:
    Callback(const Callback& other) : context(other.context), active(other.active), request(0) {}
    virtual ~Callback();

    uint64_t context;
    bool active;
    uint64_t request;
    I info;
};

}

typedef bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> ResponseCallback;

// The callback bound to a lambda (the lambda's capture follows the callback).  src: RTTI bnet::CallbackWrapper
struct CallbackWrapper {
    ResponseCallback callback;
    void* lambda;

    CallbackWrapper(const CallbackWrapper& other) : callback(other.callback)
    {
        *(void***)this = DAT_14304e348;
        lambda = other.lambda;
    }

    CallbackWrapper* FUN_1425fd9b0() const;
};

// Makes a heap copy of the callback.
CallbackWrapper* CallbackWrapper::FUN_1425fd9b0() const
{
    return new (DAT_1465a34b8(sizeof(CallbackWrapper))) CallbackWrapper(*this);
}
}   // namespace f4m_1425fd9b0

// @f4 0x1425fda30
namespace f4m_1425fda30 {
// The SDK's allocation hook.  src: reasoned name
extern void* (*DAT_1465a34b8)(size_t size);

// The lambda-bound callback's vtable.  src: RTTI bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, lambda>
extern void* DAT_14304e348[];

namespace bnet_std {
// src: RTTI
struct void_t {};
}

namespace bnet {

// A string in a fixed buffer.  src: reasoned name
struct ResponseText {
    char unknown000[8];
    size_t length;
    char text[0x200];

    ResponseText() : length(0) { text[0] = 0; }
};

// What a web request answered.  src: RTTI
class HttpResponseInfo {
public:
    HttpResponseInfo() : status(-1) {}

    int64_t status;
    ResponseText body;
    ResponseText headers;
};

// A pending web request's callback.  src: RTTI
template <class R, class I>
class Callback {
public:
    Callback(const Callback& other) : context(other.context), active(other.active), request(other.request) {}
    virtual ~Callback();

    uint64_t context;
    bool active;
    uint64_t request;
    I info;
};

}

typedef bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> ResponseCallback;

// The callback bound to a lambda (the lambda's capture follows the callback).  src: RTTI bnet::CallbackWrapper
struct CallbackWrapper {
    ResponseCallback callback;
    void* lambda;

    CallbackWrapper(const CallbackWrapper& other) : callback(other.callback)
    {
        *(void***)this = DAT_14304e348;
        lambda = other.lambda;
    }

    CallbackWrapper* FUN_1425fda30() const;
};

// Makes a heap copy of the callback.
CallbackWrapper* CallbackWrapper::FUN_1425fda30() const
{
    return new (DAT_1465a34b8(sizeof(CallbackWrapper))) CallbackWrapper(*this);
}
}   // namespace f4m_1425fda30

// @f4 0x1425fdac0
namespace f4m_1425fdac0 {
// The SDK's allocation hook.  src: reasoned name
extern void* (*DAT_1465a34b8)(size_t size);

// The lambda-bound callback's vtable.  src: RTTI bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, lambda>
extern void* DAT_14304e380[];

namespace bnet_std {
// src: RTTI
struct void_t {};
}

namespace bnet {

// A string in a fixed buffer.  src: reasoned name
struct ResponseText {
    char unknown000[8];
    size_t length;
    char text[0x200];

    ResponseText() : length(0) { text[0] = 0; }
};

// What a web request answered.  src: RTTI
class HttpResponseInfo {
public:
    HttpResponseInfo() : status(-1) {}

    int64_t status;
    ResponseText body;
    ResponseText headers;
};

// A pending web request's callback.  src: RTTI
template <class R, class I>
class Callback {
public:
    Callback(const Callback& other) : context(other.context), active(other.active), request(0) {}
    virtual ~Callback();

    uint64_t context;
    bool active;
    uint64_t request;
    I info;
};

}

typedef bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> ResponseCallback;

// The callback bound to a lambda (the lambda's capture follows the callback).  src: RTTI bnet::CallbackWrapper
struct CallbackWrapper {
    ResponseCallback callback;
    void* lambda;

    CallbackWrapper(const CallbackWrapper& other) : callback(other.callback)
    {
        *(void***)this = DAT_14304e380;
        lambda = other.lambda;
    }

    CallbackWrapper* FUN_1425fdac0() const;
};

// Makes a heap copy of the callback.
CallbackWrapper* CallbackWrapper::FUN_1425fdac0() const
{
    return new (DAT_1465a34b8(sizeof(CallbackWrapper))) CallbackWrapper(*this);
}
}   // namespace f4m_1425fdac0

// @f4 0x1425fdb40
namespace f4m_1425fdb40 {
// The SDK's allocation hook.  src: reasoned name
extern void* (*DAT_1465a34b8)(size_t size);

// The lambda-bound callback's vtable.  src: RTTI bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, lambda>
extern void* DAT_14304e380[];

namespace bnet_std {
// src: RTTI
struct void_t {};
}

namespace bnet {

// A string in a fixed buffer.  src: reasoned name
struct ResponseText {
    char unknown000[8];
    size_t length;
    char text[0x200];

    ResponseText() : length(0) { text[0] = 0; }
};

// What a web request answered.  src: RTTI
class HttpResponseInfo {
public:
    HttpResponseInfo() : status(-1) {}

    int64_t status;
    ResponseText body;
    ResponseText headers;
};

// A pending web request's callback.  src: RTTI
template <class R, class I>
class Callback {
public:
    Callback(const Callback& other) : context(other.context), active(other.active), request(other.request) {}
    virtual ~Callback();

    uint64_t context;
    bool active;
    uint64_t request;
    I info;
};

}

typedef bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> ResponseCallback;

// The callback bound to a lambda (the lambda's capture follows the callback).  src: RTTI bnet::CallbackWrapper
struct CallbackWrapper {
    ResponseCallback callback;
    void* lambda;

    CallbackWrapper(const CallbackWrapper& other) : callback(other.callback)
    {
        *(void***)this = DAT_14304e380;
        lambda = other.lambda;
    }

    CallbackWrapper* FUN_1425fdb40() const;
};

// Makes a heap copy of the callback.
CallbackWrapper* CallbackWrapper::FUN_1425fdb40() const
{
    return new (DAT_1465a34b8(sizeof(CallbackWrapper))) CallbackWrapper(*this);
}
}   // namespace f4m_1425fdb40

// @f4 0x1425fdbd0
namespace f4m_1425fdbd0 {
extern void* (*DAT_1465a34b8)(uint32_t);

void FUN_1425fe470(void* buffer, void* object);

void FUN_1425fdbd0(void* object)
{
    void* buffer = DAT_1465a34b8(0xe88);
    if (buffer != NULL)
        FUN_1425fe470(buffer, object);
}
}   // namespace f4m_1425fdbd0

// @f4 0x1425fdc00
namespace f4m_1425fdc00 {
// bnet callback factory instance for CallbackWrapper<Callback<SessionAuthResult, HttpResponseInfo>, lambda>: heap-copies
// the wrapper. The lambda type cannot be named, so the instance is written as a plain function.

extern void* (*DAT_1465a34b8)(unsigned __int64 size);   // bnet allocation hook
extern const void* const DAT_14304e310[];               // ??_7?$CallbackWrapper@...<lambda_2a3d09749ab1a7a2d04ec09309520633>@@@bnet@@6B@

namespace bnet
{
    // Callback<SessionAuthResult, HttpResponseInfo>: vtable, context, result flag, result, response info.
    struct SessionAuthCallback
    {
        const void* const* m_vtable;        // 000
        void* m_context;                    // 008
        bool m_dataSet;                     // 010
        char m_payload[0xE70 - 0x18];       // 018
    };

    // Callback<SessionAuthResult, HttpResponseInfo> copy constructor
    SessionAuthCallback* FUN_1425fdff0(SessionAuthCallback* apThis, const SessionAuthCallback* apOther);

    // The captures of the lambda.
    struct SessionAuthLambda
    {
        void* m_capture0;
        void* m_capture1;
        void* m_capture2;
    };

    struct SessionAuthCallbackWrapper : public SessionAuthCallback
    {
        SessionAuthCallbackWrapper(const SessionAuthCallbackWrapper& other)
        {
            FUN_1425fdff0(this, &other);
            m_vtable = DAT_14304e310;
            m_lambda = other.m_lambda;
        }

        SessionAuthLambda m_lambda;         // E70
    };

    SessionAuthCallbackWrapper* FUN_1425fdc00(const SessionAuthCallbackWrapper& arOther)
    {
        return new (DAT_1465a34b8(sizeof(SessionAuthCallbackWrapper))) SessionAuthCallbackWrapper(arOther);
    }
}
}   // namespace f4m_1425fdc00

// @f4 0x1425fdca0
namespace f4m_1425fdca0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x578];
    unsigned char m578; // +0x578
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0x7cf];
    void* m7f0; // +0x7f0
    void* m7f8; // +0x7f8
};

struct Object3
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0x7cf];
    void* m7f0; // +0x7f0
    void* m7f8; // +0x7f8
};

void FUN_1425ffab0(Object2*, void*, void*);

void FUN_1425fdca0(Object* apArg1, Object3* apArg2)
{
    Object2* sub = (Object2*)&apArg1->m578;
    sub->m18 = 0;
    (&sub->m20)[0] = 0;
    sub->m8 = sub->m0;
    void* value2 = apArg2->m0;
    if ((void*)apArg2->m10 == (void*)apArg2->m0)
    {
        value2 = &apArg2->m20;
    }
    FUN_1425ffab0(sub, value2, apArg2->m18);
    sub->m7f0 = apArg2->m7f0;
    sub->m7f8 = apArg2->m7f8;
}
}   // namespace f4m_1425fdca0

// @f4 0x1425fdd10
namespace f4m_1425fdd10 {
// src: inferred from the pointer and deleter layout, the rollback helper,
// and the PC_PDB_2019 UniquePtr::StaticCast family. Payload type unknown.

namespace OwnerTransfer_1425fdd10 {
struct Payload;
typedef void (*Deleter)(Payload*);

class Owner {
    Payload* m_ptr;
    Deleter m_deleter;
    Owner(const Owner&);
    Owner& operator=(const Owner&);
public:
    Owner() : m_ptr(nullptr), m_deleter(nullptr) {}
    Owner(Owner&& other) : m_ptr(other.Release()), m_deleter(other.m_deleter) {
        other.m_deleter = nullptr;
    }
    ~Owner() {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = nullptr;
    }
    Payload* Release() {
        Payload* p = m_ptr;
        m_ptr = nullptr;
        return p;
    }
    void Reset(Payload* p, Deleter d) {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = p;
        m_deleter = d;
    }
};
static_assert(sizeof(Owner) == 16, "ownership pair");
}
using namespace OwnerTransfer_1425fdd10;

Owner FUN_1425fdd10(Owner&& source, Deleter newDeleter) {
    Payload* object = source.Release();
    Owner result;
    result.Reset(object, newDeleter);
    return result;
}
}   // namespace f4m_1425fdd10

// @f4 0x1425fdd40
namespace f4m_1425fdd40 {
extern const char DAT_142587520[];
void FUN_1425fdd10(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_1425fdd40(void* self, void* input, const void*, uintptr_t key)
{
    FUN_1425fdd10(self, input, DAT_142587520, key, 0);
    return self;
}
}   // namespace f4m_1425fdd40

// @f4 0x1425fdd70
namespace f4m_1425fdd70 {
// src: inferred from the pointer and deleter layout, the rollback helper,
// and the PC_PDB_2019 UniquePtr::StaticCast family. Payload type unknown.

namespace OwnerTransfer_1425fdd70 {
struct Payload;
typedef void (*Deleter)(Payload*);

class Owner {
    Payload* m_ptr;
    Deleter m_deleter;
    Owner(const Owner&);
    Owner& operator=(const Owner&);
public:
    Owner() : m_ptr(nullptr), m_deleter(nullptr) {}
    Owner(Owner&& other) : m_ptr(other.Release()), m_deleter(other.m_deleter) {
        other.m_deleter = nullptr;
    }
    ~Owner() {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = nullptr;
    }
    Payload* Release() {
        Payload* p = m_ptr;
        m_ptr = nullptr;
        return p;
    }
    void Reset(Payload* p, Deleter d) {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = p;
        m_deleter = d;
    }
};
static_assert(sizeof(Owner) == 16, "ownership pair");
}
using namespace OwnerTransfer_1425fdd70;

Owner FUN_1425fdd70(Owner&& source, Deleter newDeleter) {
    Payload* object = source.Release();
    Owner result;
    result.Reset(object, newDeleter);
    return result;
}
}   // namespace f4m_1425fdd70

// @f4 0x1425fdda0
namespace f4m_1425fdda0 {
struct Request1425fdda0;
// The completion callback.
void FUN_142587520(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_1425fdd70(Request1425fdda0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1425fdda0 {
    Request1425fdda0* FUN_1425fdda0(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_142587520 as its callback.
Request1425fdda0* Request1425fdda0::FUN_1425fdda0(void* name, void* unused, void* context)
{
    FUN_1425fdd70(this, name, FUN_142587520, context, 0);
    return this;
}
}   // namespace f4m_1425fdda0

// @f4 0x1425fddd0
namespace f4m_1425fddd0 {
// src: reasoned bnet::UniquePtr::StaticCast twin (no PDB entry for this address)

namespace bnet {

class TargetObject;

template <class T>
struct UniquePtr {
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

    T* m_ptr;
    Deleter m_deleter;
};

} // namespace bnet

bnet::UniquePtr<bnet::TargetObject> FUN_1425fddd0(
    bnet::UniquePtr<bnet::TargetObject>&& ptr,
    void (*newDeleter)(bnet::TargetObject*))
{
    bnet::UniquePtr<bnet::TargetObject> tmp(ptr.Release(), newDeleter);
    bnet::UniquePtr<bnet::TargetObject> result;
    result.Swap(tmp);
    return result;
}
}   // namespace f4m_1425fddd0

// @f4 0x1425fde00
namespace f4m_1425fde00 {
extern const char DAT_1425fd830[];
void FUN_1425fddd0(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_1425fde00(void* self, void* input, const void*, uintptr_t key)
{
    FUN_1425fddd0(self, input, DAT_1425fd830, key, 0);
    return self;
}
}   // namespace f4m_1425fde00

// @f4 0x1425fdff0
namespace f4m_1425fdff0 {
namespace bnet
{
    // only names the callback's result type (it appears in the vtable's name)
    class SessionAuthResult;

    // the stored session result; its out-of-line copy constructor (0x1425fe900) has no map name
    class SessionAuthResult_FUN_1425fe900
    {
    public:
        SessionAuthResult_FUN_1425fe900(const SessionAuthResult_FUN_1425fe900& rhs);
        ~SessionAuthResult_FUN_1425fe900();

        void* pAlign;
        char data[0xa20];
    };

    template <unsigned N>
    struct TextBuffer
    {
        TextBuffer() : uiLength(0) { cBuffer[0] = 0; }
        ~TextBuffer() {}

        unsigned __int64 uiLength;
        char cBuffer[N];
    };

    class HttpResponseInfo
    {
    public:
        HttpResponseInfo() : iStatus(-1) {}

        __int64 iStatus;
        __int64 iUnk08;
        TextBuffer<0x208> kHeaders;
        TextBuffer<0x208> kBody;
    };

    class __declspec(novtable) CallbackBase
    {
    public:
        CallbackBase() {}
        virtual ~CallbackBase();
    };

    template <class Result>
    struct CallbackResult;

    template <>
    struct CallbackResult<SessionAuthResult>
    {
        typedef SessionAuthResult_FUN_1425fe900 Type;
    };

    template <class Result, class Response>
    class Callback : public CallbackBase
    {
    public:
        Callback(const Callback& rhs);
        virtual void Invoke();

        void* pOwner;
        bool bActive;
        typename CallbackResult<Result>::Type kResult;
        void* pUserData;
        Response kResponse;
    };
}

// 0x1425fdff0: Callback<SessionAuthResult, HttpResponseInfo> copy constructor
template <>
bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>::Callback(const Callback& rhs)
    : pOwner(rhs.pOwner), bActive(rhs.bActive), kResult(rhs.kResult), pUserData(rhs.pUserData)
{
}
}   // namespace f4m_1425fdff0
