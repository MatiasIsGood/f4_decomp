// src/f4staging/f4blk_142740000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142748070
namespace f4m_142748070 {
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

} // namespace BSScript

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
} // namespace BSScript

class BSStorage {
public:
  virtual ~BSStorage();
  virtual size_t GetSize() const = 0;
  virtual size_t GetPosition() const = 0;
  virtual unsigned Seek(size_t, unsigned) const = 0;
  virtual unsigned Read(size_t, void *) const = 0;
};
typedef unsigned __int64 ObjectHandle;
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, unsigned *);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);
extern void FUN_141b10830(unsigned &, ObjectHandle, unsigned);
extern int FUN_1400431d0(char *, size_t, const char *, ...);
template <class T> class BSTScrapSet;
extern bool FUN_14024c670(BSTScrapSet<unsigned> *, const unsigned &,
                          const unsigned &);

namespace BSScript {
class Object {
public:
  char typeAndState[0x18];
  void *pLockStructure;
  bool hasLock() const {
    return (reinterpret_cast<size_t>(pLockStructure) & 1) != 0;
  }
  void *lockData() const {
    return reinterpret_cast<void *>(reinterpret_cast<size_t>(pLockStructure) &
                                    ~size_t(1));
  }
  void IncRef();
  unsigned DecRef();
  ~Object();
  static void operator delete(void *memory) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
  }
};
struct IVMSaveLoadInterface {
  void *methods;
};
namespace Internal {
class VirtualMachine;
struct VMMethods {
  void *operations[61];
  void (*postError)(VirtualMachine *, const ICachedErrorMessage &, unsigned);
};
struct ScopedObject {
  Object *ptr;
  ScopedObject() : ptr(0) {}
  void Set(Object *value) {
    if (value) {
      ptr = value;
      value->IncRef();
    }
  }
  void release() {
    if (ptr && !ptr->DecRef())
      delete ptr;
  }
};
struct ObjectMap {
  struct Entry {
    ObjectHandle key;
    Object *object;
    Entry *next;
  };
  size_t allocatorState;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  bool find(ObjectHandle handle, ScopedObject &out) const {

    unsigned hash;
    FUN_141b10830(hash, handle, 0);
    Entry *found = 0;
    if (entries) {
      Entry *entry = entries + (size_t(capacity - 1) & hash);
      if (entry && entry->next) {
        while (entry && entry->key != handle) {
          entry = entry->next;
          if (!entry)
            break;
          if (entry == sentinel) {
            entry = 0;
            break;
          }
        }
        found = entry;
      }
    }
    if (found) {
      out.Set(found->object);
      return true;
    }
    return false;
  }
};
class VirtualMachine {
public:
  VMMethods *methods;
  char interfaces[16];
  IVMSaveLoadInterface saver;
  char runtime[0xbec8 - 0x20];
  BSSpinLock LoadTableLock;
  ObjectMap LoadTable;
  template <class T> void report(T text) {
    CachedErrorMessageImpl<T> error(text);
    methods->postError(this, error, 2);
  }

private:
  bool LoadObjects(const BSStorage &, unsigned, bool &,
                   BSTScrapSet<unsigned> &);
};
} // namespace Internal
} // namespace BSScript
extern bool FUN_1426ec8a0(BSScript::Object *, const BSStorage &,
                          const BSScript::IVMSaveLoadInterface *,
                          BSScript::Internal::VirtualMachine *, bool &,
                          unsigned &);
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = category;
  }
  void restore() { DAT_146a8c9c0 = previous; }
};
struct SpinGuard {
  BSSpinLock *lock;
  explicit SpinGuard(BSSpinLock &value) : lock(&value) { lock->Lock(); }
  ~SpinGuard() {
    if (lock)
      lock->Unlock();
  }
};

