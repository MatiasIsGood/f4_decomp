// src/f4staging/f4blk_1413a0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x1413af020
namespace f4m_1413af020 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_1413af020(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1413af020

// @f4 0x1413af050
namespace f4m_1413af050 {
// BGSBaseAlias vtable; UpdateFromExternalAlias sits at slot 6 (offset 0x30). // src: PDB 1.10.155
struct BGSBaseAlias
{
    virtual void dtor() = 0;
    virtual bool Load(void* file) = 0;
    virtual void InitItem(void* form) = 0;
    virtual void* QType() = 0;
    virtual void* QExternalQuest() = 0;
    virtual void ClearExternalQuest() = 0;
    virtual void UpdateFromExternalAlias() = 0; // src: PDB 1.10.155
    virtual void* GetLinkedAlias() = 0;
};

// Lambda helper: refresh a message alias from its external source, then report success.
int FUN_1413af050(BGSBaseAlias* apAlias) // src: PDB 1.10.155
{
    if (apAlias != nullptr)
        apAlias->UpdateFromExternalAlias();
    return 1;
}
}   // namespace f4m_1413af050

// @f4 0x1413af5c0
namespace f4m_1413af5c0 {
extern void* DAT_1459da118;

void FUN_141276800(void* self, void* a2, void* a3, float f4, float f5, int i6, void* p7, int i8);

void FUN_1413af5c0(void* a1, void* a2, void* a3, void* a4, float f5, float f6, int i7, void* p8, int i9)
{
    FUN_141276800(DAT_1459da118, a3, a4, f5, f6, i7, p8, i9);
}
}   // namespace f4m_1413af5c0

// @f4 0x1413af620
namespace f4m_1413af620 {
// Same code as 0x1413b11e0 (matched). Original name unknown.

extern void* DAT_1459da118;
void FUN_141276b20(void*, void*, void*);

void FUN_1413af620(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141276b20(DAT_1459da118, apArg3, apArg3);
}
}   // namespace f4m_1413af620

// @f4 0x1413af640
namespace f4m_1413af640 {
// FUN_1413af640: asks the wrapped interface (slot 7) for entry 0x6C named "Message".

class NamedEntrySource
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void* GetEntry(unsigned int a_id, const char* a_name);
};

struct NamedEntrySourceRef
{
    void* FUN_1413af640();

    NamedEntrySource* source;
};

void* NamedEntrySourceRef::FUN_1413af640()
{
    return source->GetEntry(0x6c, "Message");
}
}   // namespace f4m_1413af640

// @f4 0x1413af660
namespace f4m_1413af660 {
class BGSMessage;
class BSFixedString;
namespace BSScript { struct StaticFunctionTag; }
struct NativeFunctionBase;
struct NativeDispatch;
extern const NativeDispatch DAT_142d9a378, DAT_142d9a518, DAT_142d9a5f8, DAT_142d9a6d8;
extern void FUN_14270da50(NativeFunctionBase*, const char*, const char*, bool, unsigned) throw();
struct PapyrusVM;
struct VMDispatch {
    void (*precedingMethods[27])();
    void (*bindNativeMethod)(PapyrusVM*, NativeFunctionBase*);
};
struct PapyrusVM {
    const VMDispatch* methods;
};

struct ParameterType {
    union TypeData {
        uintptr_t value;
        unsigned rawType;
    } data;

