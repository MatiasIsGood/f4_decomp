// src/f4staging/f4blk_1413b0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include "BSFixedString.h"
#include <intrin.h>
#include <memory>

// @f4 0x1413bf010
namespace f4m_1413bf010 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_1413bf010(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_1413bf010

// @f4 0x1413bf040
namespace f4m_1413bf040 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413bf040(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413bf040

// @f4 0x1413bf090
namespace f4m_1413bf090 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413bf090(ManagedObject* const& object)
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
}   // namespace f4m_1413bf090

// @f4 0x1413bf0f0
namespace f4m_1413bf0f0 {
extern char DAT_142d9cab8;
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
Function* FUN_1413bf0f0(Function* object, void* first, void* second, void* callback) {
    FUN_14270da50(object, first, second, 0, 0);
    object->callback = callback;
    object->vtable = &DAT_142d9cab8;
    TypeCode code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace f4m_1413bf0f0

// @f4 0x1413bf170
namespace f4m_1413bf170 {
extern const void* const DAT_142d9cb78; // ??_7?$NativeLatentFunction0@VEffectSetting@@AEBVBSFixedString@@@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction0<EffectSetting, BSFixedString, ...> (vtable ??_7?$NativeLatentFunction0@VEffectSetting@@AEBVBSFixedString@@@BSScript@@6B@): a latent native member function of EffectSetting.
class EffectSettingLatentNativeFunction0_1413bf170
{
public:
    typedef void* Callback;

    EffectSettingLatentNativeFunction0_1413bf170(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_1413bf0f0(BSScript::EffectSettingLatentNativeFunction0_1413bf170* function, const char* name, const char* className,
                   BSScript::EffectSettingLatentNativeFunction0_1413bf170::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction0<EffectSetting, BSFixedString, ...> vtable); BSFixedString is script type 2
EffectSettingLatentNativeFunction0_1413bf170::EffectSettingLatentNativeFunction0_1413bf170(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_1413bf0f0(this, name, className, callback, extra);
    vtable = &DAT_142d9cb78;
    extra = TypeInfo(2); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_1413bf170

// @f4 0x1413bf1e0
namespace f4m_1413bf1e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413bf1e0(void* apArg1, int apArg2)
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
}   // namespace f4m_1413bf1e0

// @f4 0x1413bf240
namespace f4m_1413bf240 {
extern unsigned char DAT_1438cc980[]; // MemoryManager cbuffer
extern unsigned DAT_1438cce00;        // MemoryManager initFence

extern void FUN_14270dc70(void *thisPtr);                        // BSScript::NF_util::NativeFunctionBase::~NativeFunctionBase  // src: PDB 1.10.155
extern void FUN_141b0f450(void *cbuffer, void *initFence);       // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void FUN_141b0f2e0(void *cbuffer, void *ptr, bool zero);  // MemoryManager::Deallocate  // src: PDB 1.10.155

// BSScript::NativeLatentFunction0<EffectSetting, BSFixedString const &>::`scalar deleting destructor'  // src: PDB 1.10.155
void *FUN_1413bf240(void *thisPtr, int shouldDeallocate)
{
    FUN_14270dc70(thisPtr);

    if (shouldDeallocate & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, thisPtr, false);
    }

    return thisPtr;
}
}   // namespace f4m_1413bf240

// @f4 0x1413bf2a0
namespace f4m_1413bf2a0 {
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
struct TypeInfo_1413bf2a0
{
	TypeInfo_1413bf2a0() {}
	explicit TypeInfo_1413bf2a0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413bf2a0
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413bf2a0(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_1413bf2a0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413bf2a0() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413bf2a0& operator=(Variable_1413bf2a0&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo_1413bf2a0 VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_14139f950(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool FUN_1413bf2a0(Variable_14139e0e0& arSelf, bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable_1413bf2a0& arRetValue)
{
	Actor* pSelf = FUN_14139f950(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413bf2a0 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413bf2a0

// @f4 0x1413bf360
namespace f4m_1413bf360 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413bf360(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413bf360

// @f4 0x1413bf370
namespace f4m_1413bf370 {
class NiObject {
public:
    bool FUN_1413bf370();

    void* vtable;
};

bool NiObject::FUN_1413bf370()
{
    return vtable != 0;
}
}   // namespace f4m_1413bf370

// @f4 0x1413bf380
namespace f4m_1413bf380 {
class EffectSetting;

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
bool FUN_1413bf2a0(BSScript::Variable& baseValue, BSScript::NativeFunction0<EffectSetting, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413bf2a0(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<EffectSetting, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413bf380

// @f4 0x1413bf3f0
namespace f4m_1413bf3f0 {
// src: STRING "Enchantment" (the script object type name it passes); reasoned name. It forwards the type id 0x18 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void FUN_1413bf3f0(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x18, "Enchantment");
}
}   // namespace f4m_1413bf3f0

// @f4 0x1413bf510
namespace f4m_1413bf510 {
struct Record_1413bf510 { unsigned char unknown[0xb0]; int count; };

bool FUN_1413bf510(void*, void*, const Record_1413bf510* self)
{
    return self->count > 0;
}
}   // namespace f4m_1413bf510

// @f4 0x1413bf540
namespace f4m_1413bf540 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413bf540(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413bf540

// @f4 0x1413bf5c0
namespace f4m_1413bf5c0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413bf5c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413bf5c0

// @f4 0x1413bf650
namespace f4m_1413bf650 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1413bf650(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413bf650

// @f4 0x1413bf670
namespace f4m_1413bf670 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_1413bf670(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_1413bf670

// @f4 0x1413bf6a0
namespace f4m_1413bf6a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413bf6a0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413bf6a0

// @f4 0x1413bf6f0
namespace f4m_1413bf6f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413bf6f0(ManagedObject* const& object)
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
}   // namespace f4m_1413bf6f0

// @f4 0x1413bf750
namespace f4m_1413bf750 {
extern char DAT_142d9cc58;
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
Function* FUN_1413bf750(Function* object, void* first, void* second, void* callback) {
    FUN_14270da50(object, first, second, 0, 0);
    object->callback = callback;
    object->vtable = &DAT_142d9cc58;
    TypeCode code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace f4m_1413bf750

// @f4 0x1413bf7e0
namespace f4m_1413bf7e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413bf7e0(void* apArg1, int apArg2)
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
}   // namespace f4m_1413bf7e0

// @f4 0x1413bf840
namespace f4m_1413bf840 {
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
struct TypeInfo_1413bf840
{
	TypeInfo_1413bf840() {}
	explicit TypeInfo_1413bf840(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413bf840
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413bf840(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_1413bf840(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413bf840() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413bf840& operator=(Variable_1413bf840&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo_1413bf840 VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_1413bf900(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool FUN_1413bf840(Variable_14139e0e0& arSelf, bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable_1413bf840& arRetValue)
{
	Actor* pSelf = FUN_1413bf900(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413bf840 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413bf840

// @f4 0x1413bf900
namespace f4m_1413bf900 {
struct ScriptObjectRef_1412c7e30 {
    void* obj;
};

struct HandlePolicy_1412c7e30 {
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

extern HandlePolicy_1412c7e30* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_1412c7e30* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_1412c7e30(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x93)
void* FUN_1413bf900(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1412c7e30(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x18u, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x18u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413bf900

// @f4 0x1413bf9c0
namespace f4m_1413bf9c0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413bf9c0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413bf9c0

// @f4 0x1413bf9d0
namespace f4m_1413bf9d0 {
class NiObject {
public:
    bool FUN_1413bf9d0();

    void* vtable;
};

bool NiObject::FUN_1413bf9d0()
{
    return vtable != 0;
}
}   // namespace f4m_1413bf9d0

// @f4 0x1413bf9e0
namespace f4m_1413bf9e0 {
class EnchantmentItem;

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
bool FUN_1413bf840(BSScript::Variable& baseValue, BSScript::NativeFunction0<EnchantmentItem, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413bf840(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<EnchantmentItem, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413bf9e0

// @f4 0x1413bfa40
namespace f4m_1413bfa40 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413bfa40_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413bfa40_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413bfa40(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x18, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413bfa40

// @f4 0x1413bfb20
namespace f4m_1413bfb20 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413bfb20(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413bfb20

// @f4 0x1413bfb70
namespace f4m_1413bfb70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413bfb70(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413bfb70

// @f4 0x1413bfbe0
namespace f4m_1413bfbe0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_1413bfbe0(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1413bfbe0

// @f4 0x1413bfc40
namespace f4m_1413bfc40 {
namespace {

// A single byte-sized state flag stored by the owner.
struct StateFlag {
    bool value;
};

// The polymorphic helper consulted by the owner.
struct StateProbe {
    virtual void probe0() = 0;
    virtual void probe1() = 0;
    virtual void probe2() = 0;
    virtual void probe3() = 0;
    virtual bool evaluate(StateFlag* flag) = 0;
};

// Owner layout: byte flags first, the probe object second.
struct StateOwner {
    StateFlag* flags;
    StateProbe* probe;
};

} // namespace

// FUN_1413bfc40: 43 bytes.
// If a flag is supplied, ask the probe to evaluate it and fold the
// answer into the owner's flag byte. Always succeeds.
int FUN_1413bfc40(StateOwner* self, void* unused, StateFlag* flag)
{
    if (flag)
        self->flags->value &= self->probe->evaluate(flag);
    return true;
}
}   // namespace f4m_1413bfc40

// @f4 0x1413bfc90
namespace f4m_1413bfc90 {
void FUN_140011500(void* target);

int32_t FUN_1413bfc90(void** owner)
{
    FUN_140011500(*owner);
    return true;
}
}   // namespace f4m_1413bfc90

// @f4 0x1413bfcc0
namespace f4m_1413bfcc0 {
void FUN_1400115b0(void* target);

int32_t FUN_1413bfcc0(void** owner)
{
    FUN_1400115b0(*owner);
    return true;
}
}   // namespace f4m_1413bfcc0

// @f4 0x1413bfce0
namespace f4m_1413bfce0 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// FUN_1413bfce0: notify the optional object, then report success.
int FUN_1413bfce0(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_1413bfce0

// @f4 0x1413bfd10
namespace f4m_1413bfd10 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_1413bfd10(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1413bfd10

// @f4 0x1413bfd40
namespace f4m_1413bfd40 {
struct InitObject_1413bfd40 {
    uint64_t unk00;          
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t unk18;          
    uint8_t initialized;     
};

struct Output_1413bfd40 {
    union {
        uint64_t unk00;      
        uint32_t unk00Low;   
    };
    uint64_t unk08;          
};

struct StateGlobal_1413bfd40 {
    union {
        uint64_t unk00;      
        uint32_t unk00Low;   
    };
    uint64_t unk08;          
    uint32_t flags;          
};

extern uint8_t DAT_145aa425c;
extern StateGlobal_1413bfd40 DAT_145a69250;
extern uint8_t DAT_142bd23c0;

void FUN_140ba11a0(uint64_t* target);
void FUN_142936bcc(uint8_t* data);
void FUN_1426f0fb0(Output_1413bfd40* output, StateGlobal_1413bfd40* state);

Output_1413bfd40* FUN_1413bfd40(InitObject_1413bfd40* object, Output_1413bfd40* result)
{
    if (!object->initialized)
    {
        DAT_145aa425c = 0;
        FUN_140ba11a0(&object->unk10);
        object->initialized = 1;
    }

    uint32_t flags = DAT_145a69250.flags;
    if (!(flags & 1))
    {
        flags |= 1;
        DAT_145a69250.unk00 = 0;
        DAT_145a69250.unk00Low = 0;
        DAT_145a69250.unk08 = 0;
        DAT_145a69250.flags = flags;
        FUN_142936bcc(&DAT_142bd23c0);
    }

    result->unk00 = 0;
    (&result->unk00Low)[0] = 0;
    result->unk08 = 0;
    FUN_1426f0fb0(result, &DAT_145a69250);
    return result;
}
}   // namespace f4m_1413bfd40

// @f4 0x1413bfdd0
namespace f4m_1413bfdd0 {
extern "C" {
__declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destsz, const void* src, size_t count);
const char* FUN_141b41fe0(const void*);
uint32_t FUN_140466520(void*, size_t);
uint32_t FUN_1404447e0(void*, uint32_t);
}

struct StreamBuf {
    char* base;
    size_t size;
    char* cur;
};

struct StorageObj {
    void** vtbl;
    uint64_t pad8;
    StreamBuf* buf;
    uint8_t buffered;

    uint32_t WriteRaw(size_t size, const void* data) {
        typedef uint32_t (*Fn)(StorageObj*, size_t, const void*);
        return ((Fn)vtbl[5])(this, size, data);
    }

    __forceinline uint32_t WriteString(const char* s) {
        uint32_t len = s ? (uint32_t)strlen(s) : 0;
        if (buffered && buf) {
            uint32_t err = FUN_140466520(this, (size_t)len + 4);
            if (err != 0) {
                return err;
            }
            StreamBuf* b = buf;
            uint32_t len2 = s ? (uint32_t)strlen(s) : 0;
            *(uint32_t*)b->cur = len2;
            b->cur += 4;
            if (len2 != 0) {
                memcpy_s(b->cur, (size_t)(b->base + b->size - b->cur), s, len2);
                b->cur += len2;
            }
            return 0;
        }
        uint32_t err = FUN_1404447e0(this, len);
        if (err != 0) {
            return err;
        }
        if (len != 0) {
            return WriteRaw(len, s);
        }
        return 0;
    }

    __forceinline uint32_t WriteU32(uint32_t v) {
        if (buffered && buf) {
            uint32_t err = FUN_140466520(this, 4);
            if (err != 0) {
                return err;
            }
            StreamBuf* b = buf;
            *(uint32_t*)b->cur = v;
            b->cur += 4;
            return 0;
        }
        return WriteRaw(4, &v);
    }
};

struct EntryObj {
    uint8_t pad0[0x10];
    uint64_t fixedStr;
    uint32_t val18;
};

extern "C" bool FUN_1413bfdd0(const EntryObj* self, StorageObj* storage) {
    const char* s = FUN_141b41fe0(&self->fixedStr);
    return storage->WriteString(s) == 0 && storage->WriteU32(self->val18) == 0;
}
}   // namespace f4m_1413bfdd0

// @f4 0x1413bff20
namespace f4m_1413bff20 {
// Objects that count the references held to them. A polymorphic class keeps the count behind its vtable.
struct BSIntrusiveRefCounted
{
    volatile long lRefCount;
};

namespace BSStorageDefs
{
    enum ErrorCode { kNone = 0 };

    enum SeekMode { kBegin = 0 };

    class StreamBuffer;
}

// A byte stream something saves itself to and loads itself from.
class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual unsigned long GetBufferSize() const = 0;
    virtual unsigned long GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(long long a_position, BSStorageDefs::SeekMode a_mode) const = 0;
    virtual BSStorageDefs::ErrorCode Read(unsigned long a_size, void* a_buffer) const = 0;
    virtual BSStorageDefs::ErrorCode Write(unsigned long a_size, const void* a_buffer) = 0;

    // Reads one value of any type; what was read is kept only when the read succeeded.
    template <class T>
    BSStorageDefs::ErrorCode Read(T& a_val) const
    {
        __declspec(align(8)) T temp;   // Q14: 8-byte aligned read temporary
        BSStorageDefs::ErrorCode err = Read(sizeof(T), &temp);
        if (err == BSStorageDefs::kNone)
            a_val = temp;
        return err;
    }

    BSStorageDefs::ErrorCode ReadString(BSFixedString& a_string, bool abShortLength) const;

    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;   // 0x10
    bool UseStreamBuffer;                                          // 0x18
};

namespace BSScript
{
    // A script virtual machine. Objects that keep one hold its reference count.
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
    };
}

namespace GameScript
{
    // The game's holder of the script virtual machine.
    class GameVM
    {
    public:
        void* unk00;   // 0x00
        void* unk08;   // 0x08
        void* unk10;   // 0x10
        void* unk18;   // 0x18
        void* unk20;   // 0x20
        void* unk28;   // 0x28
        void* unk30;   // 0x30
        void* unk38;   // 0x38
        void* unk40;   // 0x40
        void* unk48;   // 0x48
        void* unk50;   // 0x50
        void* unk58;   // 0x58
        void* unk60;   // 0x60
        void* unk68;   // 0x68
        void* unk70;   // 0x70
        void* unk78;   // 0x78
        void* unk80;   // 0x80
        void* unk88;   // 0x88
        void* unk90;   // 0x90
        void* unk98;   // 0x98
        void* unkA0;   // 0xa0
        void* unkA8;   // 0xa8
        BSScript::IVirtualMachine* virtualMachine;   // 0xb0
    };

    extern GameVM* DAT_1458d3308;   // GameVM* pinstanceS: the game's one virtual machine holder

    // A functor the game thread runs later; a smart pointer keeps it alive until then.
    class DelayFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~DelayFunctor();
        virtual void Run() = 0;
        virtual bool IsLatent() const = 0;
        virtual bool NeedsSave() const { return false; }
        virtual unsigned int GetFunctorTypeID() const = 0;
        virtual bool SaveImpl(BSStorage& a_storage) const = 0;
        virtual bool LoadImpl(const BSStorage& a_storage, unsigned int auiVersion, bool& abDone) = 0;

        // Writes the functor's type and the stack it belongs to, then lets the functor write its own data.
        bool Save(BSStorage& a_storage) const;

    protected:
        unsigned int uiStackID;   // 0x0c

    private:
        // Reads the stack the functor belongs to, then lets the functor read its own data.
        bool Load(const BSStorage& a_storage, unsigned int auiVersion, bool& abDone);
    };

    namespace
    {
        // What the functor needs to know about the movie it plays.
        struct MovieData
        {
            BSFixedString sFileName;
            unsigned int uiFlags;
            unsigned int uiUninitialized;
            bool bStarted;
            BSScript::IVirtualMachine* pVM;
            void SetOptions(bool abInterruptible, bool abLetterBoxed, bool abAudioMuted, bool abMusicMuted)
            {
                if (abInterruptible)
                    uiFlags |= 1;
                else
                    uiFlags &= ~1u;
                if (abLetterBoxed)
                    uiFlags |= 2;
                else
                    uiFlags &= ~2u;
                if (abAudioMuted)
                    uiFlags |= 4;
                else
                    uiFlags &= ~4u;
                if (abMusicMuted)
                    uiFlags |= 8;
                else
                    uiFlags &= ~8u;
                uiFlags &= ~0x10u;
            }
        };

        class PlayBinkFunctor : public DelayFunctor
        {
        public:
            void Run() override;
            bool LoadImpl(const BSStorage& aStorage, unsigned int aScriptSaveVersion, bool&) override;

        private:
            MovieData m_data;
        };
    }
}

// src: PC_PDB_2019 0x1413bff20
bool GameScript::PlayBinkFunctor::LoadImpl(const BSStorage& aStorage, unsigned int aScriptSaveVersion, bool&)
{
    bool bResult = aStorage.ReadString(m_data.sFileName, false) == BSStorageDefs::kNone;

    if (aScriptSaveVersion >= 14)
    {
        unsigned int uiReadFlags;
        bResult = bResult && aStorage.Read(uiReadFlags) == BSStorageDefs::kNone;
        if (bResult)
            m_data.uiFlags = uiReadFlags;
    }
    else
    {
        bool bInterruptible = false;
        bool bAudioMuted = false;
        bool bMusicMuted = false;
        bool bLetterBoxed = false;

        bResult = bResult && aStorage.Read(bInterruptible) == BSStorageDefs::kNone
            && aStorage.Read(bAudioMuted) == BSStorageDefs::kNone
            && aStorage.Read(bMusicMuted) == BSStorageDefs::kNone
            && aStorage.Read(bLetterBoxed) == BSStorageDefs::kNone;

        m_data.SetOptions(bInterruptible, bLetterBoxed, bAudioMuted, bMusicMuted);
    }

    BSScript::IVirtualMachine* pOld = m_data.pVM;
    BSScript::IVirtualMachine* pNew = DAT_1458d3308->virtualMachine;
    if (pNew != pOld)
    {
        if (pNew)
            _InterlockedIncrement(&pNew->lRefCount);
        m_data.pVM = pNew;
        if (pOld)
        {
            if (_InterlockedDecrement(&pOld->lRefCount) == 0)
                delete pOld;
        }
    }

    return bResult;
}
}   // namespace f4m_1413bff20
