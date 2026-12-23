// src/f4staging/f4blk_141420000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x141429180
namespace f4m_141429180 {
class TESObjectREFR;
class BGSSoundOutput;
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
enum FormType { SoundOutput = 0x87 };
enum ScriptType { None = 0, Object = 1, Float = 4, Bool = 5 };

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
extern const NativeDispatch DAT_142dad8e8;
extern void FUN_14270da50(NativeFunction*, const char*, const char*, bool, unsigned) throw();

template<class Base, class R, class A0, class A1, class A2, class A3, class A4>
class NativeFunction5 : public NativeFunction {
public:
    typedef R (*Callback)(IVirtualMachine*, unsigned, Base*, A0, A1, A2, A3, A4);
    Callback callback;
    NativeFunction5(const char*, const char*, Callback, const BSTSmartPointer<IVirtualMachine>&);
};

template<>
// src: PC_PDB_2019 0x141429180
NativeFunction5<TESObjectREFR, void, float, float, BGSSoundOutput*, bool, bool>::NativeFunction5(
    const char* asName, const char* asObjName, Callback apStub, const BSTSmartPointer<IVirtualMachine>& apVM) {
    FUN_14270da50(this, asName, asObjName, false, 5);
    dispatch = &DAT_142dad8e8;
    callback = apStub;
    MemoryContext context(18);
    result = TypeInfo(None);
    parameters.entries[0].type = TypeInfo(Float);
    parameters.entries[1].type = TypeInfo(Float);
    parameters.entries[2].type = formType<SoundOutput>(apVM.ptr);
    parameters.entries[3].type = TypeInfo(Bool);
    parameters.entries[4].type = TypeInfo(Bool);
    context.restore();
}
}
}   // namespace f4m_141429180

// @f4 0x141429300
namespace f4m_141429300 {
class TESObjectREFR;
class BSFixedString;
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
enum ScriptType { None = 0, Object = 1, String = 2, Float = 4 };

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
extern const NativeDispatch DAT_142db0948;
extern void FUN_14270da50(NativeFunction*, const char*, const char*, bool, unsigned) throw();

template<class Base, class R, class A0, class A1, class A2, class A3, class A4>
class NativeFunction5 : public NativeFunction {
public:
    typedef R (*Callback)(IVirtualMachine*, unsigned, Base*, A0, A1, A2, A3, A4);
    Callback callback;
    NativeFunction5(const char*, const char*, Callback, const BSTSmartPointer<IVirtualMachine>&);
};

template<>
// src: PC_PDB_2019 0x141429300
NativeFunction5<TESObjectREFR, void, TESObjectREFR*, const BSFixedString&, float, float, float>::NativeFunction5(
    const char* asName, const char* asObjName, Callback apStub, const BSTSmartPointer<IVirtualMachine>& apVM) {
    FUN_14270da50(this, asName, asObjName, false, 5);
    dispatch = &DAT_142db0948;
    callback = apStub;
    MemoryContext context(18);
    result = TypeInfo(None);
    parameters.entries[0].type = formType<Reference>(apVM.ptr);
    parameters.entries[1].type = TypeInfo(String);
    parameters.entries[2].type = TypeInfo(Float);
    parameters.entries[3].type = TypeInfo(Float);
    parameters.entries[4].type = TypeInfo(Float);
    context.restore();
}
}
}   // namespace f4m_141429300

// @f4 0x141429480
namespace f4m_141429480 {
class TESObjectREFR;
class BSFixedString;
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
enum ScriptType { Object = 1, String = 2, Bool = 5 };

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
extern const NativeDispatch DAT_142dae988;
extern void FUN_14270da50(NativeFunction*, const char*, const char*, bool, unsigned) throw();

template<class Base, class R, class A0, class A1, class A2, class A3, class A4>
class NativeFunction5 : public NativeFunction {
public:
    typedef R (*Callback)(IVirtualMachine*, unsigned, Base*, A0, A1, A2, A3, A4);
    Callback callback;
    NativeFunction5(const char*, const char*, Callback, const BSTSmartPointer<IVirtualMachine>&);
};

template<>
// src: PC_PDB_2019 0x141429480
NativeFunction5<TESObjectREFR, bool, const BSFixedString&, const BSFixedString&, TESObjectREFR*, const BSFixedString&, const BSFixedString&>::NativeFunction5(
    const char* asName, const char* asObjName, Callback apStub, const BSTSmartPointer<IVirtualMachine>& apVM) {
    FUN_14270da50(this, asName, asObjName, false, 5);
    dispatch = &DAT_142dae988;
    callback = apStub;
    MemoryContext context(18);
    result = TypeInfo(Bool);
    parameters.entries[0].type = TypeInfo(String);
    parameters.entries[1].type = TypeInfo(String);
    parameters.entries[2].type = formType<Reference>(apVM.ptr);
    parameters.entries[3].type = TypeInfo(String);
    parameters.entries[4].type = TypeInfo(String);
    context.restore();
}
}
}   // namespace f4m_141429480

