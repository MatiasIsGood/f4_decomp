// src/f4staging/f4blk_1413c0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "MemoryManager.h"
#include <intrin.h>
#include <utility>

// @f4 0x1413cb050
namespace f4m_1413cb050 {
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
    void Swap(PapyrusVariable& other)
    {
        uint64_t swapped = rawType;
        rawType = other.rawType;
        other.rawType = swapped;
        swapped = value;
        value = other.value;
        other.value = swapped;
    }
};

extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

// The variable a native function returns: destroyed when the call's temporary ends.  src: reasoned
struct ReturnedVariable : PapyrusVariable
{
    ~ReturnedVariable() { FUN_1426f0960(this); }
};

// Copies a value into the result slot (swap with a fresh copy; the old result is destroyed).  src: reasoned
__forceinline void PackVariable(PapyrusVariable* result, const PapyrusVariable& value)
{
    PapyrusVariable copy;
    FUN_1426f0fb0(&copy, &value);
    PapyrusVariable packed;
    FUN_1426f0fb0(&packed, &copy);
    FUN_1426f0960(&copy);
    uint64_t swapped = result->rawType;
    result->rawType = packed.rawType;
    packed.rawType = swapped;
    swapped = packed.value;
    packed.value = result->value;
    result->value = swapped;
    FUN_1426f0960(&packed);
}

typedef ReturnedVariable (*NativeFunction1413cb050)(void* vm, uint32_t stackID, void* base);

// src: reasoned name (calls the static native function pointer with no base object and moves the variable it returns into the result)
bool CallNativeFunction_1413cb050(void* stack, NativeFunction1413cb050 function, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    PackVariable(result, function(vm, stackID, 0));
    return true;
}
}   // namespace f4m_1413cb050

// @f4 0x1413cb1a0
namespace f4m_1413cb1a0 {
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
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413cb1a0)(void* vm, uint32_t stackID, void* base, void* first, uint32_t second);

// src: reasoned name (calls the static native function pointer with no base object and 2 arguments, then resets the result to none)
bool CallNativeFunction_1413cb1a0(void* stack, NativeFunction1413cb1a0 function, void* first, uint32_t second, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first, second);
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
    return true;
}
}   // namespace f4m_1413cb1a0

// @f4 0x1413cb250
namespace f4m_1413cb250 {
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
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413cb250)(void* vm, uint32_t stackID, void* base, void* first, float second);

// src: reasoned name (calls the static native function pointer with no base object and 2 arguments, then resets the result to none)
bool CallNativeFunction_1413cb250(void* stack, NativeFunction1413cb250 function, void* first, float second, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first, second);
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
    return true;
}
}   // namespace f4m_1413cb250

// @f4 0x1413cb300
namespace f4m_1413cb300 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1413cb300: calls a callback that takes no item, with two extra values; then the script result is reset to a copy
// of the empty value (a static built on first use). Always returns true.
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, void* secondExtra);

bool FUN_1413cb300(ItemSource*, ItemCallback callback, void* extra, void* secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    callback(context, argument, 0, extra, secondExtra);
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return true;
}
}   // namespace f4m_1413cb300

// @f4 0x1413cb3b0
namespace f4m_1413cb3b0 {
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
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413cb3b0)(void* vm, uint32_t stackID, void* base, uint32_t first);

// src: reasoned name (calls the static native function pointer with no base object and one argument, then resets the result to none)
bool CallNativeFunction_1413cb3b0(void* stack, NativeFunction1413cb3b0 function, uint32_t first, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first);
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
    return true;
}
}   // namespace f4m_1413cb3b0

// @f4 0x1413cb460
namespace f4m_1413cb460 {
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
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413cb460)(void* vm, uint32_t stackID, void* base, uint32_t first);

// src: reasoned name (calls the static native function pointer with no base object and one argument, then resets the result to none)
bool CallNativeFunction_1413cb460(void* stack, NativeFunction1413cb460 function, uint32_t first, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first);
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
    return true;
}
}   // namespace f4m_1413cb460

// @f4 0x1413cb510
namespace f4m_1413cb510 {
// BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, unsigned int, bool>::StubHandler<
//     void, unsigned int, bool, 1, ...>::CallStub  // src: PDB 1.10.155
//
// The call stub of a static script function that takes an unsigned int and a bool and returns void.
// It runs the marshalled native function and returns "none" as the script result.

namespace BSScript
{
	class Variable;
}

// BSScript::Variable::Cleanup  // src: PDB 1.10.155
void FUN_1426f0960(BSScript::Variable* a_var);
// BSScript::Variable::Assign  // src: PDB 1.10.155
void FUN_1426f0fb0(BSScript::Variable* a_lhs, const BSScript::Variable* a_rhs);
// atexit  // src: PDB 1.10.155
int FUN_142936bcc(void (*a_destructor)());
// dynamic atexit destructor of the shared none value  // src: PDB 1.10.155
void FUN_142bd23c0();

namespace BSScript
{
	class IComplexType;
	class IVirtualMachine;

