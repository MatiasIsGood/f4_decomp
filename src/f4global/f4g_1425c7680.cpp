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

extern const char DAT_14303b2d8[];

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
enum Platform : int;
template <class T> class UniquePtr;
class UgcCreationResult;
struct OptionalBool {
  bool value, present;
};
class UgcCreationInfo {
public:
  UgcCreationInfo(const char *, const char *, Platform);
  ~UgcCreationInfo();
  void AddCategory(const char *);
  char descriptiveFields[0x1368];
  bool hasProductName;
  EditString<128> productName;
  char requirements[0x1b9a - 0x1410];
  OptionalBool isCreationClubContent, isBundle;
  EditString<96> authorEmail;
};
} // namespace bnet
extern void FUN_142594df0(void *, const char *);
extern void FUN_1425bfc00(void *, const char *);
extern bool &FUN_142596590(bnet::OptionalBool *);
extern const char *FUN_14259f540();
extern int FUN_14259be10(int);

struct CreationCallback;
namespace BSPlatform {
enum BNetResult {};
typedef std::function<void(BNetResult, uint64_t, const char *)> Completion;
class BSCreation {
public:
  char header[2];
  bool isBundle;
  CreationString title, description;
  char publishingFields[0x10];
  CreationString authorEmail;
  char contentMetadata[0x30];
  int platform;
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
class BSCreationClubManager {
public:
  BSBethesdaPlatform *pParent;
  BSBNetAccountManager *pAccountManager;
  uint64_t CreateCreationAsync(const BSCreation &, Completion);

private:
  friend struct ::CreationCallback;
  void OnCreateCreation(uint64_t, bnet::UniquePtr<bnet::UgcCreationResult> &&,
                        bnet::BNetError, const bnet::HttpResponseInfo &);
};
} // namespace BSPlatform
using namespace BSPlatform;
extern void FUN_14256edc0(const BSCreation *, Categories *);
extern bool FUN_142576fb0(BSBethesdaPlatform *, uint64_t, BSAsyncRequestBase *);
extern void FUN_1425c31e0(uint64_t, const char *);
extern void *DAT_1430487f8[];
extern void *DAT_143038348[];
extern void *DAT_14303b270[];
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
  ~CallbackBase() {
    vtable = DAT_14303b270;
    if (release)
      release(response);
    response = 0;
    vtable = DAT_143038348;
  }
};
struct CreationCallback : CallbackBase {
  BSCreationClubManager *manager;
  void (BSCreationClubManager::*onCreate)(
      uint64_t, bnet::UniquePtr<bnet::UgcCreationResult> &&, bnet::BNetError,
      const bnet::HttpResponseInfo &);
  CreationCallback(BSCreationClubManager *self) {
    vtable = DAT_1430487f8;
    manager = self;
    onCreate = &BSCreationClubManager::OnCreateCreation;
  }
};
extern Operation FUN_1425e2dc0(void *, const bnet::UgcCreationInfo &,
                               const CreationCallback &);

// src: SYMBOL_MAP 0x1425c7680
uint64_t BSCreationClubManager::CreateCreationAsync(const BSCreation &creation,
                                                    Completion callback) {
  uint64_t id = uint64_t(-1);
  if (pParent && pParent->initialized && pAccountManager &&
      pAccountManager->IsLoggedIn(true)) {
    bnet::UgcCreationInfo info(
        creation.title.c_str(), creation.description.c_str(),
        bnet::Platform(FUN_14259be10(creation.platform)));
    const char *currency = FUN_14259f540();
    info.hasProductName = true;
    info.productName.clear();
    FUN_142594df0(&info.productName, currency);
    if (info.isCreationClubContent.present)
      FUN_142596590(&info.isCreationClubContent) = true;
    else {
      info.isCreationClubContent.value = true;
      info.isCreationClubContent.present = true;
    }
    const char *email = creation.authorEmail.c_str();
    info.authorEmail.clear();
    FUN_1425bfc00(&info.authorEmail, email);
    Categories categories;
    FUN_14256edc0(&creation, &categories);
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
    if (info.isBundle.present) {
      info.isBundle.value = creation.isBundle;
    } else {
      info.isBundle.value = creation.isBundle;
      info.isBundle.present = true;
    }
    Operation op = FUN_1425e2dc0(pAccountManager->GetService(), info,
                                 CreationCallback(this));
    id = op.id;
    if (id != uint64_t(-1)) {
      typedef BSAsyncRequest<Completion> Request;
      Request *request = new Request(op, std::move(callback));
      FUN_142576fb0(pParent, id, request);
      FUN_1425c31e0(id, DAT_14303b2d8);
    }
  }
  return id;
}
