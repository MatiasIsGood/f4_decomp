// src/f4staging/f4blk_141420000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141428a40
namespace f4m_141428a40 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

class TESObjectREFR;

struct ScopedMemoryContext_141428a40
{
    explicit ScopedMemoryContext_141428a40(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141428a40() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

namespace BSScript
{
    // Script type descriptor: raw type id in the low dword (5 = bool, 4 = float).
    struct TypeInfo
    {
        explicit TypeInfo(uint32_t rawType) : raw(0) { type = rawType; }

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    struct ParameterInfo
    {
        void* name;      // 0x00
        TypeInfo type;   // 0x08
    };

    // Stand-in for BSScript::NF_util::NativeFunctionBase (src: RTTI); its constructor is FUN_14270da50.
    class NativeFunctionBase_FUN_14270da50
    {
    public:
        NativeFunctionBase_FUN_14270da50(const char* name, const char* className, bool isStatic, uint32_t parameterCount);
        virtual ~NativeFunctionBase_FUN_14270da50();

        char pad08[0x20];
        TypeInfo returnType;         // 0x28
        ParameterInfo* parameters;   // 0x30
        char pad38[0x18];
    };

    // src: RTTI (vtable ??_7?$NativeFunction4@VTESObjectREFR@@_NMMMM@BSScript@@6B@)
    template <class Base, class R, class A1, class A2, class A3, class A4>
    class NativeFunction4 : public NativeFunctionBase_FUN_14270da50
    {
    public:
        NativeFunction4(const char* name, const char* className, void* function);
        virtual ~NativeFunction4();

        void* callback;              // 0x50
    };
}

// Registers the parameter and return types (bool (float, float, float, float)) under memory context 0x12.
template <>
BSScript::NativeFunction4<TESObjectREFR, bool, float, float, float, float>::NativeFunction4(const char* name, const char* className, void* function)
    : NativeFunctionBase_FUN_14270da50(name, className, false, 4), callback(function)
{
    ScopedMemoryContext_141428a40 context(0x12);
    returnType = TypeInfo(5);
    for (uint32_t i = 0; i < 4; ++i)
        parameters[i].type = TypeInfo(4);
}
}   // namespace f4m_141428a40

// @f4 0x141428e50
namespace f4m_141428e50 {
class TESForm;
class TESObjectREFR;
namespace GameScript { class RefrOrInventoryObj; }
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace BSScript {
class IVirtualMachine;
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long references;
};
struct TypeInfo {
    union Data { uintptr_t value; unsigned raw; ObjectTypeInfo* object; } data;
    TypeInfo() {}
    TypeInfo(unsigned type) { data.value = 0; data.raw = type; }
    TypeInfo& operator=(const TypeInfo& type) { data = type.data; return *this; }
};
struct ObjectTypePtr {
    ObjectTypeInfo* ptr;
    ObjectTypePtr() : ptr(0) {}
    void release() {
        ObjectTypeInfo* object = ptr;
        if (object && !_InterlockedDecrement(&object->references)) delete object;
    }
};
extern TypeInfo FUN_1426fcb40(const ObjectTypePtr&, bool) throw();
struct VMMethods {
    void (*precedingMethods[9])();
    bool (*getType)(IVirtualMachine*, unsigned, ObjectTypePtr&);
};
class IVirtualMachine {
public:
    VMMethods* methods;
};
enum FormType { Form = 0, Reference = 64 };
enum ScriptType { Object = 1, Integer = 3, Bool = 5 };

template<FormType Form> inline TypeInfo formType(IVirtualMachine* vm) {
    TypeInfo resolved;
    ObjectTypePtr handle;
    resolved.data = (vm->methods->getType(vm, Form, handle) ?
        FUN_1426fcb40(handle, false) : TypeInfo(Object)).data;
    handle.release();
    return resolved;
}
struct Parameter { const char* name; TypeInfo type; };
struct NativeFunction {
    const struct NativeDispatch* dispatch;
    unsigned references;
    const char* name;
    const char* objectName;
    const char* stateName;
    TypeInfo result;
    struct ParameterTable {
        Parameter* entries;
        unsigned short count, total;
    } parameters;
    bool isStatic;
    unsigned char flags[2];
    unsigned userFlags;
    const char* documentation;
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned category) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = category; }
    void restore() const { DAT_146a8c9c0 = previous; }
};
extern const NativeDispatch DAT_142dae2f8;
extern void FUN_14270da50(NativeFunction*, const char*, const char*, bool, unsigned) throw();

template<class Base, class R, class A0, class A1, class A2, class A3, class A4>
class NativeFunction5 : public NativeFunction {
public:
    typedef R (*Callback)(IVirtualMachine*, unsigned, Base*, A0, A1, A2, A3, A4);
    Callback callback;
    NativeFunction5(const char*, const char*, Callback, const BSTSmartPointer<IVirtualMachine>&);
};

template<>
// src: PC_PDB_2019 0x141428e50
NativeFunction5<GameScript::RefrOrInventoryObj, TESObjectREFR*, TESForm*, unsigned, bool, bool, bool>::NativeFunction5(
    const char* asName, const char* asObjName, Callback apStub, const BSTSmartPointer<IVirtualMachine>& apVM) {
    FUN_14270da50(this, asName, asObjName, false, 5);
    dispatch = &DAT_142dae2f8;
    callback = apStub;
    MemoryContext context(18);
    result = formType<Reference>(apVM.ptr);
    parameters.entries[0].type = formType<Form>(apVM.ptr);
    parameters.entries[1].type = TypeInfo(Integer);
    parameters.entries[2].type = TypeInfo(Bool);
    parameters.entries[3].type = TypeInfo(Bool);
    parameters.entries[4].type = TypeInfo(Bool);
    context.restore();
}
}
}   // namespace f4m_141428e50

