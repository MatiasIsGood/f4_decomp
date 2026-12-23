// src/f4staging/f4blk_141430000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <utility>

// @f4 0x141435060
namespace f4m_141435060 {
struct Variable_141435060 {
    uint64_t type;
    uint64_t raw;
};

extern "C" {
    void* FUN_14139fdd0(const void* var, void* vm);
    extern Variable_141435060 DAT_145a69250;
    extern uint32_t DAT_145a69260;
    extern void (*DAT_142bd23c0)();
    int FUN_142936bcc(void (*fn)());
    void FUN_1426f0fb0(Variable_141435060* dst, const Variable_141435060* src);
    void FUN_1426f0960(Variable_141435060* var);
}

static __forceinline void ResetToEmpty_141435060(Variable_141435060& outResult) {
    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69260 |= 1;
        DAT_145a69250.type = 0;
        *reinterpret_cast<uint32_t*>(&DAT_145a69250.type) = 0;
        DAT_145a69250.raw = 0;
        FUN_142936bcc(reinterpret_cast<void (*)()>(&DAT_142bd23c0));
    }
    Variable_141435060 temp;
    temp.type = 0;
    *reinterpret_cast<uint32_t*>(&temp.type) = 0;
    temp.raw = 0;
    FUN_1426f0fb0(&temp, &DAT_145a69250);
    uint64_t t0 = outResult.type;
    outResult.type = temp.type;
    temp.type = t0;
    uint64_t t1 = temp.raw;
    temp.raw = outResult.raw;
    outResult.raw = t1;
    FUN_1426f0960(&temp);
}

// Unpacks self, invokes the native member function, and packs its return value into outResult.
// src: PC_PDB_2019 0x141435060
bool CallStub_141435060(
    Variable_141435060& self,
    void (*fn)(void*, uint32_t, void*, const void*, float, float, float, float, bool),
    const void* a1,
    float a2,
    float a3,
    float a4,
    float a5,
    bool a6,
    void* vm,
    uint32_t stackId,
    Variable_141435060& outResult)
{
    bool ok = true;
    void* obj = FUN_14139fdd0(&self, vm);
    if (obj) {
        fn(vm, stackId, obj, a1, a2, a3, a4, a5, a6);
    } else {
        ok = false;
    }
    ResetToEmpty_141435060(outResult);
    return ok;
}
}   // namespace f4m_141435060

// @f4 0x1414351a0
namespace f4m_1414351a0 {
struct Variable_1414351a0 {
    uint64_t type;
    uint64_t raw;
};

extern "C" {
    void* FUN_14139fdd0(const void* var, void* vm);
    extern Variable_1414351a0 DAT_145a69250;
    extern uint32_t DAT_145a69260;
    extern void (*DAT_142bd23c0)();
    int FUN_142936bcc(void (*fn)());
    void FUN_1426f0fb0(Variable_1414351a0* dst, const Variable_1414351a0* src);
    void FUN_1426f0960(Variable_1414351a0* var);
}

static __forceinline void ResetToEmpty_1414351a0(Variable_1414351a0& outResult) {
    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69260 |= 1;
        DAT_145a69250.type = 0;
        *reinterpret_cast<uint32_t*>(&DAT_145a69250.type) = 0;
        DAT_145a69250.raw = 0;
        FUN_142936bcc(reinterpret_cast<void (*)()>(&DAT_142bd23c0));
    }
    Variable_1414351a0 temp;
    temp.type = 0;
    *reinterpret_cast<uint32_t*>(&temp.type) = 0;
    temp.raw = 0;
    FUN_1426f0fb0(&temp, &DAT_145a69250);
    uint64_t t0 = outResult.type;
    outResult.type = temp.type;
    temp.type = t0;
    uint64_t t1 = temp.raw;
    temp.raw = outResult.raw;
    outResult.raw = t1;
    FUN_1426f0960(&temp);
}

// Unpacks self, invokes the native member function, and packs its return value into outResult.
// src: PC_PDB_2019 0x1414351a0
bool CallStub_1414351a0(
    Variable_1414351a0& self,
    void (*fn)(void*, uint32_t, void*, const void*, float, float, float, bool, bool),
    const void* a1,
    float a2,
    float a3,
    float a4,
    bool a5,
    bool a6,
    void* vm,
    uint32_t stackId,
    Variable_1414351a0& outResult)
{
    bool ok = true;
    void* obj = FUN_14139fdd0(&self, vm);
    if (obj) {
        fn(vm, stackId, obj, a1, a2, a3, a4, a5, a6);
    } else {
        ok = false;
    }
    ResetToEmpty_1414351a0(outResult);
    return ok;
}
}   // namespace f4m_1414351a0

