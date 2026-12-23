// src/f4staging/f4blk_141300000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x141309390
namespace f4m_141309390 {
extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
void __fastcall FUN_140551440(void* arr, uint32_t newSize);
uint32_t __fastcall FUN_1404de1a0(const void* var);
void __fastcall FUN_1426f0960(void* var);
}

struct MemCtx_141309390 {
    uint32_t saved;
    MemCtx_141309390(uint32_t ctx) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = ctx; }
    ~MemCtx_141309390() { DAT_146a8c9c0 = saved; }
};

struct TypeInfo_141309390 {
    uint64_t raw;
    TypeInfo_141309390() {}
    TypeInfo_141309390(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable_141309390 {
    TypeInfo_141309390 type;
    uint64_t value;
    Variable_141309390() {}
    Variable_141309390(TypeInfo_141309390 ty) : type(ty), value(0) {}
    ~Variable_141309390() { FUN_1426f0960(this); }
    void Swap(Variable_141309390& other) {
        TypeInfo_141309390 ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray_141309390 {
    uint64_t pad;
    Variable_141309390* data;
};

struct Inner0_141309390 {
    uint8_t pad[0x14];
    uint16_t f14;
};
struct Src_141309390 {
    const Inner0_141309390* p0;
};

// Packs a single native integer field into a Papyrus variable array.
// src: PC_PDB_2019 0x141309390
bool PackStruct_141309390(const Src_141309390& src, VarArray_141309390& outArr) {
    MemCtx_141309390 ctx(0x12);
    FUN_140551440(&outArr, 1);
    {
        uint32_t v0 = src.p0->f14;
        Variable_141309390 tmp(TypeInfo_141309390(3));
        if (FUN_1404de1a0(&tmp) == 3) {
            tmp.value = v0;
        }
        tmp.Swap(outArr.data[0]);
    }
    return true;
}
}   // namespace f4m_141309390

// @f4 0x1413094d0
namespace f4m_1413094d0 {
extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
void __fastcall FUN_140551440(void* arr, uint32_t newSize);
void __fastcall FUN_1426f0960(void* var);
uint32_t __fastcall FUN_1404de1a0(const void* var);
}

struct MemCtx_1413094d0 {
    uint32_t saved;
    MemCtx_1413094d0(uint32_t ctx) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = ctx; }
    ~MemCtx_1413094d0() { DAT_146a8c9c0 = saved; }
};

struct TypeInfo_1413094d0 {
    uint64_t raw;
    TypeInfo_1413094d0() {}
    TypeInfo_1413094d0(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable_1413094d0 {
    TypeInfo_1413094d0 type;
    uint64_t value;
    Variable_1413094d0() {}
    Variable_1413094d0(TypeInfo_1413094d0 ty) : type(ty), value(0) {}
    ~Variable_1413094d0() { FUN_1426f0960(this); }
    void Swap(Variable_1413094d0& other) {
        TypeInfo_1413094d0 ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray_1413094d0 {
    uint64_t pad;
    Variable_1413094d0* data;
};

struct Inner0_1413094d0 {
    uint8_t pad[0xc];
    uint16_t f0c;
    uint8_t f0e;
};
struct Src_1413094d0 {
    const Inner0_1413094d0* p0;
};

// Packs native struct fields into a Papyrus variable array under script memory context.
// src: PC_PDB_2019 0x1413094d0
bool PackStruct_1413094d0(const Src_1413094d0& src, VarArray_1413094d0& outArr) {
    MemCtx_1413094d0 ctx(0x12);
    FUN_140551440(&outArr, 2);
    {
        uint32_t v0 = src.p0->f0c;
        Variable_1413094d0 tmp(TypeInfo_1413094d0(3));
        if (FUN_1404de1a0(&tmp) == 3) {
            tmp.value = v0;
        }
        tmp.Swap(outArr.data[0]);
    }
    {
        uint32_t v1 = src.p0->f0e;
        Variable_1413094d0 tmp(TypeInfo_1413094d0(3));
        if (FUN_1404de1a0(&tmp) == 3) {
            tmp.value = v1;
        }
        tmp.Swap(outArr.data[1]);
    }
    return true;
}
}   // namespace f4m_1413094d0

// @f4 0x1413097b0
namespace f4m_1413097b0 {
// src: PC_PDB_2019 0x1413097b0 (Game/Script/EventHandlers/BGSGameScriptFragmentEventHandler.cpp)
// <lambda>::operator()(BSScrapArray<BSScript::Variable>& arArgs): packs the captured int (the fragment's index) as the
// single script argument, under memory context 0x12.

namespace BSScript {
    class TypeInfo;
    class Variable;
}

uint32_t FUN_1404de1a0(const BSScript::TypeInfo* type) throw();   // BSScript::TypeInfo::GetRawType
void FUN_1426f0960(BSScript::Variable* variable) throw();          // BSScript::Variable::Cleanup

namespace BSScript {
    // The type word of a Papyrus value.  src: modding community (BSScript::TypeInfo)
    class TypeInfo {
    public:
        enum RawType {
            kNone = 0,
            kInt = 3
        };

        TypeInfo(RawType rawType) : raw(0) { type = rawType; }

        RawType GetRawType() const { return static_cast<RawType>(FUN_1404de1a0(this)); }

        union {
            uint64_t raw;
            uint32_t type;
        };
    };

    // A Papyrus value: its type and its payload.  src: RTTI (BSScrapArray<BSScript::Variable>)
    class Variable {
    public:
        Variable(const TypeInfo& type) : varType(type) { value.raw = 0; }
        ~Variable() { FUN_1426f0960(this); }

        void SetInt(uint32_t i)
        {
            if (varType.GetRawType() == TypeInfo::kInt)
                value.raw = i;
        }

        TypeInfo varType;
        union {
            void* object;
            uint64_t raw;
            int32_t i;
        } value;
    };
}

// BSTArray<BSScript::Variable, BSScrapArrayAllocator>
class ScriptArgumentArray {
public:
    bool FUN_140551440(uint32_t auiNewSize) throw();   // SetSize

    void* pScrapHeap;
    BSScript::Variable* pData;
    uint32_t uiCapacity;
    uint32_t uiSize;
};

struct FragmentStageData {
    uint32_t uiQuest;
    uint32_t uiStage;
};

// Files the allocations made in its scope under a memory context.  src: reasoned name
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

class FragmentArgsLambda {
public:
    bool FUN_1413097b0(ScriptArgumentArray& arArgs) const;

    const FragmentStageData* pData;
};

bool FragmentArgsLambda::FUN_1413097b0(ScriptArgumentArray& arArgs) const
{
    MemoryContextScope context(0x12);
    arArgs.FUN_140551440(1);
    uint32_t uiStage = pData->uiStage;
    BSScript::Variable var = BSScript::Variable(BSScript::TypeInfo(BSScript::TypeInfo::kInt));
    var.SetInt(uiStage);
    BSScript::Variable& rArg = arArgs.pData[0];
    BSScript::TypeInfo type = var.varType;
    var.varType = rArg.varType;
    rArg.varType = type;
    uint64_t value = var.value.raw;
    var.value.raw = rArg.value.raw;
    rArg.value.raw = value;
    return true;
}
}   // namespace f4m_1413097b0

// @f4 0x1413098e0
namespace f4m_1413098e0 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string) throw();

    const char* data;
};

extern const char DAT_142c4bb83[];
extern const char DAT_142c96ea0[];   // "<null>"
extern const char DAT_142d8f098[];   // DAT_142d8f098

struct FormatBuffer_1413098e0
{
    char buffer[0x400];     // 0x000
    char* pString;          // 0x400
    uint32_t length;        // 0x408
};

class Form_1413098e0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual const char* GetName();
};

struct SceneAction_1413098e0
{
    uint32_t formID;
    uint32_t action;
};

Form_1413098e0* FUN_140152c90(uint32_t id);
void FUN_140550b00(FormatBuffer_1413098e0* out, const char* format, ...);

void FUN_1413098e0(SceneAction_1413098e0** data, BSFixedString* result)
{
    Form_1413098e0* form = FUN_140152c90((*data)->formID);
    FormatBuffer_1413098e0 text;
    text.pString = 0;
    text.length = 0;
    FUN_140550b00(&text, DAT_142d8f098, !form ? DAT_142c96ea0 : form->GetName(), (*data)->formID, (*data)->action);
    *result = text.pString ? text.pString : DAT_142c4bb83;
}
}   // namespace f4m_1413098e0

// @f4 0x141309990
namespace f4m_141309990 {
// <lambda_5b7ab3e59f7cb440b252086626e4a60d>::operator()
// src: PC_PDB_2019 0x141309990
extern const char DAT_142c4bb83[]; // ""
extern const char DAT_142c96ea0[]; // "<null>"
extern const char DAT_142d8f0b4[]; // "begin"
extern const char DAT_142d8f0bc[]; // "end"
extern const char DAT_142d8f0c0[]; // "scene %s (%08X) %s"

class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41();
    virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53();
    virtual void V54(); virtual void V55(); virtual void V56(); virtual void V57();
    virtual const char* GetFormEditorID() const; // slot 58 (+0x1d0)
};

class FixedLengthMemoryManagementPol;

template <class T, int N, class P> class BSStringT
{
public:
    BSStringT() : pString(0), uiLength(0) {}
    int SPrintF(const char* apFormat, ...);
    operator const char*() const { return pString ? pString : DAT_142c4bb83; }
    T cBuffer[N];
    T* pString;
    unsigned int uiLength;
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* apString);
    void* pData;
};

