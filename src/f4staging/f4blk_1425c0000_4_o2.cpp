// src/f4staging/f4blk_1425c0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "MemoryManager.h"
#include <chrono>
#include <new>
#include <memory>
#include <type_traits>

// @f4 0x1425c4010
namespace f4m_1425c4010 {
extern "C" bool FUN_1425b28d0(void* self, uint8_t flag);

struct FUN_14257cca0_Struct {
    uint8_t* unk00;
    void* unk08;
};

extern "C" bool FUN_1425c4010(FUN_14257cca0_Struct* self)
{
    uint8_t* p = self->unk00;
    if (p != nullptr && p[0xA] != 0) {
        void* q = self->unk08;
        if (q != nullptr && FUN_1425b28d0(q, 1)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1425c4010

// @f4 0x1425c4160
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425c4160 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_143048418[];
extern void* DAT_143048450[];
extern void* DAT_14303b380[];
}
extern bool FUN_1425b28d0(const void* acctMgr, bool flag);
extern void FUN_1425c8860();
extern void FUN_141b0f450(void* mgr, uint32_t* state);
extern void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool aligned);
extern void FUN_1425ada40(void* dstOp, void* srcOp);
extern void FUN_141b41ca0(void* str);
extern void FUN_1425d8bb0(void* dstFn, void* srcFn);
extern bool FUN_142576fb0(void* platform, uint64_t reqId, void* req);
extern void FUN_1425c31e0(uint64_t reqId, const char* name);
extern void FUN_142597100(void* op);

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSCreation;

typedef std::function<void(BNetResult, uint64_t, const BSCreation&)> Fn_1425c4160;

struct AsyncOp_1425c4160 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_1425c4160() {}
    AsyncOp_1425c4160(const AsyncOp_1425c4160& o) { FUN_1425ada40(this, (void*)&o); }
    ~AsyncOp_1425c4160() { FUN_142597100(this); }
};

struct CallbackSub_1425c4160 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_1425c4160() : m00(0), m08(0) {}
};

struct BaseCallback_1425c4160 {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    void* m18;
    void (*m20)(void*);
    void* m28;
    int32_t m30;
    int32_t m34;
    uint64_t pad38;
    CallbackSub_1425c4160 s1;
    uint8_t pad48[0x200];
    CallbackSub_1425c4160 s2;
    uint8_t pad258[0x1f8];

    BaseCallback_1425c4160()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    ~BaseCallback_1425c4160() { vtbl = DAT_143038348; }
};

