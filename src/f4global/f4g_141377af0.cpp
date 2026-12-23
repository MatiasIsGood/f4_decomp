#include "BSScrapArray.h"
#include <intrin.h>
#include <new>

class GameVM;
struct BSFixedString;
void FUN_141b41ca0(BSFixedString *);
void FUN_141b41e60(BSFixedString *);
struct BSFixedString {
  const char *entry;
  BSFixedString() { FUN_141b41ca0(this); }
  ~BSFixedString() { FUN_141b41e60(this); }
};

namespace BSScript {
class ICachedErrorMessage;
}
void FUN_14270a120(BSScript::ICachedErrorMessage *);
void FUN_14270a140(BSScript::ICachedErrorMessage *);
namespace BSScript {
class __declspec(novtable) ICachedErrorMessage {
public:
  ICachedErrorMessage() { FUN_14270a120(this); }
  virtual ~ICachedErrorMessage() { FUN_14270a140(this); }
  virtual void GetErrorMsg(BSFixedString &) const = 0;
};
namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
  T message;
  BSFixedString cache;

public:
  explicit CachedErrorMessageImpl(T text) : message(text) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};
} // namespace Internal
class ErrorLogger {
public:
  enum Severity { kInfo, kWarning, kError, kFatal };

private:
  void PostCachedError(const ICachedErrorMessage &aErrorFunctor, Severity aeSeverity);
  friend class ::GameVM;
  char state[0xa0];
};
} // namespace BSScript

class BSStorage {
public:
  virtual ~BSStorage();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual int Read(unsigned __int64 auiBytes, unsigned char *apBuffer) const;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *object = ptr;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
      delete object;
  }
  T *ptr;
};

namespace GameScript {
class DelayFunctor {
public:
  virtual ~DelayFunctor();
  long refCount;
  unsigned uiID;
  virtual bool v1();
  virtual bool IsLatent();
  static bool LoadAndCreate(const BSStorage &aStorage, unsigned aScriptSaveVersion,
                            BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount> &arspNewFunctor,
                            bool &arDataValid);
};
} // namespace GameScript

template <class T> class BSTCommonLLMessageQueue {
public:
  virtual ~BSTCommonLLMessageQueue();
  virtual bool Push(const T &arItem);
};

extern const void *DAT_142c49db8[];
extern const void *DAT_142c496c8[];
struct ScrapFunctor {
  const void *const *vtable;
  void *allocator;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  void Push(const T &aItem) {
    unsigned capacityNow = capacity;
    ScrapFunctor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = this;
    unsigned index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacityNow, sizeof(T));
    functor.vtable = DAT_142c496c8;
    new (&static_cast<T *>(data)[index]) T(aItem);
  }
};

class GameVM {
  char pad0[0x130];
  BSScript::ErrorLogger kLogger;
  bool LoadDelayFunctorQueue(
      const BSStorage &aStorage, unsigned short aLoadedVersion,
      BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> > *apQueue,
      BSScrapArray<unsigned> &arFailedLatents, bool &arDataValid);
};

// src: PC_PDB_2019 0x141377af0
bool GameVM::LoadDelayFunctorQueue(
    const BSStorage &aStorage, unsigned short aLoadedVersion,
    BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> > *apQueue,
    BSScrapArray<unsigned> &arFailedLatents, bool &arDataValid) {
  __declspec(align(8)) unsigned uiCount;
  const int iError = aStorage.Read(4, (unsigned char *)&uiCount);
  unsigned uiNum = iError == 0 ? uiCount : 0;
  bool bResult = iError == 0;
  BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> spfunctor;
  for (unsigned i = 0; i < uiNum; ++i) {
    if (!bResult)
      break;
    bool functorValid = true;
    bResult = GameScript::DelayFunctor::LoadAndCreate(aStorage, aLoadedVersion, spfunctor, functorValid);
    if (bResult && functorValid) {
      apQueue->Push(spfunctor);
    } else {
      arDataValid = arDataValid && functorValid;
      {
        BSScript::Internal::CachedErrorMessageImpl<const char *> kMessage("Failed to load delayed functor - call will be aborted");
        kLogger.PostCachedError(kMessage, BSScript::ErrorLogger::kError);
      }
      if (spfunctor.ptr->IsLatent()) {
        unsigned uiLatentID = spfunctor.ptr->uiID;
        arFailedLatents.Push(uiLatentID);
      }
    }
  }
  return bResult;
}
