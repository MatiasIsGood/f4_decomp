// src/f4staging/f4blk_141430000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x1414360e0
namespace f4m_1414360e0 {
struct Variable_1414360e0 {
    uint64_t type;
    uint64_t raw;
};
struct RefrOrInv_1414360e0 {
    void* refr;
    void* extra;
    uint64_t f10;
};

struct Policy_1414360e0 {
    virtual void v0();
    virtual bool IsValidHandle(uint32_t kind, uint64_t handle);
};

extern "C" {
    extern Policy_1414360e0* DAT_14671e578;
    void FUN_1412c6570(RefrOrInv_1414360e0* self);
    uint32_t FUN_1404de1a0(const Variable_1414360e0* var);
    void** FUN_1426ef0f0(const Variable_1414360e0* var);
    uint64_t FUN_1426ec110(void* obj);
    RefrOrInv_1414360e0* FUN_1412c6590(RefrOrInv_1414360e0* out, uint64_t handle);
    bool FUN_1412c6d60(const RefrOrInv_1414360e0* self);
    extern Variable_1414360e0 DAT_145a69250;
    extern uint32_t DAT_145a69260;
    extern void (*DAT_142bd23c0)();
    int FUN_142936bcc(void (*fn)());
    void FUN_1426f0fb0(Variable_1414360e0* dst, const Variable_1414360e0* src);
    void FUN_1426f0960(Variable_1414360e0* var);
}

static __forceinline void ResetToEmpty_1414360e0(Variable_1414360e0& outResult) {
    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69260 |= 1;
        DAT_145a69250.type = 0;
        *reinterpret_cast<uint32_t*>(&DAT_145a69250.type) = 0;
        DAT_145a69250.raw = 0;
        FUN_142936bcc(reinterpret_cast<void (*)()>(&DAT_142bd23c0));
    }
    Variable_1414360e0 temp;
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
// src: PC_PDB_2019 0x1414360e0
bool CallStub_1414360e0(
    Variable_1414360e0& self,
    void (*fn)(void*, uint32_t, RefrOrInv_1414360e0*, void*, bool),
    void* a1,
    bool a2,
    void* vm,
    uint32_t stackId,
    Variable_1414360e0& outResult)
{
    bool ok = true;
    RefrOrInv_1414360e0 obj;
    FUN_1412c6570(&obj);
    bool valid = (FUN_1404de1a0(&self) == 1);
    if (valid) {
        void* ptr = *FUN_1426ef0f0(&self);
        valid = ptr && DAT_14671e578->IsValidHandle(0x40, FUN_1426ec110(ptr));
    }
    if (valid) {
        void* ptr2 = *FUN_1426ef0f0(&self);
        if (ptr2) {
            RefrOrInv_1414360e0 tmp;
            obj = *FUN_1412c6590(&tmp, FUN_1426ec110(ptr2));
        }
    }
    if (obj.refr || FUN_1412c6d60(&obj)) {
        fn(vm, stackId, &obj, a1, a2);
    } else {
        ok = false;
    }
    ResetToEmpty_1414360e0(outResult);
    return ok;
}
}   // namespace f4m_1414360e0

// @f4 0x141436280
namespace f4m_141436280 {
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

typedef void (*NativeFunction141436280)(void* vm, uint32_t stackID, void* object, void* first, void* second, bool third, void* fourth);

// src: reasoned name (unpacks the object, calls the native function pointer with 4 more arguments, then resets the result to none)
bool CallNativeFunction_141436280(void* stack, NativeFunction141436280 function, void* first, void* second, bool third, void* fourth, void* vm, uint32_t stackID, PapyrusVariable* result)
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
}   // namespace f4m_141436280

// @f4 0x1414363a0
namespace f4m_1414363a0 {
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
bool FUN_1414363a0(Context* context, Callback callback, void* extra, bool flag, void* target, uint32_t index, Variable* output)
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
}   // namespace f4m_1414363a0

// @f4 0x1414364a0
namespace f4m_1414364a0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1414364a0: looks up the item for a context and hands it to a callback with one extra value; then the script result is reset to a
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

