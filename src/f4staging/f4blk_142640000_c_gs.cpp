// src/f4staging/f4blk_142640000_c_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14264c850
namespace f4m_14264c850 {
extern void (*DAT_1465a34c0)(void*);
extern const char* DAT_1438b90a8;

// src: the fixed string the URL builders return (a large local buffer with a heap fallback)
class DynFixedString_142684670 {
public:
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[4000];
    char delimiters[2];
    const char* Data() const { return limit == first ? local : first; }
    ~DynFixedString_142684670() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }
};
DynFixedString_142684670 BuildNumericSegmentPath(const char*, int);
struct CbBase_142625850;
namespace bnet {
class HttpResponseInfo;
template<class Value,class Info> class Callback;
template<class C> class HttpRequest {
public:
    HttpRequest(unsigned method, const void* service, const void* url, unsigned option,
                const CbBase_142625850& cb, bool flag);
    virtual ~HttpRequest();
    void FUN_14267ebd0(const void*);
    void FUN_14267e850();
    void FUN_14267e8f0();
    void FUN_14267e8d0(const char*);
};
typedef HttpRequest<Callback<bool,HttpResponseInfo> > RequestBase;
class AcceptLegalDocumentsRequest : public RequestBase {
public:
    AcceptLegalDocumentsRequest(const void* documents, const char* service, unsigned version, const CbBase_142625850& cb);
};
// src: the derived vtable, HTTP request base and the bound URL builder.
AcceptLegalDocumentsRequest::AcceptLegalDocumentsRequest(const void* documents, const char* service, unsigned version, const CbBase_142625850& cb)
    : RequestBase(1, service, BuildNumericSegmentPath(DAT_1438b90a8,version).Data(),1,cb,false) {
    FUN_14267e850();
    FUN_14267e8f0();
    FUN_14267e8d0("application/json");
    FUN_14267ebd0(documents);
}
}
}   // namespace f4m_14264c850

// @f4 0x14264cb30
namespace f4m_14264cb30 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_14264cb30 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_14264cb30() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_14264cb30 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_14264cb30() : ptr(0), len(0) {}
    ~NetStringBase_14264cb30() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_14264cb30 : NetStringBase_14264cb30 {
    wchar_t buf[48];

    NetString48_14264cb30(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_14264cb30() {}
};

NetString2000_14264cb30 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_14264cb30& name, const NetString2000_14264cb30& val);

struct HttpRequest_14264cb30 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_14264cb30::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_14264cb30(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_14264cb30

// @f4 0x14264ce70
namespace f4m_14264ce70 {
struct FixedStr_14264ce70;
extern "C" void FUN_1425fc510(FixedStr_14264ce70* dst, const char* src, size_t len);

struct FixedStr_14264ce70 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_14264ce70& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_14264ce70 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_14264ce70 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_14264ce70 msg;
    FixedStr_14264ce70 detail;
};

struct ResultObj_14264ce70 {
    uint8_t pad[0x20];
    ErrorBlock_14264ce70 err;
};

struct HttpResp_14264ce70 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_14264ce70 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_14264ce70* result;

    void OnHttpError(HttpResp_14264ce70* resp);
};

extern "C" RawBody_14264ce70* FUN_142682790(HttpResp_14264ce70* resp, RawBody_14264ce70* out);
extern "C" void FUN_142608120(RawBody_14264ce70* body, FixedStr_14264ce70* out);
extern "C" uint32_t FUN_142682670(HttpResp_14264ce70* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_14264ce70::OnHttpError(HttpResp_14264ce70* resp) {
    RawBody_14264ce70 rawBody;
    RawBody_14264ce70* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_14264ce70 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_14264ce70 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_14264ce70* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_14264ce70* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_14264ce70* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_14264ce70*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_14264ce70*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_14264ce70
