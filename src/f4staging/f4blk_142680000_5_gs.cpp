// src/f4staging/f4blk_142680000_5_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <vector>

// @f4 0x142685350
namespace f4m_142685350 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_142685350 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_142685350() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_142685350 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_142685350() : ptr(0), len(0) {}
    ~NetStringBase_142685350() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_142685350 : NetStringBase_142685350 {
    wchar_t buf[48];

    NetString48_142685350(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_142685350() {}
};

NetString2000_142685350 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_142685350& name, const NetString2000_142685350& val);

struct HttpRequest_142685350 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_142685350::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_142685350(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_142685350

// @f4 0x142685430
namespace f4m_142685430 {
struct BNetResponseData_142685430;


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

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_142685430;


struct BNetPayload_142685430 {
    uint64_t f0;
    volatile uint64_t f8;
    volatile uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint8_t f28;
    uint8_t pad29[0x4f];
    uint32_t f78;
    uint32_t f7c;

    BNetPayload_142685430() {
        f8 = 0;
        f10 = 0;
        f18 = 0;
        f20 = 0;
        f28 = 0;
        f10 = f8;
        f78 = 0;
    }
};

struct BNetScopedData_142685430 {
    BNetPayload_142685430* ptr;
    void (*deleter)(void*);

    BNetScopedData_142685430(BNetPayload_142685430* p);
    ~BNetScopedData_142685430() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_142685430 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData_142685430 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_142685430 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_142685430 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_142685430 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_142685430* result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse_142685430(BNetHttpResponse_142685430* resp);
};

extern "C" {
extern void* (*DAT_1465a34b8)(size_t size);
void FUN_142685880(BNetHandler_142685430* self, BNetHttpResponse_142685430* resp);
uint32_t FUN_142682670(BNetHttpResponse_142685430* resp);
uint64_t FUN_142679d60(uint32_t status, uint32_t sub);
bool FUN_142682e30(BNetHttpResponse_142685430* resp);
void* FUN_142682760(BNetHttpResponse_142685430* resp);
int FUN_14269fb10(void* json, const char* key, void** outNode);
__declspec(noalias) void FUN_142684bd0(BNetScopedData_142685430* self, void* ptr) throw(...);
void FUN_1426cf8c0(void* node, void* dst, uint64_t* errCode, BNetErrorBuf_142685430* errBuf);
void FUN_142684d70(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData_142685430** src) throw(...);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    FUN_142684d70(this, (BNetResponseData_142685430**)&other);
}


inline BNetScopedData_142685430::BNetScopedData_142685430(BNetPayload_142685430* p) {
    FUN_142684bd0(this, p);
}



static __forceinline BNetPayload_142685430* AllocPayload_142685430() {
    void* mem = DAT_1465a34b8(sizeof(BNetPayload_142685430));
    if (mem) {
        return new (mem) BNetPayload_142685430();
    }
    return 0;
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
bnet::UniquePtr<bnet::BaseCallback> BNetHandler_142685430::HandleResponse_142685430(BNetHttpResponse_142685430* resp) {
    FUN_142685880(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = FUN_142682670(resp);
    uint64_t errCode = FUN_142679d60(status, sub);
    if (FUN_142682e30(resp)) {
        return this->MakeError(errCode);
    }

    void* node;
    if (FUN_14269fb10(FUN_142682760(resp), "platform.response", &node) != 0) {
        this->LogError("\"platform.response\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }

    BNetScopedData_142685430 holder(AllocPayload_142685430());
    uint64_t parseErr;
    BNetErrorBuf_142685430 errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    BNetPayload_142685430* payload = holder.ptr;
    FUN_1426cf8c0(node, payload, &parseErr, &errBuf);
    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }

    this->result->statusCode = errCode;
    BNetResponseData_142685430* res = this->result;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    BNetPayload_142685430* tmpPtr = res->data.ptr;
    res->data.ptr = payload;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    return *reinterpret_cast<bnet::UniquePtr<bnet::BaseCallback>*>(&this->result);
}
}   // namespace f4m_142685430

// @f4 0x142685690
namespace f4m_142685690 {
// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

void FUN_142684270(Url* url, const char* text);
void FUN_1426848d0(Url* url, const char* key, const char* value);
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
namespace VCCS
{
namespace Currency
{
enum Id : int;
}
}
}

namespace bnet
{
namespace VCCS
{
namespace Wallet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace WalletBalanceFile
{
// src: PDB 1.10.155 0x142685690
Url BuildUrl(Currency::Id currencyId)
{
    Url url("/wallet/balance");
    FUN_1426848d0(&url, "currency_id", NumberText().FUN_1425e5c50(DAT_142c4c18c, currencyId).Data());
    return url;
}
}
}
}
}
}   // namespace f4m_142685690

// @f4 0x142685880
namespace f4m_142685880 {
struct FixedStr_142685880;
extern "C" void FUN_1425fc510(FixedStr_142685880* dst, const char* src, size_t len);

struct FixedStr_142685880 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_142685880& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_142685880 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_142685880 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_142685880 msg;
    FixedStr_142685880 detail;
};

struct ResultObj_142685880 {
    uint8_t pad[0x30];
    ErrorBlock_142685880 err;
};

struct HttpResp_142685880 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_142685880 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_142685880* result;

    void OnHttpError(HttpResp_142685880* resp);
};

extern "C" RawBody_142685880* FUN_142682790(HttpResp_142685880* resp, RawBody_142685880* out);
extern "C" void FUN_142608120(RawBody_142685880* body, FixedStr_142685880* out);
extern "C" uint32_t FUN_142682670(HttpResp_142685880* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_142685880::OnHttpError(HttpResp_142685880* resp) {
    RawBody_142685880 rawBody;
    RawBody_142685880* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_142685880 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_142685880 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_142685880* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_142685880* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_142685880* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_142685880*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_142685880*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_142685880

// @f4 0x142685a00
namespace f4m_142685a00 {
extern void (*DAT_1465a34c0)(void*);

struct Obj_142674d90
{
    Obj_142674d90(int value);

    ~Obj_142674d90()
    {
        if (allocated)
            DAT_1465a34c0(allocated);
    }

    const char* GetText() const
    {
        if (allocationEnd != allocated)
            return allocated;
        return inlineBuffer;
    }

    char* allocated;
    char* writeHead;
    char* allocationEnd;
    size_t length;
    char inlineBuffer[0x710];
};

// The growing half of the text, emptied as it is made.
struct TextBytes
{
    TextBytes() : length(0), failed(false) { bytes.clear(); }

    std::vector<char> bytes;
    size_t length;
    bool failed;
};

class DynamicTextBuffer_142685a00 : private TextBytes
{
public:
    DynamicTextBuffer_142685a00(int value);
    void FUN_1426074b0(const char* text, size_t length);

private:
    void Clear()
    {
        length = 0;
        failed = false;
        bytes.clear();
    }

    void Assign(const Obj_142674d90& text)
    {
        Clear();
        const size_t textLength = text.length;
        const char* contents = text.GetText();
        FUN_1426074b0(contents, textLength);
    }
};

// src: reasoned from the formatted-number buffer twin at 0x1426068e0
DynamicTextBuffer_142685a00::DynamicTextBuffer_142685a00(int value)
{
    Assign(Obj_142674d90(value));
}
}   // namespace f4m_142685a00

// @f4 0x142685ac0
namespace f4m_142685ac0 {
extern void (*DAT_1465a34c0)(void* p); // bnet free

void FUN_142675480(void* self);
void FUN_142675300(void* self, void* a);
void FUN_142607250(void* self, const char* s);

struct Text_142685a00;
Text_142685a00 FUN_142685a00(int v, int b);

// Temporary text buffer (bnet fixed-capacity string layout)
struct Text_142685a00
{
    char* first;
    char* last;
    char* end;
    unsigned __int64 length;
    char buffer[0x710];
    __forceinline ~Text_142685a00()
    {
        if (first)
            DAT_1465a34c0(first);
    }
    const char* c_str() const { return end == first ? buffer : first; }
};

void FUN_142685ac0(void* self, void* a, int v)
{
    FUN_142675480(self);
    FUN_142675300(self, a);
    FUN_142607250(self, FUN_142685a00(v, 0).c_str());
}
}   // namespace f4m_142685ac0