struct MidCallback_1425c4160 : public BaseCallback_1425c4160 {
    ~MidCallback_1425c4160() {
        vtbl = DAT_14303b380;
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind_1425c4160 : public MidCallback_1425c4160 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_1425c4160(void* obj, void (*handler)()) : MidCallback_1425c4160() {
        vtbl = DAT_143048418;
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_1425c4160 {
    const char* pData;
    BSFixedString_1425c4160() { FUN_141b41ca0(this); }
};

struct BSAsyncRequestBase_1425c4160 {
    void* vtbl;
    AsyncOp_1425c4160 kOp;
    int64_t iTimestamp;
    BSFixedString_1425c4160 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_1425c4160(const AsyncOp_1425c4160& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_1425c4160() {}
};

struct BSAsyncRequest_1425c4160 : public BSAsyncRequestBase_1425c4160 {
    Fn_1425c4160 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_1425c4160&& SetVtbl(Fn_1425c4160&& arCb) { vtbl = DAT_143048450; return std::move(arCb); }
    BSAsyncRequest_1425c4160(const AsyncOp_1425c4160& arOp, Fn_1425c4160&& arCb)
        : BSAsyncRequestBase_1425c4160(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_1425c4160 { uint8_t pad00[0x0a]; uint8_t bInitialized; };

}

typedef BSPlatform::CallbackBind_1425c4160 CallbackBind_t;
typedef BSPlatform::Fn_1425c4160 Fn_t;
extern BSPlatform::AsyncOp_1425c4160 FUN_1425e3860(void* sess, const char* apId, const BSPlatform::BaseCallback_1425c4160& cb);

namespace BSPlatform {

struct AccountMgr_1425c4160 { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct BSCreationClubManager {
    Platform_1425c4160* pPlatform;
    AccountMgr_1425c4160* pAccountMgr;
    uint64_t FUN_1425c4160(const char* apId, Fn_t aCallback);
};

uint64_t BSCreationClubManager::FUN_1425c4160(const char* apId, Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && FUN_1425b28d0(pAccountMgr, true) && apId && *apId) {
        AsyncOp_1425c4160 op = FUN_1425e3860(pAccountMgr->GetSession(), apId, CallbackBind_t(this, (void(*)())FUN_1425c8860));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_1425c4160* pReq = new BSAsyncRequest_1425c4160(op, std::move(aCallback));
            FUN_142576fb0(pPlatform, uiReqId, pReq);
            FUN_1425c31e0(uiReqId, "bnet::Ugc::GetDetailedContent");
        }
    }
    return uiReqId;
}

}
}   // namespace f4m_1425c4160
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425c43d0
namespace f4m_1425c43d0 {
extern unsigned char DAT_143048978[];

bool FUN_1425b28d0(const void*, bool);
__int64 FUN_1425c4480(__int64, __int64, __int64);
void FUN_142577120(__int64, __int64);

int FUN_1425c43d0(__int64 a0, __int64 a1)
{
    __int64 lframe[4];
    __int64 parent;
    __int64 acct;
    __int64 request;
    int eresult;

    try
    {
        eresult = 4;
        parent = *(__int64*)a0;
        if (parent != 0)
        {
            if (*(unsigned char*)(parent + 0xa) != 0)
            {
                acct = *(__int64*)(a0 + 8);
                if (acct != 0)
                {
                    if (FUN_1425b28d0((const void*)acct, true))
                    {
                        lframe[0] = (__int64)DAT_143048978;
                        lframe[1] = (__int64)&eresult;
                        lframe[3] = (__int64)&lframe[0];
                        request = FUN_1425c4480(a0, a1, (__int64)&lframe[0]);
                        if (request != -1)
                        {
                            FUN_142577120(*(__int64*)a0, request);
                            return eresult;
                        }
                        return 2;
                    }
                }
            }
        }
        return 7;
    }
    catch (...)
    {
        throw;
    }
}
}   // namespace f4m_1425c43d0

// @f4 0x1425c4480
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425c4480 {
// src: PC_PDB_2019 0x1425c4480
#define _VARIADIC_MAX 10

class BSFixedString {
public:
  BSFixedString();
  ~BSFixedString();
  void* pData;
};

namespace bnet_std {
struct void_t {};
}

namespace bnet {

enum BNetError : unsigned long long { BNET_OK = 0 };

namespace _impl {

class AsyncOperation;

template <class T, class E>
class Observable {};

template <class T>
class Observer {
public:
  ~Observer() { Release(); }
  void Release();
};

}

template <size_t N>
class FixedString {
public:
  FixedString() : uiSize(0) { cData[0] = 0; }

  size_t uiSize;
  char cData[N];
};

class BaseCallback {
public:
  BaseCallback() : iHandle(-1), bFlag(false) {}
  virtual ~BaseCallback() {}

  long long iHandle;  // 0x08
  bool bFlag;         // 0x10
};

class HttpResponseInfo {
public:
  HttpResponseInfo() : pData(0), iStatus(-1), iCode(-1) {}

  void* pData;                 // 0x00
  int iStatus;                 // 0x08
  int iCode;                   // 0x0C
  void* pUnk10;                // 0x10
  FixedString<0x208> strUrl;   // 0x18
  FixedString<0x200> strBody;  // 0x228
};

template <class T>
class UniquePtr {
public:
  UniquePtr() : pPtr(0), pDeleter(0) {}
  ~UniquePtr() {
    if (pDeleter)
      pDeleter(pPtr);
    pPtr = 0;
  }

  T* pPtr;
  void (*pDeleter)(T*);
};

template <class T, class R>
class Callback : public BaseCallback {
public:
  typedef T Result;

  virtual ~Callback() {}

  T result;  // 0x18
  R info;
};

template <class R>
class Callback<bnet_std::void_t, R> : public BaseCallback {
public:
  typedef bnet_std::void_t Result;

  virtual ~Callback() {}

  R info;  // 0x18
};

namespace VCCS {
namespace Wallet {
class PurchaseResult;
}
}

template <class T>
struct ArrayView {
  ArrayView(const T* apData, size_t auiSize) : pData(apData), uiSize(auiSize) {}

  const T* pData;
  size_t uiSize;
};

template <class TCallback, class T>
class CallbackBind : public TCallback {
public:
  typedef void (T::*Function)(uint64_t, typename TCallback::Result&&, BNetError, const HttpResponseInfo&);

  CallbackBind(T* apObject, Function apFunction) : pObject(apObject), pFunction(apFunction) {}
  virtual void Call();

  T* pObject;
  Function pFunction;
};

}

class AsyncProxy_FUN_1425ada40
    : public bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> > {
public:
  AsyncProxy_FUN_1425ada40(const AsyncProxy_FUN_1425ada40& aOther);

  char pad00[0x18];
  uint64_t uiId;
};

AsyncProxy_FUN_1425ada40 FUN_1426116c0(void* apAccount, uint32_t auiPrice, bnet::ArrayView<const char*> aCurrencies,
                                       bnet::BaseCallback& aCallback);
const char* FUN_14259f540();

namespace BSPlatform {

enum BNetResult { BNETRESULT_OK = 0 };

class BSAsyncRequestBase {
public:
  BSAsyncRequestBase(const AsyncProxy_FUN_1425ada40& aOperation) : operation(aOperation), iTimeSent(0), uiUnk38(0) {
    iTimeSent = std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::system_clock::now().time_since_epoch())
                    .count();
  }
  virtual ~BSAsyncRequestBase();

  static __forceinline void* operator new(size_t aSize) {
    return MemoryManager::Instance().Allocate(aSize, 0, false);
  }
  static void operator delete(void* apMemory);

  AsyncProxy_FUN_1425ada40 operation;  // 0x08
  long long iTimeSent;      // 0x28
  BSFixedString strName;    // 0x30
  uint32_t uiUnk38;         // 0x38
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  BSAsyncRequest(const AsyncProxy_FUN_1425ada40& aOperation, T&& aCallback)
      : BSAsyncRequestBase(aOperation), callback(std::move(aCallback)) {}
  virtual ~BSAsyncRequest() {}

  T callback;  // 0x40
};

class BSBethesdaPlatform {
public:
  char pad00[0xa];
  bool bInitialized;  // 0x0A

private:
  friend class BSCreationClubManager;
  bool AddRequest(uint64_t auiId, BSAsyncRequestBase* apRequest);
};

class BSBNetLogger {
public:
  static void SubmitRequestForLogging(uint64_t auiId, const char* apName);
};

class BSBNetAccountManager {
public:
  bool IsLoggedIn(bool abRefresh) const;
  void* GetAccount() const { return pAccount; }

  void* pUnk00;    // 0x00
  void* pUnk08;    // 0x08
  void* pAccount;  // 0x10
};

class BSCreation {
public:
  char pad00[0xf4];
  uint32_t uiPrice;  // 0xF4
};

class BSCreationClubManager {
public:
  typedef std::function<void(BNetResult, uint64_t)> PurchaseCallback;
  typedef bnet::UniquePtr<bnet::VCCS::Wallet::PurchaseResult> ResultPtr;

  uint64_t PurchaseCreationAsync(const BSCreation& arCreation, PurchaseCallback aCallback);

  BSBethesdaPlatform* pPlatform;         // 0x00
  BSBNetAccountManager* pAccountManager; // 0x08

private:
  void OnPurchaseCreation(uint64_t auiId, ResultPtr&& aResult, bnet::BNetError aeError,
                          const bnet::HttpResponseInfo& aResponse);
};

uint64_t BSCreationClubManager::PurchaseCreationAsync(const BSCreation& arCreation, PurchaseCallback aCallback) {
  uint64_t uiRequest = static_cast<uint64_t>(-1);
  if (pPlatform && pPlatform->bInitialized && pAccountManager && pAccountManager->IsLoggedIn(true) &&
      arCreation.uiPrice > 0) {
    const char* pCurrency = FUN_14259f540();
    AsyncProxy_FUN_1425ada40 asyncProxy = FUN_1426116c0(
        pAccountManager->GetAccount(), arCreation.uiPrice, bnet::ArrayView<const char*>(&pCurrency, 1),
        bnet::CallbackBind<bnet::Callback<ResultPtr, bnet::HttpResponseInfo>, BSCreationClubManager>(
            this, &BSCreationClubManager::OnPurchaseCreation));
    uiRequest = asyncProxy.uiId;
    if (uiRequest != static_cast<uint64_t>(-1)) {
      pPlatform->AddRequest(uiRequest, new BSAsyncRequest<PurchaseCallback>(asyncProxy, std::move(aCallback)));
      BSBNetLogger::SubmitRequestForLogging(uiRequest, "bnet::VCCS::Wallet::Purchase");
    }
  }
  return uiRequest;
}

}
}   // namespace f4m_1425c4480
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425c4820
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425c4820 {
// src: PC_PDB_2019 0x1425c4820
#define _VARIADIC_MAX 10

class BSFixedString {
public:
  BSFixedString();
  ~BSFixedString();
  void* pData;
};

namespace bnet_std {
struct void_t {};
}

namespace bnet {

enum BNetError : unsigned long long { BNET_OK = 0 };

namespace _impl {

class AsyncOperation;

template <class T, class E>
class Observable {};

template <class T>
class Observer {
public:
  ~Observer() { Release(); }
  void Release();
};

}

template <size_t N>
class FixedString {
public:
  FixedString() : uiSize(0) { cData[0] = 0; }

  size_t uiSize;
  char cData[N];
};

class BaseCallback {
public:
  BaseCallback() : iHandle(-1), bFlag(false) {}
  virtual ~BaseCallback() {}

  long long iHandle;  // 0x08
  bool bFlag;         // 0x10
};

class HttpResponseInfo {
public:
  HttpResponseInfo() : pData(0), iStatus(-1), iCode(-1) {}

  void* pData;                 // 0x00
  int iStatus;                 // 0x08
  int iCode;                   // 0x0C
  void* pUnk10;                // 0x10
  FixedString<0x208> strUrl;   // 0x18
  FixedString<0x200> strBody;  // 0x228
};

template <class T>
class UniquePtr {
public:
  UniquePtr() : pPtr(0), pDeleter(0) {}
  ~UniquePtr() {
    if (pDeleter)
      pDeleter(pPtr);
    pPtr = 0;
  }

  T* pPtr;
  void (*pDeleter)(T*);
};

template <class T, class R>
class Callback : public BaseCallback {
public:
  typedef T Result;

  virtual ~Callback() {}

  T result;  // 0x18
  R info;
};

namespace VCCS {
namespace Wallet {
class Balance;
}
}

template <class TCallback, class T>
class CallbackBind : public TCallback {
public:
  typedef void (T::*Function)(uint64_t, typename TCallback::Result&&, BNetError, const HttpResponseInfo&);

  CallbackBind(T* apObject, Function apFunction) : pObject(apObject), pFunction(apFunction) {}
  virtual void Call();

  T* pObject;
  Function pFunction;
};

}

class AsyncProxy_FUN_1425ada40
    : public bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> > {
public:
  AsyncProxy_FUN_1425ada40(const AsyncProxy_FUN_1425ada40& aOther);

  char pad00[0x18];
  uint64_t uiId;
};

AsyncProxy_FUN_1425ada40 FUN_1426112b0(void* apAccount, const char* apCurrency, bnet::BaseCallback& aCallback);
const char* FUN_14259f550();

namespace BSPlatform {

enum BNetResult { BNETRESULT_OK = 0 };

class BSAsyncRequestBase {
public:
  BSAsyncRequestBase(const AsyncProxy_FUN_1425ada40& aOperation) : operation(aOperation), iTimeSent(0), uiUnk38(0) {
    iTimeSent = std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::system_clock::now().time_since_epoch())
                    .count();
  }
  virtual ~BSAsyncRequestBase();

  static __forceinline void* operator new(size_t aSize) {
    return MemoryManager::Instance().Allocate(aSize, 0, false);
  }
  static void operator delete(void* apMemory);

  AsyncProxy_FUN_1425ada40 operation;  // 0x08
  long long iTimeSent;      // 0x28
  BSFixedString strName;    // 0x30
  uint32_t uiUnk38;         // 0x38
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  BSAsyncRequest(const AsyncProxy_FUN_1425ada40& aOperation, T&& aCallback)
      : BSAsyncRequestBase(aOperation), callback(std::move(aCallback)) {}
  virtual ~BSAsyncRequest() {}

  T callback;  // 0x40
};

class BSBethesdaPlatform {
public:
  char pad00[0xa];
  bool bInitialized;  // 0x0A

private:
  friend class BSCreationClubManager;
  bool AddRequest(uint64_t auiId, BSAsyncRequestBase* apRequest);
};

class BSBNetLogger {
public:
  static void SubmitRequestForLogging(uint64_t auiId, const char* apName);
};

class BSBNetAccountManager {
public:
  bool IsLoggedIn(bool abRefresh) const;
  void* GetAccount() const { return pAccount; }

  void* pUnk00;    // 0x00
  void* pUnk08;    // 0x08
  void* pAccount;  // 0x10
};

class BSCreationClubManager {
public:
  typedef std::function<void(BNetResult, uint64_t, int)> BalanceCallback;
  typedef bnet::UniquePtr<bnet::VCCS::Wallet::Balance> BalancePtr;

  uint64_t GetWalletBalanceAsync(BalanceCallback aCallback);

  BSBethesdaPlatform* pPlatform;         // 0x00
  BSBNetAccountManager* pAccountManager; // 0x08

private:
  void OnGetWalletBalance(uint64_t auiId, BalancePtr&& aResult, bnet::BNetError aeError,
                          const bnet::HttpResponseInfo& aResponse);
};

uint64_t BSCreationClubManager::GetWalletBalanceAsync(BalanceCallback aCallback) {
  uint64_t uiRequest = static_cast<uint64_t>(-1);
  if (pPlatform && pPlatform->bInitialized && pAccountManager && pAccountManager->IsLoggedIn(true)) {
    AsyncProxy_FUN_1425ada40 asyncProxy = FUN_1426112b0(
        pAccountManager->GetAccount(), FUN_14259f550(),
        bnet::CallbackBind<bnet::Callback<BalancePtr, bnet::HttpResponseInfo>, BSCreationClubManager>(
            this, &BSCreationClubManager::OnGetWalletBalance));
    uiRequest = asyncProxy.uiId;
    if (uiRequest != static_cast<uint64_t>(-1)) {
      pPlatform->AddRequest(uiRequest, new BSAsyncRequest<BalanceCallback>(asyncProxy, std::move(aCallback)));
      BSBNetLogger::SubmitRequestForLogging(uiRequest, "bnet::VCCS::Wallet::GetBalance");
    }
  }
  return uiRequest;
}

}
}   // namespace f4m_1425c4820
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425c4a80
namespace f4m_1425c4a80 {
// src: PC_PDB_2019 0x1425c4a80

namespace BSPlatform {
enum BNetResult { BNetResult_Success = 0, BNetResult_Error = 1, BNetResult_Cancelled = 2, BNetResult_Failed = 7 };
struct BSBethesdaPlatform;
struct BSBNetAccountManager;
struct BSCreationClubManager;
}

extern "C" const void* const DAT_1430489f8;
extern "C" bool FUN_1425b28d0(void* accountManager, bool b) throw(...);
extern "C" unsigned long long FUN_1425c4b20(void* pThis, void* fn) throw(...);
extern "C" BSPlatform::BNetResult FUN_142577120(void* pThis, unsigned long long request) throw(...);

namespace BSPlatform {

struct BSCreationClubManager
{
    void* pParent;
    BSBNetAccountManager* pAccountManager;
    char pad[0x20];
    BNetResult RefreshBNetEntitlements() throw(...);
};

// std::function's inline _Func_impl frame for a one-pointer callable.
struct FuncFrame
{
    void* vptr;   // _Func_impl vftable
    void* arg;    // captured &eresult
    char  pad[0x8];
    void* self;   // _Ptr back-pointer
};

BNetResult BSCreationClubManager::RefreshBNetEntitlements() throw(...)
{
    BNetResult eresult = (BNetResult)4;
    try
    {
        if (pParent && *(char*)((char*)pParent + 0xa) && pAccountManager && FUN_1425b28d0(pAccountManager, true))
        {
            FuncFrame frame;
            frame.vptr = (void*)&DAT_1430489f8;
            frame.arg = &eresult;
            frame.self = &frame;
            unsigned long long req = FUN_1425c4b20(this, &frame);
            if (req != (unsigned long long)-1)
            {
                FUN_142577120(pParent, req);
                return eresult;
            }
            return BNetResult_Cancelled;
        }
    }
    catch (...)
    {
    }
    return BNetResult_Failed;
}
} // namespace BSPlatform
}   // namespace f4m_1425c4a80

// @f4 0x1425c4b20
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425c4b20 {
// src: PC_PDB_2019 0x1425c4b20
#define _VARIADIC_MAX 10

class BSFixedString {
public:
  BSFixedString();
  ~BSFixedString();
  void* pData;
};

namespace bnet_std {
struct void_t {};
}

namespace bnet {

enum BNetError : unsigned long long { BNET_OK = 0 };

namespace _impl {

class AsyncOperation;

template <class T, class E>
class Observable {};

template <class T>
class Observer {
public:
  ~Observer() { Release(); }
  void Release();
};

}

template <size_t N>
class FixedString {
public:
  FixedString() : uiSize(0) { cData[0] = 0; }

  size_t uiSize;
  char cData[N];
};

class BaseCallback {
public:
  BaseCallback() : iHandle(-1), bFlag(false) {}
  virtual ~BaseCallback() {}

  long long iHandle;  // 0x08
  bool bFlag;         // 0x10
};

class HttpResponseInfo {
public:
  HttpResponseInfo() : pData(0), iStatus(-1), iCode(-1) {}

  void* pData;                 // 0x00
  int iStatus;                 // 0x08
  int iCode;                   // 0x0C
  void* pUnk10;                // 0x10
  FixedString<0x208> strUrl;   // 0x18
  FixedString<0x200> strBody;  // 0x228
};

template <class T>
class UniquePtr {
public:
  UniquePtr() : pPtr(0), pDeleter(0) {}
  ~UniquePtr() {
    if (pDeleter)
      pDeleter(pPtr);
    pPtr = 0;
  }

  T* pPtr;
  void (*pDeleter)(T*);
};

template <class T, class R>
class Callback : public BaseCallback {
public:
  typedef T Result;

  virtual ~Callback() {}

  T result;  // 0x18
  R info;
};

template <class R>
class Callback<bnet_std::void_t, R> : public BaseCallback {
public:
  typedef bnet_std::void_t Result;

  virtual ~Callback() {}

  R info;  // 0x18
};

template <class T>
struct ArrayView {
  ArrayView(const T* apData, size_t auiSize) : pData(apData), uiSize(auiSize) {}

  const T* pData;
  size_t uiSize;
};

template <class TCallback, class T>
class CallbackBind : public TCallback {
public:
  typedef void (T::*Function)(uint64_t, typename TCallback::Result&&, BNetError, const HttpResponseInfo&);

  CallbackBind(T* apObject, Function apFunction) : pObject(apObject), pFunction(apFunction) {}
  virtual void Call();

  T* pObject;
  Function pFunction;
};

}

class AsyncProxy_FUN_1425ada40
    : public bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> > {
public:
  AsyncProxy_FUN_1425ada40(const AsyncProxy_FUN_1425ada40& aOther);

  char pad00[0x18];
  uint64_t uiId;
};

AsyncProxy_FUN_1425ada40 FUN_1425e4c90(void* apAccount, bnet::ArrayView<const char*> aCurrencies, bnet::BaseCallback& aCallback);
const char* FUN_14259f540();

namespace BSPlatform {

enum BNetResult { BNETRESULT_OK = 0 };

class BSAsyncRequestBase {
public:
  BSAsyncRequestBase(const AsyncProxy_FUN_1425ada40& aOperation) : operation(aOperation), iTimeSent(0), uiUnk38(0) {
    iTimeSent = std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::system_clock::now().time_since_epoch())
                    .count();
  }
  virtual ~BSAsyncRequestBase();

  static __forceinline void* operator new(size_t aSize) {
    return MemoryManager::Instance().Allocate(aSize, 0, false);
  }
  static void operator delete(void* apMemory);

  AsyncProxy_FUN_1425ada40 operation;  // 0x08
  long long iTimeSent;      // 0x28
  BSFixedString strName;    // 0x30
  uint32_t uiUnk38;         // 0x38
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  BSAsyncRequest(const AsyncProxy_FUN_1425ada40& aOperation, T&& aCallback)
      : BSAsyncRequestBase(aOperation), callback(std::move(aCallback)) {}
  virtual ~BSAsyncRequest() {}

  T callback;  // 0x40
};

class BSBethesdaPlatform {
public:
  char pad00[0xa];
  bool bInitialized;  // 0x0A

private:
  friend class BSCreationClubManager;
  bool AddRequest(uint64_t auiId, BSAsyncRequestBase* apRequest);
};

class BSBNetLogger {
public:
  static void SubmitRequestForLogging(uint64_t auiId, const char* apName);
};

class BSBNetAccountManager {
public:
  bool IsLoggedIn(bool abRefresh) const;
  void* GetAccount() const { return pAccount; }

  void* pUnk00;    // 0x00
  void* pUnk08;    // 0x08
  void* pAccount;  // 0x10
};

class BSCreationClubManager {
public:
  typedef std::function<void(BNetResult, uint64_t)> RefreshCallback;

  uint64_t RefreshBNetEntitlementsAsync(RefreshCallback aCallback);

  BSBethesdaPlatform* pPlatform;         // 0x00
  BSBNetAccountManager* pAccountManager; // 0x08

private:
  void OnRefreshBNetEntitlements(uint64_t auiId, bnet_std::void_t&& aResult, bnet::BNetError aeError,
                                 const bnet::HttpResponseInfo& aResponse);
};

uint64_t BSCreationClubManager::RefreshBNetEntitlementsAsync(RefreshCallback aCallback) {
  uint64_t uiRequest = static_cast<uint64_t>(-1);
  if (pPlatform && pPlatform->bInitialized && pAccountManager && pAccountManager->IsLoggedIn(true)) {
    const char* pCurrency = FUN_14259f540();
    AsyncProxy_FUN_1425ada40 asyncProxy = FUN_1425e4c90(
        pAccountManager->GetAccount(), bnet::ArrayView<const char*>(&pCurrency, 1),
        bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, BSCreationClubManager>(
            this, &BSCreationClubManager::OnRefreshBNetEntitlements));
    uiRequest = asyncProxy.uiId;
    if (uiRequest != static_cast<uint64_t>(-1)) {
      pPlatform->AddRequest(uiRequest, new BSAsyncRequest<RefreshCallback>(asyncProxy, std::move(aCallback)));
      BSBNetLogger::SubmitRequestForLogging(uiRequest, "bnet::Ugc::RefreshEntitlement");
    }
  }
  return uiRequest;
}

}
}   // namespace f4m_1425c4b20
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425c4d70
namespace f4m_1425c4d70 {
// src: PC_PDB_2019 0x1425c4d70

namespace BSPlatform {
enum BNetResult { BNetResult_Success = 0, BNetResult_Error = 1, BNetResult_Cancelled = 2, BNetResult_Failed = 7 };
struct BSBethesdaPlatform;
struct BSBNetAccountManager;
struct BSCreationClubManager;
}

extern "C" const void* const DAT_143048a38;
extern "C" bool FUN_1425b28d0(void* accountManager, bool b) throw(...);
extern "C" unsigned long long FUN_1425c4e10(void* pThis, void* fn) throw(...);
extern "C" BSPlatform::BNetResult FUN_142577120(void* pThis, unsigned long long request) throw(...);

namespace BSPlatform {

struct BSCreationClubManager
{
    void* pParent;
    BSBNetAccountManager* pAccountManager;
    char pad[0x20];
    BNetResult RefreshSteamEntitlements() throw(...);
};

// std::function's inline _Func_impl frame for a one-pointer callable.
struct FuncFrame
{
    void* vptr;   // _Func_impl vftable
    void* arg;    // captured &eresult
    char  pad[0x8];
    void* self;   // _Ptr back-pointer
};

BNetResult BSCreationClubManager::RefreshSteamEntitlements() throw(...)
{
    BNetResult eresult = (BNetResult)4;
    try
    {
        if (pParent && *(char*)((char*)pParent + 0xa) && pAccountManager && FUN_1425b28d0(pAccountManager, true))
        {
            FuncFrame frame;
            frame.vptr = (void*)&DAT_143048a38;
            frame.arg = &eresult;
            frame.self = &frame;
            unsigned long long req = FUN_1425c4e10(this, &frame);
            if (req != (unsigned long long)-1)
            {
                FUN_142577120(pParent, req);
                return eresult;
            }
            return BNetResult_Cancelled;
        }
    }
    catch (...)
    {
    }
    return BNetResult_Failed;
}
} // namespace BSPlatform
}   // namespace f4m_1425c4d70

