#define _VARIADIC_MAX 10
#define BSTARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "f4_common.h"
#include <chrono>
#include <functional>
#include <new>

// This build imports the container iterator invalidation routine.
extern void (*DAT_142c176f8)(void *);
namespace bnet {
enum BNetError : __int64 {};
class HttpResponseInfo;
template <size_t N> struct EditString : std::_Container_base0 {
  char *first, *last, *end;
  size_t length;
  char buffer[N];
  void clear() {
    length = 0;
    buffer[0] = 0;
    DAT_142c176f8(this);
    last = first;
  }
};
enum Platform : int;
template <class T> class UniquePtr;

struct OptionalBool {
  bool value, present;
};

class UgcContent;
namespace _impl {
template <class T> class StdAllocator;
template <class T, int Count, int Grow, class Alloc> class FixedVector;
} // namespace _impl
typedef _impl::FixedVector<UgcContent, 25, 1, _impl::StdAllocator<UgcContent>>
    Contents;
namespace _detail {
class UgcFilterInfo {
public:
  UgcFilterInfo();

protected:
  ~UgcFilterInfo();

public:
  char m_searchFields[4480];
  EditString<10> m_platform;
  EditString<128> m_product;
  OptionalBool m_creationClubContent, m_creationClubStudioMods;
};
} // namespace _detail
} // namespace bnet
extern void (*DAT_1465a34c0)(void *);
struct CharStorage : std::_Container_base0 {
  char *first, *last, *end;
  CharStorage() : first(0), last(0), end(0) {}
  ~CharStorage() {
    if (first) {
      DAT_142c176f8(this);
      DAT_1465a34c0(first);
      first = 0;
      last = 0;
      end = 0;
    }
  }
};
struct AuthorName : CharStorage {
  size_t length;
  char buffer[64];
  AuthorName() : length(0) {
    buffer[0] = 0;
    DAT_142c176f8(this);
    last = first;
  }
};
struct ContentFilter : bnet::_detail::UgcFilterInfo {
  AuthorName author;
  int sort, order, page, count;
  __forceinline ContentFilter(int key, int direction, int firstPage,
                              int pageSize)
      : sort(key), order(direction), page(firstPage), count(pageSize) {}
};
extern int FUN_14259bf80(int);
extern int FUN_14259beb0(int);
extern int FUN_1425de000();
extern const char *FUN_142596fb0(int);
extern void FUN_1425942c0(void *, const char *);
extern void FUN_142594df0(void *, const char *);
extern bool &FUN_142596590(bnet::OptionalBool *);
extern const char *FUN_14259f540();
struct CreationCallback;
namespace BSPlatform {
enum BNetResult {};
class BSCreation;
typedef std::function<void(BNetResult, uint64_t,
                           const BSTArray<BSCreation, BSTArrayHeapAllocator> &)>
    Completion;
struct SearchText {
  char *text;
  unsigned short length, capacity;
  SearchText() : text(0), length(0), capacity(0) {}
};
struct BSSearchParams {
  int iPage, iCount, eSearchOrder;
  SearchText sSearchText, sSearchAuthor;
  BSTArray<SearchText, BSTArrayHeapAllocator> Categories;
  BSSearchParams() : iPage(1), iCount(500), eSearchOrder(0) {}
  ~BSSearchParams();
};
typedef BSTArray<unsigned, BSTArrayHeapAllocator> Entitlements;
class BSBethesdaPlatform {
public:
  char initializationData[10];
  bool initialized;
};
struct Operation;
extern void FUN_142597100(Operation *);
extern void FUN_1425ada40(Operation *, const Operation *);
struct Operation {
  void *observer[3];
  uint64_t id;
  Operation(const Operation &o) { FUN_1425ada40(this, &o); }
  ~Operation() { FUN_142597100(this); }
};
class BSAsyncRequestBase {
public:
  __forceinline static void *operator new(size_t bytes) {
    return MemoryManager::Instance().Allocate(bytes, 0, false);
  }
  static void operator delete(void *p) {
    MemoryManager::Instance().Deallocate(p, false);
  }
  virtual ~BSAsyncRequestBase();
  Operation operation;
  int64_t startTime;
  BSFixedString name;
  unsigned state;
  BSAsyncRequestBase(const Operation &asyncProxy)
      : operation(asyncProxy), startTime(0), state(0) {
    startTime = std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::system_clock::now().time_since_epoch())
                    .count();
  }
};
template <class Callback> class BSAsyncRequest : public BSAsyncRequestBase {
public:
  Callback callback;
  BSAsyncRequest(const Operation &asyncProxy, Callback &&fn)
      : BSAsyncRequestBase(asyncProxy), callback(std::move(fn)) {}
};
class BSCreationClubManager {
public:
  BSBethesdaPlatform *pParent;

