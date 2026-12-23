// src/f4staging/f4blk_1413b0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "BSFixedString.h"

// @f4 0x1413bd040
namespace f4m_1413bd040 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int32_t*);
void FUN_141b0f2e0(MemoryManager*, void*, bool);

struct StringHandle
{
    const char* text;
};

struct ScriptObject
{
    const void* dispatch;
    uint32_t references;
    StringHandle name;

    ScriptObject* FUN_1413bd040(uint32_t deletionFlags);
};

void FUN_141b41e60(StringHandle*);
void FUN_14270a140(ScriptObject*);

ScriptObject* ScriptObject::FUN_1413bd040(uint32_t deletionFlags)
{
    FUN_141b41e60(&name);
    FUN_14270a140(this);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413bd040

// @f4 0x1413bd0b0
namespace f4m_1413bd0b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413bd0b0(void* apArg1, int apArg2)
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
}   // namespace f4m_1413bd0b0

// @f4 0x1413bd110
namespace f4m_1413bd110 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413bd110(void* apArg1, int apArg2)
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
}   // namespace f4m_1413bd110

// @f4 0x1413bd170
namespace f4m_1413bd170 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413bd170(void* apArg1, int apArg2)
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
}   // namespace f4m_1413bd170

// @f4 0x1413bd1d0
namespace f4m_1413bd1d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413bd1d0(void* apArg1, int apArg2)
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
}   // namespace f4m_1413bd1d0

// @f4 0x1413bd230
namespace f4m_1413bd230 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct NativeFunction;
void FUN_14270dc70(NativeFunction* function);

struct NativeFunction
{
    NativeFunction* FUN_1413bd230(uint32_t deletionFlags);
};

NativeFunction* NativeFunction::FUN_1413bd230(uint32_t deletionFlags)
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
}   // namespace f4m_1413bd230

// @f4 0x1413bd290
namespace f4m_1413bd290 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413bd290(void* apArg1, int apArg2)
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
}   // namespace f4m_1413bd290

// @f4 0x1413bd2f0
namespace f4m_1413bd2f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413bd2f0(void* apArg1, int apArg2)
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
}   // namespace f4m_1413bd2f0

// @f4 0x1413bd350
namespace f4m_1413bd350 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413bd350(void* apArg1, int apArg2)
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
}   // namespace f4m_1413bd350

// @f4 0x1413bd3b0
namespace f4m_1413bd3b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413bd3b0(void* apArg1, int apArg2)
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
}   // namespace f4m_1413bd3b0

// @f4 0x1413bd410
namespace f4m_1413bd410 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413bd410(void* apArg1, int apArg2)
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
}   // namespace f4m_1413bd410

// @f4 0x1413bd470
namespace f4m_1413bd470 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142d2a2a8[];
extern unsigned char DAT_142d9be88[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_1413bd470(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d9be88;
    if (apArg1->m18 != 0)
    {
        Object2* value = apArg1->m18;
        if (_InterlockedDecrement((long*)&apArg1->m18->m8) == 0)
        {
            value->vf0(1);
        }
    }
    apArg1->m0 = DAT_142d2a2a8;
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
}   // namespace f4m_1413bd470

// @f4 0x1413bd4f0
namespace f4m_1413bd4f0 {
// A value's type: a small type code, or a pointer to a complex type.
union TypeInfo_1413bd4f0
{
    TypeInfo_1413bd4f0() {}
    TypeInfo_1413bd4f0(uint32_t code)
    {
        raw = 0;
        this->code = code;
    }

    uint32_t code;
    uint64_t raw;
};

struct Variable_1413bd4f0
{
    void FUN_1426ef070(void* text); // stores a string
    void FUN_1426f0960();           // destructor

    TypeInfo_1413bd4f0 type;  // 0x00
    uint64_t           value; // 0x08
};

template <class T>
inline void Swap_1413bd4f0(T& left, T& right)
{
    T temp = left;
    left = right;
    right = temp;
}

struct Name_1413bd4f0
{
    uint64_t unk00;
};

void FUN_141b41e60(Name_1413bd4f0* name); // destructor

typedef void* (*Getter_1413bd4f0)(Name_1413bd4f0* name, void* object, uint32_t index, uint32_t unk);

struct Owner_1413bd4f0
{
    bool FUN_1413bd4f0(Getter_1413bd4f0 getter, void* object, uint32_t index, Variable_1413bd4f0* result);
};

// Calls the getter and returns its text as a string variable.
bool Owner_1413bd4f0::FUN_1413bd4f0(Getter_1413bd4f0 getter, void* object, uint32_t index, Variable_1413bd4f0* result)
{
    Name_1413bd4f0 name;
    void* text = getter(&name, object, index, 0);
    Variable_1413bd4f0 variable;
    variable.type = TypeInfo_1413bd4f0(2);
    variable.value = 0;
    variable.FUN_1426ef070(text);
    Swap_1413bd4f0(variable.type, result->type);
    Swap_1413bd4f0(variable.value, result->value);
    variable.FUN_1426f0960();
    FUN_141b41e60(&name);
    return true;
}
}   // namespace f4m_1413bd4f0

// @f4 0x1413bd580
namespace f4m_1413bd580 {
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
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413bd580)(void* vm, uint32_t stackID, void* base, void* first, uint32_t second);

// src: reasoned name (calls the static native function pointer with no base object and two arguments, then resets the result to none)
bool CallNativeFunction_1413bd580(void* stack, NativeFunction1413bd580 function, void* first, uint32_t second, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first, second);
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
    return true;
}
}   // namespace f4m_1413bd580

