// src/f4staging/f4blk_1426d0000_a_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <chrono>
#include <new>

// @f4 0x1426da050
namespace f4m_1426da050 {
// Small owning string with a 64-byte inline buffer, released through the allocator's free hook.
extern void (*DAT_1465a34c0)(void*);

struct JsonMessage
{
    char* m_begin;
    char* m_cur;
    char* m_end;
    size_t m_cap;
    char m_buf[64];

    JsonMessage() : m_begin(0), m_end(0), m_cap(0)
    {
        m_buf[0] = 0;
        m_cur = 0;
    }
    ~JsonMessage()
    {
        if (m_begin)
            DAT_1465a34c0(m_begin);
    }
    const char* c_str() const { return m_end != m_begin ? m_begin : m_buf; }
};

JsonMessage& FUN_1426c5b90(JsonMessage& message, const char* format, const char* arg);
int FUN_14269f8a0(void* json, const char* key, int* value);

struct JsonErrorSink
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void Error(const char* message);
};

struct JsonReader
{
    JsonErrorSink* m_errors;
    void* m_json;

    std::chrono::system_clock::time_point FUN_1426da050(const char* key);
};

// Reads a number of seconds from the JSON object and returns that long from now.
std::chrono::system_clock::time_point JsonReader::FUN_1426da050(const char* key)
{
    int seconds;
    if (FUN_14269f8a0(m_json, key, &seconds) == 0)
        return std::chrono::system_clock::now() + std::chrono::seconds(seconds);

    m_errors->Error(FUN_1426c5b90(JsonMessage(), "\"%s\" not found in Json", key).c_str());
    return std::chrono::system_clock::time_point();
}
}   // namespace f4m_1426da050

// @f4 0x1426da1c0
namespace f4m_1426da1c0 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_1426da1c0 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_1426da1c0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_1426da1c0 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_1426da1c0() : ptr(0), len(0) {}
    ~NetStringBase_1426da1c0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_1426da1c0 : NetStringBase_1426da1c0 {
    wchar_t buf[48];

    NetString48_1426da1c0(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_1426da1c0() {}
};

NetString2000_1426da1c0 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_1426da1c0& name, const NetString2000_1426da1c0& val);

