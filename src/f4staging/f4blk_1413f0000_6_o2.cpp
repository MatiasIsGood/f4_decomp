// src/f4staging/f4blk_1413f0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <utility>

// @f4 0x1413f6160
namespace f4m_1413f6160 {
extern char DAT_142da5f18;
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
Function* FUN_1413f6160(Function* object, void* first, void* second, void* callback) {
    FUN_14270da50(object, first, second, 0, 0);
    object->callback = callback;
    object->vtable = &DAT_142da5f18;
    TypeCode code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace f4m_1413f6160

// @f4 0x1413f61e0
namespace f4m_1413f61e0 {
extern char DAT_142da5fd8;
extern __declspec(thread) int DAT_146a8c9c0;

// An eight byte type descriptor: the type code and a reserved word.
union TypeDesc {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeDesc(uint32_t code) {
        raw = 0;
        value.type = code;
    }

    ~TypeDesc() { raw = 0; }
    TypeDesc& operator=(const TypeDesc& other) { raw = other.raw; return *this; }
};

struct SlotOwner {
    uint64_t field_00;
    TypeDesc type;
};

struct ScopeObject {
    void* vtable;
    uint8_t field_08[0x20];
    TypeDesc field_28;
    SlotOwner* field_30;
    uint8_t field_38[0x18];
    void* field_50;
};

struct AllocationTagScope {
    int previous;
    explicit AllocationTagScope(int tag) {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = tag;
    }
    ~AllocationTagScope() { DAT_146a8c9c0 = previous; }
};

void FUN_14270da50(ScopeObject* object, void* first, void* second, void* third, int flag);

// Constructs the object, then fills two type descriptors under a tag scope.
ScopeObject* FUN_1413f61e0(ScopeObject* object, void* first, void* second, void* extra)
{
    FUN_14270da50(object, first, second, 0, 1);
    object->vtable = &DAT_142da5fd8;
    object->field_50 = extra;
    AllocationTagScope scope(0x12);
    object->field_28 = TypeDesc(0);
    SlotOwner* owner = object->field_30;
    owner->type = TypeDesc(5);
    return object;
}
}   // namespace f4m_1413f61e0

// @f4 0x1413f6430
namespace f4m_1413f6430 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413f6430(void* apArg1, int apArg2)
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
}   // namespace f4m_1413f6430

// @f4 0x1413f6490
namespace f4m_1413f6490 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413f6490(void* apArg1, int apArg2)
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
}   // namespace f4m_1413f6490

// @f4 0x1413f64f0
namespace f4m_1413f64f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413f64f0(void* apArg1, int apArg2)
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
}   // namespace f4m_1413f64f0

// @f4 0x1413f6550
namespace f4m_1413f6550 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413f6550(void* apArg1, int apArg2)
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
}   // namespace f4m_1413f6550

// @f4 0x1413f65b0
namespace f4m_1413f65b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413f65b0(void* apArg1, int apArg2)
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
}   // namespace f4m_1413f65b0

