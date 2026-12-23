// src/f4staging/f4blk_142650000_6_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142656110
namespace f4m_142656110 {
struct CbBase_142625850;
struct RequestOptions;

extern const char* DAT_1438b9908;
extern void (*DAT_1465a34c0)(void*);

namespace bnet {

enum Platform
{
};

class HttpResponseInfo;

template <class RESULT, class INFO>
class Callback;

// A request path built on the stack with an inline buffer; frees its heap block when it has one.
class Request
{
public:
    ~Request()
    {
        if (pBegin)
        {
            DAT_1465a34c0(pBegin);
            pBegin = 0;
            pCapacity = 0;
            pEnd = 0;
        }
    }
    const char* c_str() const { return pEnd == pBegin ? InlineData : pBegin; }

    char* pBegin;            // 0x00
    char* pCapacity;         // 0x08
    char* pEnd;              // 0x10
    void* pAllocator;        // 0x18
    char InlineData[0xfb0];  // 0x20
};

Request MakePlatformRequest(const char* apPath, Platform aePlatform);

class BaseHttpRequest
{
public:
    virtual ~BaseHttpRequest();
};

template <class CALLBACK>
class HttpRequest : public BaseHttpRequest
{
public:
    HttpRequest(unsigned int auiMethod, const void* apContext, const void* apPath, unsigned int auiFlags, const CbBase_142625850& arCallback, bool abFlag);
    virtual ~HttpRequest();

    unsigned char Data[0x48];
};

class IsAccountLinkableRequest : public HttpRequest<Callback<bool, HttpResponseInfo> >
{
public:
    IsAccountLinkableRequest(const void* apContext, const RequestOptions* apOptions, Platform aePlatform, const void* apUnused, const CbBase_142625850& arCallback);

    void FUN_14267e850();
    void FUN_14267e8f0();
    void FUN_14267ebd0(const RequestOptions* apOptions);
    void FUN_14267e7b0();
};

// src: RTTI 0x142656110 (vftable ??_7IsAccountLinkableRequest@bnet@@6B@; base ctor and MakePlatformRequest from their decorated names)
IsAccountLinkableRequest::IsAccountLinkableRequest(const void* apContext, const RequestOptions* apOptions, Platform aePlatform, const void* apUnused, const CbBase_142625850& arCallback)
    : HttpRequest<Callback<bool, HttpResponseInfo> >(1, apContext, MakePlatformRequest(DAT_1438b9908, aePlatform).c_str(), 0, arCallback, false)
{
    FUN_14267e850();
    FUN_14267e8f0();
    FUN_14267ebd0(apOptions);
    FUN_14267e7b0();
}

}
}   // namespace f4m_142656110

// @f4 0x1426562e0
namespace f4m_1426562e0 {
struct BNetResponseData_1426562e0;

struct BNetResultPtr_1426562e0 {
    void* ptr;
    void* pad;
    BNetResultPtr_1426562e0(const BNetResultPtr_1426562e0& other);
    ~BNetResultPtr_1426562e0();
};

extern "C" {
extern void (*DAT_1465a34c0)(void* ptr);
}

struct BNetParsed_1426562e0 {
    const char* p0;
    uint64_t pad08;
    const char* p10;
    uint64_t pad18;
    char buf20[0x80];
    ~BNetParsed_1426562e0() {
        if (p0) {
            DAT_1465a34c0((void*)p0);
        }
    }
    const char* CStr() const {
        if (p10 == p0) {
            return buf20;
        }
        return p0;
    }
};

struct BNetJsonVal_1426562e0 {
    uint64_t f0;
    uint64_t f8;
    BNetJsonVal_1426562e0() : f0(0), f8(0) {}
    BNetParsed_1426562e0 FUN_142634be0() throw(...);
};

struct BNetResponseData_1426562e0 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t canLink;
};

struct BNetHttpResponse_1426562e0 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_1426562e0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual BNetResultPtr_1426562e0 MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_1426562e0* result;

    BNetResultPtr_1426562e0 HandleResponse_1426562e0(BNetHttpResponse_1426562e0* resp);
};

extern "C" {
void __fastcall FUN_14264ce70(BNetHandler_1426562e0* self, BNetHttpResponse_1426562e0* resp);
uint32_t __fastcall FUN_142682670(BNetHttpResponse_1426562e0* resp);
uint64_t __fastcall FUN_142679c70(uint32_t status, uint32_t sub);
bool __fastcall FUN_142682e30(BNetHttpResponse_1426562e0* resp);
void* __fastcall FUN_142682760(BNetHttpResponse_1426562e0* resp);
int __fastcall FUN_14269f780(void* json, const char* key, uint8_t* outBool);
int __fastcall FUN_1426a0030(void* json, const char* key, BNetJsonVal_1426562e0* outVal);
void __fastcall FUN_14264c720(BNetResultPtr_1426562e0* out, BNetResponseData_1426562e0** src) throw(...);
}

inline BNetResultPtr_1426562e0::BNetResultPtr_1426562e0(const BNetResultPtr_1426562e0& other) {
    FUN_14264c720(this, (BNetResponseData_1426562e0**)&other);
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
BNetResultPtr_1426562e0 BNetHandler_1426562e0::HandleResponse_1426562e0(BNetHttpResponse_1426562e0* resp) {
    FUN_14264ce70(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = FUN_142682670(resp);
    uint64_t errCode = FUN_142679c70(status, sub);
    if (FUN_142682e30(resp)) {
        return this->MakeError(errCode);
    }

    BNetResponseData_1426562e0* initRes = this->result;
    initRes->hasData = 1;
    initRes->canLink = 0;
    uint8_t canLink = 0;
    if (FUN_14269f780(FUN_142682760(resp), "can_link", &canLink) != 0) {
        this->LogError("\"can_link\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }

    BNetJsonVal_1426562e0 val;
    if (FUN_1426a0030(FUN_142682760(resp), "message", &val) == 0) {
        this->LogError(val.FUN_142634be0().CStr());
    }

    BNetResponseData_1426562e0* res = this->result;
    res->hasData = 1;
    res->canLink = canLink;
    return *reinterpret_cast<BNetResultPtr_1426562e0*>(&this->result);
}
}   // namespace f4m_1426562e0