// @f4 0x1414352e0
namespace f4m_1414352e0 {
struct Variable_1414352e0 {
    uint64_t type;
    uint64_t raw;
};
struct RefrOrInv_1414352e0 {
    void* refr;
    void* extra;
    uint64_t f10;
};

struct Policy_1414352e0 {
    virtual void v0();
    virtual bool IsValidHandle(uint32_t kind, uint64_t handle);
};

extern "C" {
    extern Policy_1414352e0* DAT_14671e578;
    void FUN_1412c6570(RefrOrInv_1414352e0* self);
    uint32_t FUN_1404de1a0(const Variable_1414352e0* var);
    void** FUN_1426ef0f0(const Variable_1414352e0* var);
    uint64_t FUN_1426ec110(void* obj);
    RefrOrInv_1414352e0* FUN_1412c6590(RefrOrInv_1414352e0* out, uint64_t handle);
    bool FUN_1412c6d60(const RefrOrInv_1414352e0* self);
    extern Variable_1414352e0 DAT_145a69250;
    extern uint32_t DAT_145a69260;
    extern void (*DAT_142bd23c0)();
    int FUN_142936bcc(void (*fn)());
    void FUN_1426f0fb0(Variable_1414352e0* dst, const Variable_1414352e0* src);
    void FUN_1426f0960(Variable_1414352e0* var);
}

static __forceinline void ResetToEmpty_1414352e0(Variable_1414352e0& outResult) {
    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69260 |= 1;
        DAT_145a69250.type = 0;
        *reinterpret_cast<uint32_t*>(&DAT_145a69250.type) = 0;
        DAT_145a69250.raw = 0;
        FUN_142936bcc(reinterpret_cast<void (*)()>(&DAT_142bd23c0));
    }
    Variable_1414352e0 temp;
    temp.type = 0;
    *reinterpret_cast<uint32_t*>(&temp.type) = 0;
    temp.raw = 0;
    FUN_1426f0fb0(&temp, &DAT_145a69250);
    uint64_t t0 = outResult.type;
    outResult.type = temp.type;
    temp.type = t0;
    uint64_t t1 = temp.raw;
    temp.raw = outResult.raw;
    outResult.raw = t1;
    FUN_1426f0960(&temp);
}

// Unpacks self, invokes the native member function, and packs its return value into outResult.
// src: PC_PDB_2019 0x1414352e0
bool CallStub_1414352e0(
    Variable_1414352e0& self,
    void (*fn)(void*, uint32_t, RefrOrInv_1414352e0*, const void*, void*),
    const void* a1,
    void* a2,
    void* vm,
    uint32_t stackId,
    Variable_1414352e0& outResult)
{
    bool ok = true;
    RefrOrInv_1414352e0 obj;
    FUN_1412c6570(&obj);
    bool valid = (FUN_1404de1a0(&self) == 1);
    if (valid) {
        void* ptr = *FUN_1426ef0f0(&self);
        valid = ptr && DAT_14671e578->IsValidHandle(0x40, FUN_1426ec110(ptr));
    }
    if (valid) {
        void* ptr2 = *FUN_1426ef0f0(&self);
        if (ptr2) {
            RefrOrInv_1414352e0 tmp;
            obj = *FUN_1412c6590(&tmp, FUN_1426ec110(ptr2));
        }
    }
    if (obj.refr || FUN_1412c6d60(&obj)) {
        fn(vm, stackId, &obj, a1, a2);
    } else {
        ok = false;
    }
    ResetToEmpty_1414352e0(outResult);
    return ok;
}
}   // namespace f4m_1414352e0

// @f4 0x141435480
namespace f4m_141435480 {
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
};

// A script variable: type descriptor and an eight byte value.
struct Variable {
    TypeDesc type;
    uint64_t data;

    Variable() : type(0) { data = 0; }
};

struct Context {
    uint64_t field_00;
};

