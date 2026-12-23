// src/f4staging/f4blk_1413d0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <utility>

// @f4 0x1413d2080
namespace f4m_1413d2080 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1413d2080(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413d2080

// @f4 0x1413d20a0
namespace f4m_1413d20a0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_1413d20a0(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_1413d20a0

// @f4 0x1413d20f0
namespace f4m_1413d20f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413d20f0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413d20f0

// @f4 0x1413d2140
namespace f4m_1413d2140 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413d2140(ManagedObject* const& object)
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
}   // namespace f4m_1413d2140

// @f4 0x1413d21a0
namespace f4m_1413d21a0 {
extern const void* const DAT_142d9fe00[];
struct DebugNameFunctor_1413d21a0 { const void* const* vtable; void* name; };
void FUN_141b22180(void* a, void* b, DebugNameFunctor_1413d21a0* functor);
void ForEachWithDebugName_1413d21a0(void* a, void* b, void* name) { DebugNameFunctor_1413d21a0 f; f.vtable = DAT_142d9fe00; f.name = name; FUN_141b22180(a, b, &f); }
}   // namespace f4m_1413d21a0

// @f4 0x1413d22d0
namespace f4m_1413d22d0 {
class BSInputEnableLayer;
struct NativeInputLayerFunction;

typedef void (*InputLayerCallback)(BSInputEnableLayer*);

extern void* DAT_142d9f8e8;
extern __declspec(thread) int32_t DAT_146a8c9c0;

NativeInputLayerFunction* FUN_14270da50(NativeInputLayerFunction* function, const char* name,
                                   const char* scriptClass, bool isStatic, uint32_t parameterCount);

struct ScriptType
{
    enum PrimitiveKind { kNone = 0 };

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

    explicit ScriptType(PrimitiveKind kind)
        : encoding(0)
    {
        primitive.kind = kind;
    }
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter() { previous = DAT_146a8c9c0; }
    void Leave() { DAT_146a8c9c0 = previous; }
};

struct NativeInputLayerFunction
{
    void** dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    void* parameters;
    uint32_t parameterCount;
    uint32_t parameterCapacity;
    uint32_t flags;
    uint32_t callFlags;
    const char* documentation;
    InputLayerCallback callbackFunction;

    NativeInputLayerFunction* FUN_1413d22d0(const char* name, const char* scriptClass, InputLayerCallback callback);
};

NativeInputLayerFunction* NativeInputLayerFunction::FUN_1413d22d0(const char* name, const char* scriptClass,
                                                          InputLayerCallback callback)
{
    FUN_14270da50(this, name, scriptClass, false, 0);
    callbackFunction = callback;
    dispatch = &DAT_142d9f8e8;

    AllocationContextScope scope;
    scope.Enter();
    returnType = ScriptType(ScriptType::kNone);
    scope.Leave();
    return this;
}
}   // namespace f4m_1413d22d0

// @f4 0x1413d2350
namespace f4m_1413d2350 {
extern char DAT_142d9fc08;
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
Function* FUN_1413d2350(Function* object, void* first, void* second, void* callback) {
    FUN_14270da50(object, first, second, 0, 0);
    object->callback = callback;
    object->vtable = &DAT_142d9fc08;
    TypeCode code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace f4m_1413d2350

// @f4 0x1413d23d0
namespace f4m_1413d23d0 {
class BSInputEnableLayer;

// The thread's memory context.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct BSTSmartPointerIntrusiveRefCount;

// Holds a counted reference to an intrusively reference-counted object.
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        T* held = ptr;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }

    T* ptr;
};

namespace BSScript
{
    class Variable;
    struct StackFrame;

    // A script array argument or result holding elements of the given type.
    template <class T>
    class ArrayWrapper
    {
    public:
        void* array;
    };

    // Switches the thread's memory context for the lifetime of the scope.
    struct MemoryContextScope
    {
        uint32_t previous;
        explicit MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
        ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
    };

    // src: RTTI (ObjectTypeInfo), reference counted
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();

        long refCount;
    };

    // A Papyrus type id; the low word holds the raw type.
    class TypeInfo
    {
    public:
        TypeInfo() {}
        // src: PC_PDB_2019 0x1426fcb40
        TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& objectType, bool isArray);

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    inline TypeInfo MakeType(uint32_t type)
    {
        TypeInfo info;
        info.raw = 0;
        info.type = type;
        return info;
    }

    // The array type whose elements have the given raw type.
    inline TypeInfo MakeArrayType(TypeInfo element)
    {
        TypeInfo info;
        info.raw = element.raw;
        info.type = element.type + 10;
        return info;
    }

    struct ParameterInfo
    {
        const char* name;
        TypeInfo type;
    };

    class IVirtualMachine
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& objectType);

        long refCount;
    };

    // Papyrus type of a parameter holding a form of the given form type.
    inline TypeInfo FormParameterType(IVirtualMachine* vm, uint32_t formType)
    {
        BSTSmartPointer<ObjectTypeInfo> objectType;
        return vm->GetScriptObjectType(formType, objectType) ? TypeInfo(objectType, false) : MakeType(1);
    }

    namespace NF_util
    {
        // src: RTTI (??_7NativeFunctionBase@NF_util@BSScript@@6B@)
        class NativeFunctionBase
        {
        public:
            virtual ~NativeFunctionBase();

        protected:
            NativeFunctionBase(const char* name, const char* className, bool isStatic, uint32_t numParams);

        public:
            uint32_t unk08;
            const char* name;
            const char* objectName;
            const char* stateName;
            TypeInfo returnType;
            ParameterInfo* params;
            uint16_t numParams;
            uint16_t unk3A;
            uint32_t unk3C;
            bool isStatic;
            bool unk41;
            bool unk42;
            uint32_t unk44;
            const char* docString;
        };
    }

    template <class Base, class Result, class Arg1, class Arg2, class Arg3, class Arg4, class Arg5, class Arg6, class Arg7, class Arg8, class Arg9, class Arg10, class Arg11>
    class NativeFunction11 : public NF_util::NativeFunctionBase
    {
    public:
        typedef Result (*Callback)(IVirtualMachine*, uint32_t, Base*, Arg1, Arg2, Arg3, Arg4, Arg5, Arg6, Arg7, Arg8, Arg9, Arg10, Arg11);

        NativeFunction11(const char* name, const char* className, Callback function,
                        const BSTSmartPointer<IVirtualMachine>& vm);
        virtual bool MarshallAndDispatch(Variable& self, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                                         const StackFrame& frame) const;

        Callback callback;
    };

    // src: PC_PDB_2019 0x1413d23d0
    template <>
    NativeFunction11<BSInputEnableLayer, void, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool>::NativeFunction11(const char* name, const char* className, Callback function,
                                                         const BSTSmartPointer<IVirtualMachine>& vm)
        : NativeFunctionBase(name, className, false, 11)
    {
        callback = function;
        MemoryContextScope scope(18);
        TypeInfo* result = &returnType;
        *result = MakeType(0);
        TypeInfo* paramType = &params[0].type;
        *paramType = MakeType(5);
        paramType = &params[1].type;
        *paramType = MakeType(5);
        paramType = &params[2].type;
        *paramType = MakeType(5);
        paramType = &params[3].type;
        *paramType = MakeType(5);
        paramType = &params[4].type;
        *paramType = MakeType(5);
        paramType = &params[5].type;
        *paramType = MakeType(5);
        paramType = &params[6].type;
        *paramType = MakeType(5);
        paramType = &params[7].type;
        *paramType = MakeType(5);
        paramType = &params[8].type;
        *paramType = MakeType(5);
        paramType = &params[9].type;
        *paramType = MakeType(5);
        paramType = &params[10].type;
        *paramType = MakeType(5);
    }
}
}   // namespace f4m_1413d23d0

