// src/f4staging/f4blk_1425b0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include "MemoryManager.h"
#include <chrono>
#include <new>
#include <utility>

// @f4 0x1425b4300
namespace f4m_1425b4300 {
struct FunctionStorage
{
    typedef std::_Get_function_impl<void()>::type::_Ptrt Callable;

    uintptr_t inlineStorage[3];
    Callable* implementation;

    ~FunctionStorage()
    {
        Clear();
    }

    void Clear()
    {
        if (implementation)
        {
            implementation->_Delete_this(static_cast<void*>(implementation) != inlineStorage);
            implementation = 0;
        }
    }
};

struct CallbackOwner;

intptr_t FUN_1425b4300(CallbackOwner* owner, FunctionStorage* callback)
{
    callback->Clear();
    callback->~FunctionStorage();
    return -1;
}
}   // namespace f4m_1425b4300

// @f4 0x1425b4430
namespace f4m_1425b4430 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(bool flag);
};

struct Holder
{
    uint8_t unknown000[0x18];
    VirtualObject* object;
};

int64_t FUN_1425b4430(void* context, Holder* holder)
{
    VirtualObject* object = holder->object;
    if (object != NULL)
    {
        object->unknown020((void*)object != (void*)holder);
        holder->object = NULL;
    }
    object = holder->object;
    if (object != NULL)
    {
        object->unknown020((void*)object != (void*)holder);
        holder->object = NULL;
    }
    return -1;
}
}   // namespace f4m_1425b4430

// @f4 0x1425b4570
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425b4570 {
// src: PC_PDB_2019 0x1425b4570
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

AsyncProxy_FUN_1425ada40 FUN_1426056e0(void* apAccount, const int& aePlatform, const char* apPassword, bnet::BaseCallback& aCallback);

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
  friend class BSBNetAccountManager;
  bool AddRequest(uint64_t auiId, BSAsyncRequestBase* apRequest);
};

class BSBNetLogger {
public:
  static void SubmitRequestForLogging(uint64_t auiId, const char* apName);
};

class BSBNetAccountManager {
public:
  typedef std::function<void(BNetResult, uint64_t)> UnlinkCallback;

  uint64_t UnlinkSteamAsync(const char* apPassword, UnlinkCallback aCallback);
  bool IsLoggedIn(bool abRefresh) const;
  void* GetAccount() const { return pAccount; }

  BSBethesdaPlatform* pPlatform;  // 0x00
  void* pUnk08;    // 0x08
  void* pAccount;  // 0x10

private:
  void OnUnlinkAccount(uint64_t auiId, bnet_std::void_t&& aResult, bnet::BNetError aeError,
                       const bnet::HttpResponseInfo& aResponse);
};

uint64_t BSBNetAccountManager::UnlinkSteamAsync(const char* apPassword, UnlinkCallback aCallback) {
  uint64_t uiRequest = static_cast<uint64_t>(-1);
  if (IsLoggedIn(false) && apPassword && *apPassword) {
    AsyncProxy_FUN_1425ada40 asyncProxy = FUN_1426056e0(
        GetAccount(), 2, apPassword,
        bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, BSBNetAccountManager>(
            this, &BSBNetAccountManager::OnUnlinkAccount));
    uiRequest = asyncProxy.uiId;
    if (uiRequest != static_cast<uint64_t>(-1)) {
      pPlatform->AddRequest(uiRequest, new BSAsyncRequest<UnlinkCallback>(asyncProxy, std::move(aCallback)));
      BSBNetLogger::SubmitRequestForLogging(uiRequest, "bnet::Account::UnlinkAccount");
    }
  }
  return uiRequest;
}

}
}   // namespace f4m_1425b4570
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425b4880
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425b4880 {
// src: PC_PDB_2019 0x1425b4880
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

AsyncProxy_FUN_1425ada40 FUN_1426056e0(void* apAccount, const int& aePlatform, const char* apPassword, bnet::BaseCallback& aCallback);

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
  friend class BSBNetAccountManager;
  bool AddRequest(uint64_t auiId, BSAsyncRequestBase* apRequest);
};

class BSBNetLogger {
public:
  static void SubmitRequestForLogging(uint64_t auiId, const char* apName);
};