// @f4 0x1413bd630
namespace f4m_1413bd630 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1413bd630: calls a callback that takes no item, with two extra values; then the script result is reset to a copy
// of the empty value (a static built on first use). Always returns true.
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

bool FUN_1413bd630(ItemSource*, ItemCallback callback, void* extra, void* secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    callback(context, argument, 0, extra, secondExtra);
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return true;
}
}   // namespace f4m_1413bd630

// @f4 0x1413bd6e0
namespace f4m_1413bd6e0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1413bd6e0: calls a callback that takes no item, with one extra value; then the script result is reset to a
// copy of the empty value (a static built on first use). Always returns true.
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

bool FUN_1413bd6e0(ItemSource*, ItemCallback callback, void* extra, void* context, uint32_t argument,
                   Variable* result)
{
    callback(context, argument, 0, extra);
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return true;
}
}   // namespace f4m_1413bd6e0

// @f4 0x1413bd790
namespace f4m_1413bd790 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1413bd790: calls a callback that takes no item, with one extra value; then the script result is reset to a
// copy of the empty value (a static built on first use). Always returns true.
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

bool FUN_1413bd790(ItemSource*, ItemCallback callback, void* extra, void* context, uint32_t argument,
                   Variable* result)
{
    callback(context, argument, 0, extra);
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return true;
}
}   // namespace f4m_1413bd790

// @f4 0x1413bd840
namespace f4m_1413bd840 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1413bd840: calls a callback that takes no item, with one extra value; then the script result is reset to a
// copy of the empty value (a static built on first use). Always returns true.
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

bool FUN_1413bd840(ItemSource*, ItemCallback callback, void* extra, void* context, uint32_t argument,
                   Variable* result)
{
    callback(context, argument, 0, extra);
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return true;
}
}   // namespace f4m_1413bd840

// @f4 0x1413bd8f0
namespace f4m_1413bd8f0 {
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
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413bd8f0)(void* vm, uint32_t stackID, void* base, bool first);

// src: reasoned name (calls the static native function pointer with no base object and one argument, then resets the result to none)
bool CallNativeFunction_1413bd8f0(void* stack, NativeFunction1413bd8f0 function, bool first, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first);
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
    return true;
}
}   // namespace f4m_1413bd8f0