bool FUN_1414364a0(ItemSource* source, ItemCallback callback, void* extra, void* context, uint32_t argument,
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
}   // namespace f4m_1414364a0

// @f4 0x141436580
namespace f4m_141436580 {
extern "C" {
void* FUN_14139fdd0(void* a, void* b);
void FUN_142936bcc(void* a);
void FUN_1426f0fb0(void* a, void* b);
void FUN_1426f0960(void* a);
}

extern char DAT_142bd23c0;

struct Node {
    union {
        void* head;
        uint32_t tag;
    };
    void* tail;
};

extern Node DAT_145a69250;
extern uint32_t DAT_145a69260;

typedef void (*Callback)(void*, uint32_t, void*, void*, void*);

bool FUN_141436580(void* a1, Callback cb, void* a3, void* a4, void* a5, uint32_t a6, Node* a7)
{
    bool ok = true;
    void* p = FUN_14139fdd0(a1, a5);
    if (p)
        cb(a5, a6, p, a3, a4);
    else
        ok = false;

    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.head = nullptr;
        DAT_145a69250.tag = 0;
        DAT_145a69250.tail = nullptr;
        FUN_142936bcc(&DAT_142bd23c0);
    }

    Node local;
    local.head = nullptr;
    local.tag = 0;
    local.tail = nullptr;
    FUN_1426f0fb0(&local, &DAT_145a69250);

    void* h = local.head;
    void* o = a7->head;
    void* o2 = a7->tail;
    a7->head = h;
    local.head = o;
    void* t = local.tail;
    local.tail = o2;
    a7->tail = t;
    FUN_1426f0960(&local);
    return ok;
}
}   // namespace f4m_141436580

// @f4 0x141436680
namespace f4m_141436680 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_141436680: looks up the item for a context and hands it to a callback with one extra value; then the script result is reset to a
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

bool FUN_141436680(ItemSource* source, ItemCallback callback, void* extra, void* context, uint32_t argument,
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
}   // namespace f4m_141436680

// @f4 0x141436760
namespace f4m_141436760 {
struct Variable_141436760 {
    uint64_t type;
    uint64_t raw;
};
struct RefrOrInv_141436760 {
    void* refr;
    void* extra;
    uint64_t f10;
};

struct Policy_141436760 {
    virtual void v0();
    virtual bool IsValidHandle(uint32_t kind, uint64_t handle);
};

extern "C" {
    extern Policy_141436760* DAT_14671e578;
    void FUN_1412c6570(RefrOrInv_141436760* self);
    uint32_t FUN_1404de1a0(const Variable_141436760* var);
    void** FUN_1426ef0f0(const Variable_141436760* var);
    uint64_t FUN_1426ec110(void* obj);
    RefrOrInv_141436760* FUN_1412c6590(RefrOrInv_141436760* out, uint64_t handle);
    bool FUN_1412c6d60(const RefrOrInv_141436760* self);
    extern Variable_141436760 DAT_145a69250;
    extern uint32_t DAT_145a69260;
    extern void (*DAT_142bd23c0)();
    int FUN_142936bcc(void (*fn)());
    void FUN_1426f0fb0(Variable_141436760* dst, const Variable_141436760* src);
    void FUN_1426f0960(Variable_141436760* var);
}

static __forceinline void ResetToEmpty_141436760(Variable_141436760& outResult) {
    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69260 |= 1;
        DAT_145a69250.type = 0;
        *reinterpret_cast<uint32_t*>(&DAT_145a69250.type) = 0;
        DAT_145a69250.raw = 0;
        FUN_142936bcc(reinterpret_cast<void (*)()>(&DAT_142bd23c0));
    }
    Variable_141436760 temp;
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
// src: PC_PDB_2019 0x141436760
bool CallStub_141436760(
    Variable_141436760& self,
    void (*fn)(void*, uint32_t, RefrOrInv_141436760*, void*),
    void* a1,
    void* vm,
    uint32_t stackId,
    Variable_141436760& outResult)
{
    bool ok = true;
    RefrOrInv_141436760 obj;
    FUN_1412c6570(&obj);
    bool valid = (FUN_1404de1a0(&self) == 1);
    if (valid) {
        void* ptr = *FUN_1426ef0f0(&self);
        valid = ptr && DAT_14671e578->IsValidHandle(0x40, FUN_1426ec110(ptr));
    }
    if (valid) {
        void* ptr2 = *FUN_1426ef0f0(&self);
        if (ptr2) {
            RefrOrInv_141436760 tmp;
            obj = *FUN_1412c6590(&tmp, FUN_1426ec110(ptr2));
        }
    }
    if (obj.refr || FUN_1412c6d60(&obj)) {
        fn(vm, stackId, &obj, a1);
    } else {
        ok = false;
    }
    ResetToEmpty_141436760(outResult);
    return ok;
}
}   // namespace f4m_141436760