typedef void (*Callback)(void* target, uint32_t index, void* found, void* extra, bool flag);

extern uint32_t DAT_145a69260;
extern Variable DAT_145a69250;
extern void DAT_142bd23c0();

void* FUN_14139fdd0(Context* context, void* target);
void FUN_1426f0fb0(Variable* variable, Variable* source);
void FUN_1426f0960(Variable* variable);
void FUN_142936bcc(void (*function)());

template <class T>
inline void Swap(T& left, T& right)
{
    T temp = left;
    left = right;
    right = temp;
}

// Looks up an entry, calls the callback when found, and returns a default-valued variable through the output.
bool FUN_141435480(Context* context, Callback callback, void* extra, bool flag, void* target, uint32_t index, Variable* output)
{
    bool found = true;
    void* entry = FUN_14139fdd0(context, target);
    if (entry) {
        callback(target, index, entry, extra, flag);
    } else {
        found = false;
    }
    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69260 |= 1;
        DAT_145a69250.type.raw = 0;
        DAT_145a69250.type.value.type = 0;
        DAT_145a69250.data = 0;
        FUN_142936bcc(DAT_142bd23c0);
    }
    Variable value;
    FUN_1426f0fb0(&value, &DAT_145a69250);
    Swap(value.type, output->type);
    Swap(value.data, output->data);
    FUN_1426f0960(&value);
    return found;
}
}   // namespace f4m_141435480

// @f4 0x141435580
namespace f4m_141435580 {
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
extern "C" void* FUN_14139fdd0(void* stack, void* vm);
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction141435580)(void* vm, uint32_t stackID, void* argument, uint32_t value);

// src: reasoned name (unpacks one argument, calls the native function pointer, then resets the result to none)
bool CallNativeFunction_141435580(void* stack, NativeFunction141435580 function, uint32_t value, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = FUN_14139fdd0(stack, vm);
    if (argument)
        function(vm, stackID, argument, value);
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
}   // namespace f4m_141435580

// @f4 0x141435660
namespace f4m_141435660 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_141435660: looks up the item for a context and hands it to a callback with one extra float; then the script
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, float extra);

Item* FUN_14139fdd0(ItemSource* source, void* context);

