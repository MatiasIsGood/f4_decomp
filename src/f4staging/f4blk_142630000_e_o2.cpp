// src/f4staging/f4blk_142630000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x14263e080
namespace f4m_14263e080 {
extern const char* DAT_1438b8d98;

struct RequestBase_14260aed0 {
    void FUN_14260aed0(int kind, void* session, const char* host, int secure, void* options, bool flag);
};

void FUN_14267e800(void* request);
void FUN_14267e8f0(void* request);
void FUN_14267eca0(void* request, const char* url, bool value);
void FUN_14267e8d0(void* request, const char* contentType);
void FUN_142675f20(void* writer);
void FUN_142606a30(void* writer, const char* key, const char* value);
void FUN_14262df80(void* writer, const char* key, int value);
void FUN_142676060(void* writer);

namespace bnet {

class __declspec(novtable) Request {
public:
    Request(int kind, void* session, const char* host, int secure, void* options, bool flag)
    {
        reinterpret_cast<RequestBase_14260aed0*>(this)->FUN_14260aed0(kind, session, host, secure, options, flag);
    }
    virtual ~Request();
    char pad[0x215d0];
    char writer[0x10];
};

class UgcRateRequest : public Request {
public:
    UgcRateRequest(const char* url, void* session, const char* contentId, int rating, void* options);
    virtual ~UgcRateRequest();
};

// src: reasoned name (bnet UgcRateRequest vtable store)
UgcRateRequest::UgcRateRequest(const char* url, void* session, const char* contentId, int rating, void* options)
    : Request(6, session, DAT_1438b8d98, 1, options, false)
{
    FUN_14267e800(this);
    FUN_14267e8f0(this);
    FUN_14267eca0(this, url, true);
    FUN_14267e8d0(this, "application/json");
    FUN_142675f20(writer);
    FUN_142606a30(writer, "content_id", contentId);
    FUN_14262df80(writer, "rating", rating);
    FUN_142676060(writer);
}

}
}   // namespace f4m_14263e080

// @f4 0x14263e170
namespace f4m_14263e170 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14263e170 {
    ~Member_14263e170() {
        FUN_14260c2a0(this);
    }
};