class BSBNetAccountManager {
public:
  typedef std::function<void(BNetResult, uint64_t)> UnlinkCallback;

  uint64_t UnlinkPS4Async(const char* apPassword, UnlinkCallback aCallback);
  bool IsLoggedIn(bool abRefresh) const;
  void* GetAccount() const { return pAccount; }

  BSBethesdaPlatform* pPlatform;  // 0x00
  void* pUnk08;    // 0x08
  void* pAccount;  // 0x10

private:
  void OnUnlinkAccount(uint64_t auiId, bnet_std::void_t&& aResult, bnet::BNetError aeError,
                       const bnet::HttpResponseInfo& aResponse);
};

uint64_t BSBNetAccountManager::UnlinkPS4Async(const char* apPassword, UnlinkCallback aCallback) {
  uint64_t uiRequest = static_cast<uint64_t>(-1);
  if (IsLoggedIn(false) && apPassword && *apPassword) {
    AsyncProxy_FUN_1425ada40 asyncProxy = FUN_1426056e0(
        GetAccount(), 1, apPassword,
        bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, BSBNetAccountManager>(
            this, &BSBNetAccountManager::OnUnlinkAccount));
    uiRequest = asyncProxy.uiId;
    if (uiRequest != static_cast<uint64_t>(-1)) {
      pPlatform->AddRequest(uiRequest, new BSAsyncRequest<UnlinkCallback>(asyncProxy, std::move(aCallback)));
      BSBNetLogger::SubmitRequestForLogging(uiRequest, "bnet::Account::UnlinkAccount");
    }
  }
  return uiRequest;
}

}
}   // namespace f4m_1425b4880
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425b4b90
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425b4b90 {
// src: PC_PDB_2019 0x1425b4b90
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

AsyncProxy_FUN_1425ada40 FUN_1426056e0(void* apAccount, const int& aePlatform, const char* apPassword, bnet::BaseCallback& aCallback);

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
  friend class BSBNetAccountManager;
  bool AddRequest(uint64_t auiId, BSAsyncRequestBase* apRequest);
};

class BSBNetLogger {
public:
  static void SubmitRequestForLogging(uint64_t auiId, const char* apName);
};

class BSBNetAccountManager {
public:
  typedef std::function<void(BNetResult, uint64_t)> UnlinkCallback;

  uint64_t UnlinkXboxOneAsync(const char* apPassword, UnlinkCallback aCallback);
  bool IsLoggedIn(bool abRefresh) const;
  void* GetAccount() const { return pAccount; }

  BSBethesdaPlatform* pPlatform;  // 0x00
  void* pUnk08;    // 0x08
  void* pAccount;  // 0x10

private:
  void OnUnlinkAccount(uint64_t auiId, bnet_std::void_t&& aResult, bnet::BNetError aeError,
                       const bnet::HttpResponseInfo& aResponse);
};

uint64_t BSBNetAccountManager::UnlinkXboxOneAsync(const char* apPassword, UnlinkCallback aCallback) {
  uint64_t uiRequest = static_cast<uint64_t>(-1);
  if (IsLoggedIn(false) && apPassword && *apPassword) {
    AsyncProxy_FUN_1425ada40 asyncProxy = FUN_1426056e0(
        GetAccount(), 0, apPassword,
        bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, BSBNetAccountManager>(
            this, &BSBNetAccountManager::OnUnlinkAccount));
    uiRequest = asyncProxy.uiId;
    if (uiRequest != static_cast<uint64_t>(-1)) {
      pPlatform->AddRequest(uiRequest, new BSAsyncRequest<UnlinkCallback>(asyncProxy, std::move(aCallback)));
      BSBNetLogger::SubmitRequestForLogging(uiRequest, "bnet::Account::UnlinkAccount");
    }
  }
  return uiRequest;
}

}
}   // namespace f4m_1425b4b90
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425b4ea0
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425b4ea0 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_143045c38[];
extern void* DAT_14303b1e0[];
extern const char DAT_143045d78[];
}
extern bool FUN_1425b28d0(const void* acctMgr, bool flag);
extern void FUN_1425b6c30();
extern void FUN_141b0f450(void* mgr, uint32_t* state);
extern void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool aligned);
extern void FUN_1425ada40(void* dstOp, void* srcOp);
extern void FUN_141b41ca0(void* str);
extern bool FUN_142576fb0(void* platform, uint64_t reqId, void* req);
extern void FUN_1425c31e0(uint64_t reqId, const char* name);
extern void FUN_142597100(void* op);

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc> class BSStringT;
class BSTArrayHeapAllocator;
template <class T, class Alloc> class BSTArray;

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSUserContent;
class BSEntitlement;
struct BSExternalServerStatusInfo;

