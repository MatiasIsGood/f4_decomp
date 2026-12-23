// src/f4staging/f4blk_141440000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <utility>

// @f4 0x14144f310
namespace f4m_14144f310 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class BSFixedString;
class TESTopicInfo;
class TESQuest;

namespace BSScript
{
    // src: RTTI (BSScript::ObjectTypeInfo, intrusively ref-counted)
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo() throw();

        volatile long refCount;  // 08
    };

    // The intrusive smart pointer the VM hands type info back through.  src: RTTI (BSTSmartPointer)
    template <class T>
    class BSTSmartPointer
    {
    public:
        BSTSmartPointer() : ptr(0) {}
        ~BSTSmartPointer() throw()
        {
            T* object = ptr;
            if (object && _InterlockedDecrement(&object->refCount) == 0)
                delete object;
        }

        T* ptr;
    };

    // src: RTTI (BSScript::TypeInfo)
    class TypeInfo
    {
    public:
        enum RawType { kNoneType = 0, kObject = 1 };

        TypeInfo() {}
        TypeInfo(RawType type) : data(0) { rawType = type; }

        union {
            uint64_t data;
            uint32_t rawType;
        };
    };

    // Builds the type info of an object type (or an array of it) in place; returns it.
    TypeInfo* FUN_1426fcb40(TypeInfo* typeInfo, const BSTSmartPointer<ObjectTypeInfo>& objectType, bool isArray) throw();

    // src: RTTI (BSScript::IVirtualMachine)
    class IVirtualMachine
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& typeInfo) throw();
    };

    namespace NF_util
    {
        void FUN_14270da50(void* function, const BSFixedString& name, const BSFixedString& objectName, bool isStatic, uint32_t paramCount) throw();

        // src: RTTI (BSScript::NF_util::NativeFunctionBase)
        class __declspec(novtable) NativeFunctionBase
        {
        public:
            NativeFunctionBase(const BSFixedString& name, const BSFixedString& objectName, bool isStatic, uint32_t paramCount)
            {
                FUN_14270da50(this, name, objectName, isStatic, paramCount);
            }
            virtual ~NativeFunctionBase() throw();

            void* unknown08[4];
            TypeInfo returnType;  // 28
            void* unknown30[4];
        };
    }

    // The VM type of a form pointer: the object type registered for the form type, or None.
    inline TypeInfo GetFormTypeInfo(uint32_t formType, IVirtualMachine& vm) throw()
    {
        BSTSmartPointer<ObjectTypeInfo> objectType;
        TypeInfo objectTypeInfo;
        TypeInfo noneTypeInfo;
        TypeInfo result = *(vm.GetScriptObjectType(formType, objectType) ? FUN_1426fcb40(&objectTypeInfo, objectType, false) : new (&noneTypeInfo) TypeInfo(TypeInfo::kObject));
        return result;
    }

    // src: RTTI (BSScript::NativeFunction0<TESTopicInfo, TESQuest*>)
    template <class Base, class Result>
    class NativeFunction0 : public NF_util::NativeFunctionBase
    {
    public:
        typedef Result (*Callback)(Base* self);

        NativeFunction0(const BSFixedString& name, const BSFixedString& objectName, Callback callback, IVirtualMachine*& vm)
            : NF_util::NativeFunctionBase(name, objectName, false, 0), callback(callback)
        {
            MemoryContextScope scope(0x12);
            returnType = GetFormTypeInfo(0x50, *vm);
        }

        virtual ~NativeFunction0() throw() {}

        Callback callback;  // 50
    };

    template NativeFunction0<TESTopicInfo, TESQuest*>::NativeFunction0(const BSFixedString&, const BSFixedString&, Callback, IVirtualMachine*&);
}
}   // namespace f4m_14144f310

// @f4 0x14144f3f0
namespace f4m_14144f3f0 {
struct TopicInfo;
struct NativeTopicPredicate;

typedef bool (*TopicPredicate)(TopicInfo*);

extern void* DAT_142db27e8;
extern __declspec(thread) int32_t DAT_146a8c9c0;

NativeTopicPredicate* FUN_14270da50(NativeTopicPredicate* function, const char* name,
                                   const char* scriptClass, bool isStatic, uint32_t parameterCount);

struct ScriptType
{
    enum PrimitiveKind { kBoolean = 5 };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    explicit ScriptType(PrimitiveKind kind)
        : encoding(0)
    {
        primitive.kind = kind;
    }
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter() { previous = DAT_146a8c9c0; }
    void Leave() { DAT_146a8c9c0 = previous; }
};

struct NativeTopicPredicate
{
    void** dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    void* parameters;
    uint32_t parameterCount;
    uint32_t parameterCapacity;
    uint32_t flags;
    uint32_t callFlags;
    const char* documentation;
    TopicPredicate predicate;

