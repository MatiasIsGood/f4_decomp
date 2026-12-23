// src/f4staging/f4blk_142630000_8_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1426386b0
namespace f4m_1426386b0 {
struct CbBase_142638520;
extern void (*DAT_1465a34c0)(void*);
namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class C, unsigned N, bool Expand, bool Terminate, class Allocator>
class FixedString {
public:
    char* first;
    char* last;
    char* end;
    size_t length;
    C local[N];
    const char* Data() const { return end == first ? local : first; }
    ~FixedString() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }
};
}
typedef _detail::FixedString<char, 1024, true, true, StdAllocator<char> > UgcPath;
} }
namespace bnet { _impl::UgcPath GetUgcNotificationPath(int); }

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class UgcNotification;
typedef _impl::FixedVector<UgcNotification, 20, true, _impl::StdAllocator<UgcNotification> > Notifications;
typedef UniquePtr<Notifications> NotificationsCallbackValue;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<NotificationsCallbackValue,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_142638520&, bool);
    virtual ~HttpRequest();
    void FUN_14267e800();
    void FUN_14267e8f0();
    void FUN_14267eca0(const void* options, bool enabled);
};
typedef HttpRequest<Callback<NotificationsCallbackValue,HttpResponseInfo> > NotificationsRequestBase;
class UgcListNotificationRequest : public NotificationsRequestBase {
public:
    UgcListNotificationRequest(const void* options, const void* service, int kind, const CbBase_142638520& callback);
};

// src: bnet::UgcListNotificationRequest RTTI and the bound HTTP base constructor.
UgcListNotificationRequest::UgcListNotificationRequest(const void* options, const void* service, int kind, const CbBase_142638520& callback)
    : NotificationsRequestBase(6, service, GetUgcNotificationPath(kind).Data(), 0, callback, false)
{
    FUN_14267e800();
    FUN_14267e8f0();
    FUN_14267eca0(options, true);
}
}
}   // namespace f4m_1426386b0

// @f4 0x142638d80
namespace f4m_142638d80 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_142638d80 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_142638d80() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_142638d80 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_142638d80() : ptr(0), len(0) {}
    ~NetStringBase_142638d80() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_142638d80 : NetStringBase_142638d80 {
    wchar_t buf[48];

    NetString48_142638d80(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_142638d80() {}
};

NetString2000_142638d80 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_142638d80& name, const NetString2000_142638d80& val);

struct HttpRequest_142638d80 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_142638d80::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_142638d80(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_142638d80

// @f4 0x142638e60
namespace f4m_142638e60 {
struct BNetResponseData_142638e60;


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

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_142638e60;


struct BNetPayload_142638e60 {
    uint64_t f0;
    uint64_t f8;
    uint64_t f10;
    uint64_t f18;
    uint8_t rest[0x2800];
};

struct BNetScopedData_142638e60 {
    BNetPayload_142638e60* ptr;
    void (*deleter)(void*);

    BNetScopedData_142638e60(BNetPayload_142638e60* p);
    ~BNetScopedData_142638e60() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_142638e60 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData_142638e60 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_142638e60 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_142638e60 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_142638e60 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_142638e60* result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse_142638e60(BNetHttpResponse_142638e60* resp);
};

extern "C" {
extern void* (*DAT_1465a34b8)(size_t size);
void FUN_142639300(BNetHandler_142638e60* self, BNetHttpResponse_142638e60* resp);
uint32_t FUN_142682670(BNetHttpResponse_142638e60* resp);
uint64_t FUN_142679c70(uint32_t status, uint32_t sub);
bool FUN_142682e30(BNetHttpResponse_142638e60* resp);
void* FUN_142682760(BNetHttpResponse_142638e60* resp);
int FUN_14269fb10(void* json, const char* key, void** outNode);
__declspec(noalias) void FUN_142638220(BNetScopedData_142638e60* self, void* ptr) throw(...);
void FUN_1426af020(void* node, void* dst, uint64_t* errCode, BNetErrorBuf_142638e60* errBuf);
void FUN_1426383a0(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData_142638e60** src) throw(...);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    FUN_1426383a0(this, (BNetResponseData_142638e60**)&other);
}


inline BNetScopedData_142638e60::BNetScopedData_142638e60(BNetPayload_142638e60* p) {
    FUN_142638220(this, p);
}



static inline BNetPayload_142638e60* AllocPayload_142638e60() {
    void* mem = DAT_1465a34b8(sizeof(BNetPayload_142638e60));
    if (mem) {
        BNetPayload_142638e60* p = static_cast<BNetPayload_142638e60*>(mem);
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
bnet::UniquePtr<bnet::BaseCallback> BNetHandler_142638e60::HandleResponse_142638e60(BNetHttpResponse_142638e60* resp) {
    FUN_142639300(this, resp);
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

    BNetScopedData_142638e60 holder(AllocPayload_142638e60());
    uint64_t parseErr = 0;
    BNetErrorBuf_142638e60 errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    BNetPayload_142638e60* payload = holder.ptr;
    FUN_1426af020(node, payload, &parseErr, &errBuf);
    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }

    this->result->statusCode = errCode;
    BNetResponseData_142638e60* res = this->result;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    BNetPayload_142638e60* tmpPtr = res->data.ptr;
    res->data.ptr = payload;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    return *reinterpret_cast<bnet::UniquePtr<bnet::BaseCallback>*>(&this->result);
}
}   // namespace f4m_142638e60
