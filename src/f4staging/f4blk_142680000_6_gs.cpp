// src/f4staging/f4blk_142680000_6_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142686440
namespace f4m_142686440 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_142686440 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_142686440() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_142686440 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_142686440() : ptr(0), len(0) {}
    ~NetStringBase_142686440() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_142686440 : NetStringBase_142686440 {
    wchar_t buf[48];

    NetString48_142686440(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_142686440() {}
};

NetString2000_142686440 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_142686440& name, const NetString2000_142686440& val);

struct HttpRequest_142686440 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_142686440::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_142686440(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_142686440

// @f4 0x142686520
namespace f4m_142686520 {
struct BNetResponseData_142686520;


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

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_142686520;


struct BNetPayload_142686520 {
    uint64_t f0;
    uint64_t f8;
    volatile uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint8_t b30;
    uint8_t rest[0x58 - 0x31];
};

struct BNetScopedData_142686520 {
    BNetPayload_142686520* ptr;
    void (*deleter)(void*);

    BNetScopedData_142686520(BNetPayload_142686520* p);
    ~BNetScopedData_142686520() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_142686520 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData_142686520 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_142686520 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_142686520 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_142686520 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_142686520* result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse_142686520(BNetHttpResponse_142686520* resp);
};

extern "C" {
extern void* (*DAT_1465a34b8)(size_t size);
void FUN_1426868a0(BNetHandler_142686520* self, BNetHttpResponse_142686520* resp);
uint32_t FUN_142682670(BNetHttpResponse_142686520* resp);
uint64_t FUN_142679d60(uint32_t status, uint32_t sub);
bool FUN_142682e30(BNetHttpResponse_142686520* resp);
void* FUN_142682760(BNetHttpResponse_142686520* resp);
int FUN_14269fb10(void* json, const char* key, void** outNode);
__declspec(noalias) void FUN_142685b60(BNetScopedData_142686520* self, void* ptr) throw(...);
void FUN_1426cf9c0(void* node, void* dst, uint64_t* errCode, BNetErrorBuf_142686520* errBuf);
void FUN_142685d60(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData_142686520** src) throw(...);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    FUN_142685d60(this, (BNetResponseData_142686520**)&other);
}


inline BNetScopedData_142686520::BNetScopedData_142686520(BNetPayload_142686520* p) {
    FUN_142685b60(this, p);
}



static inline BNetPayload_142686520* AllocPayload_142686520() {
    void* mem = DAT_1465a34b8(sizeof(BNetPayload_142686520));
    if (mem) {
        BNetPayload_142686520* p = static_cast<BNetPayload_142686520*>(mem);
        uint64_t* q = (uint64_t*)p;
        for (int i = 0; i < 6; ++i) {
            q[i] = 0;
        }
        p->b30 = 0;
        p->f18 = p->f10;
        return p;
    }
    return 0;
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object.
// src: reasoned name
bnet::UniquePtr<bnet::BaseCallback> BNetHandler_142686520::HandleResponse_142686520(BNetHttpResponse_142686520* resp) {
    FUN_1426868a0(this, resp);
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

    BNetPayload_142686520* raw = AllocPayload_142686520();
    uint64_t parseErr;
    BNetScopedData_142686520 holder(raw);
    BNetErrorBuf_142686520 errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    BNetPayload_142686520* payload = holder.ptr;
    FUN_1426cf9c0(node, payload, &parseErr, &errBuf);
    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }

    this->result->statusCode = errCode;
    BNetResponseData_142686520* res = this->result;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    BNetPayload_142686520* tmpPtr = res->data.ptr;
    res->data.ptr = payload;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    return *reinterpret_cast<bnet::UniquePtr<bnet::BaseCallback>*>(&this->result);
}
}   // namespace f4m_142686520

// @f4 0x1426868a0
namespace f4m_1426868a0 {
struct FixedStr_1426868a0;
extern "C" void FUN_1425fc510(FixedStr_1426868a0* dst, const char* src, size_t len);

struct FixedStr_1426868a0 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_1426868a0& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_1426868a0 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_1426868a0 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_1426868a0 msg;
    FixedStr_1426868a0 detail;
};

struct ResultObj_1426868a0 {
    uint8_t pad[0x30];
    ErrorBlock_1426868a0 err;
};

struct HttpResp_1426868a0 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_1426868a0 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_1426868a0* result;

    void OnHttpError(HttpResp_1426868a0* resp);
};

extern "C" RawBody_1426868a0* FUN_142682790(HttpResp_1426868a0* resp, RawBody_1426868a0* out);
extern "C" void FUN_142608120(RawBody_1426868a0* body, FixedStr_1426868a0* out);
extern "C" uint32_t FUN_142682670(HttpResp_1426868a0* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_1426868a0::OnHttpError(HttpResp_1426868a0* resp) {
    RawBody_1426868a0 rawBody;
    RawBody_1426868a0* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_1426868a0 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_1426868a0 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_1426868a0* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_1426868a0* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_1426868a0* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_1426868a0*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_1426868a0*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_1426868a0
