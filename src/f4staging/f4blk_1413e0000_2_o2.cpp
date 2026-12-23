// src/f4staging/f4blk_1413e0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <utility>

// @f4 0x1413e2070
namespace f4m_1413e2070 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1413e2070: reads the item through FUN_1426ef0f0 and hands it to a callback with two extra values; then the
// script result is reset to a copy of the empty value (a static built on first use). Returns false when there is no
// item.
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

Item** FUN_1426ef0f0(ItemSource* source);

bool FUN_1413e2070(ItemSource* source, ItemCallback callback, void* extra, void* secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = *FUN_1426ef0f0(source);
    if (item)
        callback(context, argument, item, extra, secondExtra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_1413e2070

// @f4 0x1413e2160
namespace f4m_1413e2160 {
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
extern "C" void** FUN_1426ef0f0(void* stack);
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413e2160)(void* vm, uint32_t stackID, void* argument, void* object);

// src: reasoned name (unpacks one argument, calls the native function pointer, then resets the result to none)
bool CallNativeFunction_1413e2160(void* stack, NativeFunction1413e2160 function, void* object, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = *FUN_1426ef0f0(stack);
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
}   // namespace f4m_1413e2160

// @f4 0x1413e2240
namespace f4m_1413e2240 {
struct VirtualMachine;
struct VMObject;
struct VMValue;

// The type of a script variable; the low 32 bits hold the raw type code.
struct VMTypeInfo
{
    union
    {
        uint64_t rawType;
        uint32_t typeCode;
    };

    VMTypeInfo() : rawType(0) { typeCode = 0; }
};

struct VMVariable;

void FUN_1426f0fb0(VMVariable* variable, const VMVariable* source) throw();
void FUN_1426f0960(VMVariable* variable) throw();

// A script variable: its type and value.
struct VMVariable
{
    VMTypeInfo type;
    uint64_t value;

    VMVariable() : value(0) {}
    ~VMVariable() { FUN_1426f0960(this); }
    VMVariable& operator=(const VMVariable& source)
    {
        FUN_1426f0fb0(this, &source);
        return *this;
    }

    void Swap(VMVariable& other)
    {
        VMTypeInfo otherType = other.type;
        other.type = type;
        type = otherType;
        uint64_t otherValue = other.value;
        other.value = value;
        value = otherValue;
    }
};

extern uint32_t DAT_145a69260;
extern VMVariable DAT_145a69250;
int FUN_142936bcc(void (*function)());
void DAT_142bd23c0();

VMObject** FUN_1426ef0f0(VMValue* value);

typedef void (*NativeCallback)(void* baseValue, uint32_t argument, VMObject* object, VirtualMachine* vm, uint64_t stackID);

// Calls a native callback that returns nothing on the bound object; the script result is set to none.
bool FUN_1413e2240(VMValue* self, NativeCallback callback, VirtualMachine* vm, uint64_t stackID, void* baseValue,
                   uint32_t argument, VMVariable* result)
{
    bool called = true;
    VMObject* object = *FUN_1426ef0f0(self);
    if (object)
        callback(baseValue, argument, object, vm, stackID);
    else
        called = false;

    if (!(DAT_145a69260 & 1))
    {
        DAT_145a69260 |= 1;
        new (&DAT_145a69250) VMVariable();
        FUN_142936bcc(DAT_142bd23c0);
    }
    VMVariable none;
    none = DAT_145a69250;
    result->Swap(none);
    return called;
}
}   // namespace f4m_1413e2240

// @f4 0x1413e2330
namespace f4m_1413e2330 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1413e2330: reads the item through FUN_1426ef0f0 and hands it to a callback with two extra values; then the
// script result is reset to a copy of the empty value (a static built on first use). Returns false when there is no
// item.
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

Item** FUN_1426ef0f0(ItemSource* source);

bool FUN_1413e2330(ItemSource* source, ItemCallback callback, void* extra, void* secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = *FUN_1426ef0f0(source);
    if (item)
        callback(context, argument, item, extra, secondExtra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_1413e2330

// @f4 0x1413e2420
namespace f4m_1413e2420 {
// src: PDB 1.10.155
namespace BSScript {
    class IVirtualMachine;
    class Object;
    namespace Internal { class VirtualMachine; }
    union TypeData {
        void *pComplexTypeInfo;
        unsigned int eRawType;
    };
    struct TypeInfo {
        TypeData uData;
    };
    struct Variable {
        TypeInfo VarType;
        unsigned __int64 uiValue;
    };
    struct ObjectRefHolder {
        Object *pPtr;
    };
}

extern "C" {
    extern unsigned __int64 DAT_145a69250; // QNoneValue.VarType.uData.pComplexTypeInfo
    extern unsigned __int64 DAT_145a69258; // QNoneValue.uiValue
    extern unsigned int DAT_145a69260;     // QNoneValue init guard

    // BSScript::Variable::AsObjectReference  // src: PDB 1.10.155
    BSScript::ObjectRefHolder * __fastcall FUN_1426ef0f0(BSScript::Variable *arSelf);
    // BSScript::Variable::Cleanup  // src: PDB 1.10.155
    void __fastcall FUN_1426f0960(BSScript::Variable *a_this);
    // BSScript::Variable::Assign  // src: PDB 1.10.155
    void __fastcall FUN_1426f0fb0(BSScript::Variable *a_this, BSScript::Variable *a_rhs);
    // atexit destructor thunk  // src: PDB 1.10.155
    void __cdecl FUN_142bd23c0(void);
    // atexit  // src: PDB 1.10.155
    int __cdecl FUN_142936bcc(void (__cdecl *)(void));
}

// BSScript::NativeFunction3<BSScript::Object,void,BSScript::Object *,BSScript::Object *,float>::StubHandler<void,BSScript::Object *,BSScript::Object *,float,0,BSScript::NativeFunction3<BSScript::Object,void,BSScript::Object *,BSScript::Object *,float>::DummyStruct>::CallStub  // src: PDB 1.10.155
bool __fastcall FUN_1413e2420(
    BSScript::Variable *arSelf,
    void (__fastcall *apStub)(BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *, BSScript::Object *, float),
    BSScript::Object *p1,
    BSScript::Object *p2,
    float p3,
    BSScript::Internal::VirtualMachine *apVM,
    unsigned int auiStackID,
    BSScript::Variable *arRetValue)
{
    bool result = true;
    BSScript::Object *pPtr = FUN_1426ef0f0(arSelf)->pPtr;
    if (pPtr) {
        apStub(apVM, auiStackID, pPtr, p1, p2, p3);
    } else {
        result = false;
    }

    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69260 |= 1;
        DAT_145a69250 = 0;
        *(unsigned int *)&DAT_145a69250 = 0;
        DAT_145a69258 = 0;
        FUN_142936bcc(FUN_142bd23c0);
    }

    BSScript::Variable tempVar;
    tempVar.VarType.uData.pComplexTypeInfo = 0;
    tempVar.VarType.uData.eRawType = 0;
    tempVar.uiValue = 0;
    FUN_1426f0fb0(&tempVar, (BSScript::Variable *)&DAT_145a69250);

    std::swap(tempVar.VarType.uData, arRetValue->VarType.uData);
    std::swap(tempVar.uiValue, arRetValue->uiValue);

    FUN_1426f0960(&tempVar);
    return result;
}
}   // namespace f4m_1413e2420

// @f4 0x1413e2520
namespace f4m_1413e2520 {
struct Variable_1413e2520 {
    uint64_t type;
    uint64_t raw;
};

extern "C" {
    void** FUN_1426ef0f0(const Variable_1413e2520* var);
    extern Variable_1413e2520 DAT_145a69250;
    extern uint32_t DAT_145a69260;
    extern void (*DAT_142bd23c0)();
    int FUN_142936bcc(void (*fn)());
    void FUN_1426f0fb0(Variable_1413e2520* dst, const Variable_1413e2520* src);
    void FUN_1426f0960(Variable_1413e2520* var);
}

static __forceinline void ResetToEmpty_1413e2520(Variable_1413e2520& outResult) {
    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69260 |= 1;
        DAT_145a69250.type = 0;
        *reinterpret_cast<uint32_t*>(&DAT_145a69250.type) = 0;
        DAT_145a69250.raw = 0;
        FUN_142936bcc(reinterpret_cast<void (*)()>(&DAT_142bd23c0));
    }
    Variable_1413e2520 temp;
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

// Unpacks self, invokes the 9-arg native member function, and resets outResult to empty.
// src: PC_PDB_2019 0x1413e2520
bool CallStub_1413e2520(
    Variable_1413e2520& self,
    void (*fn)(void*, uint32_t, void*, void*, void*, void*, void*, int32_t, int32_t, int32_t, int32_t, bool),
    void* a1,
    void* a2,
    void* a3,
    void* a4,
    int32_t a5,
    int32_t a6,
    int32_t a7,
    int32_t a8,
    bool a9,
    void* vm,
    uint32_t stackId,
    Variable_1413e2520& outResult)
{
    bool ok = true;
    void* obj = *FUN_1426ef0f0(&self);
    if (obj) {
        fn(vm, stackId, obj, a1, a2, a3, a4, a5, a6, a7, a8, a9);
    } else {
        ok = false;
    }
    ResetToEmpty_1413e2520(outResult);
    return ok;
}
}   // namespace f4m_1413e2520

// @f4 0x1413e2660
namespace f4m_1413e2660 {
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
extern "C" void** FUN_1426ef0f0(void* stack);
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413e2660)(void* vm, uint32_t stackID, void* object, void* first, void* second, void* third, bool fourth);

// src: reasoned name (unpacks the object, calls the native function pointer with 4 more arguments, then resets the result to none)
bool CallNativeFunction_1413e2660(void* stack, NativeFunction1413e2660 function, void* first, void* second, void* third, bool fourth, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* object = *FUN_1426ef0f0(stack);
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
}   // namespace f4m_1413e2660

// @f4 0x1413e2770
namespace f4m_1413e2770 {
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
extern "C" void** FUN_1426ef0f0(void* stack);
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413e2770)(void* vm, uint32_t stackID, void* argument, void* object);

// src: reasoned name (unpacks one argument, calls the native function pointer, then resets the result to none)
bool CallNativeFunction_1413e2770(void* stack, NativeFunction1413e2770 function, void* object, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = *FUN_1426ef0f0(stack);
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
}   // namespace f4m_1413e2770

// @f4 0x1413e2850
namespace f4m_1413e2850 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1413e2850: reads the item through FUN_1426ef0f0 and hands it to a callback with two extra values; then the
// script result is reset to a copy of the empty value (a static built on first use). Returns false when there is no
// item.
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

Item** FUN_1426ef0f0(ItemSource* source);

bool FUN_1413e2850(ItemSource* source, ItemCallback callback, void* extra, void* secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = *FUN_1426ef0f0(source);
    if (item)
        callback(context, argument, item, extra, secondExtra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_1413e2850

// @f4 0x1413e2940
namespace f4m_1413e2940 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1413e2940: reads the item through FUN_1426ef0f0 and hands it to a callback with two extra values; then the
// script result is reset to a copy of the empty value (a static built on first use). Returns false when there is no
// item.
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

Item** FUN_1426ef0f0(ItemSource* source);

bool FUN_1413e2940(ItemSource* source, ItemCallback callback, void* extra, void* secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = *FUN_1426ef0f0(source);
    if (item)
        callback(context, argument, item, extra, secondExtra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_1413e2940

// @f4 0x1413e2a30
namespace f4m_1413e2a30 {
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
extern "C" void** FUN_1426ef0f0(void* stack);
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413e2a30)(void* vm, uint32_t stackID, void* object, void* first, void* second, void* third, void* fourth);

// src: reasoned name (unpacks the object, calls the native function pointer with 4 more arguments, then resets the result to none)
bool CallNativeFunction_1413e2a30(void* stack, NativeFunction1413e2a30 function, void* first, void* second, void* third, void* fourth, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* object = *FUN_1426ef0f0(stack);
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
}   // namespace f4m_1413e2a30
