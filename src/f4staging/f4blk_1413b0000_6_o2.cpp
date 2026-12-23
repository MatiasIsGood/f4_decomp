// src/f4staging/f4blk_1413b0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <utility>

// @f4 0x1413b6000
namespace f4m_1413b6000 {
struct Record_1413b6000
{
    unsigned char unknown[0x28];
    unsigned value;
};

unsigned FUN_1413b6000(void*, void*, const Record_1413b6000* self)
{
    return self->value & 1;
}
}   // namespace f4m_1413b6000

// @f4 0x1413b6010
namespace f4m_1413b6010 {
namespace BSScript {
class IVirtualMachine;
}

class TESQuest;
class BGSScene : public TESForm
{
public:
    uint64_t unk20;
    unsigned int uiFlags;   // 0x28
    unsigned int unk2c;
    uint64_t unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68;
    uint64_t unk70, unk78, unk80, unk88, unk90, unk98, unka0;
    TESQuest* pParentQuest;   // 0xa8
};

namespace GameScript {

// src: STRING "Pause" (native function of the script class Scene)
void Pause(BSScript::IVirtualMachine*, unsigned int, BGSScene* apScene, bool abPause)
{
    const unsigned int pausedFlag = 4;
    if (abPause)
        apScene->uiFlags |= pausedFlag;
    else
        apScene->uiFlags &= ~pausedFlag;
}

}
}   // namespace f4m_1413b6010