struct HttpRequest_1426da1c0 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_1426da1c0::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_1426da1c0(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_1426da1c0

// @f4 0x1426da2a0
namespace f4m_1426da2a0 {
// src: RTTI 0x1426da2a0

extern void (*DAT_1465a34c0)(void*);
extern const char DAT_1430716d8[];
extern const char DAT_143078790[];

namespace bnet {

struct HttpResponse {
    uint8_t unk00[4];
    uint32_t status;
};

struct HandlerQueue {
    uint8_t unk00[0x10];
};

struct HandlerData;
struct RequestResult;
struct AuthBlock;
struct OptionalUInt;
struct ExternalAccountDescriptor;
struct CompositeRecord;

template <size_t N>
struct FixedString {
    char* begin;
    char* end;
    char* capacity;
    size_t length;
    char buffer[N];

    FixedString(const FixedString&);
    const char* c_str() const {
        return (capacity == begin) ? buffer : begin;
    }
    ~FixedString() {
        if (begin) {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            capacity = 0;
        }
    }
};

typedef FixedString<0x20> FixedStringPlatform;
typedef FixedString<0x28> FixedString48;
typedef FixedString<0x40> FixedString64;
typedef FixedString<0x80> FixedString128;

struct FixedStringToken {
    char* begin;
    char* end;
    char* capacity;
    size_t length;
    char buffer[0x7d0];

    FixedStringToken(FixedStringToken&& o);

    ~FixedStringToken() {
        if (begin) {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            capacity = 0;
        }
    }
};

struct String16 {
    void* data;
    uint64_t unk08;
    String16() : data(0), unk08(0) {}

    FixedString128 FUN_142634be0() const;
    FixedString64 FUN_1426a8430() const;
    FixedString48 FUN_1426c5290() const;
    FixedStringPlatform FUN_1426c5240() const;
    FixedStringToken FUN_142667920() const;
};

struct OptionalUInt {
    uint32_t value;
    uint8_t hasValue;
    uint8_t unk05[3];

    OptionalUInt() : hasValue(0) {}
    OptionalUInt(const OptionalUInt& other) {
        hasValue = other.hasValue;
        value = other.hasValue ? other.value : value;
    }
    OptionalUInt& operator=(const OptionalUInt& other) {
        if (other.hasValue) {
            new (&value) uint32_t(other.value);
            hasValue = 1;
        }
        return *this;
    }
    ~OptionalUInt() {
        if (hasValue)
            hasValue = 0;
    }
};

struct DateTime {
    int64_t ticks;
    DateTime() : ticks(0) {}
};

struct TextContext {
    void* handler;
    void* json;

    DateTime FUN_1426da050(const char* key) const;
    inline int64_t getTime(const char* key) const {
        DateTime d = FUN_1426da050(key);
        return d.ticks;
    }
};

struct AuthBlock {
    FixedStringToken token;
    int64_t timeToExpire;
    int64_t timeToRefresh;

    AuthBlock(FixedStringToken&& t, int64_t exp, int64_t ref)
        : token(static_cast<FixedStringToken&&>(t)), timeToExpire(exp), timeToRefresh(ref) {}
};

struct ExternalAccountDescriptor {
    uint8_t unk00[0x130];
    ExternalAccountDescriptor(const ExternalAccountDescriptor&);
    ~ExternalAccountDescriptor();
};

struct CompositeRecord {
    uint8_t unk00[0xa30];
    ~CompositeRecord();
};

struct RequestResult {
    HandlerData* data;
    uint64_t code;
    ~RequestResult();
};

struct HandlerData {
    uint8_t unk00[0x10];
    uint8_t ready;
    uint8_t unk11[7];
    HandlerQueue queue;
    uint8_t unk28[0xa18];
    void* token;

    inline void enqueue(const CompositeRecord& rec);
};

class SessionRefreshRequest {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual RequestResult OnResponse(HttpResponse* response);
    virtual RequestResult report(uint64_t code);
    virtual void unk28();
    virtual void log(const char* message);

    uint8_t m_unk08[0x22640];
    HandlerData* m_data;
    uint8_t unk22650[0x18];
    uint8_t m_flag;
};

} // namespace bnet

void FUN_1426da8a0(bnet::SessionRefreshRequest* handler, bnet::HttpResponse* response);
uint32_t FUN_142682670(bnet::HttpResponse* response);
void* FUN_142679c70(uint32_t status, uint32_t code);
bool FUN_142682e30(bnet::HttpResponse* response);
void* FUN_142682760(bnet::HttpResponse* response);
int FUN_14269fb10(void* json, const char* key, void** value);
int FUN_1426a0030(void* json, const char* key, bnet::String16* value);
bnet::OptionalUInt FUN_14264c610(const char* str);
bnet::ExternalAccountDescriptor FUN_1426c5310(
    bnet::FixedString64 sessionType,
    bnet::FixedStringPlatform platform,
    bnet::FixedString48 accountId,
    bnet::FixedString48 secondary);
bnet::ExternalAccountDescriptor FUN_1425febf0(const bnet::ExternalAccountDescriptor& src);
bnet::FixedStringToken* FUN_142667990(bnet::FixedStringToken* dst, bnet::FixedStringToken* src);
bnet::CompositeRecord FUN_1426d9d30(
    const bnet::AuthBlock& auth,
    bnet::OptionalUInt sessionType,
    bnet::ExternalAccountDescriptor accountInfo,
    bnet::FixedString48&& buid,
    bnet::FixedString48&& master,
    bnet::FixedString64&& username);
void FUN_1425ff4c0(bnet::HandlerQueue* queue, const bnet::CompositeRecord* record);
void FUN_1425ff040(bnet::CompositeRecord* record);
void FUN_1425df560(bnet::ExternalAccountDescriptor* desc);
bnet::RequestResult FUN_1426b9a50(bnet::HandlerData** dataSlot);

inline bnet::FixedStringToken::FixedStringToken(FixedStringToken&& o) {
    FUN_142667990(this, &o);
}

inline bnet::ExternalAccountDescriptor::~ExternalAccountDescriptor() {
    FUN_1425df560(this);
}

inline bnet::CompositeRecord::~CompositeRecord() {
    FUN_1425ff040(this);
}

inline void bnet::HandlerData::enqueue(const CompositeRecord& rec) {
    ready = 1;
    FUN_1425ff4c0(&queue, &rec);
}

bnet::RequestResult bnet::SessionRefreshRequest::OnResponse(bnet::HttpResponse* response)
{
    FUN_1426da8a0(this, response);
    uint32_t status = response->status;
    uint32_t code = FUN_142682670(response);
    void* token = FUN_142679c70(status, code);

    if (FUN_142682e30(response) && m_flag == 0) {
        if (token == 0)
            return report(0x1000000000000ull);
        return report(reinterpret_cast<uint64_t>(token));
    }

    void* platform;
    if (FUN_14269fb10(FUN_142682760(response), "platform.response", &platform)) {
        log("\"platform.response\" not found in Json");
        return report(0x2000000000005ull);
    }

    String16 sessionToken;
    if (FUN_1426a0030(platform, "session_token", &sessionToken)) {
        log("\"session_token\" not found in Json");
        return report(0x2000000000005ull);
    }

    String16 buidString;
    if (FUN_1426a0030(platform, "buid", &buidString)) {
        log("\"buid\" not found in Json");
        return report(0x2000000000005ull);
    }

    String16 masterString;
    FUN_1426a0030(platform, "master_account_id", &masterString);

    String16 usernameString;
    if (FUN_1426a0030(platform, "username", &usernameString)) {
        log("\"username\" not found in Json");
        return report(0x2000000000005ull);
    }

    int64_t expire;
    int64_t refresh;
    {
        TextContext textContext = { this, platform };
        expire = textContext.getTime("time_to_expire");
        if (expire == 0)
            return report(0x2000000000005ull);

        refresh = textContext.getTime("time_to_refresh");
        if (refresh == 0)
            return report(0x2000000000005ull);

        if (expire < refresh) {
            log(DAT_1430716d8);
            return report(0x2000000000006ull);
        }
    }

    OptionalUInt sessionType;
    {
        String16 sessionTypeString;
        if (FUN_1426a0030(platform, "session_type", &sessionTypeString) == 0) {
            sessionType = FUN_14264c610(sessionTypeString.FUN_142634be0().c_str());
        }
    }

    void* external;
    if (FUN_14269fb10(platform, "external_account", &external)) {
        log(DAT_143078790);
        return report(0x2000000000005ull);
    }

    String16 externalUsernameString;
    FUN_1426a0030(external, "external_username", &externalUsernameString);
    String16 externalPlatformString;
    FUN_1426a0030(external, "external_platform", &externalPlatformString);
    String16 externalAccountIdString;
    FUN_1426a0030(external, "external_account_id", &externalAccountIdString);
    String16 externalSecondaryString;
    FUN_1426a0030(external, "external_secondary_id", &externalSecondaryString);

    HandlerData** dataSlot = &m_data;
    (*dataSlot)->token = token;

    (*dataSlot)->enqueue(FUN_1426d9d30(
        AuthBlock(sessionToken.FUN_142667920(), expire, refresh),
        sessionType,
        FUN_1425febf0(FUN_1426c5310(
            externalUsernameString.FUN_1426a8430(),
            externalPlatformString.FUN_1426c5240(),
            externalAccountIdString.FUN_1426c5290(),
            externalSecondaryString.FUN_1426c5290())),
        buidString.FUN_1426c5290(),
        masterString.FUN_1426c5290(),
        usernameString.FUN_1426a8430()));

    return FUN_1426b9a50(dataSlot);
}
}   // namespace f4m_1426da2a0

// @f4 0x1426da8a0
namespace f4m_1426da8a0 {
struct FixedStr_1426da8a0;
extern "C" void FUN_1425fc510(FixedStr_1426da8a0* dst, const char* src, size_t len);

struct FixedStr_1426da8a0 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_1426da8a0& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_1426da8a0 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_1426da8a0 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_1426da8a0 msg;
    FixedStr_1426da8a0 detail;
};

struct ResultObj_1426da8a0 {
    uint8_t pad[0xa48];
    ErrorBlock_1426da8a0 err;
};

struct HttpResp_1426da8a0 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_1426da8a0 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_1426da8a0* result;

    void OnHttpError(HttpResp_1426da8a0* resp);
};

extern "C" RawBody_1426da8a0* FUN_142682790(HttpResp_1426da8a0* resp, RawBody_1426da8a0* out);
extern "C" void FUN_142608120(RawBody_1426da8a0* body, FixedStr_1426da8a0* out);
extern "C" uint32_t FUN_142682670(HttpResp_1426da8a0* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_1426da8a0::OnHttpError(HttpResp_1426da8a0* resp) {
    RawBody_1426da8a0 rawBody;
    RawBody_1426da8a0* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_1426da8a0 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_1426da8a0 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_1426da8a0* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_1426da8a0* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_1426da8a0* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_1426da8a0*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_1426da8a0*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_1426da8a0
