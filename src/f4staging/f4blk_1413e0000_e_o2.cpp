// src/f4staging/f4blk_1413e0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1413ee210
namespace f4m_1413ee210 {
extern "C" void* FUN_1413f00d0(void* self);

extern "C" void* FUN_1413ee210(void* self, void* unused, void* r8)
{
    if (r8 != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(r8) + 0x1A) == 4) {
        void* vtable = *reinterpret_cast<void**>(self);
        void* ptr = FUN_1413f00d0(vtable);
        if (ptr != nullptr) {
            *reinterpret_cast<void**>(ptr) = r8;
            return reinterpret_cast<void*>(1);
        }
    }
    return reinterpret_cast<void*>(1);
}
}   // namespace f4m_1413ee210

// @f4 0x1413ee250
namespace f4m_1413ee250 {
struct ScriptVirtualMachine {
    void** vtable;
};

struct ScriptObjectHandle {
    void** vtable;
};

struct ErrorMessage {
    char* vtable;
    const char* text;
};

struct FixedString {
    const char* data;
    uint64_t field_8;
};

struct FormObject {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint16_t field_18;
    uint8_t formType_1a;
};

extern ScriptVirtualMachine* DAT_1458d3308;
extern char DAT_142d8dce0;
extern char DAT_142d93650;

ScriptObjectHandle* FUN_141374820(ScriptVirtualMachine* machine);
void FUN_141343300(ScriptObjectHandle* handle, void* value);
void FUN_14270a120(ErrorMessage* message);
void FUN_14270a140(ErrorMessage* message);
void FUN_141b41ca0(FixedString* name);
void FUN_141b41e60(FixedString* name);

// Papyrus native: forwards the call to the handler registered for this object's form type.
void FUN_1413ee250(ScriptVirtualMachine* machine, uint32_t stackId, FormObject* form)
{
    ScriptObjectHandle* handle = FUN_141374820(DAT_1458d3308);
    if (handle != 0) {
        void** machineTable = machine->vtable;
        void* target = reinterpret_cast<void* (*)(ScriptVirtualMachine*)>(machineTable[51])(machine);
        void** targetTable = *reinterpret_cast<void***>(target);
        void* value = reinterpret_cast<void* (*)(void*, uint32_t, FormObject*)>(targetTable[7])(
            target, form->formType_1a, form);
        FUN_141343300(handle, value);
    } else {
        FixedString name;
        ErrorMessage message;
        FUN_14270a120(&message);
        message.vtable = &DAT_142d8dce0;
        message.text = &DAT_142d93650;
        FUN_141b41ca0(&name);
        void** machineTable = machine->vtable;
        reinterpret_cast<void (*)(ScriptVirtualMachine*, ErrorMessage*, uint32_t, uint32_t)>(machineTable[60])(
            machine, &message, stackId, 1);
        FUN_141b41e60(&name);
        FUN_14270a140(&message);
    }
}
}   // namespace f4m_1413ee250

