// src/f4staging/f4blk_1426d0000_d_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1426dd900
namespace f4m_1426dd900 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_1426dd900 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_1426dd900() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_1426dd900 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_1426dd900() : ptr(0), len(0) {}
    ~NetStringBase_1426dd900() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_1426dd900 : NetStringBase_1426dd900 {
    wchar_t buf[48];

    NetString48_1426dd900(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_1426dd900() {}
};

NetString2000_1426dd900 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_1426dd900& name, const NetString2000_1426dd900& val);

struct HttpRequest_1426dd900 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_1426dd900::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_1426dd900(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_1426dd900

// @f4 0x1426dd9e0
namespace f4m_1426dd9e0 {
struct BNetResponseData_1426dd9e0;

struct BNetResultPtr_1426dd9e0 {
    void* ptr;
    void* pad;
    BNetResultPtr_1426dd9e0(const BNetResultPtr_1426dd9e0& other);
    ~BNetResultPtr_1426dd9e0();
};

extern "C" {
extern void (*DAT_1465a34c0)(void* ptr);
}

struct BNetParsed_1426dd9e0 {
    void* ptr;
    uint8_t pad08[72];
    ~BNetParsed_1426dd9e0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct BNetJsonVal_1426dd9e0 {
    uint64_t f0;
    uint64_t f8;
    BNetJsonVal_1426dd9e0() : f0(0), f8(0) {}
    BNetParsed_1426dd9e0 FUN_1426c5290() throw(...);
};

struct BNetResponseData_1426dd9e0 {
    uint8_t pad0[96];
    uint64_t statusCode;
};

struct BNetHttpResponse_1426dd9e0 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_1426dd9e0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual BNetResultPtr_1426dd9e0 MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_1426dd9e0* result;

    BNetResultPtr_1426dd9e0 HandleResponse_1426dd9e0(BNetHttpResponse_1426dd9e0* resp);
};

extern "C" {
void FUN_1426ddc40(BNetHandler_1426dd9e0* self, BNetHttpResponse_1426dd9e0* resp);
uint32_t FUN_142682670(BNetHttpResponse_1426dd9e0* resp);
uint64_t FUN_142679c70(uint32_t status, uint32_t sub);
bool FUN_142682e30(BNetHttpResponse_1426dd9e0* resp);
void* FUN_142682760(BNetHttpResponse_1426dd9e0* resp);
int FUN_1426a0030(void* json, const char* key, BNetJsonVal_1426dd9e0* outVal);
void FUN_1426dd4d0(BNetResponseData_1426dd9e0* dst, const BNetParsed_1426dd9e0& src) throw(...);
void FUN_1426dd570(BNetResultPtr_1426dd9e0* out, BNetResponseData_1426dd9e0** src) throw(...);
}

inline BNetResultPtr_1426dd9e0::BNetResultPtr_1426dd9e0(const BNetResultPtr_1426dd9e0& other) {
    FUN_1426dd570(this, (BNetResponseData_1426dd9e0**)&other);
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
BNetResultPtr_1426dd9e0 BNetHandler_1426dd9e0::HandleResponse_1426dd9e0(BNetHttpResponse_1426dd9e0* resp) {
    FUN_1426ddc40(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = FUN_142682670(resp);
    uint64_t errCode = FUN_142679c70(status, sub);
    if (FUN_142682e30(resp)) {
        return this->MakeError(errCode);
    }

    BNetJsonVal_1426dd9e0 val;
    if (FUN_1426a0030(FUN_142682760(resp), "platform.response", &val) != 0) {
        this->LogError("\"platform.response\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }

    this->result->statusCode = errCode;
    FUN_1426dd4d0(this->result, val.FUN_1426c5290());
    return *reinterpret_cast<BNetResultPtr_1426dd9e0*>(&this->result);
}
}   // namespace f4m_1426dd9e0

// @f4 0x1426ddc40
namespace f4m_1426ddc40 {
struct FixedStr_1426ddc40;
extern "C" void FUN_1425fc510(FixedStr_1426ddc40* dst, const char* src, size_t len);

struct FixedStr_1426ddc40 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_1426ddc40& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_1426ddc40 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_1426ddc40 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_1426ddc40 msg;
    FixedStr_1426ddc40 detail;
};

struct ResultObj_1426ddc40 {
    uint8_t pad[0x68];
    ErrorBlock_1426ddc40 err;
};

struct HttpResp_1426ddc40 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_1426ddc40 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_1426ddc40* result;

    void OnHttpError(HttpResp_1426ddc40* resp);
};

extern "C" RawBody_1426ddc40* FUN_142682790(HttpResp_1426ddc40* resp, RawBody_1426ddc40* out);
extern "C" void FUN_142608120(RawBody_1426ddc40* body, FixedStr_1426ddc40* out);
extern "C" uint32_t FUN_142682670(HttpResp_1426ddc40* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_1426ddc40::OnHttpError(HttpResp_1426ddc40* resp) {
    RawBody_1426ddc40 rawBody;
    RawBody_1426ddc40* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_1426ddc40 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_1426ddc40 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_1426ddc40* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_1426ddc40* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_1426ddc40* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_1426ddc40*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_1426ddc40*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_1426ddc40