    ParameterType& operator=(const ParameterType& other) {
        data = other.data;
        return *this;
    }
    ParameterType() {}
    ParameterType(unsigned type) {
        data.value = 0;
        data.rawType = type;
    }
};
struct NativeParameter {
    const char* name;
    ParameterType type;
};

struct ParameterList {
    NativeParameter* entries;
    unsigned short parameterCount;
    unsigned short totalCount;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) int DAT_146a8c9c0;
extern void FUN_141b0f450(MemoryManager*, int*) throw();
extern void* FUN_141b0efd0(MemoryManager*, size_t, size_t, bool) throw();

typedef bool (*ShowCallback)(PapyrusVM*, unsigned, BGSMessage*, float, float, float, float, float, float, float, float, float);
typedef void (*HelpCallback)(PapyrusVM*, unsigned, BGSMessage*, const BSFixedString&, float, float, int, const BSFixedString&, int);
extern bool FUN_1413af080(PapyrusVM*, unsigned, BGSMessage*, float, float, float, float, float, float, float, float, float);
extern void FUN_1413af5c0(PapyrusVM*, unsigned, BGSMessage*, const BSFixedString&, float, float, int, const BSFixedString&, int);
extern void FUN_1413af620(PapyrusVM*, unsigned, BGSMessage*);
extern void FUN_1413af9b0(PapyrusVM*, unsigned, BSScript::StaticFunctionTag*);
extern void FUN_1413af9d0(PapyrusVM*, unsigned, BSScript::StaticFunctionTag*, const BSFixedString&);
extern void FUN_1413afef0(NativeFunctionBase*, const char*, const char*, ShowCallback, PapyrusVM**) throw();
extern NativeFunctionBase* FUN_1413afdd0(void*, const char*, const char*, HelpCallback, PapyrusVM**) throw();

template <class T> struct ScriptType;
template <> struct ScriptType<void> { enum { id = 0 }; };
template <> struct ScriptType<const BSFixedString&> { enum { id = 2 }; };

enum MemoryCategory { ScriptTypes = 18, NativeRegistration = 23 };

class MemoryContext {
    int previous;
public:
    MemoryContext(int category) : previous(DAT_146a8c9c0) {
        DAT_146a8c9c0 = category;
    }
    void restore() const { DAT_146a8c9c0 = previous; }
};

struct NativeFunctionBase {
    const NativeDispatch* dispatch;
    unsigned references;
    const char* functionName;
    const char* objectName;
    const char* stateName;
    ParameterType result;
    ParameterList parameters;
    bool isStatic;
    bool isCallableFromTasklets;
    bool isLatent;
    unsigned userFlags;
    const char* documentation;
    static void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void*);
    NativeFunctionBase() {}
    NativeFunctionBase(const char* name, const char* object, bool isStatic, unsigned arity) throw() {
        FUN_14270da50(this, name, object, isStatic, arity);
    }
};
namespace BSScript {
template <class Base, class Result>
class NativeFunction0 : public NativeFunctionBase {
    typedef Result (*Callback)(PapyrusVM*, unsigned, Base*);
    Callback callback;
public:
    NativeFunction0(const char* name, const char* object, Callback cb, bool isStatic, const NativeDispatch& table) throw()
        : NativeFunctionBase(name, object, isStatic, 0) {
        dispatch = &table;
        callback = cb;
        MemoryContext context(ScriptTypes);
        result = ParameterType(ScriptType<Result>::id);
        context.restore();
    }
};
template <class Base, class Result, class Arg>
class NativeFunction1 : public NativeFunctionBase {
    typedef Result (*Callback)(PapyrusVM*, unsigned, Base*, Arg);
    Callback callback;
public:
    NativeFunction1(const char* name, const char* object, Callback cb, bool isStatic, const NativeDispatch& table) throw()
        : NativeFunctionBase(name, object, isStatic, 1) {
        dispatch = &table;
        callback = cb;
        MemoryContext context(ScriptTypes);
        result = ParameterType(ScriptType<Result>::id);
        parameters.entries[0].type = ParameterType(ScriptType<Arg>::id);
        context.restore();
    }
};
}

struct ShowMessageFunction : NativeFunctionBase {
    ShowCallback callback;
    ShowMessageFunction(PapyrusVM** machine) throw() {
        FUN_1413afef0(this, "Show", "Message", FUN_1413af080, machine);
        dispatch = &DAT_142d9a378;
        result = ParameterType(3);
        isLatent = true;
    }
};