// @f4 0x1413d2560
namespace f4m_1413d2560 {
extern char DAT_142d9fa78;
extern __declspec(thread) int DAT_146a8c9c0;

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

    ~TypeDesc() { raw = 0; }
    TypeDesc& operator=(const TypeDesc& other) { raw = other.raw; return *this; }
};

struct SlotOwner {
    uint64_t field_00;
    TypeDesc type;
};

struct ScopeObject {
    void* vtable;
    uint8_t field_08[0x20];
    TypeDesc field_28;
    SlotOwner* field_30;
    uint8_t field_38[0x18];
    void* field_50;
};

struct AllocationTagScope {
    int previous;
    explicit AllocationTagScope(int tag) {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = tag;
    }
    ~AllocationTagScope() { DAT_146a8c9c0 = previous; }
};

void FUN_14270da50(ScopeObject* object, void* first, void* second, void* third, int flag);

// Constructs the object, then fills two type descriptors under a tag scope.
ScopeObject* FUN_1413d2560(ScopeObject* object, void* first, void* second, void* extra)
{
    FUN_14270da50(object, first, second, 0, 1);
    object->vtable = &DAT_142d9fa78;
    object->field_50 = extra;
    AllocationTagScope scope(0x12);
    object->field_28 = TypeDesc(0);
    SlotOwner* owner = object->field_30;
    owner->type = TypeDesc(5);
    return object;
}
}   // namespace f4m_1413d2560