struct SceneInfo_141309990
{
    unsigned int uiFormID;
    int iState;
};

struct Lambda_141309990
{
    SceneInfo_141309990* pInfo;
    void operator()(BSFixedString& arOut) const;
};

void Lambda_141309990::operator()(BSFixedString& arOut) const
{
    TESForm* pForm = TESForm::GetFormByNumericID(pInfo->uiFormID);
    BSStringT<char, 1024, FixedLengthMemoryManagementPol> buffer;
    buffer.SPrintF(DAT_142d8f0c0, !pForm ? DAT_142c96ea0 : pForm->GetFormEditorID(), pInfo->uiFormID, pInfo->iState == 0 ? DAT_142d8f0b4 : DAT_142d8f0bc);
    arOut = buffer;
}
}   // namespace f4m_141309990

// @f4 0x141309a60
namespace f4m_141309a60 {
class BSFixedString
{
public:
	~BSFixedString();
	BSFixedString& operator=(const char* text);

	void* data;
};

extern const char DAT_142c4bb83[];

struct SceneForm_FUN_141309a60;

struct SceneFormVtbl_FUN_141309a60
{
	void* pad[0x3a];
	const char* (*GetEditorName)(SceneForm_FUN_141309a60* form);
};

struct SceneForm_FUN_141309a60
{
	SceneFormVtbl_FUN_141309a60* vt;
};

struct SceneState_FUN_141309a60
{
	uint32_t formId;
	uint32_t phase;
};

struct TextBuffer_FUN_141309a60
{
	TextBuffer_FUN_141309a60() : overflow(0), length(0) {}
	char data[0x400];
	char* overflow;
	int32_t length;
};

SceneForm_FUN_141309a60* FUN_140152c90(uint32_t formId);
void FUN_140550b00(TextBuffer_FUN_141309a60* buffer, const char* format, ...);

static const char* NameOf(SceneForm_FUN_141309a60* form)
{
	if (!form)
		return "<null>";
	return form->vt->GetEditorName(form);
}

struct SceneRef_FUN_141309a60
{
	SceneState_FUN_141309a60* state;