void FUN_1413af660(PapyrusVM** machine)
{
    using namespace BSScript;
    MemoryContext registration(NativeRegistration);
    const char* object = "Message";
    (*machine)->methods->bindNativeMethod(*machine, new ShowMessageFunction(machine));
    {
        void* storage = NativeFunctionBase::operator new(sizeof(ShowMessageFunction));
        NativeFunctionBase* method = storage ? FUN_1413afdd0(storage, "ShowAsHelpMessage", object, FUN_1413af5c0, machine) : 0;
        (*machine)->methods->bindNativeMethod(*machine, method);
    }
    (*machine)->methods->bindNativeMethod(*machine,
        new NativeFunction0<BGSMessage, void>("UnshowAsHelpMessage", object, FUN_1413af620, false, DAT_142d9a518));
    (*machine)->methods->bindNativeMethod(*machine,
        new NativeFunction0<StaticFunctionTag, void>("ClearHelpMessages", object, FUN_1413af9b0, true, DAT_142d9a5f8));
    (*machine)->methods->bindNativeMethod(*machine,
        new NativeFunction1<StaticFunctionTag, void, const BSFixedString&>("ResetHelpMessage", object, FUN_1413af9d0, true, DAT_142d9a6d8));
    registration.restore();
}
}   // namespace f4m_1413af660

// @f4 0x1413af9b0
namespace f4m_1413af9b0 {
// Same code as 0x140181c00 (matched). Original name unknown.

extern void* DAT_1459da118;
void FUN_141276b50(void*);

void FUN_1413af9b0()
{
    FUN_141276b50(DAT_1459da118);
}
}   // namespace f4m_1413af9b0

// @f4 0x1413af9d0
namespace f4m_1413af9d0 {
namespace BSScript {
class IVirtualMachine;
struct StaticFunctionTag;
}

class HelpMessageManager
{
public:
    void ResetHelpMessage(const BSFixedString& arEventName);
};
extern HelpMessageManager* DAT_1459da118;   // the help message manager

namespace GameScript {

// src: STRING "ResetHelpMessage" (native function of the script class Message)
void ResetHelpMessage(BSScript::IVirtualMachine*, unsigned int, BSScript::StaticFunctionTag*, const BSFixedString& arEventName)
{
    DAT_1459da118->ResetHelpMessage(arEventName);
}

}
}   // namespace f4m_1413af9d0

// @f4 0x1413afa00
namespace f4m_1413afa00 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413afa00(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413afa00

// @f4 0x1413afa80
namespace f4m_1413afa80 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413afa80(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413afa80

// @f4 0x1413afb10
namespace f4m_1413afb10 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1413afb10(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413afb10

// @f4 0x1413afb30
namespace f4m_1413afb30 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1413afb30(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1413afb30

// @f4 0x1413afb80
namespace f4m_1413afb80 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1413afb80 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1413afb80 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1413afb80* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry1413afb80* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1413afb80(void* context, Entry1413afb80** item)
{
    EntryManager1413afb80* manager = DAT_1438ccfd0;
    Entry1413afb80* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1413afb80

// @f4 0x1413afbd0
namespace f4m_1413afbd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413afbd0(ManagedObject* const& object)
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
}   // namespace f4m_1413afbd0

// @f4 0x1413afc30
namespace f4m_1413afc30 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9a5f8[];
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

NativeFunction* FUN_1413afc30(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, true, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9a5f8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace f4m_1413afc30

// @f4 0x1413afcb0
namespace f4m_1413afcb0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9a518[];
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

NativeFunction* FUN_1413afcb0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9a518;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace f4m_1413afcb0

// @f4 0x1413afd30
namespace f4m_1413afd30 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9a6d8[];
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

NativeFunction* FUN_1413afd30(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, true, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9a6d8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace f4m_1413afd30

// @f4 0x1413afdd0
namespace f4m_1413afdd0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9a438[];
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

NativeFunction* FUN_1413afdd0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 6);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9a438;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(4);
		kArray[2].kType = TypeInfo(4);
		kArray[3].kType = TypeInfo(3);
		kArray[4].kType = TypeInfo(2);
		kArray[5].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_1413afdd0

// @f4 0x1413afef0
namespace f4m_1413afef0 {
class BGSMessage;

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

    // src: PC_PDB_2019 0x1413afef0
    template <>
    NativeFunction9<BGSMessage, bool, float, float, float, float, float, float, float, float, float>::NativeFunction9(const char* name, const char* className, Callback function,
                                                         const BSTSmartPointer<IVirtualMachine>& vm)
        : NativeFunctionBase(name, className, false, 9)
    {
        callback = function;
        MemoryContextScope scope(18);
        TypeInfo* result = &returnType;
        *result = MakeType(5);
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
}   // namespace f4m_1413afef0