namespace BSScript {
namespace Internal {
// src: PC_PDB_2019 0x142748070
bool VirtualMachine::LoadObjects(
    const BSStorage &akStorage, unsigned auiObjCount, bool &arbDataValid,
    BSTScrapSet<unsigned> &arkPossiblyDeadlockedStacks) {
  MemoryContext context(20);
  bool success = true;
  ObjectHandle handle = 0;
  {
    SpinGuard guard(LoadTableLock);
    for (unsigned i = 0; i < auiObjCount && success; ++i) {
      ObjectHandle input;
      unsigned result = akStorage.Read(sizeof(input), &input);
      if (!result)
        handle = input;
      success = result == 0;
      if (success) {
        ScopedObject owner;
        LoadTable.find(handle, owner);
        Object *object = owner.ptr;
        bool bobjValid = true;
        unsigned uistackLockedTo = 0;
        success = FUN_1426ec8a0(object, akStorage, this ? &saver : 0, this,
                                bobjValid, uistackLockedTo);
        if (object) {
          if (success && bobjValid) {
            if (object->hasLock() && object->lockData())
              FUN_14024c670(&arkPossiblyDeadlockedStacks, uistackLockedTo,
                            uistackLockedTo);
          } else {
            char serrorText[1024];
            FUN_1400431d0(serrorText, sizeof(serrorText),
                          "Unable to load object 0x%016I64X from save game",
                          handle);
            report(serrorText);
            arbDataValid = false;
          }
          owner.release();
        } else {
          char serrorText[1024];
          FUN_1400431d0(serrorText, sizeof(serrorText),
                        "Object 0x%016I64X not found on load", handle);
          report(serrorText);
          arbDataValid = false;
        }
      } else {
        report("Unable to load object handle from save game");
      }
    }
  }
  context.restore();
  return success;
}
} // namespace Internal
} // namespace BSScript
}   // namespace f4m_142748070

// @f4 0x142748420
namespace f4m_142748420 {
// FUN_142748420  // src: PDB 1.10.155 BSScript::Internal::VirtualMachine::SaveStructs

// src: PDB 1.10.155 (the decorated name in the listing is not in the BSScript namespace)
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    void* data;
};

namespace BSScript {

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

namespace Internal {

class Struct;

// The VM's array of script structs that take part in a save game.
struct StructArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Struct** begin() const {
        return base.size == 0 ? 0 : static_cast<Struct**>(allocator.data);
    }

    Struct** end() const {
        return base.size == 0 ? 0 : static_cast<Struct**>(allocator.data) + base.size;
    }
};

// The error object the VM reports when a struct cannot be written.
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T a_message) : message(a_message) {}

    T message;
    BSFixedString string;
};

class VirtualMachine {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void ReportError(ICachedErrorMessage* error, uint32_t type);

    uint8_t unk_0008[0xbe68 - 8];
    StructArray structs;
};

struct StructVisitor {
    VirtualMachine* vm;
    bool* result;
    void* arg;
};

}  // namespace Internal
}  // namespace BSScript

extern uint32_t FUN_14274dd00(BSScript::Internal::StructVisitor* visitor, BSScript::Internal::Struct*& entry);

bool FUN_142748420(BSScript::Internal::VirtualMachine* vm, void* arg)
{
    bool result = true;

    {
        BSScript::Internal::StructVisitor visitor;
        visitor.vm = vm;
        visitor.result = &result;
        visitor.arg = arg;

        BSScript::Internal::Struct** it = vm->structs.begin();
        BSScript::Internal::Struct** end = vm->structs.end();
        for (; it != end; ++it) {
            if (FUN_14274dd00(&visitor, *it) != 1) {
                break;
            }
        }
    }

    if (!result) {
        BSScript::Internal::CachedErrorMessageImpl<const char*> error("Unable to write structs to save game");
        vm->ReportError(&error, 2);
    }

    return result;
}
}   // namespace f4m_142748420

