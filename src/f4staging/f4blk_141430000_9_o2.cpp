// src/f4staging/f4blk_141430000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>
#include "BSTArray.h"

// @f4 0x141439090
namespace f4m_141439090 {
// The object the native function is bound to.
struct Self_141439090;
// The native function's one argument; only passed on by reference here.
struct Param_141439090;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_141439090;
struct VirtualMachine_141439090;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void FUN_1426f0960(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_141439090
{
	TypeInfo_141439090() {}
	explicit TypeInfo_141439090(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_141439090
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_141439090(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_141439090(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_141439090() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_141439090& operator=(Variable_141439090&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_141439090 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_14139fdd0(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool FUN_141439090(Variable_141439090& arSelf,
	bool (*apStub)(IVirtualMachine_141439090*, unsigned int, Self_141439090*, const Param_141439090&), const Param_141439090& p1,
	VirtualMachine_141439090* apVM, unsigned int auiStackID, Variable_141439090& arRetValue)
{
	Self_141439090* pSelf = reinterpret_cast<Self_141439090*>(FUN_14139fdd0(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_141439090 kResult(apStub(reinterpret_cast<IVirtualMachine_141439090*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_141439090

// @f4 0x1414394a0
namespace f4m_1414394a0 {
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
struct VirtualMachine_1414394a0;

// The native function's two arguments; only passed on here.
struct Param1_1414394a0;
struct Param2_1414394a0;

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_1414394a0
{
	TypeInfo_1414394a0() {}
	explicit TypeInfo_1414394a0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1414394a0
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1414394a0(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_1414394a0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1414394a0() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1414394a0& operator=(Variable_1414394a0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1414394a0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_14139fdd0(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a two-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it with the two arguments and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool FUN_1414394a0(Variable_14139e0e0& arSelf,
	bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*, Param1_1414394a0*, Param2_1414394a0*),
	Param1_1414394a0* p1, Param2_1414394a0* p2,
	VirtualMachine_1414394a0* apVM, unsigned int auiStackID, Variable_1414394a0& arRetValue)
{
	Actor* pSelf = FUN_14139fdd0(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1414394a0 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf, p1, p2));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1414394a0

// @f4 0x141439570
namespace f4m_141439570 {
// The object the native function is bound to.
struct Self_141439570;
// The native function's one argument; only passed on by reference here.
struct Param_141439570;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_141439570;
struct VirtualMachine_141439570;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void FUN_1426f0960(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_141439570
{
	TypeInfo_141439570() {}
	explicit TypeInfo_141439570(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_141439570
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_141439570(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_141439570(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_141439570() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_141439570& operator=(Variable_141439570&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_141439570 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_14139fdd0(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool FUN_141439570(Variable_141439570& arSelf,
	bool (*apStub)(IVirtualMachine_141439570*, unsigned int, Self_141439570*, const Param_141439570&), const Param_141439570& p1,
	VirtualMachine_141439570* apVM, unsigned int auiStackID, Variable_141439570& arRetValue)
{
	Self_141439570* pSelf = reinterpret_cast<Self_141439570*>(FUN_14139fdd0(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_141439570 kResult(apStub(reinterpret_cast<IVirtualMachine_141439570*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_141439570

// @f4 0x141439f60
namespace f4m_141439f60 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_141439f60(bool enable);
};

void NiCamera::FUN_141439f60(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_141439f60

// @f4 0x141439f90
namespace f4m_141439f90 {
class ScrapHeap;

// src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void FUN_141b114b0(); // frees the block

    ScrapHeap* allocator; // 0x00
    void*      data;      // 0x08
    uint32_t   capacity;  // 0x10
};

// A scrap-heap array.
struct Array_141439f90 : BSScrapArrayAllocator, BSTArrayBase
{
    void FUN_141439f90(bool freeMemory);
};

// Empties the array, freeing the storage when asked.
void Array_141439f90::FUN_141439f90(bool freeMemory)
{
    if (data)
    {
        if (freeMemory)
        {
            FUN_141b114b0();
        }
        size = 0;
    }
}
}   // namespace f4m_141439f90

// @f4 0x141439fc0
namespace f4m_141439fc0 {
struct GameScript_Anonymous_namespace_FadeStatus;  // GameScript::`anonymous_namespace'::FadeStatus

// BSTArray<GameScript::`anonymous_namespace'::FadeStatus, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_FadeStatusArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void GameScript_Anonymous_namespace_FadeStatusArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141439fc0
