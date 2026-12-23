// src/f4staging/f4blk_142600000_f_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14260f170
namespace f4m_14260f170 {
extern void (*DAT_1465a34c0)(void*);
size_t FUN_14259b740(const char* text);

namespace bnet {
class Request {
public:
    char* begin;
    char* end;
    char* capacityEnd;
    size_t length;
    char inlineText[4000];
    unsigned char uiUnknownFC0;
    char delimiter;

    const char* c_str() const {
        const char* text = begin;
        if (capacityEnd == text)
            text = inlineText;
        return text;
    }
    ~Request() {
        if (begin)
            DAT_1465a34c0(begin);
    }
};
Request MakeCollectLogDataRequest(const char* logData);
}

class FixedWString_14260edc0 {
public:
    FixedWString_14260edc0& operator=(const char* text) {
        AssignChar_14260edc0(text, FUN_14259b740(text) + 1);
        return *this;
    }
    void AssignChar_14260edc0(const char* text, size_t count);
};

namespace bnet {
namespace EventLog {
namespace {
class CollectLogRequest {
public:
    char unk[0x22668];
    FixedWString_14260edc0 destination;
    void AssignLogData(const char* logData);
};
}
}
}

// src: PC_PDB_2019 0x14260f170
void bnet::EventLog::CollectLogRequest::AssignLogData(const char* logData)
{
    destination = bnet::MakeCollectLogDataRequest(logData).c_str();
}
}   // namespace f4m_14260f170

// @f4 0x14260f250
namespace f4m_14260f250 {
struct FixedStr_14260f250;
extern "C" void FUN_1425fc510(FixedStr_14260f250* dst, const char* src, size_t len);

struct FixedStr_14260f250 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_14260f250& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_14260f250 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_14260f250 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_14260f250 msg;
    FixedStr_14260f250 detail;
};

struct ResultObj_14260f250 {
    uint8_t pad[0x20];
    ErrorBlock_14260f250 err;
};

struct HttpResp_14260f250 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_14260f250 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_14260f250* result;

    void OnHttpError(HttpResp_14260f250* resp);
};

extern "C" RawBody_14260f250* FUN_142682790(HttpResp_14260f250* resp, RawBody_14260f250* out);
extern "C" void FUN_142608120(RawBody_14260f250* body, FixedStr_14260f250* out);
extern "C" uint32_t FUN_142682670(HttpResp_14260f250* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_14260f250::OnHttpError(HttpResp_14260f250* resp) {
    RawBody_14260f250 rawBody;
    RawBody_14260f250* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_14260f250 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_14260f250 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_14260f250* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_14260f250* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_14260f250* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_14260f250*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_14260f250*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_14260f250