// @f4 0x1413bda40
namespace f4m_1413bda40 {
// src: PC_PDB_2019 0x1413bda40
typedef bool (*StubFn)(void*, unsigned int, void*, BSFixedString const&, BSFixedString const&, unsigned int);
namespace BSScript { class Variable; }
bool FUN_1413bda40(void*, StubFn, BSFixedString const&, BSFixedString const&, unsigned int, void*, unsigned int, BSScript::Variable&);
namespace BSScript {
class TypeInfo {
public:
    union { unsigned __int64 raw; struct { unsigned int type; unsigned int reserved; }; };
    enum RawType { RT_Int = 5 };
    RawType GetRawType() const;
};
class Variable {
public:
    TypeInfo VarType;
    unsigned __int64 uiValue;
private:
    void Cleanup();
    friend bool f4m_1413bda40::FUN_1413bda40(void*, StubFn, BSFixedString const&, BSFixedString const&, unsigned int, void*, unsigned int, BSScript::Variable&);
};
}
bool FUN_1413bda40(void* formal, StubFn apStub, BSFixedString const& p1,
    BSFixedString const& p2, unsigned int p3, void* apVM, unsigned int auiStackID,
    BSScript::Variable& arRetValue)
{
    bool b = apStub(apVM, auiStackID, 0, p1, p2, p3);
    BSScript::TypeInfo ti;
    ti.raw = 0;
    ti.type = BSScript::TypeInfo::RT_Int;
    BSScript::Variable var;
    var.VarType = ti;
    var.uiValue = 0;
    unsigned __int64 result = (var.VarType.GetRawType() == BSScript::TypeInfo::RT_Int)
                            ? (b ? 1 : 0) : var.uiValue;
    unsigned __int64 oldType = arRetValue.VarType.raw;
    arRetValue.VarType.raw = var.VarType.raw;
    unsigned __int64 oldValue = arRetValue.uiValue;
    var.VarType.raw = oldType;
    var.uiValue = oldValue;
    arRetValue.uiValue = result;
    var.Cleanup();
    return true;
}
}   // namespace f4m_1413bda40

// @f4 0x1413bdaf0
namespace f4m_1413bdaf0 {
struct Ret {
    void* m_value;
};

extern "C" void* FUN_1426ef0f0();
void* FUN_1413bdaf0() { return *(void**)((char*)FUN_1426ef0f0() + 0x0); }
}   // namespace f4m_1413bdaf0

