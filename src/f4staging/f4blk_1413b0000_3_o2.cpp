// src/f4staging/f4blk_1413b0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1413b30d0
namespace f4m_1413b30d0 {
namespace BSScript {
class IVirtualMachine;
}

class BGSRefCollectionAlias;
class TESQuest
{
public:
    unsigned int FUN_1405db540(const BGSRefCollectionAlias& arAlias);   // the number of references in the collection
};
class BGSRefCollectionAlias
{
public:
    uint64_t unk00, unk08;
    TESQuest* pOwningQuest;   // 0x10
};

namespace GameScript {

// src: STRING "GetCount" (native function of the script class RefCollectionAlias)
unsigned int GetCount(BSScript::IVirtualMachine*, unsigned int, BGSRefCollectionAlias* apAlias)
{
    return apAlias->pOwningQuest ? apAlias->pOwningQuest->FUN_1405db540(*apAlias) : 0;
}

}
}   // namespace f4m_1413b30d0

// @f4 0x1413b30f0
namespace f4m_1413b30f0 {
// The alias clear.  src: traced callee
extern "C" void FUN_1405db200(void* p, void* alias, void* owner);

// The error reporter.  src: traced callee
extern "C" void FUN_141359350(void* alias, const char* message, void* owner, uint32_t code, int severity);

// The alias object.  src: reasoned name
struct Alias {
    uint8_t m_pad000[0x10];
    void* m_pField10;     // +0x10
    uint8_t m_pad018[4];
    uint32_t m_uField1c;  // +0x1c
};

// The loaded alias target; the struct wrapper pins the register colouring.
// src: reasoned name
struct AliasTarget {
    void* m_pTarget;
};

// Clears the alias, or reports that it is not optional.  src: reasoned name
void FUN_1413b30f0(void* owner, uint32_t code, Alias* alias)
{
    AliasTarget target;
    target.m_pTarget = alias->m_pField10;

    if (!target.m_pTarget)
        return;

    bool optional = ((alias->m_uField1c >> 1) & 1) != 0;

    if (optional)
    {
        FUN_1405db200(target.m_pTarget, alias, owner);
        return;
    }

    FUN_141359350(alias, "Cannot clear a non-optional alias", owner, code, 2);
}
}   // namespace f4m_1413b30f0

// @f4 0x1413b3140
namespace f4m_1413b3140 {
void FUN_141359350(char*, const char*, char*, uint32_t, uint32_t);
void FUN_1405db480(char*, char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1413b3140(char* arg0, uint32_t arg1, char* arg2, char* arg3)
{
    if (arg3 != 0) {
        char* value2 = *reinterpret_cast<char**>((arg2 + 0x10));
        if (value2 != 0) {
            FUN_1405db480(value2, arg2, arg3);
        }
        return;
    }
    FUN_141359350(arg2, "Cannot remove a None reference from the alias", arg0, arg1, 0x2);
}
}   // namespace f4m_1413b3140

// @f4 0x1413b3190
namespace f4m_1413b3190 {
// src: STRING "RefCollectionAlias" (the script object type name it passes); reasoned name. It forwards the type id 0xA5 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void FUN_1413b3190(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0xA5, "RefCollectionAlias");
}
}   // namespace f4m_1413b3190

// @f4 0x1413b31b0
namespace f4m_1413b31b0 {
class BGSRefCollectionAlias;
struct NativeFunctionBase;
struct NativeDispatch;
extern const NativeDispatch DAT_142d9b028, DAT_142d9b0f8;
extern void FUN_14270da50(NativeFunctionBase *, const char *, const char *,
                          bool, unsigned) throw();
struct PapyrusVM;
struct VMDispatch {
  void (*precedingMethods[27])();
  void (*bindNativeMethod)(PapyrusVM *, NativeFunctionBase *);
  void (*nextMethod)();
  void (*setCallableFromTasklets)(PapyrusVM *, const char *, const char *,
                                  bool);
};
struct PapyrusVM {
  const VMDispatch *methods;
};

struct ParameterType {
  union TypeData {
    uintptr_t value;
    unsigned rawType;
  } data;

