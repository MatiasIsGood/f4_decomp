// src/f4staging/f4blk_142680000_c_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14268c3f0
namespace f4m_14268c3f0 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_14268c3f0 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_14268c3f0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_14268c3f0 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_14268c3f0() : ptr(0), len(0) {}
    ~NetStringBase_14268c3f0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_14268c3f0 : NetStringBase_14268c3f0 {
    wchar_t buf[48];

    NetString48_14268c3f0(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_14268c3f0() {}
};

NetString2000_14268c3f0 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_14268c3f0& name, const NetString2000_14268c3f0& val);

struct HttpRequest_14268c3f0 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_14268c3f0::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_14268c3f0(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_14268c3f0

// @f4 0x14268c4e0
namespace f4m_14268c4e0 {
extern void (*DAT_1465a34c0)(void*);
extern const char DAT_142c4c18c[];

struct CatalogNumber {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[32];
    CatalogNumber() : first(nullptr), limit(nullptr), length(0) {
        local[0] = 0;
        last = first;
    }
    ~CatalogNumber() {
        if (first) DAT_1465a34c0(first);
    }
    const char* Data() const { return limit == first ? local : first; }
    CatalogNumber& FUN_1425e5c50(const char*, ...);
};
class DynFixedString_142684670;
void FUN_1426848d0(DynFixedString_142684670*, const char*, const char*);
// src: the catalog_id query key and numeric formatter in the target.
void FUN_14268c4e0(DynFixedString_142684670* path, int id)
{
    FUN_1426848d0(path, "catalog_id", CatalogNumber().FUN_1425e5c50(DAT_142c4c18c, id).Data());
}
}   // namespace f4m_14268c4e0

// @f4 0x14268c590
namespace f4m_14268c590 {
extern void (*DAT_1465a34c0)(void*);
extern const char DAT_142c4c18c[];

struct CatalogNumber {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[32];
    CatalogNumber() : first(nullptr), limit(nullptr), length(0) {
        local[0] = 0;
        last = first;
    }
    ~CatalogNumber() {
        if (first) DAT_1465a34c0(first);
    }
    const char* Data() const { return limit == first ? local : first; }
    CatalogNumber& FUN_1425e5c50(const char*, ...);
};
class DynFixedString_142684670;
void FUN_1426848d0(DynFixedString_142684670*, const char*, const char*);
// src: the catalog_item_id query key and numeric formatter in the target.
void FUN_14268c590(DynFixedString_142684670* path, int id)
{
    FUN_1426848d0(path, "catalog_item_id", CatalogNumber().FUN_1425e5c50(DAT_142c4c18c, id).Data());
}
}   // namespace f4m_14268c590

// @f4 0x14268c630
namespace f4m_14268c630 {
struct BNetResponseData_14268c630;


namespace bnet {
class BaseCallback;
template <class T>
class UniquePtr {
public:
    T* ptr;
    void* pad;
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();
};
}

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_14268c630;


struct BNetPayload_14268c630 {
    uint8_t raw[0x4bd8];
};

struct BNetScopedData_14268c630 {
    BNetPayload_14268c630* ptr;
    void (*deleter)(void*);

    BNetScopedData_14268c630(BNetPayload_14268c630* p);
    ~BNetScopedData_14268c630() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_14268c630 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData_14268c630 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_14268c630 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_14268c630 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_14268c630 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_14268c630* result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse_14268c630(BNetHttpResponse_14268c630* resp);
};

extern "C" {
extern void* (*DAT_1465a34b8)(size_t size);
void FUN_14268cbf0(BNetHandler_14268c630* self, BNetHttpResponse_14268c630* resp);
uint32_t FUN_142682670(BNetHttpResponse_14268c630* resp);
uint64_t FUN_142679d60(uint32_t status, uint32_t sub);
bool FUN_142682e30(BNetHttpResponse_14268c630* resp);
void* FUN_142682760(BNetHttpResponse_14268c630* resp);
int FUN_14269fb10(void* json, const char* key, void** outNode);
__declspec(noalias) void FUN_14268acf0(BNetScopedData_14268c630* self, void* ptr) throw(...);
void FUN_1426d1cf0(void* node, void* dst, uint64_t* errCode, BNetErrorBuf_14268c630* errBuf);
void FUN_14268af30(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData_14268c630** src) throw(...);
void* FUN_14268bbf0(void* mem);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    FUN_14268af30(this, (BNetResponseData_14268c630**)&other);
}


inline BNetScopedData_14268c630::BNetScopedData_14268c630(BNetPayload_14268c630* p) {
    FUN_14268acf0(this, p);
}





static inline BNetPayload_14268c630* AllocPayload_14268c630() {
    void* mem = DAT_1465a34b8(sizeof(BNetPayload_14268c630));
    if (mem) {
        mem = FUN_14268bbf0(mem);
    }
    return static_cast<BNetPayload_14268c630*>(mem);
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
bnet::UniquePtr<bnet::BaseCallback> BNetHandler_14268c630::HandleResponse_14268c630(BNetHttpResponse_14268c630* resp) {
    FUN_14268cbf0(this, resp);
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

    BNetScopedData_14268c630 holder(AllocPayload_14268c630());
    uint64_t parseErr;
    BNetErrorBuf_14268c630 errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    BNetPayload_14268c630* payload = holder.ptr;
    FUN_1426d1cf0(node, payload, &parseErr, &errBuf);
    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }

    BNetResponseData_14268c630* res = this->result;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    BNetPayload_14268c630* tmpPtr = res->data.ptr;
    res->data.ptr = payload;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    this->result->statusCode = errCode;
    return *reinterpret_cast<bnet::UniquePtr<bnet::BaseCallback>*>(&this->result);
}
}   // namespace f4m_14268c630

// @f4 0x14268cbf0
namespace f4m_14268cbf0 {
struct FixedStr_14268cbf0;
extern "C" void FUN_1425fc510(FixedStr_14268cbf0* dst, const char* src, size_t len);

struct FixedStr_14268cbf0 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_14268cbf0& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_14268cbf0 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_14268cbf0 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_14268cbf0 msg;
    FixedStr_14268cbf0 detail;
};

struct ResultObj_14268cbf0 {
    uint8_t pad[0x30];
    ErrorBlock_14268cbf0 err;
};

struct HttpResp_14268cbf0 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_14268cbf0 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_14268cbf0* result;

    void OnHttpError(HttpResp_14268cbf0* resp);
};

extern "C" RawBody_14268cbf0* FUN_142682790(HttpResp_14268cbf0* resp, RawBody_14268cbf0* out);
extern "C" void FUN_142608120(RawBody_14268cbf0* body, FixedStr_14268cbf0* out);
extern "C" uint32_t FUN_142682670(HttpResp_14268cbf0* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_14268cbf0::OnHttpError(HttpResp_14268cbf0* resp) {
    RawBody_14268cbf0 rawBody;
    RawBody_14268cbf0* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_14268cbf0 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_14268cbf0 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_14268cbf0* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_14268cbf0* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_14268cbf0* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_14268cbf0*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_14268cbf0*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_14268cbf0