// @f4 0x1413d2660
namespace f4m_1413d2660 {
void FUN_141374170(void*, uint32_t, uint32_t, void*);
extern void* DAT_1458d3308;

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls FUN_141374170).
void FUN_1413d2660(void* p0, void* p1)
{
    FUN_141374170(DAT_1458d3308, *static_cast<uint32_t*>(*static_cast<void**>(*reinterpret_cast<void**>(static_cast<char*>(p0) + 0x8))), 0x1, p1);
}
}   // namespace f4m_1413d2660

// @f4 0x1413d2680
namespace f4m_1413d2680 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142d9fe00[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink1413d2680 {
    const void* const* vftable;

    EventSink1413d2680* FUN_1413d2680(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink1413d2680* EventSink1413d2680::FUN_1413d2680(uint32_t flags)
{
    vftable = DAT_142d9fe00;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413d2680

// @f4 0x1413d26d0
namespace f4m_1413d26d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413d26d0(void* apArg1, int apArg2)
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
}   // namespace f4m_1413d26d0

// @f4 0x1413d2730
namespace f4m_1413d2730 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413d2730(void* apArg1, int apArg2)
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
}   // namespace f4m_1413d2730

// @f4 0x1413d2790
namespace f4m_1413d2790 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413d2790(void* apArg1, int apArg2)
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
}   // namespace f4m_1413d2790

// @f4 0x1413d27f0
namespace f4m_1413d27f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413d27f0(void* apArg1, int apArg2)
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
}   // namespace f4m_1413d27f0

// @f4 0x1413d2850
namespace f4m_1413d2850 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413d2850(void* apArg1, int apArg2)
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
}   // namespace f4m_1413d2850

// @f4 0x1413d28b0
namespace f4m_1413d28b0 {
typedef uint64_t (*HelperCallback1413d28b0_15)(uint64_t, uint32_t, uint32_t);
uint64_t FUN_1413d1c60(uint64_t, uint64_t, uint64_t);
uint64_t FUN_1426f0960(uint64_t, uint64_t);

uint8_t FUN_1413d28b0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t callResult1 = reinterpret_cast<HelperCallback1413d28b0_15>(arg2)(arg3, static_cast<uint32_t>(arg4), 0);
    FUN_1413d1c60(reinterpret_cast<uintptr_t>(&localState1), callResult1, arg3);
    const uint64_t value3 = localState1.value1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg5);
    *reinterpret_cast<uint64_t*>(arg5) = value3;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg5 + 0x8);
    localState1.value1 = value4;
    const uint64_t value8 = localState1.value2;
    localState1.value2 = value6;
    *reinterpret_cast<uint64_t*>(arg5 + 0x8) = value8;
    FUN_1426f0960(reinterpret_cast<uintptr_t>(&localState1), arg5);
    return 1;
}
}   // namespace f4m_1413d28b0

// @f4 0x1413d2910
namespace f4m_1413d2910 {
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
extern "C" void* FUN_1413d2d50(void* stack, void* vm);
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413d2910)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction_1413d2910(void* stack, NativeFunction1413d2910 function, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = FUN_1413d2d50(stack, vm);
    if (argument)
        function(vm, stackID, argument);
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
}   // namespace f4m_1413d2910

