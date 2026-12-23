// src/f4staging/f4blk_142620000_3_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142623100
namespace f4m_142623100 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_142623100 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_142623100() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_142623100 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_142623100() : ptr(0), len(0) {}
    ~NetStringBase_142623100() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_142623100 : NetStringBase_142623100 {
    wchar_t buf[48];

    NetString48_142623100(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_142623100() {}
};

NetString2000_142623100 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_142623100& name, const NetString2000_142623100& val);

struct HttpRequest_142623100 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_142623100::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_142623100(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_142623100

// @f4 0x1426231e0
namespace f4m_1426231e0 {
struct BNetResponseData_1426231e0;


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

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_1426231e0;


struct BNetPayload_1426231e0 {
    uint64_t f0;
    uint64_t f8;
    uint64_t f10;
    uint64_t f18;
    uint8_t rest[0x12bce0];
};

struct BNetScopedData_1426231e0 {
    BNetPayload_1426231e0* ptr;
    void (*deleter)(void*);

    BNetScopedData_1426231e0(BNetPayload_1426231e0* p);
    BNetScopedData_1426231e0(BNetScopedData_1426231e0& d) : ptr(d.ptr), deleter(d.deleter) {
        d.ptr = 0;
        d.deleter = 0;
    }
    ~BNetScopedData_1426231e0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetPagedBox_1426231e0 {
    BNetScopedData_1426231e0 data;
    uint64_t page;
    uint64_t pageResultsCount;
    uint64_t totalResultsCount;

    __forceinline BNetPagedBox_1426231e0(BNetScopedData_1426231e0& d, uint64_t p, uint64_t prc, uint64_t trc)
        : data(d), page(p), pageResultsCount(prc), totalResultsCount(trc) {}
};

struct BNetScopedBox_1426231e0 {
    BNetPagedBox_1426231e0* ptr;
    void (*deleter)(void*);

    __forceinline BNetScopedBox_1426231e0(BNetScopedBox_1426231e0*& out, BNetPagedBox_1426231e0* p);
    ~BNetScopedBox_1426231e0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_1426231e0 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData_1426231e0 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_1426231e0 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_1426231e0 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_1426231e0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_1426231e0* result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse_1426231e0(BNetHttpResponse_1426231e0* resp);
};

extern "C" {
extern void* (*DAT_1465a34b8)(size_t size);
void FUN_142623b80(BNetHandler_1426231e0* self, BNetHttpResponse_1426231e0* resp);
uint32_t FUN_142682670(BNetHttpResponse_1426231e0* resp);
uint64_t FUN_142679c70(uint32_t status, uint32_t sub);
bool FUN_142682e30(BNetHttpResponse_1426231e0* resp);
void* FUN_142682760(BNetHttpResponse_1426231e0* resp);
int FUN_14269fb10(void* json, const char* key, void** outNode);
int FUN_14269ff50(void* json, const char* key, uint64_t* outVal);
__declspec(noalias) void FUN_142620c40(BNetScopedData_1426231e0* self, void* ptr) throw(...);
void FUN_1426aea20(void* node, bool flag, void* dst, uint64_t* errCode, BNetErrorBuf_1426231e0* errBuf);
__declspec(noalias) BNetScopedBox_1426231e0* FUN_142620c70(BNetScopedBox_1426231e0* self, void* ptr) throw(...);
void FUN_142620fb0(BNetResponseData_1426231e0* res, BNetScopedBox_1426231e0* box) throw(...);
void FUN_142621030(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData_1426231e0** src) throw(...);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    FUN_142621030(this, (BNetResponseData_1426231e0**)&other);
}


inline BNetScopedData_1426231e0::BNetScopedData_1426231e0(BNetPayload_1426231e0* p) {
    FUN_142620c40(this, p);
}

inline BNetScopedBox_1426231e0::BNetScopedBox_1426231e0(BNetScopedBox_1426231e0*& out, BNetPagedBox_1426231e0* p) {
    out = FUN_142620c70(this, p);
}



static __forceinline BNetPayload_1426231e0* AllocPayload_1426231e0() {
    void* mem = DAT_1465a34b8(sizeof(BNetPayload_1426231e0));
    if (mem) {
        BNetPayload_1426231e0* p = static_cast<BNetPayload_1426231e0*>(mem);
        p->f0 = 0;
        p->f8 = 0;
        p->f10 = 0;
        p->f18 = 0;
        return p;
    }
    return 0;
}

// Parses a paged BNet JSON response payload and stores the paged result wrapper.
// src: reasoned name
bnet::UniquePtr<bnet::BaseCallback> BNetHandler_1426231e0::HandleResponse_1426231e0(BNetHttpResponse_1426231e0* resp) {
    FUN_142623b80(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = FUN_142682670(resp);
    uint64_t errCode = FUN_142679c70(status, sub);
    if (FUN_142682e30(resp)) {
        return this->MakeError(errCode);
    }

    void* node;
    if (FUN_14269fb10(FUN_142682760(resp), "platform.response", &node) != 0) {
        this->LogError("\"platform.response\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }

    BNetScopedData_1426231e0 holder(AllocPayload_1426231e0());
    uint64_t parseErr = 0;
    BNetErrorBuf_1426231e0 errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    BNetPayload_1426231e0* payload = holder.ptr;
    FUN_1426aea20(node, true, payload, &parseErr, &errBuf);
    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }

    uint64_t page;
    uint64_t pageResultsCount;
    if (FUN_14269ff50(node, "page_results_count", &pageResultsCount) != 0) {
        this->LogError("\"page_result_count\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }
    if (FUN_14269ff50(node, "page", &page) != 0) {
        this->LogError("\"page\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }
    uint64_t totalResultsCount = 0;
    if (FUN_14269ff50(node, "total_results_count", &totalResultsCount) != 0) {
        this->LogError("\"total_results_count\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }

    this->result->statusCode = errCode;
    void* boxMem = DAT_1465a34b8(sizeof(BNetPagedBox_1426231e0));
    BNetPagedBox_1426231e0* box = boxMem
        ? new (boxMem) BNetPagedBox_1426231e0(holder, page, pageResultsCount, totalResultsCount)
        : 0;
    {
        BNetScopedBox_1426231e0* boxPtr;
        BNetScopedBox_1426231e0 boxHolder(boxPtr, box);
        FUN_142620fb0(this->result, boxPtr);
    }
    return *reinterpret_cast<bnet::UniquePtr<bnet::BaseCallback>*>(&this->result);
}
}   // namespace f4m_1426231e0

// @f4 0x142623b80
namespace f4m_142623b80 {
struct FixedStr_142623b80;
extern "C" void FUN_1425fc510(FixedStr_142623b80* dst, const char* src, size_t len);

struct FixedStr_142623b80 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_142623b80& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_142623b80 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_142623b80 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_142623b80 msg;
    FixedStr_142623b80 detail;
};

struct ResultObj_142623b80 {
    uint8_t pad[0x30];
    ErrorBlock_142623b80 err;
};

struct HttpResp_142623b80 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_142623b80 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_142623b80* result;

    void OnHttpError(HttpResp_142623b80* resp);
};

extern "C" RawBody_142623b80* FUN_142682790(HttpResp_142623b80* resp, RawBody_142623b80* out);
extern "C" void FUN_142608120(RawBody_142623b80* body, FixedStr_142623b80* out);
extern "C" uint32_t FUN_142682670(HttpResp_142623b80* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_142623b80::OnHttpError(HttpResp_142623b80* resp) {
    RawBody_142623b80 rawBody;
    RawBody_142623b80* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_142623b80 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_142623b80 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_142623b80* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_142623b80* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_142623b80* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_142623b80*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_142623b80*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_142623b80