// @f4 0x1414368f0
namespace f4m_1414368f0 {
struct Variable_1414368f0 {
    uint64_t type;
    uint64_t raw;
};
struct RefrOrInv_1414368f0 {
    void* refr;
    void* extra;
    uint64_t f10;
};

struct Policy_1414368f0 {
    virtual void v0();
    virtual bool IsValidHandle(uint32_t kind, uint64_t handle);
};

extern "C" {
    extern Policy_1414368f0* DAT_14671e578;
    void FUN_1412c6570(RefrOrInv_1414368f0* self);
    uint32_t FUN_1404de1a0(const Variable_1414368f0* var);
    void** FUN_1426ef0f0(const Variable_1414368f0* var);
    uint64_t FUN_1426ec110(void* obj);
    RefrOrInv_1414368f0* FUN_1412c6590(RefrOrInv_1414368f0* out, uint64_t handle);
    bool FUN_1412c6d60(const RefrOrInv_1414368f0* self);
    extern Variable_1414368f0 DAT_145a69250;
    extern uint32_t DAT_145a69260;
    extern void (*DAT_142bd23c0)();
    int FUN_142936bcc(void (*fn)());
    void FUN_1426f0fb0(Variable_1414368f0* dst, const Variable_1414368f0* src);
    void FUN_1426f0960(Variable_1414368f0* var);
}

static __forceinline void ResetToEmpty_1414368f0(Variable_1414368f0& outResult) {
    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69260 |= 1;
        DAT_145a69250.type = 0;
        *reinterpret_cast<uint32_t*>(&DAT_145a69250.type) = 0;
        DAT_145a69250.raw = 0;
        FUN_142936bcc(reinterpret_cast<void (*)()>(&DAT_142bd23c0));
    }
    Variable_1414368f0 temp;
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
// src: PC_PDB_2019 0x1414368f0
bool CallStub_1414368f0(
    Variable_1414368f0& self,
    void (*fn)(void*, uint32_t, RefrOrInv_1414368f0*, void*, bool),
    void* a1,
    bool a2,
    void* vm,
    uint32_t stackId,
    Variable_1414368f0& outResult)
{
    bool ok = true;
    RefrOrInv_1414368f0 obj;
    FUN_1412c6570(&obj);
    bool valid = (FUN_1404de1a0(&self) == 1);
    if (valid) {
        void* ptr = *FUN_1426ef0f0(&self);
        valid = ptr && DAT_14671e578->IsValidHandle(0x40, FUN_1426ec110(ptr));
    }
    if (valid) {
        void* ptr2 = *FUN_1426ef0f0(&self);
        if (ptr2) {
            RefrOrInv_1414368f0 tmp;
            obj = *FUN_1412c6590(&tmp, FUN_1426ec110(ptr2));
        }
    }
    if (obj.refr || FUN_1412c6d60(&obj)) {
        fn(vm, stackId, &obj, a1, a2);
    } else {
        ok = false;
    }
    ResetToEmpty_1414368f0(outResult);
    return ok;
}
}   // namespace f4m_1414368f0

// @f4 0x141436a90
namespace f4m_141436a90 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_141436a90: looks up the item for a context and hands it to a callback with one extra value; then the script result is reset to a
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

bool FUN_141436a90(ItemSource* source, ItemCallback callback, void* extra, void* context, uint32_t argument,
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
}   // namespace f4m_141436a90

