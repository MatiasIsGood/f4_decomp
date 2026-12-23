// src/f4staging/f4blk_1425c0000_9_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <functional>
#include <new>

// @f4 0x1425c9160
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1425c9160 {
// src: PC_PDB_2019 0x1425c9160
#define BSTARRAY_SPECIAL_MEMBERS

namespace bnet {
enum BNetError : unsigned long long { BNETERROR_NONE = 0 };
class HttpResponseInfo;

class UgcContent {
public:
  struct Storage {
    uint64_t q[0x17fc];
  } storage;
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

namespace bnet {
class UgcPagedContentListResult {
public:
  UniquePtr<_impl::FixedVector<UgcContent, 25, 1, _impl::StdAllocator<UgcContent> > > items;
};
}

namespace BSPlatform {
enum BNetResult { BNETRESULT_OK = 0 };
BNetResult GetBNetResult(bnet::BNetError aeError);

class BSBNetLogger {
public:
  static void SubmitResponseForLogging(uint64_t aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arInfo);
};

class BSCreation {
public:
  BSCreation(const bnet::UgcContent& arContent);
  BSCreation(const BSCreation& arOther);
  ~BSCreation();
  uint64_t q[0x21];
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
  friend class BSCreationClubManager;

public:
  bool DeleteRequest(uint64_t aOperationId);

private:
  BSAsyncRequestBase* GetRequest(uint64_t aOperationId) const;
};

class BSCreationClubManager {
private:
  void OnSearchCreations(uint64_t aOperationId,
                                  bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aupResult,
                                  bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

  BSBethesdaPlatform* pParent;
};

void BSCreationClubManager::OnSearchCreations(uint64_t aOperationId,
                                                       bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aupResult,
                                                       bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo) {
  BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

  BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
  if (pRequest) {
    typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> Callback;
    BSAsyncRequest<Callback>* pTypedRequest = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
    if (pTypedRequest) {
      BNetResult result = GetBNetResult(aeErrorCode);
      BSTArray<BSCreation, BSTArrayHeapAllocator> creationsList;
      if (result == BNETRESULT_OK && aupResult.get() && aupResult.get()->items.get()) {
        for (bnet::UgcContent* it = aupResult.get()->items.get()->begin(); it != aupResult.get()->items.get()->end(); ++it)
          creationsList.push_back(BSCreation(*it));
      }
      if (pTypedRequest->callback)
        pTypedRequest->callback(result, aOperationId, creationsList);
    }
    pParent->DeleteRequest(aOperationId);
  }
}
}
}   // namespace f4m_1425c9160
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1425c9580
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1425c9580 {
// src: PC_PDB_2019 0x1425c9580
#define BSTARRAY_SPECIAL_MEMBERS

namespace bnet {
enum BNetError : unsigned long long { BNETERROR_NONE = 0 };
class HttpResponseInfo;

class UgcContent {
public:
  struct Storage {
    uint64_t q[0x17fc];
  } storage;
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

class BSCreation {
public:
  BSCreation(const bnet::UgcContent& arContent);
  BSCreation(const BSCreation& arOther);
  ~BSCreation();
  uint64_t q[0x21];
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
  friend class BSCreationClubManager;

public:
  bool DeleteRequest(uint64_t aOperationId);

private:
  BSAsyncRequestBase* GetRequest(uint64_t aOperationId) const;
};

class BSCreationClubManager {
private:
  void OnGetCreationsListFromVccsEntitlements(uint64_t aOperationId,
                                  bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25, 1, bnet::_impl::StdAllocator<bnet::UgcContent> > >&& aupResult,
                                  bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

  BSBethesdaPlatform* pParent;
};

void BSCreationClubManager::OnGetCreationsListFromVccsEntitlements(uint64_t aOperationId,
                                                       bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25, 1, bnet::_impl::StdAllocator<bnet::UgcContent> > >&& aupResult,
                                                       bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo) {
  BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

  BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
  if (pRequest) {
    typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> Callback;
    BSAsyncRequest<Callback>* pTypedRequest = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
    if (pTypedRequest) {
      BNetResult result = GetBNetResult(aeErrorCode);
      BSTArray<BSCreation, BSTArrayHeapAllocator> creationsList;
      if (result == BNETRESULT_OK && aupResult.get()) {
        for (bnet::UgcContent* it = aupResult.get()->begin(); it != aupResult.get()->end(); ++it)
          creationsList.push_back(BSCreation(*it));
      }
      if (pTypedRequest->callback)
        pTypedRequest->callback(result, aOperationId, creationsList);
    }
    pParent->DeleteRequest(aOperationId);
  }
}
}
}   // namespace f4m_1425c9580
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1425c9ca0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1425c9ca0 {
// src: PC_PDB_2019 0x1425c9ca0
#define BSTARRAY_SPECIAL_MEMBERS

namespace bnet {
enum BNetError : unsigned long long { BNETERROR_NONE = 0 };
class HttpResponseInfo;

class UgcContent {
public:
  struct Storage {
    uint64_t q[0x17fc];
  } storage;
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

namespace bnet {
class UgcPagedContentListResult {
public:
  UniquePtr<_impl::FixedVector<UgcContent, 25, 1, _impl::StdAllocator<UgcContent> > > items;
};
}

namespace BSPlatform {
enum BNetResult { BNETRESULT_OK = 0 };
BNetResult GetBNetResult(bnet::BNetError aeError);

class BSBNetLogger {
public:
  static void SubmitResponseForLogging(uint64_t aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arInfo);
};

class BSCreation {
public:
  BSCreation(const bnet::UgcContent& arContent);
  BSCreation(const BSCreation& arOther);
  ~BSCreation();
  uint64_t q[0x21];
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
  friend class BSCreationClubManager;

public:
  bool DeleteRequest(uint64_t aOperationId);

private:
  BSAsyncRequestBase* GetRequest(uint64_t aOperationId) const;
};

class BSCreationClubManager {
private:
  void OnGetAuthoredCreationsList(uint64_t aOperationId,
                                  bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aupResult,
                                  bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

  BSBethesdaPlatform* pParent;
};

void BSCreationClubManager::OnGetAuthoredCreationsList(uint64_t aOperationId,
                                                       bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aupResult,
                                                       bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo) {
  BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

  BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
  if (pRequest) {
    typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> Callback;
    BSAsyncRequest<Callback>* pTypedRequest = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
    if (pTypedRequest) {
      BNetResult result = GetBNetResult(aeErrorCode);
      BSTArray<BSCreation, BSTArrayHeapAllocator> creationsList;
      if (result == BNETRESULT_OK && aupResult.get() && aupResult.get()->items.get()) {
        for (bnet::UgcContent* it = aupResult.get()->items.get()->begin(); it != aupResult.get()->items.get()->end(); ++it)
          creationsList.push_back(BSCreation(*it));
      }
      if (pTypedRequest->callback)
        pTypedRequest->callback(result, aOperationId, creationsList);
    }
    pParent->DeleteRequest(aOperationId);
  }
}
}
}   // namespace f4m_1425c9ca0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