	// A script value's type tag: a built-in type or a complex type pointer.  // src: PDB 1.10.155
	class TypeInfo
	{
	public:
		enum RawType : unsigned int
		{
			kNone = 0
		};

		union UData
		{
			RawType eRawType;
			IComplexType* pComplexTypeInfo;
		};

		UData uData;  // 00
	};

	// One script value: its type tag and a 64-bit payload.  // src: PDB 1.10.155
	class Variable
	{
	public:
		TypeInfo VarType;           // 00
		unsigned __int64 uiValue;   // 08
	};
}

extern BSScript::Variable DAT_145a69250;   // the shared "none" value
extern unsigned DAT_145a69260;             // its initialization guard

// The native function as the virtual machine calls it.
typedef void (*StubFunction)(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void* apContext,
	unsigned int uiArg, bool bArg);

char FUN_1413cb510(void* pFormal, StubFunction apStub, unsigned int p1, bool p2, BSScript::IVirtualMachine* apVM,
	unsigned int auiStackID, BSScript::Variable* arRetValue)
{
	apStub(apVM, auiStackID, nullptr, p1, p2);

	// The shared none value is built on first use.
	if ((DAT_145a69260 & 1) == 0)
	{
		DAT_145a69260 |= 1;
		DAT_145a69250.VarType.uData.pComplexTypeInfo = nullptr;
		DAT_145a69250.VarType.uData.eRawType = BSScript::TypeInfo::kNone;
		DAT_145a69250.uiValue = 0;
		FUN_142936bcc(FUN_142bd23c0);
	}

	// Clear the caller's result slot and hand the none value to it.
	BSScript::Variable result;
	result.VarType.uData.pComplexTypeInfo = nullptr;
	result.VarType.uData.eRawType = BSScript::TypeInfo::kNone;
	result.uiValue = 0;
	FUN_1426f0fb0(&result, &DAT_145a69250);

	BSScript::TypeInfo savedType = result.VarType;
	result.VarType = arRetValue->VarType;
	arRetValue->VarType = savedType;
	unsigned __int64 savedValue = result.uiValue;
	result.uiValue = arRetValue->uiValue;
	arRetValue->uiValue = savedValue;

	FUN_1426f0960(&result);
	return true;
}
}   // namespace f4m_1413cb510

// @f4 0x1413cb5c0
namespace f4m_1413cb5c0 {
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
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413cb5c0)(void* vm, uint32_t stackID, void* base, float first);

// src: reasoned name (calls the static native function pointer with no base object and one argument, then resets the result to none)
bool CallNativeFunction_1413cb5c0(void* stack, NativeFunction1413cb5c0 function, float first, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first);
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
    return true;
}
}   // namespace f4m_1413cb5c0

// @f4 0x1413cb670
namespace f4m_1413cb670 {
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
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413cb670)(void* vm, uint32_t stackID, void* base, float first, float second, float third);

// src: reasoned name (calls the static native function pointer with no base object and 3 arguments, then resets the result to none)
bool CallNativeFunction_1413cb670(void* stack, NativeFunction1413cb670 function, float first, float second, float third, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first, second, third);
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
    return true;
}
}   // namespace f4m_1413cb670

// @f4 0x1413cb730
namespace f4m_1413cb730 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1413cb730: calls a callback that takes no item, with one extra value; then the script result is reset to a
// copy of the empty value (a static built on first use). Always returns true.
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra);

bool FUN_1413cb730(ItemSource*, ItemCallback callback, void* extra, void* context, uint32_t argument,
                   Variable* result)
{
    callback(context, argument, 0, extra);
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return true;
}
}   // namespace f4m_1413cb730

// @f4 0x1413cb7e0
namespace f4m_1413cb7e0 {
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
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413cb7e0)(void* vm, uint32_t stackID, void* base, void* first, uint32_t second);

// src: reasoned name (calls the static native function pointer with no base object and 2 arguments, then resets the result to none)
bool CallNativeFunction_1413cb7e0(void* stack, NativeFunction1413cb7e0 function, void* first, uint32_t second, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first, second);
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
    return true;
}
}   // namespace f4m_1413cb7e0

// @f4 0x1413cb890
namespace f4m_1413cb890 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1413cb890: calls a callback that takes no item, with two extra values; then the script result is reset to a copy
// of the empty value (a static built on first use). Always returns true.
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, void* secondExtra);

