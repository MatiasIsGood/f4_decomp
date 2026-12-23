// src/f4staging/f4blk_141430000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>

// @f4 0x1414387d0
namespace f4m_1414387d0 {
// The object the native function is bound to.
struct Self_1414387d0;
// The native function's one argument; only passed on by reference here.
struct Param_1414387d0;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_1414387d0;
struct VirtualMachine_1414387d0;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void FUN_1426f0960(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_1414387d0
{
	TypeInfo_1414387d0() {}
	explicit TypeInfo_1414387d0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1414387d0
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1414387d0(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_1414387d0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1414387d0() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1414387d0& operator=(Variable_1414387d0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1414387d0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_14139fdd0(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool FUN_1414387d0(Variable_1414387d0& arSelf,
	bool (*apStub)(IVirtualMachine_1414387d0*, unsigned int, Self_1414387d0*, const Param_1414387d0&), const Param_1414387d0& p1,
	VirtualMachine_1414387d0* apVM, unsigned int auiStackID, Variable_1414387d0& arRetValue)
{
	Self_1414387d0* pSelf = reinterpret_cast<Self_1414387d0*>(FUN_14139fdd0(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1414387d0 kResult(apStub(reinterpret_cast<IVirtualMachine_1414387d0*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1414387d0

// @f4 0x141438c20
namespace f4m_141438c20 {
// The object the native function is bound to.
struct Self_141438c20;
// The native function's one argument; only passed on by reference here.
struct Param_141438c20;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_141438c20;
struct VirtualMachine_141438c20;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void FUN_1426f0960(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_141438c20
{
	TypeInfo_141438c20() {}
	explicit TypeInfo_141438c20(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_141438c20
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_141438c20(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_141438c20(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_141438c20() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_141438c20& operator=(Variable_141438c20&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_141438c20 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_14139fdd0(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool FUN_141438c20(Variable_141438c20& arSelf,
	bool (*apStub)(IVirtualMachine_141438c20*, unsigned int, Self_141438c20*, const Param_141438c20&), const Param_141438c20& p1,
	VirtualMachine_141438c20* apVM, unsigned int auiStackID, Variable_141438c20& arRetValue)
{
	Self_141438c20* pSelf = reinterpret_cast<Self_141438c20*>(FUN_14139fdd0(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_141438c20 kResult(apStub(reinterpret_cast<IVirtualMachine_141438c20*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_141438c20
