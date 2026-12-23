// src/f4staging/f4blk_1413c0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1413cf020
namespace f4m_1413cf020 {
struct Record_1413cf020 { unsigned char unknown[0xb0]; int count; };

bool FUN_1413cf020(void*, void*, const Record_1413cf020* self)
{
    return self->count > 0;
}
}   // namespace f4m_1413cf020

// @f4 0x1413cf040
namespace f4m_1413cf040 {
class IngredientItem { public: void SetIngredientEffectLearned(unsigned); };

void FUN_1413cf040(void*, void*, IngredientItem* item, unsigned index)
{
    item->SetIngredientEffectLearned(index);
}
}   // namespace f4m_1413cf040

// @f4 0x1413cf060
namespace f4m_1413cf060 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_140075440(void*, void*, void*);

void FUN_1413cf060(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140075440(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1413cf060

// @f4 0x1413cf070
namespace f4m_1413cf070 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_1400753f0(void*, void*, void*);

void FUN_1413cf070(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_1400753f0(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1413cf070

// @f4 0x1413cf090
namespace f4m_1413cf090 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413cf090(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413cf090

// @f4 0x1413cf110
namespace f4m_1413cf110 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413cf110(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413cf110

// @f4 0x1413cf1a0
namespace f4m_1413cf1a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1413cf1a0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413cf1a0

// @f4 0x1413cf1c0
namespace f4m_1413cf1c0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_1413cf1c0(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_1413cf1c0

// @f4 0x1413cf1f0
namespace f4m_1413cf1f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413cf1f0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1413cf1f0

// @f4 0x1413cf240
namespace f4m_1413cf240 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413cf240(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1413cf240

// @f4 0x1413cf2a0
namespace f4m_1413cf2a0 {
// BSScript::NativeFunction0<IngredientItem,unsigned int>::NativeFunction0  // src: PDB 1.10.155

// BSScript::NativeFunction0<IngredientItem,unsigned int> vftable  // src: PDB 1.10.155
extern const unsigned char DAT_142d9f538[];

// Per-thread initialization flag of the script runtime.  // src: PDB 1.10.155
extern "C" __declspec(thread) int DAT_146a8c9c0;

// BSScript::NF_util::NativeFunctionBase::NativeFunctionBase  // src: PDB 1.10.155
extern void FUN_14270da50(void* self, const char* asName, const char* asObjName, bool abIsStatic, unsigned int auiNumParams);

// Parameter classes of the registered stub.  // src: PDB 1.10.155
struct IngredientItem;
struct IVirtualMachine;

// A native function stub: the VM calls it with the running machine, the stack id and the self object.
typedef unsigned int (__fastcall* NativeStubFn)(IVirtualMachine* a_vm, unsigned int a_stackID, IngredientItem* a_self);

// BSScript::TypeInfo  // src: PDB 1.10.155
struct TypeInfo {
    union {
        void* pComplexTypeInfo;      // a complex type, or a raw-type code
        unsigned int rawType;
    } uData;

    TypeInfo() { uData.pComplexTypeInfo = nullptr; }
};

// Holds the thread-local initialization flag while the return type is set up.  // src: PDB 1.10.155
struct InitStateScope {
    int saved;

    InitStateScope() : saved(DAT_146a8c9c0) {}
    ~InitStateScope() { DAT_146a8c9c0 = saved; }
};

// BSScript::NativeFunction0<IngredientItem,unsigned int>  // src: PDB 1.10.155
struct NativeFunction0UInt {
    const unsigned char* vftable;    // 0x00
    char pad08[0x20];                // 0x08: NativeFunctionBase fields
    TypeInfo kRetType;               // 0x28
    char pad30[0x20];                // 0x30: NativeFunctionBase fields
    NativeStubFn pStub;              // 0x50
};

NativeFunction0UInt* FUN_1413cf2a0(NativeFunction0UInt* self, const char* asName, const char* asObjName, NativeStubFn apStub)
{
    FUN_14270da50(self, asName, asObjName, false, 0);
    self->pStub = apStub;
    self->vftable = DAT_142d9f538;
    {
        InitStateScope scope;
        TypeInfo retType;
        retType.uData.rawType = 3;       // UInt
        self->kRetType = retType;
    }
    return self;
}
}   // namespace f4m_1413cf2a0

// @f4 0x1413cf320
namespace f4m_1413cf320 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9f608[];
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

NativeFunction* FUN_1413cf320(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9f608;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace f4m_1413cf320

// @f4 0x1413cf3a0
namespace f4m_1413cf3a0 {
extern char DAT_142d9f3a8;
extern __declspec(thread) int DAT_146a8c9c0;
void FUN_14270da50(void* object, void* first, void* second, int third, int fourth);

struct TypeCode {
    struct Fields {
        uint32_t type;
        uint32_t field_04;
    };
    TypeCode() { raw = 0; }
    union {
        uint64_t raw;
        Fields fields;
    };
};

struct ScopedTag {
    int previous;
    ScopedTag(int tag) {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = tag;
    }
    ~ScopedTag() { DAT_146a8c9c0 = previous; }
};

struct Function {
    void* vtable;
    char field_08[0x20];
    TypeCode returnType;
    char field_30[0x20];
    void* callback;
};

// Constructs a function object: base setup, vtable, callback and return type.
Function* FUN_1413cf3a0(Function* object, void* first, void* second, void* callback) {
    FUN_14270da50(object, first, second, 0, 0);
    object->callback = callback;
    object->vtable = &DAT_142d9f3a8;
    TypeCode code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace f4m_1413cf3a0

// @f4 0x1413cf420
namespace f4m_1413cf420 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9f468[];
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

NativeFunction* FUN_1413cf420(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9f468;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_1413cf420

// @f4 0x1413cf500
namespace f4m_1413cf500 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14270dc70(void* object);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Destroys the object, then frees its memory when the low flag bit is set.
void* FUN_1413cf500(void* object, uint32_t flags)
{
    FUN_14270dc70(object);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1413cf500

// @f4 0x1413cf560
namespace f4m_1413cf560 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413cf560(void* apArg1, int apArg2)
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
}   // namespace f4m_1413cf560

// @f4 0x1413cf5c0
namespace f4m_1413cf5c0 {
struct MemoryManager;
struct NativeIngredientFunction;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* object, bool aligned);
void FUN_14270dc70(NativeIngredientFunction* function);

struct NativeIngredientFunction
{
    NativeIngredientFunction* FUN_1413cf5c0(uint32_t deleteFlags);
};

NativeIngredientFunction* NativeIngredientFunction::FUN_1413cf5c0(uint32_t deleteFlags)
{
    FUN_14270dc70(this);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }

    return this;
}
}   // namespace f4m_1413cf5c0

// @f4 0x1413cf620
namespace f4m_1413cf620 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413cf620(void* apArg1, int apArg2)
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
}   // namespace f4m_1413cf620

// @f4 0x1413cf740
namespace f4m_1413cf740 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int DAT_145a69260;
extern PapyrusVariable DAT_145a69250;
extern "C" void FUN_142bd23c0();
extern "C" int FUN_142936bcc(void (*func)());
extern "C" void* FUN_1413cf9c0(void* stack, void* vm);
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413cf740)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction_1413cf740(void* stack, NativeFunction1413cf740 function, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = FUN_1413cf9c0(stack, vm);
    if (argument)
        function(vm, stackID, argument);
    else
        succeeded = false;
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.rawType = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        FUN_142936bcc(FUN_142bd23c0);
    }
    PapyrusVariable none;
    FUN_1426f0fb0(&none, &DAT_145a69250);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    FUN_1426f0960(&none);
    return succeeded;
}
}   // namespace f4m_1413cf740

// @f4 0x1413cf820
namespace f4m_1413cf820 {
namespace BSScript {

struct IComplexType;
struct IngredientItem;
struct VirtualMachine;

struct Variable {
    union TypeData {
        int eRawType;
        IComplexType* pComplexTypeInfo;
    } VarType;
    unsigned __int64 uiValue;
};

}

using BSScript::IngredientItem;
using BSScript::Variable;
using BSScript::VirtualMachine;

extern Variable DAT_145a69250;
extern unsigned DAT_145a69260;

extern "C" {
IngredientItem* FUN_1413cf9c0(Variable* arSelf, VirtualMachine* apVM);
void FUN_1426f0960(Variable* value);
void FUN_1426f0fb0(Variable* dest, const Variable& source);
void FUN_142936bcc(void(__fastcall* fn)());
void FUN_142bd23c0();
}

typedef void(__fastcall* StubProc)(VirtualMachine*, unsigned int, IngredientItem*, unsigned int);

static inline void swapVariables(Variable* a, Variable* b)
{
    Variable::TypeData t = a->VarType;
    a->VarType = b->VarType;
    b->VarType = t;
    unsigned __int64 v = a->uiValue;
    a->uiValue = b->uiValue;
    b->uiValue = v;
}

// BSScript::NativeFunction1<IngredientItem,void,unsigned int>::StubHandler<unsigned int,unsigned int,0,DummyStruct>::CallStub  // src: PDB 1.10.155
bool FUN_1413cf820(Variable* arSelf, StubProc apStub, unsigned int p1, VirtualMachine* apVM, unsigned int auiStackID, Variable* arRetValue)
{
    bool bStubCalled = true;
    IngredientItem* pItem = FUN_1413cf9c0(arSelf, apVM);
    if (pItem != nullptr)
        apStub(apVM, auiStackID, pItem, p1);
    else
        bStubCalled = false;

    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69250.VarType.pComplexTypeInfo = nullptr;
        DAT_145a69250.VarType.eRawType = 0;
        DAT_145a69250.uiValue = 0;
        DAT_145a69260 |= 1;
        FUN_142936bcc(FUN_142bd23c0);
    }

    Variable result;
    result.VarType.pComplexTypeInfo = nullptr;
    result.VarType.eRawType = 0;
    result.uiValue = 0;
    FUN_1426f0fb0(&result, DAT_145a69250);

    swapVariables(&result, arRetValue);

    FUN_1426f0960(&result);
    return bStubCalled;
}
}   // namespace f4m_1413cf820

// @f4 0x1413cf900
namespace f4m_1413cf900 {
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
struct TypeInfo_1413cf900
{
	TypeInfo_1413cf900() {}
	explicit TypeInfo_1413cf900(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413cf900
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413cf900(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_1413cf900(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413cf900() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413cf900& operator=(Variable_1413cf900&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo_1413cf900 VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_1413cf9c0(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool FUN_1413cf900(Variable_14139e0e0& arSelf, bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable_1413cf900& arRetValue)
{
	Actor* pSelf = FUN_1413cf9c0(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413cf900 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413cf900

// @f4 0x1413cf9c0
namespace f4m_1413cf9c0 {
struct ScriptObjectRef_1413cf9c0 {
    void* obj;
};

struct HandlePolicy_1413cf9c0 {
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

extern HandlePolicy_1413cf9c0* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_1413cf9c0* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_1413cf9c0(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x21)
void* UnpackScriptForm_1413cf9c0(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1413cf9c0(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x21u, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x21u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413cf9c0

// @f4 0x1413cfa80
namespace f4m_1413cfa80 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cfa80(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cfa80

// @f4 0x1413cfa90
namespace f4m_1413cfa90 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cfa90(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cfa90

// @f4 0x1413cfaa0
namespace f4m_1413cfaa0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cfaa0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cfaa0

// @f4 0x1413cfab0
namespace f4m_1413cfab0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cfab0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cfab0

// @f4 0x1413cfac0
namespace f4m_1413cfac0 {
class NiObject {
public:
    bool FUN_1413cfac0();

    void* vtable;
};

bool NiObject::FUN_1413cfac0()
{
    return vtable != 0;
}
}   // namespace f4m_1413cfac0

// @f4 0x1413cfad0
namespace f4m_1413cfad0 {
class IngredientItem;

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
bool FUN_1413cf680(BSScript::Variable& baseValue, BSScript::NativeFunction0<IngredientItem, unsigned int>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413cf680(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<IngredientItem, unsigned int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413cfad0

// @f4 0x1413cfb30
namespace f4m_1413cfb30 {
struct ScriptStack;
struct ScriptValue;
struct VirtualMachine;
struct IngredientItem;

typedef void (*IngredientCallback)(VirtualMachine*, uint32_t, IngredientItem*);

struct StackFrame
{
    ScriptStack* stack;
};

uint32_t FUN_142704000(ScriptStack* stack, const StackFrame* frame);
bool FUN_1413cf740(const ScriptValue* base, IngredientCallback callback,
                  VirtualMachine* vm, uint32_t stackId, ScriptValue& result);

struct IngredientNativeFunction
{
    void* vtable;
    const char* functionName;
    const char* className;
    const char* stateName;
    uint64_t returnType;
    uint64_t parameterInfo[5];
    IngredientCallback callback;

    bool FUN_1413cfb30(const ScriptValue* base, VirtualMachine* vm, uint32_t stackId,
                      ScriptValue& result, const StackFrame& frame);
};

bool IngredientNativeFunction::FUN_1413cfb30(const ScriptValue* base, VirtualMachine* vm,
                                           uint32_t stackId, ScriptValue& result,
                                           const StackFrame& frame)
{
    FUN_142704000(frame.stack, &frame);
    return FUN_1413cf740(base, callback, vm, stackId, result);
}
}   // namespace f4m_1413cfb30

// @f4 0x1413cfb90
namespace f4m_1413cfb90 {
class IngredientItem;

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
bool FUN_1413cf900(BSScript::Variable& baseValue, BSScript::NativeFunction0<IngredientItem, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413cf900(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<IngredientItem, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413cfb90

// @f4 0x1413cfbf0
namespace f4m_1413cfbf0 {
struct ScriptVM;

struct ScriptValue {
    uint64_t type;
    int32_t intValue;
};

struct ScriptStack {
    ScriptVM* vm;
    void* owner;
    void* frame;
    void* caller;
    void* state;
    void* locals;
    void* args;
    uint32_t argCount;
};

struct IngredientNative {
    void* vtable;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* function;
};

extern uint32_t FUN_142704000(ScriptVM* vm, ScriptStack* stack);
extern ScriptValue* FUN_142704060(ScriptVM* vm, ScriptStack* stack, uint32_t a, uint32_t b);
extern int FUN_1404de1a0(ScriptValue* v);
extern void FUN_1413cf820(void* a, void* b, int32_t n, void* c, uint32_t d, void* e);

static int32_t GetCount(ScriptStack* stack)
{
    uint32_t index = FUN_142704000(stack->vm, stack);
    if (stack->argCount > 0) {
        ScriptValue* v = FUN_142704060(stack->vm, stack, 0, index);
        if (FUN_1404de1a0(v) == 3) {
            int32_t n = v->intValue;
            if (n < 0)
                n = 0;
            return n;
        }
    }
    return 0;
}

void FUN_1413cfbf0(IngredientNative* self, void* a, void* b, uint32_t c, void* d, ScriptStack* stack)
{
    int32_t n = GetCount(stack);
    FUN_1413cf820(a, self->function, n, b, c, d);
}
}   // namespace f4m_1413cfbf0

// @f4 0x1413cfca0
namespace f4m_1413cfca0 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413cfca0_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413cfca0_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413cfca0(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x21, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413cfca0

// @f4 0x1413cfd80
namespace f4m_1413cfd80 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413cfd80(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413cfd80

// @f4 0x1413cfdd0
namespace f4m_1413cfdd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413cfdd0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1413cfdd0

// @f4 0x1413cff30
namespace f4m_1413cff30 {
extern "C" void* DAT_1458d3308;
extern "C" void FUN_141373930(void* a, void* b);

struct Cls_1413cff30 {
    void* vtbl;
};

struct Vtbl_1413cff30 {
    uint8_t unk00[0x198];
    void* (__fastcall* get198)(Cls_1413cff30* self);
};

struct Obj_1413cff30 {
    void* vtbl;
};

struct Vtbl2_1413cff30 {
    uint8_t unk00[0x38];
    void* (__fastcall* call38)(Obj_1413cff30* self, uint32_t a2, void* a3);
};

extern "C" void FUN_1413cff30(Cls_1413cff30* self, uint32_t a2, void* a3)
{
    void* r = reinterpret_cast<Vtbl_1413cff30*>(self->vtbl)->get198(self);
    void* g = DAT_1458d3308;
    Obj_1413cff30* obj = static_cast<Obj_1413cff30*>(r);
    void* out = reinterpret_cast<Vtbl2_1413cff30*>(obj->vtbl)->call38(obj, 0xa4, a3);
    FUN_141373930(g, out);
}
}   // namespace f4m_1413cff30

// @f4 0x1413cff80
namespace f4m_1413cff80 {
struct VirtualMachine;

// Input-enable layer object; the first field is its handle.
struct BSInputEnableLayer {
    uint32_t handle;
};

extern void* DAT_1458d0780;
extern void* DAT_145aa4388;

void FUN_141b21ea0(void* manager, uint32_t handle, uint32_t mask, uint32_t zero, uint32_t flags);
void FUN_141b21fc0(void* manager, uint32_t handle, uint32_t mask, uint32_t zero, uint32_t flags);
void FUN_140db7dd0(void* player);

void FUN_1413cff80(VirtualMachine* vm, uint32_t stackId, BSInputEnableLayer* layer,
                   bool abMovement, bool abFighting, bool abCamSwitch, bool abLooking,
                   bool abSneaking, bool abMenu, bool abActivate, bool abJournalTabs,
                   bool abVATS, bool abFavorites, bool abRunning)
{
    uint32_t userMask = 0;
    if (abMovement) {
        userMask = 0x401;
    }
    if (abFighting) {
        userMask |= 0x40;
    }
    uint32_t otherMask = 0;
    if (abCamSwitch) {
        otherMask = 8;
    }
    if (abLooking) {
        userMask |= 2;
    }
    if (abSneaking) {
        userMask |= 0x80;
    }
    if (abMenu) {
        userMask |= 0x100;
    }
    if (abActivate) {
        otherMask |= 2;
    }
    if (abJournalTabs) {
        otherMask |= 1;
    }
    if (abVATS) {
        otherMask |= 0x10;
    }
    if (abFavorites) {
        otherMask |= 0x20;
    }
    if (abRunning) {
        otherMask |= 0x100;
    }
    if (userMask != 0) {
        FUN_141b21ea0(DAT_1458d0780, layer->handle, userMask, 0, 3);
    }
    if (otherMask != 0) {
        FUN_141b21fc0(DAT_1458d0780, layer->handle, otherMask, 0, 3);
        FUN_140db7dd0(DAT_145aa4388);
    }
}
}   // namespace f4m_1413cff80
