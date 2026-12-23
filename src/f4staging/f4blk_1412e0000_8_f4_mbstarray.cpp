// src/f4staging/f4blk_1412e0000_8_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1412e8b10
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1412e8b10 {
#define BSTARRAY_SPECIAL_MEMBERS

class BSStorage {
public:
  virtual ~BSStorage();
  virtual size_t GetSize() const = 0;
  virtual size_t GetPosition() const = 0;
  virtual int Seek(size_t, int) const = 0;
  virtual int Read(size_t, void *) const = 0;
  template <class T> int ReadValue(T &value) const {
    T saved;
    int error = Read(sizeof(T), &saved);
    if (!error)
      value = saved;
    return error;
  }
};
namespace BSScript {
class Object {
public:
  void IncRef();
  unsigned DecRef();
  ~Object();
  static void operator delete(void *object) {
    MemoryManager::Instance().Deallocate(object, false);
  }
};
} // namespace BSScript

template <class T> struct BSTSmartPointerIntrusiveRefCount {
  static void Acquire(T *object) {
    if (object)
      object->IncRef();
  }
  static void Release(T *object) {
    if (object && !object->DecRef())
      delete object;
  }
};
template <class T,
          template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
  BSTSmartPointer(const BSTSmartPointer &other) : pPtr(other.pPtr) {
    Policy<T>::Acquire(other.pPtr);
  }
  ~BSTSmartPointer() { Policy<T>::Release(pPtr); }
};
namespace BSScript {
typedef BSTSmartPointer<Object> ObjectPtr;
class IVMSaveLoadInterface {
public:
  struct Methods {
    void *preceding[11];
    bool (*ResolveObject)(const IVMSaveLoadInterface *, unsigned long long,
                          ObjectPtr &);
  } *methods;
};
struct ErrorContext {
  const unsigned long long &objectID;
  const char *const &eventType;
};
struct CachedError {
  struct Header {
    const void *methods;
    const ErrorContext *text;
    explicit Header(const ErrorContext &message);
    ~Header();
  } header;
  struct Text : BSFixedString {
    Text();
    ~Text();
  } cachedString;
  explicit CachedError(const ErrorContext &message) : header(message) {}
};

class IVirtualMachine {
public:
  struct Methods {
    void *preceding[61];
    void (*PostError)(const IVirtualMachine *, const CachedError &, unsigned);
  } *methods;
};
} // namespace BSScript
extern void FUN_14270a120(BSScript::CachedError::Header *);
extern void FUN_14270a140(BSScript::CachedError::Header *);
extern char DAT_142d8e6f0[];
extern void FUN_141b41ca0(BSFixedString *);
extern void FUN_141b41e60(BSFixedString *);

namespace BSScript {
inline CachedError::Header::Header(const ErrorContext &message) {
  FUN_14270a120(this);
  methods = DAT_142d8e6f0;
  text = &message;
}
inline CachedError::Header::~Header() { FUN_14270a140(this); }
inline CachedError::Text::Text() { FUN_141b41ca0(this); }
inline CachedError::Text::~Text() { FUN_141b41e60(this); }
} // namespace BSScript
namespace GameScript {
namespace Internal {
struct EventArray : BSTArray<BSScript::ObjectPtr, BSTArrayHeapAllocator> {
  bool Contains(const BSScript::ObjectPtr &object) const {
    unsigned index = ~0u;
    for (unsigned i = 0; i < size && index == ~0u; ++i)
      if (static_cast<BSScript::ObjectPtr *>(data)[i].pPtr == object.pPtr)
        index = i;
    return index != ~0u;
  }
  void Add(const BSScript::ObjectPtr &object) {
    unsigned index =
        AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this),
                         capacity, sizeof(object));
    if (index != ~0u)
      new (static_cast<BSScript::ObjectPtr *>(data) + index)
          BSScript::ObjectPtr(object);
  }
};
class BroadcastEventManager {
  BSSpinLock EventLock;
  EventArray WantsEvents;

public:
  bool LoadGame(const BSScript::IVMSaveLoadInterface &, const BSStorage &,
                bool &, const char *, const BSScript::IVirtualMachine &);
};

// src: PC_PDB_2019 0x1412e8b10
bool BroadcastEventManager::LoadGame(
    const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
    const BSStorage &aStorage, bool &arDataValid, const char *aEventType,
    const BSScript::IVirtualMachine &aVM) {
  BSAutoLock<BSSpinLock> lock(EventLock);
  unsigned count = 0;
  bool success = !aStorage.ReadValue(count);
  unsigned long long objectID = 0;
  BSScript::ObjectPtr spobject;
  for (unsigned i = 0; i < count && success; ++i) {
    success = !aStorage.ReadValue(objectID);
    if (success) {
      if (aSaveLoadInterface.methods->ResolveObject(&aSaveLoadInterface,
                                                    objectID, spobject)) {
        if (!WantsEvents.Contains(spobject))
          WantsEvents.Add(spobject);
      } else {
        arDataValid = false;
        BSScript::ErrorContext message = {objectID, aEventType};
        BSScript::CachedError error(message);
        aVM.methods->PostError(&aVM, error, 2);
      }
    }
  }
  return success;
}
} // namespace Internal
} // namespace GameScript
}   // namespace f4m_1412e8b10
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
