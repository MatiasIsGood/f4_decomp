// src/f4staging/f4blk_1425b0000_6_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <functional>
#include <new>

// @f4 0x1425b6ed0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1425b6ed0 {
// src: PC_PDB_2019 0x1425b6ed0
#define BSTARRAY_SPECIAL_MEMBERS

namespace bnet {
enum BNetError : unsigned long long { BNETERROR_NONE = 0 };
class HttpResponseInfo;

class LegalDocument {
public:
  uint64_t q[0x25];
};

namespace _impl {
template <class T>
class StdAllocator {};

template <class T, int N, int M, class A>
class FixedVector {
public:
  T* data() { return m_data != m_inline ? m_data : reinterpret_cast<T*>(&m_first); }
  T* begin() { return data(); }
  T* end() { return m_data != m_inline ? m_data + m_size : reinterpret_cast<T*>(&m_first) + m_size; }

  T* m_data;
  T* m_inline;
  uint64_t unk10;
  size_t m_size;
  uint64_t m_first;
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

class BSLegalDocument {
public:
  BSLegalDocument(const bnet::LegalDocument& arDocument);
  BSLegalDocument(BSLegalDocument&& arOther);
  ~BSLegalDocument();
  uint64_t q[8];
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

  void push_back(T&& arValue) {
    uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
    T* pElement = static_cast<T*>(this->data) + index;
    new (pElement) T(static_cast<T&&>(arValue));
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

struct DocumentLess {
  bool unused;
};
uint32_t FUN_1425b80b0(BSTArray<BSLegalDocument, BSTArrayHeapAllocator>& arArray, DocumentLess& arCompare, uint32_t aLow, uint32_t aHigh);
void FUN_1425b81c0(BSTArray<BSLegalDocument, BSTArrayHeapAllocator>& arArray, DocumentLess& arCompare, uint32_t aLow, uint32_t aHigh);

class BSBethesdaPlatform {
  friend class BSBNetAccountManager;

public:
  bool DeleteRequest(uint64_t aOperationId);

private:
  BSAsyncRequestBase* GetRequest(uint64_t aOperationId) const;
};

class BSBNetAccountManager {
private:
  void OnListLegalDocuments(uint64_t aOperationId,
                                  bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1, bnet::_impl::StdAllocator<bnet::LegalDocument> > >&& aupResult,
                                  bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

  BSBethesdaPlatform* pParent;
};

void BSBNetAccountManager::OnListLegalDocuments(uint64_t aOperationId,
                                                       bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1, bnet::_impl::StdAllocator<bnet::LegalDocument> > >&& aupResult,
                                                       bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo) {
  BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

  BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
  if (pRequest) {
    typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSLegalDocument, BSTArrayHeapAllocator>&)> Callback;
    BSAsyncRequest<Callback>* pTypedRequest = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
    if (pTypedRequest) {
      BNetResult result = GetBNetResult(aeErrorCode);
      BSTArray<BSLegalDocument, BSTArrayHeapAllocator> documents;
      if (aupResult.get() && result == BNETRESULT_OK) {
        for (bnet::LegalDocument* it = aupResult.get()->begin(); it != aupResult.get()->end(); ++it)
          documents.push_back(BSLegalDocument(*it));
        DocumentLess compare = DocumentLess();
        uint32_t count = documents.size;
        if (count > 1) {
          uint32_t high = count - 1;
          if (high != 0) {
            uint32_t pivot = FUN_1425b80b0(documents, compare, 0, high);
            if (pivot != 0)
              FUN_1425b81c0(documents, compare, 0, pivot - 1);
            if (pivot < documents.size - 1)
              FUN_1425b81c0(documents, compare, pivot + 1, high);
          }
        }
      }
      if (pTypedRequest->callback)
        pTypedRequest->callback(result, aOperationId, documents);
    }
    pParent->DeleteRequest(aOperationId);
  }
}
}
}   // namespace f4m_1425b6ed0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