bool FUN_1413cb890(ItemSource*, ItemCallback callback, void* extra, void* secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    callback(context, argument, 0, extra, secondExtra);
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return true;
}
}   // namespace f4m_1413cb890

// @f4 0x1413cb940
namespace f4m_1413cb940 {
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
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413cb940)(void* vm, uint32_t stackID, void* base, void* first, uint32_t second, void* third, void* fourth, void* fifth);

// src: reasoned name (calls the static native function pointer with no base object and 5 arguments, then resets the result to none)
bool CallNativeFunction_1413cb940(void* stack, NativeFunction1413cb940 function, void* first, uint32_t second, void* third, void* fourth, void* fifth, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first, second, third, fourth, fifth);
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
    return true;
}
}   // namespace f4m_1413cb940

// @f4 0x1413cba20
namespace f4m_1413cba20 {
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
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413cba20)(void* vm, uint32_t stackID, void* base, void* first, float second, float third);

// src: reasoned name (calls the static native function pointer with no base object and 3 arguments, then resets the result to none)
bool CallNativeFunction_1413cba20(void* stack, NativeFunction1413cba20 function, void* first, float second, float third, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first, second, third);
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
    return true;
}
}   // namespace f4m_1413cba20

// @f4 0x1413cbae0
namespace f4m_1413cbae0 {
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
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413cbae0)(void* vm, uint32_t stackID, void* base, bool first, bool second);

// src: reasoned name (calls the static native function pointer with no base object and 2 arguments, then resets the result to none)
bool CallNativeFunction_1413cbae0(void* stack, NativeFunction1413cbae0 function, bool first, bool second, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first, second);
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
    return true;
}
}   // namespace f4m_1413cbae0

// @f4 0x1413cbb90
namespace f4m_1413cbb90 {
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
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413cbb90)(void* vm, uint32_t stackID, void* base, bool first, bool second, float third, float fourth, bool fifth);

// src: reasoned name (calls the static native function pointer with no base object and 5 arguments, then resets the result to none)
bool CallNativeFunction_1413cbb90(void* stack, NativeFunction1413cbb90 function, bool first, bool second, float third, float fourth, bool fifth, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first, second, third, fourth, fifth);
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
    return true;
}
}   // namespace f4m_1413cbb90

// @f4 0x1413cbc80
namespace f4m_1413cbc80 {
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
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413cbc80)(void* vm, uint32_t stackID, void* base, bool first, bool second, bool third);

// src: reasoned name (calls the static native function pointer with no base object and 3 arguments, then resets the result to none)
bool CallNativeFunction_1413cbc80(void* stack, NativeFunction1413cbc80 function, bool first, bool second, bool third, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first, second, third);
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
    return true;
}
}   // namespace f4m_1413cbc80

// @f4 0x1413cbd40
namespace f4m_1413cbd40 {
extern "C" {
    uint32_t FUN_1404de1a0(const void* var);
    void FUN_1426f0960(void* var);
}

struct TypeInfo_1413cbd40 {
    uint64_t raw;
    TypeInfo_1413cbd40(uint32_t t = 0) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = t; }
};

struct Variable_1413cbd40 {
    TypeInfo_1413cbd40 type;
    uint64_t value;

    Variable_1413cbd40(TypeInfo_1413cbd40 t) : type(t), value(0) {}
    ~Variable_1413cbd40() { FUN_1426f0960(this); }

    void Swap(Variable_1413cbd40& other) {
        TypeInfo_1413cbd40 t = type;
        uint64_t v = value;
        type = other.type;
        other.type = t;
        value = other.value;
        other.value = v;
    }
};

// Invokes a native static script function and packs its return value into outResult.
// src: PC_PDB_2019 0x1413cbd40
bool CallStub_1413cbd40(
    Variable_1413cbd40& self,
    bool (*fn)(void*, uint32_t, void*),
    void* vm,
    uint32_t stackId,
    Variable_1413cbd40& outResult)
{
    (void)self;
    bool ret = fn(vm, stackId, nullptr);
    Variable_1413cbd40 temp(TypeInfo_1413cbd40(5));
    if (FUN_1404de1a0(&temp) == 5) {
        temp.value = ret ? 1ull : 0ull;
    }
    temp.Swap(outResult);
    return true;
}
}   // namespace f4m_1413cbd40

// @f4 0x1413cbeb0
namespace f4m_1413cbeb0 {
// A value's type: a small type code, or a pointer to a complex type.
union TypeInfo_1413cbeb0
{
    TypeInfo_1413cbeb0() {}
    TypeInfo_1413cbeb0(uint32_t code)
    {
        raw = 0;
        this->code = code;
    }