// @f4 0x141428ff0
namespace f4m_141428ff0 {
namespace GameScript { class RefrOrInventoryObj; }
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace BSScript {
class IVirtualMachine;
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long references;
};
struct TypeInfo {
    union Data { uintptr_t value; unsigned raw; ObjectTypeInfo* object; } data;
    TypeInfo() {}
    TypeInfo(unsigned type) { data.value = 0; data.raw = type; }
    TypeInfo& operator=(const TypeInfo& type) { data = type.data; return *this; }
};
struct ObjectTypePtr {
    ObjectTypeInfo* ptr;
    ObjectTypePtr() : ptr(0) {}
    void release() {
        ObjectTypeInfo* object = ptr;
        if (object && !_InterlockedDecrement(&object->references)) delete object;
    }
};
extern TypeInfo FUN_1426fcb40(const ObjectTypePtr&, bool) throw();
struct VMMethods {
    void (*precedingMethods[9])();
    bool (*getType)(IVirtualMachine*, unsigned, ObjectTypePtr&);
};
class IVirtualMachine {
public:
    VMMethods* methods;
};
enum FormType { Reference = 64 };
enum ScriptType { Object = 1, Float = 4, Bool = 5 };

template<FormType Form> inline TypeInfo formType(IVirtualMachine* vm) {
    TypeInfo resolved;
    ObjectTypePtr handle;
    resolved.data = (vm->methods->getType(vm, Form, handle) ?
        FUN_1426fcb40(handle, false) : TypeInfo(Object)).data;
    handle.release();
    return resolved;
}
struct Parameter { const char* name; TypeInfo type; };
struct NativeFunction {
    const struct NativeDispatch* dispatch;
    unsigned references;
    const char* name;
    const char* objectName;
    const char* stateName;
    TypeInfo result;
    struct ParameterTable {
        Parameter* entries;
        unsigned short count, total;
    } parameters;
    bool isStatic;
    unsigned char flags[2];
    unsigned userFlags;
    const char* documentation;
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned category) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = category; }
    void restore() const { DAT_146a8c9c0 = previous; }
};
extern const NativeDispatch DAT_142dadaa8;
extern void FUN_14270da50(NativeFunction*, const char*, const char*, bool, unsigned) throw();

template<class Base, class R, class A0, class A1, class A2, class A3, class A4>
class NativeFunction5 : public NativeFunction {
public:
    typedef R (*Callback)(IVirtualMachine*, unsigned, Base*, A0, A1, A2, A3, A4);
    Callback callback;
    NativeFunction5(const char*, const char*, Callback, const BSTSmartPointer<IVirtualMachine>&);
};

template<>
// src: PC_PDB_2019 0x141428ff0
NativeFunction5<GameScript::RefrOrInventoryObj, bool, GameScript::RefrOrInventoryObj, float, float, float, bool>::NativeFunction5(
    const char* asName, const char* asObjName, Callback apStub, const BSTSmartPointer<IVirtualMachine>& apVM) {
    FUN_14270da50(this, asName, asObjName, false, 5);
    dispatch = &DAT_142dadaa8;
    callback = apStub;
    MemoryContext context(18);
    result = TypeInfo(Bool);
    parameters.entries[0].type = formType<Reference>(apVM.ptr);
    parameters.entries[1].type = TypeInfo(Float);
    parameters.entries[2].type = TypeInfo(Float);
    parameters.entries[3].type = TypeInfo(Float);
    parameters.entries[4].type = TypeInfo(Bool);
    context.restore();
}
}
}   // namespace f4m_141428ff0