// @f4 0x1425c4e10
namespace f4m_1425c4e10 {
// src: reasoned name for the platform utility's ticket query
class BSSystemUtility
{
public:
    static BSSystemUtility& QInstance();

    virtual ~BSSystemUtility();
    virtual void GetSteamAppTicket(uint8_t** ticket, uint64_t* ticketSize) = 0;
};

namespace BSPlatform
{
    // src: PC_PDB_2019 callback signature
    enum BNetResult : int;

    // src: PC_PDB_2019 class and virtual destructor
    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();

        // src: reasoned names for the leading platform state fields
        bool initialized;
        bool shuttingDown;
        bool steamEntitlementsEnabled;
    };

    // src: PC_PDB_2019 0x1425b28d0
    class BSBNetAccountManager
    {
    public:
        bool IsLoggedIn(bool requireOnline) const;
    };

    // src: PC_PDB_2019 manager layout and overload signatures
    class BSCreationClubManager
    {
    public:
        typedef std::function<void(BNetResult, uint64_t)> EntitlementsCallback;

        uint64_t RefreshSteamEntitlementsAsync(EntitlementsCallback aCallback);

    private:
        BSBethesdaPlatform* pParent;
        BSBNetAccountManager* pAccountManager;
    };

    uint64_t FUN_1425c5000(BSCreationClubManager* manager, uint8_t* pappTicket,
                           uint64_t uiappTicketSize, BSCreationClubManager::EntitlementsCallback* aCallback);

