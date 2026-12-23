// src/f4staging/f4blk_1413d0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <new>
#include <utility>

// @f4 0x1413de080
namespace f4m_1413de080 {
// Forward declarations for types not in shared headers

struct BSScript_ICachedErrorMessage_vtbl;  // src: PDB 1.10.155

struct BSScript_ICachedErrorMessage  // src: PDB 1.10.155
{
    BSScript_ICachedErrorMessage_vtbl *__vftable;
};

struct CachedErrorMessageImpl_char : BSScript_ICachedErrorMessage  // src: reasoned
{
    const char *m_data;
};

// Extern declarations for callees

extern void __fastcall FUN_14270a120(BSScript_ICachedErrorMessage *thisPtr);  // ICachedErrorMessage ctor
extern void __fastcall FUN_14270a140(BSScript_ICachedErrorMessage *thisPtr);  // ICachedErrorMessage dtor
extern void __fastcall FUN_141b41ca0(BSFixedString *thisPtr);  // BSFixedString ctor
extern void __fastcall FUN_141b41e60(BSFixedString *thisPtr);  // BSFixedString dtor

extern const void *DAT_142d8dce0;  // CachedErrorMessageImpl<const char*> vtable

enum BSScript_ErrorLogger_Severity : unsigned int {};  // src: PDB 1.10.155

struct BSScript_IVirtualMachine;  // src: PDB 1.10.155

struct BSScript_IVirtualMachine_vtbl  // src: PDB 1.10.155
{
    char _pad[0x1e0];
    void (__fastcall *PostCachedErrorToLogger)(BSScript_IVirtualMachine *thisPtr, const BSScript_ICachedErrorMessage *msg, unsigned int stackID, BSScript_ErrorLogger_Severity severity);
};

struct BSScript_IVirtualMachine  // src: PDB 1.10.155
{
    BSScript_IVirtualMachine_vtbl *__vftable;
    void FUN_1413de080(const void *aFunctorOrString, unsigned int aStackID, BSScript_ErrorLogger_Severity aSeverity);
};

struct PostErrorLocals  // src: reasoned
{
    CachedErrorMessageImpl_char cachedMsg;
    BSFixedString fixedStr;
};

// PostErrorToLogger<char const [56]>  // src: PDB 1.10.155
void BSScript_IVirtualMachine::FUN_1413de080(
    const void *aFunctorOrString,
    unsigned int aStackID,
    BSScript_ErrorLogger_Severity aSeverity)
{
    PostErrorLocals locals;

    FUN_14270a120(&locals.cachedMsg);
    locals.cachedMsg.__vftable = (BSScript_ICachedErrorMessage_vtbl *)&DAT_142d8dce0;
    locals.cachedMsg.m_data = (const char *)aFunctorOrString;
    FUN_141b41ca0(&locals.fixedStr);
    this->__vftable->PostCachedErrorToLogger(this, &locals.cachedMsg, aStackID, aSeverity);
    FUN_141b41e60(&locals.fixedStr);
    FUN_14270a140(&locals.cachedMsg);
}
}   // namespace f4m_1413de080

// @f4 0x1413de350
namespace f4m_1413de350 {
namespace BSScript
{
    class ICachedErrorMessage;
}

void FUN_14270a120(BSScript::ICachedErrorMessage* message);
void FUN_14270a140(BSScript::ICachedErrorMessage* message);

struct ErrorText
{
    void* buffer;
    void* unknown08;
};
void FUN_141b41ca0(ErrorText* text);
void FUN_141b41e60(ErrorText* text);

namespace BSScript
{
    // Base of the cached error messages; the external routines set up and tear down its state.
    class __declspec(novtable) ICachedErrorMessage
    {
    public:
        __forceinline ICachedErrorMessage() { FUN_14270a120(this); }
        __forceinline void Release() { FUN_14270a140(this); }
        virtual void GetMessageText() = 0;
    };

    namespace Internal
    {
        template <class Source>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            __forceinline CachedErrorMessageImpl(Source newSource) : source(newSource) { FUN_141b41ca0(&text); }
            __forceinline void Release()
            {
                FUN_141b41e60(&text);
                ICachedErrorMessage::Release();
            }
            virtual void GetMessageText() {}