bool FUN_141435660(ItemSource* source, ItemCallback callback, float extra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = FUN_14139fdd0(source, context);
    if (item)
        callback(context, argument, item, extra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_141435660

// @f4 0x141435740
namespace f4m_141435740 {
// A two-word value: a type word whose low half is the kind, and the payload.
struct TypedValue {
    union {
        uint64_t raw;
        uint32_t kind;
    } type;
    void* payload;
};

typedef void (*TypedValueHandler)(void* context, uint32_t arg, void* entry, float x, float y);

extern TypedValue DAT_145a69250;   // the shared empty value
extern uint32_t DAT_145a69260;     // its initialization guard
void DAT_142bd23c0();              // destroys the empty value at exit
void* FUN_14139fdd0(void* owner, void* context);
int FUN_142936bcc(void (*func)());
void FUN_1426f0fb0(TypedValue* dest, const TypedValue* source);   // assigns a value
void FUN_1426f0960(TypedValue* value);                            // releases a value

// src: reasoned name (looks up the entry for a context, runs the handler on it, then resets the result to the empty value)
bool InvokeEntryHandlerAndResetResult_141435740(void* owner, TypedValueHandler handler, float x, float y, void* context, uint32_t arg, TypedValue* result)
{
    bool found = true;
    void* entry = FUN_14139fdd0(owner, context);
    if (entry) {
        handler(context, arg, entry, x, y);
    } else {
        found = false;
    }
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.type.raw = 0;
        DAT_145a69250.type.kind = 0;
        DAT_145a69250.payload = nullptr;
        FUN_142936bcc(DAT_142bd23c0);
    }
    TypedValue empty;
    empty.type.raw = 0;
    empty.type.kind = 0;
    empty.payload = nullptr;
    FUN_1426f0fb0(&empty, &DAT_145a69250);
    uint64_t previousType = result->type.raw;
    result->type.raw = empty.type.raw;
    empty.type.raw = previousType;
    void* emptyPayload = empty.payload;
    empty.payload = result->payload;
    result->payload = emptyPayload;
    FUN_1426f0960(&empty);
    return found;
}
}   // namespace f4m_141435740

// @f4 0x141435840
namespace f4m_141435840 {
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
extern "C" void* FUN_14139fdd0(void* stack, void* vm);
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction141435840)(void* vm, uint32_t stackID, void* object, float first, float second, float third);

// src: reasoned name (unpacks the object, calls the native function pointer with 3 more arguments, then resets the result to none)
bool CallNativeFunction_141435840(void* stack, NativeFunction141435840 function, float first, float second, float third, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* object = FUN_14139fdd0(stack, vm);
    if (object)
        function(vm, stackID, object, first, second, third);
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
}   // namespace f4m_141435840

// @f4 0x141435950
namespace f4m_141435950 {
struct Variable_141435950 {
    uint64_t type;
    uint64_t raw;
};

extern "C" {
    void* FUN_14139fdd0(const void* var, void* vm);
    extern Variable_141435950 DAT_145a69250;
    extern uint32_t DAT_145a69260;
    extern void (*DAT_142bd23c0)();
    int FUN_142936bcc(void (*fn)());
    void FUN_1426f0fb0(Variable_141435950* dst, const Variable_141435950* src);
    void FUN_1426f0960(Variable_141435950* var);
}

static __forceinline void ResetToEmpty_141435950(Variable_141435950& outResult) {
    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69260 |= 1;
        DAT_145a69250.type = 0;
        *reinterpret_cast<uint32_t*>(&DAT_145a69250.type) = 0;
        DAT_145a69250.raw = 0;
        FUN_142936bcc(reinterpret_cast<void (*)()>(&DAT_142bd23c0));
    }
    Variable_141435950 temp;
    temp.type = 0;
    *reinterpret_cast<uint32_t*>(&temp.type) = 0;
    temp.raw = 0;
    FUN_1426f0fb0(&temp, &DAT_145a69250);
    uint64_t t0 = outResult.type;
    outResult.type = temp.type;
    temp.type = t0;
    uint64_t t1 = temp.raw;
    temp.raw = outResult.raw;
    outResult.raw = t1;
    FUN_1426f0960(&temp);
}

// Unpacks self, invokes the native member function, and packs its return value into outResult.
// src: PC_PDB_2019 0x141435950
bool CallStub_141435950(
    Variable_141435950& self,
    void (*fn)(void*, uint32_t, void*, float, float, float, float, float, float, float, float),
    float a1,
    float a2,
    float a3,
    float a4,
    float a5,
    float a6,
    float a7,
    float a8,
    void* vm,
    uint32_t stackId,
    Variable_141435950& outResult)
{
    bool ok = true;
    void* obj = FUN_14139fdd0(&self, vm);
    if (obj) {
        fn(vm, stackId, obj, a1, a2, a3, a4, a5, a6, a7, a8);
    } else {
        ok = false;
    }
    ResetToEmpty_141435950(outResult);
    return ok;
}
}   // namespace f4m_141435950

// @f4 0x141435ab0
namespace f4m_141435ab0 {
extern "C" unsigned __int64 DAT_145a69250;
extern "C" unsigned __int64 DAT_145a69258;
extern "C" unsigned DAT_145a69260;

struct ScriptVariable {
    unsigned __int64 uData;
    unsigned __int64 uiValue;
};

typedef void (__fastcall *StubFn)(void*, unsigned int, void*,
    float, float, float, float, float, float, float, float, float);

extern "C" void* FUN_14139fdd0(void*, void*);
extern "C" void FUN_1426f0fb0(void*, void*);
extern "C" void FUN_1426f0960(void*);
extern "C" void FUN_142bd23c0(void);
extern "C" __int64 FUN_142936bcc(void (*)(void));

bool FUN_141435ab0(
    ScriptVariable* arSelf, StubFn apStub,
    float p1, float p2, float p3, float p4, float p5,
    float p6, float p7, float p8, float p9,
    void* apVM, unsigned int auiStackID, ScriptVariable* arRetValue)
{
    bool ok = true;
    void* object = FUN_14139fdd0(arSelf, apVM);
    if (object != nullptr)
        apStub(apVM, auiStackID, object, p1, p2, p3, p4, p5, p6, p7, p8, p9);
    else
        ok = false;

    if ((DAT_145a69260 & 1) == 0)
    {
        DAT_145a69250 = 0;
        *(unsigned*)&DAT_145a69250 = 0;
        DAT_145a69258 = 0;
        DAT_145a69260 = DAT_145a69260 | 1;
        FUN_142936bcc(FUN_142bd23c0);
    }

    ScriptVariable tmp;
    tmp.uData = 0;
    *(unsigned*)&tmp.uData = 0;
    tmp.uiValue = 0;
    FUN_1426f0fb0(&tmp, &DAT_145a69250);

    unsigned __int64 savedUData = arRetValue->uData;
    arRetValue->uData = tmp.uData;
    unsigned __int64 savedValue = arRetValue->uiValue;
    tmp.uData = savedUData;
    unsigned __int64 oldValue = tmp.uiValue;
    tmp.uiValue = savedValue;
    arRetValue->uiValue = oldValue;
    FUN_1426f0960(&tmp);

    return ok;
}
}   // namespace f4m_141435ab0

