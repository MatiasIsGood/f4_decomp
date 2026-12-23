// src/f4staging/f4blk_142680000_4_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142684ef0
namespace f4m_142684ef0 {
extern "C" {
extern void (*DAT_1465a34c0)(void*);
}

struct VccsUrlString {
    char* ptr;
    char* end;
    char* cap;
    uint64_t pad;
    char inlineBuf[0xFB0];

    ~VccsUrlString() {
        if (ptr) {
            DAT_1465a34c0(ptr);
            ptr = 0;
            end = 0;
            cap = 0;
        }
    }

    const char* c_str() const {
        return (cap == ptr) ? inlineBuf : ptr;
    }
};

VccsUrlString FUN_142685630(const void* a1);

struct _FUN_142684db0 {
    _FUN_142684db0(int method, const void* a2, const char* url, int a4, const void* a5, bool a6);
    virtual ~_FUN_142684db0();
};

class BaseHttpRequest {
public:
    void AddVCCSPlatform();
};

void FUN_14267e800(void* self);
void FUN_14267ebd0(void* self, const void* a1);
void FUN_14267e8f0(void* self);

namespace bnet {
namespace VCCS {
namespace Wallet {

// src: RTTI 0x142684ef0
class BalanceRequest : public _FUN_142684db0 {
public:
    virtual ~BalanceRequest();
    BalanceRequest(const void* a1, const void* a2, const void* a3, const void* a4, const void* a5);
};

BalanceRequest::BalanceRequest(const void* a1, const void* a2, const void* a3, const void* a4, const void* a5)
    : _FUN_142684db0(10, a2, FUN_142685630(a4).c_str(), 0, a5, false)
{
    (void)a3;
    FUN_14267e800(this);
    FUN_14267ebd0(this, a1);
    reinterpret_cast<BaseHttpRequest*>(this)->AddVCCSPlatform();
    FUN_14267e8f0(this);
}

}
}
}
}   // namespace f4m_142684ef0

// @f4 0x142684ff0
namespace f4m_142684ff0 {
extern void (*DAT_1465a34c0)(void* memory);

// src: BuildWalletBalancePath return type and the layout of its path storage.
class DynFixedString_142684670
{
public:
    ~DynFixedString_142684670()
    {
        if (heapBegin)
        {
            DAT_1465a34c0(heapBegin);
            heapBegin = 0;
            heapEnd = 0;
            heapCapacityEnd = 0;
        }
    }

    const char* c_str() const
    {
        return heapCapacityEnd == heapBegin ? inlineText : heapBegin;
    }

private:
    char* heapBegin;
    char* heapEnd;
    char* heapCapacityEnd;
    __declspec(align(16)) char inlineText[4016];
};

// src: Wallet balance path builder symbol.
DynFixedString_142684670 BuildWalletBalancePath(int walletId);

// src: HTTP request constructor symbol.
struct CbBase_142625850;

// src: Base HTTP request platform header symbol.
class BaseHttpRequest
{
public:
    virtual ~BaseHttpRequest();
    void AddVCCSPlatform();
};

namespace bnet
{
class HttpResponseInfo;

template <class T>
class UniquePtr;

template <class Result, class Response>
class Callback;

// src: HTTP request constructor symbol.
template <class ResponseCallback>
class HttpRequest : public BaseHttpRequest
{
public:
    HttpRequest(unsigned int method, const void* context, const void* path,
                unsigned int flags, const CbBase_142625850& callback, bool useCache);
    virtual ~HttpRequest();
};

namespace CCS
{
namespace Wallet
{
class Balance;
}
}

namespace VCCS
{
namespace Wallet
{
typedef HttpRequest<Callback<UniquePtr<CCS::Wallet::Balance>, HttpResponseInfo> > BalanceHttpRequest;

// src: RTTI and the wallet balance constructor overload.
class BalanceRequest : public BalanceHttpRequest
{
public:
    BalanceRequest(const void* requestOptions, const void* context, const void*,
                   int walletId, const CbBase_142625850& callback);
    virtual ~BalanceRequest();
};
}
}
}

void FUN_14267e800(BaseHttpRequest* request);
void FUN_14267ebd0(BaseHttpRequest* request, const void* requestOptions);
void FUN_14267e8f0(BaseHttpRequest* request);

// src: RTTI and the wallet balance constructor overload.
bnet::VCCS::Wallet::BalanceRequest::BalanceRequest(const void* requestOptions, const void* context,
                                                   const void*, int walletId,
                                                   const CbBase_142625850& callback)
    : BalanceHttpRequest(10, context, BuildWalletBalancePath(walletId).c_str(), 0, callback, false)
{
    FUN_14267e800(this);
    FUN_14267ebd0(this, requestOptions);
    AddVCCSPlatform();
    FUN_14267e8f0(this);
}
}   // namespace f4m_142684ff0
