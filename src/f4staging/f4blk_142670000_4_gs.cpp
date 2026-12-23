// src/f4staging/f4blk_142670000_4_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>

// @f4 0x1426740b0
namespace f4m_1426740b0 {
// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

void FUN_142684270(Url* url, const char* text);
void FUN_142684860(Url* url, const char* segment);
extern const char DAT_142c4c18c[];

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
    char local[32];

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
    NumberText& FUN_1425e5c50(const char* format, ...);
};

namespace bnet
{
namespace Entitlements
{
// The original function is local to its source file; this namespace stands in for that file.
namespace ConsumeMappingFile
{
// src: PDB 1.10.155 0x1426740b0
Url BuildUrl(int mappingId)
{
    Url url("/entitlements/entitlement-mappings");
    FUN_142684860(&url, NumberText().FUN_1425e5c50(DAT_142c4c18c, mappingId).Data());
    FUN_142684860(&url, "consume");
    return url;
}
}
}
}
}   // namespace f4m_1426740b0

// @f4 0x142674300
namespace f4m_142674300 {
struct FixedStr_142674300;
extern "C" void FUN_1425fc510(FixedStr_142674300* dst, const char* src, size_t len);

struct FixedStr_142674300 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_142674300& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_142674300 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_142674300 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_142674300 msg;
    FixedStr_142674300 detail;
};

struct ResultObj_142674300 {
    uint8_t pad[0x7e0];
    ErrorBlock_142674300 err;
};

struct HttpResp_142674300 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_142674300 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_142674300* result;

    void OnHttpError(HttpResp_142674300* resp);
};

extern "C" RawBody_142674300* FUN_142682790(HttpResp_142674300* resp, RawBody_142674300* out);
extern "C" void FUN_142608120(RawBody_142674300* body, FixedStr_142674300* out);
extern "C" uint32_t FUN_142682670(HttpResp_142674300* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_142674300::OnHttpError(HttpResp_142674300* resp) {
    RawBody_142674300 rawBody;
    RawBody_142674300* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_142674300 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_142674300 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_142674300* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_142674300* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_142674300* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_142674300*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_142674300*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_142674300

// @f4 0x142674510
namespace f4m_142674510 {
struct CbBase_142670610;
extern void (*DAT_1465a34c0)(void*);
struct RequestString {
    char* first;
    char* last;
    char* end;
    size_t length;
    char local[4000];
    char delimiters[2];
    const char* Data() const { return end == first ? local : first; }
    ~RequestString() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }
};
RequestString FUN_1426cd000(const char*, const void*);

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
namespace Entitlements { class Item; }
namespace _impl { template<class T> class Vector; }
typedef _impl::Vector<Entitlements::Item> Items;
typedef UniquePtr<Items> ItemsCallbackValue;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<ItemsCallbackValue,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_142670610&, bool);
    virtual ~HttpRequest();
    void FUN_14267e800();
    void FUN_14267e8f0();
    void FUN_14267e8d0(const char* contentType);
    void FUN_14267ebd0(const void* options);
};
typedef HttpRequest<Callback<ItemsCallbackValue,HttpResponseInfo> > ItemsRequestBase;
namespace Entitlements {
class SearchRequest : public ItemsRequestBase {
public:
    SearchRequest(const void* options, const void* service, const void* query, const CbBase_142670610& callback);
};

// src: bnet::Entitlements::SearchRequest RTTI and the bound HTTP base constructor.
SearchRequest::SearchRequest(const void* options, const void* service, const void* query, const CbBase_142670610& callback)
    : ItemsRequestBase(4, service, FUN_1426cd000("/entitlements/search", query).Data(), 0, callback, false)
{
    FUN_14267e800();
    FUN_14267ebd0(options);
    FUN_14267e8f0();
    FUN_14267e8d0("application/json");
}
}
}
}   // namespace f4m_142674510

