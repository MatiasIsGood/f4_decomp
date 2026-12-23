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

extern void (*DAT_1465a34c0)(void *);

struct CreationString {
  char *text;
  unsigned short length, capacity;
  const char *c_str() const { return text ? text : ""; }
};

struct CategoryIterator {
  CreationString *current;
  ~CategoryIterator() {}
  CategoryIterator(const CategoryIterator &other) : current(other.current) {}
};
class Categories : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  // The category array uses the same one-pointer iterator return as the other
  // array instantiations.
  CategoryIterator FUN_140b7a4a0();
  CategoryIterator FUN_140b7a660();
  __forceinline ~Categories() {
    if (data) {
      unsigned count = size;
      CreationString *s = static_cast<CreationString *>(data);
      if (count) {
        size_t left = count;
        do {
          char *text = s->text;
          if (text) {
            MemoryManager::Instance().Deallocate(text, false);
            s->text = 0;
          }
        } while (++s, --left);
      }
      Deallocate();
      size = 0;
    }
  }
};

// This build imports the container iterator invalidation routine.
extern void (*DAT_142c176f8)(void *);
namespace bnet {
enum BNetError : __int64 {};
class HttpResponseInfo;
template <size_t N> struct EditString : std::_Container_base0 {
  char *first, *last, *end;
  size_t length;
  char buffer[N];
  __forceinline void clear() {
    length = 0;
    buffer[0] = 0;
    DAT_142c176f8(this);
    last = first;
  }
};
template <class T> class UniquePtr;
class UgcPagedContentListResult;
struct OptionalBool {
  bool value, present;
};
namespace _detail {
class UgcFilterInfo {
public:
  UgcFilterInfo();

protected:
  ~UgcFilterInfo();

public:
  void AddCategory(const char *);
  EditString<256> searchText;
  struct CategoryList {
    EditString<64> *first, *inlineBegin;
    size_t capacity, count;
    EditString<64> inlineCategories[40];
  } categories;
  EditString<128> contentName, franchise;
  EditString<10> platform;
  EditString<128> product;
  OptionalBool creationClubContent, studioMods;
};
} // namespace _detail
struct AuthorStorage {
  char *first, *last, *end;
  __forceinline AuthorStorage() : first(0), last(0), end(0) {}
  __forceinline ~AuthorStorage() {
    if (first) {
      DAT_142c176f8(this);
      DAT_1465a34c0(first);
      first = 0;
      last = 0;
      end = 0;
    }
  }
};
struct AuthorName {
  AuthorStorage storage;
  size_t length;
  char buffer[64];
  __forceinline AuthorName() { clear(); }
  __forceinline void clear() {
    length = 0;
    buffer[0] = 0;
    DAT_142c176f8(&storage);
    storage.last = storage.first;
  }
};
struct BrowseParams : public _detail::UgcFilterInfo {
  AuthorName author;
  int sort, order, offset, limit;
  __forceinline BrowseParams(int s, int o, int start, int count)
      : sort(s), order(o), offset(start), limit(count) {}
};
} // namespace bnet
extern void FUN_142594330(void *, const char *, size_t);
extern void FUN_142594e60(void *, const char *, size_t);
extern size_t FUN_14259b740(const char *);
extern void *DAT_1465a22c8;
extern int DAT_1438b09d4, DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern void FUN_142577820(int, const char *, ...);
extern void FUN_142594520(void *, const char *);
extern void FUN_142594b90(void *, const char *);
extern const char *FUN_14259f540();
extern int FUN_14259bf80(int);
extern int FUN_14259beb0(int);
extern int FUN_1425de000();
extern const char *FUN_142596fb0(int);