  ParameterType &operator=(const ParameterType &other) {
    data = other.data;
    return *this;
  }
  ParameterType() {}
  ParameterType(unsigned type) {
    data.value = 0;
    data.rawType = type;
  }
};
struct NativeParameter {
  const char *name;
  ParameterType type;
};

struct ParameterList {
  NativeParameter *entries;
  unsigned short parameterCount;
  unsigned short totalCount;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) int DAT_146a8c9c0;
extern void FUN_141b0f450(MemoryManager *, int *) throw();
extern void *FUN_141b0efd0(MemoryManager *, size_t, size_t, bool) throw();

class TESObjectREFR;
typedef void (*RefCommand)(PapyrusVM *, unsigned, BGSRefCollectionAlias *,
                           TESObjectREFR *);
typedef int (*FindRef)(PapyrusVM *, unsigned, BGSRefCollectionAlias *,
                       TESObjectREFR *);
typedef TESObjectREFR *(*GetAt)(PapyrusVM *, unsigned, BGSRefCollectionAlias *,
                                unsigned);
extern void FUN_1413b2f50(PapyrusVM *, unsigned, BGSRefCollectionAlias *,
                          TESObjectREFR *);
extern int FUN_1413b2fa0(PapyrusVM *, unsigned, BGSRefCollectionAlias *,
                         TESObjectREFR *);
extern TESObjectREFR *FUN_1413b2fe0(PapyrusVM *, unsigned,
                                    BGSRefCollectionAlias *, unsigned);
extern unsigned FUN_1413b30d0(PapyrusVM *, unsigned, BGSRefCollectionAlias *);
extern void FUN_1413b30f0(PapyrusVM *, unsigned, BGSRefCollectionAlias *);
extern void FUN_1413b3140(PapyrusVM *, unsigned, BGSRefCollectionAlias *,
                          TESObjectREFR *);
extern NativeFunctionBase *FUN_1413b3df0(void *, const char *, const char *,
                                         RefCommand, PapyrusVM **) throw();
extern NativeFunctionBase *FUN_1413b3be0(void *, const char *, const char *,
                                         FindRef, PapyrusVM **) throw();
extern NativeFunctionBase *FUN_1413b3ce0(void *, const char *, const char *,
                                         GetAt, PapyrusVM **) throw();

template <class T> struct ScriptType;
template <> struct ScriptType<void> {
  enum { id = 0 };
};
template <> struct ScriptType<unsigned> {
  enum { id = 3 };
};

enum MemoryCategory { ScriptTypes = 18, NativeRegistration = 23 };

class MemoryContext {
  int previous;

public:
  MemoryContext(int category) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = category;
  }
  void restore() const { DAT_146a8c9c0 = previous; }
};

struct NativeFunctionBase {
  const NativeDispatch *dispatch;
  unsigned references;
  const char *functionName;
  const char *objectName;
  const char *stateName;
  ParameterType result;
  ParameterList parameters;
  bool isStatic;
  unsigned char executionFlags[2];
  unsigned userFlags;
  const char *documentation;
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
  }
  static void operator delete(void *);
  NativeFunctionBase(const char *name, const char *object, bool isStatic,
                     unsigned arity) throw() {
    FUN_14270da50(this, name, object, isStatic, arity);
  }
};
namespace BSScript {
template <class Base, class Result>
class NativeFunction0 : public NativeFunctionBase {
  typedef Result (*Callback)(PapyrusVM *, unsigned, Base *);
  Callback callback;

public:
  NativeFunction0(const char *name, const char *object, Callback cb,
                  const NativeDispatch &table) throw()
      : NativeFunctionBase(name, object, false, 0) {
    dispatch = &table;
    callback = cb;
    MemoryContext context(ScriptTypes);
    result = ParameterType(ScriptType<Result>::id);
    context.restore();
  }
};
} // namespace BSScript

void FUN_1413b31b0(PapyrusVM **machine) {
  using namespace BSScript;
  const char *object = "RefCollectionAlias";
  MemoryContext registration(NativeRegistration);
  {
    void *memory = NativeFunctionBase::operator new(
        sizeof(NativeFunction0<BGSRefCollectionAlias, void>));
    NativeFunctionBase *function =
        memory ? FUN_1413b3df0(memory, "AddRef", object, FUN_1413b2f50, machine)
               : 0;
    (*machine)->methods->bindNativeMethod(*machine, function);
  }
  (*machine)->methods->setCallableFromTasklets(*machine, object, "AddRef",
                                               true);
  {
    void *memory = NativeFunctionBase::operator new(
        sizeof(NativeFunction0<BGSRefCollectionAlias, void>));
    NativeFunctionBase *function =
        memory ? FUN_1413b3be0(memory, "Find", object, FUN_1413b2fa0, machine)
               : 0;
    (*machine)->methods->bindNativeMethod(*machine, function);
  }
  (*machine)->methods->setCallableFromTasklets(*machine, object, "Find", true);
  {
    void *memory = NativeFunctionBase::operator new(
        sizeof(NativeFunction0<BGSRefCollectionAlias, void>));
    NativeFunctionBase *function =
        memory ? FUN_1413b3ce0(memory, "GetAt", object, FUN_1413b2fe0, machine)
               : 0;
    (*machine)->methods->bindNativeMethod(*machine, function);
  }
  (*machine)->methods->setCallableFromTasklets(*machine, object, "GetAt", true);
  (*machine)->methods->bindNativeMethod(
      *machine, new NativeFunction0<BGSRefCollectionAlias, unsigned>(
                    "GetCount", object, FUN_1413b30d0, DAT_142d9b028));
  (*machine)->methods->setCallableFromTasklets(*machine, object, "GetCount",
                                               true);
  (*machine)->methods->bindNativeMethod(
      *machine, new NativeFunction0<BGSRefCollectionAlias, void>(
                    "RemoveAll", object, FUN_1413b30f0, DAT_142d9b0f8));
  (*machine)->methods->setCallableFromTasklets(*machine, object, "RemoveAll",
                                               true);
  {
    void *memory = NativeFunctionBase::operator new(
        sizeof(NativeFunction0<BGSRefCollectionAlias, void>));
    NativeFunctionBase *function =
        memory
            ? FUN_1413b3df0(memory, "RemoveRef", object, FUN_1413b3140, machine)
            : 0;
    (*machine)->methods->bindNativeMethod(*machine, function);
  }
  (*machine)->methods->setCallableFromTasklets(*machine, object, "RemoveRef",
                                               true);
  registration.restore();
}
}   // namespace f4m_1413b31b0

