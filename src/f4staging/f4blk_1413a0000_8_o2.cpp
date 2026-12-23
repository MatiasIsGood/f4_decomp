// src/f4staging/f4blk_1413a0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1413a8010
namespace f4m_1413a8010 {
class BGSEncounterZone;
class BGSKeyword;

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
BGSKeyword* FUN_14139f590(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_1413a7c00(BSScript::Variable& baseValue, void* callback, BGSKeyword* arg1, BGSKeyword* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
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
bool BSScript::NativeFunction2<BGSEncounterZone, int, BGSKeyword*, BGSKeyword*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    BGSKeyword* arg1 = 0 < frame.size ? FUN_14139f590(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    BGSKeyword* arg2 = 1 < frame.size ? FUN_14139f590(FUN_142704060(frame.parent, &frame, 1, page), vm) : nullptr;
    return FUN_1413a7c00(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_1413a8010

// @f4 0x1413a80f0
namespace f4m_1413a80f0 {
class Actor;
class BGSEncounterZone;
class BGSKeyword;

namespace BSScript {

class IVirtualMachine;
class Stack;

template <class T>
class ArrayWrapper {};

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
BGSKeyword* FUN_14139f590(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_1413a7cd0(BSScript::Variable& baseValue, void* callback, BGSKeyword* arg1, BGSKeyword* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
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
bool BSScript::NativeFunction2<BGSEncounterZone, BSScript::ArrayWrapper<Actor*>, BGSKeyword*, BGSKeyword*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    BGSKeyword* arg1 = 0 < frame.size ? FUN_14139f590(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    BGSKeyword* arg2 = 1 < frame.size ? FUN_14139f590(FUN_142704060(frame.parent, &frame, 1, page), vm) : nullptr;
    return FUN_1413a7cd0(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_1413a80f0

// @f4 0x1413a81d0
namespace f4m_1413a81d0 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413a81d0_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413a81d0_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413a81d0(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x6a, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413a81d0

// @f4 0x1413a8240
namespace f4m_1413a8240 {
// The interface this object forwards to. Only the slot this code calls is known.
class EventRegistry {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Register(uint32_t id, const char* name);
};

struct ExplosionRegistrar {
    EventRegistry* registry;
};

// Registers the "Explosion" entry (id 0x5A) with the registry.
void FUN_1413a8240(ExplosionRegistrar* registrar) {
    registrar->registry->Register(0x5A, "Explosion");
}
}   // namespace f4m_1413a8240

// @f4 0x1413a8260
namespace f4m_1413a8260 {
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

// Reports entry 52 as "Hazard".  src: STRING "Hazard"
void FUN_1413a8260(Holder* holder)
{
    holder->sink->Report(52, "Hazard");
}
}   // namespace f4m_1413a8260

// @f4 0x1413a8280
namespace f4m_1413a8280 {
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

// Reports entry 104 as "ImpactDataSet".  src: STRING "ImpactDataSet"
void FUN_1413a8280(Holder* holder)
{
    holder->sink->Report(104, "ImpactDataSet");
}
}   // namespace f4m_1413a8280

// @f4 0x1413a82a0
namespace f4m_1413a82a0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1413a82a0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1413a82a0

// @f4 0x1413a82c0
namespace f4m_1413a82c0 {
void FUN_141b45660();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &FUN_141b45660;
}

bool FUN_1413a82c0(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}
}   // namespace f4m_1413a82c0

// @f4 0x1413a8300
namespace f4m_1413a8300 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void* vf60(void*, int, int);
};

struct StackObj40
{
    void* m0;
    const char* m8;
};

extern Object* DAT_1458d0778;
extern int DAT_14374ab70;
extern unsigned char DAT_142d8dce0[];
extern char DAT_142d99050[];
extern "C" void* FUN_14038ad70();
extern "C" void* FUN_1407e7250(void*, void*, void*, void*, void*, int, int);
extern "C" void* FUN_1407ed840(void*, int, void*);
extern "C" void FUN_141b41ca0(void*);
extern "C" void FUN_141b41e60(void*);
extern "C" void FUN_14270a120(void*) throw();
extern "C" void FUN_14270a140(void*);

void FUN_1413a8300(Object2* apArg1, int apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6, int apArg7, int apArg8)
{
    Object* global = DAT_1458d0778;
    void* arg4 = apArg4;
    void* arg3 = apArg3;
    int arg2 = apArg2;
    Object2* arg1 = apArg1;
    if (global->md0 != 0)
    {
        unsigned char scriptEvent[12];
        FUN_1407e7250(scriptEvent, arg3, arg4, apArg5, apArg6, apArg7, apArg8);
        void* result2 = FUN_14038ad70();
        FUN_1407ed840(result2, DAT_14374ab70, scriptEvent);
        return;
    }
    else
    {
        StackObj40 errorMsg;
        unsigned char errorText[16];
        FUN_14270a120(&errorMsg);
        errorMsg.m0 = DAT_142d8dce0;
        errorMsg.m8 = DAT_142d99050;
        FUN_141b41ca0(errorText);
        arg1->vf60(&errorMsg, arg2, 2);
        FUN_141b41e60(errorText);
        FUN_14270a140(&errorMsg);
    }
}
}   // namespace f4m_1413a8300

// @f4 0x1413a8560
namespace f4m_1413a8560 {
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

// Reports entry 4 as "Keyword".  src: STRING "Keyword"
void FUN_1413a8560(Holder* holder)
{
    holder->sink->Report(4, "Keyword");
}
}   // namespace f4m_1413a8560

// @f4 0x1413a86f0
namespace f4m_1413a86f0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413a86f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413a86f0

// @f4 0x1413a8770
namespace f4m_1413a8770 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413a8770(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413a8770

// @f4 0x1413a8800
namespace f4m_1413a8800 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413a8800(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413a8800

// @f4 0x1413a8850
namespace f4m_1413a8850 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413a8850(ManagedObject* const& object)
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
}   // namespace f4m_1413a8850

// @f4 0x1413a88d0
namespace f4m_1413a88d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1413a88d0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413a88d0

// @f4 0x1413a88f0
namespace f4m_1413a88f0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1413a88f0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1413a88f0

// @f4 0x1413a8d00
namespace f4m_1413a8d00 {
extern const void* const DAT_142d99238; // BSScript::NativeLatentFunction5<BGSKeyword, bool, BGSLocation*, TESObjectREFR*, TESObjectREFR*, uint32_t, uint32_t> vtable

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

// NativeLatentFunction5<BGSKeyword, bool, BGSLocation*, TESObjectREFR*, TESObjectREFR*, uint32_t, uint32_t>: a latent native member function of BGSKeyword.
class BGSKeywordLatentNativeFunction5
{
public: // members
    typedef void* Callback;

    BGSKeywordLatentNativeFunction5(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_1413a8b10(BSScript::BGSKeywordLatentNativeFunction5* function, const char* name, const char* className,
                   BSScript::BGSKeywordLatentNativeFunction5::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction5<BGSKeyword, bool, BGSLocation*, TESObjectREFR*, TESObjectREFR*, uint32_t, uint32_t> vtable); bool is script type 5
BGSKeywordLatentNativeFunction5::BGSKeywordLatentNativeFunction5(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_1413a8b10(this, name, className, callback, extra);
    vtable = &DAT_142d99238;
    extra = TypeInfo(5); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_1413a8d00

// @f4 0x1413a8d80
namespace f4m_1413a8d80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413a8d80(void* apArg1, int apArg2)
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
}   // namespace f4m_1413a8d80

// @f4 0x1413a8de0
namespace f4m_1413a8de0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct ManagedObject
{
    void FUN_14270dc70();
};

ManagedObject* FUN_1413a8de0(ManagedObject* object, uint32_t deletionFlags)
{
    object->FUN_14270dc70();
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1413a8de0

// @f4 0x1413a8e40
namespace f4m_1413a8e40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413a8e40(void* apArg1, int apArg2)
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
}   // namespace f4m_1413a8e40

// @f4 0x1413a8ea0
namespace f4m_1413a8ea0 {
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
extern "C" void* FUN_14139f590(void* stack, void* vm);
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413a8ea0)(void* vm, uint32_t stackID, void* object, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth);

// src: reasoned name (unpacks the object, calls the native function pointer with 5 more arguments, then resets the result to none)
bool CallNativeFunction_1413a8ea0(void* stack, NativeFunction1413a8ea0 function, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* object = FUN_14139f590(stack, vm);
    if (object)
        function(vm, stackID, object, first, second, third, fourth, fifth);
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
}   // namespace f4m_1413a8ea0