            Source source;
            ErrorText text;
        };
    }
}

struct ScriptMachine;
typedef void (*ReportErrorFunction)(ScriptMachine* machine, void* message, uint32_t stackId, uint32_t severity);

struct ScriptMachine
{
    ReportErrorFunction* vtable;
};

// Wraps the text in a cached error message and reports it through the machine's error slot.
void FUN_1413de350(ScriptMachine* machine, const char* text, uint32_t stackId, uint32_t severity)
{
    BSScript::Internal::CachedErrorMessageImpl<const char*> error(text);
    machine->vtable[60](machine, &error, stackId, severity);
    error.Release();
}
}   // namespace f4m_1413de350

// @f4 0x1413de470
namespace f4m_1413de470 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142da2f30;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_1413de470(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142da2f30;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_1413de470

// @f4 0x1413de610
namespace f4m_1413de610 {
struct Holder
{
    void* unknown000;
    void* unknown008;
};

void FUN_1413dde40(void* first, void* second, void* third);

bool FUN_1413de610(Holder* holder, void* value)
{
    FUN_1413dde40(holder->unknown000, value, holder->unknown008);
    return true;
}
}   // namespace f4m_1413de610

// @f4 0x1413de630
namespace f4m_1413de630 {
struct Holder
{
    void* unknown000;
    void* unknown008;
};

void FUN_1413dde40(void* first, void* second, void* third);

bool FUN_1413de630(Holder* holder, void* value)
{
    FUN_1413dde40(holder->unknown000, value, holder->unknown008);
    return true;
}
}   // namespace f4m_1413de630

// @f4 0x1413de790
namespace f4m_1413de790 {
// The stored callback target for a std::function<void(BSScript::Variable&)>
// keeps its lambda and allocator in a heap block taken from the engine's per-thread
// scrap memory.  src: RTTI (the target's vtable is std::_Func_impl of a lambda with
// BSTThreadScrapSTLAllocator and a BSScript::Variable& argument).

extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;
extern "C" char DAT_142da2f68;

extern "C" void FUN_141b0f450(void* memory, uint32_t* state);
extern "C" void* FUN_141b0e470(void* memory);
extern "C" void* FUN_141b13f70(void* memory, uint64_t size, uint64_t align);

// Returns this thread's scrap memory, creating the shared one on first use.
inline void* GetScrapHeap()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0e470(&DAT_1438cc980);
}

// Allocator for the stored callback target: the block comes from the scrap heap.
template <class T>
class ScrapFunctionAllocator {
public:
    ScrapFunctionAllocator() {}
    ~ScrapFunctionAllocator() {}
    template <class U>
    ScrapFunctionAllocator(const ScrapFunctionAllocator<U>&)
    {
    }
    T* allocate(uint64_t count)
    {
        return static_cast<T*>(FUN_141b13f70(GetScrapHeap(), count * sizeof(T), 8));
    }
    void deallocate(T*, uint64_t) {}
};

// The two words a callback captures.
struct ScrapFunctionTarget {
    void* first;
    void* second;
};

// One allocated callback target: its vtable, the captured words and its allocator.
struct ScrapFunctionImpl {
    ScrapFunctionImpl(const ScrapFunctionTarget& value, const ScrapFunctionAllocator<ScrapFunctionImpl>& alloc)
        : vtable(&DAT_142da2f68), target(value), allocator(alloc)
    {
    }
    void* vtable;
    ScrapFunctionTarget target;
    ScrapFunctionAllocator<ScrapFunctionImpl> allocator;
};

// The function object: inline storage first, the allocated target at 0x18.
struct ScrapFunctionHolder {
    void* inlineStorage[3];
    ScrapFunctionImpl* impl;
};

void FUN_1413de790(ScrapFunctionHolder* holder, const ScrapFunctionTarget* target, ScrapFunctionAllocator<void> given)
{
    void* memory = 0;
    ScrapFunctionImpl* impl = 0;
    if (sizeof(ScrapFunctionImpl) <= sizeof(holder->inlineStorage)) {
        memory = holder->inlineStorage;
        impl = ::new (memory) ScrapFunctionImpl(*target, given);
    } else {
        ScrapFunctionAllocator<ScrapFunctionImpl> allocator = given;
        memory = allocator.allocate(1);
        impl = ::new (memory) ScrapFunctionImpl(*target, allocator);
    }
    holder->impl = impl;
}
}   // namespace f4m_1413de790

