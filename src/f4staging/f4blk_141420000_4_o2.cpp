// src/f4staging/f4blk_141420000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x1414244b0
namespace f4m_1414244b0 {
// src: PC_PDB_2019 0x1414244b0
// BSScript::NativeFunction1<TESObjectREFR, BSScript::ArrayWrapper<TESObjectREFR*>, BGSKeyword*>::NativeFunction1(const char* asName,
//     const char* asObjName, BSScript::ArrayWrapper<TESObjectREFR*> (*)(BSScript::IVirtualMachine*, unsigned int, TESObjectREFR*, BGSKeyword*),
//     const BSTSmartPointer<BSScript::IVirtualMachine>& apVM)
// (BGSTESObjectREFRBindings.cpp): a native reference function taking a keyword and returning an array of references.

// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class BSFixedString;
class TESObjectREFR;
class BGSKeyword;
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() throw()
    {
        T* object = pPtr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    T* pPtr;
};

namespace BSScript
{
    // src: RTTI (BSScript::ObjectTypeInfo, intrusively ref-counted)
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo() throw();

        volatile long refCount;  // 08
    };

    // src: RTTI (BSScript::TypeInfo)
    class TypeInfo
    {
    public:
        enum RawType { kNoneType = 0, kObject = 1, kString = 2, kInt = 3, kFloat = 4, kBool = 5 };

        TypeInfo() {}
        TypeInfo(RawType type) : data(0) { rawType = type; }
        TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& objectType, bool isArray) throw();

        union {
            uint64_t data;
            uint32_t rawType;
        };
    };

    // src: RTTI (BSScript::IVirtualMachine)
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
        virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& typeInfo) throw();
    };

    // src: PC_PDB_2019 (BSScript::ArrayWrapper<T>)
    template <class T>
    class ArrayWrapper
    {
    public:
        static TypeInfo QTypeInfo(IVirtualMachine& arVM) throw();

        void* pArray;
    };

    namespace NF_util
    {
        // src: RTTI (BSScript::NF_util::NativeFunctionBase)
        class __declspec(novtable) NativeFunctionBase
        {
        public:
            virtual ~NativeFunctionBase() throw();

        protected:
            NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, unsigned int auiParamCount) throw();

        public:
            // one parameter: its name and its type
            struct Parameter
            {
                BSFixedString* name;   // 00
                TypeInfo type;         // 08
            };

            void* unknown08[4];
            TypeInfo returnType;       // 28
            Parameter* pParameters;    // 30
            void* unknown38[3];
        };
    }

    // The VM type of a form pointer: the object type registered for the form type, or None.
    inline TypeInfo GetFormTypeInfo(uint32_t formType, IVirtualMachine& vm) throw()
    {
        BSTSmartPointer<ObjectTypeInfo> objectType;
        TypeInfo objectTypeInfo;
        TypeInfo noneTypeInfo;
        return vm.GetScriptObjectType(formType, objectType) ? TypeInfo(objectType, false) : TypeInfo(TypeInfo::kObject);
    }

    // src: PC_PDB_2019 (BSScript::NativeFunction1<Base, Result, Arg1>)
    template <class Base, class Result, class Arg1>
    class NativeFunction1 : public NF_util::NativeFunctionBase
    {
    public:
        typedef Result (*Callback)(IVirtualMachine* apVM, unsigned int auiStackID, Base* apSelf, Arg1 aArg1);

        NativeFunction1(const char* asName, const char* asObjName, Callback aCallback, const BSTSmartPointer<IVirtualMachine>& apVM)
            : NF_util::NativeFunctionBase(asName, asObjName, false, 1), callback(aCallback)
        {
            MemoryContextScope scope(0x12);
            TypeInfo kReturnType = Result::QTypeInfo(*apVM.pPtr);
            returnType = kReturnType;
            pParameters[0].type = GetFormTypeInfo(4, *apVM.pPtr);
        }

        virtual ~NativeFunction1() throw() {}

        Callback callback;  // 50
    };

    template NativeFunction1<TESObjectREFR, ArrayWrapper<TESObjectREFR*>, BGSKeyword*>::NativeFunction1(const char*, const char*, Callback, const BSTSmartPointer<IVirtualMachine>&);
}
}   // namespace f4m_1414244b0

// @f4 0x1414245b0
namespace f4m_1414245b0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142db0318[];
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

NativeFunction* FUN_1414245b0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142db0318;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_1414245b0

// @f4 0x141424650
namespace f4m_141424650 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142db0778[];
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

NativeFunction* FUN_141424650(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142db0778;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace f4m_141424650

// @f4 0x141424bf0
namespace f4m_141424bf0 {
extern char DAT_142da9e78;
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
ScopeObject* FUN_141424bf0(ScopeObject* object, void* first, void* second, void* extra)
{
    FUN_14270da50(object, first, second, 0, 1);
    object->vtable = &DAT_142da9e78;
    object->field_50 = extra;
    AllocationTagScope scope(0x12);
    object->field_28 = TypeDesc(0);
    SlotOwner* owner = object->field_30;
    owner->type = TypeDesc(5);
    return object;
}
}   // namespace f4m_141424bf0

// @f4 0x141424c90
namespace f4m_141424c90 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142dab8e8[];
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

NativeFunction* FUN_141424c90(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142dab8e8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace f4m_141424c90

// @f4 0x141424d30
namespace f4m_141424d30 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142daabb8[];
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

NativeFunction* FUN_141424d30(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142daabb8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace f4m_141424d30
