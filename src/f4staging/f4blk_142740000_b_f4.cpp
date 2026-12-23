// src/f4staging/f4blk_142740000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x14274b470
namespace f4m_14274b470 {
class BSFixedString;
void FUN_141b41ca0(BSFixedString *);
void FUN_141b41d40(BSFixedString *, const char *);
void FUN_141b41e60(BSFixedString *);
extern BSFixedString &FUN_141b41ed0(BSFixedString *, const BSFixedString &);
extern const char *FUN_141b41fe0(const BSFixedString *);

class BSFixedString {
public:
  const char *entry;
  BSFixedString() { FUN_141b41ca0(this); }
  explicit BSFixedString(const char *text) { FUN_141b41d40(this, text); }
  ~BSFixedString() { FUN_141b41e60(this); }
  BSFixedString &operator=(const BSFixedString &rhs) {
    return FUN_141b41ed0(this, rhs);
  }
  const char *QString() const { return FUN_141b41fe0(this); }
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
} // namespace BSScript

struct BSStorage {
  virtual ~BSStorage();
  virtual size_t getSize() const = 0;
  virtual size_t getPosition() const = 0;
  virtual int seek(size_t, int) const = 0;
  virtual int read(size_t, unsigned char *) const = 0;
  virtual int write(size_t, const unsigned char *) = 0;
  struct Buffer {
    size_t size;
    char *start;
    char *cursor;
  };
  unsigned references;
  unsigned char streamFlags[4];
  Buffer *buffer;
  bool buffered;
  int FUN_140466520(size_t);
  template <class T> int writeValue(T value) {
    if (!buffered || !buffer)
      return write(sizeof(T), reinterpret_cast<const unsigned char *>(&value));
    int result = FUN_140466520(sizeof(T));
    if (result)
      return result;
    Buffer &active = *buffer;
    *reinterpret_cast<T *>(active.cursor) = value;
    active.cursor += sizeof(T);
    return 0;
  }
};
extern int FUN_1412cf070(BSStorage *, unsigned __int64);
extern int FormatTextBuffer(char *, size_t, const char *, ...);
extern const char DAT_14307dc08[];
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct ScopedMemoryContext {
  unsigned previous;
  ScopedMemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x12; }
  ~ScopedMemoryContext() { DAT_146a8c9c0 = previous; }
};

namespace BSScript {
class ObjectTypeInfo;
class Object;
struct IVMSaveLoadInterface {
  virtual ~IVMSaveLoadInterface();
  virtual bool SaveGame(BSStorage &, const void *, bool) = 0;
  virtual bool LoadGame(const BSStorage &, const void *, bool &, bool &) = 0;
  virtual void MarkSaveInvalid(BSStorage &) = 0;
  virtual unsigned short GetSaveGameVersion() const = 0;
  virtual void CleanupSave() = 0;
  virtual void CleanupLoad() = 0;
  virtual void DropAllRunningData() = 0;
  virtual unsigned __int64 GetSaveHandleForObject(const Object *) const = 0;
};
class ObjectTypeInfo {
public:
  virtual ~ObjectTypeInfo();
  long refCount;
  BSFixedString sName;
};
template <class T> class SmartPtr {
public:
  T *ptr;
  SmartPtr() : ptr(0) {}
  SmartPtr &operator=(const SmartPtr &other) {
    T *old = ptr;
    ptr = other.ptr;
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
    return *this;
  }
  ~SmartPtr() {
    if (ptr && !_InterlockedDecrement(&ptr->refCount))
      delete ptr;
  }
  T *operator->() const { return ptr; }
  operator bool() const { return ptr != 0; }
};
class Object {
public:
  unsigned flags;
  SmartPtr<ObjectTypeInfo> pType;
  BSFixedString sCurrentState;
  bool SaveObject(BSStorage &, const IVMSaveLoadInterface &,
                  const void *) const;
  static bool SaveEmptyObject(BSStorage &, const IVMSaveLoadInterface &);
};
extern bool FUN_1426ec220(const Object *, BSStorage &,
                          const IVMSaveLoadInterface &, const void *);
extern bool FUN_1426ec6c0(BSStorage &, const IVMSaveLoadInterface &);
struct IObjectHandlePolicy {
  struct Methods {
    void *preceding[15];
    void (*ConvertHandleToString)(IObjectHandlePolicy *, unsigned __int64,
                                  BSFixedString &);
  } *methods;
};
struct VirtualMachine {
  struct Methods {
    void *preceding[61];
    void (*PostError)(const VirtualMachine *, const ICachedErrorMessage &,
                      unsigned);
  } *methods;
};
namespace Internal {
// src: PC_PDB_2019 0x14274b470
struct WriteSingleObjectFunctor {
  BSStorage &arkStorage;
  IObjectHandlePolicy &rkHandlePolicy;
  const IVMSaveLoadInterface &rkSaveLoadInterface;
  const VirtualMachine &rkVM;
  unsigned __int64 handle;
  bool bSuccess;
  void WriteObjectToDisk(const Object *apObj);
};
void WriteSingleObjectFunctor::WriteObjectToDisk(const Object *apObj) {
  if (apObj) {
    unsigned __int64 objectHandle =
        rkSaveLoadInterface.GetSaveHandleForObject(apObj);
    bSuccess = bSuccess && FUN_1412cf070(&arkStorage, objectHandle) == 0;
    bSuccess = bSuccess &&
               FUN_1426ec220(apObj, arkStorage, rkSaveLoadInterface, &rkVM);
    if (!bSuccess) {
      ScopedMemoryContext context;
      char serrorText[1024];
      BSFixedString sobjTypeName("<unknown>");
      SmartPtr<ObjectTypeInfo> spType;
      if (apObj->pType) {
        spType = apObj->pType;
        sobjTypeName = spType->sName;
      }
      BSFixedString sobjectAttachedTo;
      rkHandlePolicy.methods->ConvertHandleToString(&rkHandlePolicy, handle,
                                                    sobjectAttachedTo);
      FormatTextBuffer(serrorText, sizeof(serrorText), DAT_14307dc08,
                       sobjTypeName.QString(), sobjectAttachedTo.QString());
      const VirtualMachine &vm = rkVM;
      CachedErrorMessageImpl<char *> msg(serrorText);
      vm.methods->PostError(&vm, msg, 2);
    }
  } else {
    bSuccess = bSuccess && arkStorage.writeValue(0u) == 0;
    bSuccess = bSuccess && FUN_1426ec6c0(arkStorage, rkSaveLoadInterface);
    if (!bSuccess) {
      const VirtualMachine &vm = rkVM;
      CachedErrorMessageImpl<const char *> msg(
          "Failed to write Null object to save game");
      vm.methods->PostError(&vm, msg, 2);
    } else {
      const VirtualMachine &vm = rkVM;
      CachedErrorMessageImpl<const char *> msg(
          "Null object written to save game");
      vm.methods->PostError(&vm, msg, 1);
    }
  }
}
} // namespace Internal
} // namespace BSScript
}   // namespace f4m_14274b470