// @f4 0x142748530
namespace f4m_142748530 {
struct BSFixedString;
void FUN_141b41ca0(BSFixedString *);
void FUN_141b41e60(BSFixedString *);

struct BSFixedString {
  const char *entry;
  BSFixedString() { FUN_141b41ca0(this); }
  ~BSFixedString() { FUN_141b41e60(this); }
};

namespace BSScript {
struct MessageMethods;
struct ICachedErrorMessage {
  MessageMethods *methods;
};
} // namespace BSScript
extern void FUN_14270a120(BSScript::ICachedErrorMessage *);
extern void FUN_14270a140(BSScript::ICachedErrorMessage *);
extern BSScript::MessageMethods DAT_14307fb90, DAT_14307fba8, DAT_142d8dce0;
namespace BSScript {
namespace Internal {
struct ErrorBase : ICachedErrorMessage {
  ErrorBase(MessageMethods &ops) {
    FUN_14270a120(this);
    methods = &ops;
  }
  ~ErrorBase() { FUN_14270a140(this); }
};
struct HandleErrorCapture {
  const unsigned __int64 &handle;
};
struct CachedHandleError : ErrorBase {
  const HandleErrorCapture &message;
  BSFixedString cache;
  CachedHandleError(MessageMethods &ops, const HandleErrorCapture &msg)
      : ErrorBase(ops), message(msg) {}
};
} // namespace Internal
} // namespace BSScript
class BSStorage {
public:
  virtual ~BSStorage();
  virtual size_t GetSize() const = 0;
  virtual size_t GetPosition() const = 0;
  virtual unsigned Seek(size_t, unsigned) const = 0;
  virtual unsigned Read(size_t, void *) const = 0;
};
typedef unsigned __int64 ObjectHandle;
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, unsigned *);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);
extern void FUN_141b10830(unsigned &, ObjectHandle, unsigned);
namespace BSScript {
class Struct {
public:
  volatile long refs;
  void IncRef() { _InterlockedIncrement(&refs); }
  unsigned DecRef() { return _InterlockedDecrement(&refs); }
  ~Struct();
  static void operator delete(void *memory) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
  }
};
struct IVMSaveLoadInterface {
  void *methods;
};
namespace Internal {
class VirtualMachine;
struct VMMethods {
  void *operations[61];
  void (*postError)(VirtualMachine *, const ICachedErrorMessage &, unsigned);
};
struct ScopedStruct {
  Struct *ptr;
  ScopedStruct() : ptr(0) {}
  void Set(Struct *value) {
    if (value) {
      ptr = value;
      value->IncRef();
    }
  }
  void release() {
    if (ptr && !ptr->DecRef())
      delete ptr;
  }
};
struct StructMap {
  struct Entry {
    ObjectHandle key;
    Struct *object;
    Entry *next;
  };
  size_t allocatorState;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  bool find(const ObjectHandle &handle, ScopedStruct &out) const {

    unsigned hash;
    FUN_141b10830(hash, handle, 0);
    Entry *found = 0;
    if (entries) {
      Entry *entry = entries + (size_t(capacity - 1) & hash);
      if (entry && entry->next) {
        while (entry && entry->key != handle) {
          entry = entry->next;
          if (!entry)
            break;
          if (entry == sentinel) {
            entry = 0;
            break;
          }
        }
        found = entry;
      }
    }
    if (found) {
      out.Set(found->object);
      return true;
    }
    return false;
  }
};
class VirtualMachine {
public:
  VMMethods *methods;
  char interfaces[16];
  IVMSaveLoadInterface saver;
  char runtime[0xbec8 - 0x20];
  BSSpinLock LoadTableLock;
  char objectAndHandleTables[0x60];
  StructMap StructLoadTable;
  void reportHandle(MessageMethods &methodsForError,
                    const HandleErrorCapture &capture) {
    CachedHandleError msg(methodsForError, capture);
    methods->postError(this, msg, 2);
  }
  void reportText(const char *text) {
    struct TextError : ErrorBase {
      const char *message;
      BSFixedString cache;
      TextError(const char *value) : ErrorBase(DAT_142d8dce0), message(value) {}
    } error(text);
    methods->postError(this, error, 2);
  }

private:
  bool LoadStructs(const BSStorage &, unsigned, bool &);
};
} // namespace Internal
} // namespace BSScript
extern bool FUN_14271bed0(BSScript::Struct *, const BSStorage &,
                          const BSScript::IVMSaveLoadInterface *,
                          BSScript::Internal::VirtualMachine *, bool &);
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = category;
  }
  void restore() { DAT_146a8c9c0 = previous; }
};
struct SpinGuard {
  BSSpinLock *lock;
  explicit SpinGuard(BSSpinLock &value) : lock(&value) { lock->Lock(); }
  ~SpinGuard() {
    if (lock)
      lock->Unlock();
  }
};