// @f4 0x141436b70
namespace f4m_141436b70 {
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

bool FUN_141436b70(ItemSource* source, ItemCallback callback, void* extra, void* secondExtra, void* context, uint32_t argument,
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
}   // namespace f4m_141436b70

// @f4 0x141436c70
namespace f4m_141436c70 {
struct Variable_141436c70 {
    uint64_t type;
    uint64_t raw;
};
struct RefrOrInv_141436c70 {
    void* refr;
    void* extra;
    uint64_t f10;
};

struct Policy_141436c70 {
    virtual void v0();
    virtual bool IsValidHandle(uint32_t kind, uint64_t handle);
};

extern "C" {
    extern Policy_141436c70* DAT_14671e578;
    void FUN_1412c6570(RefrOrInv_141436c70* self);
    uint32_t FUN_1404de1a0(const Variable_141436c70* var);
    void** FUN_1426ef0f0(const Variable_141436c70* var);
    uint64_t FUN_1426ec110(void* obj);
    RefrOrInv_141436c70* FUN_1412c6590(RefrOrInv_141436c70* out, uint64_t handle);
    bool FUN_1412c6d60(const RefrOrInv_141436c70* self);
    extern Variable_141436c70 DAT_145a69250;
    extern uint32_t DAT_145a69260;
    extern void (*DAT_142bd23c0)();
    int FUN_142936bcc(void (*fn)());
    void FUN_1426f0fb0(Variable_141436c70* dst, const Variable_141436c70* src);
    void FUN_1426f0960(Variable_141436c70* var);
}

static __forceinline void ResetToEmpty_141436c70(Variable_141436c70& outResult) {
    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69260 |= 1;
        DAT_145a69250.type = 0;
        *reinterpret_cast<uint32_t*>(&DAT_145a69250.type) = 0;
        DAT_145a69250.raw = 0;
        FUN_142936bcc(reinterpret_cast<void (*)()>(&DAT_142bd23c0));
    }
    Variable_141436c70 temp;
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
// src: PC_PDB_2019 0x141436c70
bool CallStub_141436c70(
    Variable_141436c70& self,
    void (*fn)(void*, uint32_t, RefrOrInv_141436c70*, void*, bool),
    void* a1,
    bool a2,
    void* vm,
    uint32_t stackId,
    Variable_141436c70& outResult)
{
    bool ok = true;
    RefrOrInv_141436c70 obj;
    FUN_1412c6570(&obj);
    bool valid = (FUN_1404de1a0(&self) == 1);
    if (valid) {
        void* ptr = *FUN_1426ef0f0(&self);
        valid = ptr && DAT_14671e578->IsValidHandle(0x40, FUN_1426ec110(ptr));
    }
    if (valid) {
        void* ptr2 = *FUN_1426ef0f0(&self);
        if (ptr2) {
            RefrOrInv_141436c70 tmp;
            obj = *FUN_1412c6590(&tmp, FUN_1426ec110(ptr2));
        }
    }
    if (obj.refr || FUN_1412c6d60(&obj)) {
        fn(vm, stackId, &obj, a1, a2);
    } else {
        ok = false;
    }
    ResetToEmpty_141436c70(outResult);
    return ok;
}
}   // namespace f4m_141436c70

// @f4 0x141436e10
namespace f4m_141436e10 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_141436e10: looks up the item for a context and hands it to a callback with one extra value; then the script result is reset to a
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

bool FUN_141436e10(ItemSource* source, ItemCallback callback, void* extra, void* context, uint32_t argument,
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
}   // namespace f4m_141436e10

// @f4 0x141436ef0
namespace f4m_141436ef0 {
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

typedef void (*NativeFunction141436ef0)(void* vm, uint32_t stackID, void* object, void* first, void* second, float third, float fourth, float fifth);

// src: reasoned name (unpacks the object, calls the native function pointer with 5 more arguments, then resets the result to none)
bool CallNativeFunction_141436ef0(void* stack, NativeFunction141436ef0 function, void* first, void* second, float third, float fourth, float fifth, void* vm, uint32_t stackID, PapyrusVariable* result)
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
}   // namespace f4m_141436ef0
