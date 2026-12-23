// src/f4staging/f4blk_1413f0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1413f4210
namespace f4m_1413f4210 {
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
};

extern __declspec(thread) unsigned DAT_146a8c9c0;

// Private stand-ins for the Papyrus native-function family (none is in the kit).
namespace BSScript {
class IVirtualMachine;

struct ObjectTypeInfo {
  virtual ~ObjectTypeInfo();
  volatile long references;
};

struct TypeInfo {
  union Data {
    uintptr_t value;
    unsigned raw;
    ObjectTypeInfo *object;
  } data;
  TypeInfo() {}
  TypeInfo(unsigned type) {
    data.value = 0;
    data.raw = type;
  }
  TypeInfo &operator=(const TypeInfo &type) {
    data = type.data;
    return *this;
  }
};

struct ObjectTypePtr {
  ObjectTypeInfo *ptr;
  ObjectTypePtr() : ptr(0) {}
  void release() {
    ObjectTypeInfo *object = ptr;
    if (object && !_InterlockedDecrement(&object->references))
      delete object;
  }
};

// TypeInfo::TypeInfo(const BSTSmartPointer<ObjectTypeInfo>&, bool)
extern TypeInfo FUN_1426fcb40(const ObjectTypePtr &, bool);

// The listing calls slot 9 (+0x48), slot 27 (+0xd8) and slot 29 (+0xe8) of the
// virtual machine's vtable; the pads put them at the game's offsets.
struct VMMethods {
  void (*pad0[9])();
  bool (*getType)(IVirtualMachine *, unsigned, ObjectTypePtr &);
  void (*pad1[17])();
  void (*registerFunction)(IVirtualMachine *, void *);
  void (*pad2)();
  void (*setFunctionFlags)(IVirtualMachine *, const char *, const char *, bool);
};
class IVirtualMachine {
public:
  VMMethods *methods;
};

struct NativeDispatch;
struct Parameter {
  const char *name;
  TypeInfo type;
};
typedef void (*Callback)();

struct NativeFunction {
  const NativeDispatch *dispatch;
  unsigned references;
  const char *name;
  const char *objectName;
  const char *stateName;
  TypeInfo result;
  struct ParameterTable {
    Parameter *entries;
    unsigned short count, total;
  } parameters;
  bool isStatic;
  unsigned char flags[2];
  unsigned userFlags;
  const char *documentation;
  Callback callback;
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
// NF_util::NativeFunctionBase::NativeFunctionBase(const char *, const char *, bool, unsigned)
extern void FUN_14270da50(NativeFunction *, const char *, const char *, bool, unsigned);

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = category;
  }
  void restore() const { DAT_146a8c9c0 = previous; }
};

inline TypeInfo formType(IVirtualMachine *vm, unsigned id) {
  TypeInfo resolved;
  ObjectTypePtr handle;
  resolved.data = (vm->methods->getType(vm, id, handle) ? FUN_1426fcb40(handle, false)
                                                         : TypeInfo(1)).data;
  handle.release();
  return resolved;
}

// NativeFunction0<TESNPC, form pointer>: the result is the script type of a form.
struct NativeFunction0Form : NativeFunction {
  NativeFunction0Form(const char *asName, const char *asObjName, Callback apStub,
                      const NativeDispatch *vtable, unsigned formId,
                      const BSTSmartPointer<IVirtualMachine> &apVM) {
    FUN_14270da50(this, asName, asObjName, false, 0);
    dispatch = vtable;
    callback = apStub;
    MemoryContext context(0x12);
    result = formType(apVM.ptr, formId);
    context.restore();
  }
};

// NativeFunction0<TESNPC, int / unsigned / bool>: a plain result type.
struct NativeFunction0Plain : NativeFunction {
  NativeFunction0Plain(const char *asName, const char *asObjName, Callback apStub,
                       const NativeDispatch *vtable, unsigned type) {
    FUN_14270da50(this, asName, asObjName, false, 0);
    dispatch = vtable;
    callback = apStub;
    MemoryContext context(0x12);
    result = TypeInfo(type);
    context.restore();
  }
};

// NativeFunction1<TESNPC, void, bool>: no result, one bool parameter.
struct NativeFunction1VoidBool : NativeFunction {
  NativeFunction1VoidBool(const char *asName, const char *asObjName, Callback apStub,
                          const NativeDispatch *vtable) {
    FUN_14270da50(this, asName, asObjName, false, 1);
    dispatch = vtable;
    callback = apStub;
    MemoryContext context(0x12);
    result = TypeInfo(0);
    parameters.entries[0].type = TypeInfo(5);
    context.restore();
  }
};
} // namespace BSScript

using namespace BSScript;

// The vtables of NativeFunction0<TESNPC, ...> and NativeFunction1<TESNPC, void, bool>.
extern const NativeDispatch DAT_142da5a48; // NativeFunction0<TESNPC, TESClass *>
extern const NativeDispatch DAT_142da5b18; // NativeFunction0<TESNPC, int>
extern const NativeDispatch DAT_142da5bd8; // NativeFunction0<TESNPC, BGSListForm *>
extern const NativeDispatch DAT_142da5ca8; // NativeFunction0<TESNPC, TESRace *>
extern const NativeDispatch DAT_142da5d68; // NativeFunction0<TESNPC, unsigned>
extern const NativeDispatch DAT_142da5f18; // NativeFunction0<TESNPC, bool>
extern const NativeDispatch DAT_142da5fd8; // NativeFunction1<TESNPC, void, bool>