namespace BSScript {
namespace Internal {
// src: PC_PDB_2019 0x142748530
bool VirtualMachine::LoadStructs(const BSStorage &aStorage,
                                 unsigned auiStructCount, bool &arbDataValid) {
  MemoryContext context(20);
  bool success = true;
  ObjectHandle uistructHandle = 0;
  {
    SpinGuard guard(LoadTableLock);
    for (unsigned i = 0; i < auiStructCount && success; ++i) {
      ObjectHandle input;
      unsigned result = aStorage.Read(sizeof(input), &input);
      if (!result)
        uistructHandle = input;
      success = result == 0;
      if (success) {
        ScopedStruct owner;
        StructLoadTable.find(uistructHandle, owner);
        Struct *object = owner.ptr;
        bool bstructValid = true;
        success = FUN_14271bed0(object, aStorage, this ? &saver : 0, this,
                                bstructValid);
        if (object) {
          if (!success || !bstructValid) {
            HandleErrorCapture capture = {uistructHandle};
            reportHandle(DAT_14307fb90, capture);
            arbDataValid = false;
          }
          owner.release();
        } else {
          HandleErrorCapture capture = {uistructHandle};
          reportHandle(DAT_14307fba8, capture);
          arbDataValid = false;
        }
      } else {
        reportText("Unable to load struct handle from save game");
      }
    }
  }
  context.restore();
  return success;
}
} // namespace Internal
} // namespace BSScript
}   // namespace f4m_142748530

// @f4 0x142748970
namespace f4m_142748970 {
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

} // namespace BSScript

namespace BSScript {
class ICachedErrorMessage {
public:
  ICachedErrorMessage();
  virtual ~ICachedErrorMessage();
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
} // namespace BSScript

namespace BSScript {
class IStore {
public:
  virtual ~IStore();
  virtual size_t GetSize() const = 0;
  virtual size_t GetPosition() const = 0;
  virtual unsigned Seek(size_t offset, unsigned origin) const = 0;
  virtual unsigned Read(size_t size, void *out) const = 0;
  virtual unsigned Write(size_t, const void *) = 0;
  virtual void StoreSlot6() = 0;
  virtual void StoreSlot7() = 0;
  virtual const BSFixedString &GetName() const = 0;
};
} // namespace BSScript
using BSScript::IStore;
typedef unsigned __int64 ArrayHandle;
struct ArrayData {
  long references;
};
struct ArrayView {
  struct Pointer {
    ArrayData *ptr;
    void FUN_14275cf90(const Pointer &);
  } object;
  unsigned type;
  ArrayView &operator=(const ArrayView &other) {
    object.FUN_14275cf90(other.object);
    type = other.type;
    return *this;
  }
};
void FUN_142718050(ArrayData *);
struct Heap;
extern Heap DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(Heap *, int *);
void FUN_141b0f2e0(Heap *, ArrayData *, unsigned);
void FUN_141b10830(unsigned *, ArrayHandle, unsigned);
struct ArrayBucket {
  ArrayHandle handle;
  ArrayView array;
  ArrayBucket *next;
};
struct ArrayMap {
  unsigned flags, capacity, freeCount, lastFree;
  ArrayBucket *sentinel;
  void *allocator;
  ArrayBucket *buckets;
  bool find(ArrayHandle handle, ArrayView &value) const {
    unsigned hash;
    FUN_141b10830(&hash, handle, 0);
    ArrayBucket *found = 0;
    if (buckets) {
      ArrayBucket *entry = buckets + (size_t(capacity - 1) & hash);
      if (entry && entry->next) {
        while (entry && entry->handle != handle) {
          entry = entry->next;
          if (!entry)
            break;
          if (entry == sentinel)
            return false;
        }
        found = entry;
      }
    }
    if (found) {
      value = found->array;
      return true;
    }
    return false;
  }
};
struct VM;
struct SaveInterface {
  void *methods;
};
struct VMMethods {
  void *operations[61];
  void (*postError)(VM *, const BSScript::ICachedErrorMessage &, unsigned);
};
struct VM {
  VMMethods *methods;
  char bases[16];
  SaveInterface saver;
  char runtimeState[0xbec8 - 0x20];
  BSSpinLock arrayLock;
  char arrayState[0xbf68 - 0xbed0];
  ArrayMap arrays;
  template <class T> void report(T msg) {
    methods->postError(this, BSScript::Internal::CachedErrorMessageImpl<T>(msg),
                       2);
  }
};
bool FUN_142718450(ArrayData *, unsigned, IStore *, SaveInterface *, VM *,
                   bool *);
void FUN_1400431d0(char *, size_t, const char *, ...);
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned value) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = value;
  }
  void restore() { DAT_146a8c9c0 = previous; }
};
// Reads the saved array handles and loads each array, reporting arrays that are missing or fail to load.
bool FUN_142748970(VM *vm, IStore *store, unsigned count, bool *arraysValid) {
  MemoryContext context(20);
  bool success = true;
  ArrayHandle handle = 0;
  {
    BSAutoLock<BSSpinLock> guard(vm->arrayLock);
    unsigned i = 0;
    for (; i < count && success; ++i) {
      ArrayHandle input;
      int result = store->Read(sizeof(input), &input);
      if (result == 0)
        handle = input;
      success = result == 0;
      if (success) {
        ArrayView array;
        ArrayData *selected = 0;
        array.object.ptr = 0;
        unsigned arrayType = 0;
        array.type = 0;
        if (vm->arrays.find(handle, array)) {
          selected = array.object.ptr;
          arrayType = array.type;
        }
        bool valid = true;
        success = FUN_142718450(selected, arrayType, store, vm ? &vm->saver : 0,
                                vm, &valid);
        if (selected) {
          if (!success || !valid) {
            char message[1024];
            FUN_1400431d0(message, sizeof(message),
                          "Unable to load array 0x%016I64X from save game",
                          handle);
            vm->report(message);
            *arraysValid = false;
          }
          if (!(_InterlockedExchangeAdd(&selected->references, -1) - 1)) {
            ArrayData *data = array.object.ptr;
            FUN_142718050(data);
            if (DAT_1438cce00 != 2)
              FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, data, 0);
          }
        } else {
          char message[1024];
          FUN_1400431d0(message, sizeof(message),
                        "Array 0x%016I64X not found on load", handle);
          vm->report(message);
          *arraysValid = false;
        }
      } else {
        vm->report("Unable to load array handle from save game");
      }
    }
  }
  context.restore();
  return success;
}
}   // namespace f4m_142748970