  uint64_t GetCreationsListFromVccsEntitlementsAsync(const Entitlements &,
                                                     Completion);

private:
  friend struct ::CreationCallback;
  void OnGetCreationsListFromVccsEntitlements(
      uint64_t, bnet::UniquePtr<bnet::Contents> &&, bnet::BNetError,
      const bnet::HttpResponseInfo &);
};
} // namespace BSPlatform
using namespace BSPlatform;
extern bool FUN_142576fb0(BSBethesdaPlatform *, uint64_t, BSAsyncRequestBase *);
extern void FUN_1425c31e0(uint64_t, const char *);
extern void *DAT_143048668[];
extern void *DAT_143038348[];
extern void *DAT_14303b6e0[];
struct FixedMessage {
  size_t length;
  char text[0x208];
  FixedMessage() : length(0) { text[0] = 0; }
};
struct FixedDetail {
  size_t length;
  char text[0x200];
  FixedDetail() : length(0) { text[0] = 0; }
};
struct CallbackBase {
  void **vtable;
  uint64_t id;
  bool active;
  void *response;
  void (*release)(void *);
  void *userData;
  int result, status;
  void *responseMetadata;
  FixedMessage message;
  FixedDetail detail;
  CallbackBase()
      : id(-1), active(false), response(0), release(0), userData(0), result(-1),
        status(-1) {}
  __forceinline ~CallbackBase() {
    vtable = DAT_14303b6e0;
    if (release)
      release(response);
    response = 0;
    vtable = DAT_143038348;
  }
};
struct CreationCallback : CallbackBase {
  BSCreationClubManager *manager;
  void (BSCreationClubManager::*onCreate)(uint64_t,
                                          bnet::UniquePtr<bnet::Contents> &&,
                                          bnet::BNetError,
                                          const bnet::HttpResponseInfo &);
  __forceinline CreationCallback(BSCreationClubManager *self) {
    vtable = DAT_143048668;
    manager = self;
    onCreate = &BSCreationClubManager::OnGetCreationsListFromVccsEntitlements;
  }
};

struct IdSpan {
  const uint64_t *data;
  size_t count;
};
extern Operation FUN_1425e3ea0(const IdSpan &, const ContentFilter &,
                               const CreationCallback &);
extern const char DAT_143048720[];
struct EntitlementIterator {
  const unsigned *current;
  const unsigned &operator*() const { return *current; }
  bool operator!=(const EntitlementIterator &rhs) const {
    return current != rhs.current;
  }
  EntitlementIterator &operator++() {
    ++current;
    return *this;
  }
  EntitlementIterator() {}
  EntitlementIterator(const EntitlementIterator &other)
      : current(other.current) {}
  ~EntitlementIterator() {}
};
struct EntitlementRange : Entitlements {
  EntitlementIterator FUN_1403724f0() const;
  EntitlementIterator FUN_1403725b0() const;
};
struct ExpandedIds : BSTArray<uint64_t, BSTArrayHeapAllocator> {
  __forceinline explicit ExpandedIds(unsigned count) {
    InitialReserve(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), count,
                   sizeof(uint64_t));
  }
  __forceinline void append(unsigned id) {
    unsigned index =
        AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this),
                         capacity, sizeof(uint64_t));
    new (static_cast<uint64_t *>(data) + index) uint64_t(id);
  }
  __forceinline ~ExpandedIds() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};
// src: PC_PDB_2019 0x1425c6a00
uint64_t BSCreationClubManager::GetCreationsListFromVccsEntitlementsAsync(
    const Entitlements &arEntitlementIdList, Completion aCallback) {
  uint64_t id = uint64_t(-1);
  if (pParent && pParent->initialized && arEntitlementIdList.size > 0) {
    BSSearchParams searchParams;
    int count = searchParams.iCount, page = searchParams.iPage;
    int order = searchParams.eSearchOrder;
    ContentFilter browseInfo(FUN_14259beb0(order), FUN_14259bf80(order), page,
                             count);
    const char *platform = FUN_142596fb0(FUN_1425de000());
    browseInfo.m_platform.clear();
    FUN_1425942c0(&browseInfo.m_platform, platform);
    const char *currency = FUN_14259f540();
    browseInfo.m_product.clear();
    FUN_142594df0(&browseInfo.m_product, currency);
    if (browseInfo.m_creationClubContent.present)
      FUN_142596590(&browseInfo.m_creationClubContent) = true;
    else {
      browseInfo.m_creationClubContent.value = true;
      browseInfo.m_creationClubContent.present = true;
    }
    ExpandedIds entitlementIdList(arEntitlementIdList.size);
    {
      const EntitlementRange &range =
          static_cast<const EntitlementRange &>(arEntitlementIdList);
      EntitlementIterator cursor, end;
      {
        EntitlementIterator first = range.FUN_1403724f0();
        {
          EntitlementIterator last = range.FUN_1403725b0();
          end = last;
        }
        cursor = first;
      }
      for (; cursor != end; ++cursor)
        entitlementIdList.append(*cursor);
    }
    IdSpan entitlementIdListView = {
        static_cast<const uint64_t *>(entitlementIdList.data),
        entitlementIdList.size};
    Operation asyncProxy = FUN_1425e3ea0(entitlementIdListView, browseInfo,
                                         CreationCallback(this));
    id = asyncProxy.id;
    if (id != uint64_t(-1)) {
      typedef BSAsyncRequest<Completion> Request;
      Request *request = new Request(asyncProxy, std::move(aCallback));
      FUN_142576fb0(pParent, id, request);
      FUN_1425c31e0(id, DAT_143048720);
    }
  }
  return id;
}
