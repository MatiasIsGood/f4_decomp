// src/f4staging/f4blk_1425c0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#define _VARIADIC_MAX 10
#include "MemoryManager.h"
#include <functional>
#include <chrono>
#include <new>
#include "BSTArray.h"

// @f4 0x1425c7040
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425c7040 {
// src: PC_PDB_2019 0x1425c7040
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
namespace Catalog {
class Item;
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

AsyncProxy_FUN_1425ada40 FUN_1426134b0(const char* apCatalogItemId, uint64_t auiOptions, uint8_t aucFlags,
                                       bnet::BaseCallback& aCallback);
extern uint64_t DAT_1438b28c8;
extern uint8_t DAT_143050b38;

class BSTArrayHeapAllocator;
template <class T, class Allocator>
class BSTArray;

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
  typedef std::function<void(BNetResult, uint64_t, const BSTArray<unsigned int, BSTArrayHeapAllocator>&)> ListCallback;
  typedef bnet::UniquePtr<bnet::VCCS::Catalog::Item> ItemPtr;

  uint64_t GetVccsCatalogItemEntitlementListAsync(const char* apCatalogItemId, ListCallback aCallback);

  BSBethesdaPlatform* pPlatform;         // 0x00
  BSBNetAccountManager* pAccountManager; // 0x08

private:
  void OnGetVccsCatalogItemEntitlementList(uint64_t auiId, ItemPtr&& aResult, bnet::BNetError aeError,
                                           const bnet::HttpResponseInfo& aResponse);
};

uint64_t BSCreationClubManager::GetVccsCatalogItemEntitlementListAsync(const char* apCatalogItemId,
                                                                       ListCallback aCallback) {
  uint64_t uiRequest = static_cast<uint64_t>(-1);
  if (pPlatform && pPlatform->bInitialized && apCatalogItemId && *apCatalogItemId) {
    AsyncProxy_FUN_1425ada40 asyncProxy = FUN_1426134b0(
        apCatalogItemId, DAT_1438b28c8, DAT_143050b38,
        bnet::CallbackBind<bnet::Callback<ItemPtr, bnet::HttpResponseInfo>, BSCreationClubManager>(
            this, &BSCreationClubManager::OnGetVccsCatalogItemEntitlementList));
    uiRequest = asyncProxy.uiId;
    if (uiRequest != static_cast<uint64_t>(-1)) {
      pPlatform->AddRequest(uiRequest, new BSAsyncRequest<ListCallback>(asyncProxy, std::move(aCallback)));
      BSBNetLogger::SubmitRequestForLogging(uiRequest, "bnet::VCCS::Catalog::GetItem");
    }
  }
  return uiRequest;
}

}
}   // namespace f4m_1425c7040
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425c7290
namespace f4m_1425c7290 {
namespace BSPlatform {
enum BNetResult { BNET_RESULT_SUCCESS = 0, BNET_RESULT_INVALID_PARAMETER = 4 };

class BSCreation {
public:
    char unk000[2];
    bool bHidden;
    char unk003[0x105];
};
}

void FUN_141b10d00(void* apThis);
void FUN_141b10fc0(void* apThis);
void FUN_141b10fd0(void* apThis);
void FUN_141b11250(void* apThis);
void FUN_140b5b210(BSPlatform::BSCreation* apThis);

struct HeapGuard : BSTArrayHeapAllocator {
    HeapGuard() { FUN_141b10fd0(this); }
    __forceinline ~HeapGuard() { FUN_141b11250(this); }
};
struct BaseGuard : BSTArrayBase {
    BaseGuard() { FUN_141b10d00(this); }
    __forceinline ~BaseGuard() { FUN_141b10fc0(this); }
};

template <class T>
struct LocalArray : HeapGuard, BaseGuard {
    __forceinline void Clear()
    {
        T* pData = static_cast<T*>(data);
        if (pData) {
            uint32_t uiSize = size;
            if (uiSize) {
                unsigned __int64 uiCount = uiSize;
                do {
                    FUN_140b5b210(pData);
                    ++pData;
                    --uiCount;
                } while (uiCount);
            }
            Deallocate();
            size = 0;
        }
    }
    ~LocalArray() { Clear(); }
};

struct UIntArray : HeapGuard, BaseGuard {
    __forceinline ~UIntArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

struct CreationArray : HeapGuard, BaseGuard {
    __forceinline void Clear()
    {
        BSPlatform::BSCreation* pData = static_cast<BSPlatform::BSCreation*>(data);
        if (pData) {
            uint32_t uiSize = size;
            if (uiSize) {
                unsigned __int64 uiCount = uiSize;
                do {
                    FUN_140b5b210(pData);
                    ++pData;
                    --uiCount;
                } while (uiCount);
            }
            Deallocate();
            size = 0;
        }
    }
    __forceinline ~CreationArray() { Clear(); }
};

struct CreationIter { BSPlatform::BSCreation* p; };
CreationIter* FUN_140b5f020(CreationArray* apArray, CreationIter* apOut);
CreationIter* FUN_140b5f340(CreationArray* apArray, CreationIter* apOut);
unsigned int FUN_140b5cb80(CreationArray* apArray, const BSPlatform::BSCreation* apItem);

static __forceinline bool IterNotEqual(BSPlatform::BSCreation* apItem, const CreationIter* apEnd) { return apItem != apEnd->p; }

struct ParentPlatform { char unk00[0xa]; bool bReady; };

class BSCreationClubManager {
public:
    ParentPlatform* pParent;
    void* pAccountManager;
    char unk10[0x18];