	BSFixedString& FUN_141309a60(BSFixedString* out);
};

BSFixedString& SceneRef_FUN_141309a60::FUN_141309a60(BSFixedString* out)
{
	SceneForm_FUN_141309a60* form = FUN_140152c90(state->formId);
	TextBuffer_FUN_141309a60 buffer;
	const char* name = NameOf(form);
	FUN_140550b00(&buffer, "scene %s (%08X) phase %u", name, state->formId, state->phase + 1);
	return *out = buffer.overflow ? buffer.overflow : DAT_142c4bb83;
}
}   // namespace f4m_141309a60

// @f4 0x141309b10
namespace f4m_141309b10 {
class BSFixedString {
public:
    BSFixedString& operator=(const char* string);
};

struct FUN_141309b10_Info {
    char unknown0[0x10];
    uint32_t id;
    uint32_t hasText;
};

struct FUN_141309b10_Owner {
    FUN_141309b10_Info* info;

    void FUN_141309b10(BSFixedString* result);
};

struct FUN_141309b10_Buffer {
    char inlineData[0x400];
    const char* text;
    uint32_t length;
};

void FUN_140550b00(FUN_141309b10_Buffer* buffer, const char* format, uint32_t id, const char* name);

extern const char DAT_142d8f0bc[];
extern const char DAT_142c4bb83[];

// Formats a topic-info description with its id and begin marker into a buffer and stores it in the result string.
void FUN_141309b10_Owner::FUN_141309b10(BSFixedString* result)
{
    FUN_141309b10_Buffer buffer;
    buffer.text = 0;
    buffer.length = 0;
    FUN_140550b00(&buffer, "topic info %08X %s", info->id, info->hasText == 0 ? "begin" : DAT_142d8f0bc);
    *result = buffer.text ? buffer.text : DAT_142c4bb83;
}
}   // namespace f4m_141309b10

// @f4 0x141309ba0
namespace f4m_141309ba0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141309ba0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141309ba0

// @f4 0x141309c20
namespace f4m_141309c20 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141309c20(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141309c20

// @f4 0x141309c90
namespace f4m_141309c90 {
// A pooled string handle.
struct BSFixedString
{
    const char* data;                // 0x00
};

// Returns the handle's text.
const char* FUN_141b41fe0(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* FUN_1426fcb40(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* FUN_1426fcb80(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* FUN_1426fcc40(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t FUN_1426ed210(Object* object);
// Destroys the object's contents.
void FUN_1426ebfa0(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(ObjectPool* pool, int32_t* initState);
void FUN_141b0f2e0(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && FUN_1426ed210(object) == 0)
        {
            FUN_1426ebfa0(object);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void FUN_1426f0960(Variable* variable);
// Stores an object in the variable.
void FUN_1426ef120(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void FUN_14130a690(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x40: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable FUN_141309c90(const void* form, IVirtualMachine* vm)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (vm->GetScriptObjectType(0x40, typeInfo))
                source = FUN_1426fcb40(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = FUN_1426fcc40(&type);
        ObjectPointer object;
        object.pointer = NULL;
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0x40, form);
        const char* className = FUN_141b41fe0(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            FUN_14130a690(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = FUN_1426fcb80(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            FUN_1426f0960(&previous);
            FUN_1426ef120(&result, &object);
        }
        object.Release();
    }
    return result;
}
}   // namespace f4m_141309c90