    NativeTopicPredicate* FUN_14144f3f0(const char* name, const char* scriptClass, TopicPredicate callback);
};

NativeTopicPredicate* NativeTopicPredicate::FUN_14144f3f0(const char* name, const char* scriptClass,
                                                          TopicPredicate callback)
{
    FUN_14270da50(this, name, scriptClass, false, 0);
    predicate = callback;
    dispatch = &DAT_142db27e8;

    AllocationContextScope scope;
    scope.Enter();
    returnType = ScriptType(ScriptType::kBoolean);
    scope.Leave();
    return this;
}
}   // namespace f4m_14144f3f0

// @f4 0x14144f490
namespace f4m_14144f490 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_14144f490(void* apArg1, int apArg2)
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
}   // namespace f4m_14144f490

// @f4 0x14144f4f0
namespace f4m_14144f4f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_14144f4f0(void* apArg1, int apArg2)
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
}   // namespace f4m_14144f4f0

// @f4 0x14144f5f0
namespace f4m_14144f5f0 {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void FUN_1426f0960(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e0e0;

// The script variable as the unit's object lookup takes it; only passed on by reference here.
struct Variable_14139e0e0;

namespace BSScript
{
	namespace Internal
	{
		class VirtualMachine;
	}
}

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14144f5f0
{
	TypeInfo_14144f5f0() {}
	explicit TypeInfo_14144f5f0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14144f5f0
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14144f5f0(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_14144f5f0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14144f5f0() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14144f5f0& operator=(Variable_14144f5f0&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo_14144f5f0 VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_14144f6b0(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool FUN_14144f5f0(Variable_14139e0e0& arSelf, bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable_14144f5f0& arRetValue)
{
	Actor* pSelf = FUN_14144f6b0(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14144f5f0 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_14144f5f0

// @f4 0x14144f6b0
namespace f4m_14144f6b0 {
struct ScriptObjectRef_14144f6b0 {
    void* obj;
};

struct HandlePolicy_14144f6b0 {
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

extern HandlePolicy_14144f6b0* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_14144f6b0* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_14144f6b0(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x4f)
void* UnpackScriptForm_14144f6b0(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_14144f6b0(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x4fu, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x4fu, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_14144f6b0

// @f4 0x14144f770
namespace f4m_14144f770 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14144f770(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14144f770

// @f4 0x14144f780
namespace f4m_14144f780 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14144f780(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14144f780

// @f4 0x14144f790
namespace f4m_14144f790 {
class NiObject {
public:
    bool FUN_14144f790();

    void* vtable;
};

bool NiObject::FUN_14144f790()
{
    return vtable != 0;
}
}   // namespace f4m_14144f790

// @f4 0x14144f7a0
namespace f4m_14144f7a0 {
class TESQuest;
class TESTopicInfo;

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
bool FUN_14144f550(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESTopicInfo, TESQuest*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_14144f550(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESTopicInfo, TESQuest*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14144f7a0

// @f4 0x14144f800
namespace f4m_14144f800 {
class TESTopicInfo;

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
bool FUN_14144f5f0(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESTopicInfo, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_14144f5f0(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESTopicInfo, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14144f800

// @f4 0x14144f860
namespace f4m_14144f860 {
// BSScript::TypeTraits<TESTopicInfo *>::TypeMatches  // src: PDB 1.10.155
struct BSScriptVariable
{
    unsigned __int64 typeInfo;
};

struct BSScriptObject
{
};

struct ObjectReference
{
    BSScriptObject* pPtr;
};

extern unsigned __int64 DAT_14671e578;

// BSScript::TypeInfo::GetRawType  // src: PDB 1.10.155
extern int FUN_1404de1a0(const void* aTypeInfo);

// BSScript::Variable::AsObjectReference  // src: PDB 1.10.155
extern ObjectReference* FUN_1426ef0f0(BSScriptVariable* aVar);

// BSScript::Object::GetHandle  // src: PDB 1.10.155
extern unsigned __int64 FUN_1426ec110(BSScriptObject* aObject);

// BSScript::IObjectHandlePolicy  // src: PDB 1.10.155
struct IObjectHandlePolicyVtbl
{
    void* unk00;
    bool (*HandleIsType)(void* aPolicy, unsigned int aType, unsigned __int64 aHandle);  // +0x08
};

bool FUN_14144f860(BSScriptVariable* akVar, void* arVM)
{
    bool result = false;
    bool isObject = FUN_1404de1a0(&akVar->typeInfo) == 1;
    if (isObject & isObject)
    {
        BSScriptObject* object = FUN_1426ef0f0(akVar)->pPtr;
        if (object != nullptr)
        {
            IObjectHandlePolicyVtbl* vtable = *(IObjectHandlePolicyVtbl**)DAT_14671e578;
            unsigned __int64 handle = FUN_1426ec110(object);
            if (vtable->HandleIsType((void*)DAT_14671e578, 79, handle))
                return true;
        }
    }
    return result;
}
}   // namespace f4m_14144f860

// @f4 0x14144f930
namespace f4m_14144f930 {
namespace BSScript { class IVirtualMachine; }
class TESWeather;
class TaskQueueInterface
{
public:
    void QueueForceWeather(TESWeather* apWeather, bool abOverride);
};
extern TaskQueueInterface* DAT_145ac64f0;   // the task queue

namespace GameScript {

// src: STRING "ForceActive" (native function of the script class Weather)
void mem_Weather_ForceActive(BSScript::IVirtualMachine*, unsigned int, TESWeather* apWeather, bool abOverride)
{
    DAT_145ac64f0->QueueForceWeather(apWeather, abOverride);
}

}
}   // namespace f4m_14144f930

// @f4 0x14144f950
namespace f4m_14144f950 {
void* FUN_140128cb0(void* object);
void* FUN_140651a60(void* resolved, void* value, bool a, bool b);

// src: reasoned; FUN_140651a60 on what FUN_140128cb0 resolves, with the value and both flags. Name unknown.
void* FUN_14144f950(void* object, void* unused, void* value, bool a, bool b)
{
    return FUN_140651a60(FUN_140128cb0(object), value, a, b);
}
}   // namespace f4m_14144f950

// @f4 0x14144f990
namespace f4m_14144f990 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_14144f990;

struct Object_14144f990
{
    uint8_t pad0[0xa77];
    unsigned char ma77; // +0xa77
};


int FUN_14144f990(void* apArg1, void* apArg2, Object_14144f990* apArg3)
{
    if ((apArg3->ma77 & 1) != 0)
    {
        return 0;
    }
    if ((apArg3->ma77 & 2) != 0)
    {
        return 1;
    }
    if ((apArg3->ma77 & 4) != 0)
    {
        return 2;
    }
    return ((apArg3->ma77 & 8) != 0 ? 3 : 0xffffffff);
}
}   // namespace f4m_14144f990

// @f4 0x14144f9d0
namespace f4m_14144f9d0 {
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

// Reports entry 57 as "Weather".  src: STRING "Weather"
void FUN_14144f9d0(Holder* holder)
{
    holder->sink->Report(57, "Weather");
}
}   // namespace f4m_14144f9d0

// @f4 0x14144f9f0
namespace f4m_14144f9f0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised
extern __declspec(thread) int32_t DAT_146a8c9c0; // allocation context of the current thread

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateScriptMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Saves the thread's allocation context on entry and puts it back on exit.
struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

// Type descriptor of a script value: a primitive kind, or a pointer to a complex type.
struct ScriptType
{
    enum Kind
    {
        kNone = 0,
        kString = 2,
        kInteger = 3,
        kFloat = 4,
        kBoolean = 5
    };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    explicit ScriptType(Kind kind) : encoding(0) { primitive.kind = kind; }
    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }
};

struct ScriptParameter
{
    const char* name;
    ScriptType type;
};

typedef void (*NativeCallback)();

// Layout of BSScript::NF_util::NativeFunctionBase followed by the callback of the NativeFunction classes.
struct NativeFunction
{
    const void* dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    ScriptParameter* parameters;
    uint16_t parameterCount;
    uint16_t parameterCapacity;
    uint32_t parameterFlags;
    bool isStatic;
    bool isCallableFromTasklets;
    bool isLatent;
    uint32_t userFlags;
    const char* documentation;
    NativeCallback callback;
};

struct VirtualMachine
{
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual void Method25();
    virtual void Method26();
    virtual void BindNativeMethod(NativeFunction* function);
    virtual void Method28();
    virtual void SetCallableFromTasklets(const char* scriptClass, const char* name, bool callable);
};

NativeFunction* FUN_14270da50(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);
extern const void* const DAT_142d9c448[];
void DAT_141450040();
NativeFunction* FUN_141450840(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void FUN_141450050();
extern const void* const DAT_142db29a8[];
void DAT_14144f930();
extern const void* const DAT_142db2a78[];
void DAT_14144f990();
NativeFunction* FUN_1414506e0(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void FUN_141450080();
extern const void* const DAT_142d9df48[];
void FUN_1414500a0();
void FUN_1414500c0();
extern const void* const DAT_142db2c68[];
void FUN_1414500e0();
extern const void* const DAT_142d9a5f8[];
void FUN_141450100();
extern const void* const DAT_142db2d48[];
void FUN_14144f950();

inline NativeFunction* ConstructFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                          bool isStatic, NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    FUN_14270da50(function, name, scriptClass, isStatic, 1);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction1(const char* name, const char* scriptClass, bool isStatic, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction1(function, name, scriptClass, isStatic, callback, dispatch, result, first) : 0;
}

typedef NativeFunction* (*ObjectFunctionConstructor)(NativeFunction* function, const char* name,
                                                     const char* scriptClass, NativeCallback callback,
                                                     VirtualMachine*& machine);

inline NativeFunction* NewObjectFunction(ObjectFunctionConstructor construct, const char* name,
                                         const char* scriptClass, NativeCallback callback, VirtualMachine*& machine)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? construct(function, name, scriptClass, callback, machine) : 0;
}

inline NativeFunction* ConstructFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                          bool isStatic, NativeCallback callback, const void* dispatch, ScriptType::Kind result)
{
    FUN_14270da50(function, name, scriptClass, isStatic, 0);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction0(const char* name, const char* scriptClass, bool isStatic, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction0(function, name, scriptClass, isStatic, callback, dispatch, result) : 0;
}

inline NativeFunction* ConstructFunction2(NativeFunction* function, const char* name, const char* scriptClass,
                                          bool isStatic, NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second)
{
    FUN_14270da50(function, name, scriptClass, isStatic, 2);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    function->parameters[1].type = ScriptType(second);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction2(const char* name, const char* scriptClass, bool isStatic, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first,
                                    ScriptType::Kind second)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction2(function, name, scriptClass, isStatic, callback, dispatch, result, first, second) : 0;
}

void FUN_14144f9f0(VirtualMachine*& machine)
{
    AllocationContext context;
    context.Enter(0x17);

    machine->BindNativeMethod(NewFunction1("EnableAmbientParticles", "Weather", true, DAT_141450040, DAT_142d9c448, ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewObjectFunction(FUN_141450840, "FindWeather", "Weather", FUN_141450050, machine));
    machine->BindNativeMethod(NewFunction1("ForceActive", "Weather", false, DAT_14144f930, DAT_142db29a8, ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("GetClassification", "Weather", false, DAT_14144f990, DAT_142db2a78, ScriptType::kInteger));
    machine->BindNativeMethod(NewObjectFunction(FUN_1414506e0, "GetCurrentWeather", "Weather", FUN_141450080, machine));
    machine->BindNativeMethod(NewFunction0("GetCurrentWeatherTransition", "Weather", true, FUN_1414500a0, DAT_142d9df48, ScriptType::kFloat));
    machine->BindNativeMethod(NewObjectFunction(FUN_1414506e0, "GetOutgoingWeather", "Weather", FUN_1414500c0, machine));
    machine->BindNativeMethod(NewFunction0("GetSkyMode", "Weather", true, FUN_1414500e0, DAT_142db2c68, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction0("ReleaseOverride", "Weather", true, FUN_141450100, DAT_142d9a5f8, ScriptType::kNone));
    machine->BindNativeMethod(NewFunction2("SetActive", "Weather", false, FUN_14144f950, DAT_142db2d48, ScriptType::kNone, ScriptType::kBoolean, ScriptType::kBoolean));

    context.Leave();
}
}   // namespace f4m_14144f9f0