// @f4 0x142748d00
namespace f4m_142748d00 {
// src: PC_PDB_2019 (BSFixedString: the pooled string entry; constructor 0x141b41ca0, destructor 0x141b41e60)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class BSStorage;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

namespace BSScript
{
class Stack;
class IObjectHandlePolicy;
class IStackCallbackSaveInterface;
class IVMSaveLoadInterface;

// src: PC_PDB_2019 (BSScript::ErrorLogger::Severity)
struct ErrorLogger
{
    enum Severity
    {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
};

// src: PC_PDB_2019 (BSScript::ICachedErrorMessage: constructor 0x14270a120, destructor 0x14270a140)
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

// src: PC_PDB_2019 (BSScript::IVirtualMachine; only the logger slot is called here)
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void Slot1E0();
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& arError, ErrorLogger::Severity aeSeverity) const;   // 0x1e8

    unsigned int uiRefCount;   // 0x08
};

class IVMObjectBindInterface
{
public:
    virtual ~IVMObjectBindInterface();
};

class IVMSaveLoadInterface
{
public:
    virtual ~IVMSaveLoadInterface();
};

namespace Internal
{
// src: PC_PDB_2019 (BSScript::Internal::CachedErrorMessageImpl<T>: the message, then a cached copy of it)
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    explicit CachedErrorMessageImpl(const T& aMessage) : kMessage(aMessage) {}

    T kMessage;               // 0x08
    BSFixedString kCached;    // 0x10
};

namespace
{
// src: PC_PDB_2019 (BSScript::Internal::`anonymous namespace'::WriteStacksFunctor; operator() is 0x14275f520)
struct WriteStacksFunctor
{
    // Q14: the save/load interface and the VM come in as pointers: the game converts this to the interface with a null test
    WriteStacksFunctor(BSStorage& arStorage, const IObjectHandlePolicy& arHandlePolicy, const IVMSaveLoadInterface* apSaveLoadInterface,
                       const IVirtualMachine* apVM, const IStackCallbackSaveInterface& arStackCallbackSaveInterface)
        : rkStorage(arStorage), rkHandlePolicy(arHandlePolicy), pSaveLoadInterface(apSaveLoadInterface), pVM(apVM),
          rkStackCallbackSaveInterface(arStackCallbackSaveInterface), bSuccess(true)
    {
    }

