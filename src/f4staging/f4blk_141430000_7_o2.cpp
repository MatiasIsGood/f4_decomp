// src/f4staging/f4blk_141430000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <utility>

// @f4 0x141437020
namespace f4m_141437020 {
struct Variable_141437020 {
    uint64_t type;
    uint64_t raw;
};

extern "C" {
    void* FUN_14139fdd0(const void* var, void* vm);
    extern Variable_141437020 DAT_145a69250;
    extern uint32_t DAT_145a69260;
    extern void (*DAT_142bd23c0)();
    int FUN_142936bcc(void (*fn)());
    void FUN_1426f0fb0(Variable_141437020* dst, const Variable_141437020* src);
    void FUN_1426f0960(Variable_141437020* var);
}

static __forceinline void ResetToEmpty_141437020(Variable_141437020& outResult) {
    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69260 |= 1;
        DAT_145a69250.type = 0;
        *reinterpret_cast<uint32_t*>(&DAT_145a69250.type) = 0;
        DAT_145a69250.raw = 0;
        FUN_142936bcc(reinterpret_cast<void (*)()>(&DAT_142bd23c0));
    }
    Variable_141437020 temp;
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
// src: PC_PDB_2019 0x141437020
bool CallStub_141437020(
    Variable_141437020& self,
    void (*fn)(void*, uint32_t, void*, void*, float, float, float, float, float, float, float, float, int32_t, float),
    void* a1,
    float a2,
    float a3,
    float a4,
    float a5,
    float a6,
    float a7,
    float a8,
    float a9,
    int32_t a10,
    float a11,
    void* vm,
    uint32_t stackId,
    Variable_141437020& outResult)
{
    bool ok = true;
    void* obj = FUN_14139fdd0(&self, vm);
    if (obj) {
        fn(vm, stackId, obj, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11);
    } else {
        ok = false;
    }
    ResetToEmpty_141437020(outResult);
    return ok;
}
}   // namespace f4m_141437020