    uint32_t code;
    uint64_t raw;
};

struct Variable_1413cbeb0
{
    uint32_t FUN_1404de1a0() const; // the type code

    void SetBool(bool flag)
    {
        if (FUN_1404de1a0() == 5)
        {
            value = flag;
        }
    }
    void FUN_1426f0960();           // destructor

    TypeInfo_1413cbeb0 type;  // 0x00
    uint64_t           value; // 0x08
};

template <class T>
inline void Swap_1413cbeb0(T& left, T& right)
{
    T temp = left;
    left = right;
    right = temp;
}

typedef uint8_t (*Getter_1413cbeb0)(void* object, uint32_t index, void* unk, float argument);

struct Owner_1413cbeb0
{
    bool FUN_1413cbeb0(Getter_1413cbeb0 getter, float argument, void* object, uint32_t index, Variable_1413cbeb0* result);
};

// Calls the getter and returns its answer as a boolean script variable.
bool Owner_1413cbeb0::FUN_1413cbeb0(Getter_1413cbeb0 getter, float argument, void* object, uint32_t index, Variable_1413cbeb0* result)
{
    uint8_t answer = getter(object, index, NULL, argument);
    Variable_1413cbeb0 variable;
    variable.type = TypeInfo_1413cbeb0(5);
    variable.value = 0;
    variable.SetBool(answer != 0);
    Swap_1413cbeb0(variable.type, result->type);
    Swap_1413cbeb0(variable.value, result->value);
    variable.FUN_1426f0960();
    return true;
}
}   // namespace f4m_1413cbeb0

// @f4 0x1413cbf50
namespace f4m_1413cbf50 {
// src: PC_PDB_2019 0x141b41ca0
class BSFixedString
{
public:
    BSFixedString() throw();  // Q14: The movie name is default-constructed without an exception cleanup.
    ~BSFixedString();

private:
    const char* data;  // src: reasoned from the interned string handle
};

// src: PC_PDB_2019 0x1413cbf50
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* ptr)
    {
        if (ptr)
            ptr->IncRefCount();
    }

    template <class T>
    static void Release(T* ptr)
    {
        if (ptr && ptr->DecRefCount() == 0)
            delete ptr;
    }
};

// src: PC_PDB_2019 0x1413cbf50
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* ptr) : pPtr(ptr)
    {
        RefCountPolicy::Acquire(pPtr);
    }

    ~BSTSmartPointer()
    {
        RefCountPolicy::Release(pPtr);
    }

    BSTSmartPointer& operator=(T* ptr)
    {
        BSTSmartPointer replacement(ptr);
        if (pPtr != replacement.pPtr)
            std::swap(pPtr, replacement.pPtr);
        return *this;
    }

private:
    T* pPtr;
};

// src: RTTI
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : refCount(0) {}

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    long DecRefCount() { return _InterlockedDecrement(&refCount); }

private:
    long refCount;  // src: reasoned from intrusive ownership
};

namespace BSScript
{
class IVirtualMachine;  // src: PC_PDB_2019 script binding parameters
}

namespace GameScript
{
// src: RTTI
class DelayFunctor : public BSIntrusiveRefCounted
{
public:
    DelayFunctor() : stackID(0) {}
    virtual ~DelayFunctor();

private:
    unsigned int stackID;  // src: reasoned from the stored script state
};

namespace
{
// src: reasoned from the movie name and playback options
struct BinkPlaybackRequest
{
    BinkPlaybackRequest() : stackID(0) {}

    BSFixedString movieName;
    unsigned int stackID;
    bool interruptible;
    bool muteAudio;
    bool muteMusic;
    bool letterbox;
    bool suspendOverlays;
};

// src: RTTI
class PlayBinkFunctor : public DelayFunctor
{
public:
    PlayBinkFunctor() : virtualMachine(0) {}
    virtual ~PlayBinkFunctor();

    void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    void operator delete(void* ptr)
    {
        MemoryManager::Instance().Deallocate(ptr, false);
    }

private:
    BinkPlaybackRequest playback;             // src: reasoned from the script binding arguments
    BSScript::IVirtualMachine* virtualMachine;  // src: reasoned from the latent script call
};
}

// src: RTTI
class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const = 0;
};

// src: RTTI
template <class T, int TypeID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const;
};

// src: PC_PDB_2019 0x1413cbf50
template <>
void ConcreteDelayFunctorFactory<PlayBinkFunctor, 25>::Create(
    BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const
{
    apNewObj = new PlayBinkFunctor;
}
}
}   // namespace f4m_1413cbf50