// @f4 0x1413b6040
namespace f4m_1413b6040 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413b6040(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413b6040

// @f4 0x1413b60c0
namespace f4m_1413b60c0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413b60c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413b60c0

// @f4 0x1413b6150
namespace f4m_1413b6150 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413b6150(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413b6150

// @f4 0x1413b61a0
namespace f4m_1413b61a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413b61a0(ManagedObject* const& object)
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
}   // namespace f4m_1413b61a0

// @f4 0x1413b6220
namespace f4m_1413b6220 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1413b6220(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413b6220

// @f4 0x1413b6240
namespace f4m_1413b6240 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_1413b6240(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_1413b6240

// @f4 0x1413b64a0
namespace f4m_1413b64a0 {
struct RefObj_1413b64a0
{
	virtual ~RefObj_1413b64a0();
	int refCount;
	int unk0C;
	int unk10;
};

struct Holder_1413b64a0
{
	void* unk00;
	RefObj_1413b64a0* obj;
};

struct Target_1413b64a0
{
	virtual void Unk00();
	virtual bool Unk01(unsigned int a_id, void* a_value);
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void* Unk06();
	virtual void* Unk07(unsigned int a_type, void* a_arg);
};

struct Source_1413b64a0
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual bool Unk0C(int* a_key, unsigned int* a_out);
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Unk29();
	virtual void Unk2A();
	virtual void Unk2B();
	virtual void Unk2C();
	virtual void Unk2D();
	virtual void Unk2E();
	virtual void Unk2F();
	virtual void Unk30();
	virtual void Unk31();
	virtual void Unk32();
	virtual void Unk33();
	virtual void Unk34();
	virtual void* Unk35();
};

void FUN_1426e3bc0(void* a_mgr, void* a_owner, void* a_value);

struct Owner_1413b64a0
{
	Holder_1413b64a0* holder;
	void FUN_1413b64a0(void* a_arg, Target_1413b64a0* a_target, Source_1413b64a0* a_source);
};

void Owner_1413b64a0::FUN_1413b64a0(void* a_arg, Target_1413b64a0* a_target, Source_1413b64a0* a_source)
{
	RefObj_1413b64a0* obj = 0;
	unsigned int id = 0;
	if (holder->obj) {
		obj = holder->obj;
		_InterlockedIncrement((long*)&obj->refCount);
	}
	if (a_source->Unk0C(&obj->unk10, &id)) {
		void* value = a_target->Unk07(0x50, a_arg);
		if (a_target->Unk01(id, value) || value == a_target->Unk06()) {
			FUN_1426e3bc0(a_source->Unk35(), this, value);
		}
	}
	if (obj && _InterlockedDecrement((long*)&obj->refCount) == 0) {
		delete obj;
	}
}
}   // namespace f4m_1413b64a0

// @f4 0x1413b6650
namespace f4m_1413b6650 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

class BGSScene;

struct ScopedMemoryContext_1413b6650
{
    explicit ScopedMemoryContext_1413b6650(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1413b6650() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

namespace BSScript
{
    // Script type descriptor: raw type id in the low dword (5 = bool, 4 = float).
    struct TypeInfo
    {
        explicit TypeInfo(uint32_t rawType) : raw(0) { type = rawType; }

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    struct ParameterInfo
    {
        void* name;      // 0x00
        TypeInfo type;   // 0x08
    };

    // Stand-in for BSScript::NF_util::NativeFunctionBase (src: RTTI); its constructor is FUN_14270da50.
    class NativeFunctionBase_FUN_14270da50
    {
    public:
        NativeFunctionBase_FUN_14270da50(const char* name, const char* className, bool isStatic, uint32_t parameterCount);
        virtual ~NativeFunctionBase_FUN_14270da50();

        char pad08[0x20];
        TypeInfo returnType;         // 0x28
        ParameterInfo* parameters;   // 0x30
        char pad38[0x18];
    };

    // src: RTTI (vtable ??_7?$NativeFunction0@VBGSScene@@X@BSScript@@6B@)
    template <class Base, class R>
    class NativeFunction0 : public NativeFunctionBase_FUN_14270da50
    {
    public:
        NativeFunction0(const char* name, const char* className, void* function);
        virtual ~NativeFunction0();

        void* callback;              // 0x50
    };
}

// Registers the return type (int ()) under memory context 0x12.
template <>
BSScript::NativeFunction0<BGSScene, void>::NativeFunction0(const char* name, const char* className, void* function)
    : NativeFunctionBase_FUN_14270da50(name, className, false, 0), callback(function)
{
    ScopedMemoryContext_1413b6650 context(0x12);
    returnType = TypeInfo(0);
}
}   // namespace f4m_1413b6650

// @f4 0x1413b66d0
namespace f4m_1413b66d0 {
extern char DAT_142d9b7b8;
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
Function* FUN_1413b66d0(Function* object, void* first, void* second, void* callback) {
    FUN_14270da50(object, first, second, 0, 0);
    object->callback = callback;
    object->vtable = &DAT_142d9b7b8;
    TypeCode code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace f4m_1413b66d0

// @f4 0x1413b6750
namespace f4m_1413b6750 {
extern char DAT_142d9b888;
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
ScopeObject* FUN_1413b6750(ScopeObject* object, void* first, void* second, void* extra)
{
    FUN_14270da50(object, first, second, 0, 1);
    object->vtable = &DAT_142d9b888;
    object->field_50 = extra;
    AllocationTagScope scope(0x12);
    object->field_28 = TypeDesc(0);
    SlotOwner* owner = object->field_30;
    owner->type = TypeDesc(5);
    return object;
}
}   // namespace f4m_1413b6750

// @f4 0x1413b67f0
namespace f4m_1413b67f0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9b6d8[];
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

NativeFunction* FUN_1413b67f0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9b6d8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_1413b67f0

// @f4 0x1413b68e0
namespace f4m_1413b68e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413b68e0(void* apArg1, int apArg2)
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
}   // namespace f4m_1413b68e0

// @f4 0x1413b6940
namespace f4m_1413b6940 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413b6940(void* apArg1, int apArg2)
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
}   // namespace f4m_1413b6940

// @f4 0x1413b69a0
namespace f4m_1413b69a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413b69a0(void* apArg1, int apArg2)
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
}   // namespace f4m_1413b69a0

// @f4 0x1413b6a00
namespace f4m_1413b6a00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413b6a00(void* apArg1, int apArg2)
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
}   // namespace f4m_1413b6a00

// @f4 0x1413b6a60
namespace f4m_1413b6a60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413b6a60(void* apArg1, int apArg2)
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
}   // namespace f4m_1413b6a60

// @f4 0x1413b6b60
namespace f4m_1413b6b60 {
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
extern "C" void* FUN_1413b6eb0(void* stack, void* vm);
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413b6b60)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction_1413b6b60(void* stack, NativeFunction1413b6b60 function, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = FUN_1413b6eb0(stack, vm);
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
}   // namespace f4m_1413b6b60

// @f4 0x1413b6c40
namespace f4m_1413b6c40 {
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

Item* FUN_1413b6eb0(ItemSource* source, void* context);

bool FUN_1413b6c40(ItemSource* source, ItemCallback callback, bool extra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = FUN_1413b6eb0(source, context);
    if (item)
        callback(context, argument, item, extra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_1413b6c40

// @f4 0x1413b6d20
namespace f4m_1413b6d20 {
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
struct TypeInfo_1413b6d20
{
	TypeInfo_1413b6d20() {}
	explicit TypeInfo_1413b6d20(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413b6d20
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413b6d20(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_1413b6d20(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413b6d20() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413b6d20& operator=(Variable_1413b6d20&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo_1413b6d20 VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_1413b6eb0(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool FUN_1413b6d20(Variable_14139e0e0& arSelf, bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable_1413b6d20& arRetValue)
{
	Actor* pSelf = FUN_1413b6eb0(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413b6d20 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413b6d20

// @f4 0x1413b6eb0
namespace f4m_1413b6eb0 {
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
void* FUN_1413b6eb0(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1412c7e30(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x7eu, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x7eu, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413b6eb0

// @f4 0x1413b6f70
namespace f4m_1413b6f70 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413b6f70(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413b6f70

// @f4 0x1413b6f80
namespace f4m_1413b6f80 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413b6f80(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413b6f80

// @f4 0x1413b6f90
namespace f4m_1413b6f90 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413b6f90(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413b6f90

// @f4 0x1413b6fa0
namespace f4m_1413b6fa0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413b6fa0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413b6fa0

// @f4 0x1413b6fb0
namespace f4m_1413b6fb0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413b6fb0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413b6fb0

// @f4 0x1413b6fc0
namespace f4m_1413b6fc0 {
class NiObject {
public:
    bool FUN_1413b6fc0();

    void* vtable;
};

bool NiObject::FUN_1413b6fc0()
{
    return vtable != 0;
}
}   // namespace f4m_1413b6fc0

// @f4 0x1413b6fd0
namespace f4m_1413b6fd0 {
class BGSScene;
class TESQuest;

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
bool FUN_1413b6ac0(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSScene, TESQuest*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413b6ac0(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BGSScene, TESQuest*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413b6fd0