    BSPlatform::BNetResult FUN_1425c6f40(const char* apCatalogItemId, UIntArray* apOut);
    BSPlatform::BNetResult FUN_1425c68d0(const UIntArray* apIn, CreationArray* apOut);
    BSPlatform::BNetResult FUN_1425c7290(const char* apCatalogItemId, CreationArray& arCreationsOut);
};

BSPlatform::BNetResult BSCreationClubManager::FUN_1425c7290(const char* apCatalogItemId, CreationArray& arCreationsOut)
{
    arCreationsOut.Clear();
    if (!pParent || !pParent->bReady || !apCatalogItemId || !*apCatalogItemId)
        return BSPlatform::BNET_RESULT_INVALID_PARAMETER;
    UIntArray kEntitlements;
    BSPlatform::BNetResult eResult = FUN_1425c6f40(apCatalogItemId, &kEntitlements);
    if (eResult == BSPlatform::BNET_RESULT_SUCCESS && kEntitlements.size > 0) {
        CreationArray kAll;
        eResult = FUN_1425c68d0(&kEntitlements, &kAll);
        if (eResult == BSPlatform::BNET_RESULT_SUCCESS) {
            CreationIter kBegin;
            FUN_140b5f020(&kAll, &kBegin);
            CreationIter kEnd;
            bool bMore = IterNotEqual(kBegin.p, FUN_140b5f340(&kAll, &kEnd));
            BSPlatform::BSCreation* pItem = kBegin.p;
            while (bMore) {
                if (!pItem->bHidden)
                    FUN_140b5cb80(&arCreationsOut, pItem);
                ++pItem;
                bMore = IterNotEqual(pItem, FUN_140b5f340(&kAll, &kEnd));
            }
        }
    }
    return eResult;
}
}   // namespace f4m_1425c7290

// @f4 0x1425c7b20
namespace f4m_1425c7b20 {
extern unsigned char DAT_143048d78[];

bool FUN_1425b28d0(const void*, bool);
__int64 FUN_1425c7bd0(__int64, __int64, __int64);
void FUN_142577120(__int64, __int64);

int FUN_1425c7b20(__int64 a0, __int64 a1)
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
                        lframe[0] = (__int64)DAT_143048d78;
                        lframe[1] = (__int64)&eresult;
                        lframe[3] = (__int64)&lframe[0];
                        request = FUN_1425c7bd0(a0, a1, (__int64)&lframe[0]);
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
}   // namespace f4m_1425c7b20
