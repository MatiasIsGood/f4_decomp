// src/f4staging/f4blk_141440000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "TESForm.h"

// @f4 0x1414483f0
namespace f4m_1414483f0 {
struct EntryFilter1414483f0 { const uint8_t* acceptedType; void** receiver; };
void FUN_140011500(void* receiver, const void* const* entry);

int FUN_1414483f0(const EntryFilter1414483f0* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        FUN_140011500(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_1414483f0

// @f4 0x141448430
namespace f4m_141448430 {
void FUN_1400115b0(void* apArg1);

int FUN_141448430(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_141448430

// @f4 0x141448520
namespace f4m_141448520 {
struct RefCounted
{
    virtual ~RefCounted();
    long refCount;
    uint32_t pad0C;
    uint64_t key10;
};

struct RefHolder
{
    uint64_t unk00;
    RefCounted* object;
};

struct Owner
{
    RefHolder* holder;
};

class Source
{
public:
    virtual void Unk00();
    virtual bool IsValid(uint32_t id, void* entry);
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void* GetDefault();
    virtual void* Lookup(uint32_t type, void* key);
};

class Context
{
public:
    virtual void Unk00();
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
    virtual bool Resolve(uint64_t* key, uint32_t* id);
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
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void* GetTarget();
};

void FUN_1426e3bc0(void* target, Owner* owner, void* entry);

void FUN_141448520(Owner* owner, void* key, Source* source, Context* context)
{
    uint32_t id = 0;
    RefCounted* object = 0;
    if (owner->holder->object)
    {
        object = owner->holder->object;
        _InterlockedIncrement(&object->refCount);
    }

    if (context->Resolve(&object->key10, &id))
    {
        void* entry = source->Lookup(0x52, key);
        if (source->IsValid(id, entry) || entry == source->GetDefault())
            FUN_1426e3bc0(context->GetTarget(), owner, entry);
    }

    if (object && _InterlockedDecrement(&object->refCount) == 0)
        delete object;
}
}   // namespace f4m_141448520

// @f4 0x141448610
namespace f4m_141448610 {
struct Form_141448610
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_141448610
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_141448610** form);

struct Functor_141448610
{
    const uint8_t* formType;
    Collector_141448610** collector;

    uint32_t operator()(Form_141448610** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_141448610(Functor_141448610* self, Form_141448610** form)
{
    return (*self)(form);
}
}   // namespace f4m_141448610

// @f4 0x141448820
namespace f4m_141448820 {
struct MemoryManager;
struct NativePackageFunction;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t options);
void FUN_14270dc70(NativePackageFunction* function);

struct NativePackageFunction
{
    NativePackageFunction* FUN_141448820(uint32_t deleteFlags);
};

NativePackageFunction* NativePackageFunction::FUN_141448820(uint32_t deleteFlags)
{
    FUN_14270dc70(this);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_141448820

// @f4 0x141448880
namespace f4m_141448880 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_141448880(void* apArg1, int apArg2)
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
}   // namespace f4m_141448880

// @f4 0x141448a20
namespace f4m_141448a20 {
struct ScriptObjectRef_141448a20 {
    void* obj;
};

struct HandlePolicy_141448a20 {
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

extern HandlePolicy_141448a20* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_141448a20* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_141448a20(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x52)
void* UnpackScriptForm_141448a20(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_141448a20(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x52u, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x52u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_141448a20

// @f4 0x141448ae0
namespace f4m_141448ae0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_141448ae0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_141448ae0

// @f4 0x141448af0
namespace f4m_141448af0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_141448af0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_141448af0

// @f4 0x141448b00
namespace f4m_141448b00 {
class NiObject {
public:
    bool FUN_141448b00();

    void* vtable;
};

bool NiObject::FUN_141448b00()
{
    return vtable != 0;
}
}   // namespace f4m_141448b00

// @f4 0x141448b10
namespace f4m_141448b10 {
class TESPackage;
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
bool FUN_1414488e0(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESPackage, TESQuest*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1414488e0(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESPackage, TESQuest*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_141448b10

// @f4 0x141448b70
namespace f4m_141448b70 {
class TESPackage;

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
bool FUN_141448980(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESPackage, const TESPackage*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_141448980(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESPackage, const TESPackage*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_141448b70

// @f4 0x141448bd0
namespace f4m_141448bd0 {
struct ScriptVariable;
struct ScriptObject;

struct ObjectHandlePolicy
{
    virtual ~ObjectHandlePolicy();
    virtual bool IsType(uint32_t formType, uint64_t handle);
};

extern ObjectHandlePolicy* DAT_14671e578;

uint32_t FUN_1404de1a0(const ScriptVariable* value);
ScriptObject* const* FUN_1426ef0f0(const ScriptVariable* value);
uint64_t FUN_1426ec110(const ScriptObject* object);

inline bool IsScriptObject(const ScriptVariable* value)
{
    return FUN_1404de1a0(value) == 1 ? true : false;
}

bool FUN_141448bd0(const ScriptVariable* value)
{
    const bool isObject = IsScriptObject(value);
    if (isObject)
    {
        ScriptObject* object = *FUN_1426ef0f0(value);
        if (object && DAT_14671e578->IsType(0x52, FUN_1426ec110(object)))
        {
            return true;
        }
        return false;
    }
    return isObject;
}
}   // namespace f4m_141448bd0

// @f4 0x141448cb0
namespace f4m_141448cb0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141448cb0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141448cb0

// @f4 0x141448d00
namespace f4m_141448d00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141448d00(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141448d00

// @f4 0x141448d50
namespace f4m_141448d50 {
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
int FUN_141448d50(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_141448d50

// @f4 0x141448d80
namespace f4m_141448d80 {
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
int FUN_141448d80(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_141448d80

// @f4 0x141448db0
namespace f4m_141448db0 {
struct Arg2;

struct Arg2
{
	char pad00[0x14];
	unsigned int u14;
};

extern char DAT_142cde780[];
void FUN_1405d69b0(Arg2*, unsigned char);
unsigned int FUN_14135bd00(unsigned __int64);
void FUN_141359110(Arg2*, void*, unsigned __int64, unsigned int, unsigned int);

void FUN_141448db0(unsigned __int64 auiArg0, unsigned int auiArg1, Arg2* apArg2)
{
	FUN_1405d69b0(apArg2, 1);
	unsigned int v0 = apArg2->u14;
	unsigned int r1 = FUN_14135bd00(auiArg0);
	if ((unsigned int)r1 == v0)
	{
	FUN_141359110(apArg2, DAT_142cde780, auiArg0, (unsigned int)auiArg1, 0);
	}
}
}   // namespace f4m_141448db0

// @f4 0x141448e20
namespace f4m_141448e20 {
void* FUN_1405d5fc0(void* object, unsigned int index);

// src: reasoned; true when FUN_1405d5fc0 finds something for the last two arguments. Name unknown.
bool FUN_141448e20(void* unused0, void* unused1, void* object, unsigned int index)
{
    return FUN_1405d5fc0(object, index) != 0;
}
}   // namespace f4m_141448e20

// @f4 0x141448e40
namespace f4m_141448e40 {
// src: PC_PDB_2019 0x141448e40
// GameScript::`anonymous namespace'::mem_Quest_IsStageDone (Game/Script/Bindings/BGSTESQuestBindings.cpp): the
// Papyrus Quest.IsStageDone native; stage indices past 16 bits are reported as an error.

// src: PC_PDB_2019 (TESQuest, reduced)
class TESQuest : public TESForm
{
public:
    bool IsStageDone(unsigned short ausStage);
};

namespace BSScript
{
    class IVirtualMachine;

    // src: PC_PDB_2019 (BSScript::ErrorLogger::Severity)
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo,
            kWarning,
            kError,
            kFatal
        };
    };
}

namespace GameScript
{
    void LogFormError(const TESForm* apForm, const char* apError, BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
                      BSScript::ErrorLogger::Severity aeSeverity);
}

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

namespace GameScript
{
    namespace
    {
        bool mem_Quest_IsStageDone(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESQuest* apSelf,
                                   unsigned int arg1)
        {
            if (arg1 <= 0xffff)
                return apSelf->IsStageDone((unsigned short)arg1);

            char acBuffer[260];
            FormatTextBuffer(acBuffer, sizeof(acBuffer), "stage index %u is out of range", arg1);
            LogFormError(apSelf, acBuffer, apVM, auiStackID, BSScript::ErrorLogger::kError);
            return false;
        }
    }
}
}   // namespace f4m_141448e40

// @f4 0x141448ec0
namespace f4m_141448ec0 {
// Engine text formatter, bound to the symbol in the executable.
int FormatTextBuffer(char* buffer, uint64_t bufferSize, const char* format, ...);

struct QuestObjective
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint16_t unk1C;
    uint8_t unk1E;
    uint8_t state; // 0x1F
};

extern QuestObjective* FUN_1405d5fc0(void* context, unsigned int objectiveId);
extern void FUN_141359110(void* context, const char* message, void* source, unsigned int objectiveId, int severity);

// Returns whether a quest objective is in a valid reporting state; an unknown id is logged instead.
// src: reasoned name from the format string "unknown quest objective %u" in the executable.
bool IsQuestObjectiveStateValid(void* a1, unsigned int a2, void* a3, unsigned int a4)
{
    QuestObjective* objective = FUN_1405d5fc0(a3, a4);
    if (objective)
    {
        switch (objective->state)
        {
        case 2:
        case 3:
            return true;
        default:
            return false;
        }
    }

    char text[0x104];
    FormatTextBuffer(text, sizeof(text), "unknown quest objective %u", a4);
    FUN_141359110(a3, text, a1, a2, 2);
    return false;
}
}   // namespace f4m_141448ec0

// @f4 0x141448f60
namespace f4m_141448f60 {
int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
extern const char DAT_142db1680[];

struct Objective_141448f60 { char pad[0x1f]; uint8_t type; };

Objective_141448f60* FUN_1405d5fc0(void* quest, uint32_t id);
void FUN_141359110(void* quest, const char* text, void* owner, uint32_t arg, int level);

bool FUN_141448f60(void* owner, uint32_t arg, void* quest, uint32_t id)
{
    Objective_141448f60* o = FUN_1405d5fc0(quest, id);
    if (o)
    {
        uint8_t t = o->type;
        if (((uint8_t)(t - 1) & 0xf9) == 0 && t != 7)
            return true;
    }
    else
    {
        char buffer[260];
        FUN_1400431d0(buffer, sizeof(buffer), DAT_142db1680, id);
        FUN_141359110(quest, buffer, owner, arg, 2);
    }
    return false;
}
}   // namespace f4m_141448f60