// @f4 0x1413bdb10
namespace f4m_1413bdb10 {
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
void* FUN_1413bdb10(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1412c7e30(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x50u, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x50u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413bdb10

// @f4 0x1413bdbd0
namespace f4m_1413bdbd0 {
struct BSStringPool {
    struct Entry; // src: PDB 1.10.155
};

struct BSStringT_char_1024 { // src: PDB 1.10.155
    char buffer[1024];
    char* pString;
    unsigned int sLen;
    unsigned int sMaxLen;
};

struct CachedErrorMessageImpl_lambda_65ce { // src: PDB 1.10.155
    void* vtable;
    BSStringPool::Entry** Functor; // src: PDB 1.10.155 (offset 0x8, double pointer)
    BSFixedString sCachedValue; // src: PDB 1.10.155 (offset 0x10)
};

// Callee declarations
extern "C" void FUN_141b41d40(BSFixedString* dest, const void* src);
extern "C" void FUN_141b41e70(BSFixedString* dest, const char* src);
extern "C" void FUN_141b41ed0(BSFixedString* dest, const BSFixedString* src);
extern "C" BSStringPool::Entry* FUN_141b41fe0(BSStringPool::Entry* str);
extern "C" void FUN_140550b00(BSStringT_char_1024* dest, const char* format, BSStringPool::Entry* arg);
extern "C" __int64 FUN_142936bcc(void (*func)(void));
extern "C" void FUN_142b57d10(void);

// Globals (from DECLS.txt)
extern const unsigned char DAT_142c4bb83[];
extern const char DAT_142d9c060[];
extern unsigned __int64 DAT_1458d4170;
extern unsigned int DAT_1458d4178;

// FUN_1413bdbd0: GetErrorMsg // src: PDB 1.10.155
void FUN_1413bdbd0(CachedErrorMessageImpl_lambda_65ce* self, BSFixedString* arMessage) {
    const char* pString = (char*)&DAT_142c4bb83;

    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1u;
        FUN_141b41d40((BSFixedString*)&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }

    if (self->sCachedValue.pData == (void*)DAT_1458d4170) {
        BSStringT_char_1024 v6;
        v6.pString = nullptr;
        v6.sLen = 0u;

        BSStringPool::Entry* pTypeName = *self->Functor;
        BSStringPool::Entry* v5 = FUN_141b41fe0(pTypeName);
        FUN_140550b00(&v6, DAT_142d9c060, v5);

        if (v6.pString != nullptr)
            pString = v6.pString;

        FUN_141b41e70(&self->sCachedValue, pString);
    }

    FUN_141b41ed0(arMessage, &self->sCachedValue);
}
}   // namespace f4m_1413bdbd0

// @f4 0x1413bdca0
namespace f4m_1413bdca0 {
struct BSStringPool {
    struct Entry; // src: PDB 1.10.155
};

struct BSStringT_char_1024 { // src: PDB 1.10.155
    char buffer[1024];
    char* pString;
    unsigned int sLen;
    unsigned int sMaxLen;
};

struct CachedErrorMessageImpl_lambda_65ce { // src: PDB 1.10.155
    void* vtable;
    BSStringPool::Entry** Functor; // src: PDB 1.10.155 (offset 0x8, double pointer)
    BSFixedString sCachedValue; // src: PDB 1.10.155 (offset 0x10)
};

// Callee declarations
extern "C" void FUN_141b41d40(BSFixedString* dest, const void* src);
extern "C" void FUN_141b41e70(BSFixedString* dest, const char* src);
extern "C" void FUN_141b41ed0(BSFixedString* dest, const BSFixedString* src);
extern "C" BSStringPool::Entry* FUN_141b41fe0(BSStringPool::Entry* str);
extern "C" void FUN_140550b00(BSStringT_char_1024* dest, const char* format, BSStringPool::Entry* arg);
extern "C" __int64 FUN_142936bcc(void (*func)(void));
extern "C" void FUN_142b57d10(void);

// Globals (from DECLS.txt)
extern const unsigned char DAT_142c4bb83[];
extern const char DAT_142d9c028[];
extern unsigned __int64 DAT_1458d4170;
extern unsigned int DAT_1458d4178;

// FUN_1413bdca0: GetErrorMsg // src: PDB 1.10.155
void FUN_1413bdca0(CachedErrorMessageImpl_lambda_65ce* self, BSFixedString* arMessage) {
    const char* pString = (char*)&DAT_142c4bb83;

    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1u;
        FUN_141b41d40((BSFixedString*)&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }

    if (self->sCachedValue.pData == (void*)DAT_1458d4170) {
        BSStringT_char_1024 v6;
        v6.pString = nullptr;
        v6.sLen = 0u;

        BSStringPool::Entry* pTypeName = *self->Functor;
        BSStringPool::Entry* v5 = FUN_141b41fe0(pTypeName);
        FUN_140550b00(&v6, DAT_142d9c028, v5);

        if (v6.pString != nullptr)
            pString = v6.pString;

        FUN_141b41e70(&self->sCachedValue, pString);
    }

    FUN_141b41ed0(arMessage, &self->sCachedValue);
}
}   // namespace f4m_1413bdca0

// @f4 0x1413bdd70
namespace f4m_1413bdd70 {
char* FUN_142704060(char*, char*, uint32_t, uint32_t);
char* FUN_1426ef0f0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_1413bdd70(char* arg0, uint32_t arg1, uint32_t arg2)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x38));
    if (arg1 < value1) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        char* result3 = FUN_142704060(value2, arg0, arg1, arg2);
        char* result4 = FUN_1426ef0f0(result3);
        char* value5 = *reinterpret_cast<char**>(result4);
        return value5;
    }
    return 0;
}
}   // namespace f4m_1413bdd70

// @f4 0x1413bddb0
namespace f4m_1413bddb0 {
// Looks up element a_index (when in range) through FUN_142704060 and passes the result with a_arg to
// FUN_1413bdb10; out-of-range indices give null.

struct ElementTable;

void* FUN_142704060(void* a_owner, ElementTable* a_table, uint32_t a_index, uint32_t a_flags);
void* FUN_1413bdb10(void* a_element, void* a_arg);

struct ElementTable
{
	void* FUN_1413bddb0(uint32_t a_index, uint32_t a_flags, void* a_arg);

	void* owner;      // 00
	uint64_t unk08;   // 08
	uint64_t unk10;   // 10
	uint64_t unk18;   // 18
	uint64_t unk20;   // 20
	uint64_t unk28;   // 28
	uint64_t unk30;   // 30
	uint32_t count;   // 38
};

void* ElementTable::FUN_1413bddb0(uint32_t a_index, uint32_t a_flags, void* a_arg)
{
	if (a_index < count)
		return FUN_1413bdb10(FUN_142704060(owner, this, a_index, a_flags), a_arg);
	return 0;
}
}   // namespace f4m_1413bddb0