// @f4 0x1413ee320
namespace f4m_1413ee320 {
struct ScriptVirtualMachine {
    void** vtable;
};

struct ScriptObjectHandle {
    void** vtable;
};

struct ErrorMessage {
    char* vtable;
    const char* text;
};

struct FixedString {
    const char* data;
    uint64_t field_8;
};

struct FormObject {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint16_t field_18;
    uint8_t formType_1a;
};

extern ScriptVirtualMachine* DAT_1458d3308;
extern char DAT_142d8dce0;
extern char DAT_142d93650;

ScriptObjectHandle* FUN_141374820(ScriptVirtualMachine* machine);
void FUN_141343680(ScriptObjectHandle* handle, void* value);
void FUN_14270a120(ErrorMessage* message);
void FUN_14270a140(ErrorMessage* message);
void FUN_141b41ca0(FixedString* name);
void FUN_141b41e60(FixedString* name);

// Papyrus native: forwards the call to the handler registered for this object's form type.
void FUN_1413ee320(ScriptVirtualMachine* machine, uint32_t stackId, FormObject* form)
{
    ScriptObjectHandle* handle = FUN_141374820(DAT_1458d3308);
    if (handle != 0) {
        void** machineTable = machine->vtable;
        void* target = reinterpret_cast<void* (*)(ScriptVirtualMachine*)>(machineTable[51])(machine);
        void** targetTable = *reinterpret_cast<void***>(target);
        void* value = reinterpret_cast<void* (*)(void*, uint32_t, FormObject*)>(targetTable[7])(
            target, form->formType_1a, form);
        FUN_141343680(handle, value);
    } else {
        FixedString name;
        ErrorMessage message;
        FUN_14270a120(&message);
        message.vtable = &DAT_142d8dce0;
        message.text = &DAT_142d93650;
        FUN_141b41ca0(&name);
        void** machineTable = machine->vtable;
        reinterpret_cast<void (*)(ScriptVirtualMachine*, ErrorMessage*, uint32_t, uint32_t)>(machineTable[60])(
            machine, &message, stackId, 1);
        FUN_141b41e60(&name);
        FUN_14270a140(&message);
    }
}
}   // namespace f4m_1413ee320

// @f4 0x1413ee3f0
namespace f4m_1413ee3f0 {
struct Object;
class Type1_0;

struct Object
{
	Type1_0* p0;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7(unsigned int, void*);
};

extern char DAT_142ca8a1c[];

void FUN_1413ee3f0(Object* apThis)
{
	apThis->p0->V7(0, DAT_142ca8a1c);
}
}   // namespace f4m_1413ee3f0

// @f4 0x1413ee410
namespace f4m_1413ee410 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised
extern __declspec(thread) int32_t DAT_146a8c9c0; // allocation context of the current thread

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateScriptMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Saves the thread's allocation context on entry and puts it back on exit.
struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

// Type descriptor of a script value: a primitive kind, or a pointer to a complex type.
struct ScriptType
{
    enum Kind
    {
        kNone = 0,
        kString = 2,
        kInteger = 3,
        kFloat = 4,
        kBoolean = 5
    };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    explicit ScriptType(Kind kind) : encoding(0) { primitive.kind = kind; }
    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }
};

struct ScriptParameter
{
    const char* name;
    ScriptType type;
};

typedef void (*NativeCallback)();

// Layout of BSScript::NF_util::NativeFunctionBase followed by the callback of the NativeFunction classes.
struct NativeFunction
{
    const void* dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    ScriptParameter* parameters;
    uint16_t parameterCount;
    uint16_t parameterCapacity;
    uint32_t parameterFlags;
    bool isStatic;
    bool isCallableFromTasklets;
    bool isLatent;
    uint32_t userFlags;
    const char* documentation;
    NativeCallback callback;
};

struct VirtualMachine
{
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual void Method25();
    virtual void Method26();
    virtual void BindNativeMethod(NativeFunction* function);
    virtual void Method28();
    virtual void SetCallableFromTasklets(const char* scriptClass, const char* name, bool callable);
};

