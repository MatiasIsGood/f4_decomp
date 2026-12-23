// src/f4staging/f4blk_140b60000_c_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <functional>
#include "BSTArray_inst.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"

// @f4 0x140b6c2c0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140b6c2c0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
extern const char DAT_142c4bb83[];
class DynamicMemoryManagementPol {
public:
  static void Deallocate(void *block) {
    MemoryManager::Instance().Deallocate(block, false);
  }
};

template <class T, int N = -1, class Policy = DynamicMemoryManagementPol>
class BSStringT : public Policy {
public:
  BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
  __forceinline ~BSStringT() {
    if (pString) {
      Policy::Deallocate(pString);
      pString = 0;
    }
  }
  const T *c_str() const { return pString ? pString : DAT_142c4bb83; }

  T *pString;
  uint16_t sLen;
  uint16_t sMaxLen;
};

typedef BSStringT<char> BSString;
template <>
class BSTArray<BSString, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator,
                                                  public BSTArrayBase {
public:
  ~BSTArray();
  BSString &operator[](unsigned i) {
    return static_cast<BSString *>(QBuffer())[i];
  }
  unsigned QSize() const { return size; }
};
namespace BSPlatform {
enum BNetResult { Success = 0 };
class BSUserContent;
typedef BSTArray<BSUserContent, BSTArrayHeapAllocator> ContentList;
typedef std::function<void(BNetResult, unsigned __int64, const ContentList &)>
    SearchCallback;
class BSSearchParams {
public:
  int iPage, iCount, eSearchOrder;
  BSString sSearchText, sSearchAuthor;
  BSTArray<BSString, BSTArrayHeapAllocator> Categories;
  BSSearchParams() : iPage(1), iCount(500), eSearchOrder(0) {}
  void ClearCategories();
  void AddCategory(const char *);
};
class BSBethesdaPlatform {
public:
  unsigned __int64 GetSubscribedContentListAsync(SearchCallback);
  unsigned __int64 GetFollowedContentListAsync(SearchCallback);
  unsigned __int64 GetAuthoredContentListAsync(SearchCallback);
  unsigned __int64 GetFeaturedContentListAsync(SearchCallback);
  unsigned __int64 SearchContentAsync(const BSSearchParams &, SearchCallback);
  BNetResult GetCategoriesList(BSTArray<BSString, BSTArrayHeapAllocator> &,
                               bool);
};
} // namespace BSPlatform
template <class L> struct WritePolicy {
  static void Lock(L &lock) { lock.LockForWrite(); }
  static void Unlock(L &lock) { lock.UnlockWrite(); }
};
extern BSReadWriteLock DAT_145a67c00;
extern int DAT_1438add90;
extern BSPlatform::BSBethesdaPlatform *DAT_145a679f0;
extern void *AllocateDefaultAlignedBytes(size_t);
namespace ModManager {
using namespace BSPlatform;
enum ASYNC_REQUEST_TYPE { CategorySearch = 15 };
struct AsyncModRequest {
  virtual ~AsyncModRequest();
  unsigned __int64 requestId;
  unsigned type, status;
  const char *userData;
};
class CategorySearchRequest : public AsyncModRequest {
public:
  CategorySearchRequest(ASYNC_REQUEST_TYPE, unsigned __int64, const char *);
  unsigned _QueriedCategory;
  ContentList _ReturnedContentList;
  static void *operator new(size_t size) {
    return AllocateDefaultAlignedBytes(size);
  }
};
void SearchContentCallbackFn(BNetResult, unsigned __int64, const ContentList &);
void AddAsyncRequest_NoCreate(AsyncModRequest *);

static __forceinline unsigned __int64
SearchContentAsync(const BSSearchParams &searchParams) {
  return DAT_145a679f0->SearchContentAsync(searchParams,
                                           SearchContentCallbackFn);
}

// src: PC_PDB_2019 0x140b6c2c0
void StartCategoryRefresh(unsigned auiCategoryIndex) {
  BSAutoLock<BSReadWriteLock, WritePolicy> lock(DAT_145a67c00);
  BSSearchParams searchParams;
  searchParams.iPage = 1;
  searchParams.iCount = DAT_1438add90 > 0 ? DAT_1438add90 : 1;
  unsigned __int64 requestId = ~0ull;
  switch (auiCategoryIndex) {
  case 3:
    requestId =
        DAT_145a679f0->GetSubscribedContentListAsync(SearchContentCallbackFn);
    break;
  case 4:
    requestId =
        DAT_145a679f0->GetFollowedContentListAsync(SearchContentCallbackFn);
    break;
  case 5:
    requestId =
        DAT_145a679f0->GetAuthoredContentListAsync(SearchContentCallbackFn);
    break;
  case 0:
    requestId =
        DAT_145a679f0->GetFeaturedContentListAsync(SearchContentCallbackFn);
    break;
  case 1:
  case 2:
    break;

  case 6:
    searchParams.eSearchOrder = 2;
    goto search; // Join the shared search call after setting the order.
  case 7:
    searchParams.eSearchOrder = 3;
    goto search; // Join the shared search call after setting the order.
  case 8:
    searchParams.eSearchOrder = 4;
    goto search; // Join the shared search call after setting the order.
  case 9:
    searchParams.eSearchOrder = 1;
    goto search; // Join the shared search call after setting the order.
  case 10:
    searchParams.eSearchOrder = 11;
    goto search; // Join the shared search call after setting the order.
  case 11:
    searchParams.eSearchOrder = 12;
    goto search; // Join the shared search call after setting the order.
  case 12:
    searchParams.eSearchOrder = 13;
    goto search; // Join the shared search call after setting the order.
  case 13:
    searchParams.eSearchOrder = 10;
    goto search; // Join the shared search call after setting the order.
  case 14:
    searchParams.eSearchOrder = 7;
    goto search; // Join the shared search call after setting the order.
  case 15:
    searchParams.eSearchOrder = 8;
    goto search; // Join the shared search call after setting the order.
  case 16:
    searchParams.eSearchOrder = 9;
    goto search; // Join the shared search call after setting the order.
  case 17:
    searchParams.eSearchOrder = 6;
    goto search; // Join the shared search call after setting the order.
  case 18:
    searchParams.eSearchOrder = 15;
    goto search; // Join the shared search call after setting the order.
  default: {
    BSTArray<BSString, BSTArrayHeapAllocator> modCategories;
    unsigned index = auiCategoryIndex - 19;
    searchParams.eSearchOrder = 14;
    searchParams.ClearCategories();
    if (DAT_145a679f0->GetCategoriesList(modCategories, true) == Success &&
        index < modCategories.QSize())
      searchParams.AddCategory(modCategories[index].c_str());
  }
  search:
    requestId = SearchContentAsync(searchParams);
  }
  if (requestId != ~0ull) {
    CategorySearchRequest *request =
        new CategorySearchRequest(CategorySearch, requestId, 0);
    AddAsyncRequest_NoCreate(request);
    if (request)
      request->_QueriedCategory = auiCategoryIndex;
  }
}
} // namespace ModManager
}   // namespace f4m_140b6c2c0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