// @f4 0x1413bddf0
namespace f4m_1413bddf0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413bddf0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413bddf0

// @f4 0x1413bde00
namespace f4m_1413bde00 {
struct Object_1413bde00
{
    bool FUN_1413bde00() const;

    uint8_t unk00[0x50];
    void*   unk50; // 0x50
};

// Whether the pointer at 0x50 is set.
bool Object_1413bde00::FUN_1413bde00() const
{
    return unk50 != NULL;
}
}   // namespace f4m_1413bde00

// @f4 0x1413bde10
namespace f4m_1413bde10 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413bde10(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413bde10

// @f4 0x1413bde20
namespace f4m_1413bde20 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413bde20(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413bde20

// @f4 0x1413bde30
namespace f4m_1413bde30 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413bde30(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413bde30

// @f4 0x1413bde40
namespace f4m_1413bde40 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413bde40(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413bde40

// @f4 0x1413bde50
namespace f4m_1413bde50 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413bde50(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413bde50

// @f4 0x1413bde60
namespace f4m_1413bde60 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413bde60(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413bde60

// @f4 0x1413bde70
namespace f4m_1413bde70 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413bde70(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413bde70

// @f4 0x1413bde80
namespace f4m_1413bde80 {
// Returns its argument when the object reached through the third virtual slot
// refers to the shared target, and null otherwise.
// src: no string or fourcc is loaded here and the pack gives no class/owner;
// the body only makes one vtable-slot call and compares one global, so the
// class name is unknown and the placeholder is kept.

struct Ref
{
    uint64_t field0;
};

extern uint64_t DAT_1459da588;

struct Node
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual Ref* query();
};

Node* FUN_1413bde80(Node* node)
{
    Node* result = 0;
    if (node != 0)
    {
        Ref* ref = node->query();
        if (ref->field0 == DAT_1459da588)
            result = node;
    }
    return result;
}
}   // namespace f4m_1413bde80

// @f4 0x1413bdec0
namespace f4m_1413bdec0 {
struct ErrorLogger
{
    const void* dispatch;
};
struct StringReference
{
    const void* entry;
};

struct CachedMessage
{
    const void* dispatch;
    const char* text;
    StringReference cachedText;
};

struct ScriptContext
{
    uint8_t executionState[0x130];
    ErrorLogger logger;
};

extern const void* DAT_142d8dce0[];

void FUN_14270a120(CachedMessage* message);
void FUN_14270a140(CachedMessage* message);
void FUN_141b41ca0(StringReference* string);
void FUN_141b41e60(StringReference* string);
void FUN_14270a8f0(ErrorLogger* logger, CachedMessage* message, uint32_t severity);

void FUN_1413bdec0(ScriptContext* context, const char* text, uint32_t severity)
{
    CachedMessage message;
    FUN_14270a120(&message);
    message.text = text;
    message.dispatch = DAT_142d8dce0;
    FUN_141b41ca0(&message.cachedText);
    FUN_14270a8f0(&context->logger, &message, severity);
    FUN_141b41e60(&message.cachedText);
    FUN_14270a140(&message);
}
}   // namespace f4m_1413bdec0

// @f4 0x1413bdf40
namespace f4m_1413bdf40 {
class BSFixedString;
namespace BSScript {
struct StaticFunctionTag;
}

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
bool FUN_1413bd4f0(BSScript::Variable& baseValue, BSScript::NativeFunction0<BSScript::StaticFunctionTag, BSFixedString>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413bd4f0(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BSScript::StaticFunctionTag, BSFixedString>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413bdf40

// @f4 0x1413bdfa0
namespace f4m_1413bdfa0 {
namespace BSScript {

class Object;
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
BSScript::Object** FUN_1426ef0f0(const BSScript::Variable* var);
bool FUN_1413bd6e0(BSScript::Variable& baseValue, void* callback, BSScript::Object* arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1>
class NativeFunction1 {
public:
    virtual ~NativeFunction1() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, BSScript::Object*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    BSScript::Object* arg1 = 0 < frame.size ? *FUN_1426ef0f0(FUN_142704060(frame.parent, &frame, 0, page)) : nullptr;
    return FUN_1413bd6e0(baseValue, callback, arg1, vm, stackID, result);
}
}   // namespace f4m_1413bdfa0
