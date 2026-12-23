// src/f4staging/f4blk_1425c0000_9_o2_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include <functional>
#include <new>
#include <stdlib.h>

// @f4 0x1425c97d0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1425c97d0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

typedef BSTArray<unsigned, BSTArrayHeapAllocator> ItemIds;
class EntitlementIds : public ItemIds {
public:
  ~EntitlementIds() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  void Add(const unsigned &item) {
    unsigned index =
        AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity, sizeof(unsigned));
    new (static_cast<unsigned *>(data) + index) unsigned(item);
  }
};
namespace bnet {
enum BNetError : __int64 {};
class HttpResponseInfo;
template <class T> class UniquePtr {
public:
  T *pObject;
};
namespace VCCS {
namespace Catalog {
struct EntitlementId {
  const char *pBegin;
  const char *pEnd;
  const char *pCapacity;
  size_t length;
  char local[0x248];
  const char *c_str() const { return size_t(pCapacity) - size_t(pBegin) ? pBegin : local; }
};
struct Entitlement {
  char recordHeader[8];
  EntitlementId identifier;
  unsigned type;
  char metadata[0x24];
};
template <class T> struct FixedVector {
  const T *pBegin;
  const T *pInline;
  size_t capacity;
  size_t size;
  T local[1];
  const T *begin() const { return pBegin != pInline ? pBegin : local; }
  const T *end() const { return size + begin(); }
};
class Item {
public:
  char catalogData[0x3bf0];
  FixedVector<Entitlement> entitlements;
};
}
}
}
namespace BSPlatform {
enum BNetResult { BNET_RESULT_OK = 0 };

BNetResult GetBNetResult(bnet::BNetError aeErrorCode);

class BSAsyncRequestBase {
public:
  virtual ~BSAsyncRequestBase();

  char pad08[0x38];
};

template <class Callback> class BSAsyncRequest : public BSAsyncRequestBase {
public:
  Callback callback;
};

class BSBNetLogger {
public:
  static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode,
                                       const bnet::HttpResponseInfo &arHttpResponseInfo);
};

class BSBethesdaPlatform {
public:
  bool DeleteRequest(unsigned __int64 auiRequestId);

private:
  friend class BSCreationClubManager;
  BSAsyncRequestBase *GetRequest(unsigned __int64 auiRequestId) const;
};

class BSCreationClubManager {
private:
  typedef std::function<void(BNetResult, uint64_t, const ItemIds &)> EntitlementCallback;
  void OnGetVccsCatalogItemEntitlementList(uint64_t, bnet::UniquePtr<bnet::VCCS::Catalog::Item> &&,
                                           bnet::BNetError, const bnet::HttpResponseInfo &);
  BSBethesdaPlatform *pParent;
};
}

void BSPlatform::BSCreationClubManager::OnGetVccsCatalogItemEntitlementList(
    uint64_t aOperationId, bnet::UniquePtr<bnet::VCCS::Catalog::Item> &&aupResult,
    bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo &arHttpResponseInfo) {
  BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
  if (BSAsyncRequestBase *base = pParent->GetRequest(aOperationId)) {
    if (BSAsyncRequest<EntitlementCallback> *request =
            dynamic_cast<BSAsyncRequest<EntitlementCallback> *>(base)) {
      BNetResult result = GetBNetResult(aeErrorCode);
      EntitlementIds entitlements;
      if (result == BNET_RESULT_OK && aupResult.pObject) {
        const bnet::VCCS::Catalog::Item &item = *aupResult.pObject;
        const size_t count = item.entitlements.size;
        const bnet::VCCS::Catalog::Entitlement *begin = item.entitlements.begin();
        for (const bnet::VCCS::Catalog::Entitlement *it = begin; it != begin + count; ++it) {
          if (!it->type) {
            unsigned id = atoi(it->identifier.c_str());
            if (id)
              entitlements.Add(id);
          }
        }
      }
      if (request->callback)
        request->callback(result, aOperationId, entitlements);
    }
    pParent->DeleteRequest(aOperationId);
  }
}
}   // namespace f4m_1425c97d0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
