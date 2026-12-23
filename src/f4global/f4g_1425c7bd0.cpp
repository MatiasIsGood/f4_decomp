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

struct CreationString {
  char *text;
  unsigned short length, capacity;
  const char *c_str() const { return text ? text : DAT_142c4bb83; }
};

struct CategoryIterator {
  CreationString *current;
  CategoryIterator(const CategoryIterator &other) : current(other.current) {}
};
class Categories : public BSTArray<CreationString, BSTArrayHeapAllocator> {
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
  void clear() {
    length = 0;
    buffer[0] = 0;
    DAT_142c176f8(this);
    last = first;
  }
};
struct Platforms {
  int *first, *last, *end;
  size_t count;
  int items[10];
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
extern void FUN_142594df0(void *, const char *);
extern void FUN_142594780(void *, const char *);
extern int FUN_14259be10(int);
extern void FUN_14259a850(void *, const int *);
extern void FUN_142596240(void *, size_t);

namespace bnet_std {
struct void_t {};
} // namespace bnet_std
struct UpdateCallback;
namespace BSPlatform {
enum BNetResult {};
typedef std::function<void(BNetResult, uint64_t)> Completion;
class BSCreation {
public:
  char header[8];
  CreationString title, description;
  char contentMetadata[0x50];
  int platform;
  char publishData[0x1c];
  CreationString contentID;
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
  static void *operator new(size_t bytes) {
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
class BSCreationClubManager {
public:
  BSBethesdaPlatform *pParent;
  BSBNetAccountManager *pAccountManager;
  uint64_t UpdateCreationAsync(const BSCreation &, Completion);

private:
  friend struct ::UpdateCallback;
  void OnUpdateCreation(uint64_t, bnet_std::void_t &&, bnet::BNetError,
                        const bnet::HttpResponseInfo &);
};
} // namespace BSPlatform
using namespace BSPlatform;
extern void FUN_14256edc0(const BSCreation *, Categories *);
extern bool FUN_142576fb0(BSBethesdaPlatform *, uint64_t, BSAsyncRequestBase *);
extern void FUN_1425c31e0(uint64_t, const char *);
extern void *DAT_143048590[];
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
  BSCreationClubManager *manager;
  void (BSCreationClubManager::*onUpdate)(uint64_t, bnet_std::void_t &&,
                                          bnet::BNetError,
                                          const bnet::HttpResponseInfo &);
  UpdateCallback(BSCreationClubManager *self) {
    vtable = DAT_143048590;
    manager = self;
    onUpdate = &BSCreationClubManager::OnUpdateCreation;
  }
};
extern Operation FUN_1425e3270(void *, const char *, const bnet::UgcEditInfo &,
                               const UpdateCallback &);

// src: symbol map for the creation club manager
uint64_t BSCreationClubManager::UpdateCreationAsync(const BSCreation &creation,
                                                    Completion callback) {
  uint64_t id = uint64_t(-1);
  if (pParent && pParent->initialized && pAccountManager &&
      pAccountManager->IsLoggedIn(true)) {
    bnet::UgcEditInfo edit;
    const char *text = creation.title.c_str();
    edit.title.clear();
    FUN_142594df0(&edit.title, text);
    edit.hasTitle = true;
    text = creation.description.c_str();
    edit.description.clear();
    FUN_142594780(&edit.description, text);
    edit.hasDescription = true;
    {
      int platform = FUN_14259be10(creation.platform);
      bnet::Platforms &p = edit.platforms;
      if (p.first != p.last) {
        FUN_14259a850(&p, &platform);
        p.count = p.last - p.first;
      } else {
        size_t newSize = p.count + 1;
        if (newSize > 10) {
          FUN_142596240(&p, newSize);
          FUN_14259a850(&p, &platform);
          p.count = p.last - p.first;
        } else {
          new (&p.items[newSize - 1]) int(platform);
          ++p.count;
        }
      }
    }
    edit.hasPlatforms = true;
    Categories categories;
    FUN_14256edc0(&creation, &categories);
    {
      CategoryIterator first = categories.FUN_140b7a4a0();
      CategoryIterator last = categories.FUN_140b7a660();
      CreationString *s = first.current;
      CreationString *end = last.current;
      for (; s != end; ++s)
        edit.AddCategory(s->c_str());
    }
    Operation op =
        FUN_1425e3270(pAccountManager->GetService(), creation.contentID.c_str(),
                      edit, UpdateCallback(this));
    id = op.id;
    if (id != uint64_t(-1)) {
      typedef BSAsyncRequest<Completion> Request;
      Request *request = new Request(op, std::move(callback));
      FUN_142576fb0(pParent, id, request);
      FUN_1425c31e0(id, DAT_14303b360);
    }
  }
  return id;
}