// @f4 0x1413d29f0
namespace f4m_1413d29f0 {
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

Item* FUN_1413d2d50(ItemSource* source, void* context);

bool FUN_1413d29f0(ItemSource* source, ItemCallback callback, bool extra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = FUN_1413d2d50(source, context);
    if (item)
        callback(context, argument, item, extra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_1413d29f0

// @f4 0x1413d2ad0
namespace f4m_1413d2ad0 {
struct Variable_1413d2ad0 {
    uint64_t type;
    uint64_t raw;
};

extern "C" {
    void* FUN_1413d2d50(const void* var, void* vm);
    extern Variable_1413d2ad0 DAT_145a69250;
    extern uint32_t DAT_145a69260;
    extern void (*DAT_142bd23c0)();
    int FUN_142936bcc(void (*fn)());
    void FUN_1426f0fb0(Variable_1413d2ad0* dst, const Variable_1413d2ad0* src);
    void FUN_1426f0960(Variable_1413d2ad0* var);
}

static __forceinline void ResetToEmpty_1413d2ad0(Variable_1413d2ad0& outResult) {
    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69260 |= 1;
        DAT_145a69250.type = 0;
        *reinterpret_cast<uint32_t*>(&DAT_145a69250.type) = 0;
        DAT_145a69250.raw = 0;
        FUN_142936bcc(reinterpret_cast<void (*)()>(&DAT_142bd23c0));
    }
    Variable_1413d2ad0 temp;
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
// src: PC_PDB_2019 0x1413d2ad0
bool CallStub_1413d2ad0(
    Variable_1413d2ad0& self,
    void (*fn)(void*, uint32_t, void*, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool),
    bool a1,
    bool a2,
    bool a3,
    bool a4,
    bool a5,
    bool a6,
    bool a7,
    bool a8,
    bool a9,
    bool a10,
    bool a11,
    void* vm,
    uint32_t stackId,
    Variable_1413d2ad0& outResult)
{
    bool ok = true;
    void* obj = FUN_1413d2d50(&self, vm);
    if (obj) {
        fn(vm, stackId, obj, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11);
    } else {
        ok = false;
    }
    ResetToEmpty_1413d2ad0(outResult);
    return ok;
}
}   // namespace f4m_1413d2ad0

// @f4 0x1413d2c50
namespace f4m_1413d2c50 {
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
struct TypeInfo_1413d2c50
{
	TypeInfo_1413d2c50() {}
	explicit TypeInfo_1413d2c50(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413d2c50
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413d2c50(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_1413d2c50(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413d2c50() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413d2c50& operator=(Variable_1413d2c50&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo_1413d2c50 VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_1413d2d50(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool FUN_1413d2c50(Variable_14139e0e0& arSelf, bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable_1413d2c50& arRetValue)
{
	Actor* pSelf = FUN_1413d2d50(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413d2c50 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413d2c50

// @f4 0x1413d2d10
namespace f4m_1413d2d10 {
void FUN_1413d1c60(void* apThis);

void* FUN_1413d2d10(void* apThis)
{
	FUN_1413d1c60(apThis);
	return apThis;
}
}   // namespace f4m_1413d2d10

// @f4 0x1413d2d30
namespace f4m_1413d2d30 {
void FUN_1413d1c60(void* apThis);

void* FUN_1413d2d30(void* apThis)
{
	FUN_1413d1c60(apThis);
	return apThis;
}
}   // namespace f4m_1413d2d30

// @f4 0x1413d2d50
namespace f4m_1413d2d50 {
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
void* FUN_1413d2d50(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1412c7e30(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0xa4u, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0xa4u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413d2d50

// @f4 0x1413d2e20
namespace f4m_1413d2e20 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413d2e20(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413d2e20

// @f4 0x1413d2e30
namespace f4m_1413d2e30 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413d2e30(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413d2e30

// @f4 0x1413d2e40
namespace f4m_1413d2e40 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413d2e40(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413d2e40

// @f4 0x1413d2e50
namespace f4m_1413d2e50 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413d2e50(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413d2e50

// @f4 0x1413d2e60
namespace f4m_1413d2e60 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413d2e60(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413d2e60

// @f4 0x1413d2e70
namespace f4m_1413d2e70 {
class NiObject {
public:
    bool FUN_1413d2e70();

    void* vtable;
};

bool NiObject::FUN_1413d2e70()
{
    return vtable != 0;
}
}   // namespace f4m_1413d2e70

// @f4 0x1413d2e80
namespace f4m_1413d2e80 {
class BSInputEnableLayer;
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;
}  // namespace BSScript

void FUN_1426f0960(BSScript::Variable* variable);

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    ~Variable() { FUN_1426f0960(this); }

    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};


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

// A native Papyrus function without arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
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
BSScript::Variable FUN_1413d1c60(BSInputEnableLayer* value, BSScript::IVirtualMachine& vm);

namespace BSScript {

// Calls the static native function and stores its packed return value in result.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    Callback function = callback;
    R value = function(vm, stackID, 0);
    Variable packed = FUN_1413d1c60(value, vm);
    std::swap(result.type, packed.type);
    std::swap(packed.value.raw, result.value.raw);
    return true;
}

template bool NativeFunction0<BSScript::StaticFunctionTag, BSInputEnableLayer*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413d2e80

// @f4 0x1413d2f10
namespace f4m_1413d2f10 {
class BSInputEnableLayer;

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
bool FUN_1413d2910(BSScript::Variable& baseValue, BSScript::NativeFunction0<BSInputEnableLayer, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413d2910(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BSInputEnableLayer, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413d2f10

// @f4 0x1413d2f70
namespace f4m_1413d2f70 {
class BSInputEnableLayer;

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
bool FUN_1413d2c50(BSScript::Variable& baseValue, BSScript::NativeFunction0<BSInputEnableLayer, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413d2c50(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BSInputEnableLayer, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413d2f70

// @f4 0x1413d2fd0
namespace f4m_1413d2fd0 {
class BSInputEnableLayer;
namespace BSScript {
struct Variable {
    unsigned __int64 type, value;
};
struct IVirtualMachine;
struct Stack;
struct StackFrame {
    Stack *parent;
    char invocationState[0x30];
    unsigned size;
};
}
using BSScript::Variable;
using BSScript::Stack;
using BSScript::StackFrame;
using BSScript::IVirtualMachine;
extern unsigned FUN_142704000(Stack *, const StackFrame *);
extern Variable *FUN_142704060(Stack *, const StackFrame *, unsigned, unsigned);
extern unsigned FUN_1404de1a0(const Variable *);
namespace BSScript {
template<class Base, class Result, class A0, class A1, class A2, class A3, class A4, class A5, class A6, class A7, class A8, class A9, class A10>
struct NativeFunction11 {
    typedef Result (*Callback)(IVirtualMachine *, unsigned, Base *, A0, A1, A2, A3, A4, A5, A6, A7, A8, A9, A10);
    char functionState[0x50];
    Callback callback;
    bool MarshallAndDispatch(Variable &, IVirtualMachine &, unsigned, Variable &, const StackFrame &) const;
};
}
typedef BSScript::NativeFunction11<BSInputEnableLayer, void, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool> InputFunction;
extern bool FUN_1413d2ad0(Variable &, InputFunction::Callback, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, IVirtualMachine &, unsigned, Variable &);

static inline bool unpack(const StackFrame &frame, unsigned index, unsigned page) {
    if (index >= frame.size)
        return false;
    Variable *argument = FUN_142704060(frame.parent, &frame, index, page);
    if (FUN_1404de1a0(argument) == 5)
        return argument->value != 0;
    return false;
}

// src: RTTI for the input layer specialization, native dispatch slot 22.
template<>
bool InputFunction::MarshallAndDispatch(Variable &base, IVirtualMachine &vm, unsigned stackID,
                                       Variable &result, const StackFrame &frame) const {
    unsigned page = FUN_142704000(frame.parent, &frame);
    bool first = unpack(frame, 0, page);
    bool second = unpack(frame, 1, page);
    bool third = unpack(frame, 2, page);
    bool fourth = unpack(frame, 3, page);
    bool fifth = unpack(frame, 4, page);
    bool sixth = unpack(frame, 5, page);
    bool seventh = unpack(frame, 6, page);
    bool eighth = unpack(frame, 7, page);
    bool ninth = unpack(frame, 8, page);
    bool tenth = unpack(frame, 9, page);
    bool eleventh = unpack(frame, 10, page);
    return FUN_1413d2ad0(base, callback, first, second, third, fourth, fifth, sixth, seventh,
                         eighth, ninth, tenth, eleventh, vm, stackID, result);
}
}   // namespace f4m_1413d2fd0
