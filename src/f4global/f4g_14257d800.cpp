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

extern const char DAT_142c4bb83[];
extern const char DAT_14303b360[];

struct ContentString {
  char *text;
  unsigned short length, capacity;
  const char *c_str() const { return text ? text : DAT_142c4bb83; }
};

struct CategoryIterator {
  ContentString *current;
  ~CategoryIterator() {}
  CategoryIterator(const CategoryIterator &other) : current(other.current) {}
};
class Categories : public BSTArray<ContentString, BSTArrayHeapAllocator> {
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
enum Platform {};
struct Platforms {
  Platform *first, *last, *end;
  size_t count;
  Platform items[10];
};
class UgcEditInfo {
public:
  UgcEditInfo();
  ~UgcEditInfo();
  void AddCategory(const char *);
  EditString<128> title;
  bool hasTitle;
  EditString<512> description;
  bool hasDescription;
  char contentMetadata[0x1cdf];
  Platforms platforms;
  bool hasPlatforms;
  char remainingOptions[0x57];
};
} // namespace bnet
static_assert(offsetof(bnet::UgcEditInfo, platforms) == 0x1fa8, "platforms");
static_assert(sizeof(bnet::UgcEditInfo) == 0x2048, "edit size");
// Both fixed strings pass their storage address before the source text.
extern void FUN_142594df0(void *, const char *);
extern void FUN_142594780(void *, const char *);
// The platform conversion reads and returns a single 32-bit enumeration.
namespace BSPlatform { enum BNetPlatform : int; }
extern bnet::Platform FUN_14259be10(BSPlatform::BNetPlatform);
// Both capacity calls receive the vector header and a 64-bit element count.
extern void FUN_142598e00(void *, size_t);
extern void FUN_142596240(void *, size_t);

namespace bnet_std {
struct void_t {};
} // namespace bnet_std
struct UpdateCallback;
namespace BSPlatform {
enum BNetResult {};
enum BNetPlatform : int {};
struct PlatformIterator {
  BNetPlatform *current;
  PlatformIterator(BNetPlatform *p) : current(p) {}
  ~PlatformIterator() {}
  PlatformIterator(const PlatformIterator &other) : current(other.current) {}
};
class ContentPlatforms : public BSTArray<BNetPlatform, BSTArrayHeapAllocator> {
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

typedef std::function<void(BNetResult, uint64_t)> Completion;
// The callable pointer follows three words of inline storage. Moving a local
// target calls its virtual move and release methods. A heap target transfers
// ownership without a virtual call.
struct CompletionBase {
  typedef std::_Func_base<void, BNetResult, uint64_t> Callable;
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
  uint64_t UpdateUGCAsync(const BSUserContent &, RequestCompletion);

private:
  friend struct ::UpdateCallback;
  void OnUpdateUGC(uint64_t, bnet_std::void_t &&, bnet::BNetError,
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
extern void *DAT_14303b330[];
extern void *DAT_143038348[];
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
  int result, status;
  void *responseMetadata;
  FixedMessage message;
  FixedDetail detail;
  CallbackBase() : id(-1), active(false), response(0), result(-1), status(-1) {}
  ~CallbackBase() { vtable = DAT_143038348; }
};
struct UpdateCallback : CallbackBase {
  BSModsManager *manager;
  void (BSModsManager::*onUpdate)(uint64_t, bnet_std::void_t &&,
                                   bnet::BNetError,
                                   const bnet::HttpResponseInfo &);
  __forceinline UpdateCallback(BSModsManager *self) {
    vtable = DAT_14303b330;
    manager = self;
    onUpdate = &BSModsManager::OnUpdateUGC;
  }
};
// The edit call returns a proxy through caller storage and takes a bound callback.
extern Operation FUN_1425e3270(void *, const char *, const bnet::UgcEditInfo &,
                               const UpdateCallback &);

static __forceinline void pushPlatform(bnet::Platforms &p,
                                        const bnet::Platform &platform) {
  if (&platform < p.last && p.first <= &platform) {
    // Growing the vector can invalidate a reference to one of its elements.
    size_t offset = &platform - p.first;
    if (p.last == p.end)
      FUN_142598e00(&p, 1);
    const bnet::Platform &source = p.first[offset];
    new (p.last) bnet::Platform(source);
    ++p.last;
  } else {
    if (p.last == p.end)
      FUN_142598e00(&p, 1);
    new (p.last) bnet::Platform(platform);
    ++p.last;
  }
  p.count = p.last - p.first;
}

static __forceinline void addPlatform(bnet::UgcEditInfo &edit,
                                       const bnet::Platform &platform) {
  bnet::Platforms &p = edit.platforms;
  if (p.first != p.last) {
    pushPlatform(p, platform);
  } else {
    size_t newSize = p.count + 1;
    if (newSize > 10) {
      FUN_142596240(&p, newSize);
      pushPlatform(p, platform);
    } else {
      new (&p.items[newSize - 1]) bnet::Platform(platform);
      ++p.count;
    }
  }
  edit.hasPlatforms = true;
}

// RequestCompletion represents the by-value std::function here. Its inline
// move and both cleanup paths dispatch through the stored callable.
// src: PC_PDB_2019 0x14257d800
uint64_t BSModsManager::UpdateUGCAsync(const BSUserContent &arContent,
                                       RequestCompletion aCallback) {
  uint64_t id = uint64_t(-1);
  if (pParent && pParent->bInitialized && pAccountManager &&
      pAccountManager->IsLoggedIn(true)) {
    bnet::UgcEditInfo ugcEditInfo;
    const char *text = arContent.sTitle.c_str();
    ugcEditInfo.title.clear();
    FUN_142594df0(&ugcEditInfo.title, text);
    ugcEditInfo.hasTitle = true;
    text = arContent.sDescription.c_str();
    ugcEditInfo.description.clear();
    FUN_142594780(&ugcEditInfo.description, text);
    ugcEditInfo.hasDescription = true;

    Categories categories;
    FUN_14256d570(&arContent, &categories);
    {
      CategoryIterator first = categories.FUN_140b7a4a0();
      if (first.current != categories.FUN_140b7a660().current) {
        ContentString *it = first.current;
        do {
          ugcEditInfo.AddCategory(it->c_str());
          ++it;
        } while (it != categories.FUN_140b7a660().current);
      }
    }
    ContentPlatforms platforms;
    FUN_14256d3b0(&arContent, &platforms);
    {
      PlatformIterator first = platforms.FUN_142571b10();
      if (first.current != platforms.FUN_142571e20().current) {
        PlatformIterator it = first;
        do {
          addPlatform(ugcEditInfo, FUN_14259be10(*it.current));
          ++it.current;
        } while (it.current != platforms.FUN_142571e20().current);
      }
    }


    Operation asyncProxy =
        FUN_1425e3270(pAccountManager->GetService(), arContent.sContentId.c_str(),
                      ugcEditInfo, UpdateCallback(this));
    id = asyncProxy.id;
    if (id != uint64_t(-1)) {
      typedef BSAsyncRequest<Completion> Request;
      Request *request = new Request(asyncProxy, std::move(aCallback));
      FUN_142576fb0(pParent, id, request);
      FUN_1425c31e0(id, DAT_14303b360);
    }
  }
  return id;
}