    BSContainer::ForEachResult FUN_14275f520(unsigned int auiStackID, const BSTSmartPointer<Stack>& arspStack);

    BSStorage& rkStorage;                                              // 0x00
    const IObjectHandlePolicy& rkHandlePolicy;                         // 0x08
    const IVMSaveLoadInterface* pSaveLoadInterface;                    // 0x10
    const IVirtualMachine* pVM;                                        // 0x18
    const IStackCallbackSaveInterface& rkStackCallbackSaveInterface;   // 0x20
    bool bSuccess;                                                     // 0x28
};
}

// src: PC_PDB_2019 (BSTHashMap<unsigned int, BSTSmartPointer<Stack>>: 8 bytes, then the scatter table)
class StackMap
{
public:
    struct Entry
    {
        unsigned int uiKey;                 // 0x00
        BSTSmartPointer<Stack> spValue;     // 0x08
        Entry* pNext;                       // 0x10
    };

    // src: reasoned name (an empty slot below the end)
    static bool IsUnoccupied(const Entry* apEntry, const Entry* apEnd) { return apEntry < apEnd && !apEntry->pNext; }

    struct iterator
    {
        iterator(Entry* apEntry, Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin() const
    {
        Entry* pEntry = 0;
        Entry* pEnd = 0;
        if (pEntries)
        {
            pEntry = pEntries;
            pEnd = pEntries + uiCapacity;
            // Q14: the condition in an inline call keeps the game's top-tested loop
            while (IsUnoccupied(pEntry, pEnd))
                ++pEntry;
        }
        return iterator(pEntry, pEnd);
    }
    iterator end() const
    {
        Entry* pEnd = pEntries ? pEntries + uiCapacity : 0;
        return iterator(pEnd, pEnd);
    }

    template <class F>
    void ForEach(F& arFunctor) const
    {
        // Q14: a while loop with the increment after the call; the for form lays the result test out differently
        iterator it = begin();
        const iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != itEnd && eResult == BSContainer::kContinue)
        {
            eResult = arFunctor.FUN_14275f520(it->uiKey, it->spValue);
            ++it;
        }
    }

    void* pPad00;               // 0x00
    unsigned int uiPad08;       // 0x08
    unsigned int uiCapacity;    // 0x0c
    unsigned int uiFree;        // 0x10
    unsigned int uiGood;        // 0x14
    Entry* pSentinel;           // 0x18
    void* pAllocatorPad;        // 0x20
    Entry* pEntries;            // 0x28
};

// src: PC_PDB_2019 (BSScript::Internal::VirtualMachine; only the members used here)
class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface
{
public:
    bool SaveStacks(BSStorage& akStorage) const;

    char cPad20[0x70];                                           // 0x20
    IObjectHandlePolicy& rkHandlePolicy;                         // 0x90
    char cPad98[0x10];                                           // 0x98
    IStackCallbackSaveInterface& rkStackCallbackSaveInterface;   // 0xa8
    char cPadB0[0xbd60 - 0xb0];                                  // 0xb0
    StackMap kAllRunningStacks;                                  // 0xbd60
};

// src: PC_PDB_2019 0x142748d00
bool VirtualMachine::SaveStacks(BSStorage& akStorage) const
{
    bool bSuccess = true;
    // Q14: the functor's scope ends before the error message, so both use the same stack slot as in the game
    {
        WriteStacksFunctor kwriteFunctor(akStorage, rkHandlePolicy, this, this, rkStackCallbackSaveInterface);
        kAllRunningStacks.ForEach(kwriteFunctor);
        bSuccess = kwriteFunctor.bSuccess;
    }
    if (!bSuccess)
    {
        CachedErrorMessageImpl<const char*> kError("Unable to write stacks to save game");
        PostCachedErrorToLogger(kError, ErrorLogger::kError);
    }
    return bSuccess;
}
}
}
}   // namespace f4m_142748d00
