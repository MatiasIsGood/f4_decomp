#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScript_ErrorLogger.h"
#include "BSScript_ICachedErrorMessage.h"
#include "BSScript_TypeInfo.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>

extern __declspec(thread) unsigned DAT_146a8c9c0;
extern unsigned DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern const BSFixedString DAT_14671ebf0;
extern const void *DAT_143082038[];
extern const void *DAT_14307b7c8[];
extern const void *DAT_143083430[];
extern const void *DAT_143083448[];
extern void FUN_142b57d10();
extern bool FUN_14279bee0(void *, const void *, const void *);
extern void FUN_14276d3d0(const void *, void *);
extern void FUN_14276d540(const void *, void *);
extern void FUN_14270a8f0(void *, const void *, int);

static __forceinline const BSFixedString &EmptyString() {
  if (!(DAT_1458d4178 & 1)) {
    DAT_1458d4178 |= 1;
    new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
    atexit(FUN_142b57d10);
  }
  return DAT_1458d4170;
}

extern void FUN_142793fb0(void *, unsigned short, unsigned short);
namespace BSScript {
namespace Internal {
struct VDescEntry {
  BSFixedString name;
  TypeInfo type;
};
class VDescTable {
public:
  VDescTable();
  // This overload uses the entry-table constructor shared by both descriptor
  // types.
  __forceinline VDescTable(unsigned short params, unsigned short locals) {
    FUN_142793fb0(this, params, locals);
  }
  ~VDescTable();
  void Adopt(VDescTable &);
  VDescEntry *pEntries;
  unsigned short usParamCount;
  unsigned short usTotalEntries;
};
union ReturnType {
  TypeInfo value;
  void *complex;
  TypeInfo::RawType rawType;
  explicit ReturnType(TypeInfo::RawType raw) {
    complex = 0;
    rawType = raw;
  }
};
struct FunctionDescriptor {
  BSFixedString sName, sObjName, sStateName;
  ReturnType kRetType;
  VDescTable kDescTable;
  bool bStatic;
  unsigned uiUserFlags;
  BSFixedString sDocString;
  __forceinline ~FunctionDescriptor() {}
  __forceinline FunctionDescriptor()
      : kRetType(TypeInfo::RawType(0)), bStatic(false), uiUserFlags(0),
        sDocString(EmptyString()) {}
};
struct FunctionBase {
  const void **methods;
  unsigned refCount;
  FunctionBase() : methods(DAT_143082038), refCount(0) {}
  ~FunctionBase() { methods = DAT_14307b7c8; }
};
struct NativeFunctionStub : FunctionBase {
  BSFixedString sName, sObjName, sStateName;
  TypeInfo kRetType;
  VDescTable kDescTable;
  bool bStatic, bCallableFromTasklets;
  unsigned uiUserFlags;
  BSFixedString sDocString;
  __forceinline ~NativeFunctionStub() {}
  __forceinline NativeFunctionStub(FunctionDescriptor &source)
      : sName(source.sName), sObjName(source.sObjName),
        sStateName(source.sStateName), kRetType(source.kRetType.value),
        bStatic(source.bStatic), bCallableFromTasklets(false),
        uiUserFlags(source.uiUserFlags), sDocString(source.sDocString) {
    kDescTable.Adopt(source.kDescTable);
  }
};
} // namespace Internal
struct PropertyTypeInfo {
  BSFixedString sParentObjName, sPropertyName;
  TypeInfo kType;
  unsigned ePermissions;
  void *kGetFunction;
  void *kSetFunction;
  unsigned uiAutoVarIndex;
};
struct IFunction : BSIntrusiveRefCounted {
  virtual ~IFunction();
};
struct FunctionPtr {
  IFunction *ptr;
  __forceinline FunctionPtr() : ptr(0) {}
  __forceinline ~FunctionPtr() {
    IFunction *function = ptr;
    if (function &&
        !_InterlockedDecrement(reinterpret_cast<long *>(&function->uiRefCount)))
      delete function;
  }
};
class LinkerProcessor {
public:
  void *methods;
  void *pVM;
  ErrorLogger *rErrorHandler;
};
struct PropertyErrorContext {
  const BSFixedString *property;
  const BSFixedString *owner;
};
template <const void **Table>
struct __declspec(novtable) PropertyError : ICachedErrorMessage {
  const PropertyErrorContext *Message;
  BSFixedString sCachedValue;
  struct MessageBinding {
    static __forceinline const PropertyErrorContext *
    Bind(PropertyError *message, const PropertyErrorContext &context) {
      *reinterpret_cast<const void ***>(message) = Table;
      return &context;
    }
  };
  __forceinline PropertyError(const PropertyErrorContext &context)
      : Message(MessageBinding::Bind(this, context)) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};
struct PropertyCheck {
  LinkerProcessor *linker;
  const BSFixedString *owner;
  bool *success;
  template <const void **Table>
  __forceinline void Report(const BSFixedString &name) {
    PropertyErrorContext context = {&name, owner};
    ErrorLogger *logger = linker->rErrorHandler;
    {
      PropertyError<Table> error(context);
      FUN_14270a8f0(logger, &error, 2);
    }
    *success = false;
  }
};
} // namespace BSScript
struct AllocationContext {
  unsigned previous;
  AllocationContext(unsigned current) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = current;
  }
  ~AllocationContext() { DAT_146a8c9c0 = previous; }
};
using namespace BSScript;
int FUN_14279f2d0(PropertyCheck *check, const BSFixedString &name,
                  const PropertyTypeInfo &property) {
  AllocationContext context(0x15);
  if (property.uiAutoVarIndex == ~0u) {
    if (property.ePermissions == 1 || property.ePermissions == 3) {
      Internal::FunctionDescriptor descriptor;
      descriptor.kRetType.value = property.kType;
      Internal::NativeFunctionStub getter(descriptor);
      FunctionPtr actual;
      FUN_14276d3d0(&property, &actual);
      if (!FUN_14279bee0(check->linker, &getter, actual.ptr))
        check->Report<DAT_143083430>(name);
    }
    if (property.ePermissions == 2 || property.ePermissions == 3) {
      Internal::FunctionDescriptor descriptor;
      Internal::VDescTable args(1, 0);
      args.pEntries[0].name = DAT_14671ebf0;
      args.pEntries[0].type = property.kType;
      descriptor.kDescTable.Adopt(args);
      Internal::NativeFunctionStub setter(descriptor);
      FunctionPtr actual;
      FUN_14276d540(&property, &actual);
      if (!FUN_14279bee0(check->linker, &setter, actual.ptr))
        check->Report<DAT_143083448>(name);
    }
  }
  return 1;
}
