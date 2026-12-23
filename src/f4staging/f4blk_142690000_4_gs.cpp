// src/f4staging/f4blk_142690000_4_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142694310
namespace f4m_142694310 {
struct FixedStr_142694310;
extern "C" void FUN_1425fc510(FixedStr_142694310* dst, const char* src, size_t len);

struct FixedStr_142694310 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_142694310& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_142694310 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_142694310 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_142694310 msg;
    FixedStr_142694310 detail;
};

struct ResultObj_142694310 {
    uint8_t pad[0x30];
    ErrorBlock_142694310 err;
};

struct HttpResp_142694310 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_142694310 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_142694310* result;

    void OnHttpError(HttpResp_142694310* resp);
};

extern "C" RawBody_142694310* FUN_142682790(HttpResp_142694310* resp, RawBody_142694310* out);
extern "C" void FUN_142608120(RawBody_142694310* body, FixedStr_142694310* out);
extern "C" uint32_t FUN_142682670(HttpResp_142694310* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_142694310::OnHttpError(HttpResp_142694310* resp) {
    RawBody_142694310 rawBody;
    RawBody_142694310* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_142694310 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_142694310 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_142694310* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_142694310* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_142694310* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_142694310*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_142694310*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_142694310