struct Base_14263e170 {
    void* vftable;
    ~Base_14263e170() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14263e170 : public Base_14263e170 {
    char unk08[0x215d0];
    Member_14263e170 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14263e170();
};

// src: PDB 1.10.155
HttpRequest_14263e170::~HttpRequest_14263e170() {
    vftable = &DAT_143050228;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14263e170

// @f4 0x14263e1d0
namespace f4m_14263e1d0 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14263e1d0 {
    ~Member_14263e1d0() {
        FUN_14260c2a0(this);
    }
};

struct Base_14263e1d0 {
    void* vftable;
    ~Base_14263e1d0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14263e1d0 : public Base_14263e1d0 {
    char unk08[0x215d0];
    Member_14263e1d0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14263e1d0() {
        vftable = &DAT_143050228;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14263e1d0(HttpRequest_14263e1d0* p, unsigned int flags) {
    p->~HttpRequest_14263e1d0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14263e1d0

// @f4 0x14263e250
namespace f4m_14263e250 {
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
void* FUN_14263e250(Owner* owner, void* output, Input* input, void* extra)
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
}   // namespace f4m_14263e250

// @f4 0x14263e300
namespace f4m_14263e300 {
namespace bnet {

class BaseTarget_14263e300 {};
class DerivedSource_14263e300 : public BaseTarget_14263e300 {};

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
bnet::UniquePtr<bnet::BaseTarget_14263e300> FUN_14263e300(
    bnet::UniquePtr<bnet::DerivedSource_14263e300>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14263e300*))
{
    bnet::UniquePtr<bnet::DerivedSource_14263e300> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14263e300>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14263e300>(static_cast<bnet::BaseTarget_14263e300*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14263e300

// @f4 0x14263e330
namespace f4m_14263e330 {
extern const char DAT_1425fbb30[];
void FUN_14263e300(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_14263e330(void* self, void* input, const void*, uintptr_t key)
{
    FUN_14263e300(self, input, DAT_1425fbb30, key, 0);
    return self;
}
}   // namespace f4m_14263e330

// @f4 0x14263e390
namespace f4m_14263e390 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_14263e390;
void FUN_14260e0f0(SmallVec_14263e390* self, size_t cap);
void FUN_142610640(SmallVec_14263e390* self, const char* const* val);

struct SmallVec_14263e390 {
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

struct CbSlot_14263e390 {
    uint8_t unk00[0x18];
    ~CbSlot_14263e390();
};

struct CbBase_14263e390 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_14263e390 Clone() const;
};

struct Member215d8_14263e390;
void FUN_142674c80(Member215d8_14263e390* self);
struct Member215d8_14263e390 {
    uint8_t unk00[0x1070];
    Member215d8_14263e390() { FUN_142674c80(this); }
    ~Member215d8_14263e390();
};

struct HttpRequestBase_14263e390;
void FUN_14267e320(HttpRequestBase_14263e390* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_14263e390 {
    virtual ~HttpRequestBase_14263e390();
    uint8_t unk08[0x1158];
    SmallVec_14263e390 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_14263e390(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14263eb00 { void AddUserAgentHeader(const void* globalInfo); };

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
class UgcReleaseNote;
template <class Cb>
class HttpRequest : public HttpRequestBase_14263e390 {
public:
    Member215d8_14263e390 m_215d8;
    CbSlot_14263e390 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14263e390& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UgcReleaseNote, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14263e390& cb, bool a7)
    : HttpRequestBase_14263e390(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14263eb00*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_14263e390

// @f4 0x14263e490
namespace f4m_14263e490 {
// bnet::UgcAddReleaseNoteRequest constructor: sets up the "add release note" UGC
// request and serialises content_id, note and platform into the JSON body.
// src: RTTI (vftable ??_7UgcAddReleaseNoteRequest@bnet@@6B@)

namespace bnet
{
    enum Platform
    {
        PLATFORM_UNKNOWN
    };

    const char* PlatformEnumToString(Platform platform);
}

void FUN_14267e800(void* request);
void FUN_14267e8f0(void* request);
void FUN_14267e8d0(void* request, const char* contentType);
void FUN_14267eca0(void* request, const void* session, bool authenticate);
void FUN_142675f20(void* json);
void FUN_142606a30(void* json, const char* name, const char* value);
void FUN_142676060(void* json);

extern void* DAT_143057218[];              // the request object's vftable
extern const char DAT_143057008[];         // "/ugc-content/add-release-note"
extern const char DAT_1430501f8[];         // "application/json"
extern const char DAT_143052db8[];         // "content_id"
extern const char DAT_143057288[];         // "note"
extern const char DAT_1430567e8[];         // "platform"

class _FUN_14263e390
{
public:
    _FUN_14263e390(int method, void* callback, const char* path, int version,
                   void* platform, bool authenticate);
    ~_FUN_14263e390();

    void* m_vftable;                           // +0x0000
    unsigned char m_requestState[0x215D0];     // +0x0008
    unsigned char m_jsonWriter[0x1070];        // +0x215D8
    void* m_completionContext;                 // +0x22648
};

namespace bnet
{
    class UgcAddReleaseNoteRequest : public _FUN_14263e390
    {
    public:
        UgcAddReleaseNoteRequest(const void* session, void* callback, const char* contentId,
                                 const char* note, Platform platform, void* platformInterface);
    };
}

bnet::UgcAddReleaseNoteRequest::UgcAddReleaseNoteRequest(const void* session, void* callback,
                                                         const char* contentId, const char* note,
                                                         Platform platform, void* platformInterface)
    : _FUN_14263e390(6, callback, DAT_143057008, 2, platformInterface, false)
{
    m_vftable = DAT_143057218;
    FUN_14267e800(this);
    FUN_14267e8f0(this);
    FUN_14267e8d0(this, DAT_1430501f8);
    FUN_14267eca0(this, session, true);
    FUN_142675f20(m_jsonWriter);
    FUN_142606a30(m_jsonWriter, DAT_143052db8, contentId);
    FUN_142606a30(m_jsonWriter, DAT_143057288, note);
    FUN_142606a30(m_jsonWriter, DAT_1430567e8, bnet::PlatformEnumToString(platform));
    FUN_142676060(m_jsonWriter);
}
}   // namespace f4m_14263e490

// @f4 0x14263e5a0
namespace f4m_14263e5a0 {
extern "C" {
    extern void* DAT_143057198;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14263e5a0 {
    ~Member_14263e5a0() {
        FUN_14260c2a0(this);
    }
};

struct Base_14263e5a0 {
    void* vftable;
    ~Base_14263e5a0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14263e5a0 : public Base_14263e5a0 {
    char unk08[0x215d0];
    Member_14263e5a0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14263e5a0();
};

// src: PDB 1.10.155
HttpRequest_14263e5a0::~HttpRequest_14263e5a0() {
    vftable = &DAT_143057198;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14263e5a0

// @f4 0x14263e600
namespace f4m_14263e600 {
// A resource pointer with the function that releases it.
struct OwnedResource
{
    void* resource;
    void (*release)(void* resource);  // 0x08

    void FUN_14263e600();
};

// Releases the resource, if a release function is set, and clears the pointer.
void OwnedResource::FUN_14263e600()
{
    if (release)
        release(resource);
    resource = 0;
}
}   // namespace f4m_14263e600

// @f4 0x14263e640
namespace f4m_14263e640 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern "C" {
    extern void* DAT_143057198;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14263e5a0 {
    ~Member_14263e5a0() {
        FUN_14260c2a0(this);
    }
};

struct Base_14263e5a0 {
    void* vftable;
    ~Base_14263e5a0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14263e640 : public Base_14263e5a0 {
    char unk08[0x215d0];
    Member_14263e5a0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14263e640();
};

// src: PDB 1.10.155
HttpRequest_14263e640::~HttpRequest_14263e640() {
    vftable = &DAT_143057198;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14263e640

// @f4 0x14263e6a0
namespace f4m_14263e6a0 {
struct BnetBuffer_14263e6a0;
void FUN_142594330(BnetBuffer_14263e6a0* self, const char* data, size_t size);
struct BnetBuffer_14263e6a0 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer_14263e6a0& Assign(const BnetBuffer_14263e6a0& o);
};
BnetBuffer_14263e6a0& BnetBuffer_14263e6a0::Assign(const BnetBuffer_14263e6a0& o) { Clear(); size_t n = o.size; FUN_142594330(this, o.Data(), n); return *this; }
}   // namespace f4m_14263e6a0

// @f4 0x14263e6f0
namespace f4m_14263e6f0 {
struct BnetBuffer_14263e6f0;
void FUN_1425947f0(BnetBuffer_14263e6f0* self, const char* data, size_t size);
struct BnetBuffer_14263e6f0 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer_14263e6f0& Assign(const BnetBuffer_14263e6f0& o);
};
BnetBuffer_14263e6f0& BnetBuffer_14263e6f0::Assign(const BnetBuffer_14263e6f0& o) { Clear(); size_t n = o.size; FUN_1425947f0(this, o.Data(), n); return *this; }
}   // namespace f4m_14263e6f0

// @f4 0x14263e740
namespace f4m_14263e740 {
struct BnetBuffer_14263e740;
void FUN_14263ebe0(BnetBuffer_14263e740* self, const char* data, size_t size);
struct BnetBuffer_14263e740 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer_14263e740& Assign(const BnetBuffer_14263e740& o);
};
BnetBuffer_14263e740& BnetBuffer_14263e740::Assign(const BnetBuffer_14263e740& o) { Clear(); size_t n = o.size; FUN_14263ebe0(this, o.Data(), n); return *this; }
}   // namespace f4m_14263e740

// @f4 0x14263e790
namespace f4m_14263e790 {
struct BnetBuffer_14263e790;
void FUN_142594330(BnetBuffer_14263e790* self, const char* data, size_t size);
struct BnetBuffer_14263e790 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer_14263e790& Assign(const BnetBuffer_14263e790& o);
};
BnetBuffer_14263e790& BnetBuffer_14263e790::Assign(const BnetBuffer_14263e790& o) { Clear(); size_t n = o.size; FUN_142594330(this, o.Data(), n); return *this; }
}   // namespace f4m_14263e790

// @f4 0x14263e7e0
namespace f4m_14263e7e0 {
struct BnetBuffer_14263e7e0;
void FUN_1425947f0(BnetBuffer_14263e7e0* self, const char* data, size_t size);
struct BnetBuffer_14263e7e0 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer_14263e7e0& Assign(const BnetBuffer_14263e7e0& o);
};
BnetBuffer_14263e7e0& BnetBuffer_14263e7e0::Assign(const BnetBuffer_14263e7e0& o) { Clear(); size_t n = o.size; FUN_1425947f0(this, o.Data(), n); return *this; }
}   // namespace f4m_14263e7e0

// @f4 0x14263e830
namespace f4m_14263e830 {
struct BnetBuffer_14263e830;
void FUN_14263ebe0(BnetBuffer_14263e830* self, const char* data, size_t size);
struct BnetBuffer_14263e830 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer_14263e830& Assign(const BnetBuffer_14263e830& o);
};
BnetBuffer_14263e830& BnetBuffer_14263e830::Assign(const BnetBuffer_14263e830& o) { Clear(); size_t n = o.size; FUN_14263ebe0(this, o.Data(), n); return *this; }
}   // namespace f4m_14263e830

// @f4 0x14263e880
namespace f4m_14263e880 {
// src: reasoned -- bnet::_impl::_detail::FixedString family, f4blk_142630000.
// The function is the memberwise copy assignment of a request object: three
// templated FixedStrings (capacity 10, 32, 512) interleaved with a dword each,
// followed by two DynFixedString_14263ebe0 members.

namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};

template <class T, class Alloc>
class vector {
public:
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    ~vector();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
    typedef T value_type;
};

namespace _detail {

template <class CharT, size_t N, int A, int B, class Allocator = bnet::_impl::StdAllocator<CharT> >
class FixedString {
private:
    void Append(const CharT* str, unsigned __int64 len);

public:
    std::vector<CharT, Allocator> m_dynamicBuffer;   // +0x00
    unsigned __int64 m_length;                       // +0x18
    CharT m_buffer[N];                               // +0x20

    FixedString& operator=(const FixedString& other)
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_dynamicBuffer._Mylast = m_dynamicBuffer._Myfirst;
        const unsigned __int64 len = other.m_length;
        const CharT* str = (other.m_dynamicBuffer._Myend != other.m_dynamicBuffer._Myfirst)
            ? other.m_dynamicBuffer._Myfirst
            : other.m_buffer;
        Append(str, len);
        return *this;
    }
};

} // namespace _detail
} // namespace _impl
} // namespace bnet

// +0x00 data, +0x08 alias, +0x10 end, +0x18 length, +0x20 inline buffer.
struct DynFixedString_14263ebe0 {
    char* m_pData;             // +0x00
    char* m_pAlias;            // +0x08
    char* m_pEnd;              // +0x10
    unsigned __int64 m_length; // +0x18
    char m_buffer[40];         // +0x20   (0x48 total)

    DynFixedString_14263ebe0& operator=(const DynFixedString_14263ebe0& other);
};

extern "C" void FUN_14263ebe0(DynFixedString_14263ebe0* self, const char* str, unsigned __int64 len);

DynFixedString_14263ebe0& DynFixedString_14263ebe0::operator=(const DynFixedString_14263ebe0& other)
{
    m_length = 0;
    m_buffer[0] = 0;
    m_pAlias = m_pData;
    const unsigned __int64 len = other.m_length;
    const char* str = (other.m_pEnd != other.m_pData) ? other.m_pData : other.m_buffer;
    FUN_14263ebe0(this, str, len);
    return *this;
}

typedef bnet::_impl::_detail::FixedString<char, 10, 1, 1, bnet::_impl::StdAllocator<char> >  FS10;
typedef bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> >  FS32;
typedef bnet::_impl::_detail::FixedString<char, 512, 1, 0, bnet::_impl::StdAllocator<char> > FS512;

struct Obj_14263e880 {
    FS10                     m_a;   // +0x000 .. +0x02f
    unsigned int             m_b;   // +0x030
    unsigned char            m_p0[4];// +0x034
    FS32                     m_c;   // +0x038 .. +0x077
    FS512                    m_d;   // +0x078 .. +0x297
    unsigned int             m_e;   // +0x298
    unsigned char            m_p1[4];// +0x29c
    DynFixedString_14263ebe0 m_f;   // +0x2a0 .. +0x2e7
    DynFixedString_14263ebe0 m_g;   // +0x2e8 .. +0x32f
};

// FUN_14263e880: memberwise copy assignment.
Obj_14263e880* FUN_14263e880(Obj_14263e880* dest, const Obj_14263e880* src)
{
    dest->m_a = src->m_a;
    dest->m_b = src->m_b;
    dest->m_c = src->m_c;
    dest->m_d = src->m_d;
    dest->m_e = src->m_e;
    dest->m_f = src->m_f;
    dest->m_g = src->m_g;
    return dest;
}
}   // namespace f4m_14263e880

// @f4 0x14263ea00
namespace f4m_14263ea00 {
extern "C" {
    extern void* DAT_143057198;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14263ea00 {
    ~Member_14263ea00() {
        FUN_14260c2a0(this);
    }
};

struct Base_14263ea00 {
    void* vftable;
    ~Base_14263ea00() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14263ea00 : public Base_14263ea00 {
    char unk08[0x215d0];
    Member_14263ea00 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14263ea00() {
        vftable = &DAT_143057198;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14263ea00(HttpRequest_14263ea00* p, unsigned int flags) {
    p->~HttpRequest_14263ea00();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14263ea00

// @f4 0x14263ea80
namespace f4m_14263ea80 {
extern "C" {
    extern void* DAT_143057198;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14263ea80 {
    ~Member_14263ea80() {
        FUN_14260c2a0(this);
    }
};

struct Base_14263ea80 {
    void* vftable;
    ~Base_14263ea80() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14263ea80 : public Base_14263ea80 {
    char unk08[0x215d0];
    Member_14263ea80 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14263ea80() {
        vftable = &DAT_143057198;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14263ea80(HttpRequest_14263ea80* p, unsigned int flags) {
    p->~HttpRequest_14263ea80();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14263ea80

// @f4 0x14263ebe0
namespace f4m_14263ebe0 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
void FUN_14259b0e0(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 32;
    }

    void FUN_14263ebe0(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[33];
};

void FixedString::FUN_14263ebe0(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                FUN_14259b0e0(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_14263ebe0
