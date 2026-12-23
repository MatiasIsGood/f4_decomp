// src/f4staging/f4blk_1413e0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1413ed0b0
namespace f4m_1413ed0b0 {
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
struct TypeInfo_1413ed0b0
{
	TypeInfo_1413ed0b0() {}
	explicit TypeInfo_1413ed0b0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413ed0b0
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413ed0b0(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_1413ed0b0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413ed0b0() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413ed0b0& operator=(Variable_1413ed0b0&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo_1413ed0b0 VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_14139fb90(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool FUN_1413ed0b0(Variable_14139e0e0& arSelf, bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable_1413ed0b0& arRetValue)
{
	Actor* pSelf = FUN_14139fb90(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413ed0b0 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413ed0b0

// @f4 0x1413ed170
namespace f4m_1413ed170 {
// The object the native function is bound to.
struct Self_1413ed170;
// The native function's one argument; only passed on by reference here.
struct Param_1413ed170;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_1413ed170;
struct VirtualMachine_1413ed170;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void FUN_1426f0960(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_1413ed170
{
	TypeInfo_1413ed170() {}
	explicit TypeInfo_1413ed170(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413ed170
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413ed170(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_1413ed170(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413ed170() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413ed170& operator=(Variable_1413ed170&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1413ed170 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_14139fb90(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool FUN_1413ed170(Variable_1413ed170& arSelf,
	bool (*apStub)(IVirtualMachine_1413ed170*, unsigned int, Self_1413ed170*, const Param_1413ed170&), const Param_1413ed170& p1,
	VirtualMachine_1413ed170* apVM, unsigned int auiStackID, Variable_1413ed170& arRetValue)
{
	Self_1413ed170* pSelf = reinterpret_cast<Self_1413ed170*>(FUN_14139fb90(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413ed170 kResult(apStub(reinterpret_cast<IVirtualMachine_1413ed170*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413ed170

// @f4 0x1413ed320
namespace f4m_1413ed320 {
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

namespace
{
class SendPlayerToJailFunctor : public DelayFunctor
{
public:
    SendPlayerToJailFunctor() : uiUnk10(0), bUnk14(false) {}
    virtual ~SendPlayerToJailFunctor();
    virtual void Run(BSScript::Variable& arResult);
    unsigned int uiUnk10;
    bool bUnk14;
    ObjectPointer kUnk18;
};
}

// src: PC_PDB_2019 0x1413ed320
template class ConcreteDelayFunctorFactory<SendPlayerToJailFunctor, 18>;
}
}   // namespace f4m_1413ed320

// @f4 0x1413ed3c0
namespace f4m_1413ed3c0 {
namespace GameScript {
namespace {
class SendPlayerToJailFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kSendPlayerToJailFunctorTypeID = 18;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<SendPlayerToJailFunctor, kSendPlayerToJailFunctorTypeID>*)
{
    return kSendPlayerToJailFunctorTypeID;
}
}
}   // namespace f4m_1413ed3c0

// @f4 0x1413ed3d0
namespace f4m_1413ed3d0 {
namespace GameScript {
namespace {
class SendPlayerToJailFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const SendPlayerToJailFunctor*)
{
    return 18;
}
}
}   // namespace f4m_1413ed3d0

// @f4 0x1413ed3e0
namespace f4m_1413ed3e0 {
class TESFile {
public:
    bool FUN_1413ed3e0();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_1413ed3e0()
{
    return handle != 0;
}
}   // namespace f4m_1413ed3e0

// @f4 0x1413ed3f0
namespace f4m_1413ed3f0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413ed3f0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413ed3f0

// @f4 0x1413ed400
namespace f4m_1413ed400 {
class TESFile {
public:
    bool FUN_1413ed400();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_1413ed400()
{
    return handle != 0;
}
}   // namespace f4m_1413ed400

// @f4 0x1413ed410
namespace f4m_1413ed410 {
class TESFile {
public:
    bool FUN_1413ed410();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_1413ed410()
{
    return handle != 0;
}
}   // namespace f4m_1413ed410

// @f4 0x1413ed420
namespace f4m_1413ed420 {
class TESFile {
public:
    bool FUN_1413ed420();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_1413ed420()
{
    return handle != 0;
}
}   // namespace f4m_1413ed420

// @f4 0x1413ed430
namespace f4m_1413ed430 {
class TESFile {
public:
    bool FUN_1413ed430();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_1413ed430()
{
    return handle != 0;
}
}   // namespace f4m_1413ed430

// @f4 0x1413ed440
namespace f4m_1413ed440 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413ed440(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413ed440

// @f4 0x1413ed450
namespace f4m_1413ed450 {
class TESFile {
public:
    bool FUN_1413ed450();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_1413ed450()
{
    return handle != 0;
}
}   // namespace f4m_1413ed450

// @f4 0x1413ed460
namespace f4m_1413ed460 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413ed460(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413ed460

// @f4 0x1413ed470
namespace f4m_1413ed470 {
class TESFile {
public:
    bool FUN_1413ed470();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_1413ed470()
{
    return handle != 0;
}
}   // namespace f4m_1413ed470

// @f4 0x1413ed480
namespace f4m_1413ed480 {
class TESFile {
public:
    bool FUN_1413ed480();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_1413ed480()
{
    return handle != 0;
}
}   // namespace f4m_1413ed480

// @f4 0x1413ed490
namespace f4m_1413ed490 {
// Always true (a trivial override).
bool FUN_1413ed490()
{
    return true;
}
}   // namespace f4m_1413ed490

// @f4 0x1413ed4a0
namespace f4m_1413ed4a0 {
class NiObject {
public:
    bool FUN_1413ed4a0();

    void* vtable;
};

bool NiObject::FUN_1413ed4a0()
{
    return vtable != 0;
}
}   // namespace f4m_1413ed4a0

// @f4 0x1413ed4b0
namespace f4m_1413ed4b0 {
class TESFaction;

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
bool FUN_1413ec980(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESFaction, unsigned int>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413ec980(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESFaction, unsigned int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413ed4b0

// @f4 0x1413ed510
namespace f4m_1413ed510 {
class TESFaction;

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
bool FUN_1413ecb00(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESFaction, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413ecb00(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESFaction, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413ed510

// @f4 0x1413ed570
namespace f4m_1413ed570 {
struct ScriptStackFrameArgs
{
    void* first;
};

struct ScriptNativeCall
{
    char pad00[0x50];
    void* callback;

    bool Run(void* vm, void* stack, uint32_t stackId, void* policy, ScriptStackFrameArgs* args);
};

void FUN_142704000(void* first, ScriptStackFrameArgs* args);
bool FUN_1413ed0b0(void* vm, void* callback, void* stack, uint32_t stackId, void* policy);

// src: reasoned name (prepares the argument frame, then forwards to the callback dispatcher)
bool ScriptNativeCall::Run(void* vm, void* stack, uint32_t stackId, void* policy, ScriptStackFrameArgs* args)
{
    FUN_142704000(args->first, args);
    return FUN_1413ed0b0(vm, callback, stack, stackId, policy);
}
}   // namespace f4m_1413ed570

// @f4 0x1413ed5d0
namespace f4m_1413ed5d0 {
class Actor;
class TESFaction;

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

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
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
Actor* FUN_14139f290(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool FUN_1413eca40(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESFaction, unsigned int, Actor*>::Callback callback, Actor* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? FUN_14139f290(FUN_142704060(frame.parent, &frame, 0, page), vm) : A1();
    return FUN_1413eca40(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESFaction, unsigned int, Actor*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413ed5d0

// @f4 0x1413ed670
namespace f4m_1413ed670 {
class TESFaction;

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
int32_t FUN_1404de1a0(const BSScript::Variable* var);
bool FUN_1413ecce0(BSScript::Variable& baseValue, void* callback, unsigned int arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1>
class NativeFunction1 {
public:
    virtual ~NativeFunction1() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction1<TESFaction, void, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    uint32_t arg1 = 0 < frame.size ? UnpackUInt(FUN_142704060(frame.parent, &frame, 0, page)) : 0u;
    return FUN_1413ecce0(baseValue, callback, arg1, vm, stackID, result);
}
}   // namespace f4m_1413ed670

// @f4 0x1413ed720
namespace f4m_1413ed720 {
class TESFaction;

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

inline bool UnpackBool(BSScript::Variable* variable)
{
    return FUN_1404de1a0(variable) == 5 ? variable->value.raw != 0 : false;
}

bool FUN_1413eced0(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESFaction, void, bool>::Callback callback, bool arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 0, page)) : A1();
    return FUN_1413eced0(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESFaction, void, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413ed720

// @f4 0x1413ed7d0
namespace f4m_1413ed7d0 {
class TESFaction;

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

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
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
TESFaction* FUN_14139fb90(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool FUN_1413ed170(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESFaction, bool, TESFaction*>::Callback callback, TESFaction* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? FUN_14139fb90(FUN_142704060(frame.parent, &frame, 0, page), vm) : A1();
    return FUN_1413ed170(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESFaction, bool, TESFaction*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413ed7d0

// @f4 0x1413ed870
namespace f4m_1413ed870 {
class TESFaction;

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
int32_t FUN_1404de1a0(const BSScript::Variable* var);
bool FUN_1413ecbe0(BSScript::Variable& baseValue, void* callback, int arg1, bool arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 5 ? (v->value.raw != 0) : false;
}

static inline int32_t UnpackInt(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 3 ? v->value.i : 0;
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
bool BSScript::NativeFunction2<TESFaction, void, int, bool>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    int32_t arg1 = 0 < frame.size ? UnpackInt(FUN_142704060(frame.parent, &frame, 0, page)) : 0;
    bool arg2 = 1 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 1, page)) : false;
    return FUN_1413ecbe0(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_1413ed870

// @f4 0x1413ed960
namespace f4m_1413ed960 {
class TESFaction;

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
int32_t FUN_1404de1a0(const BSScript::Variable* var);
bool FUN_1413ecfb0(BSScript::Variable& baseValue, void* callback, bool arg1, bool arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 5 ? (v->value.raw != 0) : false;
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
bool BSScript::NativeFunction2<TESFaction, void, bool, bool>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    bool arg1 = 0 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 0, page)) : false;
    bool arg2 = 1 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 1, page)) : false;
    return FUN_1413ecfb0(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_1413ed960

// @f4 0x1413eda60
namespace f4m_1413eda60 {
class TESFaction;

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
int32_t FUN_1404de1a0(const BSScript::Variable* var);
bool FUN_1413ed240(BSScript::Variable& baseValue, void* callback, bool arg1, bool arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 5 ? (v->value.raw != 0) : false;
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
bool BSScript::NativeFunction2<TESFaction, bool, bool, bool>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    bool arg1 = 0 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 0, page)) : false;
    bool arg2 = 1 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 1, page)) : false;
    return FUN_1413ed240(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_1413eda60

// @f4 0x1413edb60
namespace f4m_1413edb60 {
class TESFaction;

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
int32_t FUN_1404de1a0(const BSScript::Variable* var);
TESFaction* FUN_14139fb90(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_1413ecdc0(BSScript::Variable& baseValue, void* callback, TESFaction* arg1, bool arg2, bool arg3, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 5 ? (v->value.raw != 0) : false;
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
bool BSScript::NativeFunction3<TESFaction, void, TESFaction*, bool, bool>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    TESFaction* arg1 = 0 < frame.size ? FUN_14139fb90(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    bool arg2 = 1 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 1, page)) : false;
    bool arg3 = 2 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 2, page)) : false;
    return FUN_1413ecdc0(baseValue, callback, arg1, arg2, arg3, vm, stackID, result);
}
}   // namespace f4m_1413edb60

// @f4 0x1413edca0
namespace f4m_1413edca0 {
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

// Reports entry 41 as "Flora".  src: STRING "Flora"
void FUN_1413edca0(Holder* holder)
{
    holder->sink->Report(41, "Flora");
}
}   // namespace f4m_1413edca0

// @f4 0x1413edcc0
namespace f4m_1413edcc0 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_1413edcc0(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_1413edcc0

// @f4 0x1413edce0
namespace f4m_1413edce0 {
void FUN_141b45660();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &FUN_141b45660;
}

bool FUN_1413edce0(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}
}   // namespace f4m_1413edce0

// @f4 0x1413edd20
namespace f4m_1413edd20 {
class BGSKeyword;
class TBO_InstanceData;
class TESObjectREFR;

// src: PC_PDB_2019 (IKeywordFormBase)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
};

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual void UnkF8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    // src: PC_PDB_2019 (TESForm::IsReference, vtable slot 0x190)
    virtual const TESObjectREFR* IsReference() const;
};

// src: PC_PDB_2019 (BGSKeywordForm)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

// src: PC_PDB_2019 (BGSKeywordForm)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    static const BGSKeywordForm* GetFormAsKeywordFormConst(const TESForm* apForm);

    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// src: PC_PDB_2019 (TESObjectREFR: IKeywordFormBase base at +0x50)
class TESObjectREFRBases
{
public:
    virtual ~TESObjectREFRBases();
    void* pad08[9];
};

// src: PC_PDB_2019 (TESObjectREFR: IKeywordFormBase base at +0x50)
class TESObjectREFR : public TESObjectREFRBases, public IKeywordFormBase
{
};

// src: PC_PDB_2019 (BSTObjectArenaScrapAllocBase)
class BSTObjectArenaScrapAllocBase
{
public:
    void* pScrapHeap;
};

// src: PC_PDB_2019 (BSTObjectArenaScrapAlloc)
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
};

// src: PC_PDB_2019 (BSTObjectArena<const BGSKeyword*,BSTObjectArenaScrapAlloc,32>)
template <class T, class Allocator, int N> class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T kItems[N];
        Page* pNext;
    };

    struct Iterator
    {
        Iterator(const Iterator& aRhs) : pCurrPos(aRhs.pCurrPos), pCurrPage(aRhs.pCurrPage) {}

        bool operator!=(const Iterator& aRhs) const { return pCurrPos != aRhs.pCurrPos; }
        T& operator*() const { return *pCurrPos; }
        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= pCurrPage->kItems + N)
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = pCurrPage->kItems;
            }
            return *this;
        }

    private:
        friend class BSTObjectArena;
        Iterator(T* apCurrPos, Page* apCurrPage) : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}

        T* pCurrPos;
        Page* pCurrPage;
    };

    Iterator begin() const
    {
        return (pCurrHeadPos == pCurrAddPos) ? end() : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator end() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= reinterpret_cast<char*>(pCurr->kItems + N) && pCurr->pNext)
            pPos = reinterpret_cast<char*>(pCurr->pNext->kItems);
        return Iterator(reinterpret_cast<T*>(pPos), 0);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

typedef BSTObjectArena<const BGSKeyword*, BSTObjectArenaScrapAlloc, 32> KeywordArena;

// GameScript::`anonymous namespace'::HasKeywordsImpl
// src: PC_PDB_2019 0x1413edd20
bool FUN_1413edd20(const TESForm& aFormToTest, const KeywordArena& aKeywords)
{
    bool bResult = false;
    const BGSKeywordForm* pKeywordForm = BGSKeywordForm::GetFormAsKeywordFormConst(&aFormToTest);
    if (pKeywordForm)
    {
        for (KeywordArena::Iterator iter = aKeywords.begin(), iterEnd = aKeywords.end(); iter != iterEnd; ++iter)
        {
            bResult = pKeywordForm->HasKeyword(*iter, 0);
            if (bResult)
                break;
        }
    }
    else
    {
        const TESObjectREFR* pRef = aFormToTest.IsReference();
        if (pRef)
        {
            for (KeywordArena::Iterator iter = aKeywords.begin(), iterEnd = aKeywords.end(); iter != iterEnd; ++iter)
            {
                bResult = pRef->HasKeyword(*iter, 0);
                if (bResult)
                    break;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_1413edd20

// @f4 0x1413edf20
namespace f4m_1413edf20 {
struct Inner_1413edf20 {
    uint8_t unk00[0xe0];
    void* unkE0;
    uint8_t unkE8[0x18];
    void* unk100;
};

struct Source_1413edf20 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual Inner_1413edf20* unk198();
};

void* FUN_14008a430(void* value);
void FUN_140169b10(void* target, void* value);

void FUN_1413edf20(void* unused, void* unused2, Source_1413edf20* source)
{
    void* target = source;
    void* value = 0;
    Inner_1413edf20* inner = source->unk198();
    if (inner != 0) {
        target = inner->unkE0;
        value = FUN_14008a430(inner->unk100);
    }
    FUN_140169b10(target, value);
}
}   // namespace f4m_1413edf20
