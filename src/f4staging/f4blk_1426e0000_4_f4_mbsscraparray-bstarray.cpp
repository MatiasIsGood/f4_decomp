// src/f4staging/f4blk_1426e0000_4_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x1426e40e0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("PAD")
namespace f4m_1426e40e0 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// Private BSFixedString: the shared header declares no members; the function
// calls its default constructor and destructor (out of line in the listing).
class BSFixedString {
public:
  BSFixedString();
  ~BSFixedString();
  const char *data;
};

// Private BSStorage: only the virtual slots this function calls are named.
class BSStorage {
public:
  virtual ~BSStorage();
  virtual unsigned __int64 GetSize() const = 0;
  virtual unsigned __int64 GetPosition() const = 0;
  virtual unsigned Seek(unsigned __int64, unsigned) const = 0;
  virtual unsigned Read(unsigned __int64 auiBytes, void *apBuffer) const = 0;
};

// Pads stand in for the virtual functions this function never calls, so the
// two used slots land at the game's vtable offsets (0x30 and 0x198).
namespace BSScript {
struct IHandleReaderWriter;
struct IObjectHandlePolicy {
  virtual ~IObjectHandlePolicy();
  virtual void Slot1() = 0;
  virtual void Slot2() = 0;
  virtual void Slot3() = 0;
  virtual void Slot4() = 0;
  virtual void Slot5() = 0;
  virtual unsigned __int64 EmptyHandle() const = 0;
};
class IVirtualMachine {
public:
  virtual ~IVirtualMachine();
#define PAD(n) virtual void Slot##n() = 0;
  PAD(1) PAD(2) PAD(3) PAD(4) PAD(5) PAD(6) PAD(7) PAD(8) PAD(9) PAD(10)
  PAD(11) PAD(12) PAD(13) PAD(14) PAD(15) PAD(16) PAD(17) PAD(18) PAD(19) PAD(20)
  PAD(21) PAD(22) PAD(23) PAD(24) PAD(25) PAD(26) PAD(27) PAD(28) PAD(29) PAD(30)
  PAD(31) PAD(32) PAD(33) PAD(34) PAD(35) PAD(36) PAD(37) PAD(38) PAD(39) PAD(40)
  PAD(41) PAD(42) PAD(43) PAD(44) PAD(45) PAD(46) PAD(47) PAD(48) PAD(49) PAD(50)
#undef PAD
  virtual IObjectHandlePolicy &GetObjectHandlePolicy() = 0;
};
} // namespace BSScript

// Callees declared by address. The two private handle-reader and scrap-array
// types are not modeled, so those parameters are untyped pointers (the listing
// passes plain addresses either way).
extern void FUN_1426ff320(void *self);
extern bool FUN_1426e4b20(const BSStorage &aStorage, const void *aHandleReaderWriter,
                          unsigned short ausHandleVersion, void *arpBoundInfo);
extern void FUN_1426e3080(void *self, unsigned __int64 auiCObjHandle,
                          const void *akBoundScripts);
extern void FUN_1426e7bb0(void *self, void *aFunctorOrString, int aSeverity);
extern const char DAT_143079840[56];
extern __declspec(thread) unsigned DAT_146a8c9c0;

namespace BSScript {
class BoundScript {
public:
  long refCount;
  BSFixedString sType;
  ~BoundScript() { FUN_1426ff320(this); }
  static void operator delete(void *ptr) {
    MemoryManager::Instance().Deallocate(ptr, false);
  }
};
} // namespace BSScript

// Private BSTSmartPointer: the release is inlined in the listing (lock dec, then
// ~BoundScript and MemoryManager::Deallocate), so the body is written out.
template <class T> class BSTSmartPointer {
public:
  BSTSmartPointer() : ptr(0) {}
  __forceinline ~BSTSmartPointer() {
    T *previous = ptr;
    if (previous && _InterlockedDecrement(&previous->refCount) == 0)
      delete previous;
  }
  T *ptr;
};

// Private BSScrapArray<T>: the shared header has only the allocator. The
// constructor and destructor are inlined in the listing.
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  __forceinline explicit BSScrapArray(unsigned count) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    size = 0; // the listing stores the count after the BSTArrayBase constructor
    if (InitialReserve(functor, count, sizeof(T)) && count) {
      T *items = static_cast<T *>(data);
      for (unsigned i = 0; i < count; ++i)
        new (&items[i]) T();
      size = count;
    }
  }
  __forceinline ~BSScrapArray() {
    if (data) {
      T *items = static_cast<T *>(data);
      unsigned count = size;
      for (unsigned i = 0; i < count; ++i)
        items[i].~T();
      Deallocate();
      size = 0;
    }
  }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = category;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

typedef BSTSmartPointer<BSScript::BoundScript> BoundScriptPtr;

namespace BSScript {
class ObjectBindPolicy {
public:
  virtual ~ObjectBindPolicy();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void ReadExtraInfo(unsigned __int64 auiCObjHandle,
                             unsigned short ausHandleVersion,
                             const IHandleReaderWriter &akHandleReaderWriter,
                             const BSStorage &akStorage);

  void LoadFromBoundInfoBuffer(unsigned __int64 auiCObjHandle,
                               const IHandleReaderWriter &akHandleReaderWriter,
                               const BSStorage &akStorage);

  IVirtualMachine *pVM;
  void *pBindInterface;
  BSSpinLock kAttachedScriptsLock;
  char kAttachedScripts[48]; // hash map, untouched here: size only
};
} // namespace BSScript

template <class T> static __forceinline T ReadOrZero(const BSStorage &aStorage) {
  // The listing gives each read buffer its own 8-byte frame slot (the 2-byte
  // values would otherwise share one), so the buffer is an 8-byte union.
  union {
    T value;
    unsigned __int64 slot;
  } read;
  T result = 0;
  if (aStorage.Read(sizeof(T), &read.value) == 0)
    result = read.value;
  return result;
}

// src: PC_PDB_2019 0x1426e40e0
void BSScript::ObjectBindPolicy::LoadFromBoundInfoBuffer(
    unsigned __int64 auiCObjHandle,
    const IHandleReaderWriter &akHandleReaderWriter, const BSStorage &akStorage) {
  if (auiCObjHandle != pVM->GetObjectHandlePolicy().EmptyHandle() &&
      akStorage.GetSize()) {
    unsigned short usVersion = ReadOrZero<unsigned short>(akStorage);
    // Declared before the version test: the listing keeps the select and
    // compare (cmove, cmp) and uses the zero register as the loop offset;
    // with the index declared in the for statement the compiler threads the
    // version test past the select.
    unsigned i = 0;
    if (usVersion >= 5) {
      MemoryContext context(0x16);
      unsigned short usHandleVersion = ReadOrZero<unsigned short>(akStorage);
      unsigned short usCount = ReadOrZero<unsigned short>(akStorage);
      BSScrapArray<BoundScriptPtr> kattached(usCount);
      BSFixedString ktypeName;
      for (; i < usCount; ++i)
        FUN_1426e4b20(akStorage, &akHandleReaderWriter, usHandleVersion,
                      &kattached[i]);
      if (akStorage.GetPosition() < akStorage.GetSize())
        ReadExtraInfo(auiCObjHandle, usHandleVersion, akHandleReaderWriter,
                      akStorage);
      if (kattached.size > 0)
        FUN_1426e3080(this, auiCObjHandle, &kattached);
    } else {
      FUN_1426e7bb0(pVM, const_cast<char *>(DAT_143079840), 2);
    }
  }
}
}   // namespace f4m_1426e40e0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("PAD")
