// src/f4staging/f4blk_141390000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>
#include <intrin.h>
#include <new>

// @f4 0x14139e020
namespace f4m_14139e020 {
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
struct TypeInfo_14139e020
{
	TypeInfo_14139e020() {}
	explicit TypeInfo_14139e020(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139e020
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14139e020(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_14139e020(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14139e020() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139e020& operator=(Variable_14139e020&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo_14139e020 VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_14139f290(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool FUN_14139e020(Variable_14139e0e0& arSelf, bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable_14139e020& arRetValue)
{
	Actor* pSelf = FUN_14139f290(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139e020 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_14139e020

// @f4 0x14139e0e0
namespace f4m_14139e0e0 {
// src: RTTI
class Actor;

// A pooled string handle; only passed on by reference here.
struct Object_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void FUN_1426f0960(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e0e0;

namespace BSScript
{
	namespace Internal
	{
		class VirtualMachine;
	}
}

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14139e0e0
{
	TypeInfo_14139e0e0() {}
	explicit TypeInfo_14139e0e0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139e0e0
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14139e0e0(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_14139e0e0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14139e0e0() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139e0e0& operator=(Variable_14139e0e0&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo_14139e0e0 VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_14139f290(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

namespace BSScript
{
	// src: PC_PDB_2019 0x14139e0e0
	template <class SelfType, class ReturnType, class Param1Type>
	class NativeFunction1
	{
	public:
		struct DummyStruct;

		// src: PC_PDB_2019 0x14139e0e0
		template <class StubReturnType, class StubParam1Type, int Unused, class Dummy>
		class StubHandler
		{
		public:
			static bool CallStub(Variable_14139e0e0& arSelf,
				StubReturnType (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, SelfType*, StubParam1Type),
				StubParam1Type p1, Internal::VirtualMachine* apVM, unsigned int auiStackID,
				Variable_14139e0e0& arRetValue);
		};
	};

	// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
	// result in arRetValue. Returns false when the object cannot be resolved.
	// src: PC_PDB_2019 0x14139e0e0
	template <>
	template <>
	bool NativeFunction1<Actor, bool, const Object_14139e0e0&>::StubHandler<bool, const Object_14139e0e0&, 0,
		NativeFunction1<Actor, bool, const Object_14139e0e0&>::DummyStruct>::CallStub(Variable_14139e0e0& arSelf,
		bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*, const Object_14139e0e0&), const Object_14139e0e0& p1,
		Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable_14139e0e0& arRetValue)
	{
		Actor* pSelf = FUN_14139f290(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
		bool bSuccess = false;
		if (pSelf) {
			bSuccess = true;
			Variable_14139e0e0 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf, p1));
			arRetValue = std::move(kResult);
		}
		return bSuccess;
	}
}
}   // namespace f4m_14139e0e0

// @f4 0x14139e1b0
namespace f4m_14139e1b0 {
// The object the native function is bound to.
struct Self_14139e1b0;
// The native function's one argument; only passed on by reference here.
struct Param_14139e1b0;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e1b0;
struct VirtualMachine_14139e1b0;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void FUN_1426f0960(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14139e1b0
{
	TypeInfo_14139e1b0() {}
	explicit TypeInfo_14139e1b0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139e1b0
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14139e1b0(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_14139e1b0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14139e1b0() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139e1b0& operator=(Variable_14139e1b0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139e1b0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_14139f290(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool FUN_14139e1b0(Variable_14139e1b0& arSelf,
	bool (*apStub)(IVirtualMachine_14139e1b0*, unsigned int, Self_14139e1b0*, const Param_14139e1b0&), const Param_14139e1b0& p1,
	VirtualMachine_14139e1b0* apVM, unsigned int auiStackID, Variable_14139e1b0& arRetValue)
{
	Self_14139e1b0* pSelf = reinterpret_cast<Self_14139e1b0*>(FUN_14139f290(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139e1b0 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e1b0*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_14139e1b0

// @f4 0x14139e280
namespace f4m_14139e280 {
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

// The virtual machine as the stub handlers receive it; only passed on here.
struct VirtualMachine_14139e280;

// The native function's two arguments; only passed on here.
struct Param1_14139e280;
struct Param2_14139e280;

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14139e280
{
	TypeInfo_14139e280() {}
	explicit TypeInfo_14139e280(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139e280
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14139e280(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_14139e280(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14139e280() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139e280& operator=(Variable_14139e280&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139e280 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_14139f290(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a two-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it with the two arguments and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool FUN_14139e280(Variable_14139e0e0& arSelf,
	bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*, Param1_14139e280*, Param2_14139e280*),
	Param1_14139e280* p1, Param2_14139e280* p2,
	VirtualMachine_14139e280* apVM, unsigned int auiStackID, Variable_14139e280& arRetValue)
{
	Actor* pSelf = FUN_14139f290(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139e280 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf, p1, p2));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_14139e280

// @f4 0x14139e350
namespace f4m_14139e350 {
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

// The virtual machine as the stub handlers receive it; only passed on here.
struct VirtualMachine_14139e350;

// The native function's two arguments; only passed on here.
struct Param1_14139e350;
struct Param2_14139e350;

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14139e350
{
	TypeInfo_14139e350() {}
	explicit TypeInfo_14139e350(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139e350
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14139e350(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_14139e350(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14139e350() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139e350& operator=(Variable_14139e350&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139e350 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_14139f290(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a two-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it with the two arguments and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool FUN_14139e350(Variable_14139e0e0& arSelf,
	bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*, Param1_14139e350*, Param2_14139e350*),
	Param1_14139e350* p1, Param2_14139e350* p2,
	VirtualMachine_14139e350* apVM, unsigned int auiStackID, Variable_14139e350& arRetValue)
{
	Actor* pSelf = FUN_14139f290(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139e350 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf, p1, p2));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_14139e350

// @f4 0x14139e420
namespace f4m_14139e420 {
// The object the native function is bound to.
struct Self_14139e420;
// The native function's one argument; only passed on by reference here.
struct Param_14139e420;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e420;
struct VirtualMachine_14139e420;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void FUN_1426f0960(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14139e420
{
	TypeInfo_14139e420() {}
	explicit TypeInfo_14139e420(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139e420
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14139e420(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_14139e420(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14139e420() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139e420& operator=(Variable_14139e420&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139e420 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_14139f290(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool FUN_14139e420(Variable_14139e420& arSelf,
	bool (*apStub)(IVirtualMachine_14139e420*, unsigned int, Self_14139e420*, const Param_14139e420&), const Param_14139e420& p1,
	VirtualMachine_14139e420* apVM, unsigned int auiStackID, Variable_14139e420& arRetValue)
{
	Self_14139e420* pSelf = reinterpret_cast<Self_14139e420*>(FUN_14139f290(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139e420 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e420*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_14139e420

// @f4 0x14139e4f0
namespace f4m_14139e4f0 {
// The object the native function is bound to.
struct Self_14139e4f0;
// The native function's one argument; only passed on by reference here.
struct Param_14139e4f0;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e4f0;
struct VirtualMachine_14139e4f0;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void FUN_1426f0960(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14139e4f0
{
	TypeInfo_14139e4f0() {}
	explicit TypeInfo_14139e4f0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139e4f0
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14139e4f0(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_14139e4f0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14139e4f0() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139e4f0& operator=(Variable_14139e4f0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139e4f0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_14139f290(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool FUN_14139e4f0(Variable_14139e4f0& arSelf,
	bool (*apStub)(IVirtualMachine_14139e4f0*, unsigned int, Self_14139e4f0*, const Param_14139e4f0&), const Param_14139e4f0& p1,
	VirtualMachine_14139e4f0* apVM, unsigned int auiStackID, Variable_14139e4f0& arRetValue)
{
	Self_14139e4f0* pSelf = reinterpret_cast<Self_14139e4f0*>(FUN_14139f290(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139e4f0 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e4f0*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_14139e4f0

// @f4 0x14139e5c0
namespace f4m_14139e5c0 {
// The object the native function is bound to.
struct Self_14139e5c0;
// The native function's one argument; only passed on by reference here.
struct Param_14139e5c0;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e5c0;
struct VirtualMachine_14139e5c0;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void FUN_1426f0960(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14139e5c0
{
	TypeInfo_14139e5c0() {}
	explicit TypeInfo_14139e5c0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139e5c0
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14139e5c0(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_14139e5c0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14139e5c0() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139e5c0& operator=(Variable_14139e5c0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139e5c0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_14139f290(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool FUN_14139e5c0(Variable_14139e5c0& arSelf,
	bool (*apStub)(IVirtualMachine_14139e5c0*, unsigned int, Self_14139e5c0*, const Param_14139e5c0&), const Param_14139e5c0& p1,
	VirtualMachine_14139e5c0* apVM, unsigned int auiStackID, Variable_14139e5c0& arRetValue)
{
	Self_14139e5c0* pSelf = reinterpret_cast<Self_14139e5c0*>(FUN_14139f290(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139e5c0 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e5c0*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_14139e5c0

// @f4 0x14139e690
namespace f4m_14139e690 {
// The object the native function is bound to.
struct Self_14139e690;
// The native function's one argument; only passed on by reference here.
struct Param_14139e690;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e690;
struct VirtualMachine_14139e690;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void FUN_1426f0960(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14139e690
{
	TypeInfo_14139e690() {}
	explicit TypeInfo_14139e690(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139e690
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14139e690(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_14139e690(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14139e690() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139e690& operator=(Variable_14139e690&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139e690 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_14139f290(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool FUN_14139e690(Variable_14139e690& arSelf,
	bool (*apStub)(IVirtualMachine_14139e690*, unsigned int, Self_14139e690*, const Param_14139e690&), const Param_14139e690& p1,
	VirtualMachine_14139e690* apVM, unsigned int auiStackID, Variable_14139e690& arRetValue)
{
	Self_14139e690* pSelf = reinterpret_cast<Self_14139e690*>(FUN_14139f290(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139e690 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e690*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_14139e690

// @f4 0x14139e840
namespace f4m_14139e840 {
// The object the native function is bound to.
struct Self_14139e840;
// The native function's one argument; only passed on by reference here.
struct Param_14139e840;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e840;
struct VirtualMachine_14139e840;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void FUN_1426f0960(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14139e840
{
	TypeInfo_14139e840() {}
	explicit TypeInfo_14139e840(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139e840
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14139e840(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_14139e840(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14139e840() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139e840& operator=(Variable_14139e840&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139e840 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_14139f290(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool FUN_14139e840(Variable_14139e840& arSelf,
	bool (*apStub)(IVirtualMachine_14139e840*, unsigned int, Self_14139e840*, const Param_14139e840&), const Param_14139e840& p1,
	VirtualMachine_14139e840* apVM, unsigned int auiStackID, Variable_14139e840& arRetValue)
{
	Self_14139e840* pSelf = reinterpret_cast<Self_14139e840*>(FUN_14139f290(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139e840 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e840*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_14139e840

// @f4 0x14139e910
namespace f4m_14139e910 {
// The object the native function is bound to.
struct Self_14139e910;
// The native function's one argument; only passed on by reference here.
struct Param_14139e910;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e910;
struct VirtualMachine_14139e910;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void FUN_1426f0960(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14139e910
{
	TypeInfo_14139e910() {}
	explicit TypeInfo_14139e910(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139e910
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14139e910(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_14139e910(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14139e910() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139e910& operator=(Variable_14139e910&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139e910 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_14139f290(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool FUN_14139e910(Variable_14139e910& arSelf,
	bool (*apStub)(IVirtualMachine_14139e910*, unsigned int, Self_14139e910*, const Param_14139e910&), const Param_14139e910& p1,
	VirtualMachine_14139e910* apVM, unsigned int auiStackID, Variable_14139e910& arRetValue)
{
	Self_14139e910* pSelf = reinterpret_cast<Self_14139e910*>(FUN_14139f290(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139e910 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e910*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_14139e910

// @f4 0x14139e9e0
namespace f4m_14139e9e0 {
// The object the native function is bound to.
struct Self_14139e9e0;
// The native function's one argument; only passed on by reference here.
struct Param_14139e9e0;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e9e0;
struct VirtualMachine_14139e9e0;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void FUN_1426f0960(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14139e9e0
{
	TypeInfo_14139e9e0() {}
	explicit TypeInfo_14139e9e0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139e9e0
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14139e9e0(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_14139e9e0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14139e9e0() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139e9e0& operator=(Variable_14139e9e0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139e9e0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_14139f290(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool FUN_14139e9e0(Variable_14139e9e0& arSelf,
	bool (*apStub)(IVirtualMachine_14139e9e0*, unsigned int, Self_14139e9e0*, const Param_14139e9e0&), const Param_14139e9e0& p1,
	VirtualMachine_14139e9e0* apVM, unsigned int auiStackID, Variable_14139e9e0& arRetValue)
{
	Self_14139e9e0* pSelf = reinterpret_cast<Self_14139e9e0*>(FUN_14139f290(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139e9e0 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e9e0*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_14139e9e0

// @f4 0x14139eab0
namespace f4m_14139eab0 {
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

// The virtual machine as the stub handlers receive it; only passed on here.
struct VirtualMachine_14139eab0;

// The native function's two arguments; only passed on here.
struct Param1_14139eab0;
struct Param2_14139eab0;

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14139eab0
{
	TypeInfo_14139eab0() {}
	explicit TypeInfo_14139eab0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139eab0
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14139eab0(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_14139eab0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14139eab0() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139eab0& operator=(Variable_14139eab0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139eab0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_14139f290(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a two-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it with the two arguments and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool FUN_14139eab0(Variable_14139e0e0& arSelf,
	bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*, Param1_14139eab0*, Param2_14139eab0*),
	Param1_14139eab0* p1, Param2_14139eab0* p2,
	VirtualMachine_14139eab0* apVM, unsigned int auiStackID, Variable_14139eab0& arRetValue)
{
	Actor* pSelf = FUN_14139f290(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139eab0 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf, p1, p2));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_14139eab0

// @f4 0x14139eb80
namespace f4m_14139eb80 {
// The object the native function is bound to.
struct Self_14139eb80;
// The native function's one argument; only passed on by reference here.
struct Param_14139eb80;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14139eb80;
struct VirtualMachine_14139eb80;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void FUN_1426f0960(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14139eb80
{
	TypeInfo_14139eb80() {}
	explicit TypeInfo_14139eb80(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14139eb80
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14139eb80(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_14139eb80(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14139eb80() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14139eb80& operator=(Variable_14139eb80&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14139eb80 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_14139f290(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool FUN_14139eb80(Variable_14139eb80& arSelf,
	bool (*apStub)(IVirtualMachine_14139eb80*, unsigned int, Self_14139eb80*, const Param_14139eb80&), const Param_14139eb80& p1,
	VirtualMachine_14139eb80* apVM, unsigned int auiStackID, Variable_14139eb80& arRetValue)
{
	Self_14139eb80* pSelf = reinterpret_cast<Self_14139eb80*>(FUN_14139f290(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14139eb80 kResult(apStub(reinterpret_cast<IVirtualMachine_14139eb80*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_14139eb80

// @f4 0x14139ee00
namespace f4m_14139ee00 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14139ee00(bool enable);
};

void NiCamera::FUN_14139ee00(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14139ee00

// @f4 0x14139ee30
namespace f4m_14139ee30 {
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern const void* const DAT_142d93b88[];

extern void FUN_141b0f450(char* buffer, uint32_t* initFence);
extern void* FUN_141b0efd0(char* buffer, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <typename T, typename RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;

    BSTSmartPointer(T* apObj)
        : pPtr(apObj)
    {
        if (pPtr != 0)
        {
            pPtr->IncRef();
        }
    }

    ~BSTSmartPointer()
    {
        if (pPtr != 0)
        {
            pPtr->DecRef();
        }
    }

    void Swap(BSTSmartPointer& other)
    {
        if (pPtr != other.pPtr)
        {
            T* pTemp = pPtr;
            pPtr = other.pPtr;
            other.pPtr = pTemp;
        }
    }

    BSTSmartPointer& operator=(T* apObj)
    {
        BSTSmartPointer tmp(apObj);
        Swap(tmp);
        return *this;
    }
};

namespace GameScript
{

struct FunctorMemberPtr
{
    void* pObject;

    FunctorMemberPtr()
        : pObject(0)
    {
    }
};

class ActorHandle
{
public:
    uint32_t uiHandle;

    ActorHandle()
        : uiHandle(0)
    {
    }
};

class DelayFunctor
{
public:
    const void* const* vtable;
    long iRefCount;
    uint32_t uiPad0C;

    DelayFunctor()
        : iRefCount(0)
        , uiPad0C(0)
    {
        vtable = DAT_142d93b88;
    }

    void IncRef()
    {
        _InterlockedIncrement(&iRefCount);
    }

    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
        {
            typedef void (*DtorFn)(DelayFunctor*, uint32_t);
            reinterpret_cast<DtorFn>(vtable[0])(this, 1);
        }
    }
};

namespace
{

class AttachAshPileFunctor : public DelayFunctor
{
public:
    ActorHandle hActor;
    FunctorMemberPtr pAshPileBase;
    FunctorMemberPtr pAshPileRef;

    AttachAshPileFunctor()
        : DelayFunctor()
    {
    }

    static void* operator new(size_t size)
    {
        return AllocateMemory(size);
    }
};

}

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const = 0;
};

template <typename TFunctor, int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const;
};

// src: PC_PDB_2019 0x14139ee30
template <>
void ConcreteDelayFunctorFactory<AttachAshPileFunctor, 13>::Create(
    BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const
{
    apNewObj = new AttachAshPileFunctor();
}

}
}   // namespace f4m_14139ee30

// @f4 0x14139eed0
namespace f4m_14139eed0 {
struct MemoryManager;
struct ClearDestructionFunctor;

struct FunctorDispatch
{
    void (*destroy)(ClearDestructionFunctor* functor, uint32_t flags);
};

extern const FunctorDispatch DAT_142d944c8;

struct FunctorReferenceState
{
    long count;
    uint32_t queueFlags;

    FunctorReferenceState() : count(0), queueFlags(0) {}
};

struct ClearDestructionFunctor
{
    const FunctorDispatch* dispatch;
    FunctorReferenceState references;
    uint32_t targetHandle;
    void* scriptContext;

    ClearDestructionFunctor()
        : references()
    {
        dispatch = &DAT_142d944c8;
        uint32_t& handle = targetHandle;
        handle = 0;
        scriptContext = 0;
    }
};

struct FunctorPointer
{
    ClearDestructionFunctor* value;

    explicit FunctorPointer(ClearDestructionFunctor* initial) : value(initial)
    {
        if (value)
            _InterlockedIncrement(&value->references.count);
    }

    void TransferTo(FunctorPointer& output)
    {
        ClearDestructionFunctor* previous = output.value;
        if (previous != value)
        {
            output.value = value;
            value = previous;
        }
    }

    ~FunctorPointer()
    {
        ClearDestructionFunctor* old = value;
        if (old && !_InterlockedDecrement(&old->references.count))
            old->dispatch->destroy(old, 1);
    }
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

void FUN_14139eed0(const void* factory, FunctorPointer* output)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(ClearDestructionFunctor), 0, false);
    FunctorPointer temporary(new (storage) ClearDestructionFunctor);
    temporary.TransferTo(*output);
}
}   // namespace f4m_14139eed0

// @f4 0x14139ef70
namespace f4m_14139ef70 {
struct MemoryManager;
struct ClearDestructionFunctor;

struct FunctorDispatch
{
    void (*destroy)(ClearDestructionFunctor* functor, uint32_t flags);
};

extern const FunctorDispatch DAT_142d93c48;

struct FunctorReferenceState
{
    long count;
    uint32_t queueFlags;

    FunctorReferenceState() : count(0), queueFlags(0) {}
};

struct ClearDestructionFunctor
{
    const FunctorDispatch* dispatch;
    FunctorReferenceState references;
    uint32_t targetHandle;
    void* scriptContext;

    ClearDestructionFunctor()
        : references()
    {
        dispatch = &DAT_142d93c48;
        uint32_t& handle = targetHandle;
        handle = 0;
        scriptContext = 0;
    }
};

struct FunctorPointer
{
    ClearDestructionFunctor* value;

    explicit FunctorPointer(ClearDestructionFunctor* initial) : value(initial)
    {
        if (value)
            _InterlockedIncrement(&value->references.count);
    }

    void TransferTo(FunctorPointer& output)
    {
        ClearDestructionFunctor* previous = output.value;
        if (previous != value)
        {
            output.value = value;
            value = previous;
        }
    }

    ~FunctorPointer()
    {
        ClearDestructionFunctor* old = value;
        if (old && !_InterlockedDecrement(&old->references.count))
            old->dispatch->destroy(old, 1);
    }
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

void FUN_14139ef70(const void* factory, FunctorPointer* output)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(ClearDestructionFunctor), 0, false);
    FunctorPointer temporary(new (storage) ClearDestructionFunctor);
    temporary.TransferTo(*output);
}
}   // namespace f4m_14139ef70