// @f4 0x1413de970
namespace f4m_1413de970 {
void FUN_1426f0960(void* variable) throw();

namespace BSScript
{
class IVirtualMachine;

// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kVar = 6,
        kArrayStart = 10
    };

    void SetArray() { eRawType += kArrayStart; }

    union
    {
        uint32_t eRawType;
        uintptr_t uiData;
    };
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    void ChangeType(const TypeInfo& arType)
    {
        Variable kOld;
        kOld.varType = varType;
        varType = arType;
        void* oldValue = value.p;
        value.p = 0;
        kOld.value.p = oldValue;
        FUN_1426f0960(&kOld);
    }

    TypeInfo varType;
    union
    {
        int i;
        void* volatile p;
    } value;
};

struct InitializedVariable : Variable
{
    InitializedVariable()
    {
        varType.uiData = 0;
        varType.eRawType = 0;
    }
};

// src: PC_PDB_2019 (BSScript::ArrayWrapper)
template <class T> class ArrayWrapper
{
public:
    ArrayWrapper(IVirtualMachine& arVM);

    InitializedVariable kWrappedVar;
};

// src: PC_PDB_2019 0x1413de970
template <> ArrayWrapper<Variable>::ArrayWrapper(IVirtualMachine&)
{
    TypeInfo kElementType;
    kElementType.uiData = 0;
    kWrappedVar.value.p = 0;
    kElementType.eRawType = TypeInfo::kVar;
    TypeInfo kType = kElementType;
    kType.SetArray();
    kWrappedVar.ChangeType(kType);
}
}
}   // namespace f4m_1413de970

// @f4 0x1413de9d0
namespace f4m_1413de9d0 {
void FUN_1426f0fb0(void*);

void* FUN_1413de9d0(void* apArg1)
{
    *(uintptr_t*)apArg1 = 0;
    *(int*)apArg1 = 0;
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    FUN_1426f0fb0(apArg1);
    return apArg1;
}
}   // namespace f4m_1413de9d0

// @f4 0x1413dea00
namespace f4m_1413dea00 {
namespace BSScript {

class TypeInfo
{
public:
    enum RawType
    {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kVar = 6,
        kStruct = 7
    };

    TypeInfo() { uData.raw = 0; }
    TypeInfo(RawType t) { uData.raw = 0; uData.type = t; }

    bool IsArray() const { return uData.type - 11 <= 6; }
    bool IsObject() const { return uData.type >= 0x12; }

    TypeInfo GetArray() const
    {
        TypeInfo r = *this;
        if (!r.IsArray())
        {
            if (!r.IsObject())
            {
                if (!r.IsArray())
                    r.uData.type += 10;
            }
            else if (!(r.uData.raw & 1))
                r.uData.raw |= 1;
        }
        return r;
    }

    bool operator==(const TypeInfo& r) const { return uData.raw == r.uData.raw; }

    union
    {
        uint64_t raw;
        uint32_t type;
    } uData;
};

class IVirtualMachine;

class Variable
{
public:
    Variable() : VarType(TypeInfo::kNone), uiValue(0) {}
    explicit Variable(const TypeInfo& t) : VarType(t), uiValue(0) {}
    ~Variable() throw() { Cleanup(); }

    Variable& operator=(const Variable& r) { Assign(r); return *this; }

    const TypeInfo& GetType() const { return VarType; }

    void Swap(Variable& r)
    {
        std::swap(VarType, r.VarType);
        std::swap(uiValue, r.uiValue);
    }

    TypeInfo VarType;       // 0x00
    uint64_t uiValue;       // 0x08

private:
    void Assign(const Variable& other) throw();
    void Cleanup() throw();
};

template <class T>
class ArrayWrapper
{
public:
    ArrayWrapper(const Variable& akVarToWrap, IVirtualMachine& arVM);

    static TypeInfo QTypeInfo(IVirtualMachine& arVM) { return TypeInfo(TypeInfo::kVar).GetArray(); }

