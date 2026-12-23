// src/f4staging/f4blk_1413e0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1413e9170
namespace f4m_1413e9170 {
struct FixedString_1413e9170
{
    const char* data;
};

void FUN_141b41ca0(FixedString_1413e9170* self) throw();
void FUN_141b41e60(FixedString_1413e9170* self) throw();
void FUN_14270a140(void* self) throw();

namespace BSScript {

class __declspec(novtable) ErrorMessageBase_FUN_14270a120
{
public:
    ErrorMessageBase_FUN_14270a120() throw();
    virtual void Dummy0() = 0;
    virtual void Dummy1() = 0;
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ErrorMessageBase_FUN_14270a120
{
public:
    CachedErrorMessageImpl(T v) throw() : value(v) { FUN_141b41ca0(&text); }
    virtual void Dummy0() {}
    virtual void Dummy1() {}
    T value;
    FixedString_1413e9170 text;
};

template class CachedErrorMessageImpl<const char*>;

}

class Logger_1413e9170
{
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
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
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Log(Internal::CachedErrorMessageImpl<const char*>* msg, uint32_t a, uint32_t severity);
    void FUN_1413e9170(uint32_t id, void* unused, void* object);
};

}

extern const char DAT_142da3aa8[];
extern void* DAT_1458cee98;
void FUN_140f0e060(void* a, void* b);
void BSScript::Logger_1413e9170::FUN_1413e9170(uint32_t id, void* unused, void* object)
{
    if (object)
    {
        FUN_140f0e060(DAT_1458cee98, object);
        return;
    }
    {
    BSScript::Internal::CachedErrorMessageImpl<const char*> msg(DAT_142da3aa8);
    Log(&msg, id, 2);
    FUN_141b41e60(&msg.text);
    FUN_14270a140(&msg);
    }
}
}   // namespace f4m_1413e9170

// @f4 0x1413e9210
namespace f4m_1413e9210 {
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

// Reports entry 88 as "EffectShader".  src: STRING "EffectShader"
void FUN_1413e9210(Holder* holder)
{
    holder->sink->Report(88, "EffectShader");
}
}   // namespace f4m_1413e9210

