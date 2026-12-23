// src/f4staging/f4blk_1425b0000_7_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <functional>
#include <new>

// @f4 0x1425b7240
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1425b7240 {
// src: PC_PDB_2019 0x1425b7240
#define BSTARRAY_SPECIAL_MEMBERS

namespace bnet {
enum BNetError : unsigned long long { BNETERROR_NONE = 0 };
class HttpResponseInfo;

namespace Entitlements {
class Item {
public:
  uint64_t q[0xa3];
};
}

namespace _impl {
template <class T>
class Vector {
public:
  T* begin() { return m_begin; }
  T* end() { return m_end; }

  T* m_begin;
  T* m_end;
};
}

template <class T>
class UniquePtr {
public:
  T* get() const { return m_ptr; }

  T* m_ptr;
  void* m_deleter;
};
}

namespace BSPlatform {
enum BNetResult { BNETRESULT_OK = 0 };
BNetResult GetBNetResult(bnet::BNetError aeError);

class BSBNetLogger {
public:
  static void SubmitResponseForLogging(uint64_t aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arInfo);
};

class BSEntitlement {
public:
  BSEntitlement(const bnet::Entitlements::Item& arItem);
  BSEntitlement(const BSEntitlement& arOther);
  ~BSEntitlement();
  uint64_t q[6];
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {}
  ~BSTArray() { Clear(); }

  void Clear() {
    T* pData = static_cast<T*>(this->data);
    if (pData) {
      T* pElement = pData;
      if (size) {
        size_t i = size;
        do {
          pElement->~T();
          ++pElement;
        } while (--i);
      }
      this->Deallocate();
      size = 0;
    }
  }

  void push_back(const T& arValue) {
    uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
    T* pElement = static_cast<T*>(this->data) + index;
    new (pElement) T(arValue);
  }
};

namespace BSPlatform {

class BSAsyncRequestBase {
public:
  virtual ~BSAsyncRequestBase();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  T callback;
};

class BSBethesdaPlatform {
  friend class BSBNetAccountManager;

public:
  bool DeleteRequest(uint64_t aOperationId);

private:
  BSAsyncRequestBase* GetRequest(uint64_t aOperationId) const;
};

class BSBNetAccountManager {
private:
  void OnListEntitlements(uint64_t aOperationId,
                                  bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >&& aupResult,
                                  bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

  BSBethesdaPlatform* pParent;
};

void BSBNetAccountManager::OnListEntitlements(uint64_t aOperationId,
                                                       bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >&& aupResult,
                                                       bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo) {
  BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

  BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
  if (pRequest) {
    typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSEntitlement, BSTArrayHeapAllocator>&)> Callback;
    BSAsyncRequest<Callback>* pTypedRequest = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
    if (pTypedRequest) {
      BNetResult result = GetBNetResult(aeErrorCode);
      BSTArray<BSEntitlement, BSTArrayHeapAllocator> entitlements;
      if (aupResult.get() && result == BNETRESULT_OK) {
        for (bnet::Entitlements::Item* it = aupResult.get()->begin(); it != aupResult.get()->end(); ++it)
          entitlements.push_back(BSEntitlement(*it));
      }
      if (pTypedRequest->callback)
        pTypedRequest->callback(result, aOperationId, entitlements);
    }
    pParent->DeleteRequest(aOperationId);
  }
}
}
}   // namespace f4m_1425b7240
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