// @f4 0x141429610
namespace f4m_141429610 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142daa198[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = DAT_146a8c9c0; DAT_146a8c9c0 = auiContext; }
	~ContextScope() { DAT_146a8c9c0 = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* FUN_141429610(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 6);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142daa198;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(4);
		kArray[2].kType = TypeInfo(4);
		kArray[3].kType = TypeInfo(4);
		kArray[4].kType = TypeInfo(4);
		kArray[5].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace f4m_141429610

// @f4 0x141429730
namespace f4m_141429730 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da9f38[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = DAT_146a8c9c0; DAT_146a8c9c0 = auiContext; }
	~ContextScope() { DAT_146a8c9c0 = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* FUN_141429730(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 6);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142da9f38;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(4);
		kArray[2].kType = TypeInfo(4);
		kArray[3].kType = TypeInfo(4);
		kArray[4].kType = TypeInfo(5);
		kArray[5].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace f4m_141429730

// @f4 0x141429a20
namespace f4m_141429a20 {
class TESObjectREFR;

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

    template <class Base, class Result, class Arg1, class Arg2, class Arg3, class Arg4, class Arg5, class Arg6, class Arg7, class Arg8>
    class NativeFunction8 : public NF_util::NativeFunctionBase
    {
    public:
        typedef Result (*Callback)(IVirtualMachine*, uint32_t, Base*, Arg1, Arg2, Arg3, Arg4, Arg5, Arg6, Arg7, Arg8);

        NativeFunction8(const char* name, const char* className, Callback function,
                        const BSTSmartPointer<IVirtualMachine>& vm);
        virtual bool MarshallAndDispatch(Variable& self, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                                         const StackFrame& frame) const;

        Callback callback;
    };

    // src: PC_PDB_2019 0x141429a20
    template <>
    NativeFunction8<TESObjectREFR, void, float, float, float, float, float, float, float, float>::NativeFunction8(const char* name, const char* className, Callback function,
                                                         const BSTSmartPointer<IVirtualMachine>& vm)
        : NativeFunctionBase(name, className, false, 8)
    {
        callback = function;
        MemoryContextScope scope(18);
        TypeInfo* result = &returnType;
        *result = MakeType(0);
        TypeInfo* paramType = &params[0].type;
        *paramType = MakeType(4);
        paramType = &params[1].type;
        *paramType = MakeType(4);
        paramType = &params[2].type;
        *paramType = MakeType(4);
        paramType = &params[3].type;
        *paramType = MakeType(4);
        paramType = &params[4].type;
        *paramType = MakeType(4);
        paramType = &params[5].type;
        *paramType = MakeType(4);
        paramType = &params[6].type;
        *paramType = MakeType(4);
        paramType = &params[7].type;
        *paramType = MakeType(4);
    }
}
}   // namespace f4m_141429a20

// @f4 0x141429cf0
namespace f4m_141429cf0 {
class TESObjectREFR;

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

    template <class Base, class Result, class Arg1, class Arg2, class Arg3, class Arg4, class Arg5, class Arg6, class Arg7, class Arg8, class Arg9>
    class NativeFunction9 : public NF_util::NativeFunctionBase
    {
    public:
        typedef Result (*Callback)(IVirtualMachine*, uint32_t, Base*, Arg1, Arg2, Arg3, Arg4, Arg5, Arg6, Arg7, Arg8, Arg9);

        NativeFunction9(const char* name, const char* className, Callback function,
                        const BSTSmartPointer<IVirtualMachine>& vm);
        virtual bool MarshallAndDispatch(Variable& self, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                                         const StackFrame& frame) const;

        Callback callback;
    };

    // src: PC_PDB_2019 0x141429cf0
    template <>
    NativeFunction9<TESObjectREFR, void, float, float, float, float, float, float, float, float, float>::NativeFunction9(const char* name, const char* className, Callback function,
                                                         const BSTSmartPointer<IVirtualMachine>& vm)
        : NativeFunctionBase(name, className, false, 9)
    {
        callback = function;
        MemoryContextScope scope(18);
        TypeInfo* result = &returnType;
        *result = MakeType(0);
        TypeInfo* paramType = &params[0].type;
        *paramType = MakeType(4);
        paramType = &params[1].type;
        *paramType = MakeType(4);
        paramType = &params[2].type;
        *paramType = MakeType(4);
        paramType = &params[3].type;
        *paramType = MakeType(4);
        paramType = &params[4].type;
        *paramType = MakeType(4);
        paramType = &params[5].type;
        *paramType = MakeType(4);
        paramType = &params[6].type;
        *paramType = MakeType(4);
        paramType = &params[7].type;
        *paramType = MakeType(4);
        paramType = &params[8].type;
        *paramType = MakeType(4);
    }
}
}   // namespace f4m_141429cf0

