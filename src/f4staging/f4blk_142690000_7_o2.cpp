// src/f4staging/f4blk_142690000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdarg>
#include <type_traits>
#include <stdint.h>
#include <new>

// @f4 0x142697000
namespace f4m_142697000 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern char DAT_1430383c0[];
extern char DAT_14303b180[];
struct Bytes_142697000 {
    char* first;
    char* last;
    char* end;
};
void FUN_142577820(int level, const char* file, const char* message);
void FUN_142598ad0(Bytes_142697000* bytes, size_t count);

// Reserves count bytes, logging (level 4) when the request is above 0x10.
void FUN_142697000(Bytes_142697000* bytes, size_t count)
{
    if (count > 0x10) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, DAT_14303b180);
        }
        if (static_cast<size_t>(bytes->end - bytes->first) < count) {
            if (count > static_cast<size_t>(-1)) {
                std::_Xlength_error("vector<T> too long");
            }
            FUN_142598ad0(bytes, count);
        }
    }
}
}   // namespace f4m_142697000

// @f4 0x1426970e0
namespace f4m_1426970e0 {
// A 192-byte element.  src: reasoned name
struct Element {
    uint8_t m_pad00[0xc0];
};

// A vector of 96-byte elements.  src: reasoned name
struct ElementVector {
    uint8_t* m_begin;     // +0x00
    uint8_t* m_end;       // +0x08
    uint8_t* m_capacity;  // +0x10
};

// Reallocates the vector for the requested element count.  src: reasoned name
extern "C" void FUN_142696990(void* vector, size_t count);

// The standard library's length-error reporter.  src: CRT
namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char*);
}

// Grows the vector so it can hold count elements.  src: reasoned name
void ReserveElements(ElementVector* self, size_t count)
{
    ptrdiff_t capacity = (self->m_capacity - self->m_begin) / (ptrdiff_t)sizeof(Element);
    if ((size_t)capacity >= count)
        return;

    if (count > (size_t)-1 / sizeof(Element))
        std::_Xlength_error("vector<T> too long");

    FUN_142696990(self, count);
}
}   // namespace f4m_1426970e0

// @f4 0x142697170
namespace f4m_142697170 {
// A bnet string value (bnet::_impl::_detail::FixedString storage), built from a pointer and a length and returned by value.
struct Buffer_142697170
{
    void* first;
    void* last;
    void* end;
    Buffer_142697170() : first(0), last(0), end(0) {}
    ~Buffer_142697170();
};

struct String_142697170
{
    Buffer_142697170 buffer;
    void* extra;
    char flags;
    String_142697170(const char* text, unsigned __int64 length) : extra(0), flags(0)
    {
        buffer.last = buffer.first;
        FUN_142594e60(text, length);
    }
    void FUN_142594e60(const char* text, unsigned __int64 length); // FixedString::Append
};

struct View_142697170
{
    const char* text;
    unsigned __int64 length;
    String_142697170 FUN_142697170() const;
};

String_142697170 View_142697170::FUN_142697170() const
{
    return String_142697170(text, length);
}
}   // namespace f4m_142697170

// @f4 0x1426971c0
namespace f4m_1426971c0 {
extern int FUN_14259bb30(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString_1426971c0 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x10];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0xf);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void FUN_142697000(DynFixedString_1426971c0* self, size_t needed);

