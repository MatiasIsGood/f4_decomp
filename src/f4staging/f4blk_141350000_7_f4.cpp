// src/f4staging/f4blk_141350000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141357d20
namespace f4m_141357d20 {
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *current = ptr;
    if (current)
      current->release();
  }
  T *operator->() const { return ptr; }
};
namespace BSResource {
class Stream {
public:
  virtual ~Stream();
  virtual unsigned DoOpen();
  virtual void DoClose();
  virtual void DoClone();
  virtual void DoGetKey();
  virtual void DoGetInfo();
  virtual unsigned DoRead(void *, size_t, size_t &);
  unsigned totalSize;
  long flags;
  unsigned Open() {

    long previous;
    do {
      previous = flags;
    } while (_InterlockedCompareExchange(&flags, previous | 14, previous) != previous);
    return DoOpen();
  }
  unsigned Read(void *out, size_t size, size_t &actual) {
    return flags & 1 ? 8 : DoRead(out, size, actual);
  }
  void release() {
    long value = flags, next, previous;
    do {
      previous = value;
      next = previous - 0x1000;
      value = _InterlockedCompareExchange(&flags, next, previous);
    } while (value != previous);
    if (!(next & 0xfffff000))
      delete this;
  }
};
typedef BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;
} // namespace BSResource

struct BSFixedString;
void FUN_141b41ca0(BSFixedString *);

struct BSFixedString {
  const char *entry;
  BSFixedString() { FUN_141b41ca0(this); }
  ~BSFixedString();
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

extern int FormatTextBuffer(char *, size_t, const char *, ...);
extern int FUN_141b7d440(const char *, void *, bool, void *);
extern void FUN_141358790(const char *, BSFixedString &);
extern const char *FUN_141b41fe0(const BSFixedString *);
extern const char DAT_142d91380[];
class MemoryManager {
public:
  struct AutoScrapBuffer {
    char *pPtr;
    void FUN_141b0ecc0(size_t, size_t);
    void FUN_141b0ed40();
    AutoScrapBuffer(size_t size, size_t align) { FUN_141b0ecc0(size, align); }
    ~AutoScrapBuffer() { FUN_141b0ed40(); }
  };
};
namespace BSScript {
struct ObjectTypeInfo {
  virtual ~ObjectTypeInfo();
  long refCount;
  void release() {
    if (!_InterlockedDecrement(&refCount))
      delete this;
  }
};
class IVirtualMachine;
struct VMMethods {
  void *interfaceMethods[8];
  bool (*GetScriptObjectType)(IVirtualMachine *, const BSFixedString &,
                              BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &);
  void *scriptOperations[52];
  void (*PostError)(IVirtualMachine *, const ICachedErrorMessage &, unsigned);
};
class IVirtualMachine {
public:
  VMMethods *methods;
};
} // namespace BSScript
namespace GameScript {
// src: PC_PDB_2019 0x141357d20
void PreloadScriptArchive(BSScript::IVirtualMachine &arkVM) {
  char sfilename[260];
  FormatTextBuffer(sfilename, sizeof(sfilename), "%s%s", "Scripts/", "ScriptArchiveOrder.txt");
  BSResource::StreamPtr porderStream;
  if (FUN_141b7d440(sfilename, &porderStream, false, 0) == 0 && porderStream->Open() == 0) {
    unsigned remaining = porderStream->totalSize;
    MemoryManager::AutoScrapBuffer kbuffer(remaining, 8);
    char *cursor = kbuffer.pPtr;
    unsigned offset = 0;
    bool more = true;
    while (more && remaining) {
      size_t actual = 0;
      more = porderStream->Read(cursor + offset, remaining, actual) == 0 && actual != 0;
      remaining -= static_cast<unsigned>(actual);
      offset += static_cast<unsigned>(actual);
    }
    unsigned ulbytesRead = porderStream->totalSize - remaining;
    unsigned length = 0;
    sfilename[0] = 0;
    for (unsigned i = 0; i < ulbytesRead; ++i, ++cursor) {
      char ch = *cursor;
      if (ch != '\r' && ch != '\n' && length < sizeof(sfilename))
        sfilename[length++] = ch;
      else {
        sfilename[length > 259 ? 259 : length] = 0;
        if (sfilename[0]) {
          {
            BSFixedString name;
            FUN_141358790(sfilename, name);
            if (_stricmp(FUN_141b41fe0(&name), "ScriptArchiveOrder") != 0) {
              BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> info;
              arkVM.methods->GetScriptObjectType(&arkVM, name, info);
            }
          }
          sfilename[0] = 0;
          length = 0;
        }
      }
    }
    sfilename[length > 259 ? 259 : length] = 0;
    if (sfilename[0]) {
      BSFixedString name;
      FUN_141358790(sfilename, name);
      if (_stricmp(FUN_141b41fe0(&name), "ScriptArchiveOrder") != 0) {
        BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> info;
        arkVM.methods->GetScriptObjectType(&arkVM, name, info);
      }
    }
  } else {
    BSScript::Internal::CachedErrorMessageImpl<const char *> error(DAT_142d91380);
    arkVM.methods->PostError(&arkVM, error, 1);
  }
}
} // namespace GameScript
}   // namespace f4m_141357d20