// @f4 0x1413e9380
namespace f4m_1413e9380 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413e9380(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413e9380

// @f4 0x1413e9400
namespace f4m_1413e9400 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413e9400(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413e9400

// @f4 0x1413e9490
namespace f4m_1413e9490 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413e9490(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413e9490

// @f4 0x1413e94e0
namespace f4m_1413e94e0 {
// An entry of the store. Only the kind word this unit reads is named; the
// entry's class sits in bits 28-30 of that word.
struct StoreEntry {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t kind;   // 0x0c
};

// The global store the entry is filed in. Only the table that starts at 0x100
// is named; the rest of the store is not touched here.
struct EntryStore {
    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018;
    uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038;
    uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058;
    uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078;
    uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098;
    uint64_t unk0A0; uint64_t unk0A8; uint64_t unk0B0; uint64_t unk0B8;
    uint64_t unk0C0; uint64_t unk0C8; uint64_t unk0D0; uint64_t unk0D8;
    uint64_t unk0E0; uint64_t unk0E8; uint64_t unk0F0; uint64_t unk0F8;
    uint64_t table;   // 0x100
};

extern "C" EntryStore* DAT_1438ccfd0;
void FUN_1400041b0(void* table, StoreEntry* entry);

// Files the entry in the store when its kind word says it belongs to one of the
// shared classes, then re-checks the word before reporting success.
// src: reasoned name (the kind check and the store lookup are shared by the
// whole family of functors around this block).
bool FUN_1413e94e0(StoreEntry** slot)
{
    EntryStore* store = DAT_1438ccfd0;
    StoreEntry* entry = *slot;

    switch (entry->kind & 0x70000000u) {
    case 0x10000000u:
    case 0x20000000u:
        FUN_1400041b0(&store->table, entry);
        if (entry->kind & 0x70000000u) {
            if (entry->kind)
                return true;
        }
        break;
    }
    return true;
}
}   // namespace f4m_1413e94e0

// @f4 0x1413e9560
namespace f4m_1413e9560 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1413e9560(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413e9560

// @f4 0x1413e9580
namespace f4m_1413e9580 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1413e9580(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1413e9580

// @f4 0x1413e97f0
namespace f4m_1413e97f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413e97f0(void* apArg1, int apArg2)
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
}   // namespace f4m_1413e97f0

// @f4 0x1413e9850
namespace f4m_1413e9850 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413e9850(void* apArg1, int apArg2)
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
}   // namespace f4m_1413e9850

// @f4 0x1413e98b0
namespace f4m_1413e98b0 {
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
extern "C" void* FUN_1413e9a90(void* stack, void* vm);
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413e98b0)(void* vm, uint32_t stackID, void* argument, void* object);

// src: reasoned name (unpacks one argument, calls the native function pointer, then resets the result to none)
bool CallNativeFunction_1413e98b0(void* stack, NativeFunction1413e98b0 function, void* object, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = FUN_1413e9a90(stack, vm);
    if (argument)
        function(vm, stackID, argument, object);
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
}   // namespace f4m_1413e98b0

// @f4 0x1413e9990
namespace f4m_1413e9990 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1413e9990: looks up the item for a context and hands it to a callback with a pointer and a float extra; then
// the script result is reset to a copy of the empty value (a static built on first use). Returns false when no item is
// found.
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, float secondExtra);

Item* FUN_1413e9a90(ItemSource* source, void* context);

bool FUN_1413e9990(ItemSource* source, ItemCallback callback, void* extra, float secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = FUN_1413e9a90(source, context);
    if (item)
        callback(context, argument, item, extra, secondExtra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_1413e9990

// @f4 0x1413e9a90
namespace f4m_1413e9a90 {
// Forward declarations from PDB 1.10.155
struct TESEffectShader; // src: PDB 1.10.155

struct BSScriptVariable // src: PDB 1.10.155
{
    unsigned __int64 typeInfo;
};

struct BSScriptObject // src: PDB 1.10.155
{
};

struct ObjectReference // src: PDB 1.10.155
{
    BSScriptObject* pPtr;
};

extern unsigned __int64 DAT_14671e578;

// BSScript::TypeInfo::GetRawType  // src: PDB 1.10.155
extern int FUN_1404de1a0(const void* aTypeInfo);

// BSScript::Variable::AsObjectReference  // src: PDB 1.10.155
extern ObjectReference* FUN_1426ef0f0(BSScriptVariable* aVar);

// BSScript::Object::GetHandle  // src: PDB 1.10.155
extern unsigned __int64 FUN_1426ec110(BSScriptObject* aObject);

// BSScript::IObjectHandlePolicy  // src: PDB 1.10.155
struct IObjectHandlePolicyVtbl
{
    void* unk00;
    bool (*HandleIsType)(void* aPolicy, unsigned int aType, unsigned __int64 aHandle);  // +0x08
    void* unk10;
    bool (*IsHandleLoaded)(void* aPolicy, unsigned __int64 aHandle);  // +0x18
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    const void* (*GetObjectForHandle)(void* aPolicy, unsigned int aType, unsigned __int64 aHandle);  // +0x60
};

// BSScript::TypeTraits<TESEffectShader * __ptr64>::ExtractFromVariable  // src: PDB 1.10.155
TESEffectShader* FUN_1413e9a90(BSScriptVariable* akVar, void* arVM)
{
    TESEffectShader* result = nullptr;
    bool isObject = FUN_1404de1a0(&akVar->typeInfo) == 1;
    if (isObject & isObject)
    {
        BSScriptObject* object = FUN_1426ef0f0(akVar)->pPtr;
        if (object != nullptr)
        {
            IObjectHandlePolicyVtbl* vtable = *(IObjectHandlePolicyVtbl**)DAT_14671e578;
            unsigned __int64 handle = FUN_1426ec110(object);
            if (vtable->HandleIsType((void*)DAT_14671e578, 0x58, handle))
            {
                object = FUN_1426ef0f0(akVar)->pPtr;
                if (object != nullptr)
                {
                    handle = FUN_1426ec110(object);
                    if (((IObjectHandlePolicyVtbl*)*(unsigned __int64*)DAT_14671e578)
                            ->IsHandleLoaded((void*)DAT_14671e578, handle))
                    {
                        result = (TESEffectShader*)((IObjectHandlePolicyVtbl*)*(unsigned __int64*)DAT_14671e578)
                                     ->GetObjectForHandle((void*)DAT_14671e578, 0x58, handle);
                    }
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1413e9a90

// @f4 0x1413e9b50
namespace f4m_1413e9b50 {
class TESFile {
public:
    bool FUN_1413e9b50();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_1413e9b50()
{
    return handle != 0;
}
}   // namespace f4m_1413e9b50

// @f4 0x1413e9b60
namespace f4m_1413e9b60 {
class TESFile {
public:
    bool FUN_1413e9b60();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_1413e9b60()
{
    return handle != 0;
}
}   // namespace f4m_1413e9b60

// @f4 0x1413e9b70
namespace f4m_1413e9b70 {
class NiObject {
public:
    bool FUN_1413e9b70();

    void* vtable;
};

bool NiObject::FUN_1413e9b70()
{
    return vtable != 0;
}
}   // namespace f4m_1413e9b70

// @f4 0x1413e9b80
namespace f4m_1413e9b80 {
class TESEffectShader;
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
bool FUN_1413e98b0(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESEffectShader, void, TESObjectREFR*>::Callback callback, TESObjectREFR* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? FUN_14139fdd0(FUN_142704060(frame.parent, &frame, 0, page), vm) : A1();
    return FUN_1413e98b0(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESEffectShader, void, TESObjectREFR*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413e9b80

// @f4 0x1413e9c20
namespace f4m_1413e9c20 {
class TESEffectShader;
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
int32_t FUN_1404de1a0(const BSScript::Variable* var);
TESObjectREFR* FUN_14139fdd0(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_1413e9990(BSScript::Variable& baseValue, void* callback, TESObjectREFR* arg1, float arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline float UnpackFloat(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 4 ? v->value.f : 0.0f;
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
bool BSScript::NativeFunction2<TESEffectShader, void, TESObjectREFR*, float>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    TESObjectREFR* arg1 = 0 < frame.size ? FUN_14139fdd0(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    float arg2 = 1 < frame.size ? UnpackFloat(FUN_142704060(frame.parent, &frame, 1, page)) : 0.0f;
    return FUN_1413e9990(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_1413e9c20

// @f4 0x1413e9d10
namespace f4m_1413e9d10 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413e9d10_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413e9d10_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413e9d10(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x58, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413e9d10

// @f4 0x1413e9df0
namespace f4m_1413e9df0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413e9df0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413e9df0

// @f4 0x1413e9e40
namespace f4m_1413e9e40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413e9e40(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413e9e40

// @f4 0x1413e9ea0
namespace f4m_1413e9ea0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1413e9ea0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1413e9ea0

// @f4 0x1413e9ed0
namespace f4m_1413e9ed0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1413e9ed0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1413e9ed0

// @f4 0x1413e9ef0
namespace f4m_1413e9ef0 {
struct Form_1413e9ef0 {
    uint8_t unk00[0x1a];
    uint8_t type;
};

struct Dispatcher_1413e9ef0;

struct DispatcherVtable_1413e9ef0 {
    uint8_t unk00[0x6d0];
    void (*unk6d0)(Dispatcher_1413e9ef0* self, Form_1413e9ef0* form, bool flag0, bool flag1);
};

struct Dispatcher_1413e9ef0 {
    DispatcherVtable_1413e9ef0* vtbl;
};

struct Logger_1413e9ef0;

struct LoggerVtable_1413e9ef0 {
    uint8_t unk00[0x1e0];
    void (*unk1e0)(Logger_1413e9ef0* self, void* message, uint32_t id, uint32_t severity);
};

struct Logger_1413e9ef0 {
    LoggerVtable_1413e9ef0* vtbl;
};

struct ErrorMessage_1413e9ef0 {
    void* vtbl;
    const char* text;
};

struct LocalString_1413e9ef0 {
    void* unk00;
    uint64_t unk08;
};

struct Request_1413e9ef0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t count;
    uint32_t formId;
    uint8_t flags;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    void* data;
};

struct InitState_1413e9ef0 {
    union {
        uint64_t unk00;
        uint32_t unk00_32;
    };
    uint64_t unk08;
};

struct Out_1413e9ef0 {
    uint64_t unk00;
    uint64_t unk08;
};

struct OutNarrow_1413e9ef0 {
    uint32_t unk00;
};

extern "C" {
Form_1413e9ef0* FUN_140152c90(uint32_t formId);
void FUN_141359110(Form_1413e9ef0* form, const char* name, void* data, uint32_t count, int mode);
void FUN_14270a120(void* message);
void FUN_141b41ca0(void* str);
void FUN_141b41e60(void* str);
void FUN_14270a140(void* message);
void FUN_142936bcc(void* arg);
void FUN_1426f0fb0(Out_1413e9ef0* out, InitState_1413e9ef0* state);

extern const char DAT_142da3df0[];
extern uint8_t DAT_142d8dce0;
extern const char DAT_142da3e30[];
extern uint8_t DAT_142bd23c0;
extern Dispatcher_1413e9ef0* DAT_145aa4388;
extern InitState_1413e9ef0 DAT_145a69250;
extern uint32_t DAT_145a69260;
}

Out_1413e9ef0* FUN_1413e9ef0(Request_1413e9ef0* request, Out_1413e9ef0* out)
{
    Form_1413e9ef0* form = FUN_140152c90(request->formId);
    if (form != 0) {
        if (form->type == 0xe) {
            uint8_t flags = request->flags;
            Dispatcher_1413e9ef0* dispatcher = DAT_145aa4388;
            DispatcherVtable_1413e9ef0* vtbl = dispatcher->vtbl;
            vtbl->unk6d0(dispatcher, form, (flags & 1) != 0, ((flags >> 1) & 1) != 0);
        } else {
            FUN_141359110(form, DAT_142da3df0, request->data, request->count, 2);
        }
    } else {
        uint32_t id = request->count;
        Logger_1413e9ef0* logger = (Logger_1413e9ef0*)request->data;
        ErrorMessage_1413e9ef0 message;
        FUN_14270a120(&message);
        message.vtbl = &DAT_142d8dce0;
        message.text = DAT_142da3e30;
        LocalString_1413e9ef0 str;
        FUN_141b41ca0(&str);
        logger->vtbl->unk1e0(logger, &message, id, 2);
        FUN_141b41e60(&str);
        FUN_14270a140(&message);
    }

    uint32_t globalFlags = DAT_145a69260;
    uint64_t zero = 0;
    if ((globalFlags & 1) == 0) {
        globalFlags |= 1;
        DAT_145a69250.unk00 = zero;
        void* initArg = &DAT_142bd23c0;
        DAT_145a69250.unk00_32 = (uint32_t)zero;
        DAT_145a69250.unk08 = zero;
        DAT_145a69260 = globalFlags;
        FUN_142936bcc(initArg);
    }

    Out_1413e9ef0* wide = out;
    OutNarrow_1413e9ef0* narrow = (OutNarrow_1413e9ef0*)out;
    wide->unk00 = zero;
    (&narrow->unk00)[0] = (uint32_t)zero;
    InitState_1413e9ef0* state = &DAT_145a69250;
    wide->unk08 = zero;
    FUN_1426f0fb0(out, state);
    return out;
}
}   // namespace f4m_1413e9ef0