    // src: PC_PDB_2019 0x1425c4e10
    uint64_t BSCreationClubManager::RefreshSteamEntitlementsAsync(const EntitlementsCallback aCallback)
    {
        // src: reasoned name for the asynchronous request identifier
        uint64_t requestId = UINT64_MAX;
        if (pParent && pParent->steamEntitlementsEnabled && pAccountManager &&
            pAccountManager->IsLoggedIn(true))
        {
            uint8_t* pappTicket = nullptr;
            uint64_t uiappTicketSize = 0;
            BSSystemUtility::QInstance().GetSteamAppTicket(&pappTicket, &uiappTicketSize);
            if (pappTicket && *pappTicket)
            {
                // The overload takes ownership of the callback constructed in its argument storage.
                std::aligned_storage<sizeof(EntitlementsCallback),
                                     __alignof(EntitlementsCallback)>::type callbackStorage;
                std::allocator<EntitlementsCallback>().construct(
                    reinterpret_cast<EntitlementsCallback*>(&callbackStorage), aCallback);
                requestId = FUN_1425c5000(this, pappTicket, uiappTicketSize,
                                           reinterpret_cast<EntitlementsCallback*>(&callbackStorage));
            }
        }

        return requestId;
    }
}
}   // namespace f4m_1425c4e10

