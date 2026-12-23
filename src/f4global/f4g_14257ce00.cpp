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

extern const char DAT_142c67f50[];
extern void (*DAT_1465a34c0)(void *);

struct ContentString {
  char *text;
  unsigned short length, capacity;
  const char *c_str() const { return text ? text : ""; }
};

struct CategoryIterator {
  ContentString *current;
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
      ContentString *s = static_cast<ContentString *>(data);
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
class UgcCreationResult;
// The heap block of the platform list.
struct PlatformBlock {
  int *first, *last, *end;

  __forceinline PlatformBlock() : first(0), last(0), end(0) {}
  __forceinline ~PlatformBlock() {
    if (first) {
      DAT_142c176f8(this);
      DAT_1465a34c0(first);
      first = 0;
      last = 0;
      end = 0;
    }
  }
};

struct Platforms : PlatformBlock {
  size_t count;
  int items[10];
  size_t size() const { return last - first; }
  size_t capacity() const { return end - first; }
  bool empty() const { return first == last; }
  __forceinline Platforms() : count(0) {}
  __forceinline ~Platforms() {
    if (first != last) {
      DAT_142c176f8(this);
      last = first;
    }
    count = 0;
  }
};

class UgcCreationInfo {
public:
  // The constructor takes the platform vector by reference as its third argument.
  void FUN_142584c30(const char *, const char *, Platforms &);
  __forceinline UgcCreationInfo(const char *title, const char *description, Platforms &platforms) {
    FUN_142584c30(title, description, platforms);
  }
  ~UgcCreationInfo();
  EditString<128> m_title;
  EditString<512> m_description;
  bool m_notesSet;
  EditString<256> m_notes;
  struct CategoryList {
    EditString<64> *first, *last, *end;
    size_t count;
    EditString<64> items[40];
  } m_categories;
  bool m_langSet;
  EditString<50> m_lang;
  bool m_productNameSet;
  EditString<128> m_productName;
  char platformAndDependencyData[0x1c20-0x1410];
};
static_assert(sizeof(UgcCreationInfo) == 0x1c20, "creation size");
struct CategoryStorage {
  char *first, *last, *end;
  __forceinline CategoryStorage() : first(0), last(0), end(0) {}
  __forceinline ~CategoryStorage() {
    if (first) {
      DAT_142c176f8(this);
      DAT_1465a34c0(first);
      first = 0;
      last = 0;
      end = 0;
    }
  }
};
struct CategoryName {
  CategoryStorage storage;
  size_t length;
  char buffer[64];
  __forceinline CategoryName(const char *text);
  __forceinline void clear() {
    length = 0;
    buffer[0] = 0;
    DAT_142c176f8(&storage);
    storage.last = storage.first;
  }
};
} // namespace bnet
// Each append receives the buffer, source and length. The category push receives an rvalue by address.
extern void FUN_142594c00(void *, const char *, size_t);
extern void FUN_14259a530(void *, bnet::CategoryName &&);
extern void FUN_142594e60(void *, const char *, size_t);
extern size_t FUN_14259b740(const char *);
extern void *DAT_1465a22c8;
extern int DAT_1438b09d4, DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern void FUN_142577820(int, const char *, ...);
extern const char *FUN_14259f540();
// The platform conversion takes and returns a 32-bit enum.
extern int FUN_14259be10(int);
// Both storage calls pass the vector header and an element count.
extern void FUN_142598c40(void *, size_t);
extern void FUN_142596240(void *, size_t);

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

__forceinline bnet::CategoryName::CategoryName(const char *text) {
  clear();
  if (!text) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
      FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
  } else
    FUN_142594c00(this, text, FUN_14259b740(text));
}

static __forceinline void addCategory(bnet::UgcCreationInfo &info, const char *text) {
  FUN_14259a530(&info.m_categories, bnet::CategoryName(text));
}

struct CreateCallback;
namespace BSPlatform {
enum BNetResult {};
enum BNetPlatform {};
struct PlatformIterator {
  BNetPlatform* current;
  PlatformIterator(BNetPlatform *p) : current(p) {}
  ~PlatformIterator() {}
  PlatformIterator(const PlatformIterator& other) : current(other.current) {}
};
class ContentPlatforms : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  // Each call returns the current platform pointer through caller storage.
  PlatformIterator FUN_142571b10();
  PlatformIterator FUN_142571e20();
  __forceinline ~ContentPlatforms() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};