int DynFixedString_1426971c0::FormatV(const char* fmt, va_list args) {
    int needed = FUN_14259bb30(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            FUN_142697000(this, neededSize + 1);
        }
        int written = FUN_14259bb30(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace f4m_1426971c0

// @f4 0x1426972a0
namespace f4m_1426972a0 {
namespace bnet
{
class Session;
class RequestContext;
class LogoutCallback;
struct RequestBody
{
    void* builderState;
};

enum HttpMethod
{
    kPost = 2,
};

// src: RTTI BaseHttpRequest. The request state preceding the body is opaque here.
class BaseHttpRequest_FUN_14260aed0
{
public:
    BaseHttpRequest_FUN_14260aed0(HttpMethod method, const RequestContext* context, const char* path,
        unsigned int version, const LogoutCallback& callback, bool useDefaultCredentials);
    virtual ~BaseHttpRequest_FUN_14260aed0();

protected:
    std::aligned_storage<0x215d0, 8>::type requestState;
};

class SessionLogoutRequest;

// src: "/logout" and "session_token".
const char* FUN_1425df9b0(const Session& session);
void FUN_14267e800(SessionLogoutRequest* request);
void FUN_14267e9b0(SessionLogoutRequest* request);
void FUN_14267e8f0(SessionLogoutRequest* request);
void FUN_14267e8d0(SessionLogoutRequest* request, const char* contentType);
void FUN_142675f20(RequestBody* body);
void FUN_142606a30(RequestBody* body, const char* key, const char* value);
void FUN_142676060(RequestBody* body);

// src: RTTI SessionLogoutRequest.
class SessionLogoutRequest : public BaseHttpRequest_FUN_14260aed0
{
public:
    SessionLogoutRequest(const Session& session, const RequestContext* context,
        const char* service, const char* clientId, const LogoutCallback& callback);
    virtual ~SessionLogoutRequest();

private:
    RequestBody body;
};

// src: RTTI SessionLogoutRequest and the "/logout" endpoint.
SessionLogoutRequest::SessionLogoutRequest(const Session& session, const RequestContext* context,
    const char*, const char* clientId, const LogoutCallback& callback)
    : BaseHttpRequest_FUN_14260aed0(kPost, context, "/logout", 1, callback, false)
{
    FUN_14267e800(this);
    FUN_14267e9b0(this);
    FUN_14267e8f0(this);
    FUN_14267e8d0(this, "application/json");

    FUN_142675f20(&body);
    const char* token = FUN_1425df9b0(session);
    FUN_142606a30(&body, "session_token", token);
    if (clientId && *clientId) {
        FUN_142606a30(&body, "client_id", clientId);
    }
    FUN_142676060(&body);
}
}
}   // namespace f4m_1426972a0

// @f4 0x142697390
namespace f4m_142697390 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142697390 {
    ~Member_142697390() {
        FUN_14260c2a0(this);
    }
};

struct Base_142697390 {
    void* vftable;
    ~Base_142697390() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142697390 : public Base_142697390 {
    char unk08[0x215d0];
    Member_142697390 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142697390();
};

// src: PDB 1.10.155
HttpRequest_142697390::~HttpRequest_142697390() {
    vftable = &DAT_143050228;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142697390

// @f4 0x1426973f0
namespace f4m_1426973f0 {
namespace bnet_std { struct void_t; }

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
        void* FUN_1426973f0(uint32_t flags);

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
    void* HttpRequest<T>::FUN_1426973f0(uint32_t flags)
    {
        this->HttpRequest<T>::~HttpRequest();
        if (flags & 1)
            operator delete(this);
        return this;
    }

    template class HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >;
}
}   // namespace f4m_1426973f0

// @f4 0x142697470
namespace f4m_142697470 {
// bnet::SessionLogoutRequest::ApplyResponse  src: PDB 1.10.155 0x142697470

namespace bnet {

class HttpResponse;
class BaseCallback;

template <class T>
class UniquePtr {
public:
    UniquePtr() : m_ptr(0) {}
    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr) { other.m_ptr = 0; }
    ~UniquePtr() {}
    UniquePtr& operator=(UniquePtr&& other)
    {
        m_ptr = other.m_ptr;
        other.m_ptr = 0;
        return *this;
    }

    T* m_ptr;
};

class HttpResponse {
public:
    uint8_t m_unknown00[4];
    int m_result;          // +0x04
};

// The callback object's error word sits at +0x18; the rest of its layout is not modelled here.
class BaseCallback {
public:
    virtual ~BaseCallback();

    uint8_t m_unknown08[8];
    uint8_t m_unknown10[8];
    int64_t m_error;       // +0x18
};

template <class T>
class Callback : public BaseCallback {
};

class SessionLogoutRequest {
public:
    virtual UniquePtr<BaseCallback> ApplyResponse(HttpResponse&& response, int extra);
};

}  // namespace bnet

// The request's base-class helpers and the pointer factory, bound by their addresses.
void FUN_14260f250(void* self, const bnet::HttpResponse& response,
                   const bnet::HttpResponse& a3, int a4, int flag);
int FUN_142682670(const bnet::HttpResponse& response);             // HttpResponse::GetCode
int64_t FUN_142679c70(int result, int statusCode);                  // StatusCodeToUslError
bnet::UniquePtr<bnet::BaseCallback> FUN_1425fbba0(bnet::UniquePtr<bnet::Callback<int> >&& callback);  // UniquePtrFactory::StaticCast

bnet::UniquePtr<bnet::BaseCallback> bnet::SessionLogoutRequest::ApplyResponse(HttpResponse&& response, int extra)
{
    FUN_14260f250(this, response, response, extra, 0);

    const int result = response.m_result;
    const int statusCode = FUN_142682670(response);
    const int64_t error = FUN_142679c70(result, statusCode);

    bnet::UniquePtr<bnet::Callback<int> >& callback =
        *reinterpret_cast<bnet::UniquePtr<bnet::Callback<int> >*>(reinterpret_cast<uint8_t*>(this) + 0x22648);
    callback.m_ptr->m_error = error;

    return FUN_1425fbba0(static_cast<bnet::UniquePtr<bnet::Callback<int> >&&>(callback));
}
}   // namespace f4m_142697470

// @f4 0x1426974e0
namespace f4m_1426974e0 {
extern unsigned char DAT_1430501f8[];
extern unsigned char DAT_14306a9a8[];
extern unsigned char DAT_14306aa18[];
extern unsigned char DAT_1438bbab0[];
void FUN_142606be0(__int64, __int64, __int64);
void FUN_14260aed0(__int64, int, __int64, __int64, int, __int64, unsigned char);
void FUN_142675f20(__int64);
void FUN_142676060(__int64);
void FUN_14267e800(__int64);
void FUN_14267e8d0(__int64, __int64);
void FUN_14267e8f0(__int64);
void FUN_14267eb60(__int64, __int64);

struct M0_1426974e0_FUN_14260bd40 { __int64 d[1]; M0_1426974e0_FUN_14260bd40(int p0, __int64 p1, __int64 p2, int p3, __int64 p4, unsigned char p5) { FUN_14260aed0((__int64)this, p0, p1, p2, p3, p4, p5); } ~M0_1426974e0_FUN_14260bd40(); };
struct C_1426974e0 {
    M0_1426974e0_FUN_14260bd40 m0;
    C_1426974e0(__int64 value, __int64 arg2, __int64 value2, __int64 arg4);
};
C_1426974e0::C_1426974e0(__int64 value, __int64 arg2, __int64 value2, __int64 arg4)
    : m0(6, arg2, *(__int64*)DAT_1438bbab0, 3, arg4, 0)
{
    __int64 self = (__int64)this;
    *(__int64*)self = (__int64)DAT_14306a9a8;
    FUN_14267e800(self);
    FUN_14267e8f0(self);
    FUN_14267eb60(self, value);
    FUN_14267e8d0(self, (__int64)DAT_1430501f8);
    FUN_142675f20(self + 136664);
    FUN_142606be0(self + 136664, (__int64)DAT_14306aa18, value2);
    FUN_142676060(self + 136664);
}
}   // namespace f4m_1426974e0

// @f4 0x1426975b0
namespace f4m_1426975b0 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426975b0 {
    ~Member_1426975b0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426975b0 {
    void* vftable;
    ~Base_1426975b0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426975b0 : public Base_1426975b0 {
    char unk08[0x215d0];
    Member_1426975b0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426975b0();
};

// src: PDB 1.10.155
HttpRequest_1426975b0::~HttpRequest_1426975b0() {
    vftable = &DAT_143050228;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426975b0

// @f4 0x142697610
namespace f4m_142697610 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142697610 {
    ~Member_142697610() {
        FUN_14260c2a0(this);
    }
};

struct Base_142697610 {
    void* vftable;
    ~Base_142697610() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142697610 : public Base_142697610 {
    char unk08[0x215d0];
    Member_142697610 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142697610() {
        vftable = &DAT_143050228;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142697610(HttpRequest_142697610* p, unsigned int flags) {
    p->~HttpRequest_142697610();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142697610

// @f4 0x142697690
namespace f4m_142697690 {
struct Input
{
    uint32_t field_0;
    uint32_t field_4;
};

struct Target
{
    uint8_t field_0[0x18];
    void* field_18;
};

struct Owner
{
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4(void* output, void* value);
    uint8_t field_8[0x22640];
    Target* target;
};

void FUN_14260f250(Owner* owner, Input* input, Input* again, void* extra, int flags);
uint32_t FUN_142682670(Input* input);
void* FUN_142679c70(uint32_t first, uint32_t second);
char FUN_142682e30(Input* input);
void FUN_1425fbba0(void* output, Target** target);

// Reads an input record, derives a value from it, then hands it to a virtual call or stores it in the target.
void* FUN_142697690(Owner* owner, void* output, Input* input, void* extra)
{
    FUN_14260f250(owner, input, input, extra, 0);
    uint32_t first = input->field_4;
    uint32_t second = FUN_142682670(input);
    void* value = FUN_142679c70(first, second);
    if (FUN_142682e30(input))
    {
        owner->slot_4(output, value);
    }
    else
    {
        owner->target->field_18 = value;
        FUN_1425fbba0(output, &owner->target);
    }
    return output;
}
}   // namespace f4m_142697690

// @f4 0x142697730
namespace f4m_142697730 {
extern void* DAT_1438bbaf0;
extern void FUN_14267e800(void* req);
extern void FUN_14267e8f0(void* req);
extern void FUN_14267eb60(void* req, void* url);
extern void FUN_14267e8d0(void* req, const char* contentType);
extern void FUN_142675f20(void* json);
extern void FUN_142606be0(void* json, const char* key, void* value);
extern void FUN_142606a30(void* json, const char* key, void* value);
extern void FUN_142676060(void* json);

namespace FUN_14260aed0 {
struct HttpRequestBase {
    uint8_t data[0x215d0];
    HttpRequestBase(int method, void* arg2, void* host, int flag1, void* arg5, bool flag2);
    virtual ~HttpRequestBase();
};
} // namespace FUN_14260aed0

namespace bnet {

class UgcChunkedUploadCompletionRequest : public FUN_14260aed0::HttpRequestBase {
public:
    uint8_t jsonBuilder[0x10];

    // src: RTTI 0x142697730
    UgcChunkedUploadCompletionRequest(
        void* url,
        void* context,
        void* uploadId,
        void* checksum,
        void* callback);
    virtual ~UgcChunkedUploadCompletionRequest();
};

UgcChunkedUploadCompletionRequest::UgcChunkedUploadCompletionRequest(
    void* url,
    void* context,
    void* uploadId,
    void* checksum,
    void* callback)
    : HttpRequestBase(6, context, DAT_1438bbaf0, 1, callback, false) {
    FUN_14267e800(this);
    FUN_14267e8f0(this);
    FUN_14267eb60(this, url);
    FUN_14267e8d0(this, "application/json");
    FUN_142675f20(jsonBuilder);
    FUN_142606be0(jsonBuilder, "upload_id", uploadId);
    FUN_142606a30(jsonBuilder, "checksum", checksum);
    FUN_142676060(jsonBuilder);
}

} // namespace bnet
}   // namespace f4m_142697730

// @f4 0x142697820
namespace f4m_142697820 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142697820 {
    ~Member_142697820() {
        FUN_14260c2a0(this);
    }
};

struct Base_142697820 {
    void* vftable;
    ~Base_142697820() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142697820 : public Base_142697820 {
    char unk08[0x215d0];
    Member_142697820 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142697820();
};

// src: PDB 1.10.155
HttpRequest_142697820::~HttpRequest_142697820() {
    vftable = &DAT_143050228;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142697820

// @f4 0x142697880
namespace f4m_142697880 {
extern const void* const DAT_143050228[];
extern "C" void FUN_14260c2a0(void* arg);
extern "C" void FUN_14260c030(void* arg);
void FreeDefaultAlignedAllocation(void* ptr);

namespace bnet
{
    class Base
    {
    public:
        ~Base()
        {
            FUN_14260c030(this);
        }
    };

    class Member
    {
    public:
        ~Member()
        {
            FUN_14260c2a0(this);
        }

        void* m_data;
    };

    class Callback
    {
    public:
        void* m_arg;
        void (*m_fn)(void*);
    };

    class Request : public Base
    {
    public:
        ~Request();

        unsigned char m_gap0[0x215d7];
        Member m_member;
        unsigned char m_gap1[0x1068];
        Callback m_callback;
    };

    Request::~Request()
    {
        *(const void**)this = DAT_143050228;
        if (m_callback.m_fn)
            m_callback.m_fn(m_callback.m_arg);
        m_callback.m_arg = 0;
    }
}

// src: reasoned 0x142697880
void* FUN_142697880(bnet::Request* obj, int flags)
{
    obj->~Request();
    if (flags & 1)
        FreeDefaultAlignedAllocation(obj);
    return obj;
}
}   // namespace f4m_142697880

// @f4 0x142697900
namespace f4m_142697900 {
struct Input
{
    uint32_t field_0;
    uint32_t field_4;
};

struct Target
{
    uint8_t field_0[0x18];
    void* field_18;
};

struct Owner
{
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4(void* output, void* value);
    uint8_t field_8[0x22640];
    Target* target;
};

void FUN_14260f250(Owner* owner, Input* input, Input* again, void* extra, int flags);
uint32_t FUN_142682670(Input* input);
void* FUN_142679c70(uint32_t first, uint32_t second);
char FUN_142682e30(Input* input);
void FUN_1425fbba0(void* output, Target** target);

// Reads an input record, derives a value from it, then hands it to a virtual call or stores it in the target.
void* FUN_142697900(Owner* owner, void* output, Input* input, void* extra)
{
    FUN_14260f250(owner, input, input, extra, 0);
    uint32_t first = input->field_4;
    uint32_t second = FUN_142682670(input);
    void* value = FUN_142679c70(first, second);
    if (FUN_142682e30(input))
    {
        owner->slot_4(output, value);
    }
    else
    {
        owner->target->field_18 = value;
        FUN_1425fbba0(output, &owner->target);
    }
    return output;
}
}   // namespace f4m_142697900

// @f4 0x1426979b0
namespace f4m_1426979b0 {
namespace bnet {

class BaseTarget_1426979b0 {};
class DerivedSource_1426979b0 : public BaseTarget_1426979b0 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426979b0> FUN_1426979b0(
    bnet::UniquePtr<bnet::DerivedSource_1426979b0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426979b0*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426979b0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426979b0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426979b0>(static_cast<bnet::BaseTarget_1426979b0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426979b0

// @f4 0x1426979e0
namespace f4m_1426979e0 {
struct Request1426979e0;
// The completion callback.
void FUN_1425fbb30(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_1426979b0(Request1426979e0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1426979e0 {
    Request1426979e0* FUN_1426979e0(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425fbb30 as its callback.
Request1426979e0* Request1426979e0::FUN_1426979e0(void* name, void* unused, void* context)
{
    FUN_1426979b0(this, name, FUN_1425fbb30, context, 0);
    return this;
}
}   // namespace f4m_1426979e0

// @f4 0x142697a10
namespace f4m_142697a10 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_142697a10;
void FUN_14260e0f0(SmallVec_142697a10* self, size_t cap);
void FUN_142610640(SmallVec_142697a10* self, const char* const* val);

struct SmallVec_142697a10 {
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

struct CbSlot_142697a10 {
    uint8_t unk00[0x18];
    ~CbSlot_142697a10();
};

struct CbBase_142697a10 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142697a10 Clone() const;
};

struct Member215d8_142697a10;
void FUN_142674c80(Member215d8_142697a10* self);
struct Member215d8_142697a10 {
    uint8_t unk00[0x1070];
    Member215d8_142697a10() { FUN_142674c80(this); }
    ~Member215d8_142697a10();
};

struct HttpRequestBase_142697a10;
void FUN_14267e320(HttpRequestBase_142697a10* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142697a10 {
    virtual ~HttpRequestBase_142697a10();
    uint8_t unk08[0x1158];
    SmallVec_142697a10 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142697a10(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142697e20 { void AddUserAgentHeader(const void* globalInfo); };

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

template <class Cb>
class HttpRequest : public HttpRequestBase_142697a10 {
public:
    Member215d8_142697a10 m_215d8;
    CbSlot_142697a10 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142697a10& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<uint64_t, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142697a10& cb, bool a7)
    : HttpRequestBase_142697a10(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142697e20*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_142697a10

// @f4 0x142697b10
namespace f4m_142697b10 {
struct CbBase_142697a10;
extern const char* DAT_1438bbb38;
struct RequestBodyWriter {
    void FUN_142675f20();
    void FUN_142606a30(const char* name, const char* value);
    void FUN_142606be0(const char* name, unsigned long long value);
    void FUN_142676060();
};

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;

typedef unsigned long long ChunkInitiationResult;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<ChunkInitiationResult,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_142697a10&, bool);
    virtual ~HttpRequest();
    void FUN_14267e800();
    void FUN_14267e8f0();
    void FUN_14267eb60(const void*);
    void FUN_14267e8d0(const char*);
};
typedef HttpRequest<Callback<ChunkInitiationResult,HttpResponseInfo> > ChunkInitiationBase;
enum Platform : int;
const char* PlatformEnumToString(Platform);
struct OptionalPlatform {
    Platform value;
    bool present;
    OptionalPlatform(const OptionalPlatform&);
    ~OptionalPlatform() { if (present) present = false; }
};
class UgcChunkedUploadInitiationRequest : public ChunkInitiationBase {
public:
    UgcChunkedUploadInitiationRequest(const void* options, const void* service, const char* contentId, OptionalPlatform platform, const char* filename, unsigned long long parts, const CbBase_142697a10& callback);
private:
    unsigned char storage[0x215d8 - sizeof(ChunkInitiationBase)];
    RequestBodyWriter writer;
};
// src: request RTTI and the JSON keys used to initiate a chunked upload.
UgcChunkedUploadInitiationRequest::UgcChunkedUploadInitiationRequest(const void* options, const void* service, const char* contentId, OptionalPlatform platform, const char* filename, unsigned long long parts, const CbBase_142697a10& callback)
    : ChunkInitiationBase(6, service, DAT_1438bbb38, 1, callback, false)
{
    FUN_14267e800();
    FUN_14267e8f0();
    FUN_14267eb60(options);
    FUN_14267e8d0("application/json");
    writer.FUN_142675f20();
    writer.FUN_142606a30("content_id", contentId);
    writer.FUN_142606be0("number_of_parts", parts);
    writer.FUN_142606a30("filename", filename);
    if (platform.present)
        writer.FUN_142606a30("platform", PlatformEnumToString(platform.value));
    writer.FUN_142676060();
}
}
}   // namespace f4m_142697b10

// @f4 0x142697c40
namespace f4m_142697c40 {
extern "C" {
    extern void* DAT_14306aca8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142697c40 {
    ~Member_142697c40() {
        FUN_14260c2a0(this);
    }
};

struct Base_142697c40 {
    void* vftable;
    ~Base_142697c40() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142697c40 : public Base_142697c40 {
    char unk08[0x215d0];
    Member_142697c40 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142697c40();
};

// src: PDB 1.10.155
HttpRequest_142697c40::~HttpRequest_142697c40() {
    vftable = &DAT_14306aca8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142697c40

// @f4 0x142697ca0
namespace f4m_142697ca0 {
extern "C" {
    extern void* DAT_14306aca8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142697ca0 {
    ~Member_142697ca0() {
        FUN_14260c2a0(this);
    }
};

struct Base_142697ca0 {
    void* vftable;
    ~Base_142697ca0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142697ca0 : public Base_142697ca0 {
    char unk08[0x215d0];
    Member_142697ca0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142697ca0();
};

// src: PDB 1.10.155
HttpRequest_142697ca0::~HttpRequest_142697ca0() {
    vftable = &DAT_14306aca8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142697ca0

// @f4 0x142697d20
namespace f4m_142697d20 {
extern "C" {
    extern void* DAT_14306aca8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142697d20 {
    ~Member_142697d20() {
        FUN_14260c2a0(this);
    }
};

struct Base_142697d20 {
    void* vftable;
    ~Base_142697d20() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142697d20 : public Base_142697d20 {
    char unk08[0x215d0];
    Member_142697d20 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142697d20() {
        vftable = &DAT_14306aca8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142697d20(HttpRequest_142697d20* p, unsigned int flags) {
    p->~HttpRequest_142697d20();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142697d20

// @f4 0x142697da0
namespace f4m_142697da0 {
extern "C" {
    extern void* DAT_14306aca8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142697da0 {
    ~Member_142697da0() {
        FUN_14260c2a0(this);
    }
};

struct Base_142697da0 {
    void* vftable;
    ~Base_142697da0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142697da0 : public Base_142697da0 {
    char unk08[0x215d0];
    Member_142697da0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142697da0() {
        vftable = &DAT_14306aca8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142697da0(HttpRequest_142697da0* p, unsigned int flags) {
    p->~HttpRequest_142697da0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142697da0

// @f4 0x142697f00
namespace f4m_142697f00 {
namespace bnet {

struct HttpResponse {
    uint32_t unk00;
    uint32_t statusCode;
};

struct UploadState {
    char pad00[0x10];
    bool started;
    char pad11[7];
    uint64_t uploadId;
    uint64_t result;
};

struct JsonValue;
struct ResultCode;

class UgcChunkedUploadInitiationRequest {
public:
    virtual void callback0();
    virtual void callback1();
    virtual void callback2();
    virtual void callback3();
    virtual void SetResult(ResultCode* result, uint64_t value);
    virtual void callback5();
    virtual void SetError(const char* message);

    ResultCode* ApplyResponse(ResultCode* result, HttpResponse* response, uint64_t extra);

    char field_8[0x22640];
    UploadState* state;
};

} // namespace bnet

extern "C" void FUN_142698140(bnet::UgcChunkedUploadInitiationRequest* request, bnet::HttpResponse* response, bnet::HttpResponse* source, uint64_t context, int flags);
extern "C" int FUN_142682670(bnet::HttpResponse* response);
extern "C" uint64_t FUN_142679c70(uint32_t status, int code);
extern "C" char FUN_142682e30(bnet::HttpResponse* response);
extern "C" bnet::JsonValue* FUN_142682760(bnet::HttpResponse* response);
extern "C" int FUN_14269fb10(bnet::JsonValue* json, const char* name, bnet::JsonValue** out);
extern "C" int FUN_1426a0070(bnet::JsonValue* json, const char* name, uint64_t* out);
extern "C" void FUN_1426979e0(bnet::ResultCode* result, bnet::UploadState** slot);

extern const char DAT_143052be8[];
extern const char DAT_143052c00[];
extern const char DAT_14306aa18[];
extern const char DAT_14306ada8[];

// src: PDB 1.10.155
bnet::ResultCode* bnet::UgcChunkedUploadInitiationRequest::ApplyResponse(ResultCode* result, HttpResponse* response, uint64_t extra)
{
    uint64_t context = extra;
    FUN_142698140(this, response, response, context, 0);
    uint32_t status = response->statusCode;
    uint64_t handle = FUN_142679c70(status, FUN_142682670(response));
    if (FUN_142682e30(response)) {
        SetResult(result, handle);
        return result;
    }
    JsonValue* platform;
    if (FUN_14269fb10(FUN_142682760(response), DAT_143052be8, &platform)) {
        SetError(DAT_143052c00);
        SetResult(result, 0x2000000000005ULL);
        return result;
    }
    uint64_t outValue;
    if (FUN_1426a0070(platform, DAT_14306aa18, &outValue)) {
        SetError(DAT_14306ada8);
        SetResult(result, 0x2000000000005ULL);
        return result;
    }
    UploadState** slot = &state;
    (*slot)->result = handle;
    UploadState* current = *slot;
    current->started = true;
    current->uploadId = outValue;
    FUN_1426979e0(result, slot);
    return result;
}
}   // namespace f4m_142697f00