    Variable kWrappedVar;
};

// src: PC_PDB_2019 0x1413dea00
template <>
ArrayWrapper<Variable>::ArrayWrapper(const Variable& akVarToWrap, IVirtualMachine& arVM)
{
    if (QTypeInfo(arVM) == akVarToWrap.GetType())
    {
        kWrappedVar = akVarToWrap;
    }
    else
    {
        Variable tmp(QTypeInfo(arVM));
        tmp.Swap(kWrappedVar);
    }
}

}
}   // namespace f4m_1413dea00

// @f4 0x1413deaa0
namespace f4m_1413deaa0 {
void FUN_1400244d0(char*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_1413deaa0(char* p0, char* p1)
{
    *reinterpret_cast<char**>(p0) = p1;
    FUN_1400244d0((p1 + 0x10), 0);
    return p0;
}
}   // namespace f4m_1413deaa0

// @f4 0x1413deb50
namespace f4m_1413deb50 {
extern char DAT_142da2f30;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_1413deb50(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142da2f30;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1413deb50

// @f4 0x1413deb90
namespace f4m_1413deb90 {
extern char DAT_142da2f18;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_1413deb90(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142da2f18;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1413deb90

// @f4 0x1413debd0
namespace f4m_1413debd0 {
extern char DAT_142da2f48;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_1413debd0(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142da2f48;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1413debd0

// @f4 0x1413dec10
namespace f4m_1413dec10 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da2078[];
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

NativeFunction* FUN_1413dec10(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142da2078;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace f4m_1413dec10

// @f4 0x1413dec90
namespace f4m_1413dec90 {
extern char DAT_142da19e8;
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
Function* FUN_1413dec90(Function* object, void* first, void* second, void* callback) {
    FUN_14270da50(object, first, second, 0, 0);
    object->callback = callback;
    object->vtable = &DAT_142da19e8;
    TypeCode code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace f4m_1413dec90

// @f4 0x1413dee20
namespace f4m_1413dee20 {
// The engine's thread-local guard word used while script values are built.
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

// An eight-byte Papyrus value; the low word carries the type tag.  src: reasoned name
union TypeValue {
    uint64_t raw;    // +0x00
    uint32_t type;   // +0x00
};

// Storage block behind a parameter list: a count followed by type entries.
// src: reasoned name
struct TypeBlock {
    uint32_t  count;      // +0x00
    uint32_t  pad;        // +0x04
    TypeValue entries[1]; // +0x08
};

// Inline array of parameter type entries.  src: reasoned name
struct TypeArray {
    TypeBlock* block;      // +0x00
    uint16_t   count;      // +0x08
    uint16_t   capacity;   // +0x0a
};

// A native script function object.  src: reasoned name (BSScript::NativeFunction1)
struct NativeFunction {
    void*     vtbl;        // +0x00
    char      pad08[0x20];
    TypeValue returnType;  // +0x28
    TypeArray params;      // +0x30
    char      pad40[0x10];
    void*     fn;          // +0x50
};

// Saves the thread-local word and restores it when it goes out of scope.
// src: reasoned name
struct TlsGuard {
    uint32_t saved;

    explicit TlsGuard(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~TlsGuard() { DAT_146a8c9c0 = saved; }
};

void FUN_14270da50(NativeFunction*, const char*, const char*, bool, uint32_t);

// The vtable of BSScript::NativeFunction1<Object, void, const BSFixedString&>.
extern "C" char DAT_142da2248[];

// Builds a native script function taking one string parameter.  src: reasoned name
NativeFunction* FUN_1413dee20(NativeFunction* self, const char* name, const char* desc,
                              void* fn)
{
    FUN_14270da50(self, name, desc, false, 1);
    self->fn = fn;
    self->vtbl = DAT_142da2248;

    TlsGuard guard(0x12);

    // The function returns nothing.
    TypeValue ret;
    ret.raw = 0;
    ret.type = 0;
    TypeValue& retType = self->returnType;
    retType = ret;

    // Its single parameter is a string.
    TypeValue param;
    param.raw = 0;
    param.type = 2;
    self->params.block->entries[0] = param;

    return self;
}
}   // namespace f4m_1413dee20

// @f4 0x1413deec0
namespace f4m_1413deec0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da1688[];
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

NativeFunction* FUN_1413deec0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142da1688;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_1413deec0