// Script callbacks (mem_ActorBase_*): only their addresses are stored, so the
// (IVirtualMachine *, unsigned, TESNPC *) signatures are elided.
extern void FUN_1413f4d20();
extern void FUN_1413f4120();
extern void FUN_1413f4d30();
extern void FUN_1413f4d40();
extern void FUN_1413f4d50();
extern void FUN_1413f4d70();
extern void FUN_1413f4d80();
extern void FUN_1413f4150();
extern void FUN_1413f4d90();
extern void FUN_1413f4da0();
extern void FUN_1413f4dc0();
extern void FUN_1413f4dd0();
extern void FUN_1413f4de0();
extern void FUN_1413f4e30();
extern void FUN_1413f4e50();
extern void FUN_1413f41a0();

// Constructors the listing calls out of line: NativeFunction0<TESNPC, Actor *>
// and NativeFunction2<TESNPC, void, BGSOutfit *, bool>.
extern NativeFunction *FUN_1413f5de0(NativeFunction *, const char *, const char *, Callback,
                                     const BSTSmartPointer<IVirtualMachine> &);
extern NativeFunction *FUN_1413f6280(NativeFunction *, const char *, const char *, Callback,
                                     const BSTSmartPointer<IVirtualMachine> &);

namespace GameScript {
// src: PC_PDB_2019 0x1413f4210
void BindTESNPCToScript(const BSTSmartPointer<IVirtualMachine> &apVM) {
  MemoryContext context(0x17);
  apVM.ptr->methods->registerFunction(apVM.ptr, new NativeFunction0Form("GetClass", "ActorBase", FUN_1413f4d20, &DAT_142da5a48, 0xd, apVM));
  apVM.ptr->methods->registerFunction(apVM.ptr, new NativeFunction0Plain("GetDeadCount", "ActorBase", FUN_1413f4120, &DAT_142da5b18, 3));
  apVM.ptr->methods->registerFunction(apVM.ptr, new NativeFunction0Form("GetGiftFilter", "ActorBase", FUN_1413f4d30, &DAT_142da5bd8, 0x5e, apVM));
  apVM.ptr->methods->registerFunction(apVM.ptr, new NativeFunction0Form("GetRace", "ActorBase", FUN_1413f4d40, &DAT_142da5ca8, 0x11, apVM));
  apVM.ptr->methods->registerFunction(apVM.ptr, new NativeFunction0Plain("GetLevel", "ActorBase", FUN_1413f4d50, &DAT_142da5d68, 3));
  apVM.ptr->methods->registerFunction(apVM.ptr, new NativeFunction0Plain("GetLevelExact", "ActorBase", FUN_1413f4d70, &DAT_142da5d68, 3));
  apVM.ptr->methods->setFunctionFlags(apVM.ptr, "ActorBase", "GetLevelExact", true);
  apVM.ptr->methods->registerFunction(apVM.ptr, new NativeFunction0Plain("GetSex", "ActorBase", FUN_1413f4d80, &DAT_142da5b18, 3));
  {
    NativeFunction *p = new NativeFunction;
    apVM.ptr->methods->registerFunction(apVM.ptr, p ? FUN_1413f5de0(p, "GetUniqueActor", "ActorBase", FUN_1413f4150, apVM) : 0);
  }
  apVM.ptr->methods->registerFunction(apVM.ptr, new NativeFunction0Plain("IsEssential", "ActorBase", FUN_1413f4d90, &DAT_142da5f18, 5));
  apVM.ptr->methods->registerFunction(apVM.ptr, new NativeFunction0Plain("IsInvulnerable", "ActorBase", FUN_1413f4da0, &DAT_142da5f18, 5));
  apVM.ptr->methods->registerFunction(apVM.ptr, new NativeFunction0Plain("IsProtected", "ActorBase", FUN_1413f4dc0, &DAT_142da5f18, 5));
  apVM.ptr->methods->registerFunction(apVM.ptr, new NativeFunction0Plain("IsUnique", "ActorBase", FUN_1413f4dd0, &DAT_142da5f18, 5));
  apVM.ptr->methods->registerFunction(apVM.ptr, new NativeFunction1VoidBool("SetEssential", "ActorBase", FUN_1413f4de0, &DAT_142da5fd8));
  apVM.ptr->methods->registerFunction(apVM.ptr, new NativeFunction1VoidBool("SetInvulnerable", "ActorBase", FUN_1413f4e30, &DAT_142da5fd8));
  apVM.ptr->methods->registerFunction(apVM.ptr, new NativeFunction1VoidBool("SetProtected", "ActorBase", FUN_1413f4e50, &DAT_142da5fd8));
  {
    NativeFunction *p = new NativeFunction;
    apVM.ptr->methods->registerFunction(apVM.ptr, p ? FUN_1413f6280(p, "SetOutfit", "ActorBase", FUN_1413f41a0, apVM) : 0);
  }
  context.restore();
}
} // namespace GameScript
}   // namespace f4m_1413f4210