NativeFunction* FUN_14270da50(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);
extern const void* const DAT_142da4958[];
void DAT_1413ee8c0();
extern const void* const DAT_142da4a28[];
void FUN_1413edf20();
NativeFunction* FUN_1413eeef0(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void FUN_1413edf80();
NativeFunction* FUN_1413eeff0(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void FUN_1413ee0d0();
extern const void* const DAT_142da4c98[];
void DAT_1413ee8d0();
extern const void* const DAT_142da4d58[];
void FUN_1413ee250();
void FUN_1413ee320();

inline NativeFunction* ConstructFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                          bool isStatic, NativeCallback callback, const void* dispatch, ScriptType::Kind result)
{
    FUN_14270da50(function, name, scriptClass, isStatic, 0);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction0(const char* name, const char* scriptClass, bool isStatic, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction0(function, name, scriptClass, isStatic, callback, dispatch, result) : 0;
}

typedef NativeFunction* (*ObjectFunctionConstructor)(NativeFunction* function, const char* name,
                                                     const char* scriptClass, NativeCallback callback,
                                                     VirtualMachine*& machine);

inline NativeFunction* NewObjectFunction(ObjectFunctionConstructor construct, const char* name,
                                         const char* scriptClass, NativeCallback callback, VirtualMachine*& machine)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? construct(function, name, scriptClass, callback, machine) : 0;
}

void FUN_1413ee410(VirtualMachine*& machine)
{
    AllocationContext context;
    context.Enter(0x17);

    machine->BindNativeMethod(NewFunction0("GetFormID", "Form", false, DAT_1413ee8c0, DAT_142da4958, ScriptType::kInteger));
    machine->SetCallableFromTasklets("Form", "GetFormID", true);
    machine->BindNativeMethod(NewFunction0("GetGoldValue", "Form", false, FUN_1413edf20, DAT_142da4a28, ScriptType::kInteger));
    machine->BindNativeMethod(NewObjectFunction(FUN_1413eeef0, "HasKeyword", "Form", FUN_1413edf80, machine));
    machine->SetCallableFromTasklets("Form", "HasKeyword", true);
    machine->BindNativeMethod(NewObjectFunction(FUN_1413eeff0, "HasKeywordInFormList", "Form", FUN_1413ee0d0, machine));
    machine->BindNativeMethod(NewFunction0("PlayerKnows", "Form", false, DAT_1413ee8d0, DAT_142da4c98, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("StartObjectProfiling", "Form", false, FUN_1413ee250, DAT_142da4d58, ScriptType::kNone));
    machine->SetCallableFromTasklets("Form", "StartObjectProfiling", true);
    machine->BindNativeMethod(NewFunction0("StopObjectProfiling", "Form", false, FUN_1413ee320, DAT_142da4d58, ScriptType::kNone));
    machine->SetCallableFromTasklets("Form", "StopObjectProfiling", true);

    context.Leave();
}
}   // namespace f4m_1413ee410

// @f4 0x1413ee8c0
namespace f4m_1413ee8c0 {
struct Record_1413ee8c0
{
    unsigned char unknown[0x14];
    unsigned value;
};

unsigned FUN_1413ee8c0(void*, void*, const Record_1413ee8c0* self)
{
    return self->value;
}
}   // namespace f4m_1413ee8c0

// @f4 0x1413ee8d0
namespace f4m_1413ee8d0 {
struct Object_1413ee8d0;
struct Operations_1413ee8d0
{
    void* preceding[27];
    void (*invoke)(Object_1413ee8d0*);
};
struct Object_1413ee8d0 { Operations_1413ee8d0* operations; };

void FUN_1413ee8d0(void*, void*, Object_1413ee8d0* self)
{
    self->operations->invoke(self);
}
}   // namespace f4m_1413ee8d0

// @f4 0x1413ee900
namespace f4m_1413ee900 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413ee900(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413ee900

// @f4 0x1413ee980
namespace f4m_1413ee980 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413ee980(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413ee980

// @f4 0x1413eea10
namespace f4m_1413eea10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413eea10(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413eea10

// @f4 0x1413eea60
namespace f4m_1413eea60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413eea60(ManagedObject* const& object)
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
}   // namespace f4m_1413eea60

// @f4 0x1413eeae0
namespace f4m_1413eeae0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1413eeae0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413eeae0

// @f4 0x1413eeb00
namespace f4m_1413eeb00 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1413eeb00(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1413eeb00

// @f4 0x1413eeb30
namespace f4m_1413eeb30 {
char* FUN_1413f00d0();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1413eeb30(char* arg0, char* arg1)
{
    char* result1 = FUN_1413f00d0();
    if (result1 != 0) {
        *reinterpret_cast<char**>(result1) = arg1;
    }
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg0 + 0x38));
    uint32_t value3 = value2 - 1;
    return value3;
}
}   // namespace f4m_1413eeb30

// @f4 0x1413eeb60
namespace f4m_1413eeb60 {
extern "C" void* FUN_1413f00d0(void* self);
extern "C" void* FUN_140152c90(uint32_t id);

struct Cls_1413eeb60 {
    uint8_t unk00[0x20];
    void** unk20;
    uint8_t unk28[8];
    uint32_t unk30;
    uint8_t unk34[4];
    void* unk38;
};

struct Sub_1413eeb60 {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

struct List_1413eeb60 {
    uint32_t* unk00;
    uint32_t unk08;
    uint8_t unk0c[4];
    uint32_t unk10;
};

extern "C" void FUN_1413eeb60(Cls_1413eeb60* self, void** out)
{
    uint32_t i = 0;
    if (self->unk30 > 0) {
        do {
            void** arr = self->unk20;
            Sub_1413eeb60* sub = static_cast<Sub_1413eeb60*>(arr[i]);
            if (sub != nullptr && sub->unk1a == 4) {
                void* r = FUN_1413f00d0(*out);
                if (r != nullptr) {
                    *static_cast<void**>(r) = sub;
                }
            }
            ++i;
        } while (i < self->unk30);
    }
    List_1413eeb60* list = static_cast<List_1413eeb60*>(self->unk38);
    if (list != nullptr && list->unk10 > 0) {
        uint32_t j = 0;
        do {
            List_1413eeb60* l = static_cast<List_1413eeb60*>(self->unk38);
            uint32_t id = l->unk00[j];
            Sub_1413eeb60* sub = static_cast<Sub_1413eeb60*>(FUN_140152c90(id));
            if (sub != nullptr && sub->unk1a == 4) {
                void* r = FUN_1413f00d0(*out);
                if (r != nullptr) {
                    *static_cast<void**>(r) = sub;
                }
            }
            ++j;
            list = static_cast<List_1413eeb60*>(self->unk38);
        } while (j < list->unk10);
    }
}
}   // namespace f4m_1413eeb60

// @f4 0x1413eecb0
namespace f4m_1413eecb0 {
struct Node {
    char pad00[8];
    void* link08;
    void* link10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    int unk38;
};

void FUN_141b13830(Node*);

Node* FUN_1413eecb0(Node* self)
{
    FUN_141b13830(self);
    self->unk18 = nullptr;
    self->unk20 = nullptr;
    self->link08 = nullptr;
    self->link10 = &self->link08;
    self->unk28 = nullptr;
    self->unk30 = nullptr;
    self->unk38 = 0;
    return self;
}
}   // namespace f4m_1413eecb0

// @f4 0x1413eecf0
namespace f4m_1413eecf0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

class TESForm;

struct ScopedMemoryContext_1413eecf0
{
    explicit ScopedMemoryContext_1413eecf0(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1413eecf0() { DAT_146a8c9c0 = saved; }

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

    // src: RTTI (vtable ??_7?$NativeFunction0@VTESForm@@H@BSScript@@6B@)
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
BSScript::NativeFunction0<TESForm, int>::NativeFunction0(const char* name, const char* className, void* function)
    : NativeFunctionBase_FUN_14270da50(name, className, false, 0), callback(function)
{
    ScopedMemoryContext_1413eecf0 context(0x12);
    returnType = TypeInfo(3);
}
}   // namespace f4m_1413eecf0

// @f4 0x1413eed70
namespace f4m_1413eed70 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da4958[];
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

NativeFunction* FUN_1413eed70(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142da4958;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_1413eed70

// @f4 0x1413eedf0
namespace f4m_1413eedf0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da4d58[];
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

NativeFunction* FUN_1413eedf0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142da4d58;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace f4m_1413eedf0

// @f4 0x1413eee70
namespace f4m_1413eee70 {
extern char DAT_142da4c98;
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
Function* FUN_1413eee70(Function* object, void* first, void* second, void* callback) {
    FUN_14270da50(object, first, second, 0, 0);
    object->callback = callback;
    object->vtable = &DAT_142da4c98;
    TypeCode code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace f4m_1413eee70
