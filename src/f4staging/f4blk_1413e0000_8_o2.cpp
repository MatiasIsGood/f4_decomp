// src/f4staging/f4blk_1413e0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <utility>
#include "MemoryManager.h"

// @f4 0x1413e8020
namespace f4m_1413e8020 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413e8020(ManagedObject* const& object)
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
}   // namespace f4m_1413e8020

// @f4 0x1413e80a0
namespace f4m_1413e80a0 {
struct CastFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da35d8[];  // ConcreteDelayFunctorFactory<CastFunctor, 21> vftable

void FUN_1412d4920(uint32_t functorType, CastFunctorFactory* factory);

// src: RTTI ConcreteDelayFunctorFactory<CastFunctor,21> (constructor: vtable store, then registers the factory)
CastFunctorFactory* FUN_1413e80a0(CastFunctorFactory* factory)
{
    factory->vtable = DAT_142da35d8;
    FUN_1412d4920(0x15, factory);
    return factory;
}
}   // namespace f4m_1413e80a0

// @f4 0x1413e80d0
namespace f4m_1413e80d0 {
extern char DAT_142da3928;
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
Function* FUN_1413e80d0(Function* object, void* first, void* second, void* callback) {
    FUN_14270da50(object, first, second, 0, 0);
    object->callback = callback;
    object->vtable = &DAT_142da3928;
    TypeCode code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace f4m_1413e80d0

// @f4 0x1413e84a0
namespace f4m_1413e84a0 {
extern const void* const DAT_142da36d8; // ??_7?$NativeLatentFunction2@VSpellItem@@XPEAVTESObjectREFR@@PEAV2@@BSScript@@6B@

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

// NativeLatentFunction2<SpellItem, void, ...> (vtable ??_7?$NativeLatentFunction2@VSpellItem@@XPEAVTESObjectREFR@@PEAV2@@BSScript@@6B@): a latent native member function of SpellItem.
class SpellItemLatentNativeFunction2_1413e84a0
{
public:
    typedef void* Callback;

    SpellItemLatentNativeFunction2_1413e84a0(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_1413e8150(BSScript::SpellItemLatentNativeFunction2_1413e84a0* function, const char* name, const char* className,
                   BSScript::SpellItemLatentNativeFunction2_1413e84a0::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction2<SpellItem, void, ...> vtable); void is script type 0
SpellItemLatentNativeFunction2_1413e84a0::SpellItemLatentNativeFunction2_1413e84a0(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_1413e8150(this, name, className, callback, extra);
    vtable = &DAT_142da36d8;
    extra = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_1413e84a0

// @f4 0x1413e84f0
namespace f4m_1413e84f0 {
extern const void* const DAT_142da3858; // ??_7?$NativeLatentFunction3@VSpellItem@@XPEAVTESObjectREFR@@PEAVActor@@PEAV2@@BSScript@@6B@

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

// NativeLatentFunction3<SpellItem, void, ...> (vtable ??_7?$NativeLatentFunction3@VSpellItem@@XPEAVTESObjectREFR@@PEAVActor@@PEAV2@@BSScript@@6B@): a latent native member function of SpellItem.
class SpellItemLatentNativeFunction3_1413e84f0
{
public:
    typedef void* Callback;

    SpellItemLatentNativeFunction3_1413e84f0(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_1413e82e0(BSScript::SpellItemLatentNativeFunction3_1413e84f0* function, const char* name, const char* className,
                   BSScript::SpellItemLatentNativeFunction3_1413e84f0::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction3<SpellItem, void, ...> vtable); void is script type 0
SpellItemLatentNativeFunction3_1413e84f0::SpellItemLatentNativeFunction3_1413e84f0(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_1413e82e0(this, name, className, callback, extra);
    vtable = &DAT_142da3858;
    extra = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_1413e84f0

// @f4 0x1413e85c0
namespace f4m_1413e85c0 {
// GameScript::ConcreteDelayFunctorFactory<CastFunctor, 21>
struct CastFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da35d8[];  // ConcreteDelayFunctorFactory<CastFunctor, 21> vftable

void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(CastFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<CastFunctor,21> (destructor: unregisters the type, then the base destructor)
void CastFunctorFactory_Destruct(CastFunctorFactory* factory)
{
    factory->vtable = DAT_142da35d8;
    FUN_1412d4980(0x15);
    FUN_1412d48a0(factory);
}
}   // namespace f4m_1413e85c0

// @f4 0x1413e8640
namespace f4m_1413e8640 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x28.  src: reasoned name
struct Holder {
    char unknown000[0x28];
    RefObject* object;

    void FUN_1413e8640();
};

void FUN_1412d45e0(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_1413e8640()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_1412d45e0(this);
}
}   // namespace f4m_1413e8640

// @f4 0x1413e8670
namespace f4m_1413e8670 {
// GameScript::ConcreteDelayFunctorFactory<CastFunctor, 21>
struct CastFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da35d8[];  // ConcreteDelayFunctorFactory<CastFunctor, 21> vftable

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(CastFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<CastFunctor,21>, virtual slot 0 (scalar deleting destructor)
CastFunctorFactory* CastFunctorFactory_ScalarDeletingDestructor(CastFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = DAT_142da35d8;
    FUN_1412d4980(0x15);
    FUN_1412d48a0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_1413e8670

// @f4 0x1413e86e0
namespace f4m_1413e86e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413e86e0(void* apArg1, int apArg2)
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
}   // namespace f4m_1413e86e0

// @f4 0x1413e8740
namespace f4m_1413e8740 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413e8740(void* apArg1, int apArg2)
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
}   // namespace f4m_1413e8740

// @f4 0x1413e87a0
namespace f4m_1413e87a0 {
// Scalar deleting destructor for a BSScript native function object: run the
// object's destructor, then release the object back to the game heap.

void FUN_14270dc70(void* object);
void FUN_141b0f450(void* heap, void* header);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void* FUN_1413e87a0(void* object, uint32_t flags)
{
    FUN_14270dc70(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1413e87a0

// @f4 0x1413e8800
namespace f4m_1413e8800 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413e8800(void* apArg1, int apArg2)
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
}   // namespace f4m_1413e8800

// @f4 0x1413e8860
namespace f4m_1413e8860 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413e8860(void* apArg1, int apArg2)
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
}   // namespace f4m_1413e8860

// @f4 0x1413e88c0
namespace f4m_1413e88c0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int32_t* state);
void FUN_141b0f2e0(MemoryManager*, void* memory, bool aligned);

struct RefCountedObject {
    virtual void Destroy(uint32_t flags);
    volatile long referenceCount;
};

struct ScriptDelayFunctor {
    const void* dispatch;
    uint64_t requestState[4];
    RefCountedObject* object;

    void FUN_1412d45e0();
    ScriptDelayFunctor* FUN_1413e88c0(uint32_t flags);
};

ScriptDelayFunctor* ScriptDelayFunctor::FUN_1413e88c0(uint32_t flags)
{
    RefCountedObject* retained = object;
    if (retained && _InterlockedDecrement(&retained->referenceCount) == 0)
        retained->Destroy(1);

    FUN_1412d45e0();

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413e88c0

// @f4 0x1413e8950
namespace f4m_1413e8950 {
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
struct TypeInfo_1413e8950
{
	TypeInfo_1413e8950() {}
	explicit TypeInfo_1413e8950(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413e8950
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413e8950(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_1413e8950(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413e8950() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413e8950& operator=(Variable_1413e8950&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo_1413e8950 VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_14139fa10(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool FUN_1413e8950(Variable_14139e0e0& arSelf, bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable_1413e8950& arRetValue)
{
	Actor* pSelf = FUN_14139fa10(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413e8950 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413e8950

// @f4 0x1413e8a10
namespace f4m_1413e8a10 {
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
struct VirtualMachine_1413e8a10;

// The native function's two arguments; only passed on here.
struct Param1_1413e8a10;
struct Param2_1413e8a10;

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_1413e8a10
{
	TypeInfo_1413e8a10() {}
	explicit TypeInfo_1413e8a10(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413e8a10
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413e8a10(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_1413e8a10(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413e8a10() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413e8a10& operator=(Variable_1413e8a10&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1413e8a10 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_14139fa10(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a two-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it with the two arguments and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool FUN_1413e8a10(Variable_14139e0e0& arSelf,
	bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*, Param1_1413e8a10*, Param2_1413e8a10*),
	Param1_1413e8a10* p1, Param2_1413e8a10* p2,
	VirtualMachine_1413e8a10* apVM, unsigned int auiStackID, Variable_1413e8a10& arRetValue)
{
	Actor* pSelf = FUN_14139fa10(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413e8a10 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf, p1, p2));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413e8a10

// @f4 0x1413e8bc0
namespace f4m_1413e8bc0 {
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
// MemoryManager::UpdateInitState (protected static in the game)
void FUN_141b0f450(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject) { if (pObject) RefManager::Acquire(pObject); }
    ~BSTSmartPointer() { if (pObject) RefManager::Release(pObject); }
    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pOld = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pOld;
        }
        return *this;
    }
    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}
    long iRefCount;
};

// A reference handle; its default constructor clears it.
struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

namespace BSScript { class Variable; }

namespace GameScript
{
class DelayFunctor : public BSIntrusiveRefCounted
{
public:
    DelayFunctor() : uiStackID(0) {}
    virtual ~DelayFunctor();
    virtual void Run(BSScript::Variable& arResult) = 0;
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    unsigned int uiStackID;
};

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const = 0;
};

template <class T, unsigned int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const;
};

template <class T, unsigned int ID>
void ConcreteDelayFunctorFactory<T, ID>::Create(BSTSmartPointer<DelayFunctor>& apNewObj) const
{
    apNewObj = new T();
}

// A pointer member whose default constructor clears it.
struct ObjectPointer
{
    ObjectPointer() : pObject(0) {}
    void* pObject;
};

class PointerFunctorBase : public DelayFunctor
{
public:
    PointerFunctorBase() {}
    ObjectPointer kUnk10;
};

namespace
{
class CastFunctor : public PointerFunctorBase
{
public:
    CastFunctor() : uiUnk20(0), pUnk28(0) {}
    virtual ~CastFunctor();
    virtual void Run(BSScript::Variable& arResult);
    ObjectPointer kUnk18;
    unsigned int uiUnk20;
    void* pUnk28;
};
}

// src: PC_PDB_2019 0x1413e8bc0
template class ConcreteDelayFunctorFactory<CastFunctor, 21>;
}
}   // namespace f4m_1413e8bc0

// @f4 0x1413e8c60
namespace f4m_1413e8c60 {
namespace GameScript {
namespace {
class CastFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kCastFunctorTypeID = 21;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<CastFunctor, kCastFunctorTypeID>*)
{
    return kCastFunctorTypeID;
}
}
}   // namespace f4m_1413e8c60

// @f4 0x1413e8c70
namespace f4m_1413e8c70 {
namespace GameScript {
namespace {
class CastFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const CastFunctor*)
{
    return 21;
}
}
}   // namespace f4m_1413e8c70

// @f4 0x1413e8c80
namespace f4m_1413e8c80 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413e8c80(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e8c80

// @f4 0x1413e8c90
namespace f4m_1413e8c90 {
class TESFile {
public:
    bool FUN_1413e8c90();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_1413e8c90()
{
    return handle != 0;
}
}   // namespace f4m_1413e8c90

// @f4 0x1413e8ca0
namespace f4m_1413e8ca0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413e8ca0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e8ca0

// @f4 0x1413e8cb0
namespace f4m_1413e8cb0 {
// Always true (a trivial override).
bool FUN_1413e8cb0()
{
    return true;
}
}   // namespace f4m_1413e8cb0

// @f4 0x1413e8cc0
namespace f4m_1413e8cc0 {
class NiObject {
public:
    bool FUN_1413e8cc0();

    void* vtable;
};

bool NiObject::FUN_1413e8cc0()
{
    return vtable != 0;
}
}   // namespace f4m_1413e8cc0

// @f4 0x1413e8cd0
namespace f4m_1413e8cd0 {
class SpellItem;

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
bool FUN_1413e8950(BSScript::Variable& baseValue, BSScript::NativeFunction0<SpellItem, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413e8950(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<SpellItem, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413e8cd0

// @f4 0x1413e8d30
namespace f4m_1413e8d30 {
class SpellItem;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESObjectREFR* FUN_14139fdd0(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_1413e8a10(BSScript::Variable& baseValue, void* callback, TESObjectREFR* arg1, TESObjectREFR* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<SpellItem, bool, TESObjectREFR*, TESObjectREFR*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    TESObjectREFR* arg1 = 0 < frame.size ? FUN_14139fdd0(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    TESObjectREFR* arg2 = 1 < frame.size ? FUN_14139fdd0(FUN_142704060(frame.parent, &frame, 1, page), vm) : nullptr;
    return FUN_1413e8a10(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_1413e8d30

// @f4 0x1413e8e10
namespace f4m_1413e8e10 {
class Actor;
class SpellItem;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
Actor* FUN_14139f290(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
TESObjectREFR* FUN_14139fdd0(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_1413e8ae0(BSScript::Variable& baseValue, void* callback, TESObjectREFR* arg1, Actor* arg2, TESObjectREFR* arg3, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2, class A3>
class NativeFunction3 {
public:
    virtual ~NativeFunction3() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction3<SpellItem, bool, TESObjectREFR*, Actor*, TESObjectREFR*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    TESObjectREFR* arg1 = 0 < frame.size ? FUN_14139fdd0(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    Actor* arg2 = 1 < frame.size ? FUN_14139f290(FUN_142704060(frame.parent, &frame, 1, page), vm) : nullptr;
    TESObjectREFR* arg3 = 2 < frame.size ? FUN_14139fdd0(FUN_142704060(frame.parent, &frame, 2, page), vm) : nullptr;
    return FUN_1413e8ae0(baseValue, callback, arg1, arg2, arg3, vm, stackID, result);
}
}   // namespace f4m_1413e8e10

// @f4 0x1413e8f40
namespace f4m_1413e8f40 {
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

// Reports entry 44 as "Ammo".  src: STRING "Ammo"
void FUN_1413e8f40(Holder* holder)
{
    holder->sink->Report(44, "Ammo");
}
}   // namespace f4m_1413e8f40

// @f4 0x1413e8f60
namespace f4m_1413e8f60 {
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

// Reports entry 13 as "Class".  src: STRING "Class"
void FUN_1413e8f60(Holder* holder)
{
    holder->sink->Report(13, "Class");
}
}   // namespace f4m_1413e8f60

// @f4 0x1413e8f80
namespace f4m_1413e8f80 {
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

// Reports entry 83 as "CombatStyle".  src: STRING "CombatStyle"
void FUN_1413e8f80(Holder* holder)
{
    holder->sink->Report(83, "CombatStyle");
}
}   // namespace f4m_1413e8f80

// @f4 0x1413e8fa0
namespace f4m_1413e8fa0 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_1413e8fa0(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_1413e8fa0

// @f4 0x1413e8fc0
namespace f4m_1413e8fc0 {
void FUN_141b45660();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &FUN_141b45660;
}

bool FUN_1413e8fc0(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}
}   // namespace f4m_1413e8fc0