// @f4 0x141429e50
namespace f4m_141429e50 {
extern const void* const DAT_142dadc28; // ??_7?$NativeLatentFunction0@VRefrOrInventoryObj@GameScript@@X@BSScript@@6B@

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

// NativeLatentFunction0<GameScript::RefrOrInventoryObj, void, ...> (vtable ??_7?$NativeLatentFunction0@VRefrOrInventoryObj@GameScript@@X@BSScript@@6B@): a latent native member function of GameScript::RefrOrInventoryObj.
class RefrOrInventoryObjLatentNativeFunction0_141429e50
{
public:
    typedef void* Callback;

    RefrOrInventoryObjLatentNativeFunction0_141429e50(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_141422670(BSScript::RefrOrInventoryObjLatentNativeFunction0_141429e50* function, const char* name, const char* className,
                   BSScript::RefrOrInventoryObjLatentNativeFunction0_141429e50::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction0<GameScript::RefrOrInventoryObj, void, ...> vtable); void is script type 0
RefrOrInventoryObjLatentNativeFunction0_141429e50::RefrOrInventoryObjLatentNativeFunction0_141429e50(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_141422670(this, name, className, callback, extra);
    vtable = &DAT_142dadc28;
    extra = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_141429e50

// @f4 0x141429ea0
namespace f4m_141429ea0 {
extern const void* const DAT_142db0bc8; // BSScript::NativeLatentFunction0<GameScript::RefrOrInventoryObj, bool> vtable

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

// NativeLatentFunction0<GameScript::RefrOrInventoryObj, bool>: a latent native member function of GameScript::RefrOrInventoryObj.
class RefrOrInventoryObjLatentNativeFunction0
{
public: // members
    typedef void* Callback;

    RefrOrInventoryObjLatentNativeFunction0(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_141422670(BSScript::RefrOrInventoryObjLatentNativeFunction0* function, const char* name, const char* className,
                   BSScript::RefrOrInventoryObjLatentNativeFunction0::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction0<GameScript::RefrOrInventoryObj, bool> vtable); bool is script type 5
RefrOrInventoryObjLatentNativeFunction0::RefrOrInventoryObjLatentNativeFunction0(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_141422670(this, name, className, callback, extra);
    vtable = &DAT_142db0bc8;
    extra = TypeInfo(5); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_141429ea0

// @f4 0x141429ef0
namespace f4m_141429ef0 {
extern const void* const DAT_142daa778; // ??_7?$NativeLatentFunction0@VTESObjectREFR@@X@BSScript@@6B@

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

// NativeLatentFunction0<TESObjectREFR, void, ...> (vtable ??_7?$NativeLatentFunction0@VTESObjectREFR@@X@BSScript@@6B@): a latent native member function of TESObjectREFR.
class TESObjectREFRLatentNativeFunction0_141429ef0
{
public:
    typedef void* Callback;

    TESObjectREFRLatentNativeFunction0_141429ef0(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_141422fa0(BSScript::TESObjectREFRLatentNativeFunction0_141429ef0* function, const char* name, const char* className,
                   BSScript::TESObjectREFRLatentNativeFunction0_141429ef0::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction0<TESObjectREFR, void, ...> vtable); void is script type 0
TESObjectREFRLatentNativeFunction0_141429ef0::TESObjectREFRLatentNativeFunction0_141429ef0(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_141422fa0(this, name, className, callback, extra);
    vtable = &DAT_142daa778;
    extra = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_141429ef0

// @f4 0x141429fe0
namespace f4m_141429fe0 {
extern const void* const DAT_142dab128; // ??_7?$NativeLatentFunction1@VRefrOrInventoryObj@GameScript@@X_N@BSScript@@6B@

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

// NativeLatentFunction1<GameScript::RefrOrInventoryObj, void, ...> (vtable ??_7?$NativeLatentFunction1@VRefrOrInventoryObj@GameScript@@X_N@BSScript@@6B@): a latent native member function of GameScript::RefrOrInventoryObj.
class RefrOrInventoryObjLatentNativeFunction1_141429fe0
{
public:
    typedef void* Callback;

    RefrOrInventoryObjLatentNativeFunction1_141429fe0(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_141423cb0(BSScript::RefrOrInventoryObjLatentNativeFunction1_141429fe0* function, const char* name, const char* className,
                   BSScript::RefrOrInventoryObjLatentNativeFunction1_141429fe0::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction1<GameScript::RefrOrInventoryObj, void, ...> vtable); void is script type 0
RefrOrInventoryObjLatentNativeFunction1_141429fe0::RefrOrInventoryObjLatentNativeFunction1_141429fe0(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_141423cb0(this, name, className, callback, extra);
    vtable = &DAT_142dab128;
    extra = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_141429fe0