// @f4 0x1414371b0
namespace f4m_1414371b0 {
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

typedef void (*NativeFunction1414371b0)(void* vm, uint32_t stackID, void* object, void* first, float second, float third, bool fourth);

// src: reasoned name (unpacks the object, calls the native function pointer with 4 more arguments, then resets the result to none)
bool CallNativeFunction_1414371b0(void* stack, NativeFunction1414371b0 function, void* first, float second, float third, bool fourth, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* object = FUN_14139fdd0(stack, vm);
    if (object)
        function(vm, stackID, object, first, second, third, fourth);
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
}   // namespace f4m_1414371b0

// @f4 0x1414372d0
namespace f4m_1414372d0 {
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, void* secondExtra);

Item* FUN_14139fdd0(ItemSource* source, void* context);

bool FUN_1414372d0(ItemSource* source, ItemCallback callback, void* extra, void* secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = FUN_14139fdd0(source, context);
    if (item)
        callback(context, argument, item, extra, secondExtra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_1414372d0

// @f4 0x1414373d0
namespace f4m_1414373d0 {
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
bool FUN_1414373d0(Context* context, Callback callback, void* extra, bool flag, void* target, uint32_t index, Variable* output)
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
}   // namespace f4m_1414373d0

// @f4 0x1414374d0
namespace f4m_1414374d0 {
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

typedef void (*NativeFunction1414374d0)(void* vm, uint32_t stackID, void* object, void* first, void* second, bool third, void* fourth);

// src: reasoned name (unpacks the object, calls the native function pointer with 4 more arguments, then resets the result to none)
bool CallNativeFunction_1414374d0(void* stack, NativeFunction1414374d0 function, void* first, void* second, bool third, void* fourth, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* object = FUN_14139fdd0(stack, vm);
    if (object)
        function(vm, stackID, object, first, second, third, fourth);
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
}   // namespace f4m_1414374d0

// @f4 0x1414375f0
namespace f4m_1414375f0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1414375f0: looks up the item for a context and hands it to a callback with a pointer and a float extra; then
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

Item* FUN_14139fdd0(ItemSource* source, void* context);

bool FUN_1414375f0(ItemSource* source, ItemCallback callback, void* extra, float secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = FUN_14139fdd0(source, context);
    if (item)
        callback(context, argument, item, extra, secondExtra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_1414375f0

// @f4 0x1414376f0
namespace f4m_1414376f0 {
struct Variable_1414376f0 {
    uint64_t type;
    uint64_t raw;
};
struct RefrOrInv_1414376f0 {
    void* refr;
    void* extra;
    uint64_t f10;
};

struct Policy_1414376f0 {
    virtual void v0();
    virtual bool IsValidHandle(uint32_t kind, uint64_t handle);
};

extern "C" {
    extern Policy_1414376f0* DAT_14671e578;
    void FUN_1412c6570(RefrOrInv_1414376f0* self);
    uint32_t FUN_1404de1a0(const Variable_1414376f0* var);
    void** FUN_1426ef0f0(const Variable_1414376f0* var);
    uint64_t FUN_1426ec110(void* obj);
    RefrOrInv_1414376f0* FUN_1412c6590(RefrOrInv_1414376f0* out, uint64_t handle);
    bool FUN_1412c6d60(const RefrOrInv_1414376f0* self);
    extern Variable_1414376f0 DAT_145a69250;
    extern uint32_t DAT_145a69260;
    extern void (*DAT_142bd23c0)();
    int FUN_142936bcc(void (*fn)());
    void FUN_1426f0fb0(Variable_1414376f0* dst, const Variable_1414376f0* src);
    void FUN_1426f0960(Variable_1414376f0* var);
}

static __forceinline void ResetToEmpty_1414376f0(Variable_1414376f0& outResult) {
    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69260 |= 1;
        DAT_145a69250.type = 0;
        *reinterpret_cast<uint32_t*>(&DAT_145a69250.type) = 0;
        DAT_145a69250.raw = 0;
        FUN_142936bcc(reinterpret_cast<void (*)()>(&DAT_142bd23c0));
    }
    Variable_1414376f0 temp;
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
// src: PC_PDB_2019 0x1414376f0
bool CallStub_1414376f0(
    Variable_1414376f0& self,
    void (*fn)(void*, uint32_t, RefrOrInv_1414376f0*, void*),
    void* a1,
    void* vm,
    uint32_t stackId,
    Variable_1414376f0& outResult)
{
    bool ok = true;
    RefrOrInv_1414376f0 obj;
    FUN_1412c6570(&obj);
    bool valid = (FUN_1404de1a0(&self) == 1);
    if (valid) {
        void* ptr = *FUN_1426ef0f0(&self);
        valid = ptr && DAT_14671e578->IsValidHandle(0x40, FUN_1426ec110(ptr));
    }
    if (valid) {
        void* ptr2 = *FUN_1426ef0f0(&self);
        if (ptr2) {
            RefrOrInv_1414376f0 tmp;
            obj = *FUN_1412c6590(&tmp, FUN_1426ec110(ptr2));
        }
    }
    if (obj.refr || FUN_1412c6d60(&obj)) {
        fn(vm, stackId, &obj, a1);
    } else {
        ok = false;
    }
    ResetToEmpty_1414376f0(outResult);
    return ok;
}
}   // namespace f4m_1414376f0

// @f4 0x141437880
namespace f4m_141437880 {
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, uint32_t secondExtra);

Item* FUN_14139fdd0(ItemSource* source, void* context);

bool FUN_141437880(ItemSource* source, ItemCallback callback, void* extra, uint32_t secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = FUN_14139fdd0(source, context);
    if (item)
        callback(context, argument, item, extra, secondExtra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_141437880

// @f4 0x141437980
namespace f4m_141437980 {
struct Variable_141437980 {
    uint64_t type;
    uint64_t raw;
};
struct RefrOrInv_141437980 {
    void* refr;
    void* extra;
    uint64_t f10;
};

struct Policy_141437980 {
    virtual void v0();
    virtual bool IsValidHandle(uint32_t kind, uint64_t handle);
};

extern "C" {
    extern Policy_141437980* DAT_14671e578;
    void FUN_1412c6570(RefrOrInv_141437980* self);
    uint32_t FUN_1404de1a0(const Variable_141437980* var);
    void** FUN_1426ef0f0(const Variable_141437980* var);
    uint64_t FUN_1426ec110(void* obj);
    RefrOrInv_141437980* FUN_1412c6590(RefrOrInv_141437980* out, uint64_t handle);
    bool FUN_1412c6d60(const RefrOrInv_141437980* self);
    extern Variable_141437980 DAT_145a69250;
    extern uint32_t DAT_145a69260;
    extern void (*DAT_142bd23c0)();
    int FUN_142936bcc(void (*fn)());
    void FUN_1426f0fb0(Variable_141437980* dst, const Variable_141437980* src);
    void FUN_1426f0960(Variable_141437980* var);
}

static __forceinline void ResetToEmpty_141437980(Variable_141437980& outResult) {
    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69260 |= 1;
        DAT_145a69250.type = 0;
        *reinterpret_cast<uint32_t*>(&DAT_145a69250.type) = 0;
        DAT_145a69250.raw = 0;
        FUN_142936bcc(reinterpret_cast<void (*)()>(&DAT_142bd23c0));
    }
    Variable_141437980 temp;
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
// src: PC_PDB_2019 0x141437980
bool CallStub_141437980(
    Variable_141437980& self,
    void (*fn)(void*, uint32_t, RefrOrInv_141437980*, bool),
    bool a1,
    void* vm,
    uint32_t stackId,
    Variable_141437980& outResult)
{
    bool ok = true;
    RefrOrInv_141437980 obj;
    FUN_1412c6570(&obj);
    bool valid = (FUN_1404de1a0(&self) == 1);
    if (valid) {
        void* ptr = *FUN_1426ef0f0(&self);
        valid = ptr && DAT_14671e578->IsValidHandle(0x40, FUN_1426ec110(ptr));
    }
    if (valid) {
        void* ptr2 = *FUN_1426ef0f0(&self);
        if (ptr2) {
            RefrOrInv_141437980 tmp;
            obj = *FUN_1412c6590(&tmp, FUN_1426ec110(ptr2));
        }
    }
    if (obj.refr || FUN_1412c6d60(&obj)) {
        fn(vm, stackId, &obj, a1);
    } else {
        ok = false;
    }
    ResetToEmpty_141437980(outResult);
    return ok;
}
}   // namespace f4m_141437980

// @f4 0x141437b20
namespace f4m_141437b20 {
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

Item* FUN_14139fdd0(ItemSource* source, void* context);

bool FUN_141437b20(ItemSource* source, ItemCallback callback, bool extra, void* context, uint32_t argument,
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
}   // namespace f4m_141437b20

// @f4 0x141437c00
namespace f4m_141437c00 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_141437c00: looks up the item for a context and hands it to a callback with two extra flags; then the script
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, bool extra, bool secondExtra);

Item* FUN_14139fdd0(ItemSource* source, void* context);

bool FUN_141437c00(ItemSource* source, ItemCallback callback, bool extra, bool secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = FUN_14139fdd0(source, context);
    if (item)
        callback(context, argument, item, extra, secondExtra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_141437c00

// @f4 0x141437e60
namespace f4m_141437e60 {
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
struct TypeInfo_141437e60
{
	TypeInfo_141437e60() {}
	explicit TypeInfo_141437e60(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_141437e60
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_141437e60(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_141437e60(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_141437e60() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_141437e60& operator=(Variable_141437e60&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo_141437e60 VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_14139fdd0(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool FUN_141437e60(Variable_14139e0e0& arSelf, bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable_141437e60& arRetValue)
{
	Actor* pSelf = FUN_14139fdd0(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_141437e60 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_141437e60

// @f4 0x141437f20
namespace f4m_141437f20 {
// The object the native function is bound to.
struct Self_141437f20;
// The native function's one argument; only passed on by reference here.
struct Param_141437f20;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_141437f20;
struct VirtualMachine_141437f20;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void FUN_1426f0960(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_141437f20
{
	TypeInfo_141437f20() {}
	explicit TypeInfo_141437f20(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_141437f20
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_141437f20(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_141437f20(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_141437f20() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_141437f20& operator=(Variable_141437f20&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_141437f20 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_14139fdd0(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool FUN_141437f20(Variable_141437f20& arSelf,
	bool (*apStub)(IVirtualMachine_141437f20*, unsigned int, Self_141437f20*, const Param_141437f20&), const Param_141437f20& p1,
	VirtualMachine_141437f20* apVM, unsigned int auiStackID, Variable_141437f20& arRetValue)
{
	Self_141437f20* pSelf = reinterpret_cast<Self_141437f20*>(FUN_14139fdd0(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_141437f20 kResult(apStub(reinterpret_cast<IVirtualMachine_141437f20*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_141437f20

// @f4 0x141437ff0
namespace f4m_141437ff0 {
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
struct VirtualMachine_141437ff0;

// The native function's two arguments; only passed on here.
struct Param1_141437ff0;
struct Param2_141437ff0;

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_141437ff0
{
	TypeInfo_141437ff0() {}
	explicit TypeInfo_141437ff0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_141437ff0
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_141437ff0(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_141437ff0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_141437ff0() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_141437ff0& operator=(Variable_141437ff0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_141437ff0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_14139fdd0(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a two-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it with the two arguments and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool FUN_141437ff0(Variable_14139e0e0& arSelf,
	bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*, Param1_141437ff0*, Param2_141437ff0*),
	Param1_141437ff0* p1, Param2_141437ff0* p2,
	VirtualMachine_141437ff0* apVM, unsigned int auiStackID, Variable_141437ff0& arRetValue)
{
	Actor* pSelf = FUN_14139fdd0(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_141437ff0 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf, p1, p2));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_141437ff0
