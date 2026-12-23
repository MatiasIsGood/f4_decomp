// src/f4staging/f4blk_141430000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x141434af0
namespace f4m_141434af0 {
struct Variable_141434af0 {
    uint64_t type;
    uint64_t raw;
};
struct RefrOrInv_141434af0 {
    void* refr;
    void* extra;
    uint64_t f10;
};

struct Policy_141434af0 {
    virtual void v0();
    virtual bool IsValidHandle(uint32_t kind, uint64_t handle);
};

extern "C" {
    extern Policy_141434af0* DAT_14671e578;
    void FUN_1412c6570(RefrOrInv_141434af0* self);
    uint32_t FUN_1404de1a0(const Variable_141434af0* var);
    void** FUN_1426ef0f0(const Variable_141434af0* var);
    uint64_t FUN_1426ec110(void* obj);
    RefrOrInv_141434af0* FUN_1412c6590(RefrOrInv_141434af0* out, uint64_t handle);
    bool FUN_1412c6d60(const RefrOrInv_141434af0* self);
    extern Variable_141434af0 DAT_145a69250;
    extern uint32_t DAT_145a69260;
    extern void (*DAT_142bd23c0)();
    int FUN_142936bcc(void (*fn)());
    void FUN_1426f0fb0(Variable_141434af0* dst, const Variable_141434af0* src);
    void FUN_1426f0960(Variable_141434af0* var);
}

static __forceinline void ResetToEmpty_141434af0(Variable_141434af0& outResult) {
    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69260 |= 1;
        DAT_145a69250.type = 0;
        *reinterpret_cast<uint32_t*>(&DAT_145a69250.type) = 0;
        DAT_145a69250.raw = 0;
        FUN_142936bcc(reinterpret_cast<void (*)()>(&DAT_142bd23c0));
    }
    Variable_141434af0 temp;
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
// src: PC_PDB_2019 0x141434af0
bool CallStub_141434af0(
    Variable_141434af0& self,
    void (*fn)(void*, uint32_t, RefrOrInv_141434af0*),
    void* vm,
    uint32_t stackId,
    Variable_141434af0& outResult)
{
    bool ok = true;
    RefrOrInv_141434af0 obj;
    FUN_1412c6570(&obj);
    bool valid = (FUN_1404de1a0(&self) == 1);
    if (valid) {
        void* ptr = *FUN_1426ef0f0(&self);
        valid = ptr && DAT_14671e578->IsValidHandle(0x40, FUN_1426ec110(ptr));
    }
    if (valid) {
        void* ptr2 = *FUN_1426ef0f0(&self);
        if (ptr2) {
            RefrOrInv_141434af0 tmp;
            obj = *FUN_1412c6590(&tmp, FUN_1426ec110(ptr2));
        }
    }
    if (obj.refr || FUN_1412c6d60(&obj)) {
        fn(vm, stackId, &obj);
    } else {
        ok = false;
    }
    ResetToEmpty_141434af0(outResult);
    return ok;
}
}   // namespace f4m_141434af0

// @f4 0x141434c80
namespace f4m_141434c80 {
extern "C" int FUN_142936bcc(void (__cdecl* function)(void));
extern "C" char DAT_142bd23c0;
extern "C" uint32_t DAT_145a69260;
extern "C" void* FUN_14139fdd0(void* a, void* b, void* c, uint32_t d);
struct BSScriptVariable;
extern "C" void FUN_1426f0960(BSScriptVariable* value);

struct BSScriptVariable {
    union {
        uint64_t typeAndFlags;
        struct { uint32_t type; uint32_t pad; };
    };
    void* value;
    BSScriptVariable() { typeAndFlags = 0; type = 0; value = 0; }
    ~BSScriptVariable() { FUN_1426f0960(this); }
};

extern "C" void FUN_1426f0fb0(BSScriptVariable* target, const BSScriptVariable* source);
extern "C" BSScriptVariable DAT_145a69250;

bool FUN_141434c80(void* a,
                   void (__cdecl* callback)(void*, uint32_t, void*),
                   void* c, uint32_t d,
                   BSScriptVariable* result)
{
    bool found = true;
    void* target = FUN_14139fdd0(a, c, c, d);
    if (target != 0)
        callback(c, d, target);
    else
        found = false;

    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69260 |= 1;
        DAT_145a69250.typeAndFlags = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        FUN_142936bcc(reinterpret_cast<void (__cdecl*)(void)>(&DAT_142bd23c0));
    }

    BSScriptVariable empty;
    FUN_1426f0fb0(&empty, &DAT_145a69250);

    uint64_t tag = empty.typeAndFlags;
    uint64_t oldTag = result->typeAndFlags;
    result->typeAndFlags = tag;
    void* oldVal = result->value;
    empty.typeAndFlags = oldTag;
    void* val = empty.value;
    empty.value = oldVal;
    result->value = val;
    return found;
}
}   // namespace f4m_141434c80

// @f4 0x141434d60
namespace f4m_141434d60 {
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

bool FUN_141434d60(ItemSource* source, ItemCallback callback, void* extra, void* secondExtra, void* context, uint32_t argument,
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
}   // namespace f4m_141434d60

// @f4 0x141434e60
namespace f4m_141434e60 {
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

bool FUN_141434e60(ItemSource* source, ItemCallback callback, void* extra, uint32_t secondExtra, void* context, uint32_t argument,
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
}   // namespace f4m_141434e60

// @f4 0x141434f60
namespace f4m_141434f60 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_141434f60: looks up the item for a context and hands it to a callback with a pointer and a float extra; then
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

bool FUN_141434f60(ItemSource* source, ItemCallback callback, void* extra, float secondExtra, void* context, uint32_t argument,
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
}   // namespace f4m_141434f60
