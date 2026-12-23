// src/f4staging/f4blk_142690000_3_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142693ca0
namespace f4m_142693ca0 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_142693ca0 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_142693ca0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_142693ca0 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_142693ca0() : ptr(0), len(0) {}
    ~NetStringBase_142693ca0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_142693ca0 : NetStringBase_142693ca0 {
    wchar_t buf[48];

    NetString48_142693ca0(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_142693ca0() {}
};

NetString2000_142693ca0 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_142693ca0& name, const NetString2000_142693ca0& val);

struct HttpRequest_142693ca0 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_142693ca0::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_142693ca0(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_142693ca0

// @f4 0x142693d80
namespace f4m_142693d80 {
struct BNetResponseData_142693d80;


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

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_142693d80;


struct BNetPayload_142693d80 {
    uint64_t f0;
    uint64_t f8;
    uint64_t f10;
    uint64_t f18;
    uint8_t rest[0x1568];
};

struct BNetScopedData_142693d80 {
    BNetPayload_142693d80* ptr;
    void (*deleter)(void*);

    BNetScopedData_142693d80(BNetPayload_142693d80* p);
    ~BNetScopedData_142693d80() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_142693d80 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetParseCtx_142693d80 {
    const char* name;
    void* json;
    uint64_t* errCode;
    BNetErrorBuf_142693d80* errBuf;
};
struct BNetResponseData_142693d80 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_142693d80 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_142693d80 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_142693d80 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_142693d80* result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse_142693d80(BNetHttpResponse_142693d80* resp);
};

extern "C" {
extern void* (*DAT_1465a34b8)(size_t size);
void FUN_142694310(BNetHandler_142693d80* self, BNetHttpResponse_142693d80* resp);
uint32_t FUN_142682670(BNetHttpResponse_142693d80* resp);
uint64_t FUN_142679c70(uint32_t status, uint32_t sub);
bool FUN_142682e30(BNetHttpResponse_142693d80* resp);
void* FUN_142682760(BNetHttpResponse_142693d80* resp);
int FUN_14269fb10(void* json, const char* key, void** outNode);
extern uint8_t DAT_1426d3be0;
__declspec(noalias) void FUN_1426929d0(BNetScopedData_142693d80* self, void* ptr) throw(...);
void FUN_142692850(BNetParseCtx_142693d80* ctx, const char* key, void* converter, void* dst, bool flag);
void FUN_142692d60(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData_142693d80** src) throw(...);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    FUN_142692d60(this, (BNetResponseData_142693d80**)&other);
}


inline BNetScopedData_142693d80::BNetScopedData_142693d80(BNetPayload_142693d80* p) {
    FUN_1426929d0(this, p);
}



static inline BNetPayload_142693d80* AllocPayload_142693d80() {
    void* mem = DAT_1465a34b8(sizeof(BNetPayload_142693d80));
    if (mem) {
        BNetPayload_142693d80* p = static_cast<BNetPayload_142693d80*>(mem);
        p->f0 = 0;
        p->f8 = 0;
        p->f10 = 0;
        p->f18 = 0;
        return p;
    }
    return 0;
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
bnet::UniquePtr<bnet::BaseCallback> BNetHandler_142693d80::HandleResponse_142693d80(BNetHttpResponse_142693d80* resp) {
    FUN_142694310(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = FUN_142682670(resp);
    uint64_t errCode = FUN_142679c70(status, sub);
    if (FUN_142682e30(resp)) {
        return this->MakeError(errCode);
    }

    BNetScopedData_142693d80 holder(AllocPayload_142693d80());
    uint64_t parseErr = 0;
    BNetErrorBuf_142693d80 errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    void* json = FUN_142682760(resp);
    BNetParseCtx_142693d80 ctx;
    ctx.name = "ConvertMessageList";
    ctx.json = json;
    ctx.errCode = &parseErr;
    ctx.errBuf = &errBuf;
    BNetPayload_142693d80* payload = holder.ptr;
    FUN_142692850(&ctx, "platform.response", &DAT_1426d3be0, payload, false);
    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }

    this->result->statusCode = errCode;
    BNetResponseData_142693d80* res = this->result;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    BNetPayload_142693d80* tmpPtr = res->data.ptr;
    res->data.ptr = payload;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    return *reinterpret_cast<bnet::UniquePtr<bnet::BaseCallback>*>(&this->result);
}
}   // namespace f4m_142693d80