// @f4 0x141435c20
namespace f4m_141435c20 {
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
extern "C" void* FUN_14139fdd0(void* stack, void* vm);
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction141435c20)(void* vm, uint32_t stackID, void* object, float first, float second, void* third, bool fourth, bool fifth);

// src: reasoned name (unpacks the object, calls the native function pointer with 5 more arguments, then resets the result to none)
bool CallNativeFunction_141435c20(void* stack, NativeFunction141435c20 function, float first, float second, void* third, bool fourth, bool fifth, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* object = FUN_14139fdd0(stack, vm);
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
}   // namespace f4m_141435c20

// @f4 0x141435d50
namespace f4m_141435d50 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_141435d50: looks up the item for a context and hands it to a callback with one extra value; then the script result is reset to a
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra);

Item* FUN_14139fdd0(ItemSource* source, void* context);

bool FUN_141435d50(ItemSource* source, ItemCallback callback, void* extra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = FUN_14139fdd0(source, context);
    if (item)
        callback(context, argument, item, extra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_141435d50

// @f4 0x141435e30
namespace f4m_141435e30 {
// The exit handler that registers a static value's destructor.
extern "C" int FUN_142936bcc(void (__cdecl* function)(void));

// The destructor thunk and one-time guard that belong to the shared default value.
extern "C" char DAT_142bd23c0;
extern "C" uint32_t DAT_145a69260;

// A 16-byte script value: an 8-byte type tag and an 8-byte payload holding an
// object, an array, a number or a string.  src: reasoned name (BSScript value)
struct BSScriptVariable {
    union {
        uint64_t typeAndFlags;   // +0x00  the whole tag, padding included
        struct {
            uint32_t type;   // +0x00  value type plus flag bits
            uint32_t pad;    // +0x04
        };
    };
    void* value;   // +0x08  the payload

    // An unset value.
    BSScriptVariable() {
        typeAndFlags = 0;
        type = 0;
        value = 0;
    }

    // Copies the two words without touching the payload's reference count.
    BSScriptVariable(const BSScriptVariable& other) : typeAndFlags(other.typeAndFlags), value(other.value) {}

    BSScriptVariable& operator=(const BSScriptVariable& other) {
        typeAndFlags = other.typeAndFlags;
        value = other.value;
        return *this;
    }
};

// The process-wide empty value the VM hands out when nothing else applies.
extern "C" BSScriptVariable DAT_145a69250;

// Copies one script value, with the reference counting its type needs.
extern "C" void FUN_1426f0fb0(BSScriptVariable* target, const BSScriptVariable* source);

// Releases the payload of one script value.
extern "C" void FUN_1426f0960(BSScriptVariable* self);

// Looks a handle up in the owner's tables and returns the object behind it.
extern "C" void* FUN_14139fdd0(void* owner, void* handle);

// The callback the owner runs once the handle resolves.
typedef void (__cdecl* ScriptCallback)(void* handle, int32_t index, void* object, void* context, uint32_t flags);

// Resolves a handle and lets the owner run its callback on the object.  The
// result receives the shared empty value either way; the return value says
// whether the handle resolved.
bool FUN_141435e30(void* owner, ScriptCallback callback, void* context, uint32_t flags,
                   void* handle, int32_t index, BSScriptVariable* result)
{
    bool found = true;
    void* object = FUN_14139fdd0(owner, handle);
    if (object != 0) {
        callback(handle, index, object, context, flags);
    } else {
        found = false;
    }

    // The shared empty value has a destructor, so it is built and registered
    // with the exit handler the first time any caller needs it.
    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69260 |= 1;
        DAT_145a69250.typeAndFlags = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        FUN_142936bcc(reinterpret_cast<void (__cdecl*)(void)>(&DAT_142bd23c0));
    }

    // Start from the empty value and exchange it with the caller's result, so
    // the caller's previous contents are released below.
    BSScriptVariable value;
    FUN_1426f0fb0(&value, &DAT_145a69250);
    std::swap(result->typeAndFlags, value.typeAndFlags);
    std::swap(value.value, result->value);
    FUN_1426f0960(&value);
    return found;
}
}   // namespace f4m_141435e30

// @f4 0x141435f30
namespace f4m_141435f30 {
struct Variable_141435f30 {
    uint64_t type;
    uint64_t raw;
};
struct RefrOrInv_141435f30 {
    void* refr;
    void* extra;
    uint64_t f10;
};

struct Policy_141435f30 {
    virtual void v0();
    virtual bool IsValidHandle(uint32_t kind, uint64_t handle);
};

extern "C" {
    extern Policy_141435f30* DAT_14671e578;
    void FUN_1412c6570(RefrOrInv_141435f30* self);
    uint32_t FUN_1404de1a0(const Variable_141435f30* var);
    void** FUN_1426ef0f0(const Variable_141435f30* var);
    uint64_t FUN_1426ec110(void* obj);
    RefrOrInv_141435f30* FUN_1412c6590(RefrOrInv_141435f30* out, uint64_t handle);
    bool FUN_1412c6d60(const RefrOrInv_141435f30* self);
    extern Variable_141435f30 DAT_145a69250;
    extern uint32_t DAT_145a69260;
    extern void (*DAT_142bd23c0)();
    int FUN_142936bcc(void (*fn)());
    void FUN_1426f0fb0(Variable_141435f30* dst, const Variable_141435f30* src);
    void FUN_1426f0960(Variable_141435f30* var);
}

static __forceinline void ResetToEmpty_141435f30(Variable_141435f30& outResult) {
    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69260 |= 1;
        DAT_145a69250.type = 0;
        *reinterpret_cast<uint32_t*>(&DAT_145a69250.type) = 0;
        DAT_145a69250.raw = 0;
        FUN_142936bcc(reinterpret_cast<void (*)()>(&DAT_142bd23c0));
    }
    Variable_141435f30 temp;
    temp.type = 0;
    *reinterpret_cast<uint32_t*>(&temp.type) = 0;
    temp.raw = 0;
    FUN_1426f0fb0(&temp, &DAT_145a69250);
    uint64_t t0 = outResult.type;
    outResult.type = temp.type;
    temp.type = t0;
    uint64_t t1 = temp.raw;
    temp.raw = outResult.raw;
    outResult.raw = t1;
    FUN_1426f0960(&temp);
}

// Unpacks self, invokes the native member function, and packs its return value into outResult.
// src: PC_PDB_2019 0x141435f30
bool CallStub_141435f30(
    Variable_141435f30& self,
    void (*fn)(void*, uint32_t, RefrOrInv_141435f30*, void*, float),
    void* a1,
    float a2,
    void* vm,
    uint32_t stackId,
    Variable_141435f30& outResult)
{
    bool ok = true;
    RefrOrInv_141435f30 obj;
    FUN_1412c6570(&obj);
    bool valid = (FUN_1404de1a0(&self) == 1);
    if (valid) {
        void* ptr = *FUN_1426ef0f0(&self);
        valid = ptr && DAT_14671e578->IsValidHandle(0x40, FUN_1426ec110(ptr));
    }
    if (valid) {
        void* ptr2 = *FUN_1426ef0f0(&self);
        if (ptr2) {
            RefrOrInv_141435f30 tmp;
            obj = *FUN_1412c6590(&tmp, FUN_1426ec110(ptr2));
        }
    }
    if (obj.refr || FUN_1412c6d60(&obj)) {
        fn(vm, stackId, &obj, a1, a2);
    } else {
        ok = false;
    }
    ResetToEmpty_141435f30(outResult);
    return ok;
}
}   // namespace f4m_141435f30