// @f4-second-body 0x142571b10
PlatformIterator ContentPlatforms::FUN_142571b10() {
  if (!size)
    return PlatformIterator(nullptr);
  return PlatformIterator(static_cast<BNetPlatform *>(data));
}

typedef std::function<void(BNetResult, uint64_t, const char *)> Completion;
// The callable pointer follows three words of inline storage. Moving a local
// target calls its virtual move and release methods. A heap target transfers
// ownership without a virtual call.
struct CompletionBase {
  typedef std::_Func_base<void, BNetResult, uint64_t, const char *> Callable;
  void *storage[3];
  Callable *callable;

  bool local() const { return static_cast<const void *>(callable) == storage; }
  __forceinline void release() {
    if (callable) {
      callable->_Delete_this(!local());
      callable = nullptr;
    }
  }
  __forceinline void moveFrom(CompletionBase &other) {
    if (!other.callable)
      callable = nullptr;
    else if (other.local()) {
      callable = other.callable->_Move(storage);
      other.release();
    } else {
      callable = other.callable;
      other.callable = nullptr;
    }
  }
  ~CompletionBase() throw() { release(); }
};
struct RequestCompletion : CompletionBase {
  __forceinline RequestCompletion(RequestCompletion &&other) { moveFrom(other); }
  ~RequestCompletion() throw() { release(); }
};
static_assert(sizeof(RequestCompletion) == sizeof(Completion), "completion storage");
class BSUserContent {
public:
  bool bIsBrief;
  ContentString sTitle, sDescription, sAuthorName, sAuthorId, sContentId;
};
class BSBNetAccountManager {
public:
  void *pParent;
  int iEntitlementsProductId;
  void *upUser;
  void *GetService() const { return upUser; }
  bool IsLoggedIn(bool) const;
};
class BSBethesdaPlatform {
public:
  char initializationData[10];
  bool bInitialized;
};
struct Operation;
// The proxy starts with the observer that receives the release and copy calls.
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
  static __forceinline void *operator new(size_t bytes) {
    return MemoryManager::Instance().Allocate(bytes, 0, false);
  }
  static void operator delete(void *p) {
    MemoryManager::Instance().Deallocate(p, false);
  }
  virtual ~BSAsyncRequestBase();
  Operation asyncProxy;
  int64_t iCreateTime;
  BSFixedString sName;
  unsigned uNameCrc32;
  __forceinline BSAsyncRequestBase(const Operation &op)
      : asyncProxy(op), iCreateTime(0), uNameCrc32(0) {
    iCreateTime = std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::system_clock::now().time_since_epoch())
                    .count();
  }
};
template <class Callback> class BSAsyncRequest;
// The request embeds the completion storage immediately after its base.
template <> class BSAsyncRequest<Completion> : public BSAsyncRequestBase {
public:
  RequestCompletion callback;
  __forceinline BSAsyncRequest(const Operation &op, RequestCompletion &&fn)
      : BSAsyncRequestBase(op), callback(std::move(fn)) {}
};
class BSModsManager {
public:
  BSBethesdaPlatform *pParent;
  BSBNetAccountManager *pAccountManager;
  // The by-value callback moves from its inline buffer or yields its heap pointer.
  // The PDB declares it as std::function<void(BNetResult, uint64_t, const char *)>;
  // RequestCompletion has the same storage, but std::function's move constructor
  // compiles to a call to _Resetm, where the listing has the move inline.
  uint64_t CreateUGCAsync(const BSUserContent &, RequestCompletion);

private:
  friend struct ::CreateCallback;
  void OnCreateUGC(uint64_t, bnet::UniquePtr<bnet::UgcCreationResult> &&, bnet::BNetError,
                        const bnet::HttpResponseInfo &);
};
} // namespace BSPlatform
using namespace BSPlatform;
// Both queries write into the array supplied after the content pointer.
extern void FUN_14256d570(const BSUserContent *, Categories *);
extern void FUN_14256d3b0(const BSUserContent *, ContentPlatforms *);
// Registration passes the parent object before the ID and request pointer.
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
struct CreateCallback : CallbackBase {
  BSModsManager *manager;
  void (BSModsManager::*onCreate)(
      uint64_t, bnet::UniquePtr<bnet::UgcCreationResult> &&,
      bnet::BNetError, const bnet::HttpResponseInfo &);
  CreateCallback(BSModsManager *self) {
    manager = self;
    onCreate = &BSModsManager::OnCreateUGC;
  }
};
// The service returns its operation through caller storage ahead of the user pointer.
extern Operation FUN_1425e2dc0(void *, const bnet::UgcCreationInfo &,
                               const CreateCallback &);


