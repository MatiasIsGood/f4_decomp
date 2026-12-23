// src/f4staging/f4blk_142620000_9_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142629a10
namespace f4m_142629a10 {
struct CbBase_1426293e0;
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
namespace bnet { _impl::UgcPath FUN_14262a020(const char*); }

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class UgcContent;
typedef UniquePtr<UgcContent> UgcContentCallbackValue;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<UgcContentCallbackValue,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_1426293e0&, bool);
    virtual ~HttpRequest();
    void FUN_14267e950();
    void FUN_14267e800();
    void FUN_14267e8f0();
    void FUN_14267eca0(const void* options, bool enabled);
};
typedef HttpRequest<Callback<UgcContentCallbackValue,HttpResponseInfo> > UgcContentRequestBase;
class UgcContentRequest : public UgcContentRequestBase {
public:
    UgcContentRequest(const void* options, const void* service, const char* contentId, const CbBase_1426293e0& callback);
};

// src: bnet::UgcContentRequest RTTI and the bound HTTP base constructor.
UgcContentRequest::UgcContentRequest(const void* options, const void* service, const char* contentId, const CbBase_1426293e0& callback)
    : UgcContentRequestBase(6, service, FUN_14262a020(contentId).Data(), 0, callback, false)
{
    FUN_14267e800();
    FUN_14267e8f0();
    FUN_14267eca0(options, true);
    FUN_14267e950();
}
}
}   // namespace f4m_142629a10

// @f4 0x142629ce0
namespace f4m_142629ce0 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_142629ce0 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_142629ce0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_142629ce0 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_142629ce0() : ptr(0), len(0) {}
    ~NetStringBase_142629ce0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_142629ce0 : NetStringBase_142629ce0 {
    wchar_t buf[48];

    NetString48_142629ce0(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_142629ce0() {}
};

NetString2000_142629ce0 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_142629ce0& name, const NetString2000_142629ce0& val);

struct HttpRequest_142629ce0 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_142629ce0::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_142629ce0(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_142629ce0

// @f4 0x142629dc0
namespace f4m_142629dc0 {
struct BNetResponseData_142629dc0;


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

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_142629dc0;


extern "C" void* (*DAT_1465a34b8)(size_t size);
extern "C" const char DAT_143053c58[];   // "platform.response.content"
extern "C" const char DAT_143053c78[];   // the not-found message

// The parsed content payload (0xbfe0 bytes) with its own constructor (0x142629670).
struct BNetPayload_142629670 {
    BNetPayload_142629670();
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    uint8_t data[0xbfe0];
};
typedef BNetPayload_142629670 BNetPayload_142629670;

struct BNetScopedData_142629dc0 {
    BNetPayload_142629670* ptr;
    void (*deleter)(void*);

    BNetScopedData_142629dc0(BNetPayload_142629670* p);
    ~BNetScopedData_142629dc0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_142629dc0 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData_142629dc0 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_142629dc0 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_142629dc0 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_142629dc0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_142629dc0* result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse_142629dc0(BNetHttpResponse_142629dc0* resp);
};

extern "C" {
void FUN_14262a160(BNetHandler_142629dc0* self, BNetHttpResponse_142629dc0* resp);
uint32_t FUN_142682670(BNetHttpResponse_142629dc0* resp);
uint64_t FUN_142679c70(uint32_t status, uint32_t sub);
bool FUN_142682e30(BNetHttpResponse_142629dc0* resp);
void* FUN_142682760(BNetHttpResponse_142629dc0* resp);
int FUN_14269fb10(void* json, const char* key, void** outNode);
__declspec(noalias) void FUN_142629170(BNetScopedData_142629dc0* self, void* ptr) throw(...);
void FUN_1426ad610(void* node, bool flag, void* dst, uint64_t* errCode, BNetErrorBuf_142629dc0* errBuf);
void FUN_1426292e0(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData_142629dc0** src) throw(...);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    FUN_1426292e0(this, (BNetResponseData_142629dc0**)&other);
}


inline BNetScopedData_142629dc0::BNetScopedData_142629dc0(BNetPayload_142629670* p) {
    FUN_142629170(this, p);
}



// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name (0x142629dc0: the content-key sibling of 0x14263d7c0)
bnet::UniquePtr<bnet::BaseCallback> BNetHandler_142629dc0::HandleResponse_142629dc0(BNetHttpResponse_142629dc0* resp) {
    FUN_14262a160(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = FUN_142682670(resp);
    uint64_t errCode = FUN_142679c70(status, sub);
    if (FUN_142682e30(resp)) {
        return this->MakeError(errCode);
    }

    void* node;
    if (FUN_14269fb10(FUN_142682760(resp), DAT_143053c58, &node) != 0) {
        this->LogError(DAT_143053c78);
        return this->MakeError(0x2000000000005ULL);
    }

    uint64_t parseErr = 0;
    BNetScopedData_142629dc0 holder(new (DAT_1465a34b8(sizeof(BNetPayload_142629670))) BNetPayload_142629670);
    BNetErrorBuf_142629dc0 errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    BNetPayload_142629670* payload = holder.ptr;
    FUN_1426ad610(node, false, payload, &parseErr, &errBuf);
    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }

    this->result->statusCode = errCode;
    BNetResponseData_142629dc0* res = this->result;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    BNetPayload_142629670* tmpPtr = res->data.ptr;
    res->data.ptr = payload;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    return *reinterpret_cast<bnet::UniquePtr<bnet::BaseCallback>*>(&this->result);
}
}   // namespace f4m_142629dc0
