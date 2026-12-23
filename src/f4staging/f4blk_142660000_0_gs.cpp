// src/f4staging/f4blk_142660000_0_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142660960
namespace f4m_142660960 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_142660960 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_142660960() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_142660960 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_142660960() : ptr(0), len(0) {}
    ~NetStringBase_142660960() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_142660960 : NetStringBase_142660960 {
    wchar_t buf[48];

    NetString48_142660960(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_142660960() {}
};

NetString2000_142660960 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_142660960& name, const NetString2000_142660960& val);

struct HttpRequest_142660960 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_142660960::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_142660960(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_142660960

// @f4 0x142660a40
namespace f4m_142660a40 {
struct BNetResponseData_142660a40;


namespace bnet {
class BaseCallback;
template <class T>
class UniquePtr {
public:
    BNetResponseData_142660a40* ptr;
    void* pad;
    UniquePtr(UniquePtr&& other) : ptr(other.ptr), pad(other.pad) { other.ptr = 0; other.pad = 0; }
    ~UniquePtr();
};
}

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_142660a40;


struct BNetPayload_142660a40 { uint64_t dummy; };

struct BNetScopedData_142660a40 {
    BNetPayload_142660a40* ptr;
    void (*deleter)(void*);

    BNetScopedData_142660a40(BNetPayload_142660a40* p);
    ~BNetScopedData_142660a40() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_142660a40 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData_142660a40 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_142660a40 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_142660a40 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_142660a40 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    bnet::UniquePtr<bnet::BaseCallback> result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse_142660a40(BNetHttpResponse_142660a40* resp);
};

extern "C" {
extern void* (*DAT_1465a34b8)(size_t size);
void FUN_142660d90(BNetHandler_142660a40* self, BNetHttpResponse_142660a40* resp);
uint32_t FUN_142682670(BNetHttpResponse_142660a40* resp);
uint64_t FUN_142679c70(uint32_t status, uint32_t sub);
bool FUN_142682e30(BNetHttpResponse_142660a40* resp);
void* FUN_142682760(BNetHttpResponse_142660a40* resp);
int FUN_14269fb10(void* json, const char* key, void** outNode);
BNetPayload_142660a40* FUN_142660240();
__declspec(noalias) void FUN_1426601a0(BNetScopedData_142660a40* self, void* ptr) throw(...);
void FUN_1426c61f0(void* node, void* dst, uint64_t* errCode, BNetErrorBuf_142660a40* errBuf);

}

inline BNetScopedData_142660a40::BNetScopedData_142660a40(BNetPayload_142660a40* p) {
    FUN_1426601a0(this, p);
}



static inline BNetPayload_142660a40* AllocPayload_142660a40() {
    return FUN_142660240();
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
bnet::UniquePtr<bnet::BaseCallback> BNetHandler_142660a40::HandleResponse_142660a40(BNetHttpResponse_142660a40* resp) {
    FUN_142660d90(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = FUN_142682670(resp);
    uint64_t errCode = FUN_142679c70(status, sub);
    if (FUN_142682e30(resp)) {
        return this->MakeError(errCode);
    }

    void* node;
    if (FUN_14269fb10(FUN_142682760(resp), "account", &node) != 0) {
        this->LogError("\"account\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }

    BNetScopedData_142660a40 holder(AllocPayload_142660a40());
    uint64_t parseErr;
    BNetErrorBuf_142660a40 errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    BNetPayload_142660a40* payload = holder.ptr;
    FUN_1426c61f0(node, payload, &parseErr, &errBuf);
    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }

    BNetResponseData_142660a40* res = this->result.ptr;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    BNetPayload_142660a40* tmpPtr = res->data.ptr;
    res->data.ptr = payload;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    this->result.ptr->statusCode = errCode;
    return static_cast<bnet::UniquePtr<bnet::BaseCallback>&&>(this->result);
}
}   // namespace f4m_142660a40

// @f4 0x142660d90
namespace f4m_142660d90 {
struct FixedStr_142660d90;
extern "C" void FUN_1425fc510(FixedStr_142660d90* dst, const char* src, size_t len);

struct FixedStr_142660d90 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_142660d90& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_142660d90 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_142660d90 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_142660d90 msg;
    FixedStr_142660d90 detail;
};

struct ResultObj_142660d90 {
    uint8_t pad[0x30];
    ErrorBlock_142660d90 err;
};

struct HttpResp_142660d90 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_142660d90 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_142660d90* result;

    void OnHttpError(HttpResp_142660d90* resp);
};

extern "C" RawBody_142660d90* FUN_142682790(HttpResp_142660d90* resp, RawBody_142660d90* out);
extern "C" void FUN_142608120(RawBody_142660d90* body, FixedStr_142660d90* out);
extern "C" uint32_t FUN_142682670(HttpResp_142660d90* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_142660d90::OnHttpError(HttpResp_142660d90* resp) {
    RawBody_142660d90 rawBody;
    RawBody_142660d90* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_142660d90 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_142660d90 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_142660d90* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_142660d90* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_142660d90* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_142660d90*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_142660d90*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_142660d90