static __forceinline void grow(bnet::Platforms &p, size_t extra) {
  if (size_t(p.end - p.last) < extra) {
    const size_t limit = size_t(-1) / sizeof(int);
    if (limit - p.size() < extra)
      std::_Xlength_error(DAT_142c67f50);
    const size_t required = p.size() + extra;
    size_t capacity = p.capacity();
    size_t target = capacity;
    if (limit - target / 2 < target)
      target = 0;
    else
      target += target / 2;
    FUN_142598c40(&p, target < required ? required : target);
  }
}

static __forceinline void pushPlatform(bnet::Platforms &p, const int &platform) {
  if (&platform < p.last && p.first <= &platform) {
    size_t offset = &platform - p.first;
    if (p.last == p.end)
      grow(p, 1);
    const int &source = p.first[offset];
    new (p.last) int(source);
    ++p.last;
  } else {
    if (p.last == p.end)
      grow(p, 1);
    new (p.last) int(platform);
    ++p.last;
  }
  p.count = p.size();
}

static __forceinline void addPlatform(bnet::Platforms &p, const int &platform) {
  if (!p.empty()) {
    pushPlatform(p, platform);
  } else {
    size_t newSize = p.count + 1;
    if (newSize > 10) {
      FUN_142596240(&p, newSize);
      pushPlatform(p, platform);
    } else {
      new (&p.items[newSize - 1]) int(platform);
      ++p.count;
    }
  }
}

// src: PC_PDB_2019 0x14257ce00
uint64_t BSModsManager::CreateUGCAsync(const BSUserContent &arContent,
                                      RequestCompletion aCallback) {
  uint64_t id = uint64_t(-1);
  if (pParent && pParent->bInitialized && pAccountManager &&
      pAccountManager->IsLoggedIn(true)) {
    ContentPlatforms platforms;
    FUN_14256d3b0(&arContent, &platforms);
    bnet::Platforms bnetPlatforms;
    {
      PlatformIterator first = platforms.FUN_142571b10();
      if (first.current != platforms.FUN_142571e20().current) {
        PlatformIterator it = first;
        do {
          addPlatform(bnetPlatforms, FUN_14259be10(*it.current));
          ++it.current;
        } while (it.current != platforms.FUN_142571e20().current);
      }
    }

    bnet::UgcCreationInfo ugcCreationInfo(arContent.sTitle.c_str(),
                                          arContent.sDescription.c_str(), bnetPlatforms);
    const char *currency = FUN_14259f540();
    ugcCreationInfo.m_productNameSet = true;
    assignProduct(ugcCreationInfo.m_productName, currency);

    Categories categories;
    FUN_14256d570(&arContent, &categories);
    {
      CategoryIterator first = categories.FUN_140b7a4a0();
      if (first.current != categories.FUN_140b7a660().current) {
        CategoryIterator it = first;
        do {
          addCategory(ugcCreationInfo, it.current->c_str());
          ++it.current;
        } while (it.current != categories.FUN_140b7a660().current);
      }
    }

    Operation asyncProxy = FUN_1425e2dc0(pAccountManager->GetService(),
                                         ugcCreationInfo, CreateCallback(this));
    id = asyncProxy.id;
    if (id != uint64_t(-1)) {
      typedef BSAsyncRequest<Completion> Request;
      Request *request = new Request(asyncProxy, std::move(aCallback));
      FUN_142576fb0(pParent, id, request);
      FUN_1425c31e0(id, "bnet::Ugc::Create");
    }
  }
  return id;
}
