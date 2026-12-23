// src/f4staging/f4blk_1413f0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <new>

// @f4 0x1413f10a0
namespace f4m_1413f10a0 {
struct ScriptObjectRef_1413f10a0 {
    void* obj;
};

struct HandlePolicy_1413f10a0 {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy_1413f10a0* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_1413f10a0* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_1413f10a0(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0xb)
void* UnpackScriptForm_1413f10a0(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1413f10a0(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0xbu, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0xbu, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413f10a0

// @f4 0x1413f1160
namespace f4m_1413f1160 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413f1160(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413f1160

// @f4 0x1413f1170
namespace f4m_1413f1170 {
class TESFile {
public:
    bool FUN_1413f1170();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_1413f1170()
{
    return handle != 0;
}
}   // namespace f4m_1413f1170

// @f4 0x1413f1180
namespace f4m_1413f1180 {
class NiObject {
public:
    bool FUN_1413f1180();

    void* vtable;
};

bool NiObject::FUN_1413f1180()
{
    return vtable != 0;
}
}   // namespace f4m_1413f1180

// @f4 0x1413f1190
namespace f4m_1413f1190 {
class TESGlobal;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_1413f0f00(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESGlobal, float>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413f0f00(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESGlobal, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413f1190

// @f4 0x1413f11f0
namespace f4m_1413f11f0 {
class TESGlobal;

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t FUN_1404de1a0(const BSScript::Variable* variable);

inline float UnpackFloat(BSScript::Variable* variable)
{
    return FUN_1404de1a0(variable) == 4 ? variable->value.f : 0.0f;
}

bool FUN_1413f0fc0(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESGlobal, void, float>::Callback callback, float arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackFloat(FUN_142704060(frame.parent, &frame, 0, page)) : A1();
    return FUN_1413f0fc0(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESGlobal, void, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413f11f0

// @f4 0x1413f1290
namespace f4m_1413f1290 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413f1290_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413f1290_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413f1290(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0xb, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413f1290

// @f4 0x1413f1300
namespace f4m_1413f1300 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 81 as "Idle".  src: STRING "Idle"
void FUN_1413f1300(Holder* holder)
{
    holder->sink->Report(81, "Idle");
}
}   // namespace f4m_1413f1300

// @f4 0x1413f1320
namespace f4m_1413f1320 {
void FUN_140396840(void*, float, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_1413f1320(void* p0, void* p1, void* p2, float p3)
{
    FUN_140396840(p2, p3, 0);
}
}   // namespace f4m_1413f1320

// @f4 0x1413f1340
namespace f4m_1413f1340 {
void FUN_140396f60(void* a_target, float a_value);

// A callback whose first two arguments are not used: passes the third and the float fourth on to FUN_140396f60.
void FUN_1413f1340(void* a_context, void* a_source, void* a_target, float a_value)
{
	FUN_140396f60(a_target, a_value);
}
}   // namespace f4m_1413f1340

// @f4 0x1413f1360
namespace f4m_1413f1360 {
uint64_t FUN_140396c50(uint64_t);
uint64_t FUN_140396840(uint64_t, float, uint32_t);

uint64_t FUN_1413f1360(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, float arg5)
{
    FUN_140396c50(arg3);
    return FUN_140396840(arg4, arg5, 0);
}
}   // namespace f4m_1413f1360

// @f4 0x1413f1390
namespace f4m_1413f1390 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_140396c50(void*, void*, void*);

void FUN_1413f1390(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140396c50(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1413f1390

// @f4 0x1413f13a0
namespace f4m_1413f13a0 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 93 as "ImageSpaceModifier".  src: STRING "ImageSpaceModifier"
void FUN_1413f13a0(Holder* holder)
{
    holder->sink->Report(93, "ImageSpaceModifier");
}
}   // namespace f4m_1413f13a0

// @f4 0x1413f13c0
namespace f4m_1413f13c0 {
class TESImageSpaceModifier;
struct NativeFunctionBase;
struct NativeDispatch;
extern const NativeDispatch DAT_142da5108, DAT_142da52a8, DAT_142d9eba8;
extern void FUN_14270da50(NativeFunctionBase *, const char *, const char *,
                          bool, unsigned) throw();
struct PapyrusVM;
struct VMDispatch {
  void (*precedingMethods[27])();
  void (*bindNativeMethod)(PapyrusVM *, NativeFunctionBase *);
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

namespace BSScript {
struct StaticFunctionTag;
}
extern void FUN_1413f1320(PapyrusVM *, unsigned, TESImageSpaceModifier *,
                          float);
extern void FUN_1413f1340(PapyrusVM *, unsigned, TESImageSpaceModifier *,
                          float);
extern void FUN_1413f1360(PapyrusVM *, unsigned, TESImageSpaceModifier *,
                          TESImageSpaceModifier *, float);
extern void FUN_1413f1390(PapyrusVM *, unsigned, TESImageSpaceModifier *);
extern void FUN_1413f1760(PapyrusVM *, unsigned, BSScript::StaticFunctionTag *,
                          float);
typedef void (*PopCallback)(PapyrusVM *, unsigned, TESImageSpaceModifier *,
                            TESImageSpaceModifier *, float);
extern NativeFunctionBase *FUN_1413f1890(void *, const char *, const char *,
                                         PopCallback, PapyrusVM **) throw();
template <class T> struct ScriptType;
template <> struct ScriptType<void> {
  enum { id = 0 };
};
template <> struct ScriptType<float> {
  enum { id = 4 };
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
template <class Base, class Result, class Arg>
class NativeFunction1 : public NativeFunctionBase {
  typedef Result (*Callback)(PapyrusVM *, unsigned, Base *, Arg);
  Callback callback;

public:
  NativeFunction1(const char *name, const char *object, Callback cb,
                  const NativeDispatch &table, bool isStatic = false) throw()
      : NativeFunctionBase(name, object, isStatic, 1) {
    dispatch = &table;
    callback = cb;
    MemoryContext context(ScriptTypes);
    result = ParameterType(ScriptType<Result>::id);
    parameters.entries[0].type = ParameterType(ScriptType<Arg>::id);
    context.restore();
  }
};
} // namespace BSScript

struct PopToNative : NativeFunctionBase {
  PopCallback callback;
};

void FUN_1413f13c0(PapyrusVM **machine) {
  using namespace BSScript;
  const char *object = "ImageSpaceModifier";
  typedef NativeFunction1<TESImageSpaceModifier, void, float> Apply;
  typedef NativeFunction0<TESImageSpaceModifier, void> Remove;
  typedef NativeFunction1<StaticFunctionTag, void, float> StaticFade;
  MemoryContext registration(NativeRegistration);
  (*machine)->methods->bindNativeMethod(
      *machine, new Apply("Apply", object, FUN_1413f1320, DAT_142da5108));
  (*machine)->methods->bindNativeMethod(
      *machine,
      new Apply("ApplyCrossFade", object, FUN_1413f1340, DAT_142da5108));
  void *memory = NativeFunctionBase::operator new(sizeof(PopToNative));
  NativeFunctionBase *pop =
      memory ? FUN_1413f1890(memory, "PopTo", object, FUN_1413f1360, machine)
             : 0;
  (*machine)->methods->bindNativeMethod(*machine, pop);
  (*machine)->methods->bindNativeMethod(
      *machine, new Remove("Remove", object, FUN_1413f1390, DAT_142da52a8));
  (*machine)->methods->bindNativeMethod(
      *machine, new StaticFade("RemoveCrossFade", object, FUN_1413f1760,
                               DAT_142d9eba8, true));
  registration.restore();
}
}   // namespace f4m_1413f13c0

// @f4 0x1413f1760
namespace f4m_1413f1760 {
class ImageSpaceModifierInstanceForm { public: static void StopCrossFade(float); };

void FUN_1413f1760(void*, void*, void*, float duration)
{
    ImageSpaceModifierInstanceForm::StopCrossFade(duration);
}
}   // namespace f4m_1413f1760

// @f4 0x1413f1770
namespace f4m_1413f1770 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da52a8[];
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

NativeFunction* FUN_1413f1770(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142da52a8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace f4m_1413f1770

// @f4 0x1413f17f0
namespace f4m_1413f17f0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da5108[];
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

NativeFunction* FUN_1413f17f0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142da5108;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace f4m_1413f17f0

// @f4 0x1413f19e0
namespace f4m_1413f19e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413f19e0(void* apArg1, int apArg2)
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
}   // namespace f4m_1413f19e0

// @f4 0x1413f1a40
namespace f4m_1413f1a40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413f1a40(void* apArg1, int apArg2)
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
}   // namespace f4m_1413f1a40

// @f4 0x1413f1aa0
namespace f4m_1413f1aa0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413f1aa0(void* apArg1, int apArg2)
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
}   // namespace f4m_1413f1aa0

// @f4 0x1413f1b00
namespace f4m_1413f1b00 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1413f1b00: looks up the item for a context and hands it to a callback; then the script result is reset to a
// copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void FUN_1426f0fb0(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void FUN_1426f0960(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; FUN_1426f0fb0(this, &source); }
    ~Variable() { FUN_1426f0960(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t DAT_145a69260;   // guard bit of the empty value
extern Variable DAT_145a69250;   // the empty value
void FUN_142bd23c0();            // its destructor, run at exit
int FUN_142936bcc(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((DAT_145a69260 & 1) == 0)
    {
        DAT_145a69260 |= 1;
        new (&DAT_145a69250) Variable;
        FUN_142936bcc(FUN_142bd23c0);
    }
    return DAT_145a69250;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item);

Item* FUN_1413f1dc0(ItemSource* source, void* context);

bool FUN_1413f1b00(ItemSource* source, ItemCallback callback, void* context, uint32_t argument, Variable* result)
{
    bool found = true;
    Item* item = FUN_1413f1dc0(source, context);
    if (item)
        callback(context, argument, item);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_1413f1b00

// @f4 0x1413f1be0
namespace f4m_1413f1be0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1413f1be0: looks up the item for a context and hands it to a callback with one extra float; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void FUN_1426f0fb0(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void FUN_1426f0960(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; FUN_1426f0fb0(this, &source); }
    ~Variable() { FUN_1426f0960(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t DAT_145a69260;   // guard bit of the empty value
extern Variable DAT_145a69250;   // the empty value
void FUN_142bd23c0();            // its destructor, run at exit
int FUN_142936bcc(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((DAT_145a69260 & 1) == 0)
    {
        DAT_145a69260 |= 1;
        new (&DAT_145a69250) Variable;
        FUN_142936bcc(FUN_142bd23c0);
    }
    return DAT_145a69250;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, float extra);

Item* FUN_1413f1dc0(ItemSource* source, void* context);

bool FUN_1413f1be0(ItemSource* source, ItemCallback callback, float extra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = FUN_1413f1dc0(source, context);
    if (item)
        callback(context, argument, item, extra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_1413f1be0

// @f4 0x1413f1cc0
namespace f4m_1413f1cc0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1413f1cc0: looks up the item for a context and hands it to a callback with a pointer and a float extra; then
// the script result is reset to a copy of the empty value (a static built on first use). Returns false when no item is
// found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void FUN_1426f0fb0(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void FUN_1426f0960(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; FUN_1426f0fb0(this, &source); }
    ~Variable() { FUN_1426f0960(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t DAT_145a69260;   // guard bit of the empty value
extern Variable DAT_145a69250;   // the empty value
void FUN_142bd23c0();            // its destructor, run at exit
int FUN_142936bcc(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((DAT_145a69260 & 1) == 0)
    {
        DAT_145a69260 |= 1;
        new (&DAT_145a69250) Variable;
        FUN_142936bcc(FUN_142bd23c0);
    }
    return DAT_145a69250;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, float secondExtra);

Item* FUN_1413f1dc0(ItemSource* source, void* context);

bool FUN_1413f1cc0(ItemSource* source, ItemCallback callback, void* extra, float secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = FUN_1413f1dc0(source, context);
    if (item)
        callback(context, argument, item, extra, secondExtra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_1413f1cc0

// @f4 0x1413f1dc0
namespace f4m_1413f1dc0 {
struct ScriptObjectRef_1413f1dc0 {
    void* obj;
};

struct HandlePolicy_1413f1dc0 {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy_1413f1dc0* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_1413f1dc0* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_1413f1dc0(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x5d)
void* UnpackScriptForm_1413f1dc0(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1413f1dc0(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x5du, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x5du, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413f1dc0

// @f4 0x1413f1e80
namespace f4m_1413f1e80 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* FUN_142704060(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* FUN_1413f1dc0(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_1413f1e80(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return FUN_1413f1dc0(FUN_142704060(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_1413f1e80

// @f4 0x1413f1ec0
namespace f4m_1413f1ec0 {
class TESFile {
public:
    bool FUN_1413f1ec0();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_1413f1ec0()
{
    return handle != 0;
}
}   // namespace f4m_1413f1ec0

// @f4 0x1413f1ed0
namespace f4m_1413f1ed0 {
class TESFile {
public:
    bool FUN_1413f1ed0();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_1413f1ed0()
{
    return handle != 0;
}
}   // namespace f4m_1413f1ed0

// @f4 0x1413f1ee0
namespace f4m_1413f1ee0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413f1ee0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413f1ee0

// @f4 0x1413f1ef0
namespace f4m_1413f1ef0 {
class NiObject {
public:
    bool FUN_1413f1ef0();

    void* vtable;
};

bool NiObject::FUN_1413f1ef0()
{
    return vtable != 0;
}
}   // namespace f4m_1413f1ef0

// @f4 0x1413f1f00
namespace f4m_1413f1f00 {
class TESImageSpaceModifier;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_1413f1b00(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESImageSpaceModifier, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413f1b00(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESImageSpaceModifier, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413f1f00

// @f4 0x1413f1f60
namespace f4m_1413f1f60 {
class TESImageSpaceModifier;

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t FUN_1404de1a0(const BSScript::Variable* variable);

inline float UnpackFloat(BSScript::Variable* variable)
{
    return FUN_1404de1a0(variable) == 4 ? variable->value.f : 0.0f;
}

bool FUN_1413f1be0(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESImageSpaceModifier, void, float>::Callback callback, float arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackFloat(FUN_142704060(frame.parent, &frame, 0, page)) : A1();
    return FUN_1413f1be0(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESImageSpaceModifier, void, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413f1f60
