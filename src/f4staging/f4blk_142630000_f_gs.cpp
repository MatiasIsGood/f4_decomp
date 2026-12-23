// src/f4staging/f4blk_142630000_f_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14263f380
namespace f4m_14263f380 {
struct FixedStr_14263f380;
extern "C" void FUN_1425fc510(FixedStr_14263f380* dst, const char* src, size_t len);

struct FixedStr_14263f380 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_14263f380& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_14263f380 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_14263f380 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_14263f380 msg;
    FixedStr_14263f380 detail;
};

struct ResultObj_14263f380 {
    uint8_t pad[0x350];
    ErrorBlock_14263f380 err;
};

struct HttpResp_14263f380 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_14263f380 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_14263f380* result;

    void OnHttpError(HttpResp_14263f380* resp);
};

extern "C" RawBody_14263f380* FUN_142682790(HttpResp_14263f380* resp, RawBody_14263f380* out);
extern "C" void FUN_142608120(RawBody_14263f380* body, FixedStr_14263f380* out);
extern "C" uint32_t FUN_142682670(HttpResp_14263f380* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_14263f380::OnHttpError(HttpResp_14263f380* resp) {
    RawBody_14263f380 rawBody;
    RawBody_14263f380* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_14263f380 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_14263f380 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_14263f380* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_14263f380* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_14263f380* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_14263f380*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_14263f380*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_14263f380

// @f4 0x14263fab0
namespace f4m_14263fab0 {
// src: PC_PDB_2019 0x14260aed0
struct _FUN_14260aed0
{
    _FUN_14260aed0(unsigned, const void*, const void*, unsigned, const void*, bool);
    virtual ~_FUN_14260aed0();
};

// A declared-only destructor gives the construction an unwind state.
struct UnwindBase_14263fab0 { ~UnwindBase_14263fab0(); };

// src: PC_PDB_2019 0x142674f30
struct ToValue_14263fab0
{
    const char* data;
    unsigned char gap08[8];
    const char* inlineEnd;
    unsigned char gap18[8];
    char inlineBuffer[0x10];
    unsigned char tail[0x700];

};

struct ArrayView_14263fab0
{
    const char** data;
    size_t count;
    ArrayView_14263fab0(const ArrayView_14263fab0&);
};

struct Params_14263fab0
{
};

namespace bnet { namespace Ugc {

// src: PC_PDB_2019 0x14263fab0
struct RefreshEntitlementRequest : UnwindBase_14263fab0, _FUN_14260aed0
{
    unsigned char pad[0x215d0];
    Params_14263fab0 params;

    RefreshEntitlementRequest(const void* user, const void* global,
                              ArrayView_14263fab0 products, const void* callback);
};

}}

extern "C" void FUN_14267e800(void*);
extern "C" void FUN_14267e8f0(void*);
extern "C" void FUN_14267eb60(void*, const void*);
extern "C" void FUN_14267e8d0(void*, const char*);
extern "C" void FUN_142675f20(void*);
extern "C" void FUN_142675770(void*, const char*);
extern "C" void FUN_142675480(void*);
extern "C" void* FUN_142674f30(void*, const char*);
extern "C" size_t FUN_14259b740(const char*);
extern "C" void FUN_1426072c0(void*, const char*, size_t);
extern "C" void FUN_142675a40(void*);
extern "C" void FUN_142676060(void*);
extern "C" void FUN_142577820(int, const char*, const char*);
extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern char DAT_1430383c0[];
extern void (*DAT_1465a34c0)(const char*);
extern unsigned char DAT_1430575b8[];

bnet::Ugc::RefreshEntitlementRequest::RefreshEntitlementRequest(
    const void* user, const void* global, ArrayView_14263fab0 products, const void* callback)
    : UnwindBase_14263fab0(),
      _FUN_14260aed0(6, global, "/ugc-content/refresh-entitlement", 2, callback, false)
{
    *(void**)this = DAT_1430575b8;
    FUN_14267e800(this);
    FUN_14267e8f0(this);
    FUN_14267eb60(this, user);
    FUN_14267e8d0(this, "application/json");
    void* json = &this->params;
    FUN_142675f20(json);
    FUN_142675770(json, "products");

    const char** item = products.data;
    const char** end = item + products.count;
    while (item != end)
    {
        const char* productId = *item;
        FUN_142675480(json);
        ToValue_14263fab0 value;
        ToValue_14263fab0* str = (ToValue_14263fab0*)FUN_142674f30(&value, productId);
        __nop();
        const char* text = str->data;
        if (str->inlineEnd == text)
            text = str->inlineBuffer;
        if (text == 0)
        {
            if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
                FUN_142577820((int)(size_t)text + 4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        else
        {
            size_t hash = FUN_14259b740(text);
            FUN_1426072c0(json, text, hash);
            __nop();
        }
        if (value.data)
            DAT_1465a34c0(value.data);
        ++item;
    }
    FUN_142675a40(json);
    FUN_142676060(json);
    __nop();
}
}   // namespace f4m_14263fab0