static __forceinline void assignPlatform(bnet::EditString<10> &dest,
                                         const char *platform) {
  dest.clear();
  if (!platform) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
      FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
    return;
  }
  FUN_142594330(&dest, platform, FUN_14259b740(platform));
}
static __forceinline void assignProduct(bnet::EditString<128> &dest,
                                        const char *currency) {
  dest.clear();
  if (!currency) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
      FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
    return;
  }
  FUN_142594e60(&dest, currency, FUN_14259b740(currency));
}
struct SearchCallback;
namespace BSPlatform {
enum BNetResult {};
class BSUserContent;
typedef std::function<void(
    BNetResult, uint64_t,
    const BSTArray<BSUserContent, BSTArrayHeapAllocator> &)>
    Completion;
class BSSearchParams {
public:
  int offset, limit, searchOrder;
  CreationString searchText, authorName;
};
class BSBNetAccountManager {
public:
  char accountData[16];
  void *service;
  void *GetService() const { return service; }
  bool IsLoggedIn(bool) const;
};
class BSBethesdaPlatform {
public:
  char initializationData[10];
  bool initialized, allPlatforms;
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
  BSAsyncRequestBase(const Operation &op)
      : operation(op), startTime(0), state(0) {
    startTime = std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::system_clock::now().time_since_epoch())
                    .count();
  }
};
template <class Callback> class BSAsyncRequest : public BSAsyncRequestBase {
public:
  Callback callback;
  BSAsyncRequest(const Operation &op, Callback &&fn)
      : BSAsyncRequestBase(op), callback(std::move(fn)) {}
};
class BSModsManager {
public:
  BSBethesdaPlatform *pParent;
  BSBNetAccountManager *pAccountManager;
  uint64_t SearchContentAsync(const BSSearchParams &, Completion);

private:
  friend struct ::SearchCallback;
  void OnSearchContent(uint64_t,
                       bnet::UniquePtr<bnet::UgcPagedContentListResult> &&,
                       bnet::BNetError, const bnet::HttpResponseInfo &);
};
} // namespace BSPlatform
using namespace BSPlatform;
extern void FUN_14256f770(const BSSearchParams *, Categories *);
extern bool FUN_142576fb0(BSBethesdaPlatform *, uint64_t, BSAsyncRequestBase *);
extern void FUN_1425c31e0(uint64_t, const char *);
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
// The response and the function that frees it.
struct ResponseOwner {
  void *response;
  void (*release)(void *);
  ResponseOwner() : response(0), release(0) {}
  ~ResponseOwner() {
    if (release)
      release(response);
    response = 0;
  }
};
struct RootCallback {
  virtual ~RootCallback() {}
};
struct CallbackBase : RootCallback {
  uint64_t id;
  bool active;
  ResponseOwner owner;
  void *userData;
  int result, status;
  void *responseMetadata;
  FixedMessage message;
  FixedDetail detail;
  CallbackBase()
      : id(-1), active(false), owner(), userData(0), result(-1),
        status(-1) {}
  virtual ~CallbackBase() {}
};
struct SearchCallback : CallbackBase {
  BSModsManager *manager;
  void (BSModsManager::*onSearch)(
      uint64_t, bnet::UniquePtr<bnet::UgcPagedContentListResult> &&,
      bnet::BNetError, const bnet::HttpResponseInfo &);
  SearchCallback(BSModsManager *self) {
    manager = self;
    onSearch = &BSModsManager::OnSearchContent;
  }
};
extern Operation FUN_1425e2cd0(void *, const bnet::BrowseParams &,
                               const SearchCallback &);

uint64_t BSModsManager::SearchContentAsync(const BSSearchParams &params,
                                           Completion callback) {
  uint64_t id = uint64_t(-1);
  if (pParent && pParent->initialized && pAccountManager &&
      pAccountManager->IsLoggedIn(true)) {
    int limit = params.limit, offset = params.offset,
        searchOrder = params.searchOrder;
    int order = FUN_14259bf80(searchOrder);
    int sort = FUN_14259beb0(searchOrder);
    bnet::BrowseParams browse(sort, order, offset, limit);
    bnet::_detail::UgcFilterInfo &info = browse;
    const auto &search = params;
    const auto &authorString = search.authorName;
    const char *text = search.searchText.text;
    if (text && *text) {
      info.searchText.clear();
      FUN_142594520(&info.searchText, text);
    }

    const char *author = authorString.text;
    if (author && *author) {
      browse.author.clear();
      FUN_142594b90(&browse.author, author);
    }
    Categories categories;
    FUN_14256f770(&params, &categories);
    {
      CategoryIterator first = categories.FUN_140b7a4a0();
      if (first.current != categories.FUN_140b7a660().current) {
        CreationString *cursor = first.current;
        do {
          info.AddCategory(cursor->c_str());
          ++cursor;
        } while (cursor != categories.FUN_140b7a660().current);
      }
    }
    if (!pParent->allPlatforms) {
      const char *platform = FUN_142596fb0(FUN_1425de000());
      assignPlatform(info.platform, platform);
    }
    const char *currency = FUN_14259f540();
    if (currency && *currency) {
      currency = FUN_14259f540();
      assignProduct(info.product, currency);
    }
    Operation op = FUN_1425e2cd0(pAccountManager->GetService(), browse,
                                 SearchCallback(this));
    id = op.id;
    if (id != uint64_t(-1)) {
      typedef BSAsyncRequest<Completion> Request;
      Request *request = new Request(op, std::move(callback));
      FUN_142576fb0(pParent, id, request);
      FUN_1425c31e0(id, "bnet::Ugc::Browse");
    }
  }
  return id;
}
