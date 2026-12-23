#define BSTARRAY_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "BSTArray.h"
#include "TESObjectREFR.h"

namespace BSScript {
class ICachedErrorMessage {
public:
  ICachedErrorMessage();
  virtual ~ICachedErrorMessage();
  virtual void GetErrorMsg(BSFixedString &) const = 0;
};
}
extern void FUN_141b41ca0(BSFixedString *);
extern void FUN_141b41e60(BSFixedString *);
struct ErrorText : BSFixedString {
  ErrorText() { FUN_141b41ca0(this); }
  ~ErrorText() { FUN_141b41e60(this); }
};
namespace BSScript {
namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
  T text;
  ErrorText cache;

public:
  CachedErrorMessageImpl(T s) : text(s) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};
}
class IVirtualMachine {
public:
  struct Methods {
    void *scriptMethods[60];
    void (*PostErrorToLogger)(IVirtualMachine *, const ICachedErrorMessage &, unsigned, int);
  } *methods;
  __forceinline void PostError(const char *text, unsigned stackID) {
    Internal::CachedErrorMessageImpl<const char *> error(text);
    methods->PostErrorToLogger(this, error, stackID, 2);
  }
};
}
class BSTSmallArrayHeapAllocatorCore;
class TESForm;
extern class TESForm *FUN_140152c90(unsigned int aiSearchID);
extern void FUN_141394170(void *self, const char *aFunctorOrString, unsigned int aStackID, int aSeverity);
extern void FUN_141359110(class TESForm const *apObj, char const *apError, void *apVM,
                          unsigned int aStackID, int aSeverity);

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    unsigned stackIDs[4];
    void *heap;
  };
  void Deallocate();
};
struct StackAllocator : BSTSmallArrayHeapAllocatorCore {
  StackAllocator() {
    capacity = 0;
    local = 1;
  }
};
struct StackIDs : StackAllocator, BSTArrayBase {

  ~StackIDs() {
    if (local || heap) {
      Deallocate();
      size = 0;
    }
  }
};
struct RemoveItemData {
  StackIDs stackIDs;
  TESForm *object;
  int count;
  unsigned reason;
  TESObjectREFR *pOtherContainer;
  NiPoint3 *pDropLoc, *pRotate;
  RemoveItemData(TESForm *item, int number)
      : object(item), count(number), reason(3), pOtherContainer(0), pDropLoc(0), pRotate(0) {}
};
struct RefActions {
  void *beforeRemove[109];
  RefHandle *(*RemoveItem)(TESObjectREFR *, RefHandle *, RemoveItemData &);
  void *beforeDisable[66];
  void (*Disable)(TESObjectREFR *);
  static RefActions &of(TESObjectREFR *ref) { return **reinterpret_cast<RefActions **>(ref); }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  T *operator->() const { return ptr; }
  T &operator*() const { return *ptr; }
  operator T *() const { return ptr; }
  NiPointer &operator=(T *apObject) {
    T *pold = ptr;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      ptr = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
};
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                              NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->m_uiRefCount) >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->m_uiRefCount) >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefResolver;

namespace BSScript {
class Variable {
public:
  uint64_t VarType, uiValue;
};
}
extern BSScript::Variable &FUN_141416aa0(BSScript::Variable *, TESObjectREFR *,
                                         BSScript::IVirtualMachine *);
namespace GameScript {
class DropObjectFunctor {
public:
  virtual BSScript::Variable operator()() throw();
  unsigned refCount, stackID;
  RefHandle dropper;
  unsigned itemID;
  int count;
  bool disable;
  BSScript::IVirtualMachine *vm;
};
// src: PC_PDB_2019 0x141400fe0
BSScript::Variable DropObjectFunctor::operator()() throw() {
  NiPointer<TESObjectREFR> holder;
  RefResolver::GetSmartPointer(dropper, holder);

  TESObjectREFR *dropped = 0;
  if (!holder.ptr)
    vm->PostError("Cannot drop from a None object", stackID);
  else {
    TESForm *pitem = FUN_140152c90(itemID);
    if (!pitem)
      FUN_141394170(vm, "Cannot drop a None object", stackID, 2);
    else if (pitem->IsBoundObject()) {
      RemoveItemData data(pitem, count);
      RefHandle removed;
      const RefHandle &handle = *RefActions::of(holder.ptr).RemoveItem(holder.ptr, &removed, data);
      NiPointer<TESObjectREFR> result;
      RefResolver::GetSmartPointer(handle, result);
      dropped = result.ptr;
      if (disable && dropped)
        RefActions::of(dropped).Disable(dropped);
    } else
      FUN_141359110(pitem, "cannot be dropped, it has no 3d", vm, stackID, 2);
  }
  BSScript::Variable value;
  FUN_141416aa0(&value, dropped, vm);
  return value;
}
}