// @f4 0x1413f6610
namespace f4m_1413f6610 {
// Destructor work, then the heap block is released when the low flag bit asks for it.
void FUN_14270dc70(void* object);
void FUN_141b0f450(void* allocator, void* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t size);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void* FUN_1413f6610(void* object, uint32_t flags)
{
    FUN_14270dc70(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1413f6610

// @f4 0x1413f6670
namespace f4m_1413f6670 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

class NativeFunctionObject
{
public:
    NativeFunctionObject* FUN_1413f6670(uint32_t flags);
};

void FUN_14270dc70(NativeFunctionObject* object);

// Deleting destructor: runs the destructor and frees the object when asked to.
NativeFunctionObject* NativeFunctionObject::FUN_1413f6670(uint32_t flags)
{
    FUN_14270dc70(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1413f6670

// @f4 0x1413f66d0
namespace f4m_1413f66d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413f66d0(void* apArg1, int apArg2)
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
}   // namespace f4m_1413f66d0

// @f4 0x1413f6730
namespace f4m_1413f6730 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413f6730(void* apArg1, int apArg2)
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
}   // namespace f4m_1413f6730

// @f4 0x1413f6b90
namespace f4m_1413f6b90 {
// An eight byte type descriptor: the type code and a reserved word.
union TypeDesc {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeDesc(uint32_t code) {
        raw = 0;
        value.type = code;
    }
};

// A script variable: type descriptor and an eight byte value.
struct Variable {
    TypeDesc type;
    uint64_t data;

    Variable() : type(0) { data = 0; }
};

struct Context {
    uint64_t field_00;
};

typedef void (*Callback)(void* target, uint32_t index, void* found, void* extra, bool flag);

extern uint32_t DAT_145a69260;
extern Variable DAT_145a69250;
extern void DAT_142bd23c0();

void* FUN_1413f6e70(Context* context, void* target);
void FUN_1426f0fb0(Variable* variable, Variable* source);
void FUN_1426f0960(Variable* variable);
void FUN_142936bcc(void (*function)());

template <class T>
inline void Swap(T& left, T& right)
{
    T temp = left;
    left = right;
    right = temp;
}

// Looks up an entry, calls the callback when found, and returns a default-valued variable through the output.
bool FUN_1413f6b90(Context* context, Callback callback, void* extra, bool flag, void* target, uint32_t index, Variable* output)
{
    bool found = true;
    void* entry = FUN_1413f6e70(context, target);
    if (entry) {
        callback(target, index, entry, extra, flag);
    } else {
        found = false;
    }
    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69260 |= 1;
        DAT_145a69250.type.raw = 0;
        DAT_145a69250.type.value.type = 0;
        DAT_145a69250.data = 0;
        FUN_142936bcc(DAT_142bd23c0);
    }
    Variable value;
    FUN_1426f0fb0(&value, &DAT_145a69250);
    Swap(value.type, output->type);
    Swap(value.data, output->data);
    FUN_1426f0960(&value);
    return found;
}
}   // namespace f4m_1413f6b90

// @f4 0x1413f6c90
namespace f4m_1413f6c90 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1412c87b0: looks up the item for a context and hands it to a callback with one extra float; then the script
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, bool extra);

Item* FUN_1413f6e70(ItemSource* source, void* context);

bool FUN_1413f6c90(ItemSource* source, ItemCallback callback, bool extra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = FUN_1413f6e70(source, context);
    if (item)
        callback(context, argument, item, extra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_1413f6c90

// @f4 0x1413f6d70
namespace f4m_1413f6d70 {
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
struct TypeInfo_1413f6d70
{
	TypeInfo_1413f6d70() {}
	explicit TypeInfo_1413f6d70(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413f6d70
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413f6d70(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_1413f6d70(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413f6d70() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413f6d70& operator=(Variable_1413f6d70&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo_1413f6d70 VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_1413f6e70(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool FUN_1413f6d70(Variable_14139e0e0& arSelf, bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable_1413f6d70& arRetValue)
{
	Actor* pSelf = FUN_1413f6e70(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413f6d70 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413f6d70

// @f4 0x1413f6e30
namespace f4m_1413f6e30 {
void FUN_1413f5310(void* apThis);

void* FUN_1413f6e30(void* apThis)
{
	FUN_1413f5310(apThis);
	return apThis;
}
}   // namespace f4m_1413f6e30

// @f4 0x1413f6e50
namespace f4m_1413f6e50 {
void FUN_1413f50e0(void* apThis);

void* FUN_1413f6e50(void* apThis)
{
	FUN_1413f50e0(apThis);
	return apThis;
}
}   // namespace f4m_1413f6e50

// @f4 0x1413f6e70
namespace f4m_1413f6e70 {
struct ScriptObjectRef_1413f6e70 {
    void* obj;
};

struct HandlePolicy_1413f6e70 {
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

extern HandlePolicy_1413f6e70* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_1413f6e70* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_1413f6e70(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x2d)
void* UnpackScriptForm_1413f6e70(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1413f6e70(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x2du, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x2du, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413f6e70

// @f4 0x1413f6f30
namespace f4m_1413f6f30 {
class TESFile {
public:
    bool FUN_1413f6f30();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_1413f6f30()
{
    return handle != 0;
}
}   // namespace f4m_1413f6f30

// @f4 0x1413f6f40
namespace f4m_1413f6f40 {
class TESFile {
public:
    bool FUN_1413f6f40();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_1413f6f40()
{
    return handle != 0;
}
}   // namespace f4m_1413f6f40

// @f4 0x1413f6f50
namespace f4m_1413f6f50 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413f6f50(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413f6f50

// @f4 0x1413f6f60
namespace f4m_1413f6f60 {
class TESFile {
public:
    bool FUN_1413f6f60();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_1413f6f60()
{
    return handle != 0;
}
}   // namespace f4m_1413f6f60

// @f4 0x1413f6f70
namespace f4m_1413f6f70 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413f6f70(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413f6f70

// @f4 0x1413f6f80
namespace f4m_1413f6f80 {
class TESFile {
public:
    bool FUN_1413f6f80();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_1413f6f80()
{
    return handle != 0;
}
}   // namespace f4m_1413f6f80

// @f4 0x1413f6f90
namespace f4m_1413f6f90 {
class TESFile {
public:
    bool FUN_1413f6f90();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_1413f6f90()
{
    return handle != 0;
}
}   // namespace f4m_1413f6f90

// @f4 0x1413f6fa0
namespace f4m_1413f6fa0 {
class TESFile {
public:
    bool FUN_1413f6fa0();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_1413f6fa0()
{
    return handle != 0;
}
}   // namespace f4m_1413f6fa0

// @f4 0x1413f6fb0
namespace f4m_1413f6fb0 {
class TESFile {
public:
    bool FUN_1413f6fb0();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_1413f6fb0()
{
    return handle != 0;
}
}   // namespace f4m_1413f6fb0

// @f4 0x1413f6fc0
namespace f4m_1413f6fc0 {
class NiObject {
public:
    bool FUN_1413f6fc0();

    void* vtable;
};

bool NiObject::FUN_1413f6fc0()
{
    return vtable != 0;
}
}   // namespace f4m_1413f6fc0

// @f4 0x1413f6fd0
namespace f4m_1413f6fd0 {
class TESNPC;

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
bool FUN_1413f6790(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESNPC, int>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413f6790(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESNPC, int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413f6fd0