// @f4 0x1425c4f40
namespace f4m_1425c4f40 {
extern void* DAT_143048a78;

namespace BSPlatform
{
enum BNetResult
{
    kSuccess = 0,
    kError = 2,
    kDefault = 4,
    kNotLoggedIn = 7
};

class BSBethesdaPlatform
{
public:
    uint64_t unk00;
    uint16_t unk08;
    bool bInitialized;

private:
    BNetResult FlushRequest(uint64_t auiRequestID);

    friend class BSCreationClubManager;
};

class BSBNetAccountManager
{
public:
    bool IsLoggedIn(bool abCheck) const;
};

struct EntitlementCapture
{
    BNetResult* pResult;
};

struct CallbackBase
{
    void* pVtable;
    BNetResult* pResult;
    uint64_t unk10;
    CallbackBase* pImpl;

    CallbackBase() : pImpl(0) {}
    ~CallbackBase();
    static CallbackBase* AllocateLarge(size_t aSize);
};

struct EntitlementCallback : public CallbackBase
{
    template <class Fn>
    EntitlementCallback(const Fn& arCapture)
    {
        if (sizeof(Fn) <= 16)
        {
            pVtable = &DAT_143048a78;
            pResult = arCapture.pResult;
            pImpl = this;
        }
        else
        {
            pImpl = AllocateLarge(sizeof(Fn));
        }
    }

    EntitlementCallback(const EntitlementCallback&);
};

class BSCreationClubManager
{
public:
    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;

    BNetResult RefreshSteamEntitlements(unsigned char* apAppTicket, unsigned __int64 auiTicketSize);
};
}

uint64_t FUN_1425c5000(
    BSPlatform::BSCreationClubManager* apManager,
    unsigned char* apAppTicket,
    uint64_t auiTicketSize,
    BSPlatform::EntitlementCallback aCallback);

// src: PC_PDB_2019 0x1425c4f40
BSPlatform::BNetResult BSPlatform::BSCreationClubManager::RefreshSteamEntitlements(unsigned char* apAppTicket, unsigned __int64 auiTicketSize)
{
    BNetResult eresult = kDefault;
    if (!pParent || !pParent->bInitialized || !pAccountManager || !pAccountManager->IsLoggedIn(true))
    {
        return kNotLoggedIn;
    }

    EntitlementCapture capture = { &eresult };
    uint64_t uiRequest = FUN_1425c5000(this, apAppTicket, auiTicketSize, capture);
    if (uiRequest != static_cast<uint64_t>(-1))
    {
        pParent->FlushRequest(uiRequest);
        return eresult;
    }
    return kError;
}
}   // namespace f4m_1425c4f40