// @f4 0x1413b35b0
namespace f4m_1413b35b0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413b35b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413b35b0

// @f4 0x1413b3630
namespace f4m_1413b3630 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413b3630(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413b3630

// @f4 0x1413b36c0
namespace f4m_1413b36c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413b36c0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1413b36c0

// @f4 0x1413b3710
namespace f4m_1413b3710 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413b3710(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1413b3710

// @f4 0x1413b3790
namespace f4m_1413b3790 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1413b3790(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413b3790

// @f4 0x1413b37b0
namespace f4m_1413b37b0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_1413b37b0(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_1413b37b0

// @f4 0x1413b3a10
namespace f4m_1413b3a10 {
struct Shared
{
    virtual void* destroy(uint32_t flags);
    uint32_t refCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Node
{
    void* field_00;
    Shared* shared;
};

struct Wrapper
{
    Node* node;
};

struct Allocator
{
    virtual void slot_00();
    virtual bool slot_08(uint32_t value, void* item);
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void* slot_30();
    virtual void* slot_38(uint32_t size, void* owner);
};

struct Registry;
extern void FUN_1426e3bc0(Registry* registry, void* owner, void* item);

struct Query
{
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void slot_30();
    virtual void slot_38();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool slot_60(void* key, uint32_t* result);
    virtual void slot_68();
    virtual void slot_70();
    virtual void slot_78();
    virtual void slot_80();
    virtual void slot_88();
    virtual void slot_90();
    virtual void slot_98();
    virtual void slot_a0();
    virtual void slot_a8();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void slot_c0();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void slot_d8();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void slot_f0();
    virtual void slot_f8();
    virtual void slot_100();
    virtual void slot_108();
    virtual void slot_110();
    virtual void slot_118();
    virtual void slot_120();
    virtual void slot_128();
    virtual void slot_130();
    virtual void slot_138();
    virtual void slot_140();
    virtual void slot_148();
    virtual void slot_150();
    virtual void slot_158();
    virtual void slot_160();
    virtual void slot_168();
    virtual void slot_170();
    virtual void slot_178();
    virtual void slot_180();
    virtual void slot_188();
    virtual void slot_190();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void FUN_1413b3a10(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
{
    Shared* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->shared) {
        shared = wrapper->node->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->refCount));
    }
    if (query->slot_60(&shared->field_10, &value)) {
        void* item = allocator->slot_38(0x40, owner);
        if (allocator->slot_08(value, item) || item == allocator->slot_30()) {
            FUN_1426e3bc0(query->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->refCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace f4m_1413b3a10

// @f4 0x1413b3ae0
namespace f4m_1413b3ae0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9b028[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = DAT_146a8c9c0; DAT_146a8c9c0 = auiContext; }
	~ContextScope() { DAT_146a8c9c0 = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* FUN_1413b3ae0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9b028;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_1413b3ae0

// @f4 0x1413b3b60
namespace f4m_1413b3b60 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9b0f8[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = DAT_146a8c9c0; DAT_146a8c9c0 = auiContext; }
	~ContextScope() { DAT_146a8c9c0 = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* FUN_1413b3b60(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9b0f8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace f4m_1413b3b60

// @f4 0x1413b3f40
namespace f4m_1413b3f40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413b3f40(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413b3f40

// @f4 0x1413b3fa0
namespace f4m_1413b3fa0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413b3fa0(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413b3fa0
