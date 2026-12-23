// src/f4staging/f4blk_141440000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>
#include <stdint.h>
#include <new>
#include "TESForm.h"

// @f4 0x14144e130
namespace f4m_14144e130 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142db2578[];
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

NativeFunction* FUN_14144e130(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, true, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142db2578;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
		kArray[1].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace f4m_14144e130

// @f4 0x14144e1e0
namespace f4m_14144e1e0 {
extern const void* const DAT_142db2498; // BSScript::NativeLatentFunction1<BGSSoundDescriptorForm, bool, TESObjectREFR*> vtable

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

// NativeLatentFunction1<BGSSoundDescriptorForm, bool, TESObjectREFR*>: a latent native member function of BGSSoundDescriptorForm.
class BGSSoundDescriptorFormLatentNativeFunction1
{
public: // members
    typedef void* Callback;

    BGSSoundDescriptorFormLatentNativeFunction1(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_14144e030(BSScript::BGSSoundDescriptorFormLatentNativeFunction1* function, const char* name, const char* className,
                   BSScript::BGSSoundDescriptorFormLatentNativeFunction1::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction1<BGSSoundDescriptorForm, bool, TESObjectREFR*> vtable); bool is script type 5
BGSSoundDescriptorFormLatentNativeFunction1::BGSSoundDescriptorFormLatentNativeFunction1(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_14144e030(this, name, className, callback, extra);
    vtable = &DAT_142db2498;
    extra = TypeInfo(5); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_14144e1e0

// @f4 0x14144e280
namespace f4m_14144e280 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_14144e280(void* apArg1, int apArg2)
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
}   // namespace f4m_14144e280

// @f4 0x14144e2e0
namespace f4m_14144e2e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_14144e2e0(void* apArg1, int apArg2)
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
}   // namespace f4m_14144e2e0

// @f4 0x14144e340
namespace f4m_14144e340 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct NativeFunction;
void FUN_14270dc70(NativeFunction* function);

struct NativeFunction
{
    NativeFunction* FUN_14144e340(uint32_t deletionFlags);
};

NativeFunction* NativeFunction::FUN_14144e340(uint32_t deletionFlags)
{
    FUN_14270dc70(this);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14144e340

// @f4 0x14144e3a0
namespace f4m_14144e3a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_14144e3a0(void* apArg1, int apArg2)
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
}   // namespace f4m_14144e3a0

// @f4 0x14144e4c0
namespace f4m_14144e4c0 {
union NodeHead {
    uint64_t whole;
    uint32_t low;
};

struct SwapNode {
    NodeHead head;
    uint64_t tail;
};

extern SwapNode DAT_145a69250;
extern uint32_t DAT_145a69260;
extern void FUN_1426f0fb0(SwapNode* destination, SwapNode* source);
extern void FUN_1426f0960(SwapNode* node);
extern void FUN_142936bcc(void* cleanup);
extern void DAT_142bd23c0();

bool FUN_14144e4c0(void* arg1, void (*callback)(void*, int, int, int, float),
                   int arg3, float arg4, void* arg5, int arg6, SwapNode* arg7)
{
    callback(arg5, arg6, 0, arg3, arg4);

    if (!(DAT_145a69260 & 1)) {
        DAT_145a69250.head.whole = 0;
        DAT_145a69250.head.low = 0;
        DAT_145a69250.tail = 0;
        DAT_145a69260 |= 1;
        FUN_142936bcc(&DAT_142bd23c0);
    }

    SwapNode local;
    local.head.whole = 0;
    local.head.low = 0;
    local.tail = 0;
    FUN_1426f0fb0(&local, &DAT_145a69250);

    uint64_t oldFirst = arg7->head.whole;
    arg7->head.whole = local.head.whole;
    local.head.whole = oldFirst;

    uint64_t incoming = arg7->tail;
    uint64_t outgoing = local.tail;
    local.tail = incoming;
    arg7->tail = outgoing;

    FUN_1426f0960(&local);
    return true;
}
}   // namespace f4m_14144e4c0

// @f4 0x14144e570
namespace f4m_14144e570 {
// The object the native function is bound to.
struct Self_14144e570;
// The native function's one argument; only passed on by reference here.
struct Param_14144e570;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14144e570;
struct VirtualMachine_14144e570;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void FUN_1426f0960(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_14144e570
{
	TypeInfo_14144e570() {}
	explicit TypeInfo_14144e570(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14144e570
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14144e570(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_14144e570(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14144e570() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14144e570& operator=(Variable_14144e570&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14144e570 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
void* FUN_1413cc290(const void* apVariable, void* apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool FUN_14144e570(Variable_14144e570& arSelf,
	bool (*apStub)(IVirtualMachine_14144e570*, unsigned int, Self_14144e570*, const Param_14144e570&), const Param_14144e570& p1,
	VirtualMachine_14144e570* apVM, unsigned int auiStackID, Variable_14144e570& arRetValue)
{
	Self_14144e570* pSelf = static_cast<Self_14144e570*>(FUN_1413cc290(&arSelf, apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14144e570 kResult(apStub(reinterpret_cast<IVirtualMachine_14144e570*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_14144e570

// @f4 0x14144e660
namespace f4m_14144e660 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14144e660(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14144e660

// @f4 0x14144e670
namespace f4m_14144e670 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14144e670(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14144e670

// @f4 0x14144e680
namespace f4m_14144e680 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14144e680(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14144e680

// @f4 0x14144e690
namespace f4m_14144e690 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145add0c8;
extern SingletonSource DAT_145adf140;
Singleton* FUN_141355b00(SingletonSource* source);

// Creates the global object on first use.
void FUN_14144e690()
{
    if (!DAT_145add0c8)
        DAT_145add0c8 = FUN_141355b00(&DAT_145adf140);
}
}   // namespace f4m_14144e690

// @f4 0x14144e6c0
namespace f4m_14144e6c0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145add0c8;
extern SingletonSource DAT_145adf140;
Singleton* FUN_141355b00(SingletonSource* source);

// Creates the global object on first use.
void FUN_14144e6c0()
{
    if (!DAT_145add0c8)
        DAT_145add0c8 = FUN_141355b00(&DAT_145adf140);
}
}   // namespace f4m_14144e6c0

// @f4 0x14144e700
namespace f4m_14144e700 {
// GameScript::SoundCallbackMgr: the singleton object (destroyed through its virtual destructor).
class GameScript_SoundCallbackMgr {
public:
    virtual ~GameScript_SoundCallbackMgr();
};

extern GameScript_SoundCallbackMgr* g_145add0c8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::SoundCallbackMgr,BSTSingletonSDMOpStaticBuffer>
struct GameScript_SoundCallbackMgrSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_SoundCallbackMgrSDM::KillSDM()
{
    if (g_145add0c8) {
        g_145add0c8->~GameScript_SoundCallbackMgr();
        g_145add0c8 = nullptr;
    }
}
}   // namespace f4m_14144e700

// @f4 0x14144e730
namespace f4m_14144e730 {
// GameScript::SoundCallbackMgr: the singleton object (destroyed through its virtual destructor).
class GameScript_SoundCallbackMgr {
public:
    virtual ~GameScript_SoundCallbackMgr();
};

extern GameScript_SoundCallbackMgr* g_145add0c8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::SoundCallbackMgr,BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr>>>
struct GameScript_SoundCallbackMgrSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_SoundCallbackMgrSDMBase::KillSDM()
{
    if (g_145add0c8) {
        g_145add0c8->~GameScript_SoundCallbackMgr();
        g_145add0c8 = nullptr;
    }
}
}   // namespace f4m_14144e730

// @f4 0x14144e760
namespace f4m_14144e760 {
class BGSSoundDescriptorForm;
class TESObjectREFR;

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
TESObjectREFR* FUN_14139fdd0(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool FUN_14144e400(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSSoundDescriptorForm, unsigned int, TESObjectREFR*>::Callback callback, TESObjectREFR* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? FUN_14139fdd0(FUN_142704060(frame.parent, &frame, 0, page), vm) : A1();
    return FUN_14144e400(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BGSSoundDescriptorForm, unsigned int, TESObjectREFR*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14144e760

// @f4 0x14144e800
namespace f4m_14144e800 {
// BSScript::TypeTraits<TESObjectREFR *>::ExtractFromVariable  // src: PDB 1.10.155
__int64 FUN_14139fdd0(__int64 aVariable, __int64 aVM);

// BSScript::NativeFunction1<BGSSoundDescriptorForm,bool,TESObjectREFR *>::CallStub  // src: PDB 1.10.155
bool FUN_14144e570(__int64 aSelf, __int64 pStub, __int64 aArg, __int64 aVM, unsigned int aStackID, __int64 aRetVal);

// BSScript::Stack::GetPageForFrame  // src: PDB 1.10.155
int FUN_142704000(__int64 aStack, const struct StackFrame *aFrame);

// BSScript::Stack::GetStackFrameVariable  // src: PDB 1.10.155
__int64 FUN_142704060(__int64 aStack, const struct StackFrame *aFrame, int aIndex, int aPage);

struct StackFrame
{
    __int64 rkParent;      // src: PDB 1.10.155
    __int64 pPreviousFrame;
    __int64 pOwningFunction;
    __int64 pOwningObjectType;
    unsigned int uiIP;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int uiSize;
};

struct NativeFunction
{
    __int64 vftable;
    unsigned int uiRefCount;
    unsigned int unk0c;
    __int64 sName;
    __int64 sObjName;
    __int64 sStateName;
    unsigned int kRetType0;
    unsigned int kRetType1;
    unsigned int kRetType2;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    __int64 pStub;         // src: PDB 1.10.155
};

// MarshallAndDispatch  // src: PDB 1.10.155
bool FUN_14144e800(NativeFunction *self, __int64 arSelf, __int64 arVM,
                   unsigned int auiStackID, __int64 arRetVal, const StackFrame *frame)
{
    int page = FUN_142704000(frame->rkParent, frame);
    __int64 refr;
    if (frame->uiSize > 0)
    {
        __int64 variable = FUN_142704060(frame->rkParent, frame, 0, page);
        refr = FUN_14139fdd0(variable, arVM);
    }
    else
    {
        refr = 0;
    }
    return FUN_14144e570(arSelf, self->pStub, refr, arVM, auiStackID, arRetVal);
}
}   // namespace f4m_14144e800

// @f4 0x14144e8a0
namespace f4m_14144e8a0 {
namespace BSScript {

struct StaticFunctionTag;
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
bool FUN_14144e4c0(BSScript::Variable& baseValue, void* callback, unsigned int arg1, float arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline float UnpackFloat(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 4 ? v->value.f : 0.0f;
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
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
bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, unsigned int, float>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    uint32_t arg1 = 0 < frame.size ? UnpackUInt(FUN_142704060(frame.parent, &frame, 0, page)) : 0u;
    float arg2 = 1 < frame.size ? UnpackFloat(FUN_142704060(frame.parent, &frame, 1, page)) : 0.0f;
    return FUN_14144e4c0(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_14144e8a0

// @f4 0x14144e9b0
namespace f4m_14144e9b0 {
struct Data_14144e9b0 { unsigned char unknown[0x20]; unsigned flags; };
struct Owner_14144e9b0 { unsigned char unknown[0x38]; Data_14144e9b0* data; };

void FUN_14144e9b0(void*, void*, Owner_14144e9b0* self)
{
    self->data->flags |= 1;
}
}   // namespace f4m_14144e9b0

// @f4 0x14144e9c0
namespace f4m_14144e9c0 {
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

// Reports entry 78 as "Topic".  src: STRING "Topic"
void FUN_14144e9c0(Holder* holder)
{
    holder->sink->Report(78, "Topic");
}
}   // namespace f4m_14144e9c0

// @f4 0x14144eae0
namespace f4m_14144eae0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142db2658[];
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

NativeFunction* FUN_14144eae0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142db2658;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace f4m_14144eae0

// @f4 0x14144eb70
namespace f4m_14144eb70 {
struct NativeScriptFunction;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_14270dc70(NativeScriptFunction* function);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

NativeScriptFunction* FUN_14144eb70(NativeScriptFunction* function, uint32_t deleteFlags)
{
    FUN_14270dc70(function);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, function, false);
    }
    return function;
}
}   // namespace f4m_14144eb70

// @f4 0x14144ebd0
namespace f4m_14144ebd0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_14144ebd0: looks up the item for a context and hands it to a callback; then the script result is reset to a
// copy of the empty value (a static built on first use). Returns false when no item is found.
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item);

Item* FUN_14143b3d0(ItemSource* source, void* context);

bool FUN_14144ebd0(ItemSource* source, ItemCallback callback, void* context, uint32_t argument, Variable* result)
{
    bool found = true;
    Item* item = FUN_14143b3d0(source, context);
    if (item)
        callback(context, argument, item);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_14144ebd0

// @f4 0x14144ecb0
namespace f4m_14144ecb0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14144ecb0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14144ecb0

// @f4 0x14144ecc0
namespace f4m_14144ecc0 {
bool FUN_14144ecc0(const void *object) {
  return *reinterpret_cast<void *const *>(object) != nullptr;
}
}   // namespace f4m_14144ecc0

// @f4 0x14144ecd0
namespace f4m_14144ecd0 {
class TESTopic;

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
bool FUN_14144ebd0(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESTopic, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_14144ebd0(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESTopic, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14144ecd0

// @f4 0x14144ed40
namespace f4m_14144ed40 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_14144ed40(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_14144ed40

// @f4 0x14144ed70
namespace f4m_14144ed70 {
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
int FUN_14144ed70(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_14144ed70

// @f4 0x14144eda0
namespace f4m_14144eda0 {
namespace BSScript { class IVirtualMachine; }
class TESQuest;

class TESTopic : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38;
    TESQuest* pOwnerQuest;   // 0x40
};

class TESTopicInfo : public TESForm
{
public:
    TESTopic* pParentTopic;   // 0x20
};

namespace GameScript {

// src: STRING "GetOwningQuest" (native function of the script class TopicInfo)
TESQuest* mem_TopicInfo_GetOwningQuest(BSScript::IVirtualMachine*, unsigned int, TESTopicInfo* apTopicInfo)
{
    return apTopicInfo->pParentTopic ? apTopicInfo->pParentTopic->pOwnerQuest : nullptr;
}

}
}   // namespace f4m_14144eda0

// @f4 0x14144edc0
namespace f4m_14144edc0 {
// The "TopicInfo" form type name, kept as a plain data blob in the game.  src: string in the executable
extern "C" char DAT_142cbe110[];

// The registry that receives a form type and its name.  src: reasoned name
class FormTypeRegistry
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void RegisterType(uint32_t uiType, const char* pcName);  // 0x38
};

// The object whose first member holds the registry.  src: reasoned name
struct FormTypeOwner
{
    FormTypeRegistry* m_pRegistry;  // 0x00
};

// Registers the TopicInfo form type (0x4F) with the registry.  src: reasoned name
void RegisterTopicInfoType(FormTypeOwner* pOwner)
{
    pOwner->m_pRegistry->RegisterType(0x4F, DAT_142cbe110);
}
}   // namespace f4m_14144edc0

// @f4 0x14144eff0
namespace f4m_14144eff0 {
namespace BSScript { class IVirtualMachine; }
class TESTopicInfo : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38;
    unsigned int unk40;
    unsigned short usInfoFlags;   // 0x44
    bool QSaid() const { return (usInfoFlags & 0x4000) ? true : false; }
};

namespace GameScript {

// src: STRING "HasBeenSaid" (native function of the script class TopicInfo)
bool mem_TopicInfo_HasBeenSaid(BSScript::IVirtualMachine*, unsigned int, TESTopicInfo* apTopicInfo)
{
    return apTopicInfo->QSaid();
}

}
}   // namespace f4m_14144eff0