// @f4 0x1426746f0
namespace f4m_1426746f0 {
struct BNetResponseData_1426746f0;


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

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_1426746f0;


struct BNetEntitlementTmp_1426746f0 {
    uint8_t raw[0x518];
    __forceinline BNetEntitlementTmp_1426746f0(BNetEntitlementTmp_1426746f0*& out);
    __forceinline ~BNetEntitlementTmp_1426746f0();
};

struct BNetVec_1426746f0 {
    BNetEntitlementTmp_1426746f0* first;
    BNetEntitlementTmp_1426746f0* last;
    BNetEntitlementTmp_1426746f0* end;

    __forceinline void PushDefault();
    __forceinline BNetEntitlementTmp_1426746f0* Back() {
        BNetEntitlementTmp_1426746f0* p = last;
        p += -1;
        return p;
    }
};

struct BNetScopedData_1426746f0 {
    BNetVec_1426746f0* ptr;
    void (*deleter)(void*);

    BNetScopedData_1426746f0(BNetVec_1426746f0* p);
    ~BNetScopedData_1426746f0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_1426746f0 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData_1426746f0 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_1426746f0 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_1426746f0 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetJsonItem_1426746f0 {
    uint8_t raw[0x48];
};

struct BNetJsonArray_1426746f0 {
    uint8_t pad00[0x30];
    size_t count;
    BNetJsonItem_1426746f0* items;
};

struct BNetHandler_1426746f0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_1426746f0* result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse_1426746f0(BNetHttpResponse_1426746f0* resp);
};

extern "C" {
extern void* (*DAT_1465a34b8)(size_t size);
void __fastcall FUN_142671d10(BNetHandler_1426746f0* self, BNetHttpResponse_1426746f0* resp);
uint32_t __fastcall FUN_142682670(BNetHttpResponse_1426746f0* resp);
uint64_t __fastcall FUN_142679c70(uint32_t status, uint32_t sub);
bool __fastcall FUN_142682e30(BNetHttpResponse_1426746f0* resp);
void* __fastcall FUN_142682760(BNetHttpResponse_1426746f0* resp);
int __fastcall FUN_14269fb10(void* json, const char* key, BNetJsonArray_1426746f0** outNode);
__declspec(noalias) void __fastcall FUN_14266fe10(BNetScopedData_1426746f0* self, void* ptr) throw(...);
BNetEntitlementTmp_1426746f0* __fastcall FUN_142670aa0(BNetEntitlementTmp_1426746f0* self) throw(...);
void __fastcall FUN_142672420(BNetVec_1426746f0* vec, const BNetEntitlementTmp_1426746f0& item) throw(...);
void __fastcall FUN_142670eb0(BNetEntitlementTmp_1426746f0* self);
void __fastcall FUN_1426cb910(BNetJsonItem_1426746f0* src, void* dst, uint64_t* errCode, BNetErrorBuf_1426746f0* errBuf);
void __fastcall FUN_14266fff0(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData_1426746f0** src) throw(...);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    FUN_14266fff0(this, (BNetResponseData_1426746f0**)&other);
}


__forceinline BNetEntitlementTmp_1426746f0::BNetEntitlementTmp_1426746f0(BNetEntitlementTmp_1426746f0*& out) {
    out = FUN_142670aa0(this);
}

__forceinline BNetEntitlementTmp_1426746f0::~BNetEntitlementTmp_1426746f0() {
    FUN_142670eb0(this);
}

__forceinline void BNetVec_1426746f0::PushDefault() {
    BNetEntitlementTmp_1426746f0* ptr;
    BNetEntitlementTmp_1426746f0 tmp(ptr);
    FUN_142672420(this, *ptr);
}

inline BNetScopedData_1426746f0::BNetScopedData_1426746f0(BNetVec_1426746f0* p) {
    FUN_14266fe10(this, p);
}



static inline BNetVec_1426746f0* AllocVec_1426746f0() {
    void* mem = DAT_1465a34b8(sizeof(BNetVec_1426746f0));
    if (mem) {
        BNetVec_1426746f0* v = static_cast<BNetVec_1426746f0*>(mem);
        v->first = 0;
        v->last = 0;
        v->end = 0;
        return v;
    }
    return 0;
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
bnet::UniquePtr<bnet::BaseCallback> BNetHandler_1426746f0::HandleResponse_1426746f0(BNetHttpResponse_1426746f0* resp) {
    FUN_142671d10(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = FUN_142682670(resp);
    uint64_t errCode = FUN_142679c70(status, sub);
    if (FUN_142682e30(resp)) {
        return this->MakeError(errCode);
    }

    BNetJsonArray_1426746f0* node;
    if (FUN_14269fb10(FUN_142682760(resp), "platform.response", &node) != 0) {
        this->LogError("\"platform.response\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }

    BNetScopedData_1426746f0 holder(AllocVec_1426746f0());
    BNetVec_1426746f0* vec = holder.ptr;
    BNetJsonItem_1426746f0* cur = node->items;
    BNetJsonItem_1426746f0* end = cur + node->count;
    for (; cur != end; ++cur) {
        vec->PushDefault();
        uint64_t parseErr = 0;
        BNetErrorBuf_1426746f0 errBuf;
        errBuf.f8 = 0;
        errBuf.msg[0] = 0;
        std::vector<BNetEntitlementTmp_1426746f0>* svec = reinterpret_cast<std::vector<BNetEntitlementTmp_1426746f0>*>(vec);
        FUN_1426cb910(cur, &svec->back(), &parseErr, &errBuf);
        if (parseErr != 0) {
            this->LogError(errBuf.msg);
            return this->MakeError(parseErr);
        }
    }

    this->result->statusCode = errCode;
    BNetResponseData_1426746f0* res = this->result;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    BNetVec_1426746f0* tmpPtr = res->data.ptr;
    res->data.ptr = vec;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    return *reinterpret_cast<bnet::UniquePtr<bnet::BaseCallback>*>(&this->result);
}
}   // namespace f4m_1426746f0

// @f4 0x142674f30
namespace f4m_142674f30 {
extern const char DAT_142db94f8[];
extern void (__cdecl* DAT_1465a34c0)(void* pBlock);   // allocator's deallocate entry

unsigned __int64 FUN_14259b740(const char*);
void FUN_1426074b0(void*, const char*, unsigned __int64);
void FUN_142675580(void*, const char*, unsigned __int64);
void FUN_142675c00(const char*, char**, unsigned __int64*);

namespace bnet {
namespace _impl {

// src: PDB 1.10.155
class StdAllocator
{
};

// src: PDB 1.10.155
template <class Character, int Size, int Flag1, int Flag2, class Allocator>
struct FixedString
{
    struct DynamicBuffer
    {
        Character* _Myfirst;
        Character* _Mylast;
        Character* _Myend;

        DynamicBuffer() : _Myfirst(0), _Mylast(0), _Myend(0)
        {
        }
    } m_dynamicBuffer;

    unsigned __int64 m_length;
    Character m_buffer[Size];

    FixedString() : m_dynamicBuffer(), m_length(0)
    {
        m_buffer[0] = 0;
        m_dynamicBuffer._Mylast = m_dynamicBuffer._Myfirst;
    }

    ~FixedString()
    {
        if (m_dynamicBuffer._Myfirst)
            DAT_1465a34c0(m_dynamicBuffer._Myfirst);
    }
};

namespace _detail {

// src: PDB 1.10.155
struct ToValue : FixedString<char, 1800, 1, 0, StdAllocator>
{
    ToValue(char* text);
};

}  // namespace _detail
}  // namespace _impl
}  // namespace bnet

bnet::_impl::_detail::ToValue::ToValue(char* text)
{
    FixedString<char, 4000, 1, 1, StdAllocator> tmp;

    while (*text)
    {
        char* token = text;
        unsigned __int64 tokenLength = 1;
        FUN_142675c00(text, &token, &tokenLength);
        FUN_142675580(&tmp, token, tokenLength);
        ++text;
    }

    char* data = tmp.m_dynamicBuffer._Myfirst;
    char* end = tmp.m_dynamicBuffer._Myend;
    unsigned __int64 length = tmp.m_length;

    FUN_1426074b0(this, DAT_142db94f8, FUN_14259b740(DAT_142db94f8));
    FUN_1426074b0(this, end - data ? data : tmp.m_buffer, length);
    FUN_1426074b0(this, DAT_142db94f8, FUN_14259b740(DAT_142db94f8));
}
}   // namespace f4m_142674f30