typedef std::function<void(BNetResult, uint64_t)> Fn_1425b4ea0;

struct AsyncOp_1425b4ea0 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_1425b4ea0() {}
    AsyncOp_1425b4ea0(const AsyncOp_1425b4ea0& o) { FUN_1425ada40(this, (void*)&o); }
    ~AsyncOp_1425b4ea0() { FUN_142597100(this); }
};

struct CallbackSub_1425b4ea0 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_1425b4ea0() : m00(0), m08(0) {}
};

struct BaseCallback_1425b4ea0 {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub_1425b4ea0 s1;
    uint8_t pad40[0x200];
    CallbackSub_1425b4ea0 s2;
    uint8_t pad250[0x1f8];

    BaseCallback_1425b4ea0()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback_1425b4ea0() { vtbl = DAT_143038348; }
};

struct CallbackBind_1425b4ea0 : public BaseCallback_1425b4ea0 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_1425b4ea0(void* obj, void (*handler)()) : BaseCallback_1425b4ea0() {
        vtbl = DAT_143045c38;
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_1425b4ea0 {
    const char* pData;
    BSFixedString_1425b4ea0() { FUN_141b41ca0(this); }
};

struct BSAsyncRequestBase_1425b4ea0 {
    void* vtbl;
    AsyncOp_1425b4ea0 kOp;
    int64_t iTimestamp;
    BSFixedString_1425b4ea0 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_1425b4ea0(const AsyncOp_1425b4ea0& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_1425b4ea0() {}
};

struct BSAsyncRequest_1425b4ea0 : public BSAsyncRequestBase_1425b4ea0 {
    Fn_1425b4ea0 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_1425b4ea0&& SetVtbl(Fn_1425b4ea0&& arCb) { vtbl = DAT_14303b1e0; return std::move(arCb); }
    BSAsyncRequest_1425b4ea0(const AsyncOp_1425b4ea0& arOp, Fn_1425b4ea0&& arCb)
        : BSAsyncRequestBase_1425b4ea0(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_1425b4ea0 { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind_1425b4ea0 CallbackBind_t;
typedef BSPlatform::Fn_1425b4ea0 Fn_t;
extern BSPlatform::AsyncOp_1425b4ea0 FUN_142605bf0(void* sess, const int32_t& ePlat, const BSPlatform::BaseCallback_1425b4ea0& cb);

namespace BSPlatform {

struct BSBNetAccountManager {
    Platform_1425b4ea0* pPlatform;
    int32_t iEnv;
    uint32_t pad0c;
    void* pSession;
    uint64_t VerifyLinkAsync(int32_t ePlatform, Fn_t aCallback);
};

// Submits VerifyLinkAsync request and registers its completion callback.
// src: PC_PDB_2019 0x1425b4ea0
uint64_t BSBNetAccountManager::VerifyLinkAsync(int32_t ePlatform, Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (FUN_1425b28d0(this, false)) {
        int32_t iPlat = 2;
        if (ePlatform == 1) iPlat = 1;
        else if (ePlatform == 2) iPlat = 0;
        AsyncOp_1425b4ea0 op = FUN_142605bf0(pSession, iPlat, CallbackBind_t(this, (void(*)())FUN_1425b6c30));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_1425b4ea0* pReq = new BSAsyncRequest_1425b4ea0(op, std::move(aCallback));
            FUN_142576fb0(pPlatform, uiReqId, pReq);
            FUN_1425c31e0(uiReqId, DAT_143045d78);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_1425b4ea0
#pragma pop_macro("_VARIADIC_MAX")
